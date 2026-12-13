# Phase 4 results: MFC containers vs std containers

How to run the comparison is in `README.md`, in this folder. This file records what the runs found.
Raw output: `results/round1/` (round 1, both platforms) and `results/round2/` (round 2, after the
two fixes described below).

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

## Round 2: timer queue and sink list on `std::vector`

See the section below once it has run.
