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
//  P2PeerDebug.h - the in-process debug hub (debug-hub-v0, v1, v2)
//
//  The contract is TargetcoreTools/docs/debug-hub-v0.md plus debug-hub-v1.md
//  (D2: break and step) and debug-hub-v2.md (D3: edit, inject, images), owned by the TargetcoreTools repo: a change to
//  anything on the wire starts THERE.
//
//  COMPILED ONLY WITH P2P_DEBUG_HUB. Without the define this header declares
//  nothing and P2PeerDebug.cpp is an empty translation unit, so Debug, Release,
//  DebugLib and ReleaseLib carry no debug-hub code, symbol or export. Nothing
//  here is Targetcore_EXT: the debug hub is internal to the library and the
//  export table is identical with and without the flag.
//
//  Shape (spec §1, §3):
//    - its own ROOT hub (P2P_DEBUG_HUB_ADDR, default "<exe>.Debug"), own pump
//      thread, own TCP service connection for peer TargetcoreTools.Debugger,
//      RequireAuth on, identity <SEC>\debug.key, allow-list <SEC>\allow.txt;
//    - started from StartupP2Pmsg() when P2P_DEBUG_HUB_PORT is set, stopped
//      first thing in CleanupP2Pmsg();
//    - three hooks (DispatchP2Pmsg, TryInlineDispatchP2Pmsg, RouteP2PeerMsg),
//      each one relaxed load of g_dbgWatchers while nobody watches, which
//      otherwise copy a bounded snapshot into a lock-free ring drained,
//      decoded and sent on the debug hub's own pump;
//    - v1 holds: while a breakpoint, pause, step or hold exists, the
//      dispatch hooks may stop the calling pump thread before it dispatches
//      (debug-hub-v1.md §1), until the adapter resumes it or detaches.
//
#pragma once

#ifdef P2P_DEBUG_HUB

#include <atomic>
#include <string>
#include <vector>

class P2PeerMsg;
class P2PeerCon;

//  Message IDs (spec §2). The wire literal is the string.
#define P2Pmsg_DbgHello     L"DbgHello"
#define P2Pmsg_DbgTree      L"DbgTree"
#define P2Pmsg_DbgPumps     L"DbgPumps"
#define P2Pmsg_DbgWatch     L"DbgWatch"
#define P2Pmsg_DbgBye       L"DbgBye"
#define P2Pmsg_DbgReply     L"DbgReply"
#define P2Pmsg_DbgTraffic   L"DbgTraffic"
//  v1 (debug-hub-v1.md §3)
#define P2Pmsg_DbgBreak     L"DbgBreak"
#define P2Pmsg_DbgPause     L"DbgPause"
#define P2Pmsg_DbgResume    L"DbgResume"
#define P2Pmsg_DbgHeld      L"DbgHeld"
#define P2Pmsg_DbgStop      L"DbgStop"
//  v2 (debug-hub-v2.md §4, §5)
#define P2Pmsg_DbgEdit      L"DbgEdit"
#define P2Pmsg_DbgInject    L"DbgInject"

//  THE gate every hook reads, relaxed: zero while nobody watches and
//  nothing can be held. Bit P2PdbgGate_Watch is set while an adapter
//  watches, bit P2PdbgGate_Hold while a breakpoint, pause, pending step or
//  held pump exists (v1)
enum : int
{
    P2PdbgGate_Watch = 1,
    P2PdbgGate_Hold  = 2
};
extern std::atomic<int>  g_dbgWatchers;

//  Set by TryInlineDispatchP2Pmsg around its call into DispatchP2Pmsg, so the
//  one tap in DispatchP2Pmsg reports that message once, as "inline", instead
//  of the inline path producing an "inline" and a "dispatch" for it.
extern thread_local bool t_dbgInline;

enum P2PdbgAction : unsigned char
{
    P2PdbgAct_Dispatch = 1,
    P2PdbgAct_Inline   = 2,
    P2PdbgAct_Route    = 3
};

//  The hook body, called only after the g_dbgWatchers gate. pConNext is the
//  next hop for P2PdbgAct_Route, else 0.
//  Watch (v0): never blocks, never takes a lock a pump can wait on, never
//  posts; a full ring counts a drop and returns.
//  Hold (v1): for a dispatch or inline action only, and only with the hold
//  bit set, it may stop the calling thread until the adapter resumes it.
//  It is called where the message's handler would run next, so a hold is a
//  slow handler as far as every lock is concerned (debug-hub-v1.md §1).
void P2PdbgTap ( P2PdbgAction eAction, unsigned long nHubID
               , P2PeerMsg *pMsg, P2PeerCon *pConNext );

//  Life cycle, from StartupP2Pmsg() / CleanupP2Pmsg() only.
void P2PdbgStartup ( );
void P2PdbgCleanup ( );

//  A copy of the hub and pump registries (P2Pwin32.cpp), taken under the hub
//  then pump registry locks and handed back as plain values: nothing in it
//  points into the registries. The explorer queries walk the same lists, but
//  they run only on an explorer pump and answer by posting messages, so the
//  debug hub reuses their walk and lock order rather than the queries.
struct P2PdbgPumpInfo
{
    unsigned long nPumpID   = 0;
    std::wstring  sName;
    std::wstring  sFunc;
    unsigned      nDepth    = 0;    // the pump's own FIFO (GetP2PmsgCount)
    unsigned      nTimers   = 0;    // outstanding PI timers
};
struct P2PdbgHubInfo
{
    unsigned long nHubID    = 0;
    std::wstring  sAddr;
    std::wstring  sName;
    std::wstring  sClass;
    unsigned      nQueDepth = 0;    // GetP2PmsgHubQueCount
    unsigned      nAccepted = 0;    // GetP2PmsgHubAcceptedCount
    unsigned      nHeld     = 0;    // GetP2PmsgHubHeldCount ("throttled")
    unsigned      nPumpsMax = 0;    // GetP2PmsgHubPumpsMax
    std::vector<P2PdbgPumpInfo> vPumps;     // the hub's own pump first
    std::vector<std::wstring>   vPeers;     // each connection's peer address
    std::vector<std::wstring>   vSerial;    // v1: RS-232 / DMX512 connections' peer addresses
};
void P2PdbgSnapshot ( std::vector<P2PdbgHubInfo>& vHubs );

#endif // P2P_DEBUG_HUB
