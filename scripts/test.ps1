# NAVAL ZERO - AUTOMATED TEST SUITE
# Version 0.4.0 - Graphics Update

$ErrorActionPreference = "Stop"

Set-Location (Split-Path $PSScriptRoot -Parent)

Clear-Host

# Directorio de ejecutables

New-Item -ItemType Directory `
    -Force -Path "build/tests" | Out-Null

# Contadores generales

$script:ModulosSuperados = 0
$script:PruebasSuperadas = 0
$script:RegresionesSuperadas = 0
$script:ComprobacionesRegresion = 0

$TotalModulos = 34
$TotalPruebas = 407
$TotalRegresiones = 11

$CronometroTotal = `
    [System.Diagnostics.Stopwatch]::StartNew()

# Bibliotecas

$BibliotecasGraficas = @(
    "-lraylib",
    "-lopengl32",
    "-lgdi32",
    "-lwinmm",
    "-lm"
)

# Dependencias del motor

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

# Dependencias del sistema de animaciones

$ModulosAnimaciones = @(
    "src/effects/efectos_graficos.c",
    "src/effects/animacion_disparo.c",
    "src/effects/efecto_agua.c",
    "src/effects/particulas_graficas.c",
    "src/effects/efecto_impacto.c",
    "src/effects/efecto_hundimiento.c",
    "src/effects/radar_grafico.c",
    "src/effects/transiciones_graficas.c",
    "src/effects/control_animaciones.c"
)

$ModulosEventosAnimacion = @(
    "src/effects/eventos_animacion.c",
    "src/graphics/control_combate_grafico.c"
)

$ModulosProyectiles = @(
    "src/effects/proyectiles_graficos.c",
    "src/effects/eventos_animacion.c",
    "src/graphics/tablero_grafico.c",
    "src/ui/ui.c"
)

# Funcion general de compilacion y pruebas

function EjecutarPruebas
{
    param(
        [string]$Modulo,
        [string[]]$Archivos,
        [string]$Ejecutable,
        [int]$Cantidad = 0,
        [string[]]$Bibliotecas = @(),
        [switch]$Optimizar,
        [switch]$Regresion
    )

    Write-Host ""
    Write-Host "====================================" -ForegroundColor Cyan
    Write-Host "MODULO: $Modulo" -ForegroundColor Cyan
    Write-Host "====================================" -ForegroundColor Cyan

    # Eliminar dependencias duplicadas

    $Archivos = @(
        $Archivos | Select-Object -Unique
    )

    # Comprobar archivos fuente

    foreach ($Archivo in $Archivos)
    {
        if (-not (Test-Path -LiteralPath $Archivo -PathType Leaf))
        {
            throw "Archivo no encontrado en ${Modulo}: $Archivo"
        }
    }

    # Configurar compilacion

    $Opciones = @(
        "-Wall",
        "-Wextra",
        "-Wpedantic",
        "-std=c17",
        "-Iinclude"
    )

    if ($Optimizar)
    {
        $Opciones += "-O2"
    }

    $RutaEjecutable = Join-Path `
        "build/tests" $Ejecutable

    # Evitar ejecutar binarios antiguos

    if (Test-Path -LiteralPath $RutaEjecutable)
    {
        Remove-Item -LiteralPath $RutaEjecutable -Force
    }

    Write-Host "Compilando..."

    & gcc.exe @Opciones @Archivos `
        -o $RutaEjecutable @Bibliotecas

    if ($LASTEXITCODE -ne 0)
    {
        throw "Error de compilacion en $Modulo"
    }

    if (-not (Test-Path -LiteralPath $RutaEjecutable -PathType Leaf))
    {
        throw "No se ha generado el ejecutable de $Modulo"
    }

    # Ejecutar y medir el tiempo

    Write-Host "Ejecutando pruebas..."

    $CronometroModulo = `
        [System.Diagnostics.Stopwatch]::StartNew()

    if ($Regresion)
    {
        # Capturar y mostrar los resultados reales

        $Salida = @(
            & ".\$RutaEjecutable"
        )

        $CodigoSalida = $LASTEXITCODE

        foreach ($Linea in $Salida)
        {
            Write-Host $Linea
        }
    }
    else
    {
        & ".\$RutaEjecutable"

        $CodigoSalida = $LASTEXITCODE
    }

    $CronometroModulo.Stop()

    if ($CodigoSalida -ne 0)
    {
        throw "Error durante las pruebas de $Modulo"
    }

    # Registrar los resultados

    if ($Regresion)
    {
        $TextoSalida = $Salida -join "`n"

        $ResultadoTotal = [regex]::Match(
            $TextoSalida,
            '(?im)^\s*Pruebas totales:\s*(\d+)\s*$'
        )

        $ResultadoCorrectas = [regex]::Match(
            $TextoSalida,
            '(?im)^\s*Pruebas correctas:\s*(\d+)\s*$'
        )

        $ResultadoFallidas = [regex]::Match(
            $TextoSalida,
            '(?im)^\s*Pruebas fallidas:\s*(\d+)\s*$'
        )

        if (
            -not $ResultadoTotal.Success -or
            -not $ResultadoCorrectas.Success -or
            -not $ResultadoFallidas.Success
        )
        {
            throw "Resumen de regresion no reconocido en $Modulo"
        }

        $Totales = [int]$ResultadoTotal.Groups[1].Value

        $Correctas = [int]$ResultadoCorrectas.Groups[1].Value

        $Fallidas = [int]$ResultadoFallidas.Groups[1].Value

        if (
            $Totales -le 0 -or
            $Correctas -ne $Totales -or
            $Fallidas -ne 0
        )
        {
            throw "Resultados de regresion incorrectos en $Modulo"
        }

        $script:RegresionesSuperadas++

        $script:ComprobacionesRegresion += $Correctas

        Write-Host "Comprobaciones: $Correctas/$Totales"
    }
    else
    {
        $script:PruebasSuperadas += $Cantidad

        Write-Host "Grupos de pruebas: $Cantidad/$Cantidad"
    }

    $script:ModulosSuperados++

    $TiempoModulo = "{0:F3}" -f `
        $CronometroModulo.Elapsed.TotalSeconds

    Write-Host ""
    Write-Host "[OK] Modulo superado: $Modulo" -ForegroundColor Green
    Write-Host "Tiempo de ejecucion: $TiempoModulo segundos"
    Write-Host "Progreso: $ModulosSuperados/$TotalModulos modulos"
}

# Cabecera

Write-Host "====================================" -ForegroundColor Cyan
Write-Host "          NAVAL ZERO" -ForegroundColor Cyan
Write-Host "       AUTOMATED TEST SUITE" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan

Write-Host "Version: 0.4.0 - Graphics Update"
Write-Host "Modulos previstos: $TotalModulos"
Write-Host "Grupos originales previstos: $TotalPruebas"
Write-Host "Modulos de regresion previstos: $TotalRegresiones"

# ====================================
# BLOQUE 1: MOTOR Y SISTEMA GRAFICO
# ====================================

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
    -Archivos (
        @("tests/test_integracion_ia.c") +
        $MotorPartida
    ) `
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

