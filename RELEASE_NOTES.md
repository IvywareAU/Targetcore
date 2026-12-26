# Targetcore release notes

User-facing changes, newest first, starting with 3.4.6. The full rationale for every version,
including the ones before this file existed, is kept in `Targetcore_version.h`.

## 4.2.0

A minor release: the C API grows and nothing in it is removed or changed. It also fixes a memory
error that a logged-in peer could cause, so upgrade if you accept connections from others. It needs
Msgcore 5.0.0 or later. Every wire format is the same, and no program needs a rebuild.

- **Serial lines and in-process links in the C API.** `p2peercon232_client_factory` and
  `p2peercon232_service_factory` connect two hubs over an RS-232 port, by COM number;
  `p2peercondmx_client_factory` and `p2peercondmx_service_factory` connect two hubs in one process
  through memory. Each has a `_u8` twin, and the result goes to `p2peerhub_post_con`. The line runs
  at 115200 baud, 8N1. DMX here is Direct Memory eXchange, not the DMX512 lighting protocol.
- **The C API reports what became of a connection.** `p2peerhub_set_con_sink` (and its `_u8` twin)
  calls you when a service starts listening, a connection opens, one closes and one fails, with the
  peer's address, the error, and whether the library will try again by itself.
- **Fixed: a hub could read a message it had already released.** It happened when a connection was
  dropped straight after delivering a message, for instance because the next message was refused.
  Every release from 3.0.0 is affected. Nothing was written to that memory or sent to the peer.

## 4.1.0

A minor release: the C API grows and nothing in it is removed or changed. It needs Msgcore 5.0.0 or
later. Every wire format is the same.

- **Named pipes in the C API.** `p2peerconpipe_client_factory` and `p2peerconpipe_service_factory`
  (and their `_u8` twins) connect two processes on one machine; give the result to
  `p2peerhub_post_con` as you do a TCP connection. Pipes on other machines are refused.
  `p2peerconpipe_set_sddl` chooses which local accounts may connect; without it, only the account
  that created the pipe, LocalSystem and Administrators can.
- **A pipe client that cannot connect tries again sooner.** It waited 20 seconds, and clients that
  collided kept colliding: 20 clients starting together took up to 160 seconds to connect, and now
  take about half a second, on Windows and Linux. While there is no pipe the client tries every
  second, and reports the error once instead of on every attempt. A delay you set yourself in
  `m_uAutoRestart` is kept.
  This applies to `P2PeerConPipe` and `P2PeerConShm`; TCP still waits 20 seconds.
- **Fixed: a use of freed memory after `p2peerhub_post_con` returned 0.** The header says a refused
  connection is still yours to destroy, but the library had already destroyed it, so destroying it
  or posting it again used freed memory. This affected TCP connections in every earlier release.
- **An error in a hub's handler is no longer also dumped to standard output.** It is still reported
  through the log as before.
- **Fixed: 32-bit Windows builds with the OpenSSL P-256 backend did not link.** That backend is the
  default when you build with CMake. The project file uses Windows' own cryptography on 32-bit and
  was not affected.
- **Rebuild C++ code that uses `P2PeerConPipe` or `P2PeerConShm`**, or a class derived from either:
  both are 24 bytes larger. Programs that use only the C API need no rebuild.

## 4.0.2

A patch release for package builds. The library code is the same as 4.0.1, apart from the version
number. It needs Msgcore 5.0.0 or later; the NuGet package comes with Msgcore 5.0.1.

- **Targetcore builds on its own with CMake**, outside the MSCS solution, which is what a package
  manager such as vcpkg needs. It finds an installed Msgcore with `find_package(Msgcore)` and takes
  Msgcore's private headers from `MSGCORE_SOURCE_DIR`. The Readme section "The sibling dependencies"
  has the options.
- **On Linux, `libtargetcore.so` no longer re-exports OpenSSL or liburing symbols** when those
  libraries are linked statically.
- The NuGet package's description and tags now match searches for 'peer to peer' and 'message routing'.

## 4.0.1

A patch release for the NuGet package. The code is the same as 4.0.0, apart from the version number.
It needs Msgcore 5.0.0 or later; the NuGet package comes with Msgcore 5.0.1.

- **The NuGet package has an icon**, and its title, description, tags and README say what Targetcore
  is: a peer-to-peer networking and messaging library for C and C++.

## 4.0.0

A major release, made together with Msgcore 5.0.0, which it needs. **Targetcore no longer uses MFC or
ATL on Windows.** It builds in a Visual Studio without those components, and `Targetcore.dll` no
longer needs `mfc140u.dll`.

**If you use the C API (`Targetcore_c.h`) or the NuGet package**, nothing changes in your code. The C
API, the message image and every wire format are the same, so 4.0.0 and 3.18.0 hubs can talk to each
other.

**If you use the C++ classes, rebuild every program against the new headers of both libraries.**
Class sizes and exported names have changed, so do not mix old and new builds.

### `P2PString` replaces `CString`

The C++ API now takes and returns `P2PString`. MFC programs can go on using `CString` in their own
code. Creating a `CString` from a returned string still works, and so does passing one for a
`const CString&`. **Assigning to a `CString` that already exists needs `.GetString()`:**

```cpp
csWhy = pEVT->GetMessage();               // before: now an ambiguous conversion
csWhy = pEVT->GetMessage().GetString();   // now
```

`P2PString` converts to both `CString` and `const wchar_t*`, and `CString` can be assigned from
either, so the compiler does not choose. The new line also compiles with older versions, so you can
change your code before you upgrade. These need an edit too:

- **`?:` with a `P2PString` on one side and a `CString` on the other.** Make both sides a `CString`:
  `pEVT ? CString(pEVT->GetMessage().GetString()) : CString(L"none")`.
- **A library function that fills in a `CString&`.** Pass a `P2PString`.
- **A string passed for `%s`** in `Format` or `printf`. Write `(LPCWSTR)str` or `str.GetString()`.
  Compile with `/we4840` to find any that are left.

