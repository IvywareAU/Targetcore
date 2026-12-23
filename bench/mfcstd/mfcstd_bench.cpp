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
//  mfcstd_bench.cpp -- Phase 4 of MFC_COLLECTIONS_PLAN.md: the containers the
//  MFC -> std substitution replaced, measured through Targetcore's PUBLIC API.
//
//  ONE SOURCE, TWO BUILDS. Each side builds this file against its own headers
//  and libraries: Phase 3 changed the layout of exported classes (and one
//  Msgcore export), so one exe cannot serve both. The harness is still the
//  same code on both sides; only the library under it differs.
//
//  The end-to-end side of the comparison is NOT here: perf_fanout (hub
//  connection walk, pump queues, routing), msgcore_bench and msgstore_bench
//  (Msgcore's trigger registry and path splitter) already measure those and
//  are run by the same driver (run_windows.ps1 / run_linux.sh).
//
//  Cases (all in one process; pick some by name on the command line):
//
//    timers        Fresh hub on a worker thread per repetition; set D timers
//                  with random deadlines (timer_set, avg per Set at fill depth
//                  0..D) and kill them in random order (timer_kill). Stage 6:
//                  the timer queue walk on insert and on kill.
//                  D <= 250 ON PURPOSE: a pump's timer IDs are threadID*0x100
//                  + a 16-bit counter, and Kill/Cancel find the pump by ID/0x100,
//                  so a pump's 257th timer onward cannot be killed (pre-existing,
//                  recorded in MFC_COLLECTIONS_PLAN.md). A fresh pump per rep
//                  keeps every ID valid.
//    sinks         P2Pevent sink registry with N sinks already open (0, 64,
//                  1024): Create+Close one more (sink_churn; Close walks the
//                  list) and a full EnumP2PeventSink walk (sink_enum). Stage 2.
//    lookups       H hubs on their own threads; T threads (1, 4) each asking
//                  P2PmsgHubExists (hub registry, stage 5), P2PmsgPumpExists
//                  (pump registry, stage 3, shared lock) and
//                  IsP2PmsgHubInProcess (address index; stage 5's registry
//                  backs its multi-hub case) for random hubs.
//    cons          A server hub with K accepted loopback TCP connections (K =
//                  16, 64): a full EnumP2PmsgCon walk (con_enum) and a
//                  RetainP2PmsgCons snapshot + release (con_retain). Stage 7.
//    pumpq         A hub on this thread whose pump never runs, so nothing
//                  drains it: post N messages to it (pump_post, avg per
//                  PostP2Pmsg), then cycle the queue with FlushP2Pmsg, which
//                  takes every message off the head and puts it back on the
//                  tail because none has a connection (pump_cycle, avg per
//                  message). Stage 6: the pump's message queue (std::deque).
//    sendq         One connection that is never opened (P2PeerConDmx, as
//                  prioqtest uses): post N messages with PostP2PeerMsg, all at
//                  P2PeerPriNormal (the append fast path) or at random
//                  priorities (the sorted insert), then take them off with
//                  GetP2PeerMsg (con_sendq_post / con_sendq_get, avg per
//                  message). Phase 3: P2PeerCon's send queue (std::deque).
//    churn         Connect, log in and close one client hub against the server,
//                  serially (con_churn): PostP2PmsgCon / DropP2PmsgCon and the
//                  connection -> hub registries (stages 4, 7), inside a cost
//                  dominated by thread, socket and login work.
//
//  Usage:   mfcstd_bench [case ...]          (no case = all)
//  Env:     BENCH_REPS   repetitions per case (default 30)
//           BENCH_PORT   loopback TCP port for cons/churn (default 7871)
//           BENCH_QUICK=1  smaller sizes, for a smoke run
//           plus perf_common.h's PERF_JSON, MSCS_COMMIT
//
//  Output: perf_common.h's human line + PERFJSON line per case. The bench name
//  is "mfcstd"; compare.py pairs old and new runs by (case, param).
//
//  Exit codes: 0 ran; 1 a correctness check inside the bench failed (a
//  number from a broken operation is not a result); 2 setup failed.

#include "stdafx.h"
#include "P2Pwin32.h"
#include "P2PeerHub.h"
#include "P2PeerConWsa.h"
#include "P2PeerConDmx.h"
#include "P2PeerMsg.h"
#include "Msgexception.h"
#include "perf_common.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
#include <random>
#include <string>
#include <thread>
#include <vector>

