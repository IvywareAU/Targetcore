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
// con_sink.cpp -- p2peerhub_set_con_sink: what became of a posted connection.
//
// Two hubs over TCP, a named pipe and in-process memory, through Targetcore_c.h
// alone. For each: a client with nobody to connect to, a session, a message
// posted from inside the OPEN report, and each end leaving first. Then a client
// dropped for what it sent, which a sanitizer build has to watch. The serial
// line's session is in serial-check; here only a port that does not exist.
//
// Exit code: 0 passed, 1 failed.

#include "Platform/platform.h"      // WSAStartup, and CloseHandle for the hub's thread
#include "Targetcore_c.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

static int s_nFailures = 0;

static void Check(bool bOk, const std::string& sWhat)
{
    std::printf("  %s  %s\n", bOk ? "ok  " : "FAIL", sWhat.c_str());
    std::fflush(stdout);
    if (!bOk) ++s_nFailures;
}

struct Report { int nEvent, nMode, nRetrying, nError; std::string sPeer, sText; };

struct Hub
{
    explicit Hub(const char* addr) : sAddr(addr)
    {
        h = p2peerhub_create_u8(addr);
        p2peerhub_require_auth(h, 0);
        p2peerhub_set_sink_u8(h, OnMessage, this);
        Check(p2peerhub_set_con_sink_u8(h, OnCon, this) == 1 &&
              p2peerhub_set_con_sink(h, OnConWide, this) == 1, sAddr + " takes both sinks");
        HANDLE hThread = static_cast<HANDLE>(p2peerhub_spawn_hub(h));
        Check(hThread != nullptr, sAddr + " starts");
        if (hThread) CloseHandle(hThread);
    }
    ~Hub() { p2peerhub_destroy(h); }

