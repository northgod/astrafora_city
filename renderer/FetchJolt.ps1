[CmdletBinding()]
param([Parameter(Mandatory)][string]$Project,[string]$LocalArchive)
$ErrorActionPreference='Stop'
if($LocalArchive){$LocalArchive=(Resolve-Path -LiteralPath $LocalArchive).ProviderPath}
$library=Join-Path (Resolve-Path -LiteralPath $Project).ProviderPath 'Lib'
if (!(Test-Path -LiteralPath $library)) {
  New-Item -ItemType Directory -Path $library | Out-Null
}
if ((Get-Item -LiteralPath $library -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) {
  throw 'Expected a local Lib directory.'
}
$folder=New-Item -ItemType Directory -Path (Join-Path $library 'jolt_r01')
Push-Location $folder.FullName
try {
  $url='https://codeload.github.com/jrouwe/JoltPhysics/tar.gz/cf16769bb0ede9c45d57d06068ff0689e9702f5c'
  if($LocalArchive) {
    Copy-Item -LiteralPath $LocalArchive -Destination 'jolt.tar.gz'
  } else {
    curl.exe --fail --silent --show-error --location --proto '=https' --max-time 120 --output 'jolt.tar.gz' $url
    if ($LASTEXITCODE) { throw 'Failed to fetch Jolt' }
  }
  if ((Get-FileHash -LiteralPath 'jolt.tar.gz').Hash -ne '4A6B3FED152FD0FA3D9A855F0E8ED06E74ECD5FA1021AE2E1FC3249C30D769BD') {
    throw 'Jolt download or archive hash mismatch'
  }
  $source=New-Item -ItemType Directory -Path 'src'
  $prefix='JoltPhysics-cf16769bb0ede9c45d57d06068ff0689e9702f5c'
  tar.exe -xzf 'jolt.tar.gz' --strip-components=1 -C $source.FullName "$prefix/Jolt" "$prefix/Build/CMakeLists.txt" "$prefix/LICENSE"
  if ($LASTEXITCODE) { throw 'Failed to extract Jolt' }
} finally { Pop-Location }
