#include <math.h>
#include "raylib.h"
#include "ui/menu_grafico.h"
#include "graphics/graficos.h"
#include "ui/ui.h"

#define PI_RADAR 3.14159265f

/* Fondo cuadriculado */

static void dibujarFondoMenu(void)
{
    Color colorCuadricula = Fade(UI_BORDE, 0.15f);

    for (int x = 0; x < ANCHO_VENTANA; x += 44)
    {
        DrawLine(
            x,
            0,
            x,
            ALTO_VENTANA,
            colorCuadricula
        );
    }

    for (int y = 0; y < ALTO_VENTANA; y += 44)
    {
        DrawLine(
            0,
            y,
            ANCHO_VENTANA,
            y,
            colorCuadricula
        );
    }
}

/* Radar naval animado */

static void dibujarRadar(void)
{
    const Vector2 centro = {920.0f, 432.0f};
    const float radio = 200.0f;

    float angulo = fmodf(
        (float)GetTime() * 60.0f,
        360.0f
    );

    float radianes = angulo * PI_RADAR / 180.0f;

    Color colorRadar = Fade(UI_PRINCIPAL, 0.35f);

    DrawCircleV(
        centro,
        radio,
        Fade(UI_PANEL, 0.65f)
    );

    for (int i = 1; i <= 4; i++)
    {
        DrawCircleLines(
            (int)centro.x,
            (int)centro.y,
            radio * i / 4.0f,
            colorRadar
        );
    }

    DrawLine(
        (int)(centro.x - radio),
        (int)centro.y,
        (int)(centro.x + radio),
        (int)centro.y,
        colorRadar
    );

    DrawLine(
        (int)centro.x,
        (int)(centro.y - radio),
        (int)centro.x,
        (int)(centro.y + radio),
        colorRadar
    );

    for (int i = 0; i < 45; i++)
    {
        float anguloEstela =
            (angulo - i) * PI_RADAR / 180.0f;

        float opacidad =
            0.25f * (1.0f - i / 45.0f);

        Vector2 extremo =
        {
            centro.x + cosf(anguloEstela) * radio,
            centro.y + sinf(anguloEstela) * radio
        };

        DrawLineV(
            centro,
            extremo,
            Fade(UI_PRINCIPAL, opacidad)
        );
    }

    Vector2 extremoRadar =
    {
        centro.x + cosf(radianes) * radio,
        centro.y + sinf(radianes) * radio
    };

    DrawLineEx(
        centro,
        extremoRadar,
        2.0f,
        UI_PRINCIPAL
    );

    /* Contactos navales decorativos */

    const Vector2 contactos[] =
    {
        {860.0f, 362.0f},
        {1030.0f, 472.0f},
        {830.0f, 542.0f}
    };

    for (int i = 0; i < 3; i++)
    {
        DrawCircleV(
            contactos[i],
            5.0f,
            UI_PRINCIPAL
        );

        DrawCircleLines(
            (int)contactos[i].x,
            (int)contactos[i].y,
            10.0f,
            Fade(UI_PRINCIPAL, 0.4f)
        );
    }

    DrawCircleV(
        centro,
        4.0f,
        UI_PRINCIPAL
    );

    dibujarTextoCentrado(
        "NAVAL SURVEILLANCE SYSTEM",
        (int)centro.x,
        640,
        14,
        UI_SECUNDARIO
    );
}

/* Encabezado del menu */

static void dibujarTituloMenu(void)
{
    DrawText(
        "TACTICAL COMMAND SYSTEM",
        60,
        30,
        16,
        UI_SECUNDARIO
    );

    DrawCircle(
        ANCHO_VENTANA - 76,
        38,
        5.0f,
        UI_PRINCIPAL
    );

    DrawText(
        "ONLINE",
        ANCHO_VENTANA - 95 -
            MeasureText("ONLINE", 16),
        30,
        16,
        UI_PRINCIPAL
    );

    dibujarSeparador(
        60,
        70,
        ANCHO_VENTANA - 120
    );

    dibujarTextoCentrado(
        "NAVAL ZERO",
        ANCHO_VENTANA / 2,
        90,
        86,
        UI_PRINCIPAL
    );

    dibujarTextoCentrado(
        "TACTICAL NAVAL COMBAT",
        ANCHO_VENTANA / 2,
        185,
        22,
        UI_TEXTO
    );
}

/* Menu principal */

void dibujarMenuGrafico(GestorEscenas *gestor)
{
    Rectangle botonJugar =
        {100, 300, 530, 80};

    Rectangle botonPuntuaciones =
        {100, 408, 530, 80};

    Rectangle botonSalir =
        {100, 516, 530, 80};

    ClearBackground(UI_FONDO);

    dibujarFondoMenu();
    dibujarTituloMenu();
    dibujarRadar();

    if (dibujarBoton(botonJugar, "JUGAR", 1))
    {
        cambiarEscena(
            gestor,
            ESCENA_MODO_JUEGO
        );
    }

    if (dibujarBoton(
            botonPuntuaciones,
            "MEJORES PUNTUACIONES",
            1))
    {
        cambiarEscena(
            gestor,
            ESCENA_PUNTUACIONES
        );
    }

    if (dibujarBoton(botonSalir, "SALIR", 1))
    {
        cambiarEscena(
            gestor,
            ESCENA_SALIR
        );
    }

    dibujarPiePantalla();
}