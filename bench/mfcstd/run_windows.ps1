# Copyright © 2026 Khrustal & Mann
#              MELBOURNE, VICTORIA, AUSTRALIA, 3000
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
# implied. See the License for the specific language governing
# permissions and limitations under the License.
#
# run_windows.ps1 -- Phase 4 of MFC_COLLECTIONS_PLAN.md on Windows: build the old
# and the new Msgcore + Targetcore in Release x64, build the benches against each
# side, run them interleaved, and write the comparison.
#
#   old = Msgcore $OldMsgcoreRef + Targetcore $OldTargetcoreRef  (real MFC CList/CMap)
#   new = Msgcore $NewMsgcoreRef + Targetcore $NewTargetcoreRef  (std containers)
#
# Benches: mfcstd_bench (this folder), perf_fanout, msgcore_bench and
# msgstore_bench (MscsUnitTests\perf, exported at HEAD). One exe per bench PER
# SIDE, each built against its own side's headers and import libraries: Phase 3
# changes the layout of exported classes (and Msgcore's Phase 3 one exported
# signature), so an exe built against one side must not load the other's DLLs.
# The bench source is the same file for both. Export differences are reported.
#
# DO NOT RUN THIS WHILE ANYTHING ELSE LOADS THE MACHINE (a busy VM included):
# the numbers would measure the neighbour.
#
#   .\run_windows.ps1 [-Runs 10] [-Out <dir>] [-Affinity 0xF] [-Quick] [-SkipBuild] [-BuildOnly]
#                     [-Mscs <the folder that holds the three repositories>]
#
# -BuildOnly stops after the libraries and benches are built: safe on a busy
# machine, and it leaves the runs for an idle one (-SkipBuild then).
#
# Build trees: detached git worktrees, one sibling pair per side, inside MSCS\ (so
# MSCS\Directory.Build.props applies, as for every MSCS build):
#   MSCS\_p4\old\Msgcore  MSCS\_p4\old\Targetcore
#   MSCS\_p4\new\Msgcore  MSCS\_p4\new\Targetcore
# Targetcore reaches Msgcore as ..\Msgcore (its include path and stdafx.h), so each
# side's Targetcore compiles against that side's own Msgcore headers - never the
# shared MSCS\Msgcore checkout, whatever branch or uncommitted work it holds.
# All outputs go under -Work; MSCS\lib and MSCS\bin are never written.
param(
    [int]    $Runs              = 10,
    [string] $Work              = "C:\_Dev\_ClaudeCode\_mfcstd-verify\phase4",
    [string] $Out               = "",
    [string] $OldTargetcoreRef  = "origin/master",
    [string] $NewTargetcoreRef  = "mfc-to-std",
    [string] $OldMsgcoreRef     = "master",
    [string] $NewMsgcoreRef     = "mfc-to-std",
    [string] $Affinity          = "0xF",
    [string] $Mscs              = "C:\_Dev\_ClaudeCode\MSCS",
    [string] $OpenSslRoot       = "C:\_Dev\_ClaudeCode\MSCS\Targetcore-timerfix\vcpkg_installed\x64-windows-static-md\",
    [switch] $Quick,
    [switch] $SkipBuild,
    [switch] $BuildOnly
)
$ErrorActionPreference = "Stop"
$M   = $Mscs                                       # holds Msgcore, Targetcore and MscsUnitTests
$VS  = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -version "[18.0,19.0)" -latest -products * -property installationPath
if (-not $VS) { Write-Host "FAILED: Visual Studio 2026 not found"; exit 1 }
$Here = $PSScriptRoot
if (-not $Out) { $Out = Join-Path $Work ("results-" + (Get-Date -Format "yyyyMMdd-HHmm")) }
New-Item -ItemType Directory -Force $Work, $Out, "$Out\old", "$Out\new" | Out-Null

function Step($s) { Write-Host "== $s" }
function Fail($s) { Write-Host "FAILED: $s"; exit 1 }

