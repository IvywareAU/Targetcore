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
//  spawn_pump.cpp - SpawnPump() and SpawnHub() give back the thread handle when
//  they return 0
//
//  NOTES: The caller gets no handle to close then, so one that is left open is
//         lost. It happened whenever the pump or hub ended before it was found
//       : Two ways for one to end at once:
//           none..... The thread ends without creating one, so 0 is returned
//                     every time
//           short.... It is created and has nothing to do. It may be found or
//                     not, and only the second returns 0
//       : Under TSan the short ones also show that the pump id and the hub id are
//         not read and cleared at the same time
//       : What is counted: on Windows the handles this process has open. The
//         handles of the Linux shim are objects, so there it is the blocks that
//         new has handed out
//       : Exit codes: 0 passed, 1 failed, 2 could not be set up
#include "stdafx.h"

#include "P2Pwin32.h"
#include "P2PeerHub.h"

#include <atomic>
#ifdef _WIN32
#include <crtdbg.h>
#else
#include <cstdlib>
#include <new>
#endif

static const int kSpawns = 100;
static const int kSlack  = 10;     // what the hub's own threads may add meanwhile

#ifdef _WIN32
static long
OpenCount ( )
{
    DWORD dwCount = 0;
    return GetProcessHandleCount ( GetCurrentProcess(), &dwCount ) ? (long)dwCount : -1;
}
#else
static std::atomic<long> s_nBlocks { 0 };

void *operator new ( std::size_t nSize )
{
    void *pv = std::malloc ( nSize ? nSize : 1 );
    if ( !pv )
      throw std::bad_alloc ( );
    ++s_nBlocks;
    return pv;
}
void operator delete ( void *pv ) noexcept
{
    if ( pv )
      --s_nBlocks;
    std::free ( pv );
}
void operator delete ( void *pv, std::size_t ) noexcept { operator delete ( pv ); }

static long
OpenCount ( )
{
    return s_nBlocks;
}
#endif

class ShortTarget : public P2PeerTarget
{
    public:
      std::atomic<int> m_nRuns { 0 };

      virtual void
        RunPump ( ) override { ++m_nRuns; }
};

class ShortHub : public P2PeerHub
{
    public:
      ShortHub ( ) : P2PeerHub ( L"Short.Hub" )
      {
          RequireAuth      ( false );
          RequireSeal      ( false );
          RequireRelayAuth ( false );
      }
      ~ShortHub ( ) { CloseHub ( ); }
      std::atomic<int> m_nRuns { 0 };

      virtual void
        RunHub ( ) override { ++m_nRuns; }
};

static DWORD WINAPI
ProcNothing ( void * )
{
    return 0;
}

//  One for each spawn: SpawnPump() can return while the thread still has it to clear
static P2PumpID s_nPumpIDs[2 * (kSpawns + 1)];
static int      s_nNext = 0;

static HANDLE
SpawnOne ( P2PeerTarget& oTarget, LPTHREAD_START_ROUTINE pfnThreadProc )
{
    return oTarget.SpawnPump ( pfnThreadProc, NULL, L"Short", &s_nPumpIDs[s_nNext++] );
}

static bool
Ended ( HANDLE hThread )
{
    const bool bEnded = WaitForSingleObject ( hThread, 10000 ) == WAIT_OBJECT_0;
    CloseHandle ( hThread );
    return bEnded;
}

