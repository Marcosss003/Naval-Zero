#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "graphics/acciones_combate.h"

/* Buscar una casilla de agua sin disparar */

static int buscarAguaDisponible(
    const Tablero *tablero,
    int *fila,
    int *columna
)
{
    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            if (
                tablero->casillas[f][c].idBarco
                    == SIN_BARCO &&
                !tablero->casillas[f][c].disparada
            )
            {
                *fila = f;
                *columna = c;

                return 1;
            }
        }
    }

    return 0;
}

/* Preparar una partida para las pruebas */

static void prepararPartidaPrueba(
    Partida *partida,
    CombateGrafico *combate,
    ModoJuego modo
)
{
    inicializarPartida(partida);

    configurarModoPartida(
        partida,
        modo,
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

/* Programa principal de pruebas */

int main(void)
{
    srand(12345);

    Partida partida;
    CombateGrafico combate = {0};

    prepararPartidaPrueba(
        &partida,
        &combate,
        MODO_PVP
    );

    /* Prueba 1: privacidad inicial */

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_PRIVACIDAD
    );

    assert(combate.control.jugadorVisible == -1);
    assert(partida.turnoActual == 0);

    printf("[OK] Privacidad inicial\n");

    /* Prueba 2: disparos bloqueados */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_DISPARAR
    ));

    assert(partida.jugadores[0].disparos == 0);
    assert(partida.jugadores[1].disparos == 0);

    printf("[OK] Disparos bloqueados\n");

    /* Prueba 3: continuar no evita la privacidad */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONTINUAR
    ));

    assert(combate.control.jugadorVisible == -1);

    printf("[OK] Privacidad obligatoria\n");

    /* Prueba 4: seleccion bloqueada */

    assert(!seleccionarObjetivoCombateGrafico(
        &combate.control,
        &partida,
        0,
        0
    ));

    printf("[OK] Seleccion bloqueada\n");

    /* Prueba 5: confirmar privacidad */

    assert(procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
    ));

    assert(combate.control.jugadorVisible == 0);

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_ESPERANDO_DISPARO
    );

    printf("[OK] Confirmacion correcta\n");

    /* Prueba 6: impedir confirmacion duplicada */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
    ));

    assert(partida.turnoActual == 0);

    printf("[OK] Confirmacion duplicada bloqueada\n");

    /* Prueba 7: simular 100 turnos consecutivos */

    for (int turno = 0; turno < 100; turno++)
    {
        int atacante =
            partida.turnoActual;

        int defensor =
            1 - atacante;

        assert(
            combate.control.jugadorVisible ==
            atacante
        );

        int fila = -1;
        int columna = -1;

        assert(buscarAguaDisponible(
            &partida.jugadores[defensor].tablero,
            &fila,
            &columna
        ));

        assert(seleccionarObjetivoCombateGrafico(
            &combate.control,
            &partida,
            fila,
            columna
        ));

        assert(procesarAccionCombate(
            &combate,
            &partida,
            ACCION_COMBATE_DISPARAR
        ));

        assert(
            combate.control.ultimoResultado ==
            RESULTADO_AGUA
        );

        assert(
            combate.control.estado ==
            COMBATE_GRAFICO_MOSTRANDO_RESULTADO
        );

        assert(
            combate.control.jugadorVisible ==
            atacante
        );

        assert(
            partida.turnoActual ==
            defensor
        );

        assert(!procesarAccionCombate(
            &combate,
            &partida,
            ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
        ));

        assert(procesarAccionCombate(
            &combate,
            &partida,
            ACCION_COMBATE_CONTINUAR
        ));

        assert(
            combate.control.estado ==
            COMBATE_GRAFICO_PRIVACIDAD
        );

        assert(
            combate.control.jugadorVisible == -1
        );

        assert(!procesarAccionCombate(
            &combate,
            &partida,
            ACCION_COMBATE_DISPARAR
        ));

        assert(procesarAccionCombate(
            &combate,
            &partida,
            ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
        ));

        assert(
            combate.control.jugadorVisible ==
            defensor
        );

        assert(
            combate.control.estado ==
            COMBATE_GRAFICO_ESPERANDO_DISPARO
        );

        assert(!partida.finalizada);
    }

    printf("[OK] 100 turnos consecutivos\n");

    /* Prueba 8: estadisticas independientes */

    assert(partida.jugadores[0].disparos == 50);
    assert(partida.jugadores[1].disparos == 50);

    assert(partida.jugadores[0].fallos == 50);
    assert(partida.jugadores[1].fallos == 50);

    assert(partida.jugadores[0].aciertos == 0);
    assert(partida.jugadores[1].aciertos == 0);

    printf("[OK] Estadisticas independientes\n");

    /* Prueba 9: turno correcto tras 100 disparos */

    assert(partida.turnoActual == 0);
    assert(combate.control.jugadorVisible == 0);

    printf("[OK] Alternancia correcta\n");

    /* Prueba 10: cancelar durante privacidad */

    prepararPartidaPrueba(
        &partida,
        &combate,
        MODO_PVP
    );

    assert(procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_ABANDONAR
    ));

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_CANCELADO
    );

    assert(combate.control.jugadorVisible == -1);
    assert(partida.ganador == SIN_GANADOR);

    printf("[OK] Cancelacion durante privacidad\n");

    /* Prueba 11: impedir reactivar partida cancelada */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
    ));

    printf("[OK] Cancelacion protegida\n");

    /* Prueba 12: reiniciar una partida PvP */

    prepararPartidaPrueba(
        &partida,
        &combate,
        MODO_PVP
    );

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_PRIVACIDAD
    );

    assert(combate.control.jugadorVisible == -1);
    assert(partida.jugadores[0].disparos == 0);
    assert(partida.jugadores[1].disparos == 0);

    printf("[OK] Nueva partida protegida\n");

    /* Prueba 13: privacidad no necesaria en PvE */

    prepararPartidaPrueba(
        &partida,
        &combate,
        MODO_PVE
    );

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_ESPERANDO_DISPARO
    );

    assert(combate.control.jugadorVisible == 0);

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
    ));

    printf("[OK] Privacidad exclusiva de PvP\n");

    /* Prueba 14: bloquear confirmacion tras victoria */

    prepararPartidaPrueba(
        &partida,
        &combate,
        MODO_PVP
    );

    partida.finalizada = 1;
    partida.ganador = 0;

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
    ));

    printf("[OK] Partida finalizada protegida\n");

    /* Prueba 15: proteger punteros nulos */

    assert(!procesarAccionCombate(
        NULL,
        &partida,
        ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
    ));

    assert(!procesarAccionCombate(
        &combate,
        NULL,
        ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
    ));

    printf("[OK] Punteros nulos protegidos\n");

    printf("\n====================================\n");
    printf("RESULTADO: 15/15 PRUEBAS\n");
    printf("TURNOS SIMULADOS: 100/100\n");
    printf("PROTOCOLO DE PRIVACIDAD SUPERADO\n");
    printf("====================================\n");

    return 0;
}