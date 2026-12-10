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
//  P2PeerDebug.cpp - the in-process debug hub (debug-hub-v0). Refer
//  P2PeerDebug.h and TargetcoreTools/docs/debug-hub-v0.md, which is the
//  contract: the record grammar, the message IDs and the activation variables
//  all come from there and change there first.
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
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <map>
#include <memory>
#include <set>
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

    //  The seven debug-hub topics. Their traffic is never reported (spec §2)
    bool IsDbgTopic ( const wchar_t *p )
    {
        if ( !p || p[0] != L'D' || p[1] != L'b' || p[2] != L'g' )
            return false;
        static const wchar_t *k[] = { P2Pmsg_DbgHello, P2Pmsg_DbgTree, P2Pmsg_DbgPumps
                                    , P2Pmsg_DbgWatch, P2Pmsg_DbgBye,  P2Pmsg_DbgReply
                                    , P2Pmsg_DbgTraffic };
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

    void Walk ( P3PmsgItem& oItem, const std::wstring& sPrefix, std::wstring& out, int nDepth )
    {
        if ( nDepth > 16 || out.size ( ) > kFieldsCap )
            return;
        P3PmsgCurs oCurs ( oItem );
        for ( int i = 0; out.size ( ) <= kFieldsCap && oCurs.Goto ( i ); ++i )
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
                Walk ( oCurs.r_item ( ), sPath, out, nDepth + 1 );
        }
    }

    //  The "fields" value of a msg record (spec §2)
    std::wstring DecodeFields ( P2PeerMsg& oMsg )
    {
        std::wstring out;
        P3PmsgItem& oData = oMsg.r_datn ( );
        P3PmsgData& oOwn  = oData.r_data ( );
        const UCHAR t     = oOwn.DataType ( );
        if ( IsBlobType ( t ) )
            out = L"@raw:blob=" + FieldEsc ( ValueText ( oOwn, kRawHexMax ) );
        else if ( t != VBLockData_NULL )
            Append ( out, L"@data", oOwn, kBlobHead );
        Walk ( oData, L"", out, 0 );
        if ( out.size ( ) > kFieldsCap )
        {
            out.resize ( kFieldsCap - 1 );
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
                    {
                        Drain ( false );
                        ArmTick ( );
                    }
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
                m_nAdapterCon = 0;
            }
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
            Reply ( P2Pmsg_DbgHello,
                    { Rec ( { "hello", "kgn-attach", "2", std::to_string ( GetCurrentProcessId ( ) )
                            , U8 ( m_sExe ), U8 ( v.sRoot ) } )
                    , Rec ( { "cap", "tree", "pumps", "watch", "decode" } ) } );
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
            if ( sArg == "1" )
            {
                if ( !StartWatch ( ) )
                {
                    Reply ( P2Pmsg_DbgWatch, { Rec ( { "error", "internal", "no memory for the traffic ring" } ) } );
                    return;
                }
                Reply ( P2Pmsg_DbgWatch, { Rec ( { "watching", "1" } ) } );
            }
            else if ( sArg == "0" )
            {
                StopWatch ( true );
                Reply ( P2Pmsg_DbgWatch, { Rec ( { "watching", "0" } ) } );
            }
            else
                Reply ( P2Pmsg_DbgWatch, { Rec ( { "error", "unknown", "DbgWatch takes 1 or 0" } ) } );
        }

        void OnBye ( )
        {
            StopWatch ( true );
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
            g_dbgWatchers.store ( 1, std::memory_order_release );
            ArmTick ( );
            return true;
        }

        void StopWatch ( bool bFlush )
        {
            if ( !m_bWatching )
                return;
            g_dbgWatchers.store ( 0, std::memory_order_release );
            m_bWatching = false;
            if ( bFlush )
                Drain ( false );                // what was seen before the stop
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

            return Rec ( { "msg", std::to_string ( ++m_nSeq ), U8 ( HubAddr ( s.hub ) ), ActionText ( s.act )
                         , U8 ( sSrc ), U8 ( sDst ), U8 ( sTopic ), U8 ( sFields ), U8 ( s.note ) } );
        }

        std::wstring                         m_sAddr;
        std::wstring                         m_sExe;
        P2PconID                             m_nAdapterCon = 0;
        P2PconID                             m_nCloseCon   = 0;
        bool                                 m_bWatching   = false;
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
void
P2PdbgTap ( P2PdbgAction eAction, unsigned long nHubID, P2PeerMsg *pMsg, P2PeerCon *pConNext )
{
    if ( !pMsg || nHubID == g_hubID.load ( std::memory_order_relaxed ) )
      return;
    Ring *r = g_ring.load ( std::memory_order_acquire );
    if ( !r )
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
    bool bPrepared = false;
    try
    {
      if ( pConNext )
      {
        const P2Paddr oNext = pConNext->CopyP2Paddress ( );
        wcsncpy_s ( s->note, oNext.c_wstr ( ) ? oNext.c_wstr ( ) : L"", _TRUNCATE );
      }
      // The image, exactly as the send path takes it (P2Peerio::Send):
      // trimmed, prepared, copied, released. Trim drops only the heap's free
      // tail; the message and everything a handler does with it afterwards
      // are unchanged. A message that already has an image prepared is in
      // somebody's hands: that image is copied and left alone
      if ( !pMsg->P2Piomage ( ) )
      {
        pMsg->TrimP2Piomage    ( );
        pMsg->PrepareP2Piomage ( ~(DWORD)0 );
        bPrepared = true;
      }
      const void    *pv = pMsg->P2Piomage ( );
      const unsigned cb = pv ? pMsg->P2PiomageSize ( ) : 0;
      s->cbFull = cb;
      if ( pv && cb )
      {
        const unsigned n = cb <= kImageCap ? cb : (unsigned)kImageCap;
        std::memcpy ( s->image, pv, n );
        s->cbImage = n;
      }
    }
    catch ( ... )
    {
      s->cbImage = 0;
    }
    if ( bPrepared )
    {
      try { pMsg->ReleaseP2Piomage ( ); } catch ( ... ) { }
    }

    // Publish
    s->seq.store ( pos + 1, std::memory_order_release );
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
        delete pSvc;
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
