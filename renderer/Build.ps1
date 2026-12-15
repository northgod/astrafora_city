[CmdletBinding()]
param(
  [Parameter(Mandatory)][string]$Project,
  [Parameter(Mandatory)][ValidatePattern('^build_r[0-9]{2,3}$')][string]$Run,
  [string]$Coordinates,
  [switch]$KernelOnly
)
$ErrorActionPreference = 'Stop'
$Project = (Resolve-Path -LiteralPath $Project).ProviderPath
$work = Join-Path $Project 'tmp'
$build = Join-Path $work $Run
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) { throw 'Visual Studio C++ toolset missing.' }
$env:SR_VCVARS = Join-Path $vs 'VC\Auxiliary\Build\vcvars64.bat'
$lines = & $env:ComSpec /d /s /c --% "call "%SR_VCVARS%" >nul && set"
if ($LASTEXITCODE) { throw 'vcvars64 failed.' }
foreach ($line in $lines) {
  if ($line -match '^(PATH|INCLUDE|LIB|LIBPATH|VCToolsInstallDir|WindowsSDKDir|WindowsSDKVersion|VCINSTALLDIR|VSINSTALLDIR)=(.*)$') {
    [Environment]::SetEnvironmentVariable($Matches[1],$Matches[2],'Process')
  }
}
$nvcc = (Get-Command nvcc.exe).Source
$cudaLib = Join-Path (Split-Path (Split-Path $nvcc)) 'lib\x64'
if (Test-Path -LiteralPath $build) { throw 'Choose a new run number.' }
New-Item -ItemType Directory -Path $build | Out-Null
foreach ($name in @('core.hpp','light.cu','tree.cpp')) {
  Copy-Item -LiteralPath (Join-Path $PSScriptRoot $name) -Destination $build
}
if (!$KernelOnly) {
  foreach ($name in @('main.cpp','export.hpp')) { Copy-Item -LiteralPath (Join-Path $PSScriptRoot $name) -Destination $build }
  Get-ChildItem -LiteralPath (Join-Path $Project 'source') -Filter '*.hpp' -File | Copy-Item -Destination $build
  & python (Join-Path $Project 'source\survey.py') $Coordinates (Join-Path $build 'survey.hpp')
  if ($LASTEXITCODE) { throw 'Survey failed.' }
}
Push-Location -LiteralPath $build
try {
  $hash = ((Get-FileHash 'core.hpp').Hash + (Get-FileHash 'light.cu').Hash + ((& $nvcc --version) -join '') + $vs)
  $cache = Get-ChildItem -LiteralPath $work -Directory -Filter 'build_r*' | Where-Object {
     (Test-Path -LiteralPath (Join-Path $_.FullName 'kernel.hash')) -and
     ((Get-Content -LiteralPath (Join-Path $_.FullName 'kernel.hash') -Raw).Trim() -eq $hash)
  } | Select-Object -First 1
  if ($cache) { Copy-Item -LiteralPath (Join-Path $cache.FullName 'light.obj') -Destination $build }
  else {
    & $nvcc --use-local-env -O3 -std=c++17 -arch=sm_89 --use_fast_math -Xcompiler /utf-8 -c light.cu -o light.obj
    if ($LASTEXITCODE) { throw 'CUDA compile failed.' }
    Set-Content -LiteralPath 'kernel.hash' -Value $hash -Encoding ASCII
  }
  if (!$KernelOnly) {
    & cl.exe /nologo /O2 /EHsc /MT /std:c++17 /utf-8 /DNOMINMAX /W3 main.cpp tree.cpp light.obj /Fe:Astrafora.exe /link "/LIBPATH:$cudaLib" cudart_static.lib user32.lib gdi32.lib windowscodecs.lib ole32.lib /SUBSYSTEM:WINDOWS /ENTRY:wmainCRTStartup
    if ($LASTEXITCODE) { throw 'Host compile failed.' }
  }
  Write-Output "Build $build"
} finally { Pop-Location }
