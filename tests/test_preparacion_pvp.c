#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#include "raylib.h"

#include "graphics/graficos.h"
#include "ui/ui.h"
#include "graphics/preparacion_grafica.h"

/* Contar las casillas ocupadas */

static int contarCasillasOcupadas(
    const Tablero *tablero
)
{
    int ocupadas = 0;

    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            if (tablero->casillas[f][c].idBarco
                != SIN_BARCO)
            {
                ocupadas++;
            }
        }
    }

    return ocupadas;
}

/* Comparar dos tableros */

static void verificarTableroConservado(
    const Tablero *original,
    const Tablero *actual
)
{
    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            assert(
                original->casillas[f][c].idBarco ==
                actual->casillas[f][c].idBarco
            );

            assert(
                original->casillas[f][c].disparada ==
                actual->casillas[f][c].disparada
            );
        }
    }

    for (int i = 0; i < NUM_BARCOS; i++)
    {
        const Barco *a =
            &original->barcos[i];

        const Barco *b =
            &actual->barcos[i];

        assert(a->id == b->id);
        assert(a->tipo == b->tipo);
        assert(a->longitud == b->longitud);
        assert(a->fila == b->fila);
        assert(a->columna == b->columna);
        assert(a->orientacion == b->orientacion);
        assert(a->impactos == b->impactos);
    }
}

/* Verificar la partida preparada */

static void verificarPartidaPvP(
    const Partida *partida
)
{
    assert(partida->modo == MODO_PVP);

    assert(partida->turnoActual == 0);

    assert(partida->ganador == SIN_GANADOR);

    assert(!partida->finalizada);

    for (int i = 0; i < NUM_JUGADORES; i++)
    {
        const Jugador *jugador =
            &partida->jugadores[i];

        assert(jugador->tipo == JUGADOR_HUMANO);

        assert(contarCasillasOcupadas(
            &jugador->tablero
        ) == 16);

        assert(jugador->disparos == 0);
        assert(jugador->aciertos == 0);
        assert(jugador->fallos == 0);

        for (int j = 0; j < NUM_BARCOS; j++)
        {
            assert(coordenadasValidas(
                jugador->tablero.barcos[j].fila,
                jugador->tablero.barcos[j].columna
            ));

            assert(
                jugador->tablero.barcos[j].impactos == 0
            );
        }
    }

    printf("\n[OK] PARTIDA PVP PREPARADA\n");
    printf("Jugador 1: 6/6 barcos\n");
    printf("Jugador 2: 6/6 barcos\n");
    printf("Flota del jugador 1 conservada\n");
    printf("Turno inicial: Jugador 1\n");
    printf("Estadisticas inicializadas\n");
}

/* Ventana de pruebas PvP */

int main(void)
{
    srand((unsigned int)time(NULL));

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO - PvP Preparation Test"
    );

    SetTargetFPS(FPS_OBJETIVO);

    Partida partida;

    PreparacionGrafica preparacion;

    Tablero copiaJugador1 = {0};

    int copiaDisponible = 0;

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVP,
        IA_NORMAL
    );

    while (!WindowShouldClose())
    {
        switch (preparacion.estado)
        {
            case PREPARACION_EN_CURSO:
            {
                int indice =
                    preparacion.jugadorActual;

                BeginDrawing();

                AccionColocacion accion =
                    dibujarColocacionGrafica(
                        &preparacion.colocacion,
                        &partida.jugadores[indice].tablero,
                        partida.jugadores[indice].id
                    );

                EndDrawing();

                procesarPreparacionGrafica(
                    &preparacion,
                    &partida,
                    accion
                );

                if (preparacion.estado ==
                    PREPARACION_PRIVACIDAD)
                {
                    copiaJugador1 =
                        partida.jugadores[0].tablero;

                    copiaDisponible = 1;

                    assert(contarCasillasOcupadas(
                        &copiaJugador1
                    ) == 16);

                    assert(contarCasillasOcupadas(
                        &partida.jugadores[1].tablero
                    ) == 0);

                    printf(
                        "\n[OK] JUGADOR 1 PREPARADO\n"
                    );

                    printf(
                        "[OK] PRIVACIDAD ACTIVADA\n"
                    );
                }

                if (copiaDisponible)
                {
                    verificarTableroConservado(
                        &copiaJugador1,
                        &partida.jugadores[0].tablero
                    );
                }

                if (preparacion.estado ==
                    PREPARACION_COMPLETADA)
                {
                    assert(copiaDisponible);

                    verificarPartidaPvP(
                        &partida
                    );
                }

                break;
            }

            case PREPARACION_PRIVACIDAD:
            {
                BeginDrawing();

                AccionPrivacidad accion =
                    dibujarPrivacidadGrafica(
                        2,
                        "El jugador anterior ha terminado su despliegue."
                    );

                EndDrawing();

                procesarPrivacidadPreparacion(
                    &preparacion,
                    &partida,
                    accion
                );

                assert(copiaDisponible);

                verificarTableroConservado(
                    &copiaJugador1,
                    &partida.jugadores[0].tablero
                );

                if (preparacion.estado ==
                    PREPARACION_EN_CURSO)
                {
                    assert(
                        preparacion.jugadorActual == 1
                    );

                    assert(
                        preparacion.colocacion.control
                        .barcosColocados == 0
                    );

                    assert(contarCasillasOcupadas(
                        &partida.jugadores[1].tablero
                    ) == 0);

                    printf(
                        "[OK] JUGADOR 2 AUTORIZADO\n"
                    );
                }

                break;
            }

            case PREPARACION_COMPLETADA:
            case PREPARACION_CANCELADA:
            {
                BeginDrawing();

                ClearBackground(UI_FONDO);

                dibujarEncabezado(
                    "PVP - INTEGRATION TEST"
                );

                if (preparacion.estado ==
                    PREPARACION_COMPLETADA)
                {
                    dibujarTextoCentrado(
                        "PARTIDA PREPARADA",
                        640,
                        220,
                        36,
                        UI_PRINCIPAL
                    );

                    dibujarTextoCentrado(
                        "JUGADOR 1: 6/6 BARCOS",
                        640,
                        290,
                        24,
                        UI_TEXTO
                    );

                    dibujarTextoCentrado(
                        "JUGADOR 2: 6/6 BARCOS",
                        640,
                        335,
                        24,
                        UI_TEXTO
                    );

                    dibujarTextoCentrado(
                        "AMBAS FLOTAS OCULTAS",
                        640,
                        390,
                        20,
                        UI_PRINCIPAL
                    );
                }
                else
                {
                    dibujarTextoCentrado(
                        "PARTIDA CANCELADA",
                        640,
                        280,
                        32,
                        UI_PELIGRO
                    );
                }

                Rectangle botonNueva =
                {
                    420,
                    490,
                    440,
                    60
                };

                int nuevaPartida =
                    dibujarBoton(
                        botonNueva,
                        "NUEVA PARTIDA",
                        1
                    );

                dibujarPiePantalla();

                EndDrawing();

                if (nuevaPartida)
                {
                    copiaDisponible = 0;

                    iniciarPreparacionGrafica(
                        &preparacion,
                        &partida,
                        MODO_PVP,
                        IA_NORMAL
                    );
                }

                break;
            }
        }
    }

    CloseWindow();

    return 0;
}