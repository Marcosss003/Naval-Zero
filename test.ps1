
$ErrorActionPreference = "Stop"

Set-Location $PSScriptRoot

Clear-Host

Write-Host "=========================================="
Write-Host "       NAVAL ZERO - AUTOMATED TESTS"
Write-Host "             MAGASA INTERACTIVE"
Write-Host "=========================================="
Write-Host ""

$script:totalPruebas = 0
$script:totalModulos = 0

function EjecutarPruebas
{
    param(
        [string]$Modulo,
        [string[]]$Archivos,
        [string]$Ejecutable,
        [int]$Cantidad
    )

    Write-Host ""
    Write-Host "------------------------------------------"
    Write-Host "MODULO: $Modulo"
    Write-Host "------------------------------------------"

    gcc -Wall -Wextra -Wpedantic -std=c17 @Archivos -o $Ejecutable

    if ($LASTEXITCODE -ne 0)
    {
        Write-Host "[ERROR] Fallo de compilacion en $Modulo." -ForegroundColor Red
        exit 1
    }

    & ".\$Ejecutable"

    if ($LASTEXITCODE -ne 0)
    {
        Write-Host "[ERROR] Fallo en las pruebas de $Modulo." -ForegroundColor Red
        exit 1
    }

    $script:totalPruebas += $Cantidad
    $script:totalModulos++

    Write-Host ""
    Write-Host "[OK] ${Modulo}: $Cantidad pruebas superadas." -ForegroundColor Green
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
    -Cantidad 20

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

EjecutarPruebas `
    -Modulo "Inteligencia Artificial" `
    -Archivos @(
        "tests/test_ia.c",
        "ia.c",
        "combate.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_ia.exe" `
    -Cantidad 25

Write-Host ""
Write-Host "=========================================="
Write-Host "           RESULTADO FINAL"
Write-Host "=========================================="
Write-Host ""
Write-Host "Modulos superados: $script:totalModulos/6" -ForegroundColor Green
Write-Host "Pruebas superadas: $script:totalPruebas/86" -ForegroundColor Green
Write-Host "Combates de IA simulados: 300" -ForegroundColor Green
Write-Host ""
Write-Host "TODAS LAS PRUEBAS SUPERADAS." -ForegroundColor Green
Write-Host "=========================================="

exit 0
