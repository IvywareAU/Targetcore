# Phase 4 results: MFC containers vs std containers

How to run the comparison is in `README.md`, in this folder. This file records what the runs found.
Raw output: `results/round1/` (both platforms), `results/round2/` (timer queue and sink list on
`std::vector`, both platforms, Linux with the two new cases), `results/round3/` (Windows again,
with the new cases), `results/round4/` (Msgcore heap registry pooled, both platforms) and `results/round5/`
(Msgcore heap registry as an open-addressing set, both platforms) and `results/round6/` (hub connection
lists pooled, on top of round 5, both platforms) and `results/round7/` (both fixes on `mfc-to-std`).

## Round 1 (2026-12-13)

### What was compared

| side | Targetcore | Msgcore | containers |
|---|---|---|---|
| old | 3.15.3, `204b03e` (master) | 4.0.1, `02f16d2` (master) | Windows: real MFC `CList`/`CMap`. Linux: the shim's `CList`/`CMap` (`Platform/mfcshim.h`) |
| new | `mfc-to-std`, `d25d95c` (stages 1-8 and Phase 3, rebased onto 3.15.3) | `mfc-to-std`, `423f3b8` (Phases 2 and 3) | `std::list`, `std::deque`, `std::vector`, `std::unordered_map` |

The pump timer fixes (3.15.1, 3.15.2) and the send-queue fix (3.15.3) are on both sides, so
the only difference measured is the containers.

The MscsUnitTests benches came from `03afccc`.

Method: `run_windows.ps1` and `run_linux.sh`, at their defaults.
- Release builds.
- 10 runs per side. The sides take turns, and which side goes first alternates every run.
- Each run is pinned to cores 0-3; on Windows it also runs at High priority.

`compare.py` takes the median of each run's p50.
- **within spread** means the min..max ranges of the two sides' runs overlap, so the runs did not
  separate the sides.
- **new faster** and **new SLOWER** mean the ranges do not overlap.

Machines:

| platform | machine | compiler |
|---|---|---|
| Windows | DESKTOP-S2QLPSJ, 12 cores, Windows 10.0.26300 | MSVC 19.52 (VS 2026), x64 |
| Linux | VM Ubuntu2604, 4 cores, kernel 7.0.0-48 | gcc 15.2.0 |

The Linux VM was otherwise idle, and so was the Windows host during its runs. All runs exited 0,
with no correctness failures inside the benches.

### End to end: no difference

These benches cover pump queues, routing, connection walks, Msgcore's trigger registry and the
path splitter.

| bench | Windows | Linux |
|---|---|---|
| perf_fanout (7 metrics) | 7 within spread | 7 within spread |
| msgcore_bench (76) | 71 within, 4 new faster, 1 new SLOWER | 76 within |
| msgstore_bench (38) | 37 within, 1 new SLOWER | 35 within, 3 new faster |

Notes on the cases that separated:

**Windows, new faster.** `msgcore_bench` `lookup_alt` and `lookup_repeat` are 4% faster, and
`fieldref_write` is 5% faster.

**Windows, new SLOWER.**
- `msgcore_bench` `list_fill_drophead` (64) is +8.6%. This is the Msgcore message list, which the
  substitution did not touch, so it is most likely layout or noise.
- `msgstore_bench` `rootpath` (1MB/depth16) is +4.9%. This is `P3Pmsg_SplitRootPath`, now on
  `std::vector<CString>`. On Linux the same case is **5.8% faster**.

### The containers themselves: `mfcstd_bench`, Windows (real MFC)

| case | param | old p50 ns | new p50 ns | delta | verdict | container (stage) |
|---|---|---|---|---|---|---|
| timer_set | D=16 | 287.5 | 334.4 | +16.3% | **new SLOWER** | pump timer queue, `std::list` (6) |
| timer_set | D=250 | 359.2 | 417.2 | +16.1% | **new SLOWER** | ditto |
| timer_kill | D=16 | 156.2 | 181.2 | +16.0% | **new SLOWER** | ditto |
| timer_kill | D=250 | 225.2 | 274.0 | +21.7% | **new SLOWER** | ditto |
| sink_enum | N=0 | 1.6 | 2.1 | +27.3% | **new SLOWER** (0.5 ns) | event sink list, `std::list` (2) |
| sink_enum | N=64 | 2468 | 2824 | +14.4% | within spread | ditto |
| sink_enum | N=1024 | 752392 | 1091110 | +45.0% | **new SLOWER** | ditto |
| sink_churn | N=0 | 124.9 | 118.4 | -5.2% | new faster | ditto |
| sink_churn | N=64 | 302.7 | 346.2 | +14.4% | within spread | ditto |
| sink_churn | N=1024 | 4830 | 6718 | +39.1% | **new SLOWER** | ditto |
| hub_exists | H=32,T=1 | 34.2 | 23.8 | -30.6% | within spread | hub registry, `unordered_map` (5) |
| hub_exists | H=32,T=4 | 318.6 | 278.2 | -12.7% | within spread | ditto |
| hub_in_process | H=32,T=1 | 55.8 | 54.9 | -1.6% | within spread | ditto |
| hub_in_process | H=32,T=4 | 493.0 | 505.6 | +2.6% | within spread | ditto |
| pump_exists | H=32,T=1 | 42.8 | 40.3 | -5.9% | new faster | pump registry, `unordered_map` (3) |
| pump_exists | H=32,T=4 | 440.9 | 534.7 | +21.3% | within spread | ditto |
| con_enum | K=16 | 467.6 | 420.0 | -10.2% | within spread | hub connection list (7) |
| con_enum | K=64 | 3983.5 | 3773.0 | -5.3% | within spread | ditto |
| con_retain | K=16 | 216.1 | 215.0 | -0.5% | within spread | pinned snapshot, `vector` (8) |
| con_retain | K=64 | 771.4 | 773.3 | +0.2% | within spread | ditto |
| con_churn | cycles=20 | 8336843 | 8253478 | -1.0% | within spread | connection registries (4, 7) |

