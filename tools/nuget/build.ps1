# Builds the x64 Debug and Release DLLs that stage.ps1 packages.
#
# $Repo is a clean clone of the Targetcore release tag. A clean clone of the matching
# Msgcore tag must sit beside it as ..\Msgcore, already built (x64, Debug and Release),
# because Targetcore includes ..\Msgcore and links its import library.
# Keep both outside the MSCS tree: inside it, Directory.Build.props redirects the
# import libraries into the shared lib\ folder.
#Requires -Version 7
param([string]$Repo = 'C:\ivypack\Targetcore')
$ErrorActionPreference = 'Stop'
$Repo = (Resolve-Path $Repo).Path
$msgcore = Join-Path (Split-Path $Repo) 'Msgcore'

for ($d = $Repo; $d; $d = Split-Path $d) {
  if (Test-Path "$d\Directory.Build.props") { throw "$d\Directory.Build.props would change this build; clone somewhere else" }
}

$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -version '[18.0,19.0)' -latest -products * -requires Microsoft.Component.MSBuild -property installationPath
if (-not $vs) { throw 'Visual Studio 2026 (18.x) not found' }
$msbuild = "$vs\MSBuild\Current\Bin\amd64\MSBuild.exe"

if (-not (Test-Path "$Repo\vcpkg_installed\x64-windows-static-md\lib\libcrypto.lib")) {
  $vcpkg = "$vs\VC\vcpkg\vcpkg.exe"
  if (-not (Test-Path $vcpkg)) { $vcpkg = "$env:VCPKG_INSTALLATION_ROOT\vcpkg.exe" }
  Push-Location $Repo
  try { & $vcpkg install --triplet x64-windows-static-md } finally { Pop-Location }
  if ($LASTEXITCODE) { throw 'vcpkg could not install OpenSSL' }
}

# WDMSCS_LIB goes on the command line, already complete: a standalone clone has no
# Directory.Build.props to add the platform and configuration to it.
$saved = $env:WDMSCS_VSUTILS, $env:CL
try {
  $env:WDMSCS_VSUTILS = $null   # when set, the build copies the DLL into the shared bin\ folder
  $env:CL = "/MP $env:CL"       # compile files in parallel
  $results = 'Release', 'Debug' | ForEach-Object -Parallel {
    $lib = "$using:Repo\lib\x64\$_"
    New-Item -ItemType Directory -Force $lib | Out-Null
    Copy-Item "$using:msgcore\lib\x64\$_\Msgcore.lib" $lib -ErrorAction Stop
    $log = & $using:msbuild "$using:Repo\Targetcore(2026).vcxproj" /nologo /v:minimal /nr:false /t:Rebuild `
        /p:Configuration=$_ /p:Platform=x64 "/p:WDMSCS_LIB=$lib"
    [pscustomobject]@{ Configuration = $_; ExitCode = $LASTEXITCODE; Log = $log }
  }
} finally { $env:WDMSCS_VSUTILS, $env:CL = $saved }
foreach ($r in $results) { "== $($r.Configuration)"; $r.Log }
$ok = @($results | Where-Object ExitCode -eq 0)
if ($ok.Count -ne 2) { throw "Build failed, see above: $(($results | Where-Object ExitCode -ne 0).Configuration)" }
'Built.'
