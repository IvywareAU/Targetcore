# Phase 4: the old-vs-new speed comparison

The MFC → std container substitution (`MFC_COLLECTIONS_PLAN.md` in Targetcore and in Msgcore)
does not reach master or a release until this comparison has been run and the project owner has
decided from it. This folder is the comparison. Nothing in it changes the library.

**Do not run it while anything else loads the machine**, a busy VM included. The numbers would
measure the neighbour.

## What is compared

| Side | Msgcore | Targetcore | Containers |
|---|---|---|---|
| old | `master` | `origin/master` (3.15.2 or later: the timer fixes, and from 3.15.3 the send-queue fix, are on both sides) | MFC on Windows, the shim (`mfcshim.h`) on Linux |
| new | `mfc-to-std` | `mfc-to-std` | `std::list`, `std::deque`, `std::vector`, `std::unordered_map` |

All refs are parameters of the drivers.

## Benches

| Bench | Source | Measures | Stage |
|---|---|---|---|
| `mfcstd_bench timers` | here | timer Set while filling to D, Kill in random order (D = 16, 250) | 6 |
| `mfcstd_bench sinks` | here | event sink Create+Close and Enum with 0 / 64 / 1024 open | 2 |
| `mfcstd_bench lookups` | here | `P2PmsgHubExists`, `P2PmsgPumpExists`, `IsP2PmsgHubInProcess` over 32 hubs, 1 and 4 threads | 3, 5 |
| `mfcstd_bench cons` | here | `EnumP2PmsgCon` walk and `RetainP2PmsgCons` with 16 / 64 loopback TCP connections | 7, 8 |
| `mfcstd_bench churn` | here | connect, log in and close one client hub | 4, 7 |
| `perf_fanout fan 64` | MscsUnitTests/perf | one hub, 65 connections: route walk latency and throughput | 6, 7 |
| `perf_fanout chain 4` | MscsUnitTests/perf | 4 relay hops: latency and throughput through pumps | 6 |
| `msgcore_bench 1` | MscsUnitTests/perf | Msgcore build/read/serialise paths | Msgcore |
| `msgstore_bench 1024` | MscsUnitTests/perf | `RootPath2Object`, triggers, store at 64 KB / 1 MB | Msgcore Phase 2 |

Every bench prints `perf_common.h`'s human line and a `PERFJSON` line per case.

## Running

Windows (VS 2026, Release x64):

```powershell
.\run_windows.ps1 -Runs 10 -Affinity 0xF            # all; results under C:\_Dev\_ClaudeCode\_mfcstd-verify\phase4
.\run_windows.ps1 -Quick                            # smoke: 2 runs, small sizes
```

Linux (the Ubuntu VM, GCC, Release, then TSan on the new side):

```bash
SRC=~/MSCS RUNS=10 CPUS=0-3 ./run_linux.sh
SRC=~/MSCS ./run_linux.sh --quick --no-tsan          # smoke
```

Both drivers build each side from detached checkouts, alternate which side runs first in each
round, pin the CPUs, and finish with `compare.py`, which writes `results.md` and `results.csv`:
per case the median p50 over the runs, the spread of the per-run p50, the median p99, the delta
(negative is better for times, positive for rates), and whether the spreads overlap.

Each side builds its own copy of the benches from the same source, against its own headers and
libraries: Phase 3 changed exported class layouts (Targetcore) and one exported signature
(Msgcore's `P3Pmsg_SplitRootPath`). On Windows the driver reports any export difference.

## Limits worth knowing

- Timer IDs: a pump's 257th timer onward cannot be killed or cancelled (pre-existing, recorded in
  the plan), so the timer case uses a fresh hub per repetition and at most 250 timers.
- `mfcstd_bench` counts allocations only inside the bench exe on Windows (`perf_common.h`).
- On Windows each side is a sibling pair of worktrees, `MSCS\_p4\<side>\Msgcore` and
  `MSCS\_p4\<side>\Targetcore`, so each side's Targetcore compiles against its own Msgcore headers.

## Report pages

`performance.html` (Targetcore) and `performance-msgcore.html` (Msgcore) are generated: do not edit them
by hand. Run `python bench/mfcstd/pages/make_pages.py`. It reads `results/round*/{windows,linux}.csv` and
the hand-written parts in `pages/` (`page.css`, `*-final.html`, `*-body.html`). To add a round, add its
CSVs and a key in `ROUNDS`, then name that key in the series the charts use.