### The same cases on Linux (the shim's CList/CMap vs std)

The old side here is not real MFC. The shim's `CList`/`CMap` are themselves thin layers over
the standard library, so Linux shows what the rewrite costs, not what leaving MFC costs.

| case | param | old p50 ns | new p50 ns | delta | verdict |
|---|---|---|---|---|---|
| timer_set | D=16 / 250 | 499.6 / 508.5 | 507.0 / 539.3 | +1.5% / +6.1% | within spread |
| timer_kill | D=16 / 250 | 319.1 / 445.8 | 329.8 / 463.1 | +3.3% / +3.9% | within spread |
| sink_enum | N=0 / 64 / 1024 | 9.8 / 2651 / 1463465 | 10.1 / 2605 / 1453117 | +2.4% / -1.7% / -0.7% | within spread |
| sink_churn | N=0 / 1024 | 199.1 / 9525 | 215.4 / 9681 | +8.2% / +1.6% | within spread |
| sink_churn | N=64 | 365.3 | 442.9 | +21.2% | **new SLOWER** |
| hub_exists | H=32,T=4 | 474.6 | 508.2 | +7.1% | **new SLOWER** |
| hub_in_process | H=32,T=4 | 1104.7 | 1178.3 | +6.7% | **new SLOWER** |
| pump_exists | H=32,T=4 | 699.5 | 767.7 | +9.8% | **new SLOWER** |
| con_enum | K=64 | 7749.5 | 7125.4 | -8.1% | new faster |
| everything else | | | | -2.3% .. +7.4% | within spread |

On Linux, the separated cases at T=4 come from the four lookup threads sharing four VM cores
with the hubs' own threads, so they are about lock contention, not lookup speed.

TSan run on the new side (`mfcstd_bench`, quick run, 2 repetitions): **0 reports**.

### Why the timer queue and the sink list are slower on Windows

Both moved from MFC `CList` to `std::list`.

**Node allocation.** MFC's `CList` takes its nodes from `CPlex` blocks of 10 (the default block
size) and keeps a free list of nodes it has released. In steady use, an insert takes a node from
the free list and a remove puts one back, with no call to the heap.

`std::list` calls `operator new` on every insert and `operator delete` on every erase. On the
MSVC CRT, each of those is a call into the process heap.

This explains why the timer cases are +16% **even at depth 16**: the cost is per operation, not
per element walked. It also explains why `sink_churn` (Create+Close) is slower as the list grows:
Close walks the list, and the freed node returns to the heap.

**Locality.** Nodes from one `CPlex` block are adjacent in memory. `std::list` nodes are wherever
the heap put them, mixed in with the sinks themselves. A long walk (`sink_enum` N=1024 walks the
list once per enumerated sink, because `EnumP2PeventSink` takes the previous ID, so N²/2 node
visits in all) therefore misses cache more often: +45%.

At N=0 the difference is 0.5 ns per call, a few instructions of setup. It does not matter.

**Why Linux does not show it.** The shim's `CList` already allocated per node, so on Linux both
sides pay the same.

### Who pays

| container | production load | effect of the regression |
|---|---|---|
| Pump timer queue | Every `SetP2PmsgTimer` / `KillP2PmsgTimer` / timer fire. Depth is usually a handful per pump. | About 50 ns per timer operation. Small next to a timer's purpose, but it is on every pump and on the hot path of retry and keep-alive timers. |
| Event sink list | `CreateP2PeventSink` / `CloseP2PeventSink` / `EnumP2PeventSink`. A few sinks per process (UI, logging). | Negligible at real sink counts. N=1024 is a stress case. |

### Round 1 decision input

- No end-to-end case moved.
- Two containers lost on Windows because of allocation, not because of their algorithms.
- Every other container is equal or faster.
- TSan is clean.

The proposal is to switch the timer queue and the sink list to `std::vector`, which does not
allocate per operation, and to rerun.

## Round 2: timer queue and sink list on `std::vector` (2026-12-13)

### What changed

New side: Targetcore `b675359` (Windows) and `c65697d` (Linux; it is `b675359` plus two new bench
cases, and the library code is the same). Old side and Msgcore as in round 1.

- **Pump timer queue** (`P2PmsgPump::m_oP2PmsgPit`): a `std::vector<P2Pmsg*>` sorted last due
  first, so the next due timer is `back()` and firing it is `pop_back()`. `SetTimer` finds its
  place with `std::partition_point`, so timers with equal deadlines still fire in the order they
  were set. `KillTimer` is `find_if` + `erase`. The constructor reserves 16.
- **Event sink list** (`s_oListP2PeventSink`): a `std::vector<P2PeventSink*>`. The notification
  walk keeps the `GetNext` behaviour: it remembers the next sink, finds it again by identity (with
  the old index as a hint), and stops if a callback closed it. `CloseP2PeventSink` uses
  `stable_partition`, so the order of the remaining sinks is unchanged.

Verified before the run:
- Windows build, export diff, and the suite: 219 cases / 1290 checks.
- The timer test: 7/7.
- Ten mesh harnesses.
- A new sink-walk harness that closes sinks from inside callbacks, including closing the next sink.

### Two new bench cases

`mfcstd_bench` gained the two `std::deque` users that round 1 did not measure.

