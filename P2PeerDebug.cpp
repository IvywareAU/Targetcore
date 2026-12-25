// Copyright © 2026 Khrustal & Mann
//              MELBOURNE, VICTORIA, AUSTRALIA, 3000
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
// implied. See the License for the specific language governing
// permissions and limitations under the License.
//
//  P2PeerDebug.cpp - the in-process debug hub (debug-hub-v0, v1). Refer
//  P2PeerDebug.h and TargetcoreTools/docs/debug-hub-v0.md + debug-hub-v1.md,
//  which are the contract: the record grammar, the message IDs and the
//  activation variables all come from there and change there first.
//
//  EMPTY WITHOUT P2P_DEBUG_HUB. stdafx.h is the precompiled header and has to
//  be the first thing the compiler sees; everything after it is inside the
//  #ifdef, so an unflagged build compiles this file to an object with no
//  symbols in it.
//
#include "stdafx.h"

#ifdef P2P_DEBUG_HUB

#include "Kernel32_Ext.h"
#include "P2PeerDebug.h"
#include "P2PeerHub.h"
#include "P2PeerCon.h"
#include "P2PeerConWsa.h"
#include "P2PeerMsg.h"
#include "P2Pwin32.h"
#include "Msgexception.h"
#include "P2PIdentityStore.h"
#include "P2PAuthLogin.h"
#include "MsgCurs.h"
#include "MsgList.h"
#include "MsgVect.h"

#include <algorithm>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <thread>
#include <string>
#include <vector>

///////////////////////////////////////////////////////////////////////
//  The two globals the hooks read
std::atomic<int>  g_dbgWatchers { 0 };
thread_local bool t_dbgInline   = false;

namespace
{
    //  Limits (spec §2, §3)
    //  NOTES: kPayloadCap is 30000, not the spec's 60000. A Targetcore frame
    //         is capped at MAX_P2Psize = 32768 bytes on the wire (P2PeerMsg.h)
    //         and a larger send is refused with kSendRefusedFrame, so a 60000
    //         byte payload cannot leave the node. 30000 leaves room for the
    //         envelope and still satisfies "at most 60000"; parts are split at
    //         record boundaries exactly as the spec describes
    constexpr size_t   kRingSize     = 8192;            // spec §3
    constexpr size_t   kRingMask     = kRingSize - 1;
    constexpr size_t   kImageCap     = 4096;            // per-event image copy
    constexpr size_t   kPayloadCap   = 30000;           // per DbgReply / DbgTraffic
    constexpr size_t   kFieldsCap    = 2048;            // spec §2 "fields"
    constexpr size_t   kHeldFieldsCap = 8192;           // v1 §4 "fields" of a stop
    constexpr size_t   kHeldImageCap = 65536;           // v1 §4 held image copy
    constexpr DWORD    kHoldDrainMs  = 2000;            // v1 §2 shutdown: wait for held pumps
    constexpr size_t   kBlobHead     = 32;              // spec §2 blob rendering
    constexpr size_t   kRawHexMax    = 1024;            // raw payload hex, before the 2048 cut
    constexpr unsigned kTickMs       = 20;              // drain period, well under 50 ms
    constexpr unsigned kByeCloseMs   = 200;             // let the bye reply leave first
    constexpr DWORD    kKeyTick      = 1;
    constexpr DWORD    kKeyClose     = 2;
    const wchar_t     *kAdapterAddr  = L"TargetcoreTools.Debugger";

    ///////////////////////////////////////////////////////////////////
    //  The traffic ring
    //  NOTES: Bounded multi-producer / single-consumer queue in the Vyukov
    //         style: each slot carries its own sequence number, a producer
    //         claims a slot with one CAS on the enqueue index and publishes it
    //         with a release store of seq = pos + 1, the consumer (the debug
    //         hub's pump, only) takes it back with seq = pos + kRingSize. No
    //         lock, no allocation, no wait: a producer that finds the slot it
    //         wants still occupied counts a drop and returns
    //       : Allocated on the first DbgWatch 1 and kept for the life of the
    //         process. A hook that loaded the pointer just before a watch
    //         ended may still be writing a slot, so the ring is never freed
    //         under it; the next watch discards whatever such a hook left
    struct Slot
    {
        std::atomic<size_t> seq;
        unsigned char       act;
        unsigned long       hub;
        unsigned            cbImage;            // bytes copied into image
        unsigned            cbFull;             // the message image's real size
        wchar_t             topic[64];
        wchar_t             note[128];
        alignas(8) unsigned char image[kImageCap];
    };
    struct Ring
    {
        Ring ( )
        {
            for ( size_t i = 0; i < kRingSize; ++i )
                slots[i].seq.store ( i, std::memory_order_relaxed );
        }
        std::atomic<size_t>             enq { 0 };
        size_t                          deq { 0 };
        Slot                            slots[kRingSize];
    };

    std::atomic<Ring*>              g_ring    { nullptr };
    std::atomic<unsigned long>      g_hubID   { 0 };       // the debug hub's
    std::atomic<unsigned long long> g_dropped { 0 };

    //  The debug-hub topics. Their traffic is never reported (spec §2) and
    //  never held (v1 §1)
    bool IsDbgTopic ( const wchar_t *p )
    {
        if ( !p || p[0] != L'D' || p[1] != L'b' || p[2] != L'g' )
            return false;
        static const wchar_t *k[] = { P2Pmsg_DbgHello, P2Pmsg_DbgTree, P2Pmsg_DbgPumps
                                    , P2Pmsg_DbgWatch, P2Pmsg_DbgBye,  P2Pmsg_DbgReply
                                    , P2Pmsg_DbgTraffic
                                    , P2Pmsg_DbgBreak, P2Pmsg_DbgPause, P2Pmsg_DbgResume
                                    , P2Pmsg_DbgHeld,  P2Pmsg_DbgStop
                                    , P2Pmsg_DbgEdit,  P2Pmsg_DbgInject };
        for ( const wchar_t *s : k )
            if ( wcscmp ( p, s ) == 0 )
                return true;
        return false;
    }

    ///////////////////////////////////////////////////////////////////
    //  Text helpers
    std::string U8 ( const std::wstring& w )
    {
        if ( w.empty ( ) ) return std::string ( );
        int n = WideCharToMultiByte ( CP_UTF8, 0, w.data ( ), (int)w.size ( ), 0, 0, 0, 0 );
        std::string s ( n > 0 ? n : 0, '\0' );
        if ( n > 0 )
            WideCharToMultiByte ( CP_UTF8, 0, w.data ( ), (int)w.size ( ), &s[0], n, 0, 0 );
        return s;
    }
    std::string U8 ( const wchar_t *p ) { return p ? U8 ( std::wstring ( p ) ) : std::string ( ); }
    std::wstring W ( const std::string& s )
    {
        if ( s.empty ( ) ) return std::wstring ( );
        int n = MultiByteToWideChar ( CP_UTF8, 0, s.data ( ), (int)s.size ( ), 0, 0 );
        std::wstring w ( n > 0 ? n : 0, L'\0' );
        if ( n > 0 )
            MultiByteToWideChar ( CP_UTF8, 0, s.data ( ), (int)s.size ( ), &w[0], n );
        return w;
    }

    //  Record escaping (spec §2): \ TAB LF CR
    std::string Esc ( const std::string& s )
    {
        std::string o;
        o.reserve ( s.size ( ) + 8 );
        for ( char c : s )
        {
            switch ( c )
            {
            case '\\': o += "\\\\"; break;
            case '\t': o += "\\t";  break;
            case '\n': o += "\\n";  break;
            case '\r': o += "\\r";  break;
            default:   o += c;      break;
            }
        }
        return o;
    }

    //  A request payload (UTF-8 records, spec §2) back into records of fields.
    //  \t \n \r \\ are the escapes; any other \x stands for x
    std::vector<std::vector<std::string>> Records ( const std::string& sPayload )
    {
        std::vector<std::vector<std::string>> v;
        std::vector<std::string> rec;
        std::string f;
        bool bAny = false;
        for ( size_t i = 0; i < sPayload.size ( ); ++i )
        {
            const char c = sPayload[i];
            if ( c == '\\' && i + 1 < sPayload.size ( ) )
            {
                const char e = sPayload[++i];
                f += e == 't' ? '\t' : e == 'n' ? '\n' : e == 'r' ? '\r' : e;
                bAny = true;
            }
            else if ( c == '\t' )
            {
                rec.push_back ( f );
                f.clear ( );
                bAny = true;
            }
            else if ( c == '\n' )
            {
                if ( bAny || !f.empty ( ) )
                {
                    rec.push_back ( f );
                    v.push_back ( rec );
                }
                rec.clear ( );
                f.clear ( );
                bAny = false;
            }
            else if ( c != '\r' && c != '\0' )
            {
                f += c;
                bAny = true;
            }
        }
        if ( bAny || !f.empty ( ) )
        {
            rec.push_back ( f );
            v.push_back ( rec );
        }
        return v;
    }

    //  One record: fields TAB-joined, each escaped, LF-terminated
    std::string Rec ( std::initializer_list<std::string> f )
    {
        std::string r;
        bool bFirst = true;
        for ( const std::string& s : f )
        {
            if ( !bFirst ) r += '\t';
            r += Esc ( s );
            bFirst = false;
        }
        r += '\n';
        return r;
    }

    //  Field escaping inside "fields" (spec §2): ';' and '=' become \; and \=.
    //  '\' itself becomes \\ so a reader applying the spec's "any other \x is
    //  x" rule recovers the value exactly. Applied BEFORE record escaping
    std::wstring FieldEsc ( const std::wstring& s )
    {
        std::wstring o;
        o.reserve ( s.size ( ) );
        for ( wchar_t c : s )
        {
            if ( c == L';' || c == L'=' || c == L'\\' ) o += L'\\';
            o += c;
        }
        return o;
    }

    std::wstring Hex ( const unsigned char *p, size_t n )
    {
        static const wchar_t *k = L"0123456789abcdef";
        std::wstring s;
        s.reserve ( n * 2 );
        for ( size_t i = 0; i < n; ++i )
        {
            s += k[p[i] >> 4];
            s += k[p[i] & 15];
        }
        return s;
    }

    //  The address leaf, computed from the string: P2Paddr::c_name() derives
    //  it by rewriting a member, which is not something to do to a registry
    //  copy from another thread
    std::wstring Leaf ( const std::wstring& a )
    {
        size_t n = a.find_last_of ( L".:" );
        return n == std::wstring::npos ? a : a.substr ( n + 1 );
    }
    int Depth ( const std::wstring& a )
    {
        return (int)std::count_if ( a.begin ( ), a.end ( )
                                  , [] ( wchar_t c ) { return c == L'.' || c == L':'; } );
    }

