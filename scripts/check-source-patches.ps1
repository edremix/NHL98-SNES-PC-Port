param(
  [Parameter(Mandatory=$true)][string]$WindowsArchive,
  [Parameter(Mandatory=$true)][string]$AndroidArchive,
  [string]$WorkRoot = (Join-Path $env:TEMP 'nhl98-source-patch-check')
)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$inputs = @(
  @{ Archive=$WindowsArchive; Hash='CEB362D925374CD9E38FFF91D30D9B36827881F42E74017FFE0DBDB161DDED57'; Patch='windows-1.1.0-to-1.3.2.patch'; Name='windows' },
  @{ Archive=$AndroidArchive; Hash='EB8A2964D1AB08F9CBF8B654EF9036B55150F88F69493CBC5773B8C891BB92C4'; Patch='android-1.1.0-to-1.3.0.patch'; Name='android' }
)
New-Item -ItemType Directory -Force -Path $WorkRoot | Out-Null
foreach($item in $inputs){
  $archive = (Resolve-Path -LiteralPath $item.Archive).Path
  $actual = (Get-FileHash -LiteralPath $archive -Algorithm SHA256).Hash
  if($actual -ne $item.Hash){ throw "$($item.Name): Basearchive SHA-256 stimmt nicht: $actual" }
  $stage = Join-Path $WorkRoot $item.Name
  if(Test-Path -LiteralPath $stage){ Remove-Item -LiteralPath $stage -Recurse -Force }
  New-Item -ItemType Directory -Path $stage | Out-Null
  Expand-Archive -LiteralPath $archive -DestinationPath $stage -Force
  $source = Get-ChildItem -LiteralPath $stage -Directory | Select-Object -First 1
  if(-not $source){ throw "$($item.Name): Archiv enthält kein Quellverzeichnis." }
  if(Test-Path (Join-Path $source.FullName 'rom.cfg')){ throw "$($item.Name): Basearchive enthält eine lokale ROM-Konfiguration." }
  $patch = Join-Path $repo "integration\source-patches\$($item.Patch)"
  & git -C $source.FullName apply --check --ignore-space-change $patch
  if($LASTEXITCODE -ne 0){ throw "$($item.Name): Patch-Prüfung fehlgeschlagen." }
  & git -C $source.FullName apply --ignore-space-change $patch
  if($LASTEXITCODE -ne 0){ throw "$($item.Name): Patch-Anwendung fehlgeschlagen." }
  if(-not (Test-Path (Join-Path $source.FullName 'src\gen\program_manifest.json'))){ throw "$($item.Name): generierter Spielcode fehlt." }
  Write-Host "$($item.Name): SHA-256 und Patch OK ($($item.Patch))"
}