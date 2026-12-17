#include <stddef.h>
#include "raylib.h"
#include "ui/modo_grafico.h"
#include "graphics/graficos.h"
#include "ui/ui.h"

/* Icono de jugador */

static void dibujarJugador(
    int x,
    int y,
    Color color
)
{
    DrawCircle(
        x,
        y,
        14.0f,
        color
    );

    DrawRectangle(
        x - 20,
        y + 20,
        40,
        32,
        color
    );
}

/* Icono del modo PvP */

static void dibujarIconoPvP(
    int centroX,
    int posicionY
)
{
    dibujarJugador(
        centroX - 40,
        posicionY,
        UI_PRINCIPAL
    );

    dibujarJugador(
        centroX + 40,
        posicionY,
        UI_PRINCIPAL
    );
}

/* Icono del modo PvE */

static void dibujarIconoPvE(
    int centroX,
    int posicionY
)
{
    Rectangle monitor =
    {
        centroX - 45.0f,
        posicionY - 20.0f,
        90.0f,
        60.0f
    };

    DrawRectangleLinesEx(
        monitor,
        3.0f,
        UI_PRINCIPAL
    );

    DrawRectangle(
        centroX - 4,
        posicionY + 40,
        8,
        15,
        UI_PRINCIPAL
    );

    DrawRectangle(
        centroX - 25,
        posicionY + 55,
        50,
        5,
        UI_PRINCIPAL
    );

    dibujarTextoCentrado(
        "IA",
        centroX,
        posicionY - 4,
        26,
        UI_PRINCIPAL
    );
}

/* Panel del modo PvP */

static int dibujarPanelPvP(void)
{
    Rectangle panel =
    {
        100,
        180,
        510,
        350
    };

    Rectangle boton =
    {
        150,
        440,
        410,
        60
    };

    const int centroX = 355;

    dibujarPanel(panel);

    dibujarIconoPvP(
        centroX,
        225
    );

    dibujarTextoCentrado(
        "PvP",
        centroX,
        300,
        42,
        UI_PRINCIPAL
    );

    dibujarTextoCentrado(
        "JUGADOR VS JUGADOR",
        centroX,
        355,
        22,
        UI_TEXTO
    );

    dibujarTextoCentrado(
        "Dos jugadores en el mismo dispositivo",
        centroX,
        395,
        17,
        UI_SECUNDARIO
    );

    return dibujarBoton(
        boton,
        "SELECCIONAR",
        1
    );
}

/* Panel del modo PvE */

static int dibujarPanelPvE(void)
{
    Rectangle panel =
    {
        670,
        180,
        510,
        350
    };

    Rectangle boton =
    {
        720,
        440,
        410,
        60
    };

    const int centroX = 925;

    dibujarPanel(panel);

    dibujarIconoPvE(
        centroX,
        225
    );

    dibujarTextoCentrado(
        "PvE",
        centroX,
        300,
        42,
        UI_PRINCIPAL
    );

    dibujarTextoCentrado(
        "JUGADOR VS IA",
        centroX,
        355,
        22,
        UI_TEXTO
    );

    dibujarTextoCentrado(
        "Combate contra la inteligencia artificial",
        centroX,
        395,
        17,
        UI_SECUNDARIO
    );

    return dibujarBoton(
        boton,
        "SELECCIONAR",
        1
    );
}

/* Pantalla de seleccion de modo */

void dibujarSeleccionModo(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    Rectangle botonVolver =
    {
        440,
        570,
        400,
        60
    };

    ClearBackground(UI_FONDO);

    dibujarEncabezado(
        "SELECCION DE MODO DE JUEGO"
    );

    if (dibujarPanelPvP())
    {
        contexto->modo = MODO_PVP;

        cambiarEscena(
            &contexto->escenas,
            ESCENA_COLOCACION
        );
    }

    if (dibujarPanelPvE())
    {
        contexto->modo = MODO_PVE;

        cambiarEscena(
            &contexto->escenas,
            ESCENA_DIFICULTAD
        );
    }

    if (dibujarBoton(botonVolver, "VOLVER", 1))
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_MENU_PRINCIPAL
        );
    }

    dibujarPiePantalla();
}