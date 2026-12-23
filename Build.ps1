[CmdletBinding()]
param(
  [ValidatePattern('^build_r[0-9]{2,3}$')][string]$Run,
  [string]$LocalArchive,
  [ValidateSet('Auto','Standard','Mixed','BC7','Restore')][string]$TextureMode='Auto',
  [string]$TexturePython
)

$ErrorActionPreference = 'Stop'
$project = $PSScriptRoot
$work = Join-Path $project 'tmp'
$library = Join-Path $project 'Lib'
$engine = Join-Path $project 'renderer'
$coordinates = Join-Path $project 'resources/coordinates.json'
foreach ($name in 'tmp','archive','Lib') {
    $directory = Join-Path $project $name
    if (!(Test-Path -LiteralPath $directory)) {
        New-Item -ItemType Directory -Path $directory | Out-Null
    }
    $item = Get-Item -LiteralPath $directory -Force
    if (!$item.PSIsContainer -or ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
        throw "Expected a local directory: $directory"
    }
}

# A build number refers to a local trial, not to a release tag.
if (!$Run) {
    $Run = 1..999 | ForEach-Object { 'build_r{0:00}' -f $_ } |
        Where-Object { !(Test-Path -LiteralPath (Join-Path $work $_)) } |
        Select-Object -First 1
    if (!$Run) { throw 'No free build number in tmp.' }
}
# renderer/Build.ps1 also accepts a fresh directory reserved by tmp-janitor begin.
$fetch = Join-Path $engine 'FetchJolt.ps1'
if (Test-Path -LiteralPath $fetch) {
    $jolt = Join-Path $library 'jolt_r01'
    if (!(Test-Path -LiteralPath $jolt)) {
        if ($LocalArchive) {
            & $fetch -Project $project -LocalArchive $LocalArchive
        } else {
            & $fetch -Project $project
        }
    }
    if (!(Test-Path -LiteralPath "$jolt/src/Build/CMakeLists.txt")) {
        throw 'Incomplete Jolt cache in Lib/jolt_r01.'
    }
}
& "$engine/Build.ps1" -Project $project -Coordinates $coordinates -Run $Run -TextureMode $TextureMode -TexturePython $TexturePython
$exe = Join-Path $work "$Run/Astrafora.exe"
if (!(Test-Path -LiteralPath $exe)) { $exe = Join-Path $work "$Run/Canal.exe" }
if (!(Test-Path -LiteralPath $exe)) { throw 'Build did not produce a viewer.' }
Write-Host "Viewer    $exe"
