
$ErrorActionPreference = "Stop"

Set-Location $PSScriptRoot

Clear-Host

Write-Host "=========================================="
Write-Host "          NAVAL ZERO - BUILD"
Write-Host "           MAGASA INTERACTIVE"
Write-Host "=========================================="
Write-Host ""

Write-Host "Version: 0.3.0"
Write-Host "Artificial Intelligence Update"
Write-Host ""

Write-Host "Compilando NAVAL ZERO..." -ForegroundColor Cyan
Write-Host ""

gcc -Wall -Wextra -Wpedantic -std=c17 `
    main.c `
    menu.c `
    barco.c `
    tablero.c `
    colocacion.c `
    combate.c `
    partida.c `
    ia.c `
    -o NavalZero.exe

if ($LASTEXITCODE -ne 0)
{
    Write-Host ""
    Write-Host "[ERROR] La compilacion ha fallado." -ForegroundColor Red

    exit 1
}

Write-Host ""
Write-Host "=========================================="
Write-Host "       COMPILACION COMPLETADA" -ForegroundColor Green
Write-Host "=========================================="
Write-Host ""
Write-Host "Ejecutable: NavalZero.exe"
Write-Host "Version: 0.3.0"
Write-Host ""
Write-Host "[OK] NAVAL ZERO compilado correctamente." -ForegroundColor Green
Write-Host ""

exit 0
