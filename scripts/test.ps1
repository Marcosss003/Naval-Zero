
# NAVAL_ZERO_INCLUDE_WRAPPER

Set-Location (Split-Path $PSScriptRoot -Parent)

New-Item -ItemType Directory `
    -Force -Path "build/tests" | Out-Null

function gcc {
    & gcc.exe -Iinclude @args
}

$ErrorActionPreference = "Stop"

Set-Location (Split-Path $PSScriptRoot -Parent)

Clear-Host

$script:ModulosSuperados = 0
$script:PruebasSuperadas = 0

$TotalModulos = 23
$TotalPruebas = 407

$CronometroTotal = [System.Diagnostics.Stopwatch]::StartNew()

$BibliotecasGraficas = @(
    "-lraylib",
    "-lopengl32",
    "-lgdi32",
    "-lwinmm",
    "-lm"
)

$MotorPartida = @(
    "src/core/partida.c",
    "src/ai/ia.c",
    "src/core/combate.c",
    "src/core/colocacion.c",
    "src/core/tablero.c",
    "src/core/barco.c"
)

$ModulosColocacionGrafica = @(
    "src/graphics/acciones_colocacion.c",
    "src/graphics/colocacion_grafica.c",
    "src/graphics/control_colocacion.c",
    "src/graphics/barco_grafico.c",
    "src/graphics/tablero_grafico.c",
    "src/ui/ui.c"
)

$ModulosAccionesCombate = @(
    "src/graphics/acciones_combate.c",
    "src/graphics/control_combate_grafico.c"
)

$ModulosIAGrafica = @(
    "src/ai/ia_grafica.c",
    "src/graphics/control_combate_grafico.c"
)

$ModulosFinalPvE = @(
    "src/graphics/victoria_grafica.c",
    "src/ai/ia_grafica.c",
    "src/graphics/control_combate_grafico.c"
)

function EjecutarPruebas
{
    param(
        [string]$Modulo,
        [string[]]$Archivos,
        [string]$Ejecutable,
        [int]$Cantidad,
        [string[]]$Bibliotecas = @(),
        [switch]$Optimizar
    )

    Write-Host ""
    Write-Host "====================================" -ForegroundColor Cyan
    Write-Host "MODULO: $Modulo" -ForegroundColor Cyan
    Write-Host "====================================" -ForegroundColor Cyan

    # Comprobar la existencia de los archivos fuente

    foreach ($Archivo in $Archivos)
    {
        if (-not (Test-Path -LiteralPath $Archivo -PathType Leaf))
        {
            throw "Archivo no encontrado en ${Modulo}: $Archivo"
        }
    }

    # Configurar las opciones de compilacion

    $Opciones = @(
        "-Wall",
        "-Wextra",
        "-Wpedantic",
        "-std=c17"
    )

    if ($Optimizar)
    {
        $Opciones += "-O2"
    }

    # Compilar el modulo

    Write-Host "Compilando..."

    & gcc @Opciones @Archivos -o $Ejecutable @Bibliotecas

    if ($LASTEXITCODE -ne 0)
    {
        throw "Error de compilacion en $Modulo"
    }

    # Medir el tiempo de ejecucion

    Write-Host "Ejecutando pruebas..."

    $CronometroModulo = [System.Diagnostics.Stopwatch]::StartNew()

    & ".\$Ejecutable"

    $CodigoSalida = $LASTEXITCODE

    $CronometroModulo.Stop()

    if ($CodigoSalida -ne 0)
    {
        throw "Error durante las pruebas de $Modulo"
    }

    # Registrar las pruebas superadas

    $script:ModulosSuperados++
    $script:PruebasSuperadas += $Cantidad

    $TiempoModulo = "{0:F3}" -f $CronometroModulo.Elapsed.TotalSeconds

    Write-Host ""
    Write-Host "[OK] Modulo superado: $Modulo" -ForegroundColor Green
    Write-Host "Grupos de pruebas: $Cantidad/$Cantidad"
    Write-Host "Tiempo de ejecucion: $TiempoModulo segundos"
    Write-Host "Progreso: $ModulosSuperados/$TotalModulos modulos"
}

Write-Host "====================================" -ForegroundColor Cyan
Write-Host "          NAVAL ZERO" -ForegroundColor Cyan
Write-Host "       AUTOMATED TEST SUITE" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan

Write-Host "Version: 0.4.0 - Graphics Update"
Write-Host "Modulos previstos: $TotalModulos"
Write-Host "Grupos de pruebas previstos: $TotalPruebas"

# 1. Barco

EjecutarPruebas `
    -Modulo "Barco" `
    -Archivos @(
        "tests/test_barco.c",
        "src/core/barco.c"
    ) `
    -Ejecutable "test_barco.exe" `
    -Cantidad 5

# 2. Tablero

EjecutarPruebas `
    -Modulo "Tablero" `
    -Archivos @(
        "tests/test_tablero.c",
        "src/core/tablero.c",
        "src/core/barco.c"
    ) `
    -Ejecutable "test_tablero.exe" `
    -Cantidad 9

# 3. Colocacion

EjecutarPruebas `
    -Modulo "Colocacion" `
    -Archivos @(
        "tests/test_colocacion.c",
        "src/core/colocacion.c",
        "src/core/tablero.c",
        "src/core/barco.c"
    ) `
    -Ejecutable "test_colocacion.exe" `
    -Cantidad 16

# 4. Combate

EjecutarPruebas `
    -Modulo "Combate" `
    -Archivos @(
        "tests/test_combate.c",
        "src/core/combate.c",
        "src/core/tablero.c",
        "src/core/barco.c"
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
        "src/ai/ia.c",
        "src/core/combate.c",
        "src/core/tablero.c",
        "src/core/barco.c"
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
        "src/graphics/escenas.c"
    ) `
    -Ejecutable "test_escenas.exe" `
    -Cantidad 15

# 9. Coordenadas graficas

EjecutarPruebas `
    -Modulo "Coordenadas graficas" `
    -Archivos @(
        "tests/test_coordenadas_graficas.c",
        "src/graphics/tablero_grafico.c",
        "src/ui/ui.c",
        "src/core/tablero.c",
        "src/core/barco.c"
    ) `
    -Ejecutable "test_coordenadas_graficas.exe" `
    -Cantidad 20 `
    -Bibliotecas $BibliotecasGraficas

