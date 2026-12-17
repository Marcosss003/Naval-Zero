#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#include "raylib.h"

#include "graphics/graficos.h"
#include "ui/ui.h"
#include "graphics/preparacion_grafica.h"

/* Obtener el nombre de la dificultad */

static const char *nombreDificultad(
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

/* Verificar el estado final de la partida */

static void verificarPartida(
    const Partida *partida,
    DificultadIA dificultad
)
{
    assert(partida->modo == MODO_PVE);

    assert(partida->jugadores[0].tipo
           == JUGADOR_HUMANO);

    assert(partida->jugadores[1].tipo
           == JUGADOR_IA);

    assert(partida->ia.dificultad
           == dificultad);

    assert(partida->turnoActual == 0);

    assert(partida->ganador == SIN_GANADOR);

    assert(!partida->finalizada);

    for (int i = 0; i < NUM_JUGADORES; i++)
    {
        const Jugador *jugador =
            &partida->jugadores[i];

        assert(contarCasillasOcupadas(
            &jugador->tablero
        ) == 16);

        assert(jugador->disparos == 0);
        assert(jugador->aciertos == 0);
        assert(jugador->fallos == 0);

        for (int j = 0; j < NUM_BARCOS; j++)
        {
            const Barco *barco =
                &jugador->tablero.barcos[j];

            assert(coordenadasValidas(
                barco->fila,
                barco->columna
            ));

            assert(barco->impactos == 0);
        }
    }

    printf("\n[OK] PARTIDA PVE PREPARADA\n");

    printf("Dificultad: %s\n",
        nombreDificultad(dificultad));

    printf("Flota humana: 6/6\n");
    printf("Flota enemiga: 6/6\n");
    printf("Turno inicial: Jugador 1\n");
    printf("Estadisticas inicializadas\n");
    printf("Partida lista para el combate\n");
}

/* Ventana de pruebas de integracion PvE */

int main(void)
{
    srand((unsigned int)time(NULL));

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO - PvE Preparation Test"
    );

    SetTargetFPS(FPS_OBJETIVO);

    Partida partida;

    PreparacionGrafica preparacion;

    DificultadIA dificultad = IA_NORMAL;

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVE,
        dificultad
    );

    while (!WindowShouldClose())
    {
        if (preparacion.estado ==
            PREPARACION_EN_CURSO)
        {
            BeginDrawing();

            AccionColocacion accion =
                dibujarColocacionGrafica(
                    &preparacion.colocacion,
                    &partida.jugadores[0].tablero,
                    partida.jugadores[0].id
                );

            EndDrawing();

            procesarPreparacionGrafica(
                &preparacion,
                &partida,
                accion
            );

            if (preparacion.estado ==
                PREPARACION_COMPLETADA)
            {
                verificarPartida(
                    &partida,
                    dificultad
                );
            }
        }
        else
        {
            BeginDrawing();

            ClearBackground(UI_FONDO);

            dibujarEncabezado(
                "PVE - INTEGRATION TEST"
            );

            if (preparacion.estado ==
                PREPARACION_COMPLETADA)
            {
                dibujarTextoCentrado(
                    "PARTIDA PREPARADA",
                    640,
                    200,
                    36,
                    UI_PRINCIPAL
                );

                dibujarTextoCentrado(
                    TextFormat(
                        "DIFICULTAD: %s",
                        nombreDificultad(
                            partida.ia.dificultad
                        )
                    ),
                    640,
                    255,
                    24,
                    UI_TEXTO
                );

                dibujarTextoCentrado(
                    "FLOTA HUMANA: 6/6",
                    640,
                    310,
                    22,
                    UI_PRINCIPAL
                );

                dibujarTextoCentrado(
                    "FLOTA ENEMIGA: 6/6 - OCULTA",
                    640,
                    350,
                    22,
                    UI_PRINCIPAL
                );

                dibujarTextoCentrado(
                    "TURNO INICIAL: JUGADOR 1",
                    640,
                    390,
                    20,
                    UI_SECUNDARIO
                );
            }
            else
            {
                dibujarTextoCentrado(
                    "PREPARACION CANCELADA",
                    640,
                    260,
                    32,
                    UI_PELIGRO
                );
            }

            dibujarTextoCentrado(
                "1 - FACIL | 2 - NORMAL | 3 - DIFICIL",
                640,
                480,
                22,
                UI_TEXTO
            );

            dibujarTextoCentrado(
                "Selecciona una dificultad para probar otra partida",
                640,
                525,
                18,
                UI_SECUNDARIO
            );

            dibujarPiePantalla();

            EndDrawing();

            int nuevaPartida = 0;

            if (IsKeyPressed(KEY_ONE))
            {
                dificultad = IA_FACIL;
                nuevaPartida = 1;
            }
            else if (IsKeyPressed(KEY_TWO))
            {
                dificultad = IA_NORMAL;
                nuevaPartida = 1;
            }
            else if (IsKeyPressed(KEY_THREE))
            {
                dificultad = IA_DIFICIL;
                nuevaPartida = 1;
            }

            if (nuevaPartida)
            {
                iniciarPreparacionGrafica(
                    &preparacion,
                    &partida,
                    MODO_PVE,
                    dificultad
                );
            }
        }
    }

    CloseWindow();

    return 0;
}