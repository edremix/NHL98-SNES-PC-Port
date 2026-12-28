param(
  [Parameter(Mandatory=$true)][string]$BaseArchive,
  [Parameter(Mandatory=$true)][string]$WorkRoot,
  [switch]$BuildDebug,
  [switch]$Clean
)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$expected = 'EB8A2964D1AB08F9CBF8B654EF9036B55150F88F69493CBC5773B8C891BB92C4'
$archive = (Resolve-Path -LiteralPath $BaseArchive).Path
if((Get-FileHash $archive -Algorithm SHA256).Hash -ne $expected){ throw 'Android source archive SHA-256 does not match the pinned 1.1.0 archive.' }
foreach($name in @('ANDROID_SDK_ROOT','SDL3_SOURCE_DIR')){ if(-not [Environment]::GetEnvironmentVariable($name)){ throw "$name must point to the installed Android SDK / SDL3 source." } }
$env:SDL3_SOURCE_DIR = (Resolve-Path -LiteralPath $env:SDL3_SOURCE_DIR).Path -replace '\\','/'
$work = [IO.Path]::GetFullPath($WorkRoot)
if($Clean -and (Test-Path -LiteralPath $work)){ Remove-Item -LiteralPath $work -Recurse -Force }
New-Item -ItemType Directory -Force -Path $work | Out-Null
if(-not $env:ANDROID_USER_HOME){ $env:ANDROID_USER_HOME = Join-Path $work '.android-user' }
New-Item -ItemType Directory -Force -Path $env:ANDROID_USER_HOME | Out-Null
Expand-Archive -LiteralPath $archive -DestinationPath $work -Force
$source = Get-ChildItem -LiteralPath $work -Directory | Where-Object { (Test-Path (Join-Path $_.FullName 'CMakeLists.txt')) -and (Test-Path (Join-Path $_.FullName 'android\app\build.gradle')) } | Select-Object -First 1
if(-not $source){ throw 'Android source root was not found after extraction.' }
$patch = Join-Path $repo 'integration\source-patches\android-1.1.0-to-1.3.0.patch'
& git -C $source.FullName apply --check --ignore-space-change $patch
if($LASTEXITCODE){ throw 'Android cumulative patch does not apply.' }
& git -C $source.FullName apply --ignore-space-change $patch
if($LASTEXITCODE){ throw 'Android cumulative patch application failed.' }
$sdk = Join-Path $source.FullName 'third_party\recomp-achievements'
if(-not (Test-Path (Join-Path $sdk 'sdk\CMakeLists.txt'))){
  git clone --no-checkout https://github.com/elripalda/RecompAchievements.git $sdk
  if($LASTEXITCODE){ throw 'Could not clone RecompAchievements SDK.' }
  & git -C $sdk checkout --detach 3b95f14d195a56e24cc12608d52b408398bd561a
  if($LASTEXITCODE){ throw 'Could not checkout the pinned RecompAchievements SDK commit.' }
}
$android = Join-Path $source.FullName 'android'
$wrapper = Join-Path $android 'gradlew.bat'
$gradle = if(Test-Path -LiteralPath $wrapper){ $wrapper } elseif($env:GRADLE_HOME){ Join-Path $env:GRADLE_HOME 'bin\gradle.bat' } else { (Get-Command gradle -ErrorAction Stop).Source }
$task = if($BuildDebug){ 'assembleDebug' } else { 'assembleRelease' }
if(-not $BuildDebug){
  foreach($name in @('NHL98_KEYSTORE','NHL98_STORE_PASSWORD','NHL98_KEY_ALIAS','NHL98_KEY_PASSWORD')){ if(-not [Environment]::GetEnvironmentVariable($name)){ throw "$name is required for the private release signing config." } }
}
Push-Location $android
try {
  & $gradle --no-daemon --stacktrace $task '-PbundleRom=false'
  if($LASTEXITCODE){ exit $LASTEXITCODE }
} finally { Pop-Location }
$variant = if($BuildDebug){ 'debug' } else { 'release' }
$apk = Get-ChildItem -LiteralPath (Join-Path $android 'app\build\outputs\apk') -Filter '*.apk' -Recurse | Where-Object { $_.Directory.Name -eq $variant } | Select-Object -First 1
if(-not $apk){ throw "Gradle completed but no $task APK was found." }
if(-not $BuildDebug){
  $apksigner = Join-Path $env:ANDROID_SDK_ROOT 'build-tools\34.0.0\apksigner.bat'
  if(Test-Path -LiteralPath $apksigner){ & $apksigner verify --verbose $apk.FullName; if($LASTEXITCODE){ throw 'APK signature verification failed.' } }
}
$dump = Join-Path $env:ANDROID_SDK_ROOT 'cmdline-tools\latest\bin\apkanalyzer.bat'
if(Test-Path -LiteralPath $dump){
  $appId = & $dump manifest application-id $apk.FullName
  $version = & $dump manifest version-name $apk.FullName
  if($appId -ne 'io.edremix.nhl98' -or $version -ne '1.3.0'){ throw "APK identity mismatch: $appId / $version" }
} else {
  $aapt = Join-Path $env:ANDROID_SDK_ROOT 'build-tools\34.0.0\aapt.exe'
  if(Test-Path -LiteralPath $aapt){
    $manifest = (& $aapt dump badging $apk.FullName) -join "`n"
    if($manifest -notmatch "package: name='io\.edremix\.nhl98' versionCode='9' versionName='1\.3\.0'"){ throw 'APK package id/versionCode/versionName mismatch.' }
  }
}
Write-Host "Android 1.3.0 ROM-free APK built: $($apk.FullName)"