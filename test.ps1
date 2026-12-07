$ErrorActionPreference = "Stop"

Set-Location $PSScriptRoot

Clear-Host

Write-Host "=========================================="
Write-Host "          NAVAL ZERO - TESTING"
Write-Host "           MAGASA INTERACTIVE"
Write-Host "=========================================="
Write-Host ""

Write-Host "Version: 0.4.0"
Write-Host "Graphics Update"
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
    Write-Host "=========================================="
    Write-Host " MODULO: $Modulo" -ForegroundColor Cyan
    Write-Host "=========================================="
    Write-Host ""

    Write-Host "Compilando pruebas..."

    gcc -Wall -Wextra -Wpedantic -std=c17 `
        @Archivos `
        -o $Ejecutable

    if ($LASTEXITCODE -ne 0)
    {
        Write-Host "[ERROR] Fallo de compilacion en $Modulo." `
            -ForegroundColor Red

        exit 1
    }

    Write-Host "Ejecutando pruebas..."
    Write-Host ""

    & ".\$Ejecutable"

    if ($LASTEXITCODE -ne 0)
    {
        Write-Host "[ERROR] Pruebas fallidas en $Modulo." `
            -ForegroundColor Red

        exit 1
    }

    $script:totalPruebas += $Cantidad
    $script:totalModulos++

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
    -Cantidad 20

EjecutarPruebas `
    -Modulo "Partida" `
    -Archivos @(
        "tests/test_partida.c",
        "partida.c",
        "ia.c",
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

EjecutarPruebas `
    -Modulo "Integracion IA" `
    -Archivos @(
        "tests/test_integracion_ia.c",
        "partida.c",
        "ia.c",
        "combate.c",
        "colocacion.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_integracion_ia.exe" `
    -Cantidad 14

EjecutarPruebas `
    -Modulo "Escenas" `
    -Archivos @(
        "tests/test_escenas.c",
        "escenas.c"
    ) `
    -Ejecutable "test_escenas.exe" `
    -Cantidad 15

Write-Host ""
Write-Host "=========================================="
Write-Host "          RESULTADOS FINALES"
Write-Host "=========================================="
Write-Host ""

Write-Host "Version: 0.4.0"
Write-Host "Modulos de pruebas: $script:totalModulos/8"
Write-Host "Pruebas superadas: $script:totalPruebas/115"
Write-Host "Combates de IA simulados: 300"

Write-Host ""
Write-Host "[OK] TODAS LAS PRUEBAS SUPERADAS." `
    -ForegroundColor Green

Write-Host ""
Write-Host "=========================================="

exit 0