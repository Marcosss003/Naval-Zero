#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>

#include "graphics/victoria_grafica.h"
#include "graphics/acciones_combate.h"

/* Buscar una casilla disponible */

static int buscarCasillaDisponible(
    const Tablero *tablero,
    int buscarBarco,
    int *fila,
    int *columna
)
{
    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            const Casilla *casilla =
                &tablero->casillas[f][c];

            if (casilla->disparada)
            {
                continue;
            }

            int contieneBarco =
                casilla->idBarco != SIN_BARCO;

            if (contieneBarco == buscarBarco)
            {
                *fila = f;
                *columna = c;

                return 1;
            }
        }
    }

    return 0;
}

/* Preparar una partida PvP */

static void prepararPartidaVictoria(
    Partida *partida,
    CombateGrafico *combate
)
{
    inicializarPartida(partida);

    configurarModoPartida(
        partida,
        MODO_PVP,
        IA_NORMAL
    );

    colocarBarcosAleatoriamente(
        &partida->jugadores[0].tablero
    );

    colocarBarcosAleatoriamente(
        &partida->jugadores[1].tablero
    );

    inicializarControlCombateGrafico(
        &combate->control,
        partida
    );
}

/* Simular una victoria real */

static void simularVictoria(
    Partida *partida,
    CombateGrafico *combate,
    int ganadorEsperado
)
{
    prepararPartidaVictoria(
        partida,
        combate
    );

    int turnos = 0;

    while (!partida->finalizada)
    {
        assert(turnos < 2 * TAM_TABLERO * TAM_TABLERO);

        assert(procesarAccionCombate(
            combate,
            partida,
            ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
        ));

        int atacante =
            partida->turnoActual;

        int defensor =
            1 - atacante;

        int fila = -1;
        int columna = -1;

        int buscarBarco =
            atacante == ganadorEsperado;

        assert(buscarCasillaDisponible(
            &partida->jugadores[defensor].tablero,
            buscarBarco,
            &fila,
            &columna
        ));

        assert(seleccionarObjetivoCombateGrafico(
            &combate->control,
            partida,
            fila,
            columna
        ));

        assert(procesarAccionCombate(
            combate,
            partida,
            ACCION_COMBATE_DISPARAR
        ));

        turnos++;

        if (!partida->finalizada)
        {
            assert(!victoriaGraficaVisible(
                &combate->control,
                partida
            ));

            assert(!combateListoParaResultados(
                &combate->control,
                partida
            ));

            assert(procesarAccionCombate(
                combate,
                partida,
                ACCION_COMBATE_CONTINUAR
            ));
        }
    }
}

/* Programa principal */

int main(void)
{
    srand(12345);

    Partida partida;
    CombateGrafico combate = {0};

    prepararPartidaVictoria(
        &partida,
        &combate
    );

    /* Prueba 1 */

    assert(!existeGanadorGrafico(&partida));

    assert(
        obtenerGanadorGrafico(&partida) ==
        SIN_GANADOR
    );

    printf("[OK] Partida sin ganador\n");

    /* Prueba 2 */

    assert(
        obtenerResultadoFinalGrafico(
            &partida,
            0
        ) == VICTORIA_GRAFICA_NINGUNA
    );

    printf("[OK] Resultado inicial neutro\n");

    /* Prueba 3 */

    assert(!victoriaGraficaVisible(
        &combate.control,
        &partida
    ));

    printf("[OK] Victoria inicial oculta\n");

    /* Prueba 4 */

    assert(!combateListoParaResultados(
        &combate.control,
        &partida
    ));

    printf("[OK] Transicion prematura bloqueada\n");

    /* Prueba 5 */

    partida.ganador = 0;

    assert(!existeGanadorGrafico(&partida));

    printf("[OK] Ganador prematuro rechazado\n");

    /* Prueba 6 */

    partida.finalizada = 1;
    partida.ganador = SIN_GANADOR;

    assert(!existeGanadorGrafico(&partida));

    partida.ganador = NUM_JUGADORES;

    assert(!existeGanadorGrafico(&partida));

    printf("[OK] Ganadores invalidos rechazados\n");

    /* Prueba 7 */

    simularVictoria(
        &partida,
        &combate,
        0
    );

    assert(existeGanadorGrafico(&partida));
    assert(obtenerGanadorGrafico(&partida) == 0);

    printf("[OK] Victoria real del jugador 1\n");

    /* Prueba 8 */

    assert(
        contarBarcosHundidos(
            &partida.jugadores[1].tablero
        ) == NUM_BARCOS
    );

    assert(partida.jugadores[0].disparos == 16);
    assert(partida.jugadores[0].aciertos == 16);

    printf("[OK] Flota enemiga destruida\n");

    /* Prueba 9 */

    assert(
        combate.control.ultimoResultado ==
        RESULTADO_HUNDIMIENTO
    );

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    );

    assert(combate.control.jugadorVisible == 0);

    printf("[OK] Ultimo hundimiento conservado\n");

    /* Prueba 10 */

    assert(victoriaGraficaVisible(
        &combate.control,
        &partida
    ));

    printf("[OK] Victoria visible\n");

    /* Prueba 11 */

    assert(
        obtenerResultadoFinalGrafico(
            &partida,
            0
        ) == VICTORIA_GRAFICA_VICTORIA
    );

    assert(
        obtenerResultadoFinalGrafico(
            &partida,
            1
        ) == VICTORIA_GRAFICA_DERROTA
    );

    printf("[OK] Victoria y derrota diferenciadas\n");

    /* Prueba 12 */

    assert(!combateListoParaResultados(
        &combate.control,
        &partida
    ));

    printf("[OK] Espera de confirmacion final\n");

    /* Prueba 13 */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_DISPARAR
    ));

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_ABANDONAR
    ));

    assert(partida.jugadores[0].disparos == 16);

    printf("[OK] Victoria protegida\n");

    /* Prueba 14 */

    assert(procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONTINUAR
    ));

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_FINALIZADO
    );

    assert(combateListoParaResultados(
        &combate.control,
        &partida
    ));

    assert(!victoriaGraficaVisible(
        &combate.control,
        &partida
    ));

    printf("[OK] Transicion final autorizada\n");

    /* Prueba 15 */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONTINUAR
    ));

    printf("[OK] Confirmacion duplicada bloqueada\n");

    /* Prueba 16 */

    simularVictoria(
        &partida,
        &combate,
        1
    );

    assert(obtenerGanadorGrafico(&partida) == 1);

    assert(
        obtenerResultadoFinalGrafico(
            &partida,
            1
        ) == VICTORIA_GRAFICA_VICTORIA
    );

    assert(victoriaGraficaVisible(
        &combate.control,
        &partida
    ));

    printf("[OK] Victoria real del jugador 2\n");

    /* Prueba 17 */

    assert(
        obtenerResultadoFinalGrafico(
            &partida,
            -1
        ) == VICTORIA_GRAFICA_NINGUNA
    );

    assert(
        obtenerResultadoFinalGrafico(
            &partida,
            NUM_JUGADORES
        ) == VICTORIA_GRAFICA_NINGUNA
    );

    printf("[OK] Perspectivas invalidas protegidas\n");

    /* Prueba 18 */

    prepararPartidaVictoria(
        &partida,
        &combate
    );

    assert(procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_ABANDONAR
    ));

    assert(!existeGanadorGrafico(&partida));

    assert(!combateListoParaResultados(
        &combate.control,
        &partida
    ));

    printf("[OK] Cancelacion sin ganador\n");

    /* Prueba 19 */

    assert(!existeGanadorGrafico(NULL));

    assert(
        obtenerGanadorGrafico(NULL) ==
        SIN_GANADOR
    );

    assert(!victoriaGraficaVisible(
        NULL,
        &partida
    ));

    assert(!victoriaGraficaVisible(
        &combate.control,
        NULL
    ));

    assert(!combateListoParaResultados(
        NULL,
        &partida
    ));

    assert(!combateListoParaResultados(
        &combate.control,
        NULL
    ));

    printf("[OK] Punteros nulos protegidos\n");

    /* Prueba 20 */

    for (int i = 0; i < 100; i++)
    {
        int ganadorEsperado = i % 2;

        simularVictoria(
            &partida,
            &combate,
            ganadorEsperado
        );

        assert(
            obtenerGanadorGrafico(&partida) ==
            ganadorEsperado
        );

        assert(victoriaGraficaVisible(
            &combate.control,
            &partida
        ));

        assert(procesarAccionCombate(
            &combate,
            &partida,
            ACCION_COMBATE_CONTINUAR
        ));

        assert(combateListoParaResultados(
            &combate.control,
            &partida
        ));
    }

    printf("[OK] 100 victorias simuladas\n");

    printf("\n====================================\n");
    printf("RESULTADO: 20/20 PRUEBAS\n");
    printf("SIMULACIONES ADICIONALES: 100/100\n");
    printf("DETECCION DE VICTORIA SUPERADA\n");
    printf("====================================\n");

    return 0;
}