#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>

#include "graphics/control_combate_grafico.h"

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

/* Preparar una partida completa */

static void prepararPartida(
    Partida *partida,
    ControlCombateGrafico *control,
    ModoJuego modo,
    DificultadIA dificultad
)
{
    inicializarPartida(partida);

    configurarModoPartida(
        partida,
        modo,
        dificultad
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

/* Buscar una casilla de agua disponible */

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

/* Ejecutar un disparo humano al agua */

static void dispararHumanoAlAgua(
    ControlCombateGrafico *control,
    Partida *partida
)
{
    int fila;
    int columna;

    assert(buscarAguaDisponible(
        &partida->jugadores[1].tablero,
        &fila,
        &columna
    ));

    assert(seleccionarObjetivoCombateGrafico(
        control,
        partida,
        fila,
        columna
    ));

    assert(
        ejecutarDisparoCombateGrafico(
            control,
            partida
        ) == RESULTADO_AGUA
    );
}

/* Contar las casillas disparadas de un tablero */

static int contarCasillasDisparadas(
    const Tablero *tablero
)
{
    int cantidad = 0;

    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            if (tablero->casillas[f][c].disparada)
            {
                cantidad++;
            }
        }
    }

    return cantidad;
}

/* Comprobar la coherencia de las estadisticas */

static void verificarEstadisticas(
    const Partida *partida
)
{
    const Jugador *humano =
        &partida->jugadores[0];

    const Jugador *ordenador =
        &partida->jugadores[1];

    assert(
        humano->disparos ==
        humano->aciertos + humano->fallos
    );

    assert(
        ordenador->disparos ==
        ordenador->aciertos + ordenador->fallos
    );

    assert(
        ordenador->disparos ==
        partida->ia.disparos
    );

    assert(
        ordenador->aciertos ==
        partida->ia.aciertos
    );

    assert(
        ordenador->fallos ==
        partida->ia.fallos
    );

    assert(
        humano->disparos ==
        contarCasillasDisparadas(
            &ordenador->tablero
        )
    );

    assert(
        ordenador->disparos ==
        contarCasillasDisparadas(
            &humano->tablero
        )
    );

    assert(
        partida->ia.barcosHundidos ==
        contarBarcosHundidos(
            &humano->tablero
        )
    );
}

/* Simular una derrota humana completa */

static int simularDerrotaHumana(
    DificultadIA dificultad
)
{
    Partida partida;
    ControlCombateGrafico control;

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        dificultad
    );

    int ataquesIA = 0;

    while (!partida.finalizada)
    {
        int fila;
        int columna;

        assert(ataquesIA < 144);

        assert(control.jugadorVisible == 0);

        assert(
            control.estado ==
            COMBATE_GRAFICO_ESPERANDO_DISPARO
        );

        /* Priorizar el agua para retrasar
           la victoria del jugador humano */

        if (!buscarAguaDisponible(
            &partida.jugadores[1].tablero,
            &fila,
            &columna
        ))
        {
            int encontrado = 0;

            for (
                int f = 0;
                f < TAM_TABLERO && !encontrado;
                f++
            )
            {
                for (
                    int c = 0;
                    c < TAM_TABLERO && !encontrado;
                    c++
                )
                {
                    if (
                        !partida.jugadores[1]
                            .tablero.casillas[f][c]
                            .disparada
                    )
                    {
                        fila = f;
                        columna = c;

                        encontrado = 1;
                    }
                }
            }

            assert(encontrado);
        }

        assert(seleccionarObjetivoCombateGrafico(
            &control,
            &partida,
            fila,
            columna
        ));

        assert(
            ejecutarDisparoCombateGrafico(
                &control,
                &partida
            ) != DISPARO_INVALIDO
        );

        assert(control.jugadorVisible == 0);

        assert(continuarCombateGrafico(
            &control,
            &partida
        ));

        if (partida.finalizada)
        {
            break;
        }

        assert(puedeDispararIACombateGrafico(
            &control,
            &partida
        ));

        int disparosAnteriores =
            partida.jugadores[1].disparos;

        ResultadoDisparo resultado =
            ejecutarDisparoIACombateGrafico(
                &control,
                &partida
            );

        assert(resultado != DISPARO_INVALIDO);

        ataquesIA++;

        assert(
            partida.jugadores[1].disparos ==
            disparosAnteriores + 1
        );

        assert(control.jugadorVisible == 0);
        assert(control.ultimoAtacante == 1);
        assert(control.hayResultado);

        assert(
            control.ultimoResultado == resultado
        );

        assert(coordenadasValidas(
            control.ultimaFila,
            control.ultimaColumna
        ));

        assert(
            partida.jugadores[0]
                .tablero.casillas
                [control.ultimaFila]
                [control.ultimaColumna]
                .disparada
        );

        assert(
            control.estado ==
            COMBATE_GRAFICO_MOSTRANDO_RESULTADO
        );

        /* Impedir un segundo disparo enemigo */

        assert(
            ejecutarDisparoIACombateGrafico(
                &control,
                &partida
            ) == DISPARO_INVALIDO
        );

        verificarEstadisticas(&partida);

        assert(continuarCombateGrafico(
            &control,
            &partida
        ));
    }

    assert(partida.finalizada);

    assert(
        control.estado ==
        COMBATE_GRAFICO_FINALIZADO
    );

    assert(control.jugadorVisible == 0);

    assert(
        partida.ganador == 0 ||
        partida.ganador == 1
    );

    assert(comprobarVictoria(
        &partida.jugadores[
            1 - partida.ganador
        ].tablero
    ));

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    verificarEstadisticas(&partida);

    return partida.ganador;
}

