#include <stdlib.h>
#include <time.h>

#include "raylib.h"

#include "graphics/graficos.h"
#include "ui/ui.h"
#include "graphics/tablero_grafico.h"
#include "graphics/barco_grafico.h"
#include "graphics/disparo_grafico.h"
#include "core/combate.h"

/* Preparar dos flotas aleatorias */

static void prepararTableros(
    Tablero *propio,
    Tablero *enemigo
)
{
    inicializarTablero(propio);
    inicializarTablero(enemigo);

    colocarBarcosAleatoriamente(propio);
    colocarBarcosAleatoriamente(enemigo);
}

/* Obtener el texto del resultado */

static const char *obtenerTextoResultado(
    ResultadoDisparo resultado
)
{
    switch (resultado)
    {
        case RESULTADO_AGUA:

            return "AGUA";

        case RESULTADO_IMPACTO:

            return "IMPACTO";

        case RESULTADO_HUNDIMIENTO:

            return "HUNDIMIENTO";

        default:

            return "DISPARO INVALIDO";
    }
}

/* Obtener el color del resultado */

static Color obtenerColorResultado(
    ResultadoDisparo resultado
)
{
    switch (resultado)
    {
        case RESULTADO_AGUA:

            return UI_SECUNDARIO;

        case RESULTADO_IMPACTO:
        case RESULTADO_HUNDIMIENTO:

            return UI_PELIGRO;

        default:

            return UI_TEXTO;
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO - Graphical Shot Test"
    );

    SetTargetFPS(FPS_OBJETIVO);

    Tablero propio;
    Tablero enemigo;

    prepararTableros(
        &propio,
        &enemigo
    );

    TableroGrafico graficoPropio;
    TableroGrafico graficoEnemigo;

    inicializarTableroGrafico(
        &graficoPropio,
        90,
        215,
        TAM_CASILLA_GRAFICA
    );

    inicializarTableroGrafico(
        &graficoEnemigo,
        758,
        215,
        TAM_CASILLA_GRAFICA
    );

    ResultadoDisparo ultimoResultado =
        DISPARO_INVALIDO;

    int hayResultado = 0;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_R))
        {
            prepararTableros(
                &propio,
                &enemigo
            );

            hayResultado = 0;
        }

        Vector2 raton = GetMousePosition();

        int filaPropia = -1;
        int columnaPropia = -1;

        int filaEnemiga = -1;
        int columnaEnemiga = -1;

        int sobrePropio =
            obtenerCasillaDesdePosicion(
                &graficoPropio,
                raton,
                &filaPropia,
                &columnaPropia
            );

        int sobreEnemigo =
            obtenerCasillaDesdePosicion(
                &graficoEnemigo,
                raton,
                &filaEnemiga,
                &columnaEnemiga
            );

        /* Permitir disparos de prueba */

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (sobreEnemigo)
            {
                ultimoResultado =
                    realizarDisparo(
                        &enemigo,
                        filaEnemiga,
                        columnaEnemiga
                    );

                hayResultado = 1;
            }
            else if (sobrePropio)
            {
                ultimoResultado =
                    realizarDisparo(
                        &propio,
                        filaPropia,
                        columnaPropia
                    );

                hayResultado = 1;
            }
        }

        BeginDrawing();

        ClearBackground(UI_FONDO);

        dibujarEncabezado(
            "GRAPHICAL SHOT TEST"
        );

        /* Tablero propio */

        dibujarTableroGrafico(
            &graficoPropio,
            "FLOTA PROPIA"
        );

        dibujarFlotaGrafica(
            &graficoPropio,
            &propio
        );

        dibujarDisparosGraficos(
            &graficoPropio,
            &propio
        );

        /* Tablero enemigo */

        dibujarTableroGrafico(
            &graficoEnemigo,
            "RADAR ENEMIGO"
        );

        dibujarDisparosGraficos(
            &graficoEnemigo,
            &enemigo
        );

        /* Seleccionar casillas validas */

        if (sobrePropio &&
            disparoValido(
                &propio,
                filaPropia,
                columnaPropia
            ))
        {
            dibujarCasillaSeleccionada(
                &graficoPropio,
                filaPropia,
                columnaPropia
            );
        }

        if (sobreEnemigo &&
            disparoValido(
                &enemigo,
                filaEnemiga,
                columnaEnemiga
            ))
        {
            dibujarCasillaSeleccionada(
                &graficoEnemigo,
                filaEnemiga,
                columnaEnemiga
            );
        }

        /* Informacion central */

        dibujarTextoCentrado(
            "ULTIMO DISPARO",
            640,
            260,
            16,
            UI_SECUNDARIO
        );

        if (hayResultado)
        {
            dibujarTextoCentrado(
                obtenerTextoResultado(
                    ultimoResultado
                ),
                640,
                290,
                18,
                obtenerColorResultado(
                    ultimoResultado
                )
            );
        }
        else
        {
            dibujarTextoCentrado(
                "SIN DISPAROS",
                640,
                290,
                18,
                UI_TEXTO
            );
        }

        dibujarTextoCentrado(
            "[R] REINICIAR",
            640,
            390,
            18,
            UI_PRINCIPAL
        );

        dibujarTextoCentrado(
            "CLIC PARA DISPARAR",
            640,
            440,
            16,
            UI_SECUNDARIO
        );

        dibujarPiePantalla();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}