    ///////////////////////////////////////////////////////////////////
    //  Msgcore decoding, on the debug hub's pump and on a COPY of the image
    const wchar_t* TypeName ( UCHAR t )
    {
        switch ( t )
        {
        case VBLockData_INT08:  return L"int8";
        case VBLockData_UINT08: return L"uint8";
        case VBLockData_INT16:  return L"int16";
        case VBLockData_UINT16: return L"uint16";
        case VBLockData_INT32:  return L"int32";
        case VBLockData_UINT32: return L"uint32";
        case VBLockData_INT64:  return L"int64";
        case VBLockData_UINT64: return L"uint64";
        case VBLockData_FLOAT:  return L"float";
        case VBLockData_DOUBLE: return L"double";
        case VBLockData_TIME32: return L"time32";
        case VBLockData_TIME64: return L"time64";
        case VBLockData_BOOL:   return L"bool";
        case VBLockData_WCHAR:  return L"wchar";
        case VBLockData_GUID:   return L"guid";
        default: break;
        }
        if ( t >= VBLockData_BSTR08 && t <= VBLockData_BSTR32var ) return L"bstr";
        if ( t >= VBLockData_WSTR08 && t <= VBLockData_WSTR32var ) return L"wstr";
        if ( t >= VBLockData_BLOB08 && t <= VBLockData_BLOB32var ) return L"blob";
        return L"unknown";
    }
    bool IsBlobType ( UCHAR t ) { return t >= VBLockData_BLOB08 && t <= VBLockData_BLOB32var; }

    //  The value text of one data cell, before field escaping
    std::wstring ValueText ( P3PmsgData& d, size_t nBlobHex )
    {
        const UCHAR t = d.DataType ( );
        if ( IsBlobType ( t ) )
        {
            const size_t n = d.c_size ( );
            unsigned char buf[kRawHexMax];
            const size_t k = d.c_vBlobCopy ( buf, (std::min) ( n, (std::min) ( nBlobHex, sizeof(buf) ) ) );
            std::wstring s = std::to_wstring ( n ) + L" bytes";
            if ( k ) s += L" " + Hex ( buf, k );
            return s;
        }
        INT64 i = 0;
        bool  bUnsigned = false;
        if ( d.ReadAnyInt ( i, bUnsigned ) )
        {
            if ( t == VBLockData_BOOL )
                return i ? L"true" : L"false";
            return bUnsigned ? std::to_wstring ( (unsigned long long)i ) : std::to_wstring ( (long long)i );
        }
        LPCWSTR p = d.ToString ( );
        return p ? std::wstring ( p ) : std::wstring ( );
    }

    void Append ( std::wstring& out, const std::wstring& path, P3PmsgData& d, size_t nBlobHex )
    {
        if ( !out.empty ( ) ) out += L';';
        out += FieldEsc ( path ) + L':' + TypeName ( d.DataType ( ) ) + L'='
             + FieldEsc ( ValueText ( d, nBlobHex ) );
    }

    void Walk ( P3PmsgItem& oItem, const std::wstring& sPrefix, std::wstring& out, int nDepth, size_t nCap )
    {
        if ( nDepth > 16 || out.size ( ) > nCap )
            return;
        P3PmsgCurs oCurs ( oItem );
        for ( int i = 0; out.size ( ) <= nCap && oCurs.Goto ( i ); ++i )
        {
            LPCWSTR pName = oCurs.c_wstr ( );
            const std::wstring sName = pName ? pName : L"";
            const std::wstring sPath = sPrefix.empty ( ) ? sName : sPrefix + L"/" + sName;
            if ( oCurs.IsList ( ) )
            {
                if ( !out.empty ( ) ) out += L';';
                out += FieldEsc ( sPath ) + L":list=" + std::to_wstring ( oCurs.r_list ( ).GetCount ( ) ) + L" items";
                continue;
            }
            if ( oCurs.IsVect ( ) )
            {
                if ( !out.empty ( ) ) out += L';';
                out += FieldEsc ( sPath ) + L":vect=" + std::to_wstring ( oCurs.r_vect ( ).GetCount ( ) ) + L" items";
                continue;
            }
            P3PmsgData& d = oCurs.r_data ( );
            if ( d.DataType ( ) != VBLockData_NULL )
                Append ( out, sPath, d, kBlobHead );
            if ( oCurs.IsItem ( ) )
                Walk ( oCurs.r_item ( ), sPath, out, nDepth + 1, nCap );
        }
    }

    //  The "fields" value of a msg record (spec §2), cut at nCap characters
    //  (kFieldsCap for traffic, kHeldFieldsCap for a stop)
    std::wstring DecodeFields ( P2PeerMsg& oMsg, size_t nCap = kFieldsCap )
    {
        std::wstring out;
        P3PmsgItem& oData = oMsg.r_datn ( );
        P3PmsgData& oOwn  = oData.r_data ( );
        const UCHAR t     = oOwn.DataType ( );
        if ( IsBlobType ( t ) )
            out = L"@raw:blob=" + FieldEsc ( ValueText ( oOwn, kRawHexMax ) );
        else if ( t != VBLockData_NULL )
            Append ( out, L"@data", oOwn, kBlobHead );
        Walk ( oData, L"", out, 0, nCap );
        if ( out.size ( ) > nCap )
        {
            out.resize ( nCap - 1 );
            out += L'\x2026';                           // …
        }
        return out;
    }

    const char* ActionText ( unsigned char a )
    {
        switch ( a )
        {
        case P2PdbgAct_Dispatch: return "dispatch";
        case P2PdbgAct_Inline:   return "inline";
        case P2PdbgAct_Route:    return "route";
        default:                 return "unknown";
        }
    }

    std::wstring ClassText ( const std::wstring& s )
    {
        // typeid(...).name() on MSVC reads "class Foo" / "struct Foo", and a
        // class in an unnamed namespace "class `anonymous namespace'::Foo"
        std::wstring o = s;
        if ( o.rfind ( L"class ", 0 ) == 0 )  o = o.substr ( 6 );
        if ( o.rfind ( L"struct ", 0 ) == 0 ) o = o.substr ( 7 );
        const std::wstring kAnon = L"`anonymous namespace'::";
        for ( size_t n; ( n = o.find ( kAnon ) ) != std::wstring::npos; )
            o.erase ( n, kAnon.size ( ) );
        return o;
    }

    ///////////////////////////////////////////////////////////////////
    //  v2 edits (debug-hub-v2.md §4). Applied by the debug hub to a COPY
    //  rebuilt from the held image, and by the held pump to its own message
    //  when it resumes; never by the debug hub to the live message
    struct EditOp
    {
        std::wstring sPath;                     // "a/b", "@data" or "@raw"
        std::string  sValue;                    // UTF-8, as the adapter sent it
    };
    struct EditErr
    {
        std::string code;                       // nofield, badvalue, toolarge
        std::string text;
    };

    std::atomic<bool> g_bWrite { false };       // P2P_DEBUG_HUB_WRITE=1 (v2 §2)

    std::string HexA ( const unsigned char *p, size_t n )
    {
        static const char k[] = "0123456789abcdef";
        std::string s ( n * 2, '0' );
        for ( size_t i = 0; i < n; ++i )
        {
            s[2 * i]     = k[p[i] >> 4];
            s[2 * i + 1] = k[p[i] & 15];
        }
        return s;
    }
    bool UnHex ( const std::string& s, std::vector<unsigned char>& v )
    {
        std::string t;
        for ( char c : s )
            if ( c != ' ' ) t += c;
        if ( t.rfind ( "0x", 0 ) == 0 || t.rfind ( "0X", 0 ) == 0 )
            t = t.substr ( 2 );
        if ( t.size ( ) % 2 )
            return false;
        v.clear ( );
        v.reserve ( t.size ( ) / 2 );
        auto nib = [] ( char c ) -> int
        {
            if ( c >= '0' && c <= '9' ) return c - '0';
            if ( c >= 'a' && c <= 'f' ) return c - 'a' + 10;
            if ( c >= 'A' && c <= 'F' ) return c - 'A' + 10;
            return -1;
        };
        for ( size_t i = 0; i < t.size ( ); i += 2 )
        {
            const int h = nib ( t[i] ), l = nib ( t[i + 1] );
            if ( h < 0 || l < 0 )
                return false;
            v.push_back ( (unsigned char)( h * 16 + l ) );
        }
        return true;
    }

    //  Decimal or 0x hex into a signed or unsigned 64-bit value
    bool ParseInt ( const std::string& s, bool bUnsigned, long long& iOut, unsigned long long& uOut )
    {
        if ( s.empty ( ) )
            return false;
        const bool bHex = s.rfind ( "0x", 0 ) == 0 || s.rfind ( "0X", 0 ) == 0;
        char *pEnd = nullptr;
        errno = 0;
        if ( bUnsigned || bHex )
        {
            if ( s[0] == '-' )
                return false;
            uOut = std::strtoull ( s.c_str ( ), &pEnd, bHex ? 16 : 10 );
            iOut = (long long)uOut;
            if ( !bUnsigned && uOut > (unsigned long long)LLONG_MAX )
                return false;
        }
        else
        {
            iOut = std::strtoll ( s.c_str ( ), &pEnd, 10 );
            uOut = (unsigned long long)iOut;
        }
        return errno == 0 && pEnd && *pEnd == 0;
    }