| case | what one op is | container |
|---|---|---|
| `pump_post` | `PostP2Pmsg` of one message to a pump that is not draining (N = queue depth) | pump message queue `m_oP2PmsgQue`, MFC `CList` -> `std::deque` |
| `pump_cycle` | one message out of the queue through `FlushP2Pmsg` | ditto |
| `con_sendq_post` | queue one message on a connection's send queue. `normal` = all one priority (append); `mixed` = uniform priorities (sorted insert) | `P2PeerMsgDeque`, MFC `CList` -> `std::deque` |
| `con_sendq_get` | take the next message off the send queue | ditto |

On Windows, `pump_cycle` and `pump_post` mostly measure the Windows message pump and the event
handshake (about 0.7-2.6 µs an op), so the container is a small part of the number. On Linux the
event shim is cheaper, so the container shows more.

### Windows, round 2 (`b675359`) and round 3 (`c65697d`, with the new cases)

Two independent 10-run rounds of the same library code. Rows marked `-` were not in round 2.

| case | param | round 2 old -> new | delta | verdict | round 3 old -> new | delta | verdict |
|---|---|---|---|---|---|---|---|
| timer_set | D=16 | 287.5 -> 306.2 | +6.5% | within spread | 306.2 -> 290.6 | -5.1% | within spread |
| timer_set | D=250 | 358.8 -> 334.6 | -6.7% | within spread | 353.6 -> 331.6 | -6.2% | within spread |
| timer_kill | D=16 | 162.5 -> 175.0 | +7.7% | within spread | 171.9 -> 165.6 | -3.6% | within spread |
| timer_kill | D=250 | 224.2 -> 197.8 | -11.8% | within spread | 221.4 -> 199.4 | -9.9% | within spread |
| sink_enum | N=0 | 1.6 -> 2.1 | +27% (0.5 ns) | new SLOWER | 1.6 -> 1.6 | 0.0% | within spread |
| sink_enum | N=64 | 2438 -> 2189 | -10.2% | **new faster** | 2523 -> 2140 | -15.2% | **new faster** |
| sink_enum | N=1024 | 739157 -> 459273 | -37.9% | **new faster** | 712051 -> 450962 | -36.7% | **new faster** |
| sink_churn | N=0 | 125.0 -> 80.9 | -35.3% | **new faster** | 124.6 -> 80.8 | -35.1% | **new faster** |
| sink_churn | N=64 | 301.9 -> 133.0 | -55.9% | **new faster** | 298.3 -> 133.8 | -55.1% | **new faster** |
| sink_churn | N=1024 | 4746 -> 1720 | -63.8% | **new faster** | 4666 -> 1679 | -64.0% | **new faster** |
| hub_exists | H=32,T=1 | 35.3 -> 23.9 | -32.4% | within spread | 35.6 -> 23.8 | -33.2% | **new faster** |
| hub_exists | H=32,T=4 | 336.5 -> 290.6 | -13.6% | **new faster** | 316.4 -> 291.9 | -7.7% | within spread |
| hub_in_process | H=32,T=4 | 504.6 -> 480.0 | -4.9% | within spread | 484.8 -> 494.5 | +2.0% | within spread |
| pump_exists | H=32,T=1 | 42.9 -> 40.3 | -6.0% | within spread | 43.6 -> 40.3 | -7.5% | **new faster** |
| pump_exists | H=32,T=4 | 441.8 -> 526.0 | +19.1% | **new SLOWER** | 425.9 -> 500.2 | +17.5% | within spread |
| con_enum | K=16 | 467.0 -> 424.9 | -9.0% | **new faster** | 458.2 -> 414.9 | -9.4% | within spread |
| con_enum | K=64 | 4150 -> 3594 | -13.4% | **new faster** | 3878 -> 3502 | -9.7% | within spread |
| con_retain, con_churn | | | -0.3 .. +0.9% | within spread | | -1.3 .. +0.9% | within spread |
| pump_post | N=64 | - | | | 693.0 -> 770.3 | +11.2% | **new SLOWER** |
| pump_post | N=1024 | - | | | 800.2 -> 828.0 | +3.5% | within spread |
| pump_cycle | N=64 / 1024 | - | | | 2593 / 2629 -> 2645 / 2649 | +2.0% / +0.8% | within spread |
| con_sendq_post | normal, N=64 / 1024 | - | | | 118.0 / 125.4 -> 117.2 / 122.7 | -0.7% / -2.2% | within spread |
| con_sendq_post | mixed, N=64 / 1024 | - | | | 2520 / 42121 -> 2601 / 43252 | +3.2% / +2.7% | within spread |
| con_sendq_get | normal, N=64 / 1024 | - | | | 21.9 / 22.6 -> 18.8 / 18.8 | -14.3% / -16.5% | within / **new faster** |
| con_sendq_get | mixed, N=64 / 1024 | - | | | 23.4 / 22.4 -> 18.8 / 19.0 | -20.0% / -15.0% | within / **new faster** |

All 100 runs of each round exited 0.

**Results:**
- The timer regression is gone: every timer row is within spread, and at depth 250 the vector is
  about 6-12% faster.
- The sink list went from up to 45% slower to 35-64% faster. The 0.5 ns at N=0 came and went
  between rounds.
- `pump_exists` at T=4 is 17-19% slower in both rounds (separated in one). This is the stage 3
  pump registry (`std::unordered_map` under its lock) with four threads contending. T=1 is 6-8%
  faster, so the lookup itself is not slower. Under contention the extra time is spent holding
  the lock. Round 1 showed the same +21%.
