[CmdletBinding()]
param(
  [Parameter(Mandatory)][string]$Build,
  [string]$CharacterRenderer,
  [switch]$HostOnly,
  [switch]$DeviceOnly
)
$ErrorActionPreference = 'Stop'
$project = (Resolve-Path -LiteralPath "$PSScriptRoot/../..").ProviderPath
$build = (Resolve-Path -LiteralPath $Build).ProviderPath
if (!$CharacterRenderer) { $CharacterRenderer = "$project/../../../../tools/ScarletRenderer/character" }
$engine = (Resolve-Path -LiteralPath $CharacterRenderer).ProviderPath
$parent = [IO.Path]::GetDirectoryName($build)
if ([IO.Path]::GetDirectoryName($parent) -ne $project -or [IO.Path]::GetFileName($parent) -ne 'tmp' -or
    [IO.Path]::GetFileName($build) -cnotmatch '^build_r[0-9]{2,3}$' -or
    ((Get-Item -LiteralPath $build -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) -or
    ((Get-Item -LiteralPath $parent -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) -or
    !(Test-Path -LiteralPath "$build/.in_use" -PathType Leaf)) { throw 'Choose an active city build' }
if ($HostOnly -and $DeviceOnly) { throw 'Use at most one incremental mode' }
& python -B -X utf8 "$PSScriptRoot/link.py" $build
if ($LASTEXITCODE) { throw 'Character pass staging failed' }
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) { throw 'Visual Studio C++ toolset missing' }
$env:SR_VCVARS = Join-Path $vs 'VC\Auxiliary\Build\vcvars64.bat'
$lines = & $env:ComSpec /d /s /c --% "call "%SR_VCVARS%" >nul && set"
if ($LASTEXITCODE) { throw 'vcvars64 failed' }
foreach ($line in $lines) {
  if ($line -match '^(PATH|INCLUDE|LIB|LIBPATH|WindowsSDKDir|WindowsSDKVersion|VCToolsInstallDir|VCINSTALLDIR)=(.*)$') {
    [Environment]::SetEnvironmentVariable($Matches[1],$Matches[2],'Process')
  }
}
$physics = Join-Path $project 'Lib/jolt_r01/lib02'
if (!(Test-Path -LiteralPath "$physics/AstraWind.lib")) {
  # v051 built the same library next to its numbered builds.
  $physics = Join-Path $parent 'jolt_r01/lib02'
}
if (!(Test-Path -LiteralPath "$physics/AstraWind.lib")) { throw 'Build the city wind library first' }
$nvcc = (Get-Command nvcc.exe).Source
$cudaLib = Join-Path (Split-Path (Split-Path $nvcc)) 'lib/x64'
Push-Location -LiteralPath $build
try {
  if (!$HostOnly) {
    & $nvcc --use-local-env -O3 -std=c++17 -arch=sm_89 --use_fast_math -Xcompiler /utf-8 -I $engine -I $PSScriptRoot -I . -c actor_light.cu -o actor_light.obj
    if ($LASTEXITCODE) { throw 'Actor CUDA compilation failed' }
  }
  if (!$DeviceOnly) {
    & cl.exe /nologo /O2 /EHsc /MT /std:c++17 /utf-8 /DNOMINMAX /W3 "/I$engine" "/I$PSScriptRoot" /I. /c actor_main.cpp |
      Where-Object { $_ -notmatch 'warning C(4244|4305|4267)' }
    if ($LASTEXITCODE) { throw 'Actor host compilation failed' }
  }
  & link.exe /nologo actor_main.obj tree.obj actor_light.obj ignis.res /OUT:AstraforaActors.exe "$physics/AstraWind.lib" "$physics/library/Jolt.lib" "/LIBPATH:$cudaLib" cudart_static.lib user32.lib gdi32.lib windowscodecs.lib ole32.lib avrt.lib /SUBSYSTEM:WINDOWS /ENTRY:wmainCRTStartup
  if ($LASTEXITCODE) { throw 'Actor link failed' }
  Write-Output (Join-Path $build 'AstraforaActors.exe')
} finally { Pop-Location }