    //  One cell, by its Msgcore type (v2 §4). Msgcore's writers check the
    //  type themselves and throw; anything they throw is a refusal
    bool SetCell ( P3PmsgData& d, const std::string& v, EditErr& e )
    {
        const UCHAR t = d.DataType ( );
        long long i = 0;
        unsigned long long u = 0;
        auto bad = [&] ( const std::string& why )
        {
            e = { "badvalue", why };
            return false;
        };
        auto range = [&] ( long long lo, long long hi ) { return i >= lo && i <= hi; };
        try
        {
            switch ( t )
            {
            case VBLockData_INT08:
                if ( !ParseInt ( v, false, i, u ) || !range ( -128, 127 ) ) return bad ( "'" + v + "' is not an int8" );
                d.c_char ( (char)i );
                return true;
            case VBLockData_INT16:
                if ( !ParseInt ( v, false, i, u ) || !range ( -32768, 32767 ) ) return bad ( "'" + v + "' is not an int16" );
                d.c_short ( (short)i );
                return true;
            case VBLockData_INT32:
                if ( !ParseInt ( v, false, i, u ) || !range ( INT_MIN, INT_MAX ) ) return bad ( "'" + v + "' is not an int32" );
                d.c_int ( (int)i );
                return true;
            case VBLockData_INT64:
                if ( !ParseInt ( v, false, i, u ) ) return bad ( "'" + v + "' is not an int64" );
                d.c_int64 ( (INT64)i );
                return true;
            case VBLockData_UINT32:
                if ( !ParseInt ( v, true, i, u ) || u > UINT_MAX ) return bad ( "'" + v + "' is not a uint32" );
                d.c_uint ( (unsigned int)u );
                return true;
            case VBLockData_UINT64:
                if ( !ParseInt ( v, true, i, u ) ) return bad ( "'" + v + "' is not a uint64" );
                d.c_uint64 ( (UINT64)u );
                return true;
            case VBLockData_TIME32:
                if ( !ParseInt ( v, true, i, u ) || u > UINT_MAX ) return bad ( "'" + v + "' is not a time32" );
                d.c_time ( (unsigned int)u );
                return true;
            case VBLockData_TIME64:
                if ( !ParseInt ( v, false, i, u ) ) return bad ( "'" + v + "' is not a time64" );
                d.c_time64 ( (__int64)i );
                return true;
            case VBLockData_BOOL:
                if      ( v == "true"  || v == "1" ) d.c_bool ( true );
                else if ( v == "false" || v == "0" ) d.c_bool ( false );
                else return bad ( "'" + v + "' is not a bool (true, false, 1, 0)" );
                return true;
            case VBLockData_FLOAT:
            case VBLockData_DOUBLE:
            {
                char *pEnd = nullptr;
                errno = 0;
                const double x = std::strtod ( v.c_str ( ), &pEnd );
                if ( v.empty ( ) || errno || !pEnd || *pEnd ) return bad ( "'" + v + "' is not a number" );
                if ( t == VBLockData_FLOAT ) d.c_float ( (float)x );
                else                         d.c_double ( x );
                return true;
            }
            case VBLockData_WCHAR:
            {
                const std::wstring w = W ( v );
                if ( w.size ( ) != 1 ) return bad ( "a wchar takes one character" );
                d.c_wchar ( w[0] );
                return true;
            }
            default:
                break;
            }
            if ( t >= VBLockData_WSTR08 && t <= VBLockData_WSTR32var )
            {
                const std::wstring w = W ( v );
                d.c_wcscpy ( w.c_str ( ), w.size ( ) );
                return true;
            }
            if ( IsBlobType ( t ) )
            {
                std::vector<unsigned char> b;
                if ( !UnHex ( v, b ) ) return bad ( "a blob takes hex bytes" );
                d.c_vBlob ( b.empty ( ) ? "" : (const void*)b.data ( ), b.size ( ) );
                return true;
            }
            return bad ( std::string ( "a " ) + U8 ( TypeName ( t ) ) + " cell can't be edited"
                         " (Msgcore has no writer for it, or it has no value)" );
        }
        catch ( ... )
        {
            e = { "toolarge", "Msgcore refused the value for this cell" };
            return false;
        }
    }

    //  The cell at segs[k..] under oItem, set to v. Names as Walk shows them
    bool SetPath ( P3PmsgItem& oItem, const std::vector<std::wstring>& segs, size_t k
                 , const std::string& v, EditErr& e )
    {
        P3PmsgCurs oCurs ( oItem );
        for ( int i = 0; oCurs.Goto ( i ); ++i )
        {
            LPCWSTR pName = oCurs.c_wstr ( );
            if ( !pName || segs[k] != pName )
                continue;
            if ( oCurs.IsList ( ) || oCurs.IsVect ( ) )
            {
                e = { "badvalue", "a list or vect can't be edited" };
                return false;
            }
            if ( k + 1 == segs.size ( ) )
            {
                if ( oCurs.r_data ( ).DataType ( ) == VBLockData_NULL )
                {
                    e = { "badvalue", "the cell has no value to edit" };
                    return false;
                }
                return SetCell ( oCurs.r_data ( ), v, e );
            }
            if ( oCurs.IsItem ( ) )
                return SetPath ( oCurs.r_item ( ), segs, k + 1, v, e );
            break;
        }
        e = { "nofield", "no field '" + U8 ( segs[k] ) + "'" };
        return false;
    }

    bool ApplyEdit ( P2PeerMsg& oMsg, const EditOp& op, EditErr& e )
    {
        try
        {
            P3PmsgItem& oData = oMsg.r_datn ( );
            if ( op.sPath == L"@raw" || op.sPath == L"@data" )
            {
                P3PmsgData& d = oData.r_data ( );
                if ( d.DataType ( ) == VBLockData_NULL )
                {
                    e = { "nofield", "the message has no own data cell" };
                    return false;
                }
                if ( op.sPath == L"@raw" && !IsBlobType ( d.DataType ( ) ) )
                {
                    e = { "nofield", "the message's data is not a raw blob; use @data" };
                    return false;
                }
                return SetCell ( d, op.sValue, e );
            }
            std::vector<std::wstring> segs;
            std::wstring seg;
            for ( wchar_t c : op.sPath )
            {
                if ( c == L'/' ) { segs.push_back ( seg ); seg.clear ( ); }
                else seg += c;
            }
            segs.push_back ( seg );
            for ( const std::wstring& x : segs )
                if ( x.empty ( ) )
                {
                    e = { "nofield", "empty segment in '" + U8 ( op.sPath ) + "'" };
                    return false;
                }
            return SetPath ( oData, segs, 0, op.sValue, e );
        }
        catch ( ... )
        {
            e = { "toolarge", "Msgcore refused the edit" };
            return false;
        }
    }

    ///////////////////////////////////////////////////////////////////
    //  v1 holds (debug-hub-v1.md)
    //  NOTES: One mutex guards the whole hold state. Pump threads take it
    //         only while the gate's hold bit is set, which is debugging, not
    //         production; the debug hub takes it briefly and never does
    //         anything under it that could wait on a pump. A held pump waits
    //         on the condition variable, so it does not hold the mutex while
    //         it waits
    //       : A held pump is in DispatchP2Pmsg ahead of its handler, exactly
    //         where a slow handler would be, so the hold adds no lock order
    //         (v1 §1). The image it copies is its own: the debug hub decodes
    //         that copy and never touches the live message
    enum HoldReason : int { Hold_None = 0, Hold_Break, Hold_Pause, Hold_Step };
    enum HoldResume : int { Resume_None = 0, Resume_Continue, Resume_Step };
    enum HoldMode   : int { HoldMode_Safe = 0, HoldMode_Force, HoldMode_Off };

    struct Held
    {
        unsigned long long         nHold     = 0;
        unsigned long              nThread   = 0;
        unsigned long              nHub      = 0;
        unsigned char              act       = 0;
        int                        reason    = Hold_None;
        std::wstring               sTopic;
        std::vector<unsigned char> vImage;      // the whole image; empty when over kHeldImageCap
        unsigned                   cbFull    = 0;
        bool                       bReported = false;
        int                        resume    = Resume_None;
        std::vector<EditOp>        vEdits;      // v2 §4: applied by the pump on resume
    };

    struct HoldState
    {
        std::mutex                     mx;
        std::condition_variable        cv;
        std::set<std::wstring>         setBreak;    // topics (wire literals)
        bool                           bPause   = false;
        std::set<unsigned long>        setStep;     // threads to stop at their next dispatch
        std::map<unsigned long, Held*> mapHeld;     // by thread
        unsigned long long             nHold    = 0;
        bool                           bClosing = false;
    };
    HoldState& Holds ( )
    {
        static HoldState s;
        return s;
    }

    std::atomic<int> g_holdMode { HoldMode_Safe };
    //  The debug hub's address, for the src / dst filter. Written at startup
    //  before the hub exists and never while a hook can read it
    std::wstring     g_sDbgAddr;

    //  The gate's hold bit follows the state. Under Holds().mx
    void HoldGate ( HoldState& s )
    {
        const bool b = !s.setBreak.empty ( ) || s.bPause || !s.setStep.empty ( ) || !s.mapHeld.empty ( );
        if ( b ) g_dbgWatchers.fetch_or  (  P2PdbgGate_Hold, std::memory_order_release );
        else     g_dbgWatchers.fetch_and ( ~P2PdbgGate_Hold, std::memory_order_release );
    }

    //  Ends every hold (v1 §2): breakpoints, pause and steps cleared, every
    //  held pump resumed. Under Holds().mx. Returns how many were resumed
    unsigned ReleaseAllLocked ( HoldState& s )
    {
        s.setBreak.clear ( );
        s.bPause = false;
        s.setStep.clear ( );
        unsigned n = 0;
        for ( auto& kv : s.mapHeld )
            if ( kv.second->resume == Resume_None )
            {
                kv.second->resume = Resume_Continue;
                ++n;
            }
        HoldGate ( s );
        s.cv.notify_all ( );
        return n;
    }

    //  Copies a message's serialized image, exactly as the send path takes it
    //  (P2Peerio::Send): trimmed, prepared, copied, released. Trim drops only
    //  the heap's free tail; the message and everything a handler does with
    //  it afterwards are unchanged. A message that already has an image
    //  prepared is in somebody's hands: that image is copied and left alone.
    //  Copies at most cbCap bytes into pDst; returns the image's real size
    unsigned CopyImage ( P2PeerMsg *pMsg, unsigned char *pDst, size_t cbCap, unsigned& cbCopied )
    {
        cbCopied = 0;
        unsigned cbFull    = 0;
        bool     bPrepared = false;
        try
        {
            if ( !pMsg->P2Piomage ( ) )
            {
                pMsg->TrimP2Piomage    ( );
                pMsg->PrepareP2Piomage ( ~(DWORD)0 );
                bPrepared = true;
            }
            const void    *pv = pMsg->P2Piomage ( );
            const unsigned cb = pv ? pMsg->P2PiomageSize ( ) : 0;
            cbFull = cb;
            if ( pv && cb && pDst )
            {
                const unsigned n = cb <= cbCap ? cb : (unsigned)cbCap;
                std::memcpy ( pDst, pv, n );
                cbCopied = n;
            }
        }
        catch ( ... )
        {
            cbCopied = 0;
        }
        if ( bPrepared )
        {
            try { pMsg->ReleaseP2Piomage ( ); } catch ( ... ) { }
        }
        return cbFull;
    }