# ---------------------------------------------------------------- sources
function Use-Worktree($repo, $dir, $ref) {
    if (-not (Test-Path $dir)) { git -C $repo worktree add -q --detach $dir $ref; if ($LASTEXITCODE) { Fail "worktree $dir" } }
    else { git -C $dir checkout -q --detach $ref; if ($LASTEXITCODE) { Fail "checkout $ref in $dir" } }
    (git -C $dir rev-parse --short HEAD).Trim()
}
Step "sources"
git -C "$M\Targetcore" fetch -q origin
$sha = [ordered]@{}
$P4 = "$M\_p4"                                     # per-side sibling pairs (see header)
New-Item -ItemType Directory -Force "$P4\old", "$P4\new" | Out-Null
$sha.tc_old = Use-Worktree "$M\Targetcore" "$P4\old\Targetcore" $OldTargetcoreRef
$sha.tc_new = Use-Worktree "$M\Targetcore" "$P4\new\Targetcore" $NewTargetcoreRef
$sha.mc_old = Use-Worktree "$M\Msgcore"    "$P4\old\Msgcore"    $OldMsgcoreRef
$sha.mc_new = Use-Worktree "$M\Msgcore"    "$P4\new\Msgcore"    $NewMsgcoreRef
$sha.unittests = (git -C "$M\MscsUnitTests" rev-parse --short HEAD).Trim()
$sha | ConvertTo-Json | Set-Content "$Out\sides.json"
$sha.GetEnumerator() | ForEach-Object { "   {0,-26} {1}" -f $_.Key, $_.Value }

# ---------------------------------------------------------------- libraries
$MSB = "$VS\MSBuild\Current\Bin\MSBuild.exe"
function Build-Side($side) {
    $o = "$Work\$side"
    New-Item -ItemType Directory -Force "$o\lib" | Out-Null
    $env:WDMSCS_VSUTILS = $null
    & $MSB "$P4\$side\Msgcore\Msgcore(2026).vcxproj" /m /nologo /v:m /p:Configuration=Release /p:Platform=x64 `
        /p:OutDir="$o\bin\" /p:IntDir="$o\obj\msgcore\" /p:WDMSCS_LIB="$o\lib" > "$o\build_msgcore.log" 2>&1
    if ($LASTEXITCODE) { Fail "Msgcore $side (see $o\build_msgcore.log)" }
    & $MSB "$P4\$side\Targetcore\Targetcore(2026).vcxproj" /m /nologo /v:m /p:Configuration=Release /p:Platform=x64 `
        /p:TargetcoreOpenSslRoot="$OpenSslRoot" /p:OutDir="$o\bin\" /p:IntDir="$o\obj\targetcore\" /p:WDMSCS_LIB="$o\lib" > "$o\build_targetcore.log" 2>&1
    if ($LASTEXITCODE) { Fail "Targetcore $side (see $o\build_targetcore.log)" }
}
if (-not $SkipBuild) { Step "build old (Release x64)"; Build-Side old; Step "build new (Release x64)"; Build-Side new }

# Exports, reported: each side's benches link that side, so a difference is
# information (Msgcore Phase 3 changes P3Pmsg_SplitRootPath), not a stop
$db = Get-ChildItem "$VS\VC\Tools\MSVC" -Directory | Sort-Object Name -Descending | Select-Object -First 1
$db = Join-Path $db.FullName "bin\Hostx64\x64\dumpbin.exe"
function Get-Exports($dll) { & $db /nologo /exports $dll | ForEach-Object { if ($_ -match '^\s+\d+\s+[0-9A-F]+\s+[0-9A-F]{8}\s+(\S+)') { $Matches[1] } } | Sort-Object }
foreach ($lib in "Msgcore", "Targetcore") {
    $d = Compare-Object (Get-Exports "$Work\old\bin\$lib.dll") (Get-Exports "$Work\new\bin\$lib.dll")
    if ($d) { Write-Host "$lib exports differ between old and new:"; $d | Select-Object -First 10 | Out-String | Write-Host }
    else    { Write-Host "$lib exports: identical" }
}