//  Runs fnSpawn kSpawns times. It returns 1 for a spawn that returned 0, 0 for one
//  that returned a handle, and -1 when the thread did not end or did not run
template <class Fnc>
static bool
GivesBack ( const char *pszName, bool bAlwaysZero, Fnc fnSpawn )
{
    fnSpawn ( );                       // What is only ever made once
    Sleep ( 50 );
    const long nBefore = OpenCount ( );
    int  nZero = 0;
    bool bRan  = true;
    for ( int i = 0; i < kSpawns; i++ )
    {
      const int nResult = fnSpawn ( );
      if ( nResult < 0 )
        bRan = false;
      else
        nZero += nResult;
    }

    //  A thread that was let go may still be ending
    long nLeft = OpenCount ( ) - nBefore;
    for ( int nWait = 0; nLeft > 0 && nWait < 200; nWait++ )
    {
      Sleep ( 10 );
      nLeft = OpenCount ( ) - nBefore;
    }
    const bool bOk = nBefore >= 0 && bRan && nLeft <= kSlack
                  && ( !bAlwaysZero || nZero == kSpawns );
    printf ( "%s  %s: %d spawned, 0 returned for %d, %ld left open%s\n"
           , bOk ? "ok  " : "FAIL", pszName, kSpawns, nZero, nLeft
           , bRan ? "" : ", not all of them ran and ended" );
    fflush ( stdout );
    return bOk;
}

static int
Run ( )
{
    ShortTarget oTarget;
    P2PeerHub   oHub ( L"Spawn.Hub" );
    oHub.RequireAuth      ( false );
    oHub.RequireSeal      ( false );
    oHub.RequireRelayAuth ( false );
    oHub.RegisterTarget   ( &oTarget, -1 );
    HANDLE hThread = oHub.SpawnHub ( );
    if ( !hThread )
    {
      printf ( "SETUP: SpawnHub() failed\n" );
      return 2;
    }

    int nResult = 0;
    if ( !GivesBack ( "no pump", true, [&]
         {
           HANDLE hPump = SpawnOne ( oTarget, ProcNothing );
           return !hPump ? 1 : Ended ( hPump ) ? 0 : -1;
         } ) )
      nResult = 1;
    if ( !GivesBack ( "short pump", false, [&]
         {
           HANDLE hPump = SpawnOne ( oTarget, NULL );
           return !hPump ? 1 : Ended ( hPump ) ? 0 : -1;
         } ) )
      nResult = 1;
    if ( oTarget.m_nRuns != kSpawns + 1 )
    {
      printf ( "FAIL  short pump: %d of %d ran\n", (int)oTarget.m_nRuns, kSpawns + 1 );
      nResult = 1;
    }

    //  A hub each time: one whose thread never made a hub cannot be spawned again
    if ( !GivesBack ( "no hub", true, [ ]
         {
           ShortHub oShort;
           HANDLE hHub = oShort.SpawnHub ( ProcNothing );
           return !hHub ? 1 : Ended ( hHub ) ? 0 : -1;
         } ) )
      nResult = 1;
    if ( !GivesBack ( "short hub", false, [ ]
         {
           ShortHub oShort;
           HANDLE hHub = oShort.SpawnHub ( );
           const bool bEnded = !hHub || Ended ( hHub );
           oShort.CloseHub ( );
           return !bEnded || oShort.m_nRuns != 1 ? -1 : hHub ? 0 : 1;
         } ) )
      nResult = 1;

    oHub.CloseHub ( );
    WaitForSingleObject ( hThread, 5000 );
    CloseHandle ( hThread );
    oHub.RemoveTarget ( &oTarget );
    return nResult;
}

int
main ( )
{
#ifdef _WIN32
    //  A crash or an assert has to end the program, not wait at a dialog
    SetErrorMode ( SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX );
    for ( int nType : { _CRT_WARN, _CRT_ERROR, _CRT_ASSERT } )
    {
      _CrtSetReportMode ( nType, _CRTDBG_MODE_FILE );
      _CrtSetReportFile ( nType, _CRTDBG_FILE_STDERR );
    }
#endif
    if ( !StartupP2Pmsg ( 8 ) )
    {
      printf ( "SETUP: StartupP2Pmsg() failed\n" );
      return 2;
    }
    int nResult = 2;
    try
    {
      nResult = Run ( );
    }
    catch ( P2Pevent *pEVT )
    {
      printf ( "SETUP: unexpected P2Pevent\n" );
      pEVT->Cancel ( );
    }
    CleanupP2Pmsg ( );
    printf ( nResult ? "FAILED\n" : "PASSED\n" );
    return nResult;
}