    //  The hold point (v1 §1), on the dispatching thread. Returns at once
    //  unless a breakpoint, pause or step applies to this message and thread;
    //  otherwise waits until the adapter resumes this thread or detaches
    void HoldPoint ( unsigned char act, unsigned long nHub, P2PeerMsg *pMsg, LPCTNAM pName )
    {
        const unsigned long nThread = GetCurrentThreadId ( );
        if ( nThread == g_hubID.load ( std::memory_order_relaxed ) )
            return;
        HoldState&         s      = Holds ( );
        const std::wstring sTopic = pName ? pName : L"";
        auto Decide = [&] ( ) -> int
        {
            if ( s.bClosing || s.mapHeld.count ( nThread ) )
                return Hold_None;
            if ( s.setBreak.count ( sTopic ) )   return Hold_Break;
            if ( s.setStep.count ( nThread ) )   return Hold_Step;
            if ( s.bPause )                      return Hold_Pause;
            return Hold_None;
        };
        {
            std::lock_guard<std::mutex> lk ( s.mx );
            if ( Decide ( ) == Hold_None )
                return;
        }

        // Never hold the debug hub's own conversation (v1 §1)
        P2PaddrSTR pSrc = pMsg->GetSource ( );
        P2PaddrSTR pDst = pMsg->GetDestin ( );
        for ( P2PaddrSTR p : { pSrc, pDst } )
            if ( p && ( g_sDbgAddr == p || wcscmp ( p, kAdapterAddr ) == 0 ) )
                return;

        // The image, outside the lock: this thread owns the message
        std::unique_ptr<Held> h ( new Held );
        h->nThread = nThread;
        h->nHub    = nHub;
        h->act     = act;
        h->sTopic  = sTopic;
        {
            std::vector<unsigned char> v ( kHeldImageCap );
            unsigned cbCopied = 0;
            h->cbFull = CopyImage ( pMsg, v.data ( ), v.size ( ), cbCopied );
            if ( cbCopied && cbCopied == h->cbFull )
            {
                v.resize ( cbCopied );
                h->vImage.swap ( v );
            }
        }

        std::unique_lock<std::mutex> lk ( s.mx );
        // Decided again: a resume or detach may have come in meanwhile
        h->reason = Decide ( );
        if ( h->reason == Hold_None )
            return;
        s.setStep.erase ( nThread );            // a step is used up by any stop on its thread
        h->nHold = ++s.nHold;
        Held *pHeld = h.get ( );
        s.mapHeld[nThread] = pHeld;
        HoldGate ( s );

        s.cv.wait ( lk, [&] { return pHeld->resume != Resume_None; } );

        if ( pHeld->resume == Resume_Step && !s.bClosing )
            s.setStep.insert ( nThread );
        s.mapHeld.erase ( nThread );
        HoldGate ( s );
        s.cv.notify_all ( );                    // TearDown waits for the map to empty
        std::vector<EditOp> vEdits;
        vEdits.swap ( pHeld->vEdits );
        lk.unlock ( );

        // v2 §4, §7: this thread owns the message again; the edits already
        // succeeded on a copy of its image, so they apply here unless the
        // live message differs from that image
        for ( const EditOp& op : vEdits )
        {
            EditErr e;
            if ( !ApplyEdit ( *pMsg, op, e ) )
            {
                std::fprintf ( stderr, "P2P_DEBUG_HUB: hold %llu: edit of %s not applied (%s: %s)\n"
                             , pHeld->nHold, U8 ( op.sPath ).c_str ( ), e.code.c_str ( ), e.text.c_str ( ) );
                std::fflush  ( stderr );
            }
        }
    }

    ///////////////////////////////////////////////////////////////////
    //  The debug hub
    class P2PdbgHub : public P2PeerHub
    {
    public:
        P2PdbgHub ( P2PaddrSTR strAddr, const std::wstring& sExe )
            : P2PeerHub ( strAddr ), m_sAddr ( strAddr ), m_sExe ( sExe ) {}
        virtual ~P2PdbgHub ( ) { CloseHub ( ); }

        const std::wstring& Addr ( ) const { return m_sAddr; }

    protected:
        //  Every delivered message. Debug-hub requests are answered here, the
        //  rest go to the base (there should be none: only the adapter can
        //  reach this hub)
        virtual msgRESULT On_P2PeerMsg ( P2PaddrSTR strP2Paddr, UINT nCode, P2Pmsg_t nMsg
                                       , P2PeerMsg *pMsg, void *pvExtra
                                       , P2P_MSGHANDLERINFO *pHandlerInfo ) override
        {
            if ( pMsg )
            {
                LPCTNAM pName = pMsg->c_name ( );
                const std::wstring sId = pName ? pName : L"";
                if ( sId.rfind ( L"Dbg", 0 ) == 0 )
                {
                    try
                    {
                        Request ( sId, pMsg );
                    }
                    catch ( ... )
                    {
                        Reply ( sId, { Rec ( { "error", "internal", "request failed in the node" } ) } );
                    }
                    return msgHANDLED;
                }
            }
            return P2PeerHub::On_P2PeerMsg ( strP2Paddr, nCode, nMsg, pMsg, pvExtra, pHandlerInfo );
        }

        //  One adapter at a time (spec §1). SetMaxAccepted(1) refuses a second
        //  socket while the first is alive; this refuses a second LOGIN, which
        //  is what the spec names, should one ever get that far
        virtual conRESULT On_ConLogin ( P2PeerCon *pCon, P2PaddrSTR strThat
                                      , const void *pv, P2Psize_t n ) override
        {
            if ( m_nAdapterCon && pCon && pCon->m_nP2PconID != m_nAdapterCon )
                EVERR->MODULE
                     ->Message ( L"P2P_DEBUG_HUB: an adapter is already attached" )
                     ->Advice  ( L"debug-hub-v0 serves one adapter at a time" )
                     ->Throw ( );
            conRESULT r = P2PeerHub::On_ConLogin ( pCon, strThat, pv, n );
            if ( pCon )
                m_nAdapterCon = pCon->m_nP2PconID;
            // A close still pending from an earlier adapter's DbgBye is void
            // now: that adapter has gone (one at a time), and the accepted
            // connection can carry the same ID, so the close would end THIS
            // link (TargetcoreTools Phase 2 gate, 11 Dec 2026)
            m_nCloseCon = 0;
            return r;
        }
        virtual conRESULT On_ConClose ( P2PeerCon *pCon ) override
        {
            Detached ( pCon );
            return P2PeerHub::On_ConClose ( pCon );
        }
        virtual conRESULT On_ConShutdown ( P2PeerCon *pCon ) override
        {
            Detached ( pCon );
            return P2PeerHub::On_ConShutdown ( pCon );
        }

        virtual void On_PITimer ( bool bCancel, PITimerID nTimerID, DWORD dwKey ) override
        {
            (void)nTimerID;
            if ( bCancel )
                return;
            try
            {
                if ( dwKey == kKeyTick )
                {
                    m_bTickArmed = false;
                    if ( m_bWatching )
                        Drain ( false );
                    ReportStops ( );
                    if ( m_bWatching || HoldArmed ( ) )
                        ArmTick ( );
                }
                else if ( dwKey == kKeyClose && m_nCloseCon )
                {
                    const P2PconID n = m_nCloseCon;
                    m_nCloseCon = 0;
                    ConSignal ( n, P2PsigCon_CLOSE );
                }
            }
            catch ( ... ) { }
        }

    private:
        void Detached ( P2PeerCon *pCon )
        {
            // The adapter left before the post-bye close: nothing left to close
            if ( pCon && m_nCloseCon && pCon->m_nP2PconID == m_nCloseCon )
                m_nCloseCon = 0;
            if ( pCon && m_nAdapterCon && pCon->m_nP2PconID == m_nAdapterCon )
            {
                StopWatch ( false );
                ReleaseAll ( );                 // v1 §2: a lost link ends every hold
                m_nAdapterCon = 0;
            }
        }

        static bool HoldArmed ( )
        {
            return ( g_dbgWatchers.load ( std::memory_order_relaxed ) & P2PdbgGate_Hold ) != 0;
        }

        void ArmTick ( )
        {
            if ( !m_bTickArmed )
            {
                SetPITimer ( kTickMs, kKeyTick );
                m_bTickArmed = true;
            }
        }

        //  Sends one message to the adapter
        void Send ( P2PmsgID pszId, const std::string& sPayload )
        {
            PostP2PeerMsg ( new P2PeerMsg ( m_sAddr.c_str ( ), kAdapterAddr, pszId
                                          , sPayload.data ( ), (P2Psize_t)sPayload.size ( ) ) );
        }

        //  A reply, split at record boundaries (spec §2 "Replies")
        void Reply ( const std::wstring& sReq, const std::vector<std::string>& vRecs )
        {
            const std::string sReq8 = U8 ( sReq );
            int         nPart = 1;
            std::string sBody = Rec ( { "re", sReq8, "1" } );
            for ( const std::string& r : vRecs )
            {
                // Room for this record and a closing "more"/"end"
                if ( sBody.size ( ) + r.size ( ) + 8 > kPayloadCap && sBody.find ( '\n' ) + 1 < sBody.size ( ) )
                {
                    sBody += Rec ( { "more" } );
                    Send ( P2Pmsg_DbgReply, sBody );
                    sBody = Rec ( { "re", sReq8, std::to_string ( ++nPart ) } );
                }
                if ( sBody.size ( ) + r.size ( ) + 8 > kPayloadCap )
                {
                    // One record bigger than a message: cannot be split
                    sBody += Rec ( { "error", "toolarge", "a reply record exceeds the message size" } );
                    break;
                }
                sBody += r;
            }
            sBody += Rec ( { "end" } );
            Send ( P2Pmsg_DbgReply, sBody );
        }

        void Request ( const std::wstring& sId, P2PeerMsg *pMsg )
        {
            if      ( sId == P2Pmsg_DbgHello  ) OnHello ( );
            else if ( sId == P2Pmsg_DbgTree   ) OnTree  ( );
            else if ( sId == P2Pmsg_DbgPumps  ) OnPumps ( );
            else if ( sId == P2Pmsg_DbgWatch  ) OnWatch ( pMsg );
            else if ( sId == P2Pmsg_DbgBye    ) OnBye   ( );
            else if ( sId == P2Pmsg_DbgBreak  && HoldsServed ( ) ) OnBreak  ( pMsg );
            else if ( sId == P2Pmsg_DbgPause  && HoldsServed ( ) ) OnPause  ( );
            else if ( sId == P2Pmsg_DbgResume && HoldsServed ( ) ) OnResume ( pMsg );
            else if ( sId == P2Pmsg_DbgHeld   && HoldsServed ( ) ) OnHeld   ( );
            else if ( sId == P2Pmsg_DbgEdit   && HoldsServed ( ) && WriteServed ( ) ) OnEdit ( pMsg );
            else if ( sId == P2Pmsg_DbgInject && WriteServed ( ) ) OnInject ( pMsg );
            else
                Reply ( sId, { Rec ( { "error", "unknown", "request not served by this node" } ) } );
        }

        //  The registry, and the in-process hub the reports start from
        struct View
        {
            std::vector<P2PdbgHubInfo> vHubs;
            std::wstring               sRoot;
        };
        View Snapshot ( )
        {
            View v;
            P2PdbgSnapshot ( v.vHubs );
            const P2PdbgHubInfo *pRoot = nullptr;
            for ( const P2PdbgHubInfo& h : v.vHubs )
            {
                // Neither the debug hub nor an adapter hub that happens to
                // share the process is the application's root
                if ( h.sAddr == m_sAddr || h.sAddr == kAdapterAddr )
                    continue;
                if ( !pRoot || Depth ( h.sAddr ) <  Depth ( pRoot->sAddr ) ||
                     ( Depth ( h.sAddr ) == Depth ( pRoot->sAddr ) && h.nHubID < pRoot->nHubID ) )
                    pRoot = &h;
            }
            v.sRoot = pRoot ? pRoot->sAddr : m_sAddr;
            return v;
        }

