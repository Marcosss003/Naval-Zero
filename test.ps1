$ErrorActionPreference = "Stop"

Set-Location $PSScriptRoot

Clear-Host

$script:ModulosSuperados = 0
$script:PruebasSuperadas = 0

$TotalModulos = 18
$TotalPruebas = 304

$BibliotecasGraficas = @(
    "-lraylib",
    "-lopengl32",
    "-lgdi32",
    "-lwinmm",
    "-lm"
)

$MotorPartida = @(
    "partida.c",
    "ia.c",
    "combate.c",
    "colocacion.c",
    "tablero.c",
    "barco.c"
)

$ModulosColocacionGrafica = @(
    "acciones_colocacion.c",
    "colocacion_grafica.c",
    "control_colocacion.c",
    "barco_grafico.c",
    "tablero_grafico.c",
    "ui.c"
)

$ModulosAccionesCombate = @(
    "acciones_combate.c",
    "control_combate_grafico.c"
)

function EjecutarPruebas
{
    param(
        [string]$Modulo,
        [string[]]$Archivos,
        [string]$Ejecutable,
        [int]$Cantidad,
        [string[]]$Bibliotecas = @()
    )

    Write-Host ""
    Write-Host "====================================" -ForegroundColor Cyan
    Write-Host "MODULO: $Modulo" -ForegroundColor Cyan
    Write-Host "====================================" -ForegroundColor Cyan

    Write-Host "Compilando..."

    & gcc -Wall -Wextra -Wpedantic -std=c17 `
        @Archivos -o $Ejecutable @Bibliotecas

    if ($LASTEXITCODE -ne 0)
    {
        throw "Error de compilacion en $Modulo"
    }

    Write-Host "Ejecutando pruebas..."

    & ".\$Ejecutable"

    if ($LASTEXITCODE -ne 0)
    {
        throw "Error durante las pruebas de $Modulo"
    }

    $script:ModulosSuperados++
    $script:PruebasSuperadas += $Cantidad

    Write-Host "[OK] Modulo superado: $Modulo" -ForegroundColor Green
}

Write-Host "====================================" -ForegroundColor Cyan
Write-Host "          NAVAL ZERO" -ForegroundColor Cyan
Write-Host "       AUTOMATED TEST SUITE" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan
Write-Host "Version: 0.4.0 - Graphics Update"

# 1. Barco

EjecutarPruebas `
    -Modulo "Barco" `
    -Archivos @(
        "tests/test_barco.c",
        "barco.c"
    ) `
    -Ejecutable "test_barco.exe" `
    -Cantidad 5

# 2. Tablero

EjecutarPruebas `
    -Modulo "Tablero" `
    -Archivos @(
        "tests/test_tablero.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_tablero.exe" `
    -Cantidad 9

# 3. Colocacion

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

# 4. Combate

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

# 5. Partida

EjecutarPruebas `
    -Modulo "Partida" `
    -Archivos (@("tests/test_partida.c") + $MotorPartida) `
    -Ejecutable "test_partida.exe" `
    -Cantidad 11

# 6. Inteligencia artificial

EjecutarPruebas `
    -Modulo "Inteligencia artificial" `
    -Archivos @(
        "tests/test_ia.c",
        "ia.c",
        "combate.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_ia.exe" `
    -Cantidad 25

# 7. Integracion IA

EjecutarPruebas `
    -Modulo "Integracion IA" `
    -Archivos (@("tests/test_integracion_ia.c") + $MotorPartida) `
    -Ejecutable "test_integracion_ia.exe" `
    -Cantidad 14

# 8. Gestor de escenas

EjecutarPruebas `
    -Modulo "Gestor de escenas" `
    -Archivos @(
        "tests/test_escenas.c",
        "escenas.c"
    ) `
    -Ejecutable "test_escenas.exe" `
    -Cantidad 15

# 9. Coordenadas graficas

EjecutarPruebas `
    -Modulo "Coordenadas graficas" `
    -Archivos @(
        "tests/test_coordenadas_graficas.c",
        "tablero_grafico.c",
        "ui.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_coordenadas_graficas.exe" `
    -Cantidad 20 `
    -Bibliotecas $BibliotecasGraficas

# 10. Controlador de colocacion

EjecutarPruebas `
    -Modulo "Controlador de colocacion" `
    -Archivos @(
        "tests/test_control_colocacion.c",
        "control_colocacion.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_control_colocacion.exe" `
    -Cantidad 20

# 11. Acciones de colocacion

EjecutarPruebas `
    -Modulo "Acciones de colocacion" `
    -Archivos (
        @("tests/test_acciones_colocacion.c") +
        $ModulosColocacionGrafica +
        @("tablero.c", "barco.c")
    ) `
    -Ejecutable "test_acciones_colocacion.exe" `
    -Cantidad 15 `
    -Bibliotecas $BibliotecasGraficas

# 12. Preparacion grafica

EjecutarPruebas `
    -Modulo "Preparacion grafica" `
    -Archivos (
        @(
            "tests/test_preparacion_grafica.c",
            "preparacion_grafica.c",
            "privacidad_grafica.c"
        ) +
        $ModulosColocacionGrafica +
        $MotorPartida
    ) `
    -Ejecutable "test_preparacion_grafica.exe" `
    -Cantidad 25 `
    -Bibliotecas $BibliotecasGraficas

# 13. Disparos graficos

EjecutarPruebas `
    -Modulo "Disparos graficos" `
    -Archivos @(
        "tests/test_disparo_grafico.c",
        "disparo_grafico.c",
        "tablero_grafico.c",
        "ui.c",
        "combate.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_disparo_grafico.exe" `
    -Cantidad 20 `
    -Bibliotecas $BibliotecasGraficas

# 14. Acciones de combate

EjecutarPruebas `
    -Modulo "Acciones de combate" `
    -Archivos (
        @("tests/test_acciones_combate.c") +
        $ModulosAccionesCombate +
        $MotorPartida
    ) `
    -Ejecutable "test_acciones_combate.exe" `
    -Cantidad 14

# 15. Privacidad de combate

EjecutarPruebas `
    -Modulo "Privacidad de combate" `
    -Archivos (
        @("tests/test_privacidad_combate.c") +
        $ModulosAccionesCombate +
        $MotorPartida
    ) `
    -Ejecutable "test_privacidad_combate.exe" `
    -Cantidad 15

# 16. Victoria grafica

EjecutarPruebas `
    -Modulo "Victoria grafica" `
    -Archivos (
        @(
            "tests/test_victoria_grafica.c",
            "victoria_grafica.c"
        ) +
        $ModulosAccionesCombate +
        $MotorPartida
    ) `
    -Ejecutable "test_victoria_grafica.exe" `
    -Cantidad 20

# 17. Seleccion de objetivos

EjecutarPruebas `
    -Modulo "Seleccion de objetivos" `
    -Archivos (
        @(
            "tests/test_objetivo_grafico.c",
            "objetivo_grafico.c",
            "control_combate_grafico.c",
            "tablero_grafico.c",
            "ui.c"
        ) +
        $MotorPartida
    ) `
    -Ejecutable "test_objetivo_grafico.exe" `
    -Cantidad 20 `
    -Bibliotecas $BibliotecasGraficas

# 18. Resultados graficos

EjecutarPruebas `
    -Modulo "Resultados graficos" `
    -Archivos @(
        "tests/test_resultado_grafico.c",
        "resultado_grafico.c",
        "tablero_grafico.c",
        "ui.c",
        "tablero.c",
        "barco.c"
    ) `
    -Ejecutable "test_resultado_grafico.exe" `
    -Cantidad 20 `
    -Bibliotecas $BibliotecasGraficas

# Resumen final

Write-Host ""
Write-Host "====================================" -ForegroundColor Cyan
Write-Host "          RESUMEN FINAL" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan

Write-Host "Version: 0.4.0"

Write-Host "Modulos superados: $ModulosSuperados/$TotalModulos"
Write-Host "Pruebas superadas: $PruebasSuperadas/$TotalPruebas"

if (
    $ModulosSuperados -ne $TotalModulos -or
    $PruebasSuperadas -ne $TotalPruebas
)
{
    throw "El resultado no coincide con las pruebas previstas."
}

Write-Host ""
Write-Host "SIMULACIONES Y VALIDACIONES" -ForegroundColor Cyan

Write-Host "Combates de IA simulados: 300"
Write-Host "Flotas validadas por el controlador: 1000"
Write-Host "Regeneraciones mediante acciones: 1000"
Write-Host "Flotas simuladas para disparos graficos: 1000"
Write-Host "Disparos graficos simulados: 144000"
Write-Host "Turnos consecutivos de privacidad PvP: 100"
Write-Host "Victorias adicionales simuladas: 100"
Write-Host "Casillas verificadas como objetivos: 144"

Write-Host ""
Write-Host "[OK] TODAS LAS PRUEBAS SUPERADAS." -ForegroundColor Green

Write-Host "====================================" -ForegroundColor Cyan
Write-Host "         MAGASA INTERACTIVE" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan