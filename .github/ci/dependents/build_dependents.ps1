# Builds the published programs and libraries that use the C++ classes of Msgcore
# and Targetcore, and runs their tests.
#
# NOTES:- Root holds the repositories side by side under their real names, as the
#         MSCS tree does. MFC stays available: MsgcoreMFC and TargetcoreMFC are
#         MFC libraries, and most of the examples are MFC programs
#       : Nothing stops at the first failure. Every step runs, the table at the
#         end shows each result, and the exit code is the number that failed
#       : A step whose program needs something a hosted runner lacks is listed as
#         not run, with the reason, and never as passed
param(
    [Parameter(Mandatory)][string] $Root,
    [ValidateSet('Debug', 'Release')][string] $Configuration = 'Debug',
    [ValidateSet('x64', 'Win32')][string] $Platform = 'x64'
)
$ErrorActionPreference = 'Continue'
$PSNativeCommandUseErrorActionPreference = $false
$Root = (Resolve-Path $Root).Path
$here = $PSScriptRoot
$bits = if ($Platform -eq 'x64') { '64' } else { '32' }
$bin  = "$Root\bin\$Configuration$bits"
$lib  = "$Root\lib\$Platform\$Configuration"
$results = [System.Collections.ArrayList]::new()

function Add-Result([string] $name, [string] $result) {
    [void]$results.Add([pscustomobject]@{ Step = $name; Result = $result })
}
# NOTES: $step, because the body sees the names used here before its caller's own
function Invoke-Step([string] $step, [scriptblock] $body) {
    Write-Host "::group::$step"
    $global:LASTEXITCODE = 0
    try { & $body | Out-Host; $code = $LASTEXITCODE } catch { Write-Host $_; $code = 'exception' }
    Write-Host "::endgroup::"
    if ($code -ne 0) { Write-Host "::error::$step failed ($code)" }
    Add-Result $step $(if ($code -eq 0) { 'passed' } else { "FAILED ($code)" })
}
function Build([string] $project) {
    Invoke-Step "build $project" {
        & $msbuild "$Root\$project" /nologo /m /nr:false /v:minimal /clp:NoSummary `
            /p:Configuration=$Configuration /p:Platform=$Platform
    }
}
function Run([string] $exe) {
    Invoke-Step "run $exe" {
        if (-not (Test-Path "$Root\$exe")) { throw "missing $exe" }
        Push-Location (Split-Path "$Root\$exe")
        try {
            $p = Start-Process "$Root\$exe" -PassThru -NoNewWindow
            if (-not $p.WaitForExit(180000)) { $p.Kill($true); throw 'did not finish in 180 seconds' }
            $global:LASTEXITCODE = $p.ExitCode
        } finally { Pop-Location }
    }
}

$vs = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -version '[18.0,19.0)' -latest -products * -property installationPath
$msbuild = "$vs\MSBuild\Current\Bin\amd64\MSBuild.exe"

# What the MSCS tree has around the repositories
New-Item -ItemType Directory -Force $bin, $lib, "$Root\vsutils" | Out-Null
Copy-Item "$Root\Msgcore\Platform" "$Root\Platform" -Recurse -Force
Copy-Item "$here\DelayLoadReport.cpp" "$Root\vsutils" -Force
Set-Content "$Root\Directory.Build.props" @'
<Project>
  <PropertyGroup>
    <WDMSCS_LIB>$(MSBuildThisFileDirectory)lib\$(Platform)\$(Configuration)</WDMSCS_LIB>
  </PropertyGroup>
</Project>
'@

foreach ($name in 'Msgcore', 'Targetcore') {
    Build "$name\$name(2026).vcxproj"
    Copy-Item "$Root\$name\out\$Platform\$Configuration\$name.dll" $bin -Force
}
foreach ($name in 'MsgcoreUtils', 'MsgcoreMFC', 'TargetcoreMFC') { Build "$name\$name(2026).vcxproj" }

Build 'MsgFacade\MsgFacade(2026).vcxproj'
Build 'TargetFacade\TargetFacade(2026).vcxproj'
if ($Platform -eq 'x64') {
    Build 'MsgFacade\MsgFacade(2026).sln'
    Build 'TargetFacade\TargetFacade(2026).sln'
    foreach ($name in 'TargetFacade') {
        Copy-Item "$Root\$name\out\$Platform\$Configuration\$name.dll" $bin -Force
    }
    foreach ($repo in 'MsgFacade', 'TargetFacade') {
        $tests = Get-ChildItem "$Root\$repo\out\$Platform\$Configuration" -Filter '*Test.exe' -ErrorAction SilentlyContinue
        if (-not $tests) { Add-Result "tests of $repo" 'FAILED (none built)' }
        foreach ($exe in $tests) {
            if ($exe.Name -eq 'ComSmokeTest.exe') { Add-Result "run $($exe.Name)" 'not run: needs a registered server; ComExamples covers it'; continue }
            Run $exe.FullName.Substring($Root.Length + 1)
        }
    }
    if ($Configuration -eq 'Debug') {
        foreach ($name in 'MsgcoreMFC', 'TargetcoreMFC') {
            Invoke-Step "unit suite of $name" { cmd /c "$Root\$name\tests\build_run_suite.bat" }
        }
    }
    foreach ($repo in '_Msgcore_UseExamples', '_Targetcore_UseExamples') {
        foreach ($tree in Get-ChildItem "$Root\$repo" -Directory | Where-Object { Test-Path "$_\run_all.ps1" }) {
            if ($tree.Name -eq 'PanamaJavaExamples') {
                Add-Result "$repo\$($tree.Name)" 'not run: Java, uses only the flat C API'
                continue
            }
            # Com232MeshTest talks between two serial ports, which a hosted runner lacks
            Invoke-Step "$repo\$($tree.Name)" {
                pwsh -NoProfile -File "$($tree.FullName)\run_all.ps1" -Config $Configuration | Tee-Object -Variable out
                $bad = @($out | Select-String '^(\S+).*\bexit=[^0]' | ForEach-Object { $_.Matches[0].Groups[1].Value })
                if ($LASTEXITCODE -eq 1 -and $bad.Count -eq 1 -and $bad[0] -like 'Com232MeshTest*') {
                    Add-Result "$repo\$($tree.Name): $($bad[0])" 'not run: needs two serial ports'
                    $global:LASTEXITCODE = 0
                }
            }
            $logs = "$($tree.FullName)\logs\$Configuration"
            if ($results[-1].Result -ne 'passed' -and (Test-Path $logs)) {
                foreach ($log in Get-ChildItem $logs -File) {
                    Write-Host "::group::log $($log.Name)"; Get-Content $log -Tail 40; Write-Host '::endgroup::'
                }
            }
        }
    }
}

$results | Format-Table -AutoSize -Wrap | Out-String -Width 200 | Write-Host
exit @($results | Where-Object Result -like 'FAILED*').Count
