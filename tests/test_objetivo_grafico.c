#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>

#include "graphics/objetivo_grafico.h"

static int pruebasSuperadas = 0;

/* Registrar una prueba superada */

static void pruebaSuperada(const char *nombre)
{
    pruebasSuperadas++;

    printf(
        "[OK] %d - %s\n",
        pruebasSuperadas,
        nombre
    );
}

/* Preparar una partida de prueba */

static void prepararPartida(
    Partida *partida,
    ControlCombateGrafico *control,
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
        control,
        partida
    );
}

/* Programa principal */

int main(void)
{
    srand(12345);

    Partida partida;
    ControlCombateGrafico control;
    TableroGrafico grafico;

    prepararPartida(
        &partida,
        &control,
        MODO_PVP
    );

    inicializarTableroGrafico(
        &grafico,
        768,
        215,
        36
    );

    /* Prueba 1 */

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 233}
    ));

    pruebaSuperada("Objetivo bloqueado en privacidad");

    assert(confirmarPrivacidadCombateGrafico(
        &control,
        &partida
    ));

    /* Prueba 2 */

    assert(actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 233}
    ));

    assert(control.filaObjetivo == 0);
    assert(control.columnaObjetivo == 0);

    pruebaSuperada("Seleccion de A1");

    /* Prueba 3 */

    assert(actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){1182, 629}
    ));

    assert(control.filaObjetivo == 11);
    assert(control.columnaObjetivo == 11);

    pruebaSuperada("Seleccion de L12");

    /* Prueba 4 */

    assert(actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){1038, 377}
    ));

    assert(control.filaObjetivo == 4);
    assert(control.columnaObjetivo == 7);

    pruebaSuperada("Seleccion de E8");

    /* Prueba 5 */

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){767, 233}
    ));

    pruebaSuperada("Limite izquierdo");

    /* Prueba 6 */

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){1200, 233}
    ));

    pruebaSuperada("Limite derecho");

    /* Prueba 7 */

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 214}
    ));

    pruebaSuperada("Limite superior");

    /* Prueba 8 */

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 647}
    ));

    pruebaSuperada("Limite inferior");

    /* Prueba 9 */

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){640, 400}
    ));

    pruebaSuperada("Panel central excluido");

    /* Prueba 10 */

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){98, 233}
    ));

    pruebaSuperada("Flota propia excluida");

    /* Prueba 11 */

    assert(actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 233}
    ));

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){0, 0}
    ));

    assert(control.filaObjetivo == -1);
    assert(control.columnaObjetivo == -1);

    pruebaSuperada("Limpieza del objetivo");

    /* Prueba 12 */

    partida.jugadores[1]
        .tablero.casillas[0][0].disparada = 1;

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 233}
    ));

    pruebaSuperada("Disparo repetido bloqueado");

    /* Prueba 13 */

    assert(!actualizarObjetivoGrafico(
        NULL,
        &partida,
        &grafico,
        (Vector2){786, 233}
    ));

    pruebaSuperada("Control nulo protegido");

    /* Prueba 14 */

    assert(!actualizarObjetivoGrafico(
        &control,
        NULL,
        &grafico,
        (Vector2){786, 233}
    ));

    pruebaSuperada("Partida nula protegida");

    /* Prueba 15 */

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        NULL,
        (Vector2){786, 233}
    ));

    pruebaSuperada("Tablero grafico nulo protegido");

    /* Prueba 16 */

    control.estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){822, 233}
    ));

    pruebaSuperada("Seleccion bloqueada durante resultado");

    /* Prueba 17 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE
    );

    partida.turnoActual = 1;

    inicializarControlCombateGrafico(
        &control,
        &partida
    );

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 233}
    ));

    pruebaSuperada("Seleccion bloqueada durante turno IA");

    /* Prueba 18 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE
    );

    partida.finalizada = 1;
    partida.ganador = 0;

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 233}
    ));

    pruebaSuperada("Partida finalizada protegida");

    /* Prueba 19 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE
    );

    cancelarCombateGrafico(&control);

    assert(!actualizarObjetivoGrafico(
        &control,
        &partida,
        &grafico,
        (Vector2){786, 233}
    ));

    pruebaSuperada("Partida cancelada protegida");

    /* Prueba 20 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE
    );

    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            Vector2 posicion =
            {
                grafico.x +
                    c * grafico.tamCasilla +
                    grafico.tamCasilla / 2.0f,

                grafico.y +
                    f * grafico.tamCasilla +
                    grafico.tamCasilla / 2.0f
            };

            assert(actualizarObjetivoGrafico(
                &control,
                &partida,
                &grafico,
                posicion
            ));

            assert(control.filaObjetivo == f);
            assert(control.columnaObjetivo == c);

            assert(
                !partida.jugadores[1]
                    .tablero.casillas[f][c].disparada
            );
        }
    }

    assert(partida.jugadores[0].disparos == 0);
    assert(partida.jugadores[1].disparos == 0);

    pruebaSuperada("144 objetivos y seleccion sin disparos");

    assert(pruebasSuperadas == 20);

    printf("\n====================================\n");
    printf("RESULTADO: %d/20 PRUEBAS\n", pruebasSuperadas);
    printf("CASILLAS VERIFICADAS: 144/144\n");
    printf("SELECCION DE OBJETIVOS SUPERADA\n");
    printf("====================================\n");

    return 0;
}