    // Waits for a report from nFrom on, and says where it is. -1: none came.
    int Find(int nEvent, int nMode, const char* peer, int nFrom = 0, int nMsecs = 10000)
    {
        const auto tEnd = std::chrono::steady_clock::now() + std::chrono::milliseconds(nMsecs);
        do
        {
            {
                std::lock_guard<std::mutex> oLock(oMutex);
                for (size_t i = (size_t)nFrom; i < vReports.size(); ++i)
                    if (vReports[i].nEvent == nEvent && vReports[i].nMode == nMode
                        && vReports[i].sPeer == peer)
                        return (int)i;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        } while (std::chrono::steady_clock::now() < tEnd);
        Print();
        return -1;
    }
    Report At(int i) { std::lock_guard<std::mutex> oLock(oMutex); return vReports.at((size_t)i); }
    bool Got(const char* id)
    {
        for (int i = 0; i < 1000; ++i)
        {
            { std::lock_guard<std::mutex> oLock(oMutex); if (sMessage == id) return true; }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return false;
    }
    void Print()
    {
        std::lock_guard<std::mutex> oLock(oMutex);
        for (const Report& r : vReports)
            std::printf("        %s: event %d mode %d peer %s retrying %d error %d %s\n", sAddr.c_str(),
                        r.nEvent, r.nMode, r.sPeer.c_str(), r.nRetrying, r.nError, r.sText.c_str());
    }

    static void OnCon(void* ctx, int event, int mode, const char* peer, int retrying,
                      int32_t error, const char* text)
    {
        Hub* p = static_cast<Hub*>(ctx);
        {
            std::lock_guard<std::mutex> oLock(p->oMutex);
            p->vReports.push_back({ event, mode, retrying, error, peer, text });
        }
        // From inside the report, once: OPEN has to mean that this is delivered
        if (event == P2PCON_OPEN)
            for (int i = 0; i < (p->bBurst ? 20 : 1); ++i)
                p2peerhub_post_msg(p->h, p2peermsg_create_full_u8(i % 2 ? "Other.X" : p->sAddr.c_str(),
                                                                  peer, "OnOpen", "x", 2));
    }
    static void OnConWide(void* ctx, int event, int, const wchar_t* peer, int, int32_t, const wchar_t* text)
    {
        Hub* p = static_cast<Hub*>(ctx);
        std::lock_guard<std::mutex> oLock(p->oMutex);
        if (event && peer && *peer && text) ++p->nWide;
    }
    static int OnMessage(void* ctx, const char*, const char*, const char* id, const void*, int64_t)
    {
        Hub* p = static_cast<Hub*>(ctx);
        std::lock_guard<std::mutex> oLock(p->oMutex);
        p->sMessage = id;
        return 1;
    }

    P2PeerHubHandle     h = nullptr;
    std::string         sAddr;
    std::mutex          oMutex;
    std::vector<Report> vReports;
    size_t              nWide = 0;
    std::string         sMessage;
    bool                bBurst = false;     // post more on OPEN, every second one refused
};

typedef std::function<P2PeerConHandle()> Factory;

static void Transport(const char* name, Factory Service, Factory Client, bool bReconnects)
{
    std::printf("[%s]\n", name);
    {
        Hub oClient("Sink.Client");
        Check(p2peerhub_post_con(oClient.h, Client(), 0) == 1, "a client with no service is taken");
        const int i = oClient.Find(P2PCON_FAILED, 1, "Sink.Server");
        Check(i >= 0, "and reported FAILED");
        if (i >= 0) Check(oClient.At(i).nRetrying == 1 && !oClient.At(i).sText.empty(),
                          "as retrying, with a text");
    }

    Hub* pServer = new Hub("Sink.Server");
    p2peerhub_post_con(pServer->h, Service(), 0);
    Check(pServer->Find(P2PCON_LISTENING, 2, "Sink.*") >= 0, "the service is LISTENING");

    Hub* pClient = new Hub("Sink.Client");
    p2peerhub_post_con(pClient->h, Client(), 0);
    Check(pClient->Find(P2PCON_OPEN, 1, "Sink.Server") >= 0, "the client is OPEN");
    Check(pServer->Find(P2PCON_OPEN, 3, "Sink.Client") >= 0, "the accepted connection is OPEN, by the client's address");
    Check(pServer->Got("OnOpen"), "a message posted from the client's OPEN arrives");
    Check(pClient->Got("OnOpen"), "a message posted from the service's OPEN arrives");

    delete pClient;
    int i = pServer->Find(P2PCON_CLOSED, 3, "Sink.Client");
    Check(i >= 0 && pServer->At(i).nRetrying == 0, "the client leaves: CLOSED at the service, for good");

    const int nSeen = i + 1;
    pClient = new Hub("Sink.Client");
    p2peerhub_post_con(pClient->h, Client(), 0);
    Check(pClient->Find(P2PCON_OPEN, 1, "Sink.Server") >= 0, "a new client is OPEN");
    Check(pServer->Find(P2PCON_OPEN, 3, "Sink.Client", nSeen) >= 0, "and OPEN at the service again");
    {
        std::lock_guard<std::mutex> oLock(pServer->oMutex);
        Check(pServer->nWide == pServer->vReports.size(), "the wide sink saw every report as well");
    }

    delete pServer;
    i = pClient->Find(P2PCON_CLOSED, 1, "Sink.Server");
    Check(i >= 0 && pClient->At(i).nRetrying == 1, "the service leaves: CLOSED at the client, retrying");
    if (bReconnects)
    {
        pServer = new Hub("Sink.Server");
        p2peerhub_post_con(pServer->h, Service(), 0);
        Check(pClient->Find(P2PCON_OPEN, 1, "Sink.Server", i + 1) >= 0, "the service returns: the client is OPEN");
        delete pServer;
    }
    delete pClient;
}

int main()
{
    WSADATA oWsaData;
    WSAStartup(MAKEWORD(2, 2), &oWsaData);
    if (!targetcore_startup(16)) { std::printf("targetcore_startup failed\n"); return 1; }

    Check(p2peerhub_set_con_sink_u8(nullptr, Hub::OnCon, nullptr) == 0 &&
          p2peerhub_set_con_sink(nullptr, Hub::OnConWide, nullptr) == 0, "no hub: refused");

    // Two copies of this may run at once
    const unsigned    nPid  = (unsigned)GetCurrentProcessId();
    const short       nPort = (short)(20000 + nPid % 10000);
    const std::string sName = "con-sink-" + std::to_string(nPid), sPipe = "\\\\.\\pipe\\" + sName;

    Transport("TCP",
        [&] { return p2peerconwsa_service_factory_u8("Sink.*", nPort); },
        [&] { return p2peerconwsa_client_factory_u8("Sink.Server", "127.0.0.1", nPort); }, false);
    Transport("named pipe",
        [&] { return p2peerconpipe_service_factory_u8("Sink.*", sPipe.c_str()); },
        [&] { return p2peerconpipe_client_factory_u8("Sink.Server", sPipe.c_str()); }, true);
    Transport("in-process",
        [&] { return p2peercondmx_service_factory_u8("Sink.*", sName.c_str()); },
        [&] { return p2peercondmx_client_factory_u8("Sink.Server", sName.c_str()); }, false);

    // Good and refused messages in turn, posted together so that the service reads
    // them in one completion. It used to dispatch the good one, release it, and
    // read it again to drop the connection for the next. Only a sanitizer sees it.
    std::printf("[a client that is dropped for what it sends]\n");
    {
        Hub oServer("Sink.Server"), oClient("Sink.Client");
        p2peerhub_post_con(oServer.h, p2peerconwsa_service_factory_u8("Sink.*", (short)(nPort + 1)), 0);
        Check(oServer.Find(P2PCON_LISTENING, 2, "Sink.*") >= 0, "the service is LISTENING");
        oClient.bBurst = true;
        p2peerhub_post_con(oClient.h, p2peerconwsa_client_factory_u8("Sink.Server", "127.0.0.1", (short)(nPort + 1)), 0);
        const int i = oServer.Find(P2PCON_CLOSED, 3, "Sink.Client");
        Check(i >= 0 && !oServer.At(i).sText.empty(), "a false source address: CLOSED at the service, with a text");
    }

    std::printf("[a serial port that does not exist]\n");
    {
        Hub oHub("Sink.Server");
        p2peerhub_post_con(oHub.h, p2peercon232_service_factory_u8("Sink.*", 250), 0);
        const int i = oHub.Find(P2PCON_FAILED, 2, "Sink.*");
        Check(i >= 0 && oHub.At(i).nRetrying == 0 && oHub.At(i).nError != 0,
              "the service is FAILED for good, with the system's error");
    }

    targetcore_cleanup();
    WSACleanup();
    std::printf(s_nFailures ? "FAILED (%d)\n" : "OK\n", s_nFailures);
    return s_nFailures ? 1 : 0;
}
