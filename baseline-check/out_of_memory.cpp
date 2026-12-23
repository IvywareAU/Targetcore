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
//
//  out_of_memory.cpp - MsgexceptionLog and a pump thread when memory runs out
//  NOTES: The same method as tests/out_of_memory.cpp in Msgcore, which covers
//         loading, saving and Msgcore's own logging: every allocation is made
//         to fail in turn, throwing each of the two exception types
//       : These are the two places in this library that use the
//         catch_pCException_... macros, and what they lead to
//       : The pump runs on a thread of its own, and allocations are counted per
//         thread, so the pump function makes them fail itself
//       : Exit codes as for the one in Msgcore
#include "stdafx.h"

#include "P2Pwin32.h"
#include "P2PeerHub.h"
#include "TargetcoreLog.h"
#include "../Msgcore/tests/baseline/baseline_files.h"
#include "../Msgcore/tests/alloc_failure.h"

#include <exception>
#include <filesystem>
#include <memory>

#ifdef _WIN32
CWinApp theApp;
#endif

namespace fs = std::filesystem;
using namespace alloc_failure;

static const wchar_t kPrefix[] = L"MscsOutOfMemory";
static fs::path      s_oFolder;

static std::string
LogText ( )
{
    std::string strText, strPart;
    for ( const fs::directory_entry& oFile : fs::directory_iterator ( s_oFolder / "Logs" ) )
      if ( ReadAll ( oFile.path().string(), strPart ) )
        strText += strPart;
    return strText;
}

static void
TestLog ( )
{
    WCHAR *pwsz = nullptr;
    if ( FAILED ( SHGetKnownFolderPath ( FOLDERID_LocalAppData, 0, NULL, &pwsz ) ) )
      std::exit ( 2 );
    s_oFolder = fs::path ( pwsz ) / kPrefix;
    CoTaskMemFree ( pwsz );
    fs::remove_all ( s_oFolder );
    fs::create_directories ( s_oFolder / "Logs" );

    std::unique_ptr<MsgexceptionLog> upLog ( new MsgexceptionLog ( kPrefix ) );
    upLog->Startup ( );
    int n = 0;

    P2Pevent *pEVT = nullptr;
    Sweep ( "MsgexceptionLog, an event"
      , [&] { pEVT = EVERR->Module ( L"Reference" )->Message ( L"lost or not" ); }
      , [&] { pEVT->Cancel ( ); return true; }
      , [&] ( bool, long ) -> const char*
        {
          //  The log has to be usable afterwards
          const std::string strMark = "after" + std::to_string ( ++n ) + ".";
          EVERR->Message ( L"%ls", std::wstring ( strMark.begin(), strMark.end() ).c_str() )->Cancel ( false );
          return LogText ( ).find ( strMark ) != std::string::npos ? nullptr : "the next event was not logged";
        }
      , [&] { } );
    Sweep ( "MsgexceptionLog, SetFirstentryPrefix"
      , [&] { }
      , [&] { upLog->SetFirstentryPrefix ( L"a prefix long enough not to fit inside the string object" ); return true; }
      , [&] ( bool, long ) -> const char* { return nullptr; }
      , [&] { upLog->SetFirstentryPrefix ( L"a prefix long enough not to fit inside the string object" ); } );
    Sweep ( "MsgexceptionLog, Breakpoint"
      , [&] { }
      , [&] { upLog->Breakpoint ( L"" ); return true; }
      , [&] ( bool, long ) -> const char* { return nullptr; }
      , [&] { } );

    upLog->Shutdown ( );
    //  Startup registered the log for events and Shutdown does not undo it
    P2Pevent::Register4P2Pevents ( (P2PeventSinkID)0, (P2PeventCBFnc)nullptr, 0, 0 );
    upLog.reset ( );
    fs::remove_all ( s_oFolder );
}

///////////////////////////////////////////////////////////////////////
//  Pump
class PumpTarget : public P2PeerTarget
{
    public:
      //  Runs out of memory, and the thread stays out of it: what catches the
      //  exception has to work without any
      void
        RunOutOfMemory ( )
      {
          Arm ( 1, true );
          P2PmsgMgr oMgr;
      }
};

