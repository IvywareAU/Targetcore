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
//  window_swap.cpp - P2PeerContextSwap ( HWND, UINT ) in a program that has no
//  MFC application object
//
//  NOTES: The call read AfxGetApp()->m_nThreadID. AfxGetApp() is null here, so
//         on Windows it crashed (0xC0000005) for a valid window too
//       : Until phase 5 of the MFC removal the library's headers bring in MFC
//         and this links to it. What it leaves out is the CWinApp, which it
//         checks. The unit suite cannot stand in for it, as its TestFramework.cpp
//         has one
//       : Two swaps, both from a handler on the hub's thread to this one:
//           window.. Posted to a window, whose procedure hands it to
//                    CWnd_OnP2PeerTarget(). Windows only, as PostMessage is a
//                    stub elsewhere
//           NULL.... Queued to the pump of the thread that called StartupP2Pmsg()
//       : Exit codes: 0 passed, 1 failed, 2 could not be set up
#include "stdafx.h"

#include "P2Pwin32.h"
#include "P2PeerHub.h"

#include <atomic>
#include <chrono>
#ifdef _WIN32
#include <crtdbg.h>
#endif

static const wchar_t kHub[]     = L"Swap.Hub";
static const wchar_t kMessage[] = L"SwapMe";
static const auto    kWait      = std::chrono::seconds ( 10 );

class SwapTarget : public P2PeerTarget
{
    public:
      const DWORD       m_nMainThread = GetCurrentThreadId ( );
      HWND              m_hWnd        = NULL;   // set before each message
      std::atomic<int>  m_nSwaps   { 0 };
      std::atomic<int>  m_nHandled { 0 };       // on the main thread

      virtual msgRESULT
        On_P2PeerMsg ( P2PaddrSTR, UINT, P2Pmsg_t, P2PeerMsg *pMsg, void *
                     , P2P_MSGHANDLERINFO * ) override
      {
          if ( !pMsg || !pMsg->c_name() || wcscmp ( pMsg->c_name(), kMessage ) != 0 )
            return msgCONTINUE;
          if ( GetCurrentThreadId() == m_nMainThread )
          {
            ++m_nHandled;
            return msgHANDLED;
          }
          ++m_nSwaps;
          return P2PeerContextSwap ( m_hWnd, WM_APP_P2PeerTarget );
      }
};

//  Sends one message to the hub and runs fnPump on this thread until the
//  message has been handled here
template <class Pump>
static bool
SwapsToThisThread ( const char *pszName, SwapTarget& oTarget, HWND hWnd, Pump fnPump )
{
    const int nSwaps = oTarget.m_nSwaps, nHandled = oTarget.m_nHandled;
    const wchar_t szPayload[] = L"payload";
    oTarget.m_hWnd = hWnd;
    oTarget.PostP2PeerMsg ( new P2PeerMsg32 ( kHub, kHub, kMessage, szPayload
                                            , (P2Psize_t)sizeof(szPayload) ) );
    const auto tGiveUp = std::chrono::steady_clock::now ( ) + kWait;
    while ( oTarget.m_nHandled == nHandled && std::chrono::steady_clock::now ( ) < tGiveUp )
      fnPump ( );

    const bool bOk = oTarget.m_nSwaps   == nSwaps   + 1 &&
                     oTarget.m_nHandled == nHandled + 1;
    printf ( "%s  %s: %d swap(s), handled %d time(s) on the main thread\n"
           , bOk ? "ok  " : "FAIL", pszName
           , oTarget.m_nSwaps - nSwaps, oTarget.m_nHandled - nHandled );
    fflush ( stdout );
    return bOk;
}

#ifdef _WIN32
static LRESULT CALLBACK
WindowProc ( HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam )
{
    if ( nMsg == WM_APP_P2PeerTarget )
      return CWnd_OnP2PeerTarget ( wParam, lParam );
    return DefWindowProcW ( hWnd, nMsg, wParam, lParam );
}
#endif

static int
Run ( )
{
    SwapTarget oTarget;
    P2PeerHub  oHub ( kHub );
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
    CreateP2PmsgPump ( oHub.GetHubID(), L"Main", &oTarget );

    int nResult = 0;
#ifdef _WIN32
    WNDCLASSW oClass     = { };
    oClass.lpfnWndProc   = WindowProc;
    oClass.hInstance     = GetModuleHandleW ( NULL );
    oClass.lpszClassName = L"SwapCheck";
    RegisterClassW ( &oClass );
    HWND hWnd = CreateWindowExW ( 0, oClass.lpszClassName, L"", 0, 0, 0, 0, 0
                                , HWND_MESSAGE, NULL, oClass.hInstance, NULL );
    if ( !hWnd )
    {
      printf ( "SETUP: CreateWindowExW() failed, error %lu\n", GetLastError() );
      nResult = 2;
    }
    else
    {
      if ( !SwapsToThisThread ( "window", oTarget, hWnd, [ ]
           {
             MSG oMsg;
             while ( PeekMessageW ( &oMsg, NULL, 0, 0, PM_REMOVE ) )
               DispatchMessageW ( &oMsg );
             Sleep ( 1 );
           } ) )
        nResult = 1;
      DestroyWindow ( hWnd );
    }
#endif
    if ( !SwapsToThisThread ( "NULL", oTarget, NULL, [ ]
         {
           P2PsigID nSigID = 0;
           PumpP2Pmsg ( 50, nSigID );
         } ) && nResult == 0 )
      nResult = 1;

    CloseP2PmsgPump ( );
    oHub.RemoveTarget ( &oTarget );
    oHub.CloseHub ( );
    WaitForSingleObject ( hThread, 5000 );
    CloseHandle ( hThread );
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
#ifdef __AFXWIN_H__
    if ( AfxGetApp() )
    {
      printf ( "SETUP: this program has an MFC application object\n" );
      return 2;
    }
#endif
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
