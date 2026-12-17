#include <stdio.h>
#include <stddef.h>
#include <assert.h>

#include "graphics/acciones_combate.h"

int main(void)
{
    Partida partida;

    inicializarPartida(&partida);

    configurarModoPartida(
        &partida,
        MODO_PVP,
        IA_NORMAL
    );

    colocarBarcosAleatoriamente(
        &partida.jugadores[0].tablero
    );

    colocarBarcosAleatoriamente(
        &partida.jugadores[1].tablero
    );

    CombateGrafico combate = {0};

    inicializarControlCombateGrafico(
        &combate.control,
        &partida
    );

    /* Comprobar la privacidad inicial */

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_PRIVACIDAD
    );

    printf("[OK] Privacidad inicial\n");

    /* Bloquear disparos durante la privacidad */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_DISPARAR
    ));

    assert(partida.jugadores[0].disparos == 0);

    printf("[OK] Disparo bloqueado\n");

    /* Confirmar la privacidad */

    assert(confirmarPrivacidadCombateGrafico(
        &combate.control,
        &partida
    ));

    printf("[OK] Turno humano habilitado\n");

    /* Buscar una casilla de agua */

    int fila = -1;
    int columna = -1;

    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            if (
                partida.jugadores[1]
                    .tablero.casillas[f][c].idBarco
                == SIN_BARCO
            )
            {
                fila = f;
                columna = c;

                break;
            }
        }

        if (fila != -1)
        {
            break;
        }
    }

    assert(coordenadasValidas(fila, columna));

    /* Seleccionar el objetivo */

    assert(seleccionarObjetivoCombateGrafico(
        &combate.control,
        &partida,
        fila,
        columna
    ));

    printf("[OK] Objetivo seleccionado\n");

    /* Ejecutar un disparo real */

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
        partida.jugadores[1]
            .tablero.casillas[fila][columna].disparada
    );

    printf("[OK] Disparo real ejecutado\n");

    /* Comprobar las estadisticas */

    assert(partida.jugadores[0].disparos == 1);
    assert(partida.jugadores[0].aciertos == 0);
    assert(partida.jugadores[0].fallos == 1);

    printf("[OK] Estadisticas actualizadas\n");

    /* Comprobar turno y perspectiva */

    assert(partida.turnoActual == 1);
    assert(combate.control.jugadorVisible == 0);

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    );

    printf("[OK] Turno y perspectiva independientes\n");

    /* Impedir un segundo disparo */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_DISPARAR
    ));

    assert(partida.jugadores[0].disparos == 1);

    printf("[OK] Segundo disparo bloqueado\n");

    /* Continuar hacia la privacidad */

    assert(procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONTINUAR
    ));

    assert(
        combate.control.estado ==
        COMBATE_GRAFICO_PRIVACIDAD
    );

    assert(combate.control.jugadorVisible == -1);

    printf("[OK] Transicion a privacidad\n");

    /* Confirmar el turno del jugador 2 */

    assert(confirmarPrivacidadCombateGrafico(
        &combate.control,
        &partida
    ));

    assert(combate.control.jugadorVisible == 1);

    printf("[OK] Perspectiva del jugador 2\n");

    /* Comprobar una accion vacia */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_NINGUNA
    ));

    assert(partida.turnoActual == 1);

    printf("[OK] Accion vacia ignorada\n");

    /* Cancelar el combate */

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
    assert(!partida.finalizada);

    printf("[OK] Combate cancelado\n");

    /* Bloquear acciones posteriores */

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_DISPARAR
    ));

    assert(!procesarAccionCombate(
        &combate,
        &partida,
        ACCION_COMBATE_CONTINUAR
    ));

    printf("[OK] Combate cancelado protegido\n");

    /* Comprobar punteros nulos */

    assert(!procesarAccionCombate(
        NULL,
        &partida,
        ACCION_COMBATE_DISPARAR
    ));

    assert(!procesarAccionCombate(
        &combate,
        NULL,
        ACCION_COMBATE_DISPARAR
    ));

    printf("[OK] Punteros nulos protegidos\n");

    printf("\n====================================\n");
    printf("RESULTADO: 14/14 COMPROBACIONES\n");
    printf("INTEGRACION FUNCIONAL SUPERADA\n");
    printf("====================================\n");

    return 0;
}