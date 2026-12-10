#include <stdlib.h>
#include <time.h>

#include "raylib.h"
#include "graficos.h"
#include "escenas.h"
#include "ui.h"
#include "menu_grafico.h"
#include "contexto_grafico.h"
#include "modo_grafico.h"
#include "dificultad_grafica.h"
#include "preparacion_grafica.h"
#include "privacidad_grafica.h"

/* Obtener el nombre de la dificultad */

static const char *nombreDificultadGrafica(
    DificultadIA dificultad
)
{
    switch (dificultad)
    {
        case IA_FACIL:
            return "FACIL";

        case IA_NORMAL:
            return "NORMAL";

        case IA_DIFICIL:
            return "DIFICIL";

        default:
            return "DESCONOCIDA";
    }
}

/* Volver desde la fase de preparacion */

static void cancelarPreparacionGrafica(
    ContextoGrafico *contexto
)
{
    contexto->preparacion.estado =
        PREPARACION_CANCELADA;

    if (contexto->modo == MODO_PVE)
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_DIFICULTAD
        );
    }
    else
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_MODO_JUEGO
        );
    }
}

/* Gestionar la escena de colocacion */

static void dibujarEscenaColocacion(
    ContextoGrafico *contexto
)
{
    PreparacionGrafica *preparacion =
        &contexto->preparacion;

    Partida *partida =
        &contexto->partida;

    switch (preparacion->estado)
    {
        case PREPARACION_EN_CURSO:
        {
            int indice =
                preparacion->jugadorActual;

            if (indice < 0 ||
                indice >= NUM_JUGADORES)
            {
                ClearBackground(UI_FONDO);

                cancelarPreparacionGrafica(
                    contexto
                );

                return;
            }

            Jugador *jugador =
                &partida->jugadores[indice];

            AccionColocacion accion =
                dibujarColocacionGrafica(
                    &preparacion->colocacion,
                    &jugador->tablero,
                    jugador->id
                );

            procesarPreparacionGrafica(
                preparacion,
                partida,
                accion
            );

            break;
        }

        case PREPARACION_PRIVACIDAD:
        {
            AccionPrivacidad accion =
                dibujarPrivacidadGrafica(
                    partida->jugadores[1].id,
                    "El jugador anterior ha terminado su despliegue."
                );

            procesarPrivacidadPreparacion(
                preparacion,
                partida,
                accion
            );

            break;
        }

        case PREPARACION_COMPLETADA:

            ClearBackground(UI_FONDO);

            break;

        case PREPARACION_CANCELADA:

            ClearBackground(UI_FONDO);

            break;
    }

    /* Gestionar el resultado de la preparacion */

    if (preparacion->estado ==
        PREPARACION_COMPLETADA)
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_COMBATE
        );
    }
    else if (preparacion->estado ==
             PREPARACION_CANCELADA)
    {
        cancelarPreparacionGrafica(
            contexto
        );
    }
}

/* Pantallas provisionales */