        void OnHello ( )
        {
            const View v = Snapshot ( );
            // v1 adds break step, v2 image (always) and edit inject (opt-in, v2 §2)
            std::string sCap = Rec ( { "cap", "tree", "pumps", "watch", "decode" } );
            sCap.pop_back ( );
            if ( HoldsServed ( ) )                 sCap += "\tbreak\tstep";
            sCap += "\timage";
            if ( HoldsServed ( ) && WriteServed ( ) ) sCap += "\tedit";
            if ( WriteServed ( ) )                 sCap += "\tinject";
            sCap += '\n';
            Reply ( P2Pmsg_DbgHello,
                    { Rec ( { "hello", "kgn-attach", "2", std::to_string ( GetCurrentProcessId ( ) )
                            , U8 ( m_sExe ), U8 ( v.sRoot ) } )
                    , sCap } );
        }

        void OnTree ( )
        {
            const View v = Snapshot ( );
            std::set<std::wstring> setAddr;
            for ( const P2PdbgHubInfo& h : v.vHubs )
                setAddr.insert ( h.sAddr );

            // Links between listed hubs, once per pair
            std::vector<std::pair<std::wstring, std::wstring>> vLinks;
            std::set<std::pair<std::wstring, std::wstring>>    setSeen;
            std::map<std::wstring, std::vector<std::wstring>>  mapAdj;
            for ( const P2PdbgHubInfo& h : v.vHubs )
                for ( const std::wstring& p : h.vPeers )
                {
                    if ( p == h.sAddr || !setAddr.count ( p ) )
                        continue;
                    auto key = h.sAddr < p ? std::make_pair ( h.sAddr, p ) : std::make_pair ( p, h.sAddr );
                    if ( !setSeen.insert ( key ).second )
                        continue;
                    vLinks.emplace_back ( h.sAddr, p );
                    mapAdj[h.sAddr].push_back ( p );
                    mapAdj[p].push_back ( h.sAddr );
                }

            // Hops: breadth first from the root over those links; a hub the
            // links do not reach gets its address depth
            std::map<std::wstring, int> mapHops;
            std::vector<std::wstring>   vQ { v.sRoot };
            mapHops[v.sRoot] = 0;
            for ( size_t i = 0; i < vQ.size ( ); ++i )
                for ( const std::wstring& n : mapAdj[vQ[i]] )
                    if ( !mapHops.count ( n ) )
                    {
                        mapHops[n] = mapHops[vQ[i]] + 1;
                        vQ.push_back ( n );
                    }

            std::vector<const P2PdbgHubInfo*> vOrder;
            for ( const P2PdbgHubInfo& h : v.vHubs )
                vOrder.push_back ( &h );
            auto hops = [&] ( const P2PdbgHubInfo *h )
            {
                auto it = mapHops.find ( h->sAddr );
                return it != mapHops.end ( ) ? it->second : Depth ( h->sAddr );
            };
            std::stable_sort ( vOrder.begin ( ), vOrder.end ( ), [&] ( const P2PdbgHubInfo *a, const P2PdbgHubInfo *b )
            {
                const bool ra = a->sAddr == v.sRoot, rb = b->sAddr == v.sRoot;
                if ( ra != rb ) return ra;
                if ( hops ( a ) != hops ( b ) ) return hops ( a ) < hops ( b );
                return a->sAddr < b->sAddr;
            } );

            std::vector<std::string> vRecs;
            for ( const P2PdbgHubInfo *h : vOrder )
                vRecs.push_back ( Rec ( { "node", std::to_string ( h->nHubID ), U8 ( h->sAddr ), U8 ( h->sName )
                                        , h->sAddr == m_sAddr ? std::string ( "P2PeerDebug" )
                                                              : U8 ( ClassText ( h->sClass ) )
                                        , std::to_string ( hops ( h ) ) } ) );
            for ( const auto& l : vLinks )
                vRecs.push_back ( Rec ( { "link", U8 ( l.first ), U8 ( l.second ) } ) );
            Reply ( P2Pmsg_DbgTree, vRecs );
        }

        void OnPumps ( )
        {
            const View v = Snapshot ( );
            std::vector<std::string> vRecs;
            for ( const P2PdbgHubInfo& h : v.vHubs )
            {
                vRecs.push_back ( Rec ( { "hub", std::to_string ( h.nHubID ), U8 ( h.sAddr )
                                        , std::to_string ( h.nQueDepth ), std::to_string ( h.nAccepted )
                                        , std::to_string ( h.nHeld ), std::to_string ( h.nPumpsMax ) } ) );
                const bool bSelf = h.sAddr == m_sAddr;
                for ( const P2PdbgPumpInfo& p : h.vPumps )
                    vRecs.push_back ( Rec ( { "pump", std::to_string ( p.nPumpID ), std::to_string ( h.nHubID )
                                            , U8 ( h.sAddr ), U8 ( p.sName )
                                            , bSelf ? std::string ( "P2PeerDebug" ) : U8 ( p.sFunc )
                                            , std::to_string ( p.nDepth ), std::to_string ( p.nTimers )
                                            , "0" } ) );       // dispatched: not counted in v0
            }
            Reply ( P2Pmsg_DbgPumps, vRecs );
        }

        void OnWatch ( P2PeerMsg *pMsg )
        {
            std::string sArg;
            const size_t n = pMsg->DataSize ( );
            if ( n > 0 && n < 16 && pMsg->Data ( ) )
                sArg.assign ( pMsg->Data ( ), n );
            while ( !sArg.empty ( ) && ( sArg.back ( ) == '\n' || sArg.back ( ) == '\r' || sArg.back ( ) == '\0' ) )
                sArg.pop_back ( );
            if ( sArg == "1" || sArg == "2" )
            {
                if ( !StartWatch ( ) )
                {
                    Reply ( P2Pmsg_DbgWatch, { Rec ( { "error", "internal", "no memory for the traffic ring" } ) } );
                    return;
                }
                m_bImages = sArg == "2";            // v2 §3
                Reply ( P2Pmsg_DbgWatch, { Rec ( { "watching", sArg } ) } );
            }
            else if ( sArg == "0" )
            {
                StopWatch ( true );
                Reply ( P2Pmsg_DbgWatch, { Rec ( { "watching", "0" } ) } );
            }
            else
                Reply ( P2Pmsg_DbgWatch, { Rec ( { "error", "unknown", "DbgWatch takes 2, 1 or 0" } ) } );
        }

        void OnBye ( )
        {
            StopWatch ( true );
            ReleaseAll ( );                     // v1 §2
            Reply ( P2Pmsg_DbgBye, { Rec ( { "bye" } ) } );
            // Close the adapter's link once the reply has left. By its ID: the
            // accepted connection carries the service's peer address, so a
            // close by address would close the listener too
            if ( m_nAdapterCon )
            {
                m_nCloseCon = m_nAdapterCon;
                SetPITimer ( kByeCloseMs, kKeyClose );
            }
        }

        ///////////////////////////////////////////////////////////////
        //  v1: break, pause, resume, held, stops (debug-hub-v1.md §3, §4)
        static bool HoldsServed ( )
        {
            return g_holdMode.load ( std::memory_order_relaxed ) != HoldMode_Off;
        }

        static std::string Payload ( P2PeerMsg *pMsg )
        {
            const size_t n = pMsg ? pMsg->DataSize ( ) : 0;
            if ( n == 0 || n > kPayloadCap || !pMsg->Data ( ) )
                return std::string ( );
            return std::string ( pMsg->Data ( ), n );
        }

        //  v1 §2: in safe mode, no holds in a process with a serial or DMX
        //  connection. Returns "" when holds are allowed, else why not
        std::string Unsafe ( )
        {
            if ( g_holdMode.load ( std::memory_order_relaxed ) == HoldMode_Force )
                return std::string ( );
            std::vector<P2PdbgHubInfo> v;
            P2PdbgSnapshot ( v );
            for ( const P2PdbgHubInfo& h : v )
                if ( !h.vSerial.empty ( ) )
                    return "hub " + U8 ( h.sAddr ) + " has a serial or DMX512 connection to "
                         + U8 ( h.vSerial.front ( ) ) + "; a hold would stall that line"
                           " (P2P_DEBUG_HUB_HOLD=force allows it)";
            return std::string ( );
        }

        void OnBreak ( P2PeerMsg *pMsg )
        {
            std::set<std::wstring> setTopics;
            for ( const auto& r : Records ( Payload ( pMsg ) ) )
                if ( r.size ( ) >= 2 && r[0] == "bp" && !r[1].empty ( ) )
                    setTopics.insert ( W ( r[1] ) );
            if ( !setTopics.empty ( ) )
            {
                const std::string sWhy = Unsafe ( );
                if ( !sWhy.empty ( ) )
                {
                    Reply ( P2Pmsg_DbgBreak, { Rec ( { "error", "unsafe", sWhy } ) } );
                    return;
                }
            }
            const size_t n = setTopics.size ( );
            {
                HoldState& s = Holds ( );
                std::lock_guard<std::mutex> lk ( s.mx );
                s.setBreak.swap ( setTopics );
                HoldGate ( s );
            }
            Reply ( P2Pmsg_DbgBreak, { Rec ( { "armed", std::to_string ( n ) } ) } );
            ArmTick ( );
        }

        void OnPause ( )
        {
            const std::string sWhy = Unsafe ( );
            if ( !sWhy.empty ( ) )
            {
                Reply ( P2Pmsg_DbgPause, { Rec ( { "error", "unsafe", sWhy } ) } );
                return;
            }
            {
                HoldState& s = Holds ( );
                std::lock_guard<std::mutex> lk ( s.mx );
                s.bPause = true;
                HoldGate ( s );
            }
            Reply ( P2Pmsg_DbgPause, { Rec ( { "pausing", "1" } ) } );
            ArmTick ( );
        }

        void OnResume ( P2PeerMsg *pMsg )
        {
            const auto v = Records ( Payload ( pMsg ) );
            const std::vector<std::string> r = v.empty ( ) ? std::vector<std::string> ( ) : v.front ( );
            const std::string sMode   = r.size ( ) >= 1 ? r[0] : std::string ( );
            const std::string sThread = r.size ( ) >= 2 ? r[1] : std::string ( );
            unsigned long nThread = 0;
            if ( sThread != "all" && !sThread.empty ( ) )
            {
                char *pEnd = nullptr;
                nThread = std::strtoul ( sThread.c_str ( ), &pEnd, 10 );
                if ( !pEnd || *pEnd || nThread == 0 )
                {
                    Reply ( P2Pmsg_DbgResume, { Rec ( { "error", "unknown", "no thread '" + sThread + "'" } ) } );
                    return;
                }
            }
            unsigned n = 0;
            std::string sErr;
            {
                HoldState& s = Holds ( );
                std::lock_guard<std::mutex> lk ( s.mx );
                auto it = nThread ? s.mapHeld.find ( nThread ) : s.mapHeld.end ( );
                const bool bHeld = it != s.mapHeld.end ( ) && it->second->resume == Resume_None;
                if ( sMode == "continue" && sThread == "all" )
                {
                    s.bPause = false;
                    s.setStep.clear ( );
                    for ( auto& kv : s.mapHeld )
                        if ( kv.second->resume == Resume_None )
                        {
                            kv.second->resume = Resume_Continue;
                            ++n;
                        }
                }
                else if ( sMode == "continue" && nThread )
                {
                    s.setStep.erase ( nThread );
                    if ( bHeld )
                    {
                        it->second->resume = Resume_Continue;
                        n = 1;
                    }
                }
                else if ( sMode == "step" && nThread )
                {
                    if ( bHeld )
                    {
                        it->second->resume = Resume_Step;
                        n = 1;
                    }
                    else
                        sErr = "thread " + sThread + " is not held";
                }
                else
                    sErr = "DbgResume takes 'continue all', 'continue <thread>' or 'step <thread>'";
                HoldGate ( s );
                s.cv.notify_all ( );
            }
            if ( !sErr.empty ( ) )
                Reply ( P2Pmsg_DbgResume, { Rec ( { "error", "unknown", sErr } ) } );
            else
                Reply ( P2Pmsg_DbgResume, { Rec ( { "resumed", std::to_string ( n ) } ) } );
        }

