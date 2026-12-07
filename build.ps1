
$ErrorActionPreference = "Stop"

Set-Location $PSScriptRoot

Clear-Host

Write-Host "==================================" -ForegroundColor Cyan
Write-Host "      NAVAL ZERO - BUILD"
Write-Host "       Magasa Interactive"
Write-Host "==================================" -ForegroundColor Cyan

Write-Host ""
Write-Host "Compilando NAVAL ZERO..." -ForegroundColor Yellow

gcc -Wall -Wextra -Wpedantic -std=c17 `
    main.c `
    menu.c `
    barco.c `
    tablero.c `
    colocacion.c `
    combate.c `
    partida.c `
    -o NavalZero.exe

if ($LASTEXITCODE -ne 0)
{
    Write-Host ""
    Write-Host "[ERROR] Error de compilacion." -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "[OK] Compilacion completada." -ForegroundColor Green
Write-Host "[OK] NavalZero.exe generado." -ForegroundColor Green

Write-Host ""
Write-Host "Ejecuta .\NavalZero.exe para jugar."

exit 0
