[CmdletBinding()]
param(
  [Parameter(Mandatory)][string]$Project,
  [Parameter(Mandatory)][ValidatePattern('^build_r[0-9]{2,3}$')][string]$Run,
  [string]$Coordinates,
  [switch]$KernelOnly,
  [switch]$PhysicsOnly,
  [ValidateSet('Auto','Standard','Mixed','BC7','Restore')][string]$TextureMode='Auto',
  [string]$TexturePython
)
$ErrorActionPreference = 'Stop'
$Project = (Resolve-Path -LiteralPath $Project).ProviderPath
$work = Join-Path $Project 'tmp'
$library = Join-Path $Project 'Lib'
$build = Join-Path $work $Run
if (!$PhysicsOnly -and (Test-Path -LiteralPath $build)) {
  $item = Get-Item -LiteralPath $build -Force
  if (!$item.PSIsContainer -or ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
    throw "Expected a local build directory: $Run"
  }
  $entries = @(Get-ChildItem -LiteralPath $build -Force)
  if ($entries.Count -ne 1 -or $entries[0].Name -cne '.in_use' -or
      $entries[0].PSIsContainer -or ($entries[0].Attributes -band [IO.FileAttributes]::ReparsePoint)) {
    throw "Build exists: $Run"
  }
} elseif (!$PhysicsOnly) {
  New-Item -ItemType Directory -Path $build | Out-Null
}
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
$physics=Join-Path $library 'jolt_r01/lib02'
if (!$KernelOnly) {
  $root=(Resolve-Path -LiteralPath (Join-Path $library 'jolt_r01/src')).ProviderPath
  $tools= & $vswhere -prerelease -latest -products * -requires Microsoft.VisualStudio.Component.VC.CMake.Project -property installationPath
  if (!$tools) { $tools=$vs }
  $cmake=Join-Path $tools 'Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe'
  if (!(Test-Path -LiteralPath $cmake)) { $cmake=(Get-Command cmake.exe).Source }
  & $cmake -S (Join-Path $PSScriptRoot 'Physics') -B $physics -G Ninja "-DJOLT_PATH=$root" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release -DCMAKE_DISABLE_PRECOMPILE_HEADERS=ON -DCMAKE_CXX_FLAGS=/utf-8
  if ($LASTEXITCODE) { throw 'AstraWind configuration failed.' }
  & $cmake --build $physics --target AstraWind -j 7 | Where-Object { $_ -notmatch 'インクルード|including file|^メモ' }
  if ($LASTEXITCODE) { throw 'Jolt build failed.' }
  if ($PhysicsOnly) {return}
}
$nvcc = (Get-Command nvcc.exe).Source
$cudaLib = Join-Path (Split-Path (Split-Path $nvcc)) 'lib\x64'
foreach ($name in @('light.cu','quarter.cuh','swatch.cuh','swatch_host.cuh','swatch_surface.cuh','loom.hpp','loom.cuh','air.cuh','residency.cuh','market.cuh','guild.cuh','loom_io.hpp','squall.hpp','bakehouse.hpp','oven.cuh','rain.hpp','rain.cuh','drift.hpp','drift.cuh','eaves.hpp','eaves.cuh','plant_light.cuh','window.cuh','parlour.cuh','water.cuh','atmosphere.cuh','breaks.cuh','firmament.cuh','sidereal.hpp','orbits.hpp','materials.cuh','reflections.cuh','patina.cuh','wear.hpp','upkeep.hpp','upkeep.cuh','core.hpp','tree.cpp')) {
  Copy-Item -LiteralPath (Join-Path $PSScriptRoot $name) -Destination $build
}
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'Physics/Wind.h') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'riverbed.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'bookseller.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'bookcourt.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'boil.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'ignis_age.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'civic_age.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'tower_map.hpp') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'clock_bake.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'city_age.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'city_bake.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'housekeeping.cuh') -Destination $build
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'wash.cuh') -Destination $build
if ($TextureMode -eq 'Auto') {
  $fromZip = (Test-Path -LiteralPath (Join-Path $Project 'Astrafora.exe') -PathType Leaf) -and
    !(Test-Path -LiteralPath (Join-Path $Project 'resources/weaves_v001/originals'))
  $TextureMode = if ($fromZip) { 'Restore' } else { 'Mixed' }
}
if (!$TexturePython) {
  $venv = Join-Path $library 'texture_env_r01/Scripts/python.exe'
  $TexturePython = if ($TextureMode -in 'Mixed','BC7' -and (Test-Path -LiteralPath $venv -PathType Leaf)) { $venv } else { 'python' }
}
if ($TextureMode -in 'Mixed','BC7') {
  & cl.exe /nologo /O2 /EHsc /MT /std:c++17 /utf-8 /DNOMINMAX (Join-Path $Project 'tools/swatch_pixels.cpp') "/Fo$build/pixels.obj" "/Fe:$build/pixels.exe" /link windowscodecs.lib ole32.lib
  if ($LASTEXITCODE) { throw 'WIC texture baker failed.' }
}
& $TexturePython -B -X utf8 (Join-Path $Project 'tools/bake_swatches.py') $build $TextureMode
if ($LASTEXITCODE) { throw 'Swatch staging failed.' }
if (!$KernelOnly) {
  foreach ($name in @('main.cpp','errand_caption.hpp','folio.hpp','market_study.hpp','guild_study.hpp','gust_study.hpp','footway.hpp','foley.hpp','spatial.hpp','spatial_study.hpp','acoustics.hpp','echo_study.hpp','sound.hpp','sound_study.hpp','audio_device.hpp','baking.hpp','bakery_study.hpp','weather.hpp','forecast.hpp','watch_study.hpp','windfall.hpp','drift_study.hpp','showers.hpp','eaves_study.hpp','clearing_study.hpp','sunbreak_study.hpp','night_study.hpp','observatory.hpp','day_study.hpp','rain_study.hpp','export.hpp','avenue.hpp','window_study.hpp','flex.hpp','breeze.hpp','ink.hpp','playback.hpp','twilight.hpp','study.hpp','aging.hpp','house_study.hpp','preview_check.hpp')) { Copy-Item -LiteralPath (Join-Path $PSScriptRoot $name) -Destination $build }
  Get-ChildItem -LiteralPath (Join-Path $Project 'source') -Filter '*.hpp' -File | Copy-Item -Destination $build
  & python -B -X utf8 (Join-Path $Project 'tools\steam_audio.py') $build
  if ($LASTEXITCODE) { throw 'Steam Audio staging failed.' }
  & python -B -X utf8 (Join-Path $Project 'tools\shop_sounds.py') (Join-Path $build 'shop_pcm.hpp')
  if ($LASTEXITCODE) { throw 'Shop sound packing failed.' }
  & python (Join-Path $Project 'source\survey.py') $Coordinates (Join-Path $build 'survey.hpp')
  if ($LASTEXITCODE) { throw 'Survey failed.' }
}
Push-Location -LiteralPath $build
try {
  $hash = ((Get-FileHash 'Wind.h').Hash + (Get-FileHash 'core.hpp').Hash + (Get-FileHash 'light.cu').Hash + ((& $nvcc --version) -join '') + $vs)
  $hash += (Get-FileHash 'water.cuh').Hash + (Get-FileHash 'atmosphere.cuh').Hash + (Get-FileHash 'materials.cuh').Hash + (Get-FileHash 'patina.cuh').Hash + (Get-FileHash 'wear.hpp').Hash + (Get-FileHash 'upkeep.hpp').Hash + (Get-FileHash 'upkeep.cuh').Hash
  $hash += (Get-FileHash 'reflections.cuh').Hash + (Get-FileHash 'plant_light.cuh').Hash + (Get-FileHash 'window.cuh').Hash + (Get-FileHash 'parlour.cuh').Hash
  $hash += (Get-FileHash 'squall.hpp').Hash + (Get-FileHash 'rain.hpp').Hash + (Get-FileHash 'rain.cuh').Hash
  $hash += (Get-FileHash 'drift.hpp').Hash + (Get-FileHash 'drift.cuh').Hash
  $hash += (Get-FileHash 'eaves.hpp').Hash + (Get-FileHash 'eaves.cuh').Hash + (Get-FileHash 'breaks.cuh').Hash + (Get-FileHash 'firmament.cuh').Hash + (Get-FileHash 'sidereal.hpp').Hash + (Get-FileHash 'orbits.hpp').Hash
  $hash += (Get-FileHash 'air.cuh').Hash + (Get-FileHash 'residency.cuh').Hash + (Get-FileHash 'market.cuh').Hash + (Get-FileHash 'guild.cuh').Hash
  $hash += (Get-FileHash 'loom.hpp').Hash + (Get-FileHash 'loom.cuh').Hash + (Get-FileHash 'ignis_age.cuh').Hash
  $hash += (Get-FileHash 'housekeeping.cuh').Hash
  $hash += (Get-FileHash 'riverbed.cuh').Hash
  $hash += (Get-FileHash 'boil.cuh').Hash
  $hash += (Get-FileHash 'civic_age.cuh').Hash
  $hash += (Get-FileHash 'tower_map.hpp').Hash + (Get-FileHash 'clock_bake.cuh').Hash
  $hash += (Get-FileHash 'city_age.cuh').Hash + (Get-FileHash 'city_bake.cuh').Hash
  $hash += (Get-FileHash 'wash.cuh').Hash
  $hash += (Get-FileHash 'cut_flow.hpp').Hash
  $hash += (Get-FileHash 'bakehouse.hpp').Hash + (Get-FileHash 'oven.cuh').Hash
  $hash += (Get-FileHash 'bookseller.cuh').Hash
  $hash += (Get-FileHash 'bookcourt.cuh').Hash + (Get-FileHash 'quarter.cuh').Hash
  foreach ($extra in 'swatches.hpp','swatch.cuh','swatch_host.cuh','swatch_surface.cuh') { $hash += (Get-FileHash $extra).Hash }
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
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'ignis.rc') -Destination $build
    $island = Join-Path $Project 'resources/island_v002.bin'
    if (Test-Path -LiteralPath $island -PathType Leaf) {
      Copy-Item -LiteralPath $island -Destination (Join-Path $build 'island.bin')
    } else {
      & python -B -X utf8 (Join-Path $Project 'tools/landform.py') (Join-Path $build 'island.bin')
      if ($LASTEXITCODE) { throw 'Island survey failed.' }
    }
    Get-ChildItem -LiteralPath (Join-Path $Project 'resources/ignis') -File -Filter '*.jpg' | Copy-Item -Destination $build
    Copy-Item -LiteralPath (Join-Path $Project 'resources/ignis/fortis_v001.png') -Destination $build
    Copy-Item -LiteralPath (Join-Path $Project 'resources/ignis/ignis_windrose_v001.png') -Destination $build
    Copy-Item -LiteralPath (Join-Path $Project 'resources/ignis/ignis_passage_v001.png') -Destination $build
    Copy-Item -LiteralPath (Join-Path $Project 'resources/ignis/ignis_clover_v001.png') -Destination $build
    Get-ChildItem -LiteralPath (Join-Path $Project 'resources/air') -File -Filter '*.jpg' | Copy-Item -Destination $build
    Get-ChildItem -LiteralPath (Join-Path $Project 'resources/market') -File -Filter '*.jpg' | Copy-Item -Destination $build
    Get-ChildItem -LiteralPath (Join-Path $Project 'resources/guild') -File -Filter '*.jpg' | Copy-Item -Destination $build
    Get-ChildItem -LiteralPath (Join-Path $Project 'resources/kitchen') -File -Filter '*.jpg' | Copy-Item -Destination $build
    Copy-Item -LiteralPath (Join-Path $Project 'resources/sound/kitchen_v001/edits/simmer.pcm') -Destination $build
    Copy-Item -LiteralPath (Join-Path $Project 'resources/sound/noon_v001/edits/voices.pcm') -Destination $build
    Copy-Item -LiteralPath (Join-Path $Project 'resources/sound/west_v001/edits/falls.pcm') -Destination $build
    Copy-Item -LiteralPath (Join-Path $Project 'resources/sound/boil_v001/edits/boil.pcm') -Destination $build
    & rc.exe /nologo /fo ignis.res ignis.rc
    if ($LASTEXITCODE) { throw 'Ignis texture resources failed.' }
    $linkInputs = @("$physics/AstraWind.lib", "$physics/library/Jolt.lib", "/LIBPATH:$cudaLib",
        'cudart_static.lib','user32.lib','gdi32.lib','windowscodecs.lib','ole32.lib','avrt.lib','/SUBSYSTEM:WINDOWS','/ENTRY:wmainCRTStartup')
    & cl.exe /nologo /O2 /EHsc /MT /std:c++17 /utf-8 /DNOMINMAX /W3 main.cpp tree.cpp light.obj ignis.res /Fe:RoomCompiler.exe /link @linkInputs
    if ($LASTEXITCODE) { throw 'Host compile failed.' }
    $catalogue = Start-Process -FilePath (Join-Path $build 'RoomCompiler.exe') -WorkingDirectory $build -WindowStyle Hidden -Wait -PassThru -ArgumentList '--bake-rooms' -RedirectStandardOutput (Join-Path $build 'rooms.log') -RedirectStandardError (Join-Path $build 'rooms.err')
    if ($catalogue.ExitCode -ne 0) {
        Get-Content -LiteralPath 'rooms.err' -Tail 4
        throw 'Room catalogue failed.'
    }
    Get-Content -LiteralPath 'rooms.log' -Tail 1
    Set-Content -LiteralPath 'rooms.rc' -Value '8724 RCDATA "rooms.idx"' -Encoding ASCII
    & rc.exe /nologo /fo rooms.res rooms.rc
    if ($LASTEXITCODE) { throw 'Room resource failed.' }
    & link.exe /NOLOGO /OUT:Astrafora.exe main.obj tree.obj light.obj ignis.res rooms.res @linkInputs
    if ($LASTEXITCODE) { throw 'Viewer link failed.' }
  }
  Write-Output "Build $build"
} finally { Pop-Location }
