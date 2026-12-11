
$ErrorActionPreference = "Stop"

Write-Host "=== Building FourSeasons ===" -ForegroundColor Cyan

cmake -S . -B build

if ($LASTEXITCODE -ne 0) { exit 1 }

cmake --build build --config Debug --parallel

if ($LASTEXITCODE -ne 0) { exit 1 }

Write-Host "=== Running FourSeasons ===" -ForegroundColor Green

.\build\Debug\FourSeasons.exe
