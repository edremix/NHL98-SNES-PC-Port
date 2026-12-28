param(
  [Parameter(Mandatory=$true)][string]$BaseArchive,
  [Parameter(Mandatory=$true)][string]$WorkRoot,
  [Parameter(Mandatory=$true)][string]$ToolsRoot,
  [switch]$Clean
)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$expected = 'CEB362D925374CD9E38FFF91D30D9B36827881F42E74017FFE0DBDB161DDED57'
$archive = (Resolve-Path -LiteralPath $BaseArchive).Path
if((Get-FileHash $archive -Algorithm SHA256).Hash -ne $expected){ throw 'Windows source archive SHA-256 does not match the pinned 1.1.0 archive.' }
$work = [IO.Path]::GetFullPath($WorkRoot)
if($Clean -and (Test-Path -LiteralPath $work)){ Remove-Item -LiteralPath $work -Recurse -Force }
New-Item -ItemType Directory -Force -Path $work | Out-Null
Expand-Archive -LiteralPath $archive -DestinationPath $work -Force
$source = Get-ChildItem -LiteralPath $work -Directory | Where-Object { Test-Path (Join-Path $_.FullName 'CMakeLists.txt') } | Select-Object -First 1
if(-not $source){ throw 'Windows source root was not found after extraction.' }
if(Test-Path (Join-Path $source.FullName 'rom.cfg')){ throw 'ROM-free base unexpectedly contains rom.cfg.' }
$patch = Join-Path $repo 'integration\source-patches\windows-1.1.0-to-1.3.2.patch'
& git -C $source.FullName apply --check --ignore-space-change $patch
if($LASTEXITCODE){ throw 'Windows cumulative patch does not apply.' }
& git -C $source.FullName apply --ignore-space-change $patch
if($LASTEXITCODE){ throw 'Windows cumulative patch application failed.' }
$sdk = Join-Path $source.FullName 'third_party\recomp-achievements'
if(-not (Test-Path (Join-Path $sdk 'sdk\CMakeLists.txt'))){
  git clone --no-checkout https://github.com/elripalda/RecompAchievements.git $sdk
  if($LASTEXITCODE){ throw 'Could not clone RecompAchievements SDK.' }
  & git -C $sdk checkout --detach 3b95f14d195a56e24cc12608d52b408398bd561a
  if($LASTEXITCODE){ throw 'Could not checkout the pinned RecompAchievements SDK commit.' }
}
$tools = (Resolve-Path -LiteralPath $ToolsRoot).Path
& (Join-Path $source.FullName 'build-local.ps1') -ToolsRoot $tools
if($LASTEXITCODE){ exit $LASTEXITCODE }
$smoke = Join-Path $source.FullName 'build\nhl98_achievements_test.exe'
if(-not (Test-Path -LiteralPath $smoke)){ throw "Achievement smoke-test executable was not built: $smoke" }
& $smoke
if($LASTEXITCODE){ throw "Achievement smoke test failed with exit code $LASTEXITCODE." }
Write-Host "Windows 1.3.2 build and achievement smoke test passed: $source"