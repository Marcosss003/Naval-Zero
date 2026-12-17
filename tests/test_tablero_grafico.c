#include "raylib.h"
#include "graphics/graficos.h"
#include "ui/ui.h"
#include "graphics/tablero_grafico.h"

int main(void)
{
    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO - Board Rendering Test"
    );

    SetTargetFPS(FPS_OBJETIVO);

    TableroGrafico tableroPropio;
    TableroGrafico tableroEnemigo;

    inicializarTableroGrafico(
        &tableroPropio,
        100,
        215,
        TAM_CASILLA_GRAFICA
    );

    inicializarTableroGrafico(
        &tableroEnemigo,
        750,
        215,
        TAM_CASILLA_GRAFICA
    );

    int filaSeleccionada = -1;
    int columnaSeleccionada = -1;

    while (!WindowShouldClose())
    {
        Vector2 raton = GetMousePosition();

        int fila = -1;
        int columna = -1;

        int sobreTablero =
            obtenerCasillaDesdePosicion(
                &tableroEnemigo,
                raton,
                &fila,
                &columna
            );

        if (sobreTablero &&
            IsMouseButtonPressed(
                MOUSE_BUTTON_LEFT))
        {
            filaSeleccionada = fila;
            columnaSeleccionada = columna;
        }

        BeginDrawing();

        ClearBackground(UI_FONDO);

        dibujarEncabezado(
            "TACTICAL GRID SYSTEM"
        );

        dibujarTableroGrafico(
            &tableroPropio,
            "FLOTA PROPIA"
        );

        dibujarTableroGrafico(
            &tableroEnemigo,
            "RADAR ENEMIGO"
        );

        if (filaSeleccionada >= 0 &&
            columnaSeleccionada >= 0)
        {
            dibujarCasillaSeleccionada(
                &tableroEnemigo,
                filaSeleccionada,
                columnaSeleccionada
            );
        }

        if (sobreTablero)
        {
            dibujarCasillaSeleccionada(
                &tableroEnemigo,
                fila,
                columna
            );
        }

        /* Panel central de informacion */

        dibujarTextoCentrado(
            "TARGET",
            640,
            310,
            20,
            UI_SECUNDARIO
        );

        if (sobreTablero)
        {
            dibujarTextoCentrado(
                TextFormat(
                    "%c%d",
                    'A' + fila,
                    columna + 1
                ),
                640,
                345,
                36,
                UI_PRINCIPAL
            );
        }
        else
        {
            dibujarTextoCentrado(
                "--",
                640,
                345,
                36,
                UI_SECUNDARIO
            );
        }

        dibujarSeparador(
            560,
            400,
            160
        );

        dibujarTextoCentrado(
            "SELECTED",
            640,
            425,
            18,
            UI_SECUNDARIO
        );

        if (filaSeleccionada >= 0)
        {
            dibujarTextoCentrado(
                TextFormat(
                    "%c%d",
                    'A' + filaSeleccionada,
                    columnaSeleccionada + 1
                ),
                640,
                460,
                32,
                UI_PRINCIPAL
            );
        }
        else
        {
            dibujarTextoCentrado(
                "--",
                640,
                460,
                32,
                UI_SECUNDARIO
            );
        }

        dibujarPiePantalla();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}