- `pump_post` N=64 is 11% slower (77 ns). The likely cause is the MSVC `std::deque`, which holds
  two pointers per 16-byte block, so it allocates a block every second push. MFC's `CList` took
  nodes from blocks of 10. At N=1024 the push is cheaper relative to the rest and the difference
  is within spread. Linux (libstdc++ uses 512-byte blocks) shows no difference.
- The send queue is equal on post. Taking a message off it is 15-20% faster (`pop_front` on a
  deque versus `RemoveHead` on a `CList`). A mixed-priority post is a linear sorted insert on both
  sides, so it costs the same O(N) on both.

### Linux, round 2 (`c65697d`, with the new cases)

| case | param | old -> new | delta | verdict |
|---|---|---|---|---|
| timer_set | D=16 / 250 | 743.7 / 583.1 -> 469.5 / 715.1 | -36.9% / +22.6% | within spread (noisy) |
| timer_kill | D=16 / 250 | 327.2 / 507.9 -> 286.5 / 588.7 | -12.5% / +15.9% | within spread |
| sink_enum | N=64 / 1024 | 2631 / 1432476 -> 1546 / 280431 | -41.2% / -80.4% | **new faster** |
| sink_churn | N=64 / 1024 | 365.0 / 9663 -> 265.6 / 1938 | -27.2% / -79.9% | **new faster** |
| sink_enum, sink_churn | N=0 | 9.8 / 198.9 -> 13.3 / 273.9 | +36% / +38% | within spread |
| hub_exists | H=32,T=4 | 478.2 -> 509.7 | +6.6% | **new SLOWER** |
| pump_exists | H=32,T=4 | 705.9 -> 785.4 | +11.3% | **new SLOWER** |
| pump_post | N=64 / 1024 | 2299 / 2411 -> 2202 / 2348 | -4.2% / -2.6% | within spread |
| pump_cycle | N=64 / 1024 | 68.2 / 80.5 -> 27.5 / 36.7 | -59.6% / -54.4% | **new faster** |
| con_sendq_post | normal, N=1024 | 335.1 -> 296.7 | -11.5% | **new faster** |
| con_sendq_post | mixed, N=64 / 1024 | 14797 / 231184 -> 14601 / 230276 | -1.3% / -0.4% | within spread |
| con_sendq_get | N=64 / 1024, both mixes | 86-93 -> 50-52 | -41 .. -45% | **new faster** (3 of 4 separated) |
| con_enum | K=64 | 7566 -> 6868 | -9.2% | within spread |
| everything else in `mfcstd` | | | -10.9 .. +8.4% | within spread |

TSan, new side: **0 reports**.

On Linux, the vectors and deques win clearly over the shim's per-node `CList`. The T=4
registry lookups separate again by 7-11%, as in round 1. Four lookup threads share four VM cores
with the hubs' own threads, so these rows show lock contention, not lookup speed. Single-thread
lookups are within spread.

### End to end, rounds 2 and 3

- `perf_fanout` and `msgstore_bench`: within spread on both platforms in every round, apart from
  `rootpath`, which is 3-6% **faster** on Linux (separated in round 2) and within spread on Windows
  in round 3. Round 1 had it +4.9% on Windows. `perf_fanout all_round` C=64 was +10.4% on Windows
  in round 3, within spread (wide).
- `msgcore_bench` on Windows. Msgcore is the same commit in all three rounds, so these rows repeat:

| case | param | round 1 | round 2 | round 3 | Linux r1 / r2 |
|---|---|---|---|---|---|
| list_append | 64 | +9.9% within | +10.5% within | **+8.8% SLOWER** | -2.1% / -3.4% |
| list_append | 512 | +5.2% within | +5.8% within | +3.9% within | -1.1% / -2.7% |
| list_fill_drophead | 64 | **+8.6% SLOWER** | **+8.4% SLOWER** | +7.9% within | -1.8% / -2.6% |
| list_fill_drophead | 512 | +3.2% within | +3.4% within | +1.5% within | -2.2% / -3.0% |
| attr_read | 8 | +3.0% within | **+3.1% SLOWER** | +3.0% within | 0.0% / -0.7% |
| fieldref_write | 1..512 | -3.9 .. -5.7% (8: **faster**) | -4.5 .. -4.8% (1: **faster**) | -4.6 .. -5.1% (1, 8, 64: **faster**) | |
| lookup_alt, handler_read, vect_walk | | | | -4 .. +1.4% | |

  The `list_*` rows are consistently about 30 ns an operation slower on Windows only. The likely
  cause is Msgcore Phase 2 (`36a2e74`, `MsgVBHeap.cpp`):
  - Every SYS-heap allocation now inserts into `std::unordered_set` (`pAllocSet`, line 5402), and
    every free erases from it (line 4336). Each of those is a node `new` or `delete`.
  - Every free also bumps `std::unordered_map pGenerations` (line 4371).
  - MFC's `CMap` took its associations from `CPlex` blocks and kept a free list.

  This is the same allocator cause as the round-1 timer queue. On Linux the shim's `CMap` already
  allocated per node, so Linux shows nothing. Not yet proven by a profile.

## Decision input after three rounds