# ---------------------------------------------------------------- benches
$U = "$Work\unittests"
if (-not $SkipBuild) {
    Step "benches (built per side, against that side)"
    if (Test-Path $U) { Remove-Item -Recurse -Force $U }
    New-Item -ItemType Directory -Force $U | Out-Null
    #  To a file, then Windows' own tar: a PowerShell pipe is text, and it
    #  corrupted the archive on its way to tar
    git -C "$M\MscsUnitTests" archive -o "$Work\unittests.tar" HEAD
    if ($LASTEXITCODE) { Fail "git archive MscsUnitTests" }
    & "$env:SystemRoot\System32\tar.exe" -xf "$Work\unittests.tar" -C $U
    if ($LASTEXITCODE) { Fail "extract MscsUnitTests" }
    Copy-Item "$Here\mfcstd_bench.cpp" "$U\perf\"
    foreach ($side in "old", "new") {
        $B = "$Work\$side\bench"
        New-Item -ItemType Directory -Force $B | Out-Null
        $cmd = @"
@call "$VS\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
@cd /d "$U\perf"
@for %%B in (mfcstd_bench perf_fanout msgcore_bench msgstore_bench) do @(
  cl /nologo /EHsc /MD /O2 /Zi /DNDEBUG /std:c++17 /DWIN32 /D_WINDOWS /D_CONSOLE /D_UNICODE /DUNICODE /D_AFXDLL ^
     /I"$U" /I"$U\perf" /I"$P4\$side\Msgcore" /I"$M\MsgcoreMFC" /I"$P4\$side\Targetcore" /Fo"$B\%%B.obj" /Fd"$B\%%B.pdb" "$U\perf\%%B.cpp" ^
     /link /DEBUG /LIBPATH:"$Work\$side\lib" Msgcore.lib Targetcore.lib ws2_32.lib MsWsock.lib Propsys.lib comsuppw.lib user32.lib ole32.lib oleaut32.lib advapi32.lib shell32.lib /OUT:"$B\%%B.exe" > "$B\build_%%B.log" 2>&1
  @if errorlevel 1 (echo BENCH BUILD FAILED: $side %%B & exit /b 1)
)
"@
        Set-Content "$Work\build_benches_$side.cmd" $cmd -Encoding ASCII
        cmd /c "$Work\build_benches_$side.cmd"
        if ($LASTEXITCODE) { Fail "bench build, $side (see $B\build_*.log)" }
    }
}

if ($BuildOnly) { Write-Host "built: $Work (runs skipped, -BuildOnly)"; exit 0 }

# ---------------------------------------------------------------- runs
#  bench, arguments, label. perf_fanout and the Msgcore benches are the
#  end-to-end side; their registrations in MscsUnitTests\perf\CMakeLists.txt.
$cases = @(
    @{ exe = "mfcstd_bench";   args = @();                         tag = "mfcstd" },
    @{ exe = "perf_fanout";    args = @("fan", "64", "500", "10000");   tag = "fanout_fan64" },
    @{ exe = "perf_fanout";    args = @("chain", "4", "500", "10000");  tag = "fanout_chain4" },
    @{ exe = "msgcore_bench";  args = @("1");                      tag = "msgcore" },
    @{ exe = "msgstore_bench"; args = @("1024");                   tag = "msgstore" }
)
if ($Quick) {
    $Runs = [Math]::Min($Runs, 2); $env:BENCH_QUICK = "1"
    $cases[1].args = @("fan", "8", "50", "500"); $cases[2].args = @("chain", "2", "50", "500")
    $cases[4].args = @("64")
}
foreach ($side in "old", "new") {
    $d = "$Work\run-$side"
    New-Item -ItemType Directory -Force $d | Out-Null
    foreach ($f in "Msgcore.dll", "Targetcore.dll") { Copy-Item "$Work\$side\bin\$f" $d -Force }
    Copy-Item "$M\bin\Release64\MsgcoreMFC.dll" $d -Force -ErrorAction SilentlyContinue
    foreach ($c in $cases) { Copy-Item "$Work\$side\bench\$($c.exe).exe" $d -Force }
}
$mask = [Convert]::ToInt64($Affinity, 16)
function Run-One($side, $c, $run) {
    $d   = "$Work\run-$side"
    $log = "$Out\$side\$($c.tag)_$('{0:D2}' -f $run).log"
    $env:MSCS_COMMIT = if ($side -eq "old") { "tc $($sha.tc_old) mc $($sha.mc_old)" } else { "tc $($sha.tc_new) mc $($sha.mc_new)" }
    $p = Start-Process -FilePath "$d\$($c.exe).exe" -ArgumentList $c.args -WorkingDirectory $d -NoNewWindow -PassThru `
                       -RedirectStandardOutput $log -RedirectStandardError "$log.err"
    try { $p.ProcessorAffinity = [IntPtr]$mask; $p.PriorityClass = "High" } catch { }
    if (-not $p.WaitForExit(1800000)) { $p.Kill(); Add-Content $log "RESULT FAIL (timeout)" }
    "{0,-4} {1,-14} run {2,2}  exit {3}" -f $side, $c.tag, $run, $p.ExitCode
}
Step "runs: $Runs per side, interleaved, affinity $Affinity"
for ($r = 1; $r -le $Runs; $r++) {
    $order = if ($r % 2) { "old", "new" } else { "new", "old" }      # alternate who goes first
    foreach ($c in $cases) { foreach ($side in $order) { Run-One $side $c $r } }
}

# ---------------------------------------------------------------- compare
Step "compare"
python "$Here\compare.py" $Out --md "$Out\results.md" --csv "$Out\results.csv"
if ($LASTEXITCODE) { Fail "a benchmark run reported a failure (see $Out\results.md)" }
Write-Host "results: $Out\results.md"
