
$ErrorActionPreference = "Stop"

Set-Location $PSScriptRoot

Clear-Host

Write-Host "==================================" -ForegroundColor Cyan
Write-Host "      NAVAL ZERO - TESTS"
Write-Host "       Magasa Interactive"
Write-Host "==================================" -ForegroundColor Cyan

$script:totalPruebas = 0

function EjecutarPruebas
{
    param(
        [string]$Modulo,
        [string[]]$Archivos,
        [string]$Ejecutable,
        [int]$Cantidad
    )

    Write-Host ""
    Write-Host "==================================" -ForegroundColor Cyan
    Write-Host "Modulo: $Modulo"
    Write-Host "==================================" -ForegroundColor Cyan

    Write-Host "Compilando pruebas..." -ForegroundColor Yellow

    gcc -Wall -Wextra -Wpedantic -std=c17 `
        @Archivos -o $Ejecutable

    if ($LASTEXITCODE -ne 0)
    {
        Write-Host "[ERROR] Error de compilacion." -ForegroundColor Red
        exit 1
    }

    Write-Host "Ejecutando pruebas..." -ForegroundColor Yellow

    & ".\$Ejecutable"

    if ($LASTEXITCODE -ne 0)
    {
        Write-Host "[ERROR] Pruebas fallidas." -ForegroundColor Red
        exit 1
    }

    $script:totalPruebas += $Cantidad

    Write-Host ""
    Write-Host "[OK] ${Modulo}: $Cantidad pruebas superadas." `
        -ForegroundColor Green
}

EjecutarPruebas `
    -Modulo "Barco" `
    -Archivos @(
        "tests/test_barco.c",
        "barco.c"
    ) `
    -Ejecutable "test_barco.exe" `
    -Cantidad 5

EjecutarPruebas `
    -Modulo "Tablero" `
    -Archivos @(
        "tests/test_tablero.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_tablero.exe" `
    -Cantidad 9

EjecutarPruebas `
    -Modulo "Colocacion" `
    -Archivos @(
        "tests/test_colocacion.c",
        "colocacion.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_colocacion.exe" `
    -Cantidad 16

EjecutarPruebas `
    -Modulo "Combate" `
    -Archivos @(
        "tests/test_combate.c",
        "combate.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_combate.exe" `
    -Cantidad 11

EjecutarPruebas `
    -Modulo "Partida" `
    -Archivos @(
        "tests/test_partida.c",
        "partida.c",
        "combate.c",
        "colocacion.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_partida.exe" `
    -Cantidad 11

Write-Host ""
Write-Host "==================================" -ForegroundColor Cyan
Write-Host "          TEST SUMMARY"
Write-Host "==================================" -ForegroundColor Cyan

Write-Host "Modulos verificados: 5/5"
Write-Host "Pruebas superadas: $totalPruebas/52"
Write-Host ""
Write-Host "TODAS LAS PRUEBAS SUPERADAS." -ForegroundColor Green

exit 0