static void
TestPump ( P2PeerHub& oHub )
{
    s_pszRun = "a pump";
    PumpTarget oTarget;
    oHub.RegisterTarget ( &oTarget, -1 );
    for ( int i = 0; i < 3; i++ )
    {
      P2PumpID nPumpID = 0;
      HANDLE hThread = oTarget.SpawnPump ( NULL, RUN_PUMP_cast(&PumpTarget::RunOutOfMemory), L"Doomed", &nPumpID );
      //  SpawnPump returns 0 when the pump ended before it looked
      const char *pszBad = nullptr;
      if ( hThread )
      {
        if ( WaitForSingleObject ( hThread, 10000 ) != WAIT_OBJECT_0 )
          pszBad = "the thread did not end";
        CloseHandle ( hThread );
      }
      for ( int nWait = 0; nPumpID && P2PmsgPumpExists ( nPumpID ) && nWait < 1000; nWait++ )
        Sleep ( 10 );
      if ( !pszBad && nPumpID && P2PmsgPumpExists ( nPumpID ) )
        pszBad = "the pump is still on record, so ClosePump would never return";
      printf ( "  %s  a pump runs out of memory, %s%s%s\n", pszBad ? "FAIL" : "ok  "
             , Name ( s_eKind ), pszBad ? ": " : "", pszBad ? pszBad : "" );
      if ( pszBad )
        alloc_failure::s_nBad++;
    }
    oHub.RemoveTarget ( &oTarget );
}

static bool
ThrowsKind ( Kind eKind )
{
    SetKind ( eKind );
    const char *pszGot = "nothing";
    Arm ( 1, true );
    try                         { P2PeerMsg32 oMsg ( L"A", L"B", L"C", L"D", (P2Psize_t)(2*sizeof(wchar_t)) ); }
    catch ( CMemoryException * ){ pszGot = Name ( Kind_MfcPointer ); }
    catch ( std::bad_alloc& )   { pszGot = Name ( Kind_BadAlloc ); }
    catch ( ... )               { pszGot = "something else"; }
    const long nFailed = Disarm ( );
    const bool bRight = nFailed && !strcmp ( pszGot, Name ( eKind ) );
    printf ( "  %s  a failed new in the library throws %s\n", bRight ? "ok  " : "FAIL", pszGot );
    return bRight;
}

int
main ( )
{
#ifdef _WIN32
    if ( !AfxWinInit ( ::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0 ) )
      return 2;
#endif
    AssertsToStderr ( );
    std::set_terminate ( OnTerminate );
    P2Pevent::ForceTextOutput ( true );
    if ( !Install ( ) )
    {
      printf ( "  FAIL  allocations cannot be made to fail here\n" );
      return 1;
    }
    //  Before there are other threads, which would disturb the count of live blocks
    for ( const Kind eKind : { Kind_MfcPointer, Kind_BadAlloc } )
    {
      if ( ThrowsKind ( eKind ) )
        TestLog ( );
      else
        alloc_failure::s_nBad++;
    }
    if ( !StartupP2Pmsg ( 8 ) )
    {
      printf ( "SETUP: StartupP2Pmsg() failed\n" );
      return 2;
    }
    {
      P2PeerHub oHub ( L"OutOfMemory.Hub" );
      oHub.RequireAuth      ( false );
      oHub.RequireSeal      ( false );
      oHub.RequireRelayAuth ( false );
      HANDLE hHub = oHub.SpawnHub ( );
      if ( !hHub )
      {
        printf ( "SETUP: SpawnHub() failed\n" );
        return 2;
      }
      for ( const Kind eKind : { Kind_MfcPointer, Kind_BadAlloc } )
      {
        SetKind ( eKind );
        TestPump ( oHub );
      }
      oHub.CloseHub ( );
      WaitForSingleObject ( hHub, 5000 );
      CloseHandle ( hHub );
    }
    CleanupP2Pmsg ( );
    printf ( "%d runs, %d failure(s)\n", s_nRuns, alloc_failure::s_nBad );
    return alloc_failure::s_nBad ? 1 : 0;
}