        //  A copy of one hold, taken under the lock, formatted outside it
        struct HeldCopy
        {
            unsigned long long         nHold   = 0;
            unsigned long              nThread = 0;
            unsigned long              nHub    = 0;
            unsigned char              act     = 0;
            int                        reason  = Hold_None;
            std::wstring               sTopic;
            std::vector<unsigned char> vImage;
            unsigned                   cbFull  = 0;
        };
        static HeldCopy Copy ( const Held& h )
        {
            HeldCopy c;
            c.nHold   = h.nHold;
            c.nThread = h.nThread;
            c.nHub    = h.nHub;
            c.act     = h.act;
            c.reason  = h.reason;
            c.sTopic  = h.sTopic;
            c.vImage  = h.vImage;
            c.cbFull  = h.cbFull;
            return c;
        }

        static const char* ReasonText ( int r )
        {
            switch ( r )
            {
            case Hold_Break: return "break";
            case Hold_Pause: return "pause";
            case Hold_Step:  return "step";
            default:         return "unknown";
            }
        }

        //  A stop or held record (v1 §4)
        std::string FormatHeld ( const char *pszKind, const HeldCopy& h )
        {
            std::wstring sTopic = h.sTopic, sSrc, sDst, sFields;
            if ( !h.vImage.empty ( ) )
            {
                try
                {
                    P2PeerMsg oMsg ( *reinterpret_cast<const VBListIOmage*> ( h.vImage.data ( ) ) );
                    LPCTNAM pName = oMsg.c_name ( );
                    if ( pName ) sTopic = pName;
                    P2PaddrSTR p = oMsg.GetSource ( );
                    if ( p ) sSrc = p;
                    p = oMsg.GetDestin ( );
                    if ( p ) sDst = p;
                    sFields = DecodeFields ( oMsg, kHeldFieldsCap );
                }
                catch ( ... )
                {
                    sFields = L"@error:blob=" + std::to_wstring ( h.cbFull ) + L" bytes";
                }
            }
            else if ( h.cbFull )
                sFields = L"@trunc:blob=" + std::to_wstring ( h.cbFull ) + L" bytes";
            else
                sFields = L"@error:blob=0 bytes";
            return Rec ( { pszKind, std::to_string ( h.nHold ), std::to_string ( h.nThread )
                         , U8 ( HubAddr ( h.nHub ) ), ActionText ( h.act ), ReasonText ( h.reason )
                         , U8 ( sSrc ), U8 ( sDst ), U8 ( sTopic ), U8 ( sFields ) } );
        }

        void OnHeld ( )
        {
            std::vector<HeldCopy> v;
            bool bPause = false;
            {
                HoldState& s = Holds ( );
                std::lock_guard<std::mutex> lk ( s.mx );
                bPause = s.bPause;
                for ( const auto& kv : s.mapHeld )
                    if ( kv.second->resume == Resume_None )
                        v.push_back ( Copy ( *kv.second ) );
            }
            std::vector<std::string> vRecs { Rec ( { "pausing", bPause ? "1" : "0" } ) };
            for ( const HeldCopy& h : v )
                vRecs.push_back ( FormatHeld ( "held", h ) );
            Reply ( P2Pmsg_DbgHeld, vRecs );
        }

        ///////////////////////////////////////////////////////////////
        //  v2: edit and inject (debug-hub-v2.md §4, §5)
        static bool WriteServed ( )
        {
            return g_bWrite.load ( std::memory_order_relaxed );
        }

        void OnEdit ( P2PeerMsg *pMsg )
        {
            auto fail = [&] ( const std::string& code, const std::string& text )
            {
                Reply ( P2Pmsg_DbgEdit, { Rec ( { "error", code, text } ) } );
            };
            unsigned long long nHold = 0;
            std::vector<EditOp> vOps;
            for ( const auto& r : Records ( Payload ( pMsg ) ) )
            {
                if ( r.size ( ) < 4 || r[0] != "set" )
                    return fail ( "badvalue", "DbgEdit takes 'set <hold> <path> <value>' records" );
                char *pEnd = nullptr;
                const unsigned long long n = std::strtoull ( r[1].c_str ( ), &pEnd, 10 );
                if ( !pEnd || *pEnd || n == 0 || ( nHold && n != nHold ) )
                    return fail ( "badvalue", "one DbgEdit edits one hold; bad hold '" + r[1] + "'" );
                nHold = n;
                vOps.push_back ( { W ( r[2] ), r[3] } );
            }
            if ( vOps.empty ( ) )
                return fail ( "badvalue", "DbgEdit has no 'set' record" );

            // The held image, copied under the lock
            std::vector<unsigned char> vImage;
            unsigned cbFull = 0;
            {
                HoldState& s = Holds ( );
                std::lock_guard<std::mutex> lk ( s.mx );
                const Held *h = FindHold ( s, nHold );
                if ( !h )
                    return fail ( "notheld", "hold " + std::to_string ( nHold ) + " is not held" );
                vImage = h->vImage;
                cbFull = h->cbFull;
            }
            if ( vImage.empty ( ) )
                return fail ( "toolarge", "the held message is " + std::to_string ( cbFull )
                                          + " bytes, over the 64 KB a hold copies" );

            // All or none, on a copy (v2 §4)
            std::vector<unsigned char> vEdited;
            std::wstring sFields;
            try
            {
                P2PeerMsg oCopy ( *reinterpret_cast<const VBListIOmage*> ( vImage.data ( ) ) );
                for ( const EditOp& op : vOps )
                {
                    EditErr e;
                    if ( !ApplyEdit ( oCopy, op, e ) )
                        return fail ( e.code, U8 ( op.sPath ) + ": " + e.text );
                }
                std::vector<unsigned char> v ( kHeldImageCap );
                unsigned cbCopied = 0;
                const unsigned cb = CopyImage ( &oCopy, v.data ( ), v.size ( ), cbCopied );
                if ( !cbCopied || cbCopied != cb )
                    return fail ( "toolarge", "the edited message is over 64 KB" );
                v.resize ( cbCopied );
                vEdited.swap ( v );
                sFields = DecodeFields ( oCopy, kHeldFieldsCap );
            }
            catch ( ... )
            {
                return fail ( "badvalue", "the held image could not be rebuilt" );
            }

            {
                HoldState& s = Holds ( );
                std::lock_guard<std::mutex> lk ( s.mx );
                Held *h = FindHold ( s, nHold );
                if ( !h )
                    return fail ( "notheld", "hold " + std::to_string ( nHold ) + " was resumed meanwhile" );
                h->vImage.swap ( vEdited );
                h->cbFull = (unsigned)h->vImage.size ( );
                h->vEdits.insert ( h->vEdits.end ( ), vOps.begin ( ), vOps.end ( ) );
            }
            Reply ( P2Pmsg_DbgEdit, { Rec ( { "edited", std::to_string ( nHold ), U8 ( sFields ) } ) } );
        }

        //  The held entry with this hold number, still held. Under Holds().mx
        static Held* FindHold ( HoldState& s, unsigned long long nHold )
        {
            for ( auto& kv : s.mapHeld )
                if ( kv.second->nHold == nHold && kv.second->resume == Resume_None )
                    return kv.second;
            return nullptr;
        }

        //  Posts pMsg to the pump of the in-process hub nHubID (its own pump
        //  has the hub's ID). From a worker thread: PostP2Pmsg refuses a post
        //  from one hub's pump to another hub's, and this runs on the debug
        //  hub's pump. The worker only enqueues, so the join is short. On a
        //  refusal PostP2Pmsg has already released the message
        static bool PostToHub ( P2PeerMsg *pNew, unsigned long nHubID )
        {
            bool bOk = false;
            std::thread t ( [&] ( )
            {
                try
                {
                    PostP2Pmsg ( pNew, (P2PumpID)nHubID );
                    bOk = true;
                }
                catch ( ... ) { }
            } );
            t.join ( );
            return bOk;
        }