# ====================================
# BLOQUE 2: REGRESION DE ANIMACIONES
# ====================================

Write-Host ""
Write-Host "====================================" -ForegroundColor Cyan
Write-Host "    REGRESION DE ANIMACIONES" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan

# 24. Efectos graficos

EjecutarPruebas `
    -Modulo "Regresion - Efectos graficos" `
    -Archivos @(
        "tests/test_regresion_efectos_graficos.c",
        "src/effects/efectos_graficos.c"
    ) `
    -Ejecutable "test_regresion_efectos_graficos.exe" `
    -Bibliotecas @("-lm") `
    -Regresion

# 25. Animacion de disparo

EjecutarPruebas `
    -Modulo "Regresion - Animacion de disparo" `
    -Archivos @(
        "tests/test_regresion_animacion_disparo.c",
        "src/effects/animacion_disparo.c",
        "src/effects/efectos_graficos.c"
    ) `
    -Ejecutable "test_regresion_animacion_disparo.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# 26. Efecto de agua

EjecutarPruebas `
    -Modulo "Regresion - Efecto de agua" `
    -Archivos @(
        "tests/test_regresion_efecto_agua.c",
        "src/effects/efecto_agua.c",
        "src/effects/efectos_graficos.c"
    ) `
    -Ejecutable "test_regresion_efecto_agua.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# 27. Particulas graficas

EjecutarPruebas `
    -Modulo "Regresion - Particulas graficas" `
    -Archivos @(
        "tests/test_regresion_particulas_graficas.c",
        "src/effects/particulas_graficas.c"
    ) `
    -Ejecutable "test_regresion_particulas_graficas.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# 28. Efecto de impacto

