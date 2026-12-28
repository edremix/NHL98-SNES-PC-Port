param([Parameter(Mandatory=$true)][string]$ToolsRoot)
$ErrorActionPreference='Stop'
$sourceRoot=Split-Path -Parent $PSScriptRoot
$tools=(Resolve-Path -LiteralPath $ToolsRoot).Path
$cc=Join-Path $tools 'toolchains/llvm-mingw-20261104-ucrt-x86_64/bin/x86_64-w64-mingw32-clang.exe'
$testBuild=Join-Path $sourceRoot 'build-tests'
New-Item -ItemType Directory -Force $testBuild | Out-Null
$runner=Join-Path $sourceRoot 'snesrecomp/runner/src'
$exe=Join-Path $testBuild 'endx-test.exe'
& $cc -std=c11 -O2 -ffunction-sections -fdata-sections -DSNESRECOMP_TRACE=0 "-I$runner" "-I$runner/snes" "$PSScriptRoot/endx-test.c" "$runner/snes/dsp.c" "$runner/snes/dsp_shadow.c" "$runner/snes/audio_shadow.c" "$runner/audio_trace.c" '-Wl,--gc-sections' -lm -static -o $exe
if($LASTEXITCODE -ne 0){exit $LASTEXITCODE}
& $exe
exit $LASTEXITCODE