static void dibujarEscenaProvisional(
    ContextoGrafico *contexto
)
{
    TipoEscena escena =
        obtenerEscenaActual(
            &contexto->escenas
        );

    const char *nombreEscena =
        obtenerNombreEscena(escena);

    Rectangle botonVolver =
    {
        440,
        540,
        400,
        60
    };

    ClearBackground(UI_FONDO);

    dibujarEncabezado(nombreEscena);

    if (escena == ESCENA_COMBATE &&
        contexto->preparacion.estado ==
        PREPARACION_COMPLETADA)
    {
        dibujarTextoCentrado(
            "PARTIDA PREPARADA",
            ANCHO_VENTANA / 2,
            195,
            36,
            UI_PRINCIPAL
        );

        dibujarTextoCentrado(
            contexto->partida.modo == MODO_PVP
                ? "MODO: PvP"
                : "MODO: PvE",
            ANCHO_VENTANA / 2,
            250,
            24,
            UI_TEXTO
        );

        if (contexto->partida.modo ==
            MODO_PVE)
        {
            dibujarTextoCentrado(
                TextFormat(
                    "DIFICULTAD: %s",
                    nombreDificultadGrafica(
                        contexto->partida.ia.dificultad
                    )
                ),
                ANCHO_VENTANA / 2,
                290,
                22,
                UI_PRINCIPAL
            );
        }

        dibujarTextoCentrado(
            "FLOTA JUGADOR 1: 6/6",
            ANCHO_VENTANA / 2,
            340,
            22,
            UI_TEXTO
        );

        dibujarTextoCentrado(
            contexto->partida.modo == MODO_PVP
                ? "FLOTA JUGADOR 2: 6/6"
                : "FLOTA ENEMIGA: 6/6 - OCULTA",
            ANCHO_VENTANA / 2,
            375,
            22,
            UI_TEXTO
        );

        dibujarTextoCentrado(
            TextFormat(
                "TURNO INICIAL: JUGADOR %d",
                contexto->partida.jugadores[
                    contexto->partida.turnoActual
                ].id
            ),
            ANCHO_VENTANA / 2,
            420,
            20,
            UI_PRINCIPAL
        );

        dibujarTextoCentrado(
            "Sistema de combate grafico en desarrollo",
            ANCHO_VENTANA / 2,
            470,
            18,
            UI_SECUNDARIO
        );
    }
    else
    {
        dibujarTextoCentrado(
            "PANTALLA EN DESARROLLO",
            ANCHO_VENTANA / 2,
            260,
            32,
            UI_PRINCIPAL
        );

        dibujarTextoCentrado(
            "Disponible proximamente",
            ANCHO_VENTANA / 2,
            320,
            20,
            UI_SECUNDARIO
        );
    }

    if (dibujarBoton(
            botonVolver,
            "VOLVER AL MENU",
            1))
    {
        contexto->preparacion.estado =
            PREPARACION_CANCELADA;

        cambiarEscena(
            &contexto->escenas,
            ESCENA_MENU_PRINCIPAL
        );
    }

    dibujarPiePantalla();
}

/* Gestion del renderizado */

static void dibujarEscena(
    ContextoGrafico *contexto
)
{
    switch (obtenerEscenaActual(
                &contexto->escenas))
    {
        case ESCENA_MENU_PRINCIPAL:

            dibujarMenuGrafico(
                &contexto->escenas
            );

            break;

        case ESCENA_MODO_JUEGO:

            dibujarSeleccionModo(
                contexto
            );

            break;

        case ESCENA_DIFICULTAD:

            dibujarSeleccionDificultad(
                contexto
            );

            break;

        case ESCENA_COLOCACION:

            dibujarEscenaColocacion(
                contexto
            );

            break;

        case ESCENA_COMBATE:
        case ESCENA_RESULTADOS:
        case ESCENA_PUNTUACIONES:

            dibujarEscenaProvisional(
                contexto
            );

            break;

        case ESCENA_SALIR:

            break;
    }
}

/* Gestionar la entrada a una nueva escena */

static void gestionarCambioEscena(
    ContextoGrafico *contexto,
    TipoEscena escenaAnterior
)
{
    TipoEscena escenaActual =
        obtenerEscenaActual(
            &contexto->escenas
        );

    if (escenaActual == escenaAnterior)
    {
        return;
    }

    if (escenaActual == ESCENA_COLOCACION)
    {
        DificultadIA dificultad =
            contexto->modo == MODO_PVP
                ? IA_NORMAL
                : contexto->dificultad;

        iniciarPreparacionGrafica(
            &contexto->preparacion,
            &contexto->partida,
            contexto->modo,
            dificultad
        );
    }
}

/* Bucle principal grafico */

void iniciarInterfazGrafica(void)
{
    srand((unsigned int)time(NULL));

    ContextoGrafico contexto;

    inicializarContextoGrafico(
        &contexto
    );

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO v0.4.0"
    );

    SetTargetFPS(FPS_OBJETIVO);

    while (!WindowShouldClose() &&
           obtenerEscenaActual(
               &contexto.escenas
           ) != ESCENA_SALIR)
    {
        TipoEscena escenaAnterior =
            obtenerEscenaActual(
                &contexto.escenas
            );

        BeginDrawing();

        dibujarEscena(
            &contexto
        );

        EndDrawing();

        gestionarCambioEscena(
            &contexto,
            escenaAnterior
        );
    }

    CloseWindow();
}