#if defined(__AFXWIN_H__)       // builds from before the MFC removal
CWinApp theApp;                 // MFC: one per executable, as the suite has
#endif

static const char *kBench  = "mfcstd";
static long        g_reps  = 30;
static bool        g_quick = false;
static int         g_fail  = 0;

#define BENCH_CHECK(c) do { if ( !(c) ) { std::printf ( "CHECK FAILED line %d: %s\n", __LINE__, #c ); ++g_fail; } } while ( 0 )

static std::string P ( const char *name, long v ) { return std::string ( name ) + "=" + std::to_string ( v ); }

// ---------------------------------------------------------------------------
//  A hub with nothing to do. Optionally counts login acks, for churn.
class BenchHub : public P2PeerHub
{
public:
    explicit BenchHub ( P2PaddrSTR strAddr ) : P2PeerHub ( strAddr ) { }
    virtual ~BenchHub ( ) { CloseHub ( ); }
    std::atomic<int> m_nLoginAcks { 0 };
protected:
    virtual conRESULT On_ConLoginAck ( P2PeerCon *pCon, P2PaddrSTR strThis, P2PaddrSTR strThat
                                     , const void *pv, P2Psize_t iSize ) override
    {
        conRESULT r = P2PeerHub::On_ConLoginAck ( pCon, strThis, strThat, pv, iSize );
        m_nLoginAcks++;
        return r;
    }
};

//  Spawn a hub on its own thread and wait until it has an ID
static bool Spawn ( BenchHub &h, HANDLE &hThread, P2PmsgHubID &nHubID )
{
    h.RequireAuth ( false );
    hThread = h.SpawnHub ( );
    if ( !hThread )
      return false;
    for ( int i = 0; i < 500; ++i )             // up to 5 s
    {
      nHubID = h.GetHubID ( );
      if ( nHubID && P2PmsgHubExists ( nHubID ) )
        return true;
      Sleep ( 10 );
    }
    return false;
}
static void Unspawn ( BenchHub &h, HANDLE &hThread )
{
    h.CloseHub ( );
    if ( hThread )
    { WaitForSingleObject ( hThread, 5000 ); CloseHandle ( hThread ); hThread = 0; }
}

static void Emit ( const char *kase, const std::string &param, std::vector<double> nsPerOp, const char *note = nullptr )
{
    perf::Report ( kBench, kase, param, "ns", perf::Summarise ( std::move ( nsPerOp ) ), -1, -1, note );
}

// ===========================================================================
//  timers
static void CaseTimers ( )
{
    const long kDepth[] = { 16, 250 };
    for ( long D : kDepth )
    {
      if ( g_quick && D > 16 ) continue;
      std::vector<double> vSet, vKill;
      for ( long rep = 0; rep < g_reps; ++rep )
      {
        std::thread t ( [&] ( )
        {
          BenchHub oHub ( L"Bench.Timers" );
          try { CreateP2PmsgHub ( L"Bench.Timers", &oHub, 4, 0 ); }
          catch ( P2Pevent * ) { BENCH_CHECK ( !"CreateP2PmsgHub" ); return; }
          std::mt19937 g ( 1000 + (unsigned)rep );
          std::uniform_int_distribution<int> dDelay ( 60000, 600000 );   // never fire during the run
          std::vector<PITimerID> ids;
          ids.reserve ( (size_t)D );
          perf::clk::time_point t0 = perf::clk::now ( );
          for ( long i = 0; i < D; ++i )
            ids.push_back ( SetP2PmsgTimer ( (P2PumpID)0, (P2PeerTarget*)nullptr, (P2Pmsecs_t)dDelay ( g ), (DWORD)i ) );
          vSet.push_back ( perf::NsSince ( t0 ) / D );
          std::shuffle ( ids.begin ( ), ids.end ( ), g );
          long nKilled = 0;
          t0 = perf::clk::now ( );
          for ( PITimerID id : ids )
            nKilled += KillP2PmsgTimer ( id, 0 ) == 0 ? 1 : 0;
          vKill.push_back ( perf::NsSince ( t0 ) / D );
          BENCH_CHECK ( nKilled == D );
          BENCH_CHECK ( NextP2PmsgTimer ( 0 ) == 0xFFFFFFFF );
          try { CloseP2PmsgHub ( ); } catch ( P2Pevent * ) { }
        } );
        t.join ( );
      }
      Emit ( "timer_set",  P ( "D", D ), vSet,  "avg per Set while filling 0..D" );
      Emit ( "timer_kill", P ( "D", D ), vKill, "avg per Kill, random order" );
    }
}