# 10. Controlador de colocacion

EjecutarPruebas `
    -Modulo "Controlador de colocacion" `
    -Archivos @(
        "tests/test_control_colocacion.c",
        "src/graphics/control_colocacion.c",
        "src/core/tablero.c",
        "src/core/barco.c"
    ) `
    -Ejecutable "test_control_colocacion.exe" `
    -Cantidad 20

# 11. Acciones de colocacion

EjecutarPruebas `
    -Modulo "Acciones de colocacion" `
    -Archivos (
        @("tests/test_acciones_colocacion.c") +
        $ModulosColocacionGrafica +
        @("src/core/tablero.c", "src/core/barco.c")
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
            "src/graphics/preparacion_grafica.c",
            "src/ui/privacidad_grafica.c"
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
        "src/graphics/disparo_grafico.c",
        "src/graphics/tablero_grafico.c",
        "src/ui/ui.c",
        "src/core/combate.c",
        "src/core/tablero.c",
        "src/core/barco.c"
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
            "src/graphics/victoria_grafica.c"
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
            "src/graphics/objetivo_grafico.c",
            "src/graphics/control_combate_grafico.c",
            "src/graphics/tablero_grafico.c",
            "src/ui/ui.c"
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
        "src/graphics/resultado_grafico.c",
        "src/graphics/tablero_grafico.c",
        "src/ui/ui.c",
        "src/core/tablero.c",
        "src/core/barco.c"
    ) `
    -Ejecutable "test_resultado_grafico.exe" `
    -Cantidad 20 `
    -Bibliotecas $BibliotecasGraficas

# 19. Controlador grafico de IA

EjecutarPruebas `
    -Modulo "Controlador grafico de IA" `
    -Archivos (
        @(
            "tests/test_control_ia_grafica.c",
            "src/graphics/control_combate_grafico.c"
        ) +
        $MotorPartida
    ) `
    -Ejecutable "test_control_ia_grafica.exe" `
    -Cantidad 25

# 20. Temporizador grafico de IA

EjecutarPruebas `
    -Modulo "Temporizador grafico de IA" `
    -Archivos (
        @("tests/test_ia_grafica.c") +
        $ModulosIAGrafica +
        $MotorPartida
    ) `
    -Ejecutable "test_ia_grafica.exe" `
    -Cantidad 30 `
    -Bibliotecas @("-lm")

# 21. Ataques enemigos

EjecutarPruebas `
    -Modulo "Ataques enemigos" `
    -Archivos @(
        "tests/test_ataques_enemigos.c",
        "src/graphics/resultado_grafico.c",
        "src/graphics/tablero_grafico.c",
        "src/ui/ui.c",
        "src/core/tablero.c",
        "src/core/barco.c"
    ) `
    -Ejecutable "test_ataques_enemigos.exe" `
    -Cantidad 20 `
    -Bibliotecas $BibliotecasGraficas

# 22. Final de partida PvE

EjecutarPruebas `
    -Modulo "Final de partida PvE" `
    -Archivos (
        @("tests/test_final_pve.c") +
        $ModulosFinalPvE +
        $MotorPartida
    ) `
    -Ejecutable "test_final_pve.exe" `
    -Cantidad 25 `
    -Bibliotecas @("-lm")

# 23. Simulaciones completas PvE

EjecutarPruebas `
    -Modulo "Simulaciones completas PvE" `
    -Archivos (
        @("tests/test_simulaciones_pve.c") +
        $ModulosFinalPvE +
        $MotorPartida
    ) `
    -Ejecutable "test_simulaciones_pve.exe" `
    -Cantidad 3 `
    -Bibliotecas @("-lm") `
    -Optimizar

# Detener el cronometro general

$CronometroTotal.Stop()

$TiempoTotal = "{0:F3}" -f $CronometroTotal.Elapsed.TotalSeconds

# Resumen final

Write-Host ""
Write-Host "====================================" -ForegroundColor Cyan
Write-Host "          RESUMEN FINAL" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan

Write-Host "Version: 0.4.0"
Write-Host "Modulos superados: $ModulosSuperados/$TotalModulos"
Write-Host "Grupos de pruebas superados: $PruebasSuperadas/$TotalPruebas"
Write-Host "Tiempo total: $TiempoTotal segundos"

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
Write-Host "INTEGRACION GRAFICA DE IA" -ForegroundColor Cyan

Write-Host "Simulaciones del controlador de IA: 300"
Write-Host "Simulaciones del temporizador: 1200"
Write-Host "Frecuencias verificadas: 30, 60, 120 y 144 FPS"
Write-Host "Combinaciones de ataques enemigos: 1728"
Write-Host "Combinaciones de resultados finales: 8"
Write-Host "Partidas completas PvE: 3000"
Write-Host "Partidas por dificultad: 1000"

Write-Host ""
Write-Host "[OK] TODAS LAS PRUEBAS SUPERADAS." -ForegroundColor Green

Write-Host "====================================" -ForegroundColor Cyan
Write-Host "         MAGASA INTERACTIVE" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan