param(
  [Parameter(Mandatory=$true)][ValidateSet('Windows','Android')][string]$Platform,
  [Parameter(Mandatory=$true)][string]$RomPath,
  [Parameter(Mandatory=$true)][string]$WorkRoot,
  [switch]$BuildDebug
)

$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$template = Join-Path $repo 'project-source'
$work = [IO.Path]::GetFullPath($WorkRoot)
$rom = (Resolve-Path -LiteralPath $RomPath).Path
$expectedRom = '8113c2cedafc8fd5a56c8638ae340fb275f263ff5c5e18d04dc6c3ebc5cfffee'
$frameworkCommit = 'ccfc12996df05ee0ffab7cdd82b1e1d78c64481c'
$achievementCommit = '3b95f14d195a56e24cc12608d52b408398bd561a'
$sdlCommit = '8e37db5e797b6167f3a00d697d816a684bd259c7'
$frameworkPatch = Join-Path $repo 'integration\source-patches\snesrecomp-ccfc1299-to-nhl98.patch'

if ((Get-FileHash -LiteralPath $rom -Algorithm SHA256).Hash.ToLowerInvariant() -ne $expectedRom) {
  throw 'ROM identity mismatch. Expected the documented NHL 98 USA revision.'
}
if (-not (Test-Path -LiteralPath $template)) { throw "Project source template missing: $template" }
if (Test-Path -LiteralPath $work) { throw "WorkRoot already exists; choose a fresh directory: $work" }
New-Item -ItemType Directory -Path $work | Out-Null
$project = Join-Path $work 'project'
$framework = Join-Path $work 'snesrecomp'
$sdk = Join-Path $project 'third_party\recomp-achievements'
Copy-Item -LiteralPath $template -Destination $project -Recurse

function Invoke-Git([string]$Directory, [string[]]$Arguments) {
  & git -C $Directory @Arguments
  if ($LASTEXITCODE -ne 0) { throw "git $($Arguments -join ' ') failed in $Directory" }
}
function Clone-Pinned([string]$Url, [string]$Directory, [string]$Commit) {
  & git clone --no-checkout $Url $Directory
  if ($LASTEXITCODE -ne 0) { throw "Could not clone $Url" }
  Invoke-Git $Directory @('checkout','--detach',$Commit)
  $actual = (& git -C $Directory rev-parse HEAD).Trim()
  if ($LASTEXITCODE -ne 0 -or $actual -ne $Commit) { throw "Commit pin mismatch for ${Url}: $actual" }
}

Clone-Pinned 'https://github.com/RetroPortingToolKit/snesrecomp.git' $framework $frameworkCommit
$recompNet = Join-Path $framework 'lib\recomp-net'
$rbengine = Join-Path $framework 'lib\retcomm-rbengine'
Clone-Pinned 'https://github.com/RetroPortingToolKit/recomp-net.git' $recompNet '7a4d330ecf995b881d167234da3c0b01675fd512'
Clone-Pinned 'https://github.com/RetroPortingToolKit/rbengine.git' $rbengine '2a03e73693acee0fb78076ea058642c931bef12e'
Invoke-Git $framework @('apply','--check','--binary',$frameworkPatch)
Invoke-Git $framework @('apply','--binary',$frameworkPatch)
New-Item -ItemType Directory -Force -Path (Split-Path -Parent $sdk) | Out-Null
Clone-Pinned 'https://github.com/elripalda/RecompAchievements.git' $sdk $achievementCommit

$pythonCommand = Get-Command python -ErrorAction SilentlyContinue
$pythonExe = if ($env:PYTHON -and (Test-Path -LiteralPath $env:PYTHON)) { $env:PYTHON } elseif ($pythonCommand -and $pythonCommand.Source -notmatch '\\WindowsApps\\') { $pythonCommand.Source } else { $null }
if (-not $pythonExe) {
  $pythonExe = Get-ChildItem (Join-Path $env:LOCALAPPDATA 'Programs\Python') -Filter python.exe -File -Recurse -ErrorAction SilentlyContinue |
    Where-Object { $_.FullName -notmatch '\\Launcher\\' } | Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
}
if (-not $pythonExe) { throw 'Python 3.11 or newer is required to regenerate the game code.' }
$env:RUSTUP_HOME = if ($env:RUSTUP_HOME) { $env:RUSTUP_HOME } else { Join-Path $work 'rustup' }
$env:CARGO_HOME = if ($env:CARGO_HOME) { $env:CARGO_HOME } else { Join-Path $work 'cargo' }
$env:TEMP = Join-Path $work 'temp'
$env:TMP = $env:TEMP
New-Item -ItemType Directory -Force -Path $env:RUSTUP_HOME,$env:CARGO_HOME,$env:TEMP | Out-Null
& $pythonExe (Join-Path $framework 'tools\regen_project.py') --project-root $project --rom $rom --cfg-roots --no-tests
if ($LASTEXITCODE -ne 0) { throw 'SNESRecomp ROM generation failed.' }
if (-not (Test-Path -LiteralPath (Join-Path $project 'src\gen'))) { throw 'SNESRecomp did not create local src/gen output.' }