// ===========================================================================
//  sinks
static void WINAPI SinkCb ( P2PeventSinkID, DWORD_PTR, const P2Pevent& ) { }

static void CaseSinks ( )
{
    const long kOpen[] = { 0, 64, 1024 };
    for ( long N : kOpen )
    {
      if ( g_quick && N > 64 ) continue;
      std::vector<P2PeventSinkID> vOpen;
      for ( long i = 0; i < N; ++i )
        vOpen.push_back ( CreateP2PeventSinkdebug ( (DWORD_PTR)i, SinkCb, false ) );

      const long batch = 2000;
      std::vector<double> vChurn, vEnum;
      for ( long rep = 0; rep < g_reps; ++rep )
      {
        perf::clk::time_point t0 = perf::clk::now ( );
        for ( long i = 0; i < batch; ++i )
        {
          P2PeventSinkID id = CreateP2PeventSinkdebug ( (DWORD_PTR)~0u, SinkCb, false );
          if ( !CloseP2PeventSink ( id ) ) { BENCH_CHECK ( !"CloseP2PeventSink" ); break; }
        }
        vChurn.push_back ( perf::NsSince ( t0 ) / batch );

        const long walks = N ? 200 : 2000;
        long seen = 0;
        t0 = perf::clk::now ( );
        for ( long w = 0; w < walks; ++w )
        {
          P2PeventSinkID id = 0;
          while ( EnumP2PeventSink ( id ) ) ++seen;
        }
        vEnum.push_back ( perf::NsSince ( t0 ) / walks );
        BENCH_CHECK ( seen >= (long)walks * N );
      }
      Emit ( "sink_churn", P ( "N", N ), vChurn, "Create+Close one sink" );
      Emit ( "sink_enum",  P ( "N", N ), vEnum,  "one full EnumP2PeventSink walk" );

      for ( P2PeventSinkID id : vOpen )
        CloseP2PeventSink ( id );
    }
}

// ===========================================================================
//  pumpq
static void CasePumpQueue ( )
{
    const long kN[] = { 64, 1024 };
    for ( long N : kN )
    {
      if ( g_quick && N > 64 ) continue;
      const long cycles = 20;
      std::vector<double> vPost, vCycle;
      for ( long rep = 0; rep < g_reps; ++rep )
      {
        std::thread t ( [&] ( )
        {
          BenchHub oHub ( L"Bench.PumpQ" );
          try { CreateP2PmsgHub ( L"Bench.PumpQ", &oHub, 4, 0 ); }
          catch ( P2Pevent * ) { BENCH_CHECK ( !"CreateP2PmsgHub" ); return; }
          const P2PumpID nPump = (P2PumpID)GetCurrentThreadId ( );
          std::vector<P2PeerMsg*> vMsg;                 // a posted message is posted once
          vMsg.reserve ( (size_t)N );
          for ( long i = 0; i < N; ++i )
            vMsg.push_back ( new P2PeerMsg ( L"Bench.PumpQ" ) );
          perf::clk::time_point t0 = perf::clk::now ( );
          for ( P2PeerMsg *p : vMsg )
            PostP2Pmsg ( p, nPump, false );
          vPost.push_back ( perf::NsSince ( t0 ) / N );
          BENCH_CHECK ( GetP2PmsgCount ( nPump ) == (UINT)N );
          t0 = perf::clk::now ( );
          for ( long c = 0; c < cycles; ++c )
            FlushP2Pmsg ( nPump );                      // N x (head off, tail on)
          vCycle.push_back ( perf::NsSince ( t0 ) / ( (double)cycles * N ) );
          BENCH_CHECK ( GetP2PmsgCount ( nPump ) == (UINT)N );
          try { CloseP2PmsgHub ( ); } catch ( P2Pevent * ) { }   // releases the queued messages
        } );
        t.join ( );
      }
      Emit ( "pump_post",  P ( "N", N ), vPost,  "avg per PostP2Pmsg into an undrained pump" );
      Emit ( "pump_cycle", P ( "N", N ), vCycle, "avg per message, FlushP2Pmsg head-off tail-on" );
    }
}

// ===========================================================================
//  sendq
static void CaseSendQueue ( )
{
    struct Mix { const char *name; bool bRandom; };
    const Mix kMix[] = { { "normal", false }, { "mixed", true } };
    const long kN[] = { 64, 1024 };
    P2PeerConDmx *pCon = new P2PeerConDmx ( );          // never opened: nothing sends
    for ( const Mix &mix : kMix )
      for ( long N : kN )
      {
        if ( g_quick && N > 64 ) continue;
        std::mt19937 g ( 4242 + (unsigned)N );
        std::uniform_int_distribution<int> dPri ( P2PeerPriFlush, P2PeerPriLow );
        std::vector<P2PeerMsg*> vMsg, vOut;
        vMsg.reserve ( (size_t)N ); vOut.reserve ( (size_t)N );
        for ( long i = 0; i < N; ++i )
        {
          vMsg.push_back ( new P2PeerMsg ( L"Bench.SendQ" ) );
          vMsg.back ( )->SetPriority ( (UCHAR)( mix.bRandom ? dPri ( g ) : P2PeerPriNormal ) );
        }
        std::vector<double> vPost, vGet;
        for ( long rep = 0; rep < g_reps; ++rep )
        {
          perf::clk::time_point t0 = perf::clk::now ( );
          for ( P2PeerMsg *p : vMsg )
            pCon->PostP2PeerMsg ( p );
          vPost.push_back ( perf::NsSince ( t0 ) / N );
          vOut.clear ( );
          t0 = perf::clk::now ( );
          for ( long i = 0; i < N; ++i )
            vOut.push_back ( pCon->GetP2PeerMsg ( ) );
          vGet.push_back ( perf::NsSince ( t0 ) / N );
          //  Every message came back, most urgent first, equal priorities in
          //  posting order
          bool bSorted = pCon->GetP2PeerMsg ( ) == nullptr;
          for ( long i = 0; i < N; ++i )
            bSorted = bSorted && vOut[(size_t)i] &&
                      ( i == 0 || vOut[(size_t)i - 1]->Priority ( ) <= vOut[(size_t)i]->Priority ( ) );
          BENCH_CHECK ( bSorted );
        }
        for ( P2PeerMsg *p : vMsg ) delete p;
        const std::string param = std::string ( "mix=" ) + mix.name + "," + P ( "N", N );
        Emit ( "con_sendq_post", param, vPost, "avg per PostP2PeerMsg (normal: append; mixed: sorted insert)" );
        Emit ( "con_sendq_get",  param, vGet,  "avg per GetP2PeerMsg" );
      }
    delete pCon;
}

// ===========================================================================
//  lookups
static void CaseLookups ( )
{
    const long H = g_quick ? 4 : 32;
    std::vector<std::unique_ptr<BenchHub>> vHub;
    std::vector<HANDLE>                    vThread;
    std::vector<P2PmsgHubID>               vID;
    std::vector<std::wstring>              vAddr;
    for ( long i = 0; i < H; ++i )
    {
      wchar_t sz[64];
      swprintf ( sz, 64, L"Bench.Look.%03ld", i );
      vAddr.push_back ( sz );
      vHub.push_back ( std::make_unique<BenchHub> ( vAddr.back ( ).c_str ( ) ) );
      HANDLE hT = 0; P2PmsgHubID n = 0;
      if ( !Spawn ( *vHub.back ( ), hT, n ) ) { std::printf ( "lookups: hub %ld did not start\n", i ); ++g_fail; break; }
      vThread.push_back ( hT ); vID.push_back ( n );
    }
    if ( (long)vID.size ( ) == H )
    {
      struct Op { const char *kase; int which; };
      const Op ops[] = { { "hub_exists", 0 }, { "pump_exists", 1 }, { "hub_in_process", 2 } };
      const long kThreads[] = { 1, 4 };
      for ( const Op &op : ops )
        for ( long T : kThreads )
        {
          const long batch = 20000;
          std::vector<double> v;
          for ( long rep = 0; rep < g_reps; ++rep )
          {
            std::atomic<long> nReady { 0 }, nBad { 0 };
            std::atomic<bool> bGo { false };
            std::vector<double> perThread ( (size_t)T );
            std::vector<std::thread> th;
            for ( long t = 0; t < T; ++t )
              th.emplace_back ( [&, t] ( )
              {
                std::mt19937 g ( (unsigned)( rep * 131 + t ) );
                std::uniform_int_distribution<long> d ( 0, H - 1 );
                nReady++;
                while ( !bGo.load ( ) ) std::this_thread::yield ( );
                perf::clk::time_point t0 = perf::clk::now ( );
                long bad = 0;
                for ( long i = 0; i < batch; ++i )
                {
                  const long k = d ( g );
                  bool b = false;
                  switch ( op.which )
                  {
                    case 0:  b = P2PmsgHubExists  ( vID[(size_t)k] ); break;
                    case 1:  b = P2PmsgPumpExists ( (P2PumpID)vID[(size_t)k] ); break;
                    default: b = IsP2PmsgHubInProcess ( vAddr[(size_t)k].c_str ( ) ) != FALSE; break;
                  }
                  bad += b ? 0 : 1;
                }
                perThread[(size_t)t] = perf::NsSince ( t0 ) / batch;
                nBad += bad;
              } );
            while ( nReady.load ( ) < T ) std::this_thread::yield ( );
            bGo = true;
            for ( auto &x : th ) x.join ( );
            BENCH_CHECK ( nBad.load ( ) == 0 );
            v.push_back ( *std::max_element ( perThread.begin ( ), perThread.end ( ) ) );
          }
          Emit ( op.kase, P ( "H", H ) + "," + P ( "T", T ), v, "per lookup, slowest thread" );
        }
    }
    for ( size_t i = 0; i < vThread.size ( ); ++i )
      Unspawn ( *vHub[i], vThread[i] );
}

// ===========================================================================
//  cons + churn share one server
struct Server
{
    BenchHub    hub { L"Bench.Server" };
    HANDLE      hThread = 0;
    P2PmsgHubID nHubID  = 0;
    short       nPort   = 7871;
    bool Start ( )
    {
      nPort = (short)perf::EnvLong ( "BENCH_PORT", 7871 );
      if ( !Spawn ( hub, hThread, nHubID ) ) return false;
      P2PeerConWsa *pSvc = P2PeerConWsa::ServiceFactory ( L"*", nPort );
      if ( !pSvc ) return false;
      hub.PostP2PeerCon ( pSvc );
      Sleep ( 750 );                            // let it bind and listen, as the meshes do
      return true;
    }
    void Stop ( ) { Unspawn ( hub, hThread ); }
    long Count ( )
    {
      long n = 0; P2PeerCon *p = 0;
      while ( EnumP2PmsgCon ( nHubID, &p ) ) ++n;
      return n;
    }
};

struct Client
{
    std::unique_ptr<BenchHub> hub;
    HANDLE                    hThread = 0;
    P2PmsgHubID               nHubID  = 0;
};

static bool Connect ( Client &c, const wchar_t *addr, short nPort )
{
    c.hub = std::make_unique<BenchHub> ( addr );
    if ( !Spawn ( *c.hub, c.hThread, c.nHubID ) ) return false;
    P2PeerConWsa *pCli = P2PeerConWsa::ClientFactory ( L"Bench.Server", _T("127.0.0.1"), nPort );
    if ( !pCli ) return false;
    c.hub->PostP2PeerCon ( pCli );
    return true;
}

static bool WaitFor ( std::function<bool()> f, int ms )
{
    for ( int i = 0; i < ms / 5; ++i ) { if ( f ( ) ) return true; Sleep ( 5 ); }
    return f ( );
}

static void CaseCons ( Server &srv )
{
    const long kK[] = { 16, 64 };
    std::vector<Client> vCli;
    for ( long K : kK )
    {
      if ( g_quick && K > 16 ) continue;
      while ( (long)vCli.size ( ) < K )
      {
        wchar_t sz[64];
        swprintf ( sz, 64, L"Bench.Con.%03zu", vCli.size ( ) );
        vCli.emplace_back ( );
        if ( !Connect ( vCli.back ( ), sz, srv.nPort ) ) { std::printf ( "cons: client %zu failed\n", vCli.size ( ) ); ++g_fail; return; }
      }
      //  K accepted children plus the listening service
      if ( !WaitFor ( [&] { return srv.Count ( ) >= K + 1; }, 15000 ) )
      { std::printf ( "cons: only %ld of %ld connections up\n", srv.Count ( ), K + 1 ); ++g_fail; break; }
      const long nCons = srv.Count ( );

      const long batch = 2000;
      std::vector<double> vEnum, vRetain;
      for ( long rep = 0; rep < g_reps; ++rep )
      {
        long seen = 0;
        perf::clk::time_point t0 = perf::clk::now ( );
        for ( long i = 0; i < batch; ++i )
        {
          P2PeerCon *p = 0;
          while ( EnumP2PmsgCon ( srv.nHubID, &p ) ) ++seen;
        }
        vEnum.push_back ( perf::NsSince ( t0 ) / batch );
        BENCH_CHECK ( seen == batch * nCons );

        std::vector<P2PeerCon*> v;
        size_t got = 0;
        t0 = perf::clk::now ( );
        for ( long i = 0; i < batch; ++i )
        {
          v.clear ( );
          got += RetainP2PmsgCons ( srv.nHubID, v );
          for ( P2PeerCon *p : v ) p->Release ( );
        }
        vRetain.push_back ( perf::NsSince ( t0 ) / batch );
        BENCH_CHECK ( (long)got == batch * nCons );
      }
      Emit ( "con_enum",   P ( "K", K ), vEnum,   "one full EnumP2PmsgCon walk (EnumP2PmsgCon rescans from the head: O(K^2))" );
      Emit ( "con_retain", P ( "K", K ), vRetain, "RetainP2PmsgCons + Release all" );
    }
    for ( Client &c : vCli )
      Unspawn ( *c.hub, c.hThread );
    WaitFor ( [&] { return srv.Count ( ) <= 1; }, 15000 );
}