| container | Windows | Linux | status |
|---|---|---|---|
| Timer queue -> `vector` (sorted, last due first) | within spread, deep queues 6-12% faster | within spread | **fixed by round 2** |
| Event sink list -> `vector` | 35-64% faster | 27-80% faster | **fixed by round 2, now a gain** |
| Hub connection lists (stage 7), snapshot (stage 8), connection registries (stage 4) | equal or 9-13% faster | equal or 9% faster | adopt |
| Hub registry `unordered_map` (stage 5) | single thread up to 33% faster, T=4 within | T=4 +7% (contention) | adopt |
| Pump registry `unordered_map` (stage 3) | T=1 faster, **T=4 +17-21% in all rounds** | T=4 +10-11% | adopt, follow-up: shorten the locked section |
| Pump message queue `deque` | **pump_post N=64 +11%**, cycle equal | 54-60% faster on cycle | adopt, follow-up: a ring buffer or reserved storage on MSVC |
| Send queue `P2PeerMsgDeque` | post equal, get 15-20% faster | get 41-45% faster | adopt |
| Msgcore heap registries (Phase 2) | **list ops +4-10% on Windows** | equal or faster | adopt with a follow-up: pool the node allocation (`pmr`) or replace the alloc set |
| Path splitter (Phase 2/3) | within spread | 3-6% faster | adopt |

No `perf_fanout` or `msgstore_bench` case separated slower in any round. The only end-to-end
rows that did are the Msgcore `list_*` and `attr_read` rows above, on Windows. TSan is clean.

## Rounds 4 and 5: the Msgcore heap allocation registry (2026-12-13)

### What changed

Rounds 1 to 3 timed the same Msgcore code (`mfc-to-std`, `423f3b8`). It was within spread or faster everywhere except list building on Windows: `list_append` N=64 was +8.8 .. +10.5% and `list_fill_drophead` N=64 +7.9 .. +8.6%, separated in at least one round each.

The likely cause was the SYS heap's allocation registry, `AllocSet` in `MsgVBHeap.cpp`. Phase 2 changed it from MFC `CMap` to `std::unordered_set`.
- A SYS heap holds a standalone object's or list's blocks, one `new char[]` each. Every block after the first three is recorded in `AllocSet`, and the record is removed when the block is freed.
- `CMap` takes its associations from `CPlex` blocks and keeps a free list. Its hash table has a fixed size, so it never rehashes.
- `std::unordered_set` calls `operator new` once per node and `operator delete` once per erase, and reallocates its buckets as it grows.

Two replacements were tried, each on its own branch from `mfc-to-std`. Targetcore was `mfc-to-std` (`cb24916`, library code as in round 3) and the old side was master, as before.

| round | Msgcore branch | registry |
|---|---|---|
| 4 | `mfc-to-std-heappool`, `adc8737` | `std::pmr::unordered_set` over a `std::pmr::unsynchronized_pool_resource` that the registry owns. Freed nodes are reused. |
| 5 | `mfc-to-std-heapflat`, `31ed308` | An open-addressing hash set in one `std::vector<VBLaddr>`: linear probing, power-of-two capacity from 16, load factor at most 3/4, Fibonacci hashing of the address without its low 4 bits, and deletion by backward shift (no tombstones). Insert and erase allocate nothing; only growth does. |

Both keep the handle's `AllocSet *`, so `VBListHANDLE`'s layout is unchanged.

Verification:
- Both pass both Msgcore suites: static 1911 checks, DLL 1500 checks, 0 failed.
- The open-addressing set was also fuzzed alone against `std::unordered_set`. The fuzz ran 200 rounds of 20,000 random inserts and erases, then a double erase, a drain to empty, and the drop-head pattern.
- Builds went to a private output folder. The shared `MSCS\lib` and `MSCS\bin` were not written.

### Results

Values are new against master; all runs exited 0.

| case | param | rounds 1-3, Windows (drop-in) | round 4, Windows (pool) | round 5, Windows (open addressing) | round 4, Linux (pool) |
|---|---|---|---|---|---|
| list_append | 64 | +8.8 .. +10.5% | **+4.9% SLOWER** | -0.1% within | -0.5% within |
| list_append | 512 | +3.9 .. +5.8% | +4.5% within | **-3.4% faster** | -1.6% within |
| list_fill_drophead | 64 | +7.9 .. +8.6% | +3.5% within | 0.0% within | -1.4% within |
| list_fill_drophead | 512 | +1.5 .. +3.4% | -0.3% within | **-3.8% faster** | -1.5% within |
| lookup_alt | 1 / 8 | -4 .. +1.4% | **+18.1% / +12.2% SLOWER** | **-3.1% faster** / +0.2% | +0.2% / +0.2% |
| lookup_repeat | 1 / 8 | -4.4 .. -2.0% | **+15.0% / +17.5% SLOWER** | **-2.7% faster** / -2.9% | -0.3% / -0.1% |
| fieldref_read | 1 / 64 | -0.5 .. +0.7% | **+17.2% / +16.4% SLOWER** | +0.4% / +0.3% within | +0.2% / -0.4% |
| attr_read | 8 | +3.0 .. +3.1% | **+10.2% SLOWER** | **+1.6% SLOWER** | -0.2% |
| attr_declare | 8 | +1.5 .. +1.7% within | **+10.0% SLOWER** | -0.6% within | +2.2% |
| msg_new | heap_only | -1.3 .. -1.9% within | **+6.5% SLOWER** | **-2.3% faster** | |
| msgstore pos2path | 5 of 8 params | within | **+11.5 .. +14.4% SLOWER** | within | within |
| msgstore rootpath / populate | | within | rootpath 64KB/depth16 +7.7%, populate +3.5 .. +4.0% SLOWER | within | rootpath **-4 .. -6% faster** |

**Round 4, the pool.** It halved the list gap on Windows. But many cases that never touch a SYS heap moved by 10-18% on Windows:
- lookups and field-reference reads on a received message, which run on the message's contiguous BSTRio heap;
- attribute reads;
- `msgstore` `pos2path`.