        void OnInject ( P2PeerMsg *pMsg )
        {
            const size_t cbReq = pMsg ? pMsg->DataSize ( ) : 0;
            if ( cbReq > kPayloadCap )
            {
                Reply ( P2Pmsg_DbgInject, { Rec ( { "error", "toolarge", "the request is over "
                                                    + std::to_string ( kPayloadCap ) + " bytes" } ) } );
                return;
            }
            unsigned n = 0;
            auto fail = [&] ( const std::string& code, const std::string& text )
            {
                Reply ( P2Pmsg_DbgInject, { Rec ( { "error", code, text + " (" + std::to_string ( n )
                                                    + " posted before it)" } ) } );
            };
            const auto vRecs = Records ( Payload ( pMsg ) );
            if ( vRecs.empty ( ) )
                return fail ( "badvalue", "DbgInject has no 'inject' record" );
            std::vector<P2PdbgHubInfo> vHubs;
            P2PdbgSnapshot ( vHubs );
            for ( const auto& r : vRecs )
            {
                if ( r.size ( ) < 7 || r[0] != "inject" )
                    return fail ( "badvalue", "DbgInject takes 'inject <kind> <hub> <src> <dst> <topic> <data>' records" );
                const std::string& sKind = r[1];
                std::wstring sHub = W ( r[2] );
                const std::wstring sSrc = W ( r[3] ), sDst = W ( r[4] ), sTopic = W ( r[5] );
                const std::string& sData = r[6];
                P2PeerMsg *pNew = nullptr;
                if ( sKind == "image" )
                {
                    std::vector<unsigned char> v;
                    if ( !UnHex ( sData, v ) || v.size ( ) < 16 )
                        return fail ( "badvalue", "inject image takes a message image in hex" );
                    // As P2Peerio::RecvP2PeerMsg: a new[] buffer the message adopts
                    // on success; on a refusal it is still ours
                    char *pBuf = new char[v.size ( ) + 4];
                    std::memcpy ( pBuf, v.data ( ), v.size ( ) );
                    try
                    {
                        pNew = new P2PeerMsg ( (VBListIOmage*)pBuf, (VBLsize)v.size ( ) );
                    }
                    catch ( ... )
                    {
                        delete[] pBuf;           // the walk detached it: still ours
                        return fail ( "badvalue", "the image failed the frame checks" );
                    }
                    //  Adopted now: refused by deleting the message, which frees
                    //  the buffer once (refer the image constructor's notes)
                    if ( !pNew->IsPrefixValid ( ) )
                    {
                        delete pNew;
                        return fail ( "badvalue", "the image has no message prefix" );
                    }
                    try
                    {
                        LPCTNAM pName = pNew->c_name ( );
                        if ( !sTopic.empty ( ) && ( !pName || sTopic != pName ) )
                        {
                            delete pNew;
                            return fail ( "badvalue", "inject image keeps the image's topic; leave topic empty" );
                        }
                        if ( !sDst.empty ( ) ) pNew->SetDestin ( sDst.c_str ( ) );
                        if ( !sSrc.empty ( ) ) pNew->SetSource ( sSrc.c_str ( ) );
                        if ( sHub.empty ( ) && pNew->GetDestin ( ) )
                            sHub = pNew->GetDestin ( );
                    }
                    catch ( ... )
                    {
                        delete pNew;
                        return fail ( "badvalue", "the image's addresses could not be set" );
                    }
                }
                else if ( sKind == "text" || sKind == "hex" )
                {
                    if ( sHub.empty ( ) ) sHub = sDst;
                    if ( sHub.empty ( ) || sTopic.empty ( ) )
                        return fail ( "badvalue", "inject " + sKind + " needs a hub (or dst) and a topic" );
                    std::vector<unsigned char> v;
                    if ( sKind == "text" )
                    {
                        const std::wstring w = W ( sData );
                        const size_t cb = ( w.size ( ) + 1 ) * sizeof ( wchar_t );
                        v.resize ( cb );
                        std::memcpy ( v.data ( ), w.c_str ( ), cb );
                    }
                    else if ( !UnHex ( sData, v ) )
                        return fail ( "badvalue", "inject hex takes hex bytes" );
                    const std::wstring sFrom = sSrc.empty ( ) ? m_sAddr : sSrc;
                    const std::wstring sTo   = sDst.empty ( ) ? sHub : sDst;
                    try
                    {
                        pNew = new P2PeerMsg ( sFrom.c_str ( ), sTo.c_str ( ), sTopic.c_str ( )
                                             , v.empty ( ) ? nullptr : (const void*)v.data ( ), (P2Psize_t)v.size ( ) );
                    }
                    catch ( ... )
                    {
                        return fail ( "badvalue", "the message could not be built" );
                    }
                }
                else
                    return fail ( "badvalue", "inject kind is image, text or hex, not '" + sKind + "'" );

                // The hub it goes to: in this process, and not the debug hub
                unsigned long nHubID = 0;
                for ( const P2PdbgHubInfo& h : vHubs )
                    if ( h.sAddr == sHub && h.sAddr != m_sAddr && h.sAddr != kAdapterAddr )
                    {
                        nHubID = h.nHubID;
                        break;
                    }
                if ( !nHubID )
                {
                    delete pNew;
                    return fail ( "badvalue", "no hub '" + U8 ( sHub ) + "' in this process to post to" );
                }
                if ( !PostToHub ( pNew, nHubID ) )
                    return fail ( "internal", "hub '" + U8 ( sHub ) + "' refused the message (its queue is full or it is closing)" );
                ++n;
            }
            Reply ( P2Pmsg_DbgInject, { Rec ( { "injected", std::to_string ( n ) } ) } );
        }

        //  Pushes a DbgStop for every hold not reported yet (v1 §4)
        void ReportStops ( )
        {
            if ( !m_nAdapterCon )
                return;
            std::vector<HeldCopy> v;
            {
                HoldState& s = Holds ( );
                std::lock_guard<std::mutex> lk ( s.mx );
                for ( auto& kv : s.mapHeld )
                    if ( !kv.second->bReported && kv.second->resume == Resume_None )
                    {
                        kv.second->bReported = true;
                        v.push_back ( Copy ( *kv.second ) );
                    }
            }
            std::sort ( v.begin ( ), v.end ( ), [] ( const HeldCopy& a, const HeldCopy& b ) { return a.nHold < b.nHold; } );
            std::string sBatch;
            for ( const HeldCopy& h : v )
            {
                std::string sRec;
                try { sRec = FormatHeld ( "stop", h ); } catch ( ... ) { continue; }
                if ( !sBatch.empty ( ) && sBatch.size ( ) + sRec.size ( ) > kPayloadCap )
                {
                    Send ( P2Pmsg_DbgStop, sBatch );
                    sBatch.clear ( );
                }
                if ( sRec.size ( ) <= kPayloadCap )
                    sBatch += sRec;
            }
            if ( !sBatch.empty ( ) )
                Send ( P2Pmsg_DbgStop, sBatch );
        }

        static void ReleaseAll ( )
        {
            HoldState& s = Holds ( );
            std::lock_guard<std::mutex> lk ( s.mx );
            ReleaseAllLocked ( s );
        }

        bool StartWatch ( )
        {
            if ( m_bWatching )
                return true;
            Ring *r = g_ring.load ( std::memory_order_acquire );
            if ( !r )
            {
                try { r = new Ring ( ); } catch ( ... ) { return false; }
                g_ring.store ( r, std::memory_order_release );
            }
            Drain ( true );                     // whatever an earlier watch left
            g_dropped.store ( 0, std::memory_order_relaxed );
            m_nSeq      = 0;
            m_bWatching = true;
            g_dbgWatchers.fetch_or ( P2PdbgGate_Watch, std::memory_order_release );
            ArmTick ( );
            return true;
        }

        void StopWatch ( bool bFlush )
        {
            if ( !m_bWatching )
                return;
            g_dbgWatchers.fetch_and ( ~P2PdbgGate_Watch, std::memory_order_release );
            m_bWatching = false;
            if ( bFlush )
                Drain ( false );                // what was seen before the stop
            m_bImages = false;
        }

        //  Takes every published slot; formats and sends unless bDiscard
        void Drain ( bool bDiscard )
        {
            Ring *r = g_ring.load ( std::memory_order_acquire );
            if ( !r )
                return;
            std::string sBatch;
            auto flush = [&] ( )
            {
                if ( !sBatch.empty ( ) )
                    Send ( P2Pmsg_DbgTraffic, sBatch );
                sBatch.clear ( );
            };
            auto add = [&] ( const std::string& sRec )
            {
                if ( sBatch.size ( ) + sRec.size ( ) > kPayloadCap )
                    flush ( );
                if ( sRec.size ( ) <= kPayloadCap )
                    sBatch += sRec;
            };

            for ( ;; )
            {
                Slot& s = r->slots[r->deq & kRingMask];
                if ( s.seq.load ( std::memory_order_acquire ) != r->deq + 1 )
                    break;
                if ( !bDiscard )
                {
                    std::string sRec;
                    try { sRec = Format ( s ); } catch ( ... ) { sRec.clear ( ); }
                    if ( !sRec.empty ( ) )
                        add ( sRec );
                }
                s.seq.store ( r->deq + kRingSize, std::memory_order_release );
                ++r->deq;
            }
            const unsigned long long nDropped = g_dropped.exchange ( 0, std::memory_order_relaxed );
            if ( !bDiscard && nDropped )
                add ( Rec ( { "dropped", std::to_string ( nDropped ) } ) );
            flush ( );
        }

        std::wstring HubAddr ( unsigned long nHubID )
        {
            auto it = m_mapHubAddr.find ( nHubID );
            if ( it != m_mapHubAddr.end ( ) )
                return it->second;
            std::vector<P2PdbgHubInfo> v;
            P2PdbgSnapshot ( v );
            for ( const P2PdbgHubInfo& h : v )
                m_mapHubAddr[h.nHubID] = h.sAddr;
            it = m_mapHubAddr.find ( nHubID );
            if ( it != m_mapHubAddr.end ( ) )
                return it->second;
            return m_mapHubAddr[nHubID] = std::wstring ( );
        }

        //  One msg record, or "" for an event that is not reported
        std::string Format ( Slot& s )
        {
            std::wstring sTopic = s.topic, sSrc, sDst, sFields;
            if ( s.cbImage && s.cbImage == s.cbFull )
            {
                P2PeerMsg oMsg ( *reinterpret_cast<const VBListIOmage*> ( s.image ) );
                LPCTNAM pName = oMsg.c_name ( );
                if ( pName ) sTopic = pName;
                P2PaddrSTR p = oMsg.GetSource ( );
                if ( p ) sSrc = p;
                p = oMsg.GetDestin ( );
                if ( p ) sDst = p;
                sFields = DecodeFields ( oMsg );
            }
            else if ( s.cbFull )
                sFields = L"@trunc:blob=" + std::to_wstring ( s.cbFull ) + L" bytes";
            else
                sFields = L"@error:blob=0 bytes";

            // Never report the debug hub's own traffic (spec §2)
            if ( IsDbgTopic ( sTopic.c_str ( ) ) || sSrc == m_sAddr || sDst == m_sAddr )
                return std::string ( );

            if ( m_bImages )                    // v2 §3: the image, when the ring kept all of it
                return Rec ( { "msg", std::to_string ( ++m_nSeq ), U8 ( HubAddr ( s.hub ) ), ActionText ( s.act )
                             , U8 ( sSrc ), U8 ( sDst ), U8 ( sTopic ), U8 ( sFields ), U8 ( s.note )
                             , s.cbImage && s.cbImage == s.cbFull ? HexA ( s.image, s.cbImage ) : std::string ( ) } );
            return Rec ( { "msg", std::to_string ( ++m_nSeq ), U8 ( HubAddr ( s.hub ) ), ActionText ( s.act )
                         , U8 ( sSrc ), U8 ( sDst ), U8 ( sTopic ), U8 ( sFields ), U8 ( s.note ) } );
        }

        std::wstring                         m_sAddr;
        std::wstring                         m_sExe;
        P2PconID                             m_nAdapterCon = 0;
        P2PconID                             m_nCloseCon   = 0;
        bool                                 m_bWatching   = false;
        bool                                 m_bImages     = false;     // DbgWatch 2
        bool                                 m_bTickArmed  = false;
        unsigned long long                   m_nSeq        = 0;
        std::map<unsigned long, std::wstring> m_mapHubAddr;
    };

    P2PdbgHub *g_pHub     = nullptr;
    HANDLE     g_hThread  = nullptr;
    bool       g_bWsa     = false;

    void NotStarted ( const std::string& sReason )
    {
        std::fprintf ( stderr, "P2P_DEBUG_HUB: not started: %s\n", sReason.c_str ( ) );
        std::fflush  ( stderr );
    }

