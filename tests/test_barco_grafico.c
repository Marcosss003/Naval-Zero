#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "graphics/graficos.h"
#include "ui/ui.h"
#include "core/tablero.h"
#include "graphics/tablero_grafico.h"
#include "graphics/barco_grafico.h"

int main(void)
{
    srand((unsigned int)time(NULL));

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO - Fleet Rendering Test"
    );

    SetTargetFPS(FPS_OBJETIVO);

    Tablero tableroPropio;
    Tablero tableroEnemigo;

    inicializarTablero(&tableroPropio);
    inicializarTablero(&tableroEnemigo);

    colocarBarcosAleatoriamente(
        &tableroPropio
    );

    colocarBarcosAleatoriamente(
        &tableroEnemigo
    );

    TableroGrafico graficoPropio;
    TableroGrafico graficoEnemigo;

    inicializarTableroGrafico(
        &graficoPropio,
        100,
        215,
        TAM_CASILLA_GRAFICA
    );

    inicializarTableroGrafico(
        &graficoEnemigo,
        750,
        215,
        TAM_CASILLA_GRAFICA
    );

    int mostrarEnemigo = 0;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_R))
        {
            inicializarTablero(
                &tableroPropio
            );

            inicializarTablero(
                &tableroEnemigo
            );

            colocarBarcosAleatoriamente(
                &tableroPropio
            );

            colocarBarcosAleatoriamente(
                &tableroEnemigo
            );
        }

        if (IsKeyPressed(KEY_E))
        {
            mostrarEnemigo =
                !mostrarEnemigo;
        }

        BeginDrawing();

        ClearBackground(UI_FONDO);

        dibujarEncabezado(
            "FLEET RENDERING SYSTEM"
        );

        dibujarTableroGrafico(
            &graficoPropio,
            "FLOTA PROPIA"
        );

        dibujarTableroGrafico(
            &graficoEnemigo,
            "RADAR ENEMIGO"
        );

        dibujarFlotaGrafica(
            &graficoPropio,
            &tableroPropio
        );

        if (mostrarEnemigo)
        {
            dibujarFlotaGrafica(
                &graficoEnemigo,
                &tableroEnemigo
            );
        }

        dibujarTextoCentrado(
            "FLEET STATUS",
            640,
            265,
            18,
            UI_SECUNDARIO
        );

        dibujarTextoCentrado(
            "6/6",
            640,
            300,
            42,
            UI_PRINCIPAL
        );

        dibujarSeparador(
            560,
            360,
            160
        );

        dibujarTextoCentrado(
            "R - REGENERAR",
            640,
            390,
            17,
            UI_TEXTO
        );

        dibujarTextoCentrado(
            "E - VER ENEMIGO",
            640,
            425,
            17,
            UI_TEXTO
        );

        dibujarTextoCentrado(
            mostrarEnemigo
                ? "DEBUG: ON"
                : "DEBUG: OFF",
            640,
            480,
            18,
            mostrarEnemigo
                ? UI_PELIGRO
                : UI_SECUNDARIO
        );

        dibujarPiePantalla();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}