$env:SNESRECOMP_ROOT = $framework
if ($Platform -eq 'Windows') {
  & cmake -S $project -B (Join-Path $work 'build-windows') -G 'Visual Studio 17 2022' -A x64 "-DSNESRECOMP_ROOT=$framework" -DCMAKE_CONFIGURATION_TYPES=Release -DSNESRECOMP_FRAME_IMPL=LLE -DSNESRECOMP_APU_TIME_IMPL=LLE -DSNESRECOMP_DSP_MIX_IMPL=LLE -DSNESRECOMP_CRC32_IMPL=BYTE
  if ($LASTEXITCODE -ne 0) { throw 'Windows CMake configure failed.' }
  & cmake --build (Join-Path $work 'build-windows') --config Release --target NHL98Recomp --parallel 1
  if ($LASTEXITCODE -ne 0) { throw 'Windows build failed.' }
  & cmake --build (Join-Path $work 'build-windows') --config Release --target nhl98_achievements_test --parallel 1
  if ($LASTEXITCODE -ne 0) { throw 'Achievement smoke-test build failed.' }
  & (Join-Path $work 'build-windows\Release\nhl98_achievements_test.exe')
  if ($LASTEXITCODE -ne 0) { throw 'Achievement smoke checks failed.' }
  Write-Host "Windows executable: $work\build-windows\Release\NHL98Recomp.exe"
} else {
  foreach ($name in @('ANDROID_SDK_ROOT')) {
    if (-not [Environment]::GetEnvironmentVariable($name)) { throw "$name must be set." }
  }
  $sdl = Join-Path $work 'SDL3'
  Clone-Pinned 'https://github.com/libsdl-org/SDL.git' $sdl $sdlCommit
  $env:SDL3_SOURCE_DIR = $sdl
  $env:GRADLE_USER_HOME = if ($env:GRADLE_USER_HOME) { $env:GRADLE_USER_HOME } else { Join-Path $work 'gradle-user' }
  New-Item -ItemType Directory -Force -Path $env:GRADLE_USER_HOME | Out-Null
  $gradle = if ($env:GRADLE_HOME) { Join-Path $env:GRADLE_HOME 'bin\gradle.bat' } else { (Get-Command gradle -ErrorAction Stop).Source }
  $task = if ($BuildDebug) { 'assembleDebug' } else { 'assembleRelease' }
  if (-not $BuildDebug) {
    foreach ($name in @('NHL98_KEYSTORE','NHL98_STORE_PASSWORD','NHL98_KEY_ALIAS','NHL98_KEY_PASSWORD')) {
      if (-not [Environment]::GetEnvironmentVariable($name)) { throw "$name is required for a signed Android release. Use -BuildDebug for local testing." }
    }
  }
  Push-Location (Join-Path $project 'android')
  try { & $gradle --no-daemon --stacktrace $task '-PbundleRom=false'; if ($LASTEXITCODE -ne 0) { throw "Gradle $task failed." } }
  finally { Pop-Location }
  $variant = if ($BuildDebug) { 'debug' } else { 'release' }
  $apk = Get-ChildItem (Join-Path $project 'android\app\build\outputs\apk') -Filter '*.apk' -Recurse | Where-Object { $_.Directory.Name -eq $variant } | Select-Object -First 1
  if (-not $apk) { throw 'Gradle finished without an APK.' }
  Write-Host "Android APK: $($apk.FullName)"
}

Write-Host "Build workspace: $work"
Write-Host 'The ROM and generated src/gen were used only inside this workspace; neither is copied into the Git checkout.'
