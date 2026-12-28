param([Parameter(Mandatory=$true)][string]$Rom,[string]$Executable=(Join-Path $PSScriptRoot '../build/NHL98Recomp.exe'))
$ErrorActionPreference='Stop'
$romFile=(Resolve-Path -LiteralPath $Rom).Path
$exeFile=(Resolve-Path -LiteralPath $Executable).Path
$qa=Join-Path $PSScriptRoot ('../qa/'+[Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force $qa | Out-Null
$qa=(Resolve-Path -LiteralPath $qa).Path
$settings=@{SDL_VIDEODRIVER='dummy';SDL_AUDIODRIVER='dummy';SNESRECOMP_DUMP_DIR=$qa;SNESRECOMP_RUN_FRAMES='18000';NHL98_DIAGNOSTICS='1'}
$previous=@{}
foreach($key in $settings.Keys){$previous[$key]=[Environment]::GetEnvironmentVariable($key,'Process');[Environment]::SetEnvironmentVariable($key,$settings[$key],'Process')}
Push-Location $qa
try {
 & $exeFile --no-launcher --rom $romFile --config (Join-Path $PSScriptRoot 'test-config.ini') --script (Join-Path $PSScriptRoot 'qualification.txt') *> (Join-Path $qa 'run.log')
 if($LASTEXITCODE -ne 0){throw "Testprozess fehlgeschlagen: $LASTEXITCODE. Siehe $qa"}
 Write-Host "Lauf beendet. Bilder und Log visuell pruefen: $qa"
} finally {
 Pop-Location
 foreach($key in $settings.Keys){[Environment]::SetEnvironmentVariable($key,$previous[$key],'Process')}
}