    bool Env ( const wchar_t *pszName, std::wstring& sOut )
    {
        wchar_t buf[1024];
        const DWORD n = GetEnvironmentVariableW ( pszName, buf, (DWORD)(sizeof(buf) / sizeof(buf[0])) );
        if ( n == 0 || n >= sizeof(buf) / sizeof(buf[0]) )
            return false;
        sOut.assign ( buf, n );
        return true;
    }

    void TearDown ( )
    {
        // v1 §2: every held pump resumes before the debug hub goes, and no
        // new hold starts. Bounded: a pump that does not leave its hold in
        // kHoldDrainMs (it cannot, short of a hang elsewhere) is not waited for
        {
            HoldState& s = Holds ( );
            std::unique_lock<std::mutex> lk ( s.mx );
            s.bClosing = true;
            ReleaseAllLocked ( s );
            s.cv.wait_for ( lk, std::chrono::milliseconds ( kHoldDrainMs )
                          , [&] { return s.mapHeld.empty ( ); } );
        }
        g_dbgWatchers.store ( 0, std::memory_order_release );
        g_hubID.store ( 0, std::memory_order_relaxed );
        if ( g_pHub )
        {
            g_pHub->CloseHub ( );
            if ( g_hThread )
                WaitForSingleObject ( g_hThread, 5000 );
            delete g_pHub;
            g_pHub = nullptr;
        }
        if ( g_hThread )
        {
            CloseHandle ( g_hThread );
            g_hThread = nullptr;
        }
        if ( g_bWsa )
        {
            WSACleanup ( );
            g_bWsa = false;
        }
    }
}

///////////////////////////////////////////////////////////////////////
//  The hook body (spec §3). Reached only once g_dbgWatchers is non-zero
namespace
{
    void TapWatch ( P2PdbgAction eAction, unsigned long nHubID, P2PeerMsg *pMsg
                  , P2PeerCon *pConNext, LPCTNAM pName );
}

void
P2PdbgTap ( P2PdbgAction eAction, unsigned long nHubID, P2PeerMsg *pMsg, P2PeerCon *pConNext )
{
    if ( !pMsg || nHubID == g_hubID.load ( std::memory_order_relaxed ) )
      return;

    // The debug hub's own topics are filtered HERE as well as at the drain:
    // an adapter hub in this process would otherwise see its own DbgTraffic
    // reported, and that report reported, for as long as it watched.
    // c_name() reads the stored name in place - it is not one of the
    // accessors that allocate on the message's heap
    LPCTNAM pName = 0;
    try { pName = pMsg->c_name ( ); } catch ( ... ) { return; }
    if ( IsDbgTopic ( pName ) )
      return;

    const int nGate = g_dbgWatchers.load ( std::memory_order_relaxed );
    if ( nGate & P2PdbgGate_Watch )
      TapWatch ( eAction, nHubID, pMsg, pConNext, pName );
    // v1 §1: dispatches only; a route is shown, never held
    if ( ( nGate & P2PdbgGate_Hold ) && eAction != P2PdbgAct_Route )
    {
      try { HoldPoint ( (unsigned char)eAction, nHubID, pMsg, pName ); } catch ( ... ) { }
    }
}

namespace
{
void
TapWatch ( P2PdbgAction eAction, unsigned long nHubID, P2PeerMsg *pMsg, P2PeerCon *pConNext, LPCTNAM pName )
{
    Ring *r = g_ring.load ( std::memory_order_acquire );
    if ( !r )
      return;

    // Claim a slot
    size_t pos = r->enq.load ( std::memory_order_relaxed );
    Slot  *s   = nullptr;
    for ( ;; )
    {
      s = &r->slots[pos & kRingMask];
      const size_t   seq = s->seq.load ( std::memory_order_acquire );
      const intptr_t dif = (intptr_t)seq - (intptr_t)pos;
      if ( dif == 0 )
      {
        if ( r->enq.compare_exchange_weak ( pos, pos + 1, std::memory_order_relaxed ) )
          break;
      }
      else if ( dif < 0 )
      {
        g_dropped.fetch_add ( 1, std::memory_order_relaxed );
        return;
      }
      else
        pos = r->enq.load ( std::memory_order_relaxed );
    }

    // Fill it: the header, then a copy of the message image (bounded)
    s->act     = (unsigned char)eAction;
    s->hub     = nHubID;
    s->cbImage = 0;
    s->cbFull  = 0;
    s->note[0] = 0;
    wcsncpy_s ( s->topic, pName ? pName : L"", _TRUNCATE );
    try
    {
      if ( pConNext )
      {
        const P2Paddr oNext = pConNext->CopyP2Paddress ( );
        wcsncpy_s ( s->note, oNext.c_wstr ( ) ? oNext.c_wstr ( ) : L"", _TRUNCATE );
      }
    }
    catch ( ... ) { }
    // The image (bounded), refer CopyImage
    s->cbFull = CopyImage ( pMsg, s->image, kImageCap, s->cbImage );

    // Publish
    s->seq.store ( pos + 1, std::memory_order_release );
}
}

///////////////////////////////////////////////////////////////////////
//  Activation (spec §1)
void
P2PdbgStartup ( )
{
    std::wstring sPort;
    if ( !Env ( L"P2P_DEBUG_HUB_PORT", sPort ) )
      return;                                   // unset: off, nothing listens
    if ( g_pHub )
      return;

    try
    {
      wchar_t *pEnd = nullptr;
      const long nPort = wcstol ( sPort.c_str ( ), &pEnd, 10 );
      if ( !pEnd || *pEnd || nPort < 1 || nPort > 32767 )
      {
        NotStarted ( "P2P_DEBUG_HUB_PORT=" + U8 ( sPort ) + " is not a port in 1-32767" );
        return;
      }

      std::wstring sSec;
      if ( !Env ( L"P2P_DEBUG_HUB_SEC", sSec ) || sSec.empty ( ) )
      {
        NotStarted ( "P2P_DEBUG_HUB_SEC is not set" );
        return;
      }
      while ( !sSec.empty ( ) && ( sSec.back ( ) == L'\\' || sSec.back ( ) == L'/' ) )
        sSec.pop_back ( );

      wchar_t szExe[MAX_PATH] = { 0 };
      GetModuleFileNameW ( NULL, szExe, MAX_PATH );
      const std::wstring sExe = szExe;

      std::wstring sAddr;
      if ( !Env ( L"P2P_DEBUG_HUB_ADDR", sAddr ) || sAddr.empty ( ) )
      {
        std::wstring sStem = sExe.substr ( sExe.find_last_of ( L"\\/" ) + 1 );
        const size_t nDot  = sStem.rfind ( L'.' );
        if ( nDot != std::wstring::npos )
          sStem.resize ( nDot );
        sAddr = sStem + L".Debug";
      }

      std::wstring sBind;
      if ( !Env ( L"P2P_DEBUG_HUB_BIND", sBind ) || sBind.empty ( ) )
        sBind = L"127.0.0.1";

      // v1 §2
      std::wstring sHold;
      int nHoldMode = HoldMode_Safe;
      if ( Env ( L"P2P_DEBUG_HUB_HOLD", sHold ) && !sHold.empty ( ) )
      {
        if      ( sHold == L"force" ) nHoldMode = HoldMode_Force;
        else if ( sHold == L"off"   ) nHoldMode = HoldMode_Off;
        else if ( sHold != L"safe"  )
        {
          std::fprintf ( stderr, "P2P_DEBUG_HUB: P2P_DEBUG_HUB_HOLD=%s is not safe, force or off; using safe\n"
                       , U8 ( sHold ).c_str ( ) );
          std::fflush  ( stderr );
        }
      }
      g_holdMode.store ( nHoldMode, std::memory_order_relaxed );
      // v2 §2: edit and inject only when asked for
      std::wstring sWrite;
      g_bWrite.store ( Env ( L"P2P_DEBUG_HUB_WRITE", sWrite ) && sWrite == L"1", std::memory_order_relaxed );
      g_sDbgAddr = sAddr;
      {
        HoldState& s = Holds ( );
        std::lock_guard<std::mutex> lk ( s.mx );
        s.bClosing = false;
      }

      WSADATA oWsa;
      if ( WSAStartup ( MAKEWORD(2,2), &oWsa ) != 0 )
      {
        NotStarted ( "WSAStartup failed" );
        return;
      }
      g_bWsa = true;

      g_pHub = new P2PdbgHub ( sAddr.c_str ( ), sExe );

      const std::string sKey   = U8 ( sSec + L"\\debug.key" );
      const std::string sAllow = U8 ( sSec + L"\\allow.txt" );
      p2pcng::IdResult eId = g_pHub->ProvisionAuth ( sKey.c_str ( ) );
      if ( eId != p2pcng::IdOk )
      {
        NotStarted ( sKey + ": " + p2pcng::IdResultText ( eId ) );
        TearDown ( );
        return;
      }
      eId = g_pHub->SetAllowList ( sAllow.c_str ( ) );
      if ( eId != p2pcng::IdOk )
      {
        NotStarted ( sAllow + ": " + p2pcng::IdResultText ( eId ) );
        TearDown ( );
        return;
      }
      g_pHub->RequireAuth       ( true  );
      g_pHub->RequireRevocation ( false );
      g_pHub->RequireSeal       ( false );
      const p2pauth::ArmResult eArm = g_pHub->AuthArm ( );
      if ( eArm != p2pauth::ArmOk )
      {
        NotStarted ( std::string ( "authentication cannot arm: " ) + p2pauth::AuthArmText ( eArm ) );
        TearDown ( );
        return;
      }

      g_hThread = g_pHub->SpawnHub ( );
      if ( !g_hThread )
      {
        NotStarted ( "SpawnHub failed" );
        TearDown ( );
        return;
      }
      g_hubID.store ( (unsigned long)g_pHub->GetHubID ( ), std::memory_order_relaxed );

      P2PeerConWsa *pSvc = P2PeerConWsa::ServiceFactory ( kAdapterAddr, (short)nPort );
      if ( !pSvc )
      {
        NotStarted ( "ServiceFactory failed" );
        TearDown ( );
        return;
      }
      pSvc->SetMaxAccepted ( 1 );
      if ( sBind == L"0.0.0.0" )
        pSvc->SetListenScope ( P2PeerConScope_Any );
      else if ( sBind == L"127.0.0.1" || sBind == L"::1" || sBind == L"localhost" )
        pSvc->SetListenScope ( P2PeerConScope_Loopback );
      else
        pSvc->SetListenScope ( P2PeerConScope_Address, sBind.c_str ( ) );
      if ( !g_pHub->PostP2PeerCon ( pSvc ) )
      {
        //  pSvc is already gone: a refused connection is destroyed by the
        //  post.  Deleting it here freed it twice, until 4.1.0
        NotStarted ( "the service connection was refused by the hub" );
        TearDown ( );
        return;
      }
    }
    catch ( ... )
    {
      NotStarted ( "exception during startup" );
      try { TearDown ( ); } catch ( ... ) { }
    }
}

void
P2PdbgCleanup ( )
{
    try { TearDown ( ); } catch ( ... ) { }
}

#endif // P2P_DEBUG_HUB
