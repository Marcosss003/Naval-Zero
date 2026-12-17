#include "raylib.h"
#include "graphics/graficos.h"
#include "ui/ui.h"

int main(void)
{
    int pulsaciones = 0;
    int salir = 0;

    Rectangle panel = {390, 180, 500, 450};

    Rectangle botonPrueba = {440, 240, 400, 60};
    Rectangle botonReiniciar = {440, 320, 400, 60};
    Rectangle botonDeshabilitado = {440, 400, 400, 60};
    Rectangle botonSalir = {440, 480, 400, 60};

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO - UI Test"
    );

    SetTargetFPS(FPS_OBJETIVO);

    while (!WindowShouldClose() && !salir)
    {
        BeginDrawing();

        ClearBackground(UI_FONDO);

        dibujarEncabezado("USER INTERFACE TEST");

        dibujarPanel(panel);

        if (dibujarBoton(botonPrueba, "PROBAR BOTON", 1))
        {
            pulsaciones++;
        }

        if (dibujarBoton(botonReiniciar, "REINICIAR", 1))
        {
            pulsaciones = 0;
        }

        dibujarBoton(
            botonDeshabilitado,
            "DESHABILITADO",
            0
        );

        if (dibujarBoton(botonSalir, "SALIR", 1))
        {
            salir = 1;
        }

        dibujarTextoCentrado(
            TextFormat("Pulsaciones: %d", pulsaciones),
            ANCHO_VENTANA / 2,
            580,
            22,
            UI_TEXTO
        );

        dibujarPiePantalla();

        DrawFPS(20, 20);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}