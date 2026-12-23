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
# run_baseline.ps1 -- compare a built Targetcore.dll with what 3.18.0 did: C++
# exports, class sizes and log files. The transport meshes and the unit suites are
# in MscsUnitTests, and solution-build.yml runs them.
#
# Needs Msgcore beside this repository, and Msgcore(2026).vcxproj and
# Targetcore(2026).vcxproj built in the same configuration.
#
#   pwsh baseline-check\run_baseline.ps1 -Platform x64 -Configuration Debug
#   pwsh baseline-check\run_baseline.ps1 -Platform x64 -Configuration Debug -Record
#
# Everything measured goes to out\baseline\<Platform>-<Configuration>\, matching
# or not. -Record copies it over the reference files as well.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][ValidateSet('x64', 'Win32')][string]$Platform,
    [Parameter(Mandatory)][ValidateSet('Debug', 'Release')][string]$Configuration,
    [Parameter(Mandatory)][string]$LibDir,       # holds Msgcore.lib and Targetcore.lib
    [switch]$Record
)
$repo    = (Resolve-Path "$PSScriptRoot\..").Path
$msgcore = (Resolve-Path "$repo\..\Msgcore").Path
. "$msgcore\tests\baseline\baseline_common.ps1"

$dll = "$repo\out\$Platform\$Configuration\Targetcore.dll"
foreach ($file in $dll, "$LibDir\Msgcore.lib", "$LibDir\Targetcore.lib") {
    if (-not (Test-Path $file)) { throw "$file is missing: build $Configuration|$Platform first" }
}

$out       = "$repo\out\baseline\$Platform-$Configuration"
$bin       = "$out\bin"
$results   = "$out\results"
$reference = "$PSScriptRoot\reference"
$sizes     = "class-sizes-$Platform-$Configuration.txt".ToLowerInvariant()
$exports   = "exports-cxx-$Platform.manifest".ToLowerInvariant()
if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $bin, $results, $reference | Out-Null
Copy-Item $dll, "$msgcore\out\$Platform\$Configuration\Msgcore.dll" $bin

Use-VisualStudio $Platform
$switches  = @(Get-CompilerSwitches $Configuration) + '/std:c++latest', "/I$repo", "/I$msgcore"
$libraries = 'Msgcore.lib', 'Targetcore.lib', 'ws2_32.lib', 'MsWsock.lib', 'Propsys.lib',
             'shell32.lib', 'ole32.lib', (Get-ComLibrary $Configuration)

foreach ($name in 'class_sizes', 'log_reference', 'out_of_memory') {
    Build-Program "$bin\$name.exe" $switches "$PSScriptRoot\$name.cpp" $libraries $LibDir
}

# The flat C names against abi-flat.manifest, and the C++ names against the
# recorded list. The list is per platform and the same in Debug and Release.
$abi = @('--library', $dll, '--manifest', "$repo\.github\ci\abi-flat.manifest",
         '--dumpbin', (Get-Command dumpbin.exe).Source, '--write-cxx', "$results\$exports")
if (-not $Record) { $abi += '--cxx-manifest', "$reference\$exports" }
Invoke-Check 'exports' 'python' (@("$repo\.github\ci\check_abi_exports.py") + $abi)

$measured = @(& "$bin\class_sizes.exe")
if ($LASTEXITCODE) { throw "class_sizes.exe failed (exit $LASTEXITCODE)" }
Save-ClassSizes "$results\$sizes" $measured
Test-ClassList $repo 'Targetcore_EXT|Targetcore_API' @($measured | ForEach-Object { ($_ -split ' ')[0] })
if (-not $Record) { Compare-ClassSizes $measured "$reference\$sizes" }

$folders = if ($Record) { @($results) } else { @($results, $reference) }
Invoke-Check 'log files' "$bin\log_reference.exe" $folders

Invoke-Check 'out of memory' "$bin\out_of_memory.exe" @()

if ($Record) {
    Copy-Item "$results\*" $reference -Force
    Write-Host "Recorded in $reference. Read the difference before committing it."
}
exit (Complete-Baseline $results $reference)
