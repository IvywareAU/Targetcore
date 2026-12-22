# Collects what build.ps1 produced into stage\, after checking the exports.
param([string]$Repo = 'C:\ivypack\Targetcore')
$ErrorActionPreference = 'Stop'
$Repo = (Resolve-Path $Repo).Path
Set-Location $PSScriptRoot
Remove-Item stage -Recurse -Force -ErrorAction Ignore

$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -version '[18.0,19.0)' -latest -products * -property installationPath
$dumpbin = Get-ChildItem "$vs\VC\Tools\MSVC\*\bin\Hostx64\x64\dumpbin.exe" | Select-Object -Last 1
if (-not $dumpbin) { throw 'dumpbin.exe not found in Visual Studio 2026' }

$manifest = "$Repo\.github\ci\abi-flat.manifest"
$want = Get-Content $manifest | Where-Object { $_ -and $_ -notmatch '^\s*#' } | ForEach-Object { $_.Trim() }
if (-not $want) { throw "$manifest lists no functions" }

New-Item -ItemType Directory stage\include, stage\licenses | Out-Null
Copy-Item "$Repo\Targetcore_c.h", "$Repo\Targetcore_version.h" stage\include
Copy-Item "$Repo\LICENSE", "$Repo\NOTICE" stage\licenses
# The DLL contains libcrypto, so OpenSSL's licence travels with it (see NOTICE).
Copy-Item "$Repo\vcpkg_installed\x64-windows-static-md\share\openssl\copyright" stage\licenses\OPENSSL-LICENSE.txt
Copy-Item README.md stage

foreach ($c in 'Debug', 'Release') {
  $dll = "$Repo\out\x64\$c\Targetcore.dll"
  $lib = "$Repo\lib\x64\$c\Targetcore.lib"

  # The DLL: exports match the manifest, and its version matches Targetcore_version.h
  python "$Repo\.github\ci\check_abi_exports.py" --library $dll --manifest $manifest --dumpbin $dumpbin.FullName
  if ($LASTEXITCODE) { throw "$c Targetcore.dll does not match the ABI manifest" }

  # The import library: a stale one gives users link errors on the newest functions
  $have = & $dumpbin.FullName /nologo /exports $lib | ForEach-Object { $_.Trim() }
  if ($LASTEXITCODE) { throw "dumpbin could not read $lib" }
  $missing = $want | Where-Object { $_ -notin $have }
  if ($missing) { throw "$c Targetcore.lib is out of date: $missing" }

  New-Item -ItemType Directory "stage\x64\$c" | Out-Null
  Copy-Item $dll, "$Repo\out\x64\$c\Targetcore.pdb", $lib "stage\x64\$c"
}
'Staged.'
