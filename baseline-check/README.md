# Baseline: Targetcore 3.18.0

What the last Targetcore built on MFC did, recorded so that removing MFC can be checked against it:
the C++ exports, the size of every exported class, and MsgexceptionLog files with Cyrillic text under
a Russian and a US English thread locale. The flat C exports are in `.github/ci/abi-flat.manifest`.

`run_baseline.ps1` says what it needs and how to run it. `solution-build.yml` runs it for Debug and
Release on x64 and Win32. It uses two files from `tests/baseline` in Msgcore, whose README says when to
record again.
