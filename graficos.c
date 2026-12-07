#include "raylib.h"
#include "graficos.h"
#include "escenas.h"

static void actualizarEscena(GestorEscenas *gestor)
{
    if (IsKeyPressed(KEY_ONE))
    {
        cambiarEscena(gestor, ESCENA_MENU_PRINCIPAL);
    }
    else if (IsKeyPressed(KEY_TWO))
    {
        cambiarEscena(gestor, ESCENA_MODO_JUEGO);
    }
    else if (IsKeyPressed(KEY_THREE))
    {
        cambiarEscena(gestor, ESCENA_DIFICULTAD);
    }
    else if (IsKeyPressed(KEY_FOUR))
    {
        cambiarEscena(gestor, ESCENA_COLOCACION);
    }
    else if (IsKeyPressed(KEY_FIVE))
    {
        cambiarEscena(gestor, ESCENA_COMBATE);
    }
    else if (IsKeyPressed(KEY_SIX))
    {
        cambiarEscena(gestor, ESCENA_RESULTADOS);
    }
    else if (IsKeyPressed(KEY_SEVEN))
    {
        cambiarEscena(gestor, ESCENA_PUNTUACIONES);
    }
    else if (IsKeyPressed(KEY_EIGHT))
    {
        cambiarEscena(gestor, ESCENA_SALIR);
    }
}

static void dibujarEscena(const GestorEscenas *gestor)
{
    const Color fondo = {7, 21, 29, 255};
    const Color principal = {117, 225, 176, 255};
    const Color secundario = {181, 229, 220, 255};

    const char *nombreActual =
        obtenerNombreEscena(obtenerEscenaActual(gestor));

    const char *nombreAnterior =
        obtenerNombreEscena(obtenerEscenaAnterior(gestor));

    ClearBackground(fondo);

    DrawText(
        "NAVAL ZERO",
        (ANCHO_VENTANA - MeasureText("NAVAL ZERO", 64)) / 2,
        70,
        64,
        principal
    );

    DrawText(
        "SCENE MANAGER",
        (ANCHO_VENTANA - MeasureText("SCENE MANAGER", 24)) / 2,
        150,
        24,
        secundario
    );

    DrawLine(
        100,
        200,
        ANCHO_VENTANA - 100,
        200,
        secundario
    );

    DrawText(
        nombreActual,
        (ANCHO_VENTANA - MeasureText(nombreActual, 40)) / 2,
        280,
        40,
        principal
    );

    DrawText(
        TextFormat("Escena anterior: %s", nombreAnterior),
        100,
        370,
        20,
        secundario
    );

    DrawText("1 - Menu principal", 100, 430, 20, secundario);
    DrawText("2 - Modo de juego", 100, 460, 20, secundario);
    DrawText("3 - Dificultad", 100, 490, 20, secundario);
    DrawText("4 - Colocacion", 100, 520, 20, secundario);

    DrawText("5 - Combate", 700, 430, 20, secundario);
    DrawText("6 - Resultados", 700, 460, 20, secundario);
    DrawText("7 - Puntuaciones", 700, 490, 20, secundario);
    DrawText("8 - Salir", 700, 520, 20, secundario);

    DrawText(
        "v0.4.0 - Graphics Update",
        20,
        ALTO_VENTANA - 35,
        18,
        secundario
    );

    DrawFPS(20, 20);
}

void iniciarInterfazGrafica(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO v0.4.0"
    );

    SetTargetFPS(FPS_OBJETIVO);

    while (!WindowShouldClose() &&
           obtenerEscenaActual(&gestor) != ESCENA_SALIR)
    {
        actualizarEscena(&gestor);

        if (obtenerEscenaActual(&gestor) == ESCENA_SALIR)
        {
            break;
        }

        BeginDrawing();

        dibujarEscena(&gestor);

        EndDrawing();
    }

    CloseWindow();
}