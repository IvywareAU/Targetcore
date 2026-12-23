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
//  spawn_pump.cpp - SpawnPump() gives back the thread handle when it returns 0
//
//  NOTES: The caller gets no handle to close then, so one that is left open is
//         lost. It happened whenever the pump ended before SpawnPump() found it
//       : Two ways for a pump to end at once:
//           no pump.. The thread ends without creating one, so SpawnPump()
//                     returns 0 every time
//           short.... The pump is created and has nothing to do. SpawnPump()
//                     may find it or not, and only the second returns 0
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

static DWORD WINAPI
ProcNoPump ( void * )
{
    return 0;
}

//  One for each spawn: SpawnPump() can return while the thread still has it to clear
static P2PumpID s_nPumpIDs[2 * (kSpawns + 1)];
static int      s_nNext = 0;

//  Returns the number of times SpawnPump() returned 0, or -1 if a pump did not end
static int
Spawn ( P2PeerTarget& oTarget, LPTHREAD_START_ROUTINE pfnThreadProc, int nSpawns )
{
    int nZero = 0;
    for ( int i = 0; i < nSpawns; i++ )
    {
      HANDLE hThread = oTarget.SpawnPump ( pfnThreadProc, NULL, L"Short", &s_nPumpIDs[s_nNext++] );
      if ( !hThread )
      {
        ++nZero;
        continue;
      }
      const bool bEnded = WaitForSingleObject ( hThread, 10000 ) == WAIT_OBJECT_0;
      CloseHandle ( hThread );
      if ( !bEnded )
        return -1;
    }
    return nZero;
}

static bool
GivesBack ( const char *pszName, P2PeerTarget& oTarget, LPTHREAD_START_ROUTINE pfnThreadProc
          , bool bAlwaysZero )
{
    Spawn ( oTarget, pfnThreadProc, 1 );             // What is only ever made once
    Sleep ( 50 );
    const long nBefore = OpenCount ( );
    const int  nZero   = Spawn ( oTarget, pfnThreadProc, kSpawns );

    //  A thread that was let go may still be ending
    long nLeft = OpenCount ( ) - nBefore;
    for ( int nWait = 0; nLeft > 0 && nWait < 200; nWait++ )
    {
      Sleep ( 10 );
      nLeft = OpenCount ( ) - nBefore;
    }
    const bool bOk = nBefore >= 0 && nZero >= 0 && nLeft <= kSlack
                  && ( !bAlwaysZero || nZero == kSpawns );
    printf ( "%s  %s: %d spawned, SpawnPump() returned 0 for %d, %ld left open\n"
           , bOk ? "ok  " : "FAIL", pszName, kSpawns, nZero, nLeft );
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
    if ( !GivesBack ( "no pump", oTarget, ProcNoPump, true ) )
      nResult = 1;
    if ( !GivesBack ( "short", oTarget, NULL, false ) )
      nResult = 1;
    if ( oTarget.m_nRuns != kSpawns + 1 )
    {
      printf ( "FAIL  short: %d of %d pumps ran\n", (int)oTarget.m_nRuns, kSpawns + 1 );
      nResult = 1;
    }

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
