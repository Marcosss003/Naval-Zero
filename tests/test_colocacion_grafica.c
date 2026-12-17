#include <stdlib.h>
#include <time.h>

#include "raylib.h"
#include "graphics/graficos.h"
#include "graphics/colocacion_grafica.h"
#include "graphics/acciones_colocacion.h"

int main(void)
{
    srand((unsigned int)time(NULL));

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO - Placement Test"
    );

    SetTargetFPS(FPS_OBJETIVO);

    Tablero tablero;

    ColocacionGrafica colocacion;

    inicializarColocacionGrafica(
        &colocacion,
        &tablero
    );

    int salir = 0;

    while (!WindowShouldClose() &&
           !salir)
    {
        BeginDrawing();

        AccionColocacion accion =
            dibujarColocacionGrafica(
                &colocacion,
                &tablero,
                1
            );

        EndDrawing();

        if (accion ==
            ACCION_COLOCACION_VOLVER)
        {
            salir = 1;
        }
        else if (accion ==
                 ACCION_COLOCACION_CONTINUAR)
        {
            if (colocacionCompleta(
                    &colocacion.control))
            {
                salir = 1;
            }
        }
        else
        {
            procesarAccionColocacion(
                &colocacion,
                &tablero,
                accion
            );
        }
    }

    CloseWindow();

    return 0;
}