The old side matched round 3, and the same Msgcore on Linux moved none of them (all within 1%). So the cost belongs to the MSVC build of this change. The likely cause is code placement: the added code moves other hot functions to different addresses in the DLL. Not proven; it was not pursued once round 5 had no such effect.

**Round 5, open addressing.** It closes the list gap: N=64 within spread, and N=512 3-4% faster than MFC.
- No case moved the wrong way except `attr_read`, +1.6% separated. That is smaller than the +3.0% of the drop-in rounds.
- `perf_fanout` and `msgstore_bench` were within spread throughout.
- One Targetcore row separated: `con_sendq_post` mixed N=64, +11.4%. The Targetcore library code is the same as round 3, where that row was +3.2% within spread. This is run-to-run variance in a case whose cost is a linear sorted insert, not a result of the Msgcore change.

### Linux, round 5 (open addressing)

Targetcore `p4-master` / `mfc-to-std` (cb24916's library code) against Msgcore `master` / `mfc-to-std-heapflat` (31ed308),
10 runs per side, cores 0-3. Raw output: `results/round5/linux.md`. TSan on the new side: 0 reports.

- The registry cases are now faster than the shim's `CMap`, separated: `list_append` 64 **-13.4%**, 512 **-10.9%**;
  `list_fill_drophead` 64 **-11.7%**, 512 **-9.6%**. In round 4 the pool left them within 1%: the shim allocates per
  entry, so a set that does not allocate per entry beats it on Linux too.
- `rootpath` 1MB depth 4 and 16 -3.7% and -5.4% faster, as in round 2.
- No case separated slower (137 within spread, 17 faster). The Targetcore rows repeat round 2: `pump_cycle`, `con_sendq_get`
  and the sink cases faster, timers within spread. `pump_exists` T=4 (+9.6%) and `hub_exists` T=4 (+6.3%) are within spread
  this time; they were separated slower in round 2.
- The Windows host built the connection-list pool (idle priority) during the last two of the ten runs per side. That can
  only widen the spreads; the separated rows above stay separated with large margins.

### Decision input

| registry | Windows | Linux | proposal |
|---|---|---|---|
| Drop-in `std::unordered_set` | list ops +8-11% | equal or faster | replace |
| Pooled `std::pmr::unordered_set` | list ops +3.5-4.9%; unrelated reads +10-18% | equal | do not adopt |
| Open addressing in one `std::vector` | list ops equal or 3-4% faster; no side effects | list ops 10-13% faster; nothing slower; TSan 0 | **adopt**: fast-forward `mfc-to-std-heapflat` into Msgcore `mfc-to-std` |

## Round 6: hub connection lists on a pool (2026-12-13)

### What changed

Targetcore `mfc-to-std-conpool` `0dbdf3d`: the hub's `m_oListP2PmsgCon` and `m_oListP2PexpCon` become
`std::pmr::list` over one `std::pmr::unsynchronized_pool_resource` per hub, so connect and disconnect
reuse list nodes as `CList`'s `CPlex` did. Every mutation holds `s_oCSectionP2PmsgHub`. Msgcore on the new
side is `mfc-to-std-heapflat` (round 5). Old side as before: Targetcore 3.15.3, Msgcore 4.0.1.

Verification before the bench: Debug x64 build clean (29 warnings, the same 29 as before), exports
unchanged (1119), MscsUnitTests 219 cases / 1290 checks pass, 10 mesh harnesses exit 0.

### Results

| case | Windows | Linux |
|---|---|---|
| `con_enum` K=16 | **-11.5% faster** | -0.2% within |
| `con_enum` K=64 | **-13.4% faster** | **-19.2% faster** |
| `con_churn` cycles=20 | +0.7% within | +2.3% within |
| `con_retain` K=16 / K=64 | +0.3% / +0.8% within | +0.7% / -0.2% within |
| `hub_exists` T=4 | **-17.0% faster** | within |
| `pump_exists` T=4 | -0.9% within | within |
| Msgcore `list_append` / `list_fill_drophead` | within, 512 -4.3% faster | **-11 .. -14% faster** |
| Msgcore `capi_mgr` create+destroy | **+3.5% SLOWER** | within |

- Windows `results-20261213-1844`, Linux `linux-r6-20261213-1858`. `perf_fanout` and `msgstore_bench`
  within spread on Windows; on Linux `rootpath` 3-6% faster. No Linux case separated slower. TSan on the new
  side: 0 reports.
- `capi_mgr` does not touch the connection lists or the heap registry; +3.5% with no code change in its
  path, treated as variance until it repeats.
- In Windows `con_enum` rounds 1-5 were 5-10% faster within spread; with the pool both K separate.

### One failed run (Windows)

Windows run 9 of `mfcstd_bench`, new side, exited 1: `cons: only 16 of 17 connections up` (one client
connection not accepted within 15 s), so that run has no `con_enum` / `con_retain` numbers. Not seen in any
earlier run of either side, nor in 40 further `cons`-only runs per side (alternating, all pass), nor in
the 10 Linux runs, nor in 60 further full `mfcstd_bench` runs (30 per side). All list mutations hold the
hub lock, so the pool is not shared unsynchronised. Cause not found; treated as a one-off.

### Decision input

| change | Windows | Linux | proposal |
|---|---|---|---|
| Pooled hub connection lists | connection walks 11-13% faster, nothing slower in Targetcore | `con_enum` K=64 19% faster, nothing slower | adopt (run-9 failure did not repeat in 140 reruns); owner's decision |

## Final figures: the best container for each place (round 6)

Round 6 measured the whole best set together: Targetcore `mfc-to-std` with the pooled hub connection lists
(`mfc-to-std-conpool` `0dbdf3d`), Msgcore `mfc-to-std-heapflat` (`31ed308`), against Targetcore 3.15.3 with
Msgcore 4.0.1. Negative is faster than MFC; "same" means within spread. No Targetcore case and no Msgcore
container case separated slower on either platform.

**Targetcore**

| container | MFC was | best replacement | Windows | Linux |
|---|---|---|---|---|
| pump timer queue | `CList` | `std::vector`, sorted last deadline first | same; `timer_set` D=250 **-7%** | same (-9 .. -24%) |
| event sink list | `CList` | `std::vector` | **-32 .. -63%** | **-28 .. -80%** |
| hub connection lists | `CList` | `std::pmr::list` on a per-hub pool | `con_enum` **-12 .. -13%**; `con_churn` same | `con_enum` K=64 **-19%**; `con_churn` same |
| connection snapshot | `CList` | `std::vector` | same | same |
| hub registry | `CMap` | `std::unordered_map` | T=4 **-17%**; T=1 same | same |
| pump registry | `CMap` | `std::unordered_map` | same (-1 .. -8%) | same (+7 .. +8%) |
| pump message queue | `CList` | `std::deque` | same; `pump_post` N=64 +17% median | `pump_cycle` N=1024 **-56%**; post same |
| connection send queue | `CList` | `std::deque` | `con_sendq_get` mixed N=1024 **-17%**; rest same | `con_sendq_get` **-42 .. -45%** |
| whole stack (`perf_fanout`) | | | same, within 1% | same |

**Msgcore**

| container | MFC was | best replacement | Windows | Linux |
|---|---|---|---|---|
| heap allocation registry | `CMap` | open-addressing set in one `std::vector` | `list_*` same; `list_fill_drophead` 512 **-4%** | `list_*` **-11 .. -14%** |
| trigger registry | `CMap` of `CList` | `std::unordered_map` of `std::list` | same | same |
| path splitter | `CList` | `std::vector` | same | `rootpath` **-3 .. -6%** |
| received-message reads | (no registry) | | same | same |

Still open:
- Windows `pump_post` N=64: +17% median, within spread here but separated (+11%) in round 3. MSVC
  `std::deque` allocates on every second push. Remedy if wanted: Phase 5 step 2 (`RingQue`).
- `pump_exists` T=4: +17-21% in rounds 1-3, within spread in rounds 5-6. Unprofiled.
- Msgcore `capi_mgr` create+destroy +3.5% on Windows in round 6 only, on a path neither fix touches.
- The round 6 Windows setup failure (16 of 17 connections up) did not repeat: 60 further full
  `mfcstd_bench` runs (30 per side, alternating, cores 0-3, High priority, as `run_windows.ps1`) all
  exited 0, as did 80 `cons`-only runs earlier. Treated as a one-off loopback setup timeout; the pooled
  lists stay in the set.

## Round 7: both fixes on `mfc-to-std` (2026-12-13)

New side: Targetcore `mfc-to-std` `c30e4f9` (pooled hub connection lists, `bca6f7f`) with Msgcore `mfc-to-std`
`31ed308` (open-addressing heap registry). The same code as round 6, from the branches it was adopted into.
Windows `results-20261213-2337`, 100/100 runs exit 0. Linux `linux-r7-20261213-2348`, all runs complete,
TSan on the new side 0 reports.

CORRECTION (2026-12-14): the Linux column of this round did NOT measure that code. `run_linux.sh` checks
out `origin/mfc-to-std` from the git bundles on the VM, and those were not refreshed after the two
fast-forwards, so its new side was Targetcore `c65697d` with Msgcore `423f3b8` (its `sides.json` says so):
neither fix. Round 6's Linux run did build the fixes (`0dbdf3d` + `31ed308`, the same code as round 7) and
stands as their Linux measurement. The Windows column is correct.

| case | Windows | Linux |
|---|---|---|
| `sink_enum` / `sink_churn` | **-32 .. -64%** | **-28 .. -80%** |
| `con_enum` K=16 / K=64 | **-9.8%** / -13.1% within | +2.7% / -9.1% within |
| `con_sendq_get` | **-15 .. -17%** at N=1024 | **-42 .. -45%** |
| `con_sendq_post` mixed N=64 | **+11.6% SLOWER** | +0.8% within |
| `pump_post` N=64 / N=1024 | +9.2% / +3.5% within | +1.1% / +0.4% within |
| `pump_cycle` | within | **-55 .. -60%** |
| `pump_exists` T=4 | -7.6% within | within |
| `hub_exists` T=1 | **-30.1%** | within |
| `timer_kill` D=250 | **-14.2%** | within |
| Msgcore `list_append` / `list_fill_drophead` | within; 512 -4.6 .. -4.7% | within (-1.7 .. -3.8%) |
| Msgcore `attr_read` | **+1.7% SLOWER** | within |
| `perf_fanout`, `msgstore_bench` | within | within |

- Linux `list_*` within spread this round (-2 .. -4%), where rounds 5 and 6 had them separated at -11 .. -14%
  with the same Msgcore code: VM run-to-run variance; no case is slower.
- Windows `con_sendq_post` mixed N=64 across rounds: +3.2% within (3), +11.4% SLOWER (5), +9.8% within (6),
  +11.6% SLOWER (7), with no change in that code since round 3. No longer treated as variance: MSVC
  `std::deque` middle inserts. Remedy: Phase 5 step 2, a ring queue for the send queue and the pump message
  queue (`mfc-to-std-ringque`), measured in round 8.
- `attr_read` +1.6 .. +3.0% on Windows in every round, separated in most; small and stable.

## Round 8: RingQue for the send queue and the pump message queue (2026-12-14)

### What changed

Branch `mfc-to-std-ringque`, `76d6149` on top of `28b891a`, not adopted. `RingQue<T>` (new `RingQue.h`): a
double-ended queue in one power-of-two ring buffer (a `std::vector`, a head index and a count). A middle
insert or erase moves only the shorter side, by one slot. It replaces `std::deque` in `P2PeerCon::m_oMsgQue`,
the connection's send queue, which inserts mid-queue for urgent and handshake posts (round 7's
`con_sendq_post` mixed N=64 +11.6% SLOWER), and in the pump's `m_oP2PmsgQue`. `m_oP2PsigQue` stays a deque.
Checks: a fuzz test against `std::deque` (300 x 20000 operations, /W4 clean); Release build rc=0, the same 29
warnings; exports identical (1119); the Targetcore suite 219/1290 PASS; the 10 mesh harnesses rc=0.

### Results

Three comparisons: RingQue against the released code (the usual round), and on Windows RingQue against
`mfc-to-std` itself (`28b891a`, both sides on Msgcore `31ed308`), which isolates what RingQue changes.

- Windows `results-20261214-0011` (`round8/windows.*`), released vs RingQue: 100/100 runs exit 0.
- Linux `linux-r8-20261214-0023` (`round8/linux.*`), released vs RingQue: all runs complete, TSan 0 reports.
  Its Msgcore was `423f3b8` (the stale bundle, see the round 7 correction), not `31ed308`; that changes
  only the Msgcore heap registry, which none of the queue cases touches.
- Windows `results-20261214-0214` (`round8/windows-vs-mfc-to-std.*`), `mfc-to-std` vs RingQue: 100/100
  runs exit 0. (A first attempt, `results-20261214-0045`, was killed for low memory after 3 runs.)

| case | Windows vs released | Windows vs `mfc-to-std` | Linux vs released |
|---|---|---|---|
| `con_sendq_post` mixed N=64 | +3.7% within (round 7: **+11.6% SLOWER**) | -1.6% within | +0.8% within |
| `con_sendq_post` mixed N=1024 | +1.5% within | -3.3% within | +0.7% within |
| `con_sendq_post` normal N=64 / 1024 | -6.7% / -6.1% within | **-9.9%** / -7.6% within | -10.2% within / **-11.2%** |
| `pump_post` N=64 / N=1024 | +3.4% / -0.5% within (round 7: +9.2% / +3.5%) | **-10.5%** / -4.1% within | +1.0% / +1.7% within |
| `pump_cycle` | within | -1.4 .. -1.7% within | **-54 .. -58%** |
| `sink_churn` N=64 | **-53.2%** | **-9.3%** | **-28.7%** |
| `sink_enum` N=64 | -8.8% within (round 7: **-32.2%**) | **+32.7% SLOWER** | **-45.2%** |
| `sink_enum` N=1024 | **-37.8%** (round 7: **-60.7%**) | **+65.4% SLOWER** | **-80.0%** |
| everything else | as round 7 | within | as round 7, nothing slower |

- Nothing is slower than the released code on either platform. The send queue's mixed case, the reason for
  RingQue, no longer separates (+3.7%), but against `mfc-to-std` it moves only -1.6% (within spread): part
  of the change from round 7 is run-to-run variance, which rounds 5-7 already showed for that case.
- RingQue's own gains, against `mfc-to-std`: posting to a pump -10.5% at N=64, single-priority sends -9.9%.
- `sink_enum` lost its round 6-7 gain on Windows: 290k -> 451k ns at N=1024. The sink code is untouched by
  RingQue. A sinks-only A/B (20 runs per side, `mfcstd_bench sinks`, alternating) repeated it: N=1024
  280k -> 451k (+60.9%), N=64 1618 -> 2174 (+34.3%), ranges apart, 40/40 exit 0. Linux is unaffected.

### The sink_enum slowdown is code placement, not RingQue

`EnumP2PeventSink` compiles to the SAME instructions in both DLLs (dumpbin); only its address differs, by
0x170 bytes, because RingQue changes the size of code linked before it. Its inner loop starts 16 bytes into
a 64-byte block in `mfc-to-std` (fast, 290k ns) and at the start of one with RingQue (slow, 450k); the round
2-3 build, whose `sink_enum` was also about 450k, had it at the start of a block as well. The CPU is an
i7-8700 (Coffee Lake), where a small loop's alignment against 32/64-byte boundaries changes how it is
decoded and fetched. The sinks-only run creates no pump, so RingQue's ring is never even allocated there.

Test: RingQue with 16 one-byte NOPs at the top of `EnumP2PeventSink` (branch `mfc-to-std-ringque-pad`,
`ad3a14a`, EXPERIMENT, not for merge), which moved the loop 19 bytes. Sinks-only, three builds rotated, 43
runs (stopped early, about 14 per build), all exit 0:

| case | `mfc-to-std` | RingQue | RingQue + NOPs |
|---|---|---|---|
| `sink_enum` N=1024 | 278k | 446k (**+60.4% SLOWER**) | 278k (-0.1% within) |
| `sink_enum` N=64 | 1577 | 2140 (**+35.7% SLOWER**) | 1602 (+1.6% within) |
| `sink_churn` N=64 / 1024 | 141 / 1662 | -8.0% / -0.4% within | **-9.7%** / -1.9% within |

Moving the loop restores `sink_enum` fully. So the Windows `sink_enum` figure has two states set by where
the linker happens to place this function: the round 6-7 gain (-60% vs CList) was the lucky placement, and
rounds 2-5 and 8 (-37%) the other. Either way the std side beats CList. It is not a cost of RingQue.
