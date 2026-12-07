#include "raylib.h"
#include "graficos.h"
#include "escenas.h"
#include "ui.h"
#include "menu_grafico.h"
#include "contexto_grafico.h"
#include "modo_grafico.h"
#include "dificultad_grafica.h"

/* Nombre de la dificultad */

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
        490,
        400,
        60
    };

    ClearBackground(UI_FONDO);

    dibujarEncabezado(nombreEscena);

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

    if (escena == ESCENA_COLOCACION)
    {
        dibujarTextoCentrado(
            contexto->modo == MODO_PVP
                ? "Modo seleccionado: PvP"
                : "Modo seleccionado: PvE",
            ANCHO_VENTANA / 2,
            370,
            22,
            UI_TEXTO
        );

        if (contexto->modo == MODO_PVE)
        {
            dibujarTextoCentrado(
                TextFormat(
                    "Dificultad: %s",
                    nombreDificultadGrafica(
                        contexto->dificultad
                    )
                ),
                ANCHO_VENTANA / 2,
                410,
                22,
                UI_PRINCIPAL
            );
        }
    }

    if (dibujarBoton(
            botonVolver,
            "VOLVER",
            1))
    {
        if (escena == ESCENA_COLOCACION)
        {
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
        else
        {
            cambiarEscena(
                &contexto->escenas,
                ESCENA_MENU_PRINCIPAL
            );
        }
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

            dibujarSeleccionModo(contexto);

            break;

        case ESCENA_DIFICULTAD:

            dibujarSeleccionDificultad(
                contexto
            );

            break;

        case ESCENA_COLOCACION:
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

/* Bucle principal grafico */

void iniciarInterfazGrafica(void)
{
    ContextoGrafico contexto;

    inicializarContextoGrafico(&contexto);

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
        BeginDrawing();

        dibujarEscena(&contexto);

        EndDrawing();
    }

    CloseWindow();
}