static void CaseChurn ( Server &srv )
{
    const long cycles = g_quick ? 5 : 20;
    std::vector<double> v;
    for ( long rep = 0; rep < g_reps; ++rep )
    {
      perf::clk::time_point t0 = perf::clk::now ( );
      for ( long i = 0; i < cycles; ++i )
      {
        Client c;
        wchar_t sz[64];
        swprintf ( sz, 64, L"Bench.Churn.%ld.%ld", rep, i );   // fresh address per cycle
        if ( !Connect ( c, sz, srv.nPort ) ) { ++g_fail; return; }
        if ( !WaitFor ( [&] { return c.hub->m_nLoginAcks.load ( ) > 0; }, 10000 ) )
        { std::printf ( "churn: no login ack\n" ); ++g_fail; Unspawn ( *c.hub, c.hThread ); return; }
        Unspawn ( *c.hub, c.hThread );
      }
      v.push_back ( perf::NsSince ( t0 ) / cycles );
      WaitFor ( [&] { return srv.Count ( ) <= 1; }, 5000 );
    }
    Emit ( "con_churn", P ( "cycles", cycles ), v, "spawn client hub, connect, login, close" );
}

// ===========================================================================
static bool Wanted ( int argc, char **argv, const char *name )
{
    if ( argc < 2 ) return true;
    for ( int i = 1; i < argc; ++i )
      if ( std::strcmp ( argv[i], name ) == 0 ) return true;
    return false;
}

static int RealMain ( int argc, char **argv )
{
    setvbuf ( stdout, nullptr, _IONBF, 0 );
    g_reps  = perf::EnvLong ( "BENCH_REPS", 30 );
    g_quick = perf::EnvLong ( "BENCH_QUICK", 0 ) != 0;
    if ( g_quick ) g_reps = std::min<long> ( g_reps, 3 );
    perf::PrintBox ( kBench );

    WSADATA oWsaData;
    WSAStartup ( MAKEWORD ( 2, 2 ), &oWsaData );            // no-op shim on Linux
    if ( !StartupP2Pmsg ( 256 ) ) { std::printf ( "StartupP2Pmsg failed\n" ); return 2; }

    if ( Wanted ( argc, argv, "timers" ) )  CaseTimers  ( );
    if ( Wanted ( argc, argv, "sinks" ) )   CaseSinks   ( );
    if ( Wanted ( argc, argv, "pumpq" ) )   CasePumpQueue ( );
    if ( Wanted ( argc, argv, "sendq" ) )   CaseSendQueue ( );
    if ( Wanted ( argc, argv, "lookups" ) ) CaseLookups ( );
    if ( Wanted ( argc, argv, "cons" ) || Wanted ( argc, argv, "churn" ) )
    {
      Server srv;
      if ( !srv.Start ( ) ) { std::printf ( "server did not start\n" ); return 2; }
      if ( Wanted ( argc, argv, "cons" ) )  CaseCons  ( srv );
      if ( Wanted ( argc, argv, "churn" ) ) CaseChurn ( srv );
      srv.Stop ( );
    }

    CleanupP2Pmsg ( );
    std::printf ( "RESULT %s\n", g_fail ? "FAIL" : "OK" );
    return g_fail ? 1 : 0;
}

int main ( int argc, char **argv )
{
    try { return RealMain ( argc, argv ); }
    catch ( P2Pevent *e ) { std::printf ( "THROWN P2Pevent: %ls\n", e ? (LPCWSTR)e->GetMessage ( ) : L"(null)" ); return 2; }
    catch ( ... )         { std::printf ( "THROWN (other)\n" ); return 2; }
}
