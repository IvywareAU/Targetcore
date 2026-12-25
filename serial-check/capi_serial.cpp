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
// capi_serial.cpp -- the serial and in-process transports through Targetcore_c.h.
//
// Only the flat C API is used. The serial line is two pseudo-terminals with a
// thread copying bytes between them, so no hardware is needed; Windows has no
// equivalent without a driver, so this program is built on Linux only.
//
// Exit code: 0 passed, 1 failed.

#include "Platform/platform.h"      // CloseHandle, for the hub thread's handle
#include "Targetcore_c.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <fcntl.h>
#include <poll.h>
#include <termios.h>
#include <unistd.h>

static int s_nFailures = 0;

static void Check(bool bOk, const char* what)
{
    std::printf("  %s  %s\n", bOk ? "ok  " : "FAIL", what);
    std::fflush(stdout);
    if (!bOk) ++s_nFailures;
}

template <class Fn> static bool WaitFor(Fn fn, int nMsecs)
{
    const auto tEnd = std::chrono::steady_clock::now() + std::chrono::milliseconds(nMsecs);
    while (!fn())
    {
        if (std::chrono::steady_clock::now() > tEnd) return false;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return true;
}

// ── The line ─────────────────────────────────────────────────────────────────

class NullModem
{
  public:
    NullModem(int nPortA, int nPortB)
    {
        m_fd[0] = Open(nPortA);
        m_fd[1] = Open(nPortB);
        if (Ok()) m_oThread = std::thread([this] { Run(); });
    }
    ~NullModem()
    {
        m_bStop = true;
        if (m_oThread.joinable()) m_oThread.join();
        for (int fd : m_fd) if (fd >= 0) ::close(fd);
    }
    bool Ok() const { return m_fd[0] >= 0 && m_fd[1] >= 0; }

  private:
    // The library opens the device that P2P_COM<n> names
    static int Open(int nPort)
    {
        int fd = ::posix_openpt(O_RDWR | O_NOCTTY);
        if (fd < 0) return -1;
        const char* psz = (::grantpt(fd) || ::unlockpt(fd)) ? nullptr : ::ptsname(fd);
        if (!psz) { ::close(fd); return -1; }
        ::setenv(("P2P_COM" + std::to_string(nPort)).c_str(), psz, 1);
        termios tio{};
        if (::tcgetattr(fd, &tio) == 0) { ::cfmakeraw(&tio); ::tcsetattr(fd, TCSANOW, &tio); }
        return fd;
    }
    void Run()
    {
        while (!m_bStop)
        {
            pollfd ap[2] = { { m_fd[0], POLLIN, 0 }, { m_fd[1], POLLIN, 0 } };
            if (::poll(ap, 2, 50) <= 0) continue;
            bool bRead = false;
            for (int i = 0; i < 2; ++i)
            {
                if (!(ap[i].revents & POLLIN)) continue;
                char    ab[1024];
                ssize_t n = ::read(m_fd[i], ab, sizeof ab);
                // A closed serial port loses what arrives; a pseudo-terminal keeps it
                if (ap[1 - i].revents & POLLHUP) n = 0;
                for (ssize_t off = 0; off < n; )
                {
                    ssize_t w = ::write(m_fd[1 - i], ab + off, (size_t)(n - off));
                    if (w <= 0) break;
                    off += w;
                }
                bRead = true;
            }
            // A port nobody has open reports POLLHUP at once, for ever
            if (!bRead) std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }
    int               m_fd[2] = { -1, -1 };
    std::atomic<bool> m_bStop{false};
    std::thread       m_oThread;
};

// ── The hubs ─────────────────────────────────────────────────────────────────

struct Inbox
{
    std::mutex        oMutex;
    int               nMessages = 0;
    std::string       sSource, sId;
    std::vector<char> vData;
    int Count() { std::lock_guard<std::mutex> oLock(oMutex); return nMessages; }
};

static int OnMessage(void* ctx, const char* src, const char*, const char* id,
                     const void* data, int64_t size)
{
    Inbox* p = static_cast<Inbox*>(ctx);
    std::lock_guard<std::mutex> oLock(p->oMutex);
    p->sSource = src;
    p->sId     = id;
    p->vData.assign(static_cast<const char*>(data), static_cast<const char*>(data) + size);
    ++p->nMessages;
    return 1;
}

static P2PeerHubHandle StartHub(const char* addr, Inbox* pInbox)
{
    P2PeerHubHandle h = p2peerhub_create_u8(addr);
    p2peerhub_require_auth(h, 0);
    p2peerhub_set_sink_u8(h, OnMessage, pInbox);
    HANDLE hThread = static_cast<HANDLE>(p2peerhub_spawn_hub(h));
    Check(hThread != nullptr, "a hub starts");
    if (hThread) CloseHandle(hThread);
    return h;
}

// Posts until one arrives: a message posted before the login has nowhere to go
static bool Deliver(P2PeerHubHandle hFrom, const char* from, const char* to,
                    Inbox& oTo, const std::vector<char>& vData, int nMsecs)
{
    const int nBefore = oTo.Count();
    const auto tEnd   = std::chrono::steady_clock::now() + std::chrono::milliseconds(nMsecs);
    while (std::chrono::steady_clock::now() < tEnd)
    {
        p2peerhub_post_msg(hFrom, p2peermsg_create_full_u8(from, to, "Probe", vData.data(),
                                                           (uint32_t)vData.size()));
        if (WaitFor([&] { return oTo.Count() > nBefore; }, 500))
        {
            std::lock_guard<std::mutex> oLock(oTo.oMutex);
            return oTo.sSource == from && oTo.sId == "Probe" && oTo.vData == vData;
        }
    }
    return false;
}

static void TwoHubs(P2PeerConHandle hService, P2PeerConHandle hClient)
{
    Inbox oServer, oClient;
    P2PeerHubHandle hS = StartHub("Line.Server", &oServer);
    P2PeerHubHandle hC = StartHub("Line.Client", &oClient);

    Check(p2peerhub_post_con(hS, hService, 0) == 1, "the server hub took the service");
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    Check(p2peerhub_post_con(hC, hClient, 0) == 1, "the client hub took the client");
    Check(p2peerhub_post_con(hC, hClient, 0) == 0, "a posted connection is no longer a handle");

    std::vector<char> vSmall(16, 's'), vLarge(20000);
    for (size_t i = 0; i < vLarge.size(); ++i) vLarge[i] = (char)(i * 7);    // every byte value
    Check(Deliver(hC, "Line.Client", "Line.Server", oServer, vSmall, 10000), "client to server");
    Check(Deliver(hS, "Line.Server", "Line.Client", oClient, vSmall, 10000), "server to client");
    Check(Deliver(hC, "Line.Client", "Line.Server", oServer, vLarge, 10000), "20,000 bytes, client to server");
    Check(Deliver(hS, "Line.Server", "Line.Client", oClient, vLarge, 10000), "20,000 bytes, server to client");

    p2peerhub_destroy(hC);
    p2peerhub_destroy(hS);
}

static void Guards()
{
    Check(!p2peercon232_client_factory (L"Line.X", 0),       "serial: port 0 is refused");
    Check(!p2peercon232_service_factory(L"Line.X", -1),      "serial: port -1 is refused");
    Check(!p2peercon232_client_factory (nullptr, 1),         "serial: no address is refused");
    Check(!p2peercon232_service_factory_u8(nullptr, 1),      "serial: no UTF-8 address is refused");
    Check(!p2peercondmx_client_factory (L"Line.X", L""),     "dmx: an empty service name is refused");
    Check(!p2peercondmx_service_factory(L"Line.X", nullptr), "dmx: no service name is refused");
    Check(!p2peercondmx_client_factory_u8 (nullptr, "x"),    "dmx: no UTF-8 address is refused");
    Check(!p2peercondmx_service_factory_u8("Line.X", nullptr), "dmx: no UTF-8 service name is refused");

    P2PeerHubHandle    hHub = p2peerhub_create_u8("Line.Idle");      // never started
    P2PeerCon232Handle h232 = p2peercon232_client_factory_u8("Line.X", 1);
    P2PeerConDmxHandle hDmx = p2peercondmx_client_factory_u8("Line.X", "x");
    Check(h232 && hDmx, "both kinds are created");
    Check(p2peerhub_post_con(hHub, h232, 0) == 0 && p2peerhub_post_con(hHub, hDmx, 0) == 0,
          "a hub that is not running refuses both");
    p2peercondmx_destroy(h232);                // the wrong kind: must do nothing
    p2peercon232_destroy(hDmx);
    p2peerconwsa_close(h232);
    p2peercon232_destroy(h232);                // still the caller's after the refusal
    p2peercondmx_destroy(hDmx);
    p2peercon232_destroy(h232);                // twice: a no-op
    p2peercondmx_destroy(nullptr);
    p2peerhub_destroy(hHub);
}

int main()
{
    if (!targetcore_startup(16)) { std::printf("targetcore_startup failed\n"); return 1; }

    std::printf("[1] what the factories refuse\n");
    Guards();

    std::printf("[2] RS-232\n");
    {
        NullModem oLine(5, 6);
        Check(oLine.Ok(), "a pair of pseudo-terminals");
        TwoHubs(p2peercon232_service_factory_u8("Line.*", 5),
                p2peercon232_client_factory_u8 ("Line.Server", 6));
    }

    std::printf("[3] Direct Memory eXchange, in one process\n");
    TwoHubs(p2peercondmx_service_factory_u8("Line.*", "capi_serial"),
            p2peercondmx_client_factory_u8 ("Line.Server", "capi_serial"));

    targetcore_cleanup();
    std::printf(s_nFailures ? "FAILED (%d)\n" : "OK\n", s_nFailures);
    return s_nFailures ? 1 : 0;
}