/* Programa principal */

int main(void)
{
    srand(12345);

    Partida partida;
    ControlCombateGrafico control;

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        IA_NORMAL
    );

    /* Prueba 1 */

    assert(
        control.estado ==
        COMBATE_GRAFICO_ESPERANDO_DISPARO
    );

    assert(control.jugadorVisible == 0);

    pruebaSuperada("Inicializacion PvE correcta");

    /* Prueba 2 */

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    pruebaSuperada("IA bloqueada durante turno humano");

    /* Prueba 3 */

    assert(
        ejecutarDisparoIACombateGrafico(
            &control,
            &partida
        ) == DISPARO_INVALIDO
    );

    assert(partida.jugadores[1].disparos == 0);

    pruebaSuperada("Ataque prematuro rechazado");

    /* Prueba 4 */

    dispararHumanoAlAgua(
        &control,
        &partida
    );

    assert(partida.turnoActual == 1);

    assert(
        control.estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    );

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    pruebaSuperada("IA espera confirmacion humana");

    /* Prueba 5 */

    assert(continuarCombateGrafico(
        &control,
        &partida
    ));

    assert(
        control.estado ==
        COMBATE_GRAFICO_TURNO_IA
    );

    assert(puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    pruebaSuperada("Autorizacion correcta de la IA");

    /* Prueba 6 */

    ResultadoDisparo resultado =
        ejecutarDisparoIACombateGrafico(
            &control,
            &partida
        );

    assert(resultado != DISPARO_INVALIDO);

    pruebaSuperada("Disparo enemigo ejecutado");

    /* Prueba 7 */

    assert(control.hayResultado);
    assert(control.ultimoResultado == resultado);
    assert(control.ultimoAtacante == 1);

    pruebaSuperada("Resultado enemigo registrado");

    /* Prueba 8 */

    assert(coordenadasValidas(
        control.ultimaFila,
        control.ultimaColumna
    ));

    pruebaSuperada("Coordenadas enemigas validas");

    /* Prueba 9 */

    assert(
        partida.jugadores[0]
            .tablero.casillas
            [control.ultimaFila]
            [control.ultimaColumna]
            .disparada
    );

    assert(
        contarCasillasDisparadas(
            &partida.jugadores[0].tablero
        ) == 1
    );

    pruebaSuperada("Ataque aplicado a la flota humana");

    /* Prueba 10 */

    assert(partida.jugadores[1].disparos == 1);

    verificarEstadisticas(&partida);

    pruebaSuperada("Estadisticas sincronizadas");

    /* Prueba 11 */

    assert(control.jugadorVisible == 0);

    pruebaSuperada("Perspectiva humana conservada");

    /* Prueba 12 */

    assert(
        control.estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    );

    pruebaSuperada("Resultado enemigo pendiente");

    /* Prueba 13 */

    assert(
        ejecutarDisparoIACombateGrafico(
            &control,
            &partida
        ) == DISPARO_INVALIDO
    );

    assert(partida.jugadores[1].disparos == 1);

    pruebaSuperada("Segundo ataque enemigo bloqueado");

    /* Prueba 14 */

    assert(!puedeDispararCombateGrafico(
        &control,
        &partida
    ));

    pruebaSuperada("Humano bloqueado durante resultado");

    /* Prueba 15 */

    assert(continuarCombateGrafico(
        &control,
        &partida
    ));

    assert(partida.turnoActual == 0);

    assert(
        control.estado ==
        COMBATE_GRAFICO_ESPERANDO_DISPARO
    );

    assert(puedeDispararCombateGrafico(
        &control,
        &partida
    ));

    assert(control.jugadorVisible == 0);

    pruebaSuperada("Regreso correcto al turno humano");

    /* Prueba 16 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVP,
        IA_NORMAL
    );

    control.estado = COMBATE_GRAFICO_TURNO_IA;
    control.jugadorVisible = 0;
    partida.turnoActual = 1;

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    pruebaSuperada("IA desactivada en modo PvP");

    /* Prueba 17 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        IA_NORMAL
    );

    partida.turnoActual = 1;

    inicializarControlCombateGrafico(
        &control,
        &partida
    );

    partida.finalizada = 1;
    partida.ganador = 0;

    assert(
        ejecutarDisparoIACombateGrafico(
            &control,
            &partida
        ) == DISPARO_INVALIDO
    );

    pruebaSuperada("Partida finalizada protegida");

    /* Prueba 18 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        IA_NORMAL
    );

    partida.turnoActual = 1;

    inicializarControlCombateGrafico(
        &control,
        &partida
    );

    cancelarCombateGrafico(&control);

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    pruebaSuperada("Partida cancelada protegida");

    /* Prueba 19 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        IA_NORMAL
    );

    partida.turnoActual = 1;

    inicializarControlCombateGrafico(
        &control,
        &partida
    );

    control.jugadorVisible = 1;

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    control.jugadorVisible = 0;

    partida.turnoActual = -1;

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    partida.turnoActual = NUM_JUGADORES;

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    partida.turnoActual = 1;

    partida.jugadores[1].tipo = JUGADOR_HUMANO;

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    pruebaSuperada("Estados inconsistentes protegidos");

    /* Prueba 20 */

    assert(!puedeDispararIACombateGrafico(
        NULL,
        &partida
    ));

    assert(!puedeDispararIACombateGrafico(
        &control,
        NULL
    ));

    assert(
        ejecutarDisparoIACombateGrafico(
            NULL,
            NULL
        ) == DISPARO_INVALIDO
    );

    pruebaSuperada("Punteros nulos protegidos");

    /* Prueba 21 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        IA_FACIL
    );

    assert(partida.ia.dificultad == IA_FACIL);

    dispararHumanoAlAgua(&control, &partida);

    assert(continuarCombateGrafico(
        &control,
        &partida
    ));

    assert(
        ejecutarDisparoIACombateGrafico(
            &control,
            &partida
        ) != DISPARO_INVALIDO
    );

    verificarEstadisticas(&partida);

    pruebaSuperada("Dificultad facil funcional");

    /* Prueba 22 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        IA_NORMAL
    );

    assert(partida.ia.dificultad == IA_NORMAL);

    dispararHumanoAlAgua(&control, &partida);

    assert(continuarCombateGrafico(
        &control,
        &partida
    ));

    assert(
        ejecutarDisparoIACombateGrafico(
            &control,
            &partida
        ) != DISPARO_INVALIDO
    );

    verificarEstadisticas(&partida);

    pruebaSuperada("Dificultad normal funcional");

    /* Prueba 23 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        IA_DIFICIL
    );

    assert(partida.ia.dificultad == IA_DIFICIL);

    dispararHumanoAlAgua(&control, &partida);

    assert(continuarCombateGrafico(
        &control,
        &partida
    ));

    assert(
        ejecutarDisparoIACombateGrafico(
            &control,
            &partida
        ) != DISPARO_INVALIDO
    );

    verificarEstadisticas(&partida);

    pruebaSuperada("Dificultad dificil funcional");

    /* Prueba 24 */

    int victoriasIA[3] = {0, 0, 0};

    DificultadIA dificultades[3] =
    {
        IA_FACIL,
        IA_NORMAL,
        IA_DIFICIL
    };

    for (int d = 0; d < 3; d++)
    {
        for (int i = 0; i < 100; i++)
        {
            int ganador = simularDerrotaHumana(
                dificultades[d]
            );

            if (ganador == 1)
            {
                victoriasIA[d]++;
            }
        }

        assert(victoriasIA[d] > 0);
    }

    pruebaSuperada("300 simulaciones completas PvE");

    /* Prueba 25 */

    prepararPartida(
        &partida,
        &control,
        MODO_PVE,
        IA_NORMAL
    );

    assert(partida.jugadores[0].disparos == 0);
    assert(partida.jugadores[1].disparos == 0);
    assert(partida.ia.disparos == 0);

    assert(!control.hayResultado);
    assert(control.ultimoAtacante == -1);

    assert(control.jugadorVisible == 0);
    assert(partida.ganador == SIN_GANADOR);
    assert(!partida.finalizada);

    pruebaSuperada("Nueva partida sin datos anteriores");

    assert(pruebasSuperadas == 25);

    printf("\n====================================\n");
    printf("RESULTADO: %d/25 PRUEBAS\n", pruebasSuperadas);
    printf("SIMULACIONES PVE: 300/300\n");

    printf("\nVICTORIAS DE LA IA\n");
    printf("Facil:   %d/100\n", victoriasIA[0]);
    printf("Normal:  %d/100\n", victoriasIA[1]);
    printf("Dificil: %d/100\n", victoriasIA[2]);

    printf("\nCONTROLADOR DE IA SUPERADO\n");
    printf("====================================\n");

    return 0;
}