The [Msgcore 5.0.0 release notes](https://github.com/IvywareAU/Msgcore/blob/master/RELEASE_NOTES.md)
have more examples.

### Other changes for C++ programs

- **Includes.** The Targetcore headers no longer include MFC for you. A program that uses MFC includes
  `afxwin.h` itself, before the Targetcore headers.
- **Connections are no longer a `CObject`.** `P2PeerConPlc` has no base class, so `P2PeerCon` classes
  have no `CRuntimeClass`, and `DECLARE_DYNCREATE` cannot name them as a base.
- **The log class.** `MsgexceptionLog` uses `std::tm` where it had `COleDateTime`.
- **Removed:** `P2PresourceState` and `MANAGE_RESOURCE_STATE`, which nothing in Targetcore used.
- **MFC exceptions from a message handler** are still caught by the pump. They are reported as an
  unknown exception, without their own text.
- **`DEBUG_NEW`.** The public headers no longer redefine `new`.

### Fixes

- **Moving a message to a window crashed in a program with no MFC application object.**
  `P2PeerContextSwap(HWND, UINT)` read `AfxGetApp()`, which is null there. With a null window, the
  message now goes to the thread that called `StartupP2Pmsg()`. On Linux, that case used to send the
  message round the hub's own pump for ever.
- **`SpawnPump` and `SpawnHub` left a thread handle open** when the pump or hub ended before they
  found it and they returned 0. A race on the pump's ID is fixed too.
- **`ClosePump` could wait for ever** for a pump thread that had run out of memory.

## 3.18.0

A minor release; it needs Msgcore 4.2.0. The flat C API gains two functions and nothing on it is
removed or changed. The message image is unchanged.

- **New: a message's body through the C API.** `p2peermsg_body` returns the tree a message carries
  under its Msg node, such as a `Ui.Set`, as a Msgcore field handle to build and read with
  `Msgcore_c.h`. Before, the C API could reach only a message's raw bytes, so no language but C++
  could send or read a message with a body.
- **New: a receive sink that is handed the message.** `p2peerhub_set_msg_sink` passes the message
  itself, lent for the call, so its body can be read. `p2peermsg_destroy` and the post functions
  refuse a lent message.

## 3.17.0

A minor release, made together with Msgcore 4.1.1, which it needs. **Upgrade: it fixes a double free
that any connected peer could cause.** **Upgrade both ends before relying on sealed P3P bodies:** an
older destination would hand the packed body to the application as raw bytes.

No exported class layout changes. New exported methods: `P2PeerMsg::GetAttestPayload`,
`IsSealedP3P`, `HasP3PBody`, `HasBody`, `PackP3PBody`, `StripP3PBody`, `RestoreOpened` and
`IsPrefixValid`;
`SetSealed` gains a defaulted `bP3PBody` parameter. The wire format of every message that already
worked is unchanged.

- **Relay attestation works for messages with an ID and a P3P body.** With `RequireRelayAuth` on
  (the default) and an identity set, such a message (built as `new P2PeerMsg(L"Id")` and filled
  through `r_datn()`) made the sending hub throw on its send path, and the **link dropped**. The
  signature read `P2PeerMsg::Data()`, which only a raw payload (`P2PeerMsg32`) has. Both the
  signature and the receiving check now cover `P2PeerMsg::GetAttestPayload`:
  - a raw payload: exactly `Data()`/`DataSize()`, so those signatures are unchanged byte for byte;
  - a P3P body: a canonical encoding of the body (names, types, values, attributes and children,
    in order), the same on Windows and Linux and unchanged by copying or relaying.

  A body the encoding cannot cover (a list or vector element, nesting deeper than 64) is sent
  unattested, with a warning, as any message that cannot be signed is. The call on the send path is
  now also guarded, so no exception from it can drop a link. Tests: `p2p_authancestor` phase 2b
  (fails with exit 6 on the old code: "Receive failure"), and five `unit_suite` cases including a
  golden vector.
- **End-to-end sealing covers messages with an ID and a P3P body.** The seal skipped any message
  whose `DataSize()` was 0, which is every P3P body, so a **relayed** one was sent unsealed with
  `RequireSeal` on, silently.
  - **Sender:** packs the body (a tag, then the image of a carrier message), seals it, strips the
    body and marks the seal with a fifth byte, 'P'.
  - **Destination:** rebuilds the body only when the marker and the tag inside the authenticated
    plaintext agree.
  - A sealed P3P body is only ever sent as the compact copy, so its stripped plaintext stays off
    the wire. If the copy fails, the message is dropped.
  - A raw payload is sealed exactly as before.
  - **Needs this version at both ends** for P3P bodies: an older destination would hand the
    packed image to the application as raw bytes.
  - Tests: `p2p_sealwire` phase 3 (fails with the old check), and five `unit_suite` cases.
- **Fixed: a double free on receive, reachable by any peer.** A frame whose root cell was not a
  message prefix made `P2PeerMsg(VBListIOmage*, len)` throw after its base had adopted the image;
  the image was freed by the base and again by the connection's cleanup. The image constructors no
  longer throw after adoption (nor write the posted flag past a short prefix), and
  `P2Peerio::RecvP2PeerMsg` refuses such a frame through the new `P2PeerMsg::IsPrefixValid()`,
  freeing it once. Test: `p2p_fuzzframe` case 18 (reports the double free on the old code).
- **Fixed, with Msgcore: a crash in the acceptance walk.** Some corrupted frames passed the heap
  walk and crashed `AssertValid` in Release. Msgcore's `P3PmsgCurs::Goto` now checks each block of
  an image heap before reading it. Test: two Release-only `unit_suite` cases flip every byte of a
  frame and of a sealed body.
- **A swap to the UI thread that cannot be posted is reported, not lost.** `SwapContextP2Pmsg` now
  hands the message to the window only when `PostMessage` succeeds. When it fails, the message is
  released, and its source gets `P2Pevent_UNDELIVERABLE` naming the `PostMessage` error. An
  exception message is dropped with a trace instead, so reports cannot cascade. Before, the message
  leaked silently (8 heap blocks per message, measured). Test: `TargetcoreSuite` "a swap to a
  destroyed window is reported undeliverable and does not leak". Windows only; off Windows
  `PostMessage` is a stub that always succeeds.
- **`TargetcoreLog.h`, `P2PeerTarget.h` and `P2PmsgMaps.h` compile on their own.** They relied on
  `stdafx.h` and on include order. `ATLComTime.h` is included on Windows only.

## 3.16.1

A patch release with one fix. The flat C API, every exported class layout and every wire format are
unchanged. It needs Msgcore 4.1.0, as 3.16.0 does.

- **An event sink callback can close its own sink.** `PerformP2PeventNotn` calls each sink's
  callback in turn. If a callback closed its own sink, the walk then read that sink's memory after it
  had been freed; in a Debug build it went on to throw. This was in every earlier release, but nothing
  in MSCS calls `PerformP2PeventNotn`, so only code of your own could reach it. A closed sink now gets
  nothing more, and the sinks after it are still notified.

## 3.16.0

A minor release, made together with Msgcore 4.1.0. Targetcore's internal MFC `CList` and `CMap`
collections are now standard C++ containers. The flat C API, the export list and every wire format
are unchanged. **Rebuild every C++ consumer against the new headers**: `P2Padomain`, `P2PeerCon` and
every transport, `P2PeerMsgQue` and `P2PeerExplorer` changed size. On Linux it needs Msgcore 4.1.0.

- **Each container was chosen by measurement.** Timers and event sinks are kept in vectors, the
  send queue and the pump message queue in a ring buffer (`RingQue.h`), and each hub's connection
  lists draw their nodes from a pool of their own. Against 3.15.3 on Windows, counting only results
  that held in three code placements, 25 benchmark cases are faster and 5 slower: the event sink
  list is 54% faster, the timer queue 37%, the send queue 32%, the registries 8% and the hub
  connection lists 7%; the hub's pump list and the signal queue are about 6% slower. Ubuntu agrees:
  23 faster, 3 slower. Whole-stack latency and throughput are unchanged on both. The benchmarks and
  every round's results are in `bench/mfcstd/`.
- **Connection IDs are a counter.** A `P2PconID` used to be the address of a list node, so a new
  connection could get the ID of one already dropped, and the explorer cut it to 32 bits on x64. It
  is now a process-wide counter that is never 0. Its type and meaning are unchanged.
- **Removed typedefs.** `CListP2Paddr`, `CListP2PeerMsg`, `CListP2PeerConDmx`, `CListRegHubs`,
  `CListRegPmps`, `CListRegCons` and `CMapADDR2ADDR` are gone with the containers they named.
- **An event sink callback that closes the next sink now ends the walk.** On the `CList` that was
  undefined.

## 3.15.3

A patch release with one fix. The flat C API, every exported class layout and every wire format are
unchanged. It needs Msgcore 3.7.1 or later.

- **A more urgent message is sent first, not last.** A connection sends queued messages in priority
  order, and a lower priority value is more urgent. A message more urgent than everything already
  queued went to the back instead: a `P2PeerPriHigh` message posted while `P2PeerPriNormal` messages
  were waiting left after all of them, and the queue stayed out of order for messages posted later.
  It now goes ahead of the less urgent messages, after any already queued at its own priority. It
  never goes ahead of a queued login or key-exchange message, so a connection still logs in before
  it sends application traffic. `P2PeerMsgQue::Append` had the same fault when exactly one message
  was queued.

## 3.15.2

A patch release with one fix. The flat C API, every exported class layout and every wire format are
unchanged. It needs Msgcore 3.7.1 or later.

- **Timers can be killed and cancelled however many a pump has set.** From a pump's 257th timer
  onward, `KillP2PmsgTimer` and `CancelP2PmsgTimer` looked for the timer on the wrong thread: they
  threw "pump not started", or could reach a different pump. A long-running pump that sets and
  cancels timers lost the ability to cancel them, and the leftovers piled up until
  `SetP2PmsgTimer` refused new timers at the limit of 1024. Timer IDs no longer encode the pump.
  Killing or cancelling a timer that has already fired is reported as "not located", as before,
  and so is any other ID that is not a live timer, where `CancelP2PmsgTimer` could throw.

## 3.15.1

A patch release with one fix. The flat C API, every exported class layout and every wire format are
unchanged. It needs Msgcore 3.7.1 or later.

- **Pump timers fire on time when more than one is pending.** A pump fires its timers from the
  front of a queue that must be sorted by deadline, and setting a timer put it in the wrong place.
  A timer that was due could wait behind a later one, by up to that later timer's whole delay. For
  example, timers set for 10, 20 and 30 seconds fired at 10, 30 and 30 on Windows. On Linux, two
  timers set in increasing order already fired in reverse. Timers now fire in deadline order, and
  timers with the same deadline fire in the order they were set.

## 3.15.0

A minor release that adds an optional, Windows-only debug hub for TargetcoreTools' debugger. It is
compiled only when you ask for it: every build made without the option is the same as 3.14.0. The
flat C API, every exported class layout and every wire format are unchanged. It needs Msgcore 3.7.1
or later.

- **`P2P_DEBUG_HUB`, a build option, off by default.** Configure with `-DP2P_DEBUG_HUB=ON`, or build
  the `DebugHub` configuration in Visual Studio. It is refused on Linux.
  - **Without it, nothing changes.** The debug-hub source compiles to nothing; Release still exports
    the same 1119 functions, and no build carries debug-hub code.
  - **With it, a process started with `P2P_DEBUG_HUB_PORT=<port>`** runs its own hub that one
    debugger (the TargetcoreTools VS Code adapter) can attach to over an authenticated TCP
    connection. Without that variable the hub does not start.
- **What the debugger can do:**
  - **Watch:** see the hub tree, pump threads and queues, and a decoded tail of the messages each
    hub dispatches. While nobody watches, the cost is one memory read per message.
  - **Break and step:** hold a pump before it handles a message that matches a breakpoint, or on
    pause, then step it one message at a time. A held pump is always released when the debugger
    resumes it or disconnects. `P2P_DEBUG_HUB_HOLD=off` turns holding off. Holding is refused while
    the process has an RS-232 or DMX512 connection open, unless `P2P_DEBUG_HUB_HOLD=force`.
  - **Change and replay:** edit fields of a held message before its handler sees it, and inject a
    message into a named hub. Both need `P2P_DEBUG_HUB_WRITE=1` in the process's environment;
    without it the debugger can only watch and hold. The debugger can also record traffic, with
    each message's image, and replay it into another process.
- **Fixed in the same work:** when a debugger detached, a delayed close could end the link of the
  next debugger to attach within 200 ms.

## 3.14.0

A minor release that adds an optional latency setting for Windows; nothing changes unless you set
it. The flat C API, every exported class layout and every wire format are unchanged. It needs
Msgcore 3.7.1 or later.

- **Spin-before-park, `P2PMSG_SPIN_US=<microseconds>`**: off by default, and on Windows only.
  - **What it does:** before a hub's pump thread goes to sleep waiting for work, it keeps
    checking for up to that long, clamped to 1000. A message or socket completion that arrives
    inside that time is handled without the ~16 µs Windows takes to wake a sleeping thread.
  - **It backs off by itself.** When the checking keeps finding nothing, the pump stops spinning
    for a while, then tries again.
  - **Read once at startup.** Set it in the environment before the process starts.
- **It helps only when the setting is longer than the time the hub sits idle between messages.**
  Measured on Windows (6 cores / 12 threads), hubs chained over TCP:
  - two hubs exchanging messages, at 100: median latency 108 → 70 µs (−35%), for about 12% more
    CPU per message, throughput unchanged;
  - four hubs in a chain, at 200: median 206 → 155 µs, less steady, and over twice the CPU;
  - settings shorter than the idle time only cost CPU.
- **It costs a CPU core while it spins.** Use it on latency-sensitive boxes with cores to spare,
  not where hub threads already compete for cores.
- **On Linux the setting is ignored.** Measured there, every value made latency worse: a socket
  read completes only when the thread enters the kernel, so checking early finds nothing.
- `P2PMSG_SPIN_STATS=1` prints how often the spin found work, once at exit.

## 3.13.0

A minor release: sealed and signed traffic is much cheaper on Windows. The flat C API, every
exported class layout and every wire format are unchanged. It needs Msgcore 3.7.1 or later.

- **Windows x64 now does its P-256 key agreement and signatures with OpenSSL instead of CNG.**
  On the same CPU, CNG's P-256 was 2–5 times slower than OpenSSL's. AES-GCM, SHA-256, HMAC, HKDF
  and random numbers stay on CNG. Win32 builds keep CNG for everything.
- **Measured on Windows, on a chain of four hubs over TCP:** with sealing (the default), CPU per
  message drops by 56%, throughput rises by 163% and latency falls by 43%. With relay signatures
  only, CPU per message drops by 42% and throughput rises by 132%. Sealing one message costs 70%
  less and opening one 54% less.
- **Nothing changes on the wire.** Windows now sends exactly the bytes a Linux peer always has, and
  hubs on 3.12.0 and earlier, on either platform, talk to 3.13.0 as before.
- **Building on Windows x64 now needs OpenSSL**, pinned by `vcpkg.json`. Install it once, in the
  Targetcore directory, from a Developer Command Prompt:
  `"%VSINSTALLDIR%VC\vcpkg\vcpkg.exe" install --triplet x64-windows-static-md`. Both the CMake
  build and `Targetcore(2026).vcxproj` use it, and both stop with that command in the message if it
  is missing. `-DTARGETCORE_EC_BACKEND=cng` builds the old way.
- **Targetcore.dll contains OpenSSL's libcrypto**, linked statically, so no new file ships beside
  it. The static `DebugLib` and `ReleaseLib` archives contain it too, so code that links them needs
  no new input. OpenSSL is Apache-2.0 licensed; `cmake --install` places its licence in
  `share/licenses/openssl`, and a redistributed binary must carry it.
- Ed25519 was measured and not adopted: it is slower than P-256 for signing and verifying on both
  Windows and Linux, and it would have changed the wire format.

## 3.12.0

A minor release: an optional sealing mode that makes sealed traffic much cheaper. Nothing changes
unless you turn it on. Four functions are added to the flat C API and none is changed. Every wire
format the default writes is unchanged. It needs Msgcore 3.7.1 or later.

- **Context mode for end-to-end sealing**, off by default. `SealModeOutbound(SealMode_Context)`
  (C: `p2peerhub_seal_mode_outbound(h, 1, maxMsgs, maxSecs)`) lets a hub reuse one key exchange
  per reader for a run of messages, a *context*, instead of doing one per message. A context ends
  after 4096 messages or 300 seconds, whichever comes first. Both limits can be changed; they are
  clamped to 1–1,048,576 messages and 1–86,400 seconds. Changing either, or the mode, starts a new
  context.
- **Measured on a chain of four hubs over TCP, all sealed:** CPU per message drops by 50% on
  Windows and 33% on Linux; throughput rises by 121% and 57%.
- **What it costs is forward secrecy at the sender.** In the default mode, someone who later reads
  the sending process's memory recovers nothing already sent. In context mode they recover the
  current context's messages. Nothing changes for a compromised reader.
- **Every hub you seal to must run 3.12.0 or later, and nothing checks this for you.** The reader
  of an end-to-end seal is usually several hops away and never logs in to the sender, so there is
  no handshake to learn its version from. An older reader refuses the message with "sealed body
  version not understood"; nothing is ever sent unsealed. `SealModeOutbound(SealMode_PerMessage)`
  turns it back off.
- **Hubs on 3.12.0 open context-mode messages by default**, so readers need no configuration.
  `SealModeAccept(false)` (C: `p2peerhub_seal_mode_accept(h, 0)`) refuses them, for a hub that
  wants per-message forward secrecy on everything it receives. Each context message carries a
  sequence number, and a reader refuses one it has already seen while `RefuseSealReplay` is on.
- **Loading a new identity or reloading the allow list starts new contexts**, on both the sending
  and the reading side.
- **Recompile C++ code that calls `TryReadPosture`.** `P2PeerHub::Posture` gained four fields at
  the end: `nSealMode`, `nSealCtxMsgs`, `nSealCtxSecs` and `bSealAcceptCtx`. Code built against an
  older header passes a structure that is too small. The flat C API is not affected.
- **New C functions:** `p2peerhub_seal_mode_outbound`, `p2peerhub_get_seal_mode_outbound`,
  `p2peerhub_seal_mode_accept`, `p2peerhub_is_seal_context_accepted`. The flat C API now has 107
  symbols.

## 3.11.3

A patch release: sealed and relayed messages cost less to handle. The flat C API, every exported
class layout and every wire format are unchanged. It needs Msgcore 3.7.1 or later.

- **Checking whether a message is sealed, and reading its relay attestation, now takes one
  lookup instead of two**, and no longer leaves a lookup structure allocated on the message.
- **Places that read a message's address twice to copy it once now read it once.**
- **Measured on a chain of four hubs over TCP:** on Linux, sealed traffic runs 3.9% faster with
  5% less CPU per message and 8 fewer allocations per message; unsealed traffic runs 7.2%
  faster. On Windows, sealed traffic is unchanged within noise and unsealed runs 2.5% faster.
- No change in what is sealed, routed, accepted or refused.

## 3.11.2

A patch release: a shared-memory connection can no longer stall. The flat C API, every exported
class layout and every wire format are unchanged. It needs Msgcore 3.7.1 or later.

- **A shared-memory connection that was sending and receiving at once could stop** until its
  timeout. If the outgoing ring was full and the peer emptied it at the same moment, the side
  could go to sleep waiting for a wake-up that the peer had no reason to send, while the peer
  waited for that side's data. It now sleeps only when every pending send and receive has really
  parked, and otherwise tries again.
- **Seen on Linux only:** the `shm_xproc` test hung in 4 of 150 runs before the fix and in none of
  450 after. Windows never showed it, and its shared-memory tests stay green.
- TCP and pipe connections are not affected.

## 3.11.1

A patch release: a process holding many hubs sends faster on Linux. The flat C API, every exported
class layout and every wire format are unchanged. It needs Msgcore 3.7.1 or later.

- **"Is this address a hub in this process?" is answered from an index** of hub addresses instead
  of a walk of every hub in the process, which ran under the process hub lock for every message
  not on its last hop. The answers, and what they decide about unsealed bodies, are unchanged.
  Debug builds check every answer against the walk and abort on a disagreement; on Linux, build
  with `-DP2P_ROUTE_CHECK` to get that check.
- **The check builds' mismatch markers now print on Linux.** They were silent once a warning had
  been written to stderr. The checks themselves worked: a mismatch still throws (3.11.0's) or
  aborts (the new one).
- **It matters to a process holding many hubs**, not to a hub with many connections from other
  processes.
- **Measured on Linux** (`perf_fanout fan`, every hub in one process, the last connection,
  p50): throughput rose 66% and 74% at 250 connections (two runs) and 11% to 14% at 64. At 16 it
  rose 3% (one run); at 1 the change was within noise. From 1 to 250 connections it no longer
  falls (38% before).
- **Measured on Windows: no throughput gain, and a small cost.** Two runs, 8 and 12 rounds. The
  cause of the cost at 16 and 64 connections is not known.

| Windows, 3.11.1 against 3.11.0 | Run 1 | Run 2 |
|---|---|---|
| throughput, 1 connection | −1.9% (better in 4 of 8) | −0.3% (5 of 12) |
| throughput, 16 | −0.3% (2 of 8) | −1.1% (2 of 12) |
| throughput, 64 | −1.7% (2 of 8) | −2.1% (3 of 12) |
| throughput, 250 | +0.8% (5 of 8) | +0.5% (8 of 12) |
| latency, 250 (lower is better) | −2.7% (7 of 8) | −2.6% (12 of 12) |

## 3.11.0

A minor release: routing to a hub with many connections is faster. The flat C API, every exported
class layout and every wire format are unchanged. It needs Msgcore 3.7.1 or later.

- **The hub finds a message's connection through an index** on the address segment below the hub,
  instead of asking every connection in turn. The test and the connection a message takes are
  unchanged.
- **A C++ class derived from `P2PeerCon` must not write `m_oThatP2Paddr` directly after login**;
  its messages may be mis-routed. Writing it before login is fine, and connections that never
  log in are routed as before. Debug builds check every pick against the full walk and stop on a
  disagreement; on Linux, build with `-DP2P_ROUTE_CHECK` to get that check.
- **Measured** (`perf_fanout fan`, the last of 250 connections, p50): throughput to it rose 41%
  on Windows (37.5k → 53.0k msg/s) and 36% on Linux (13.1k → 17.9k). Between 1 and 64 connections
  it moved between −1% and +13%. Throughput still falls as a hub gains connections: from 1 to 250
  by 7% on Windows (33% before) and by 38% on Linux (49% before).

## 3.10.1

A patch release: a received message is now checked for a forged structure before it is
dispatched. The flat C API and every wire format are unchanged. **It needs Msgcore 3.7.1 or
later.**

- **A frame with a forged object graph is refused instead of hanging or crashing the hub.**
  3.10.0 (below) said received messages were checked as before. That was wrong on one path: the
  check that accepts a frame proves its block structure but not the *graph* those blocks form,
  and the whole-tree check that would was not run on the receive path. A frame carrying a
  sibling chain linked back on itself hung the hub thread inside reading the message's source —
  reachable by any logged-in peer — and one with a descendant pointing at an ancestor overflowed
  the stack. The hub now runs the whole-tree check (bounded against both by Msgcore 3.7.1) on
  every inbound application message before it is routed, and drops the connection on a bad one,
  as it does for any malformed frame. A well-formed message is unaffected.

## 3.10.0

A minor release: a shared-memory transport, and a much cheaper round trip on every transport.
The flat C API and every wire format are unchanged. **It needs Msgcore 3.7.0 or later.**

- **Recompile C++ code.** `P2Peerio` gained five virtual functions, so any class derived from it
  must be recompiled, and the `P2PeerMsgnn` constructors now call a function new in this DLL, so
  a program compiled against these headers needs 3.10.0. Programs using only the flat C API need
  no change.
- **Shared memory between processes on one host** (`P2PeerConShm`). A named pipe, or a local
  socket on Linux, still makes the connection, controls access and notices a peer that dies; the
  messages go through shared memory. On Windows it needs Windows 8 or later
  (`P2PeerConShm::IsSupported`).
- **Messages this process builds are no longer validated in Release.** Msgcore 3.7.0 turns
  `g_bP2Pmsg_AssertValid` off by default in Release, and the pump queue now follows that switch
  for the hub's own posts. Set `P2P_ASSERT_VALID=1` to turn it back on. (This note originally
  claimed received-message checking was unchanged; that was wrong on one path — see 3.10.1, which
  adds the structural check a received message was missing.)
- **Fewer repeated header reads, and addresses built in one pass.** Message images are identical,
  byte for byte.

| `perf_ab`, two processes, 64 B, p50 | Windows 3.9.1 | Windows 3.10.0 | Linux VM 3.9.1 | Linux VM 3.10.0 |
|---|---|---|---|---|
| round trip, TCP | 164 µs | 117 µs | 236 µs | 176 µs |
| round trip, pipe | 139 µs | 92 µs | 193 µs | 158 µs |
| round trip, shared memory | 140 µs | 90 µs | 189 µs | 158 µs |
| pipelined, TCP | 19.6k msg/s | 35.2k msg/s | 11.0k msg/s | 16.2k msg/s |
| pipelined, pipe | 20.3k msg/s | 37.2k msg/s | 11.2k msg/s | 16.6k msg/s |
| pipelined, shared memory | 20.3k msg/s | 37.3k msg/s | 11.3k msg/s | 16.4k msg/s |

The shared-memory 3.9.1 columns are the 3.10.0 transport without the round-trip changes; 3.9.1
itself had no such transport. Shared memory clearly beats TCP on one host and is about level with
a pipe for small messages.

## 3.9.1

A patch release: routing to a hub with many connections is faster. The flat C API, every
exported class layout and every wire format are unchanged. It runs on Msgcore 3.5.1 or later.

- **The route walk measures each address once.** Finding the connection a message leaves by
  tests every connection in turn, and each test re-measured the destination, the hub and the
  connection's address. The lengths, and whether the hub itself covers the destination, are
  now taken once per message and once per connection. The tests, their order and the
  connection a message takes are unchanged; Debug builds check every answer against the 3.9.0
  test and stop on a disagreement.
- **Measured** (`perf_fanout fan`, the last of 250 connections, p50): throughput to it rose
  30% on Windows (19.8k → 25.8k msg/s) and 26% on Linux (10.3k → 13.0k). One connection and
  64 connections move by 5% or less. The walk is still one pass over the connections, so
  throughput still falls as a hub gains connections.
- **CI.** A push to master no longer re-runs the sanitizer and solution-build workflows for a
  commit that already passed on its branch, tags no longer start a CI run of their own, and
  the release workflow names the newest run that actually tested the commit. This is the
  first release made that way.

## 3.9.0

A minor release: a connection sends everything waiting in its queue with one write, up to 64
messages or 64 KB, instead of one write per message. Each message is still sealed, checked
against the frame limit and encrypted on its own, so the bytes on the wire are exactly what
would have gone out before, and any receiver reads them. Order is kept. A message too big for
the frame limit is still refused and reported, and the rest of the batch goes out. The flat C
API, every exported class layout and every wire format are unchanged. It runs on Msgcore 3.5.1
or later.

| 64 B, 5 rounds, gather off vs on | Windows | Linux VM |
|---|---|---|
| pipelined throughput | +56.6% | +43.9% |
| CPU per message, pipelined | −38% | −32% |
| fan-out to 64 connections, throughput to the last | +84.0% | +26.5% |
| one-way latency | flat | flat |
| system calls (Linux) | — | −73% |

It applies to TCP, named pipe and serial connections. In-process (DMX) connections and
transports that frame their own bytes are unchanged. `P2P_SEND_GATHER=0` in the environment
turns it off.

Why a minor version: `P2Peerio` gains public methods (`CanGatherSend`, `ResetStaged`,
`StageP2PeerMsg`, `GatherFull`, `SendStaged`) and `P2Peerio.h` the gather layout
(`P2PeerioSendGather`). None is virtual, so no vtable slot moves.

## 3.8.0

A minor release: a connection reads everything that has arrived in one go and then hands out
every complete message in it. Until now each message took two reads from the socket, one for
its 8-byte header and one for the rest. The checks a frame must pass are unchanged and refuse
the same frames with the same messages. The flat C API, every exported class layout and every
wire format are unchanged. It runs on Msgcore 3.5.1 or later.

| 64 B, 5 rounds, base 3.7.6 | Windows | Linux VM |
|---|---|---|
| one-way latency | −6.1% | −5.7% |
| fan-out to 64 connections, throughput to the last | +14.2% | +10.2% |
| fan-out to 64 connections, full round | −11.6% | −3.9% |
| pipelined throughput | −1.5% | +2.0% |
| system calls per message (Linux) | — | −27% |

Pipelined throughput does not improve yet: that path is limited by the sending side, which is
the next change.

Why a minor version: `P2Peerio.h` gains the receive buffer's layout (`P2PeerioRecvRing`) and
inline helpers (`P2PeerioRecvRequest`, `P2PeerioRecvPending`). Code that subclasses `P2Peerio`
and writes into a receive `OVERLAPPEDcon`'s buffers itself, as a test harness might, must use
them. Subclasses that override `RecvP2PeerMsg` are not affected. Each connection that has
received holds a 16 KB receive buffer.

Also fixed: the 3.7.6 DLL's binary file version resource read 3.7.5.0. Its version strings were
right.

## 3.7.6

A patch release: timers fire on time. A PITimer's deadline used to be counted in whole seconds
of wall-clock time, so a timer set for 50 ms fired anywhere from almost immediately to a full
second later, and a change of the system clock moved every pending timer. Deadlines now use a
monotonic millisecond clock. The one-second wait for a connection in the demultiplexer had the
same fault and is fixed the same way. The flat C API, every exported class layout and every wire
format are unchanged. It runs on Msgcore 3.5.1 or later.

| 50 ms timer, re-armed 10 times | 3.7.5 | 3.7.6 |
|---|---|---|
| time to fire, Windows | 708–1014 ms | 49–51 ms |
| time to fire, Linux VM | — | 50–64 ms |

## 3.7.5

A patch release: reading a message's source, destination or scope address takes one lookup
instead of two and no heap allocation. The answers are the same, and the flat C API, every
exported class layout and every wire format are unchanged. It runs on Msgcore 3.5.1 or later;
the lookup is allocation-free from Msgcore 3.6.1.

| 64 B, 5 rounds, base 3.7.3 on Msgcore 3.6.1 | Linux VM | Windows |
|---|---|---|
| allocations per delivered message | 34 → 30 | — |
| `perf_ab` throughput | +9.5% | +0.5% |
| `perf_ab` one-way latency | −5.3% | −1.7% (CPU −13%) |
| fan-out to 64 connections, throughput to the last | +8.7% | +2.0% |

## 3.7.4

A patch release that changes build settings only. The Visual Studio project now builds Release
with full inlining (`/Ob2`) instead of explicit-inline-only (`/Ob1`), matching the CMake build.
The source, the flat C API, every exported class layout and every wire format are unchanged.

| `perf_ab`, 64 B, Windows Release, Visual Studio-built DLLs | 3.7.3 + Msgcore 3.6.1 | 3.7.4 + Msgcore 3.6.2 |
|---|---|---|
| one-way latency p50 | 105.0 µs | ~94 µs |
| throughput | 21.9k msg/s | ~26.4k msg/s |

## 3.7.3

A patch release: a message pump no longer takes a process-wide lock on every visit, and a hub's
timers are guarded by one lock instead of two. The flat C API, every exported class layout and
every wire format are unchanged. It runs on the same Msgcore as 3.7.2 (3.5.1 or later).

- **Fixed: timers set from two threads could corrupt the pump's timer list.** Timers set for a
  connection, and the pump reading its timers, used one lock; timers set for a `P2Peerio` or a
  `P2PeerTarget`, and `NextP2PmsgTimer`, used another. It needed a connection timer armed from
  another thread at the same moment and has not been seen to fire. All timer operations now
  take the pump's own lock.
- **A pump visit takes no process-wide lock.** Each pump finds itself without the lock that
  every thread posting to it also takes. Throughput and latency are unchanged within
  measurement noise; contended lock waits fall.

## 3.7.2

A patch release: routing a message to a hub's later connections no longer slows down with the
square of the connection count. The flat C API, every exported class layout and every wire
format are unchanged. It runs on the same Msgcore as 3.7.1 (3.5.1 or later).

- **One walk per route.** Finding the connection a message leaves by used to take the
  process-wide hub lock and re-scan the hub's list from the start once per connection passed.
  It is now one pass under one lock. Which connection a message takes is unchanged.
- **Measured** (`perf_fanout fan`, 250 connections, p50): the extra cost of reaching the last
  connection fell from 75 to 18 µs on Windows and from 131 to 28 µs on Linux; throughput to it
  rose 54% and 75%. Hubs with a handful of connections see no change.

## 3.7.1

A patch release: a message quoted inside another one is quoted without its unused space. The
flat C API, every exported class layout and every wire format are unchanged. Use it with
**Msgcore 3.5.1**; it also runs on 3.5.0.

- **Error and exception reports, and timer wraps, embed the live message.** These embed the
  wrapped message's whole image, and that image is its heap, free space included. They now trim
  it first, as sending has since 3.7.0. An embedded message is smaller, so fewer reports reach
  the size bound where the body is left out.
- **Why now:** from Msgcore 3.5.1 a message's heap doubles when it grows, so an untrimmed report
  could have quoted up to half its message in free space.
- Unwrapping is unchanged. A trimmed embedded image is read the way any received image is.

## 3.7.0

A minor release: unsealed frames are much smaller. **Requires Msgcore 3.5.0.** The flat C API,
every exported class layout and the receive path are unchanged, and peers on older releases accept
the new frames.

- **A frame now carries the message, not its heap.** A message's frame used to be its whole heap,
  including about 1.4 KB of free space at the end, so a 64-byte message went out as 2,032 bytes.
  Before sending, Targetcore now trims that free space (Msgcore's `TrimP2Piomage`). This applies
  on every transport (TCP, pipes and in-process DMX links), before the link cypher and the frame
  size check.
- **Measured with a 64-byte payload, the same on Windows and Linux:** an unsealed frame is 629
  bytes instead of 2,032 (−69%), and a sealed one 1,058 instead of 1,344 (−21%). Latency and CPU
  per message are unchanged on loopback. The saving is bandwidth, so it shows on real links.
- **The largest unsealed payload that fits a frame rises from 30,686 to 32,203 bytes.** A
  message's own structure now costs 565 bytes on the wire, not about 2,082.
- **Older peers accept the new frames, and this release accepts theirs.** A frame records only
  its length, and a trimmed frame passes every check a receiver makes. Tested both ways against
  3.6.0 on a real socket, with and without the link cypher, and against the C++23 bridge.
- A message can be added to after it is sent: its heap grows again as usual.

## 3.6.0

A minor release that changes one security default. The flat C API (103 symbols), every exported
class layout and the wire are unchanged.

- **`WaiveEndToEndInProcess` is now on by default.** A message to a hub in the same process,
  carried over links inside the process, is no longer sealed or signed end to end. Those two
  protections were 93% of the CPU per message on a default hub. Per-hop protections (key
  agreement, the signed login and the link cypher) are unaffected.
- **The waiver is now checked on every hop, which is what makes it safe as a default.** Until now
  it was opt-in, because it trusted that a route between two hubs in one process never left the
  process. With hubs A and C in one process and B on another host, wired A-B-C, A's message to C
  crossed to B in clear text. Now:
  - A hub waives only on a link that stays in the process, and only when both the sender and the
    destination are hubs in this process. In A-B-C, A seals and signs as before. Messages from
    any other source, including ones rewritten by a VNet mount, are handled as before.
  - An unsigned message from a hub in this process is accepted only if it also arrived over a
    link that stays in the process.
  - A relay refuses a waived, still-unsealed message rather than send it over a link that leaves
    the process. It logs a warning saying so.
  - Only in-process (DMX) links count as staying in the process. Every other transport, including
    TCP on loopback, counts as leaving.
- **Behaviour change:** in a tree where the route between two in-process hubs passes through
  another process, such messages can now be refused instead of delivered. Before 3.6.0 they were
  either sealed (waiver off) or sent in clear (waiver on). Call `WaiveEndToEndInProcess(false)` on
  the sending hub to have them sealed and signed at the origin as before. The flat C equivalent is
  `p2peerhub_waive_end_to_end_in_process(h, 0)`.
- New exported C++ entry points, all non-virtual: `IsP2PmsgHubSealWaivedInProcess`,
  `P2PeerHub::IsSealWaivedInProcessNoLock`, `P2PeerCon::StaysInProcess` and
  `P2PeerCon::WaivedBodyLeavesProcess`.

## 3.5.1

A patch release that takes a repeated check off the message pump. Nothing exported, no class
layout and nothing on the wire changed.

- **Each message's tree is now checked once on the pump, not twice.** In Release the pump walked
  every message's whole tree when the message was queued, and walked it again when it was
  dispatched, though nothing changes the message in between. The repeat now runs only in Debug
  builds, or in Release when the environment variable `P2P_PUMP_VERIFY` is set to anything but
  `0`. That variable is read once at start-up and brings back the old behaviour.
- **The check when a message is queued stays on.** Every message received from the network passes
  it.
- Measured on Windows on a direct link (`perf_ab`, security posture A): throughput +7.5% and about 6 µs
  less CPU per message. No measurable change on Linux.

## 3.5.0

A minor release that makes the security path faster. Every accept/refuse decision is the same,
the wire is unchanged and so are the sealed bytes. The flat C API (103 symbols) and every exported
class layout are unchanged too.

New exported C++ entry points, all non-virtual:
- `p2pcng::EcdhP256::DeriveRawSecret(const EcdhP256&)` agrees with a peer key that was already
  imported.
- `p2pseal::SealToKeyed` and `p2pseal::OpenKeyed` seal and open with reader and sender keys that
  were already imported. `p2pseal::SealTo` and `p2pseal::Open` behave as before.

What changed:

- **Replay checks are now constant-time per message.** The relay and seal replay caches used to
  compare each arriving signature against every cached one, up to 4,096 of them. They are now
  indexed, with the same age trim and the same eviction order.
- **Static public keys are imported once.** A reader's agreement key and a sender's identity key
  used to be re-imported for every message. They are now cached by the policy and cleared
  whenever the allow-list is reloaded.
- Together, those two changes cut CPU per message on a sealed relay chain by 10–11% on Windows and
  15–17% on Linux.
- **Windows: hashing and AES providers are opened once per process.** SHA-256, HMAC and AES-GCM
  now share a provider, as ECDH and ECDSA have since 3.4.5. HKDF is 46% faster, which saves about
  11–16 µs per seal or open.
- **Linux: the link cypher keys AES once per direction** instead of on every frame. That saves
  about 1 µs per seal and 0.9 µs per open. An `AesGcm` object can still be used from two threads
  at once, and allocation counts are unchanged.
- **`RequireSeal` costs much less on a link that never seals.** The last-hop test now runs first
  and the scope is read once. On a direct link the overhead is about half what it was on Windows,
  and under a third on Linux.

## 3.4.9

A patch release: an oversized message no longer drops the link. The flat C API (103 symbols),
every class layout and the wire format are unchanged. `P2Peerio` gains the constant
`kSendRefusedFrame` and the non-virtual member `MeasureSendFrame`; nothing virtual was added.

- **A message too big for the link is refused and reported, and the link stays up.** Nothing
  checked a frame against the link's send limit (32,768 bytes, about 30,680 bytes of payload on
  an unsealed link), so an oversized message was sent anyway. The receiver threw on its own
  limit and dropped the connection, and the sender was never told why. `P2Peerio::SendP2PeerMsg`
  now measures the frame before it is sent, counting the link cypher when it is on, and returns
  `P2Peerio::kSendRefusedFrame`. The connection reports the message to its sender as
  `P2Pevent_UNDELIVERABLE`, with the frame size and the limit in the text, then deletes it and
  sends the next queued message.
- **A refused message no longer stalls the send side.** When the VNet gate, the seal or the size
  check refused a message, the connection stopped sending until something else was posted.
  It now takes the next queued message straight away.
- **Transports with their own framing keep their own limits.** `P2PeerioDmx`, `P2PeerioBSTR` and
  P2PeerWeb's HTTP transport override `SendP2PeerMsg` and are not affected. P2PeerWeb's 34 KB
  HTTP frames still go out.

**Behaviour change:** code that calls `SendP2PeerMsg` on a stock transport directly can now get
`kSendRefusedFrame` back. Before, it got success followed by a dropped link. The new MscsUnitTests
case `p2p_oversize` covers a plain link and a cyphered one.

## 3.4.8

A patch release: a fix to the login handshake. The flat C API, every class layout and the wire format are
unchanged; `P2PeerCon` gains four non-virtual members (`ParkForLogin`, `ReleaseLoginHold`,
`PostHandshakeP2PeerMsg`, `GetSendableP2PeerMsg`) and the state bits `ConState_LoginHold` and
`ConState_LoginParked`.

- **A dialling connection no longer sends application messages ahead of its login.** Messages
  posted while a link was down or still connecting used to leave before the `Login` that opens
  it — on a restarted link the send path could even run before `OnConnect()` — and the far end
  refused them ("Application message received before login") and dropped the link. The next
  dial met the same queue, so a hub that kept posting never got through. A `CLIENT` connection
  now sends handshake messages only (`Login`, key agreement) until its login completes, and
  `Login`/`LoginAck` go to the front of the queue. Found by P2PeerLan's `lan_join_test`, whose
  in-process Dmx link from an app's `Talk` hub failed nearly every Release run.
- **A message right behind a `Login` or `LoginAck` is no longer gated before that login is
  applied.** The receive loop posts the handshake to the pump and used to read straight on, so
  when both arrived in one completion the next message met `GateAppMsgInbound()` before
  `OnLogin()`/`OnLoginAck()` had set `ConState_Login`. The loop now stops reading until the
  pump has applied the login, then resumes — order kept, nothing admitted early, and a login
  the pump refuses drops the connection with the next message still unread.

**Behaviour change:** a `CLIENT` connection whose peer never answers its `Login` now keeps its
application messages queued instead of sending them to be refused. Every connect handler in
these repositories logs in (`P2PeerTarget::On_ConConnect`, `PeerFsMesh`).

## 3.4.7

A patch release. The flat C API (103 symbols), every class layout and the wire format are
unchanged.

### New: an external key protector (`IdProtect_External`)

The identity store can now hand the private-key payload of `identity.key` and
`agreement.key` to a wrap/unwrap function the host supplies, instead of DPAPI (Windows) or
plain storage with 0600 permissions (POSIX).

```cpp
p2pcng::SetExternalProtector(&MyWrap, pCtx);    // once, before the first key is touched
p2pcng::LoadOrCreateIdentity(path, key, &created, p2pcng::IdProtect_External);
```

- **What it is for:** P2PeerLan's Android app registers AES-GCM under an Android Keystore
  key. The plaintext keys exist only in memory, as DPAPI keeps them on Windows.
- **Threads:** the protector may be called on any thread that loads or saves a key, pump
  threads included. It must not wait on the UI.
- **Failures:** with no protector registered, an External save or load fails
  `IdErrUnsupported` and writes nothing. A protector that refuses (wrong key, tampered blob)
  gives `IdErrProtect` / `IdErrUnprotect`.
- **Existing files:** they load exactly as before; the container records the protection.

**Compatibility:** a build older than 3.4.7 refuses a key file with protection 3
(`IdErrFormat`). Only a host that registers a protector writes one.

## 3.4.6

A patch release that brings **Android**. The flat C API (103 symbols), every class layout and the
wire format are unchanged, and a Windows build compiles to the same code. It needs Msgcore 3.4.1.

### New: Android (NDK)

Targetcore now builds with the Android NDK (clang, libc++, bionic) for `arm64-v8a` and `x86_64`,
API 29 and later. P2PeerLan's Android app is the first consumer: it runs the cores natively.

- **`P2P_IO_BACKEND`** (`uring` | `epoll`) chooses the async I/O backend.
  - `epoll` is Msgcore 3.4.1's new backend. It is the default when building for Android,
    because Android blocks io_uring for apps.
  - Linux keeps `uring` by default.
  - liburing is now required only for the `uring` build.
- **Message maps work under clang.** The `BEGIN_*_MAP` macros took handler addresses as
  `&Handler`, without the class name. MSVC accepts that; clang does not, even with
  `-fms-extensions`.
  - Off MSVC, each map now names the class itself (`P2PThisClass`).
  - No map in any consumer needs editing, and the MSVC expansion is unchanged.
  - A **hand-written** map outside the macros needs `typedef YourClass P2PThisClass;`.
- **Identity store without hard links.** Android's SELinux denies `link()`, which the identity
  file's exclusive write relied on. It now falls back to `renameat2(RENAME_NOREPLACE)`, which is
  equally atomic and equally refuses to overwrite.
- `WSA_Ext.h` defines `SOCKET` only on Windows.

### Tested

- Linux, full suite: 101/101 on io_uring. 100/101 on epoll; the failure was a timing check that
  passes when run alone.
- Windows: 96/96.
- Android 14 emulator (x86_64): P2PeerLan's native suite passed 11/12. `lan_ctl_test` must run
  inside an app to bind its socket file.
- arm64 has run only under the emulator's ARM translation, not on a phone yet.