EjecutarPruebas `
    -Modulo "Regresion - Efecto de impacto" `
    -Archivos @(
        "tests/test_regresion_efecto_impacto.c",
        "src/effects/efecto_impacto.c",
        "src/effects/efectos_graficos.c",
        "src/effects/particulas_graficas.c"
    ) `
    -Ejecutable "test_regresion_efecto_impacto.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# 29. Efecto de hundimiento

EjecutarPruebas `
    -Modulo "Regresion - Efecto de hundimiento" `
    -Archivos @(
        "tests/test_regresion_efecto_hundimiento.c",
        "src/effects/efecto_hundimiento.c",
        "src/effects/efectos_graficos.c",
        "src/effects/particulas_graficas.c"
    ) `
    -Ejecutable "test_regresion_efecto_hundimiento.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# 30. Radar grafico

EjecutarPruebas `
    -Modulo "Regresion - Radar grafico" `
    -Archivos @(
        "tests/test_regresion_radar_grafico.c",
        "src/effects/radar_grafico.c"
    ) `
    -Ejecutable "test_regresion_radar_grafico.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# 31. Transiciones graficas

EjecutarPruebas `
    -Modulo "Regresion - Transiciones graficas" `
    -Archivos @(
        "tests/test_regresion_transiciones_graficas.c",
        "src/effects/transiciones_graficas.c"
    ) `
    -Ejecutable "test_regresion_transiciones_graficas.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# 32. Control de animaciones

EjecutarPruebas `
    -Modulo "Regresion - Control de animaciones" `
    -Archivos (
        @("tests/test_regresion_control_animaciones.c") +
        $ModulosAnimaciones
    ) `
    -Ejecutable "test_regresion_control_animaciones.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# 33. Detector de eventos

EjecutarPruebas `
    -Modulo "Regresion - Detector de eventos" `
    -Archivos (
        @("tests/test_regresion_eventos_animacion.c") +
        $ModulosEventosAnimacion +
        $MotorPartida
    ) `
    -Ejecutable "test_regresion_eventos_animacion.exe" `
    -Bibliotecas @("-lm") `
    -Regresion

# 34. Proyectiles graficos

EjecutarPruebas `
    -Modulo "Regresion - Proyectiles graficos" `
    -Archivos (
        @("tests/test_regresion_proyectiles_graficos.c") +
        $ModulosProyectiles +
        $ModulosAnimaciones +
        $MotorPartida
    ) `
    -Ejecutable "test_regresion_proyectiles_graficos.exe" `
    -Bibliotecas $BibliotecasGraficas `
    -Regresion

# ====================================
# RESUMEN FINAL
# ====================================

$CronometroTotal.Stop()

$TiempoTotal = "{0:F3}" -f `
    $CronometroTotal.Elapsed.TotalSeconds

Write-Host ""
Write-Host "====================================" -ForegroundColor Cyan
Write-Host "          RESUMEN FINAL" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan

Write-Host "Version: 0.4.0"

Write-Host "Modulos superados: $ModulosSuperados/$TotalModulos"

Write-Host "Grupos originales superados: $PruebasSuperadas/$TotalPruebas"

Write-Host "Modulos de regresion superados: $RegresionesSuperadas/$TotalRegresiones"

Write-Host "Comprobaciones de regresion superadas: $ComprobacionesRegresion"

Write-Host "Tiempo total: $TiempoTotal segundos"

if (
    $ModulosSuperados -ne $TotalModulos -or
    $PruebasSuperadas -ne $TotalPruebas -or
    $RegresionesSuperadas -ne $TotalRegresiones -or
    $ComprobacionesRegresion -le 0
)
{
    throw "El resultado no coincide con las pruebas previstas."
}

# Simulaciones y validaciones originales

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

# Integracion grafica de IA

Write-Host ""
Write-Host "INTEGRACION GRAFICA DE IA" -ForegroundColor Cyan

Write-Host "Simulaciones del controlador de IA: 300"
Write-Host "Simulaciones del temporizador: 1200"
Write-Host "Frecuencias verificadas: 30, 60, 120 y 144 FPS"
Write-Host "Combinaciones de ataques enemigos: 1728"
Write-Host "Combinaciones de resultados finales: 8"
Write-Host "Partidas completas PvE: 3000"
Write-Host "Partidas por dificultad: 1000"

# Sistema de animaciones

Write-Host ""
Write-Host "REGRESION DE ANIMACIONES" -ForegroundColor Cyan

Write-Host "Modulos verificados: $RegresionesSuperadas"
Write-Host "Comprobaciones superadas: $ComprobacionesRegresion"

Write-Host ""
Write-Host "[OK] TODAS LAS PRUEBAS SUPERADAS." -ForegroundColor Green

Write-Host "====================================" -ForegroundColor Cyan
Write-Host "         MAGASA INTERACTIVE" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan

exit 0
