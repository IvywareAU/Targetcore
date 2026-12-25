# Baseline: Targetcore 3.18.0

What the last Targetcore built on MFC did, recorded so that removing MFC can be checked against it:
the C++ exports, the size of every exported class, and MsgexceptionLog files with Cyrillic text under
a Russian and a US English thread locale. The flat C exports are in `.github/ci/abi-flat.manifest`.

The class sizes and C++ exports are those of `P2PString`, which replaced `CString` for 4.0.0. 4.1.0
recorded them again: `P2PeerConPipe` and `P2PeerConShm` grew by the fields of the quicker reconnect,
and four functions were added. The log files are still the ones 3.18.0 wrote.

`out_of_memory.cpp` makes every allocation behind MsgexceptionLog and in a pump thread fail in turn.

`run_baseline.ps1` says what it needs and how to run it. `solution-build.yml` runs it for Debug and
Release on x64 and Win32. It uses three files from `tests` in Msgcore, whose README says when to
record again.
