#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "ai/ia_grafica.h"
#include "graphics/victoria_grafica.h"

#define PARTIDAS_POR_DIFICULTAD 1000

#define MAX_DISPAROS_PARTIDA \
    (NUM_JUGADORES * TAM_TABLERO * TAM_TABLERO)

#define MAX_FOTOGRAMAS_IA 1000

/* Estadisticas de las simulaciones */

typedef struct
{
    int partidas;
    int victoriasHumanas;
    int victoriasIA;

    long disparosHumanos;
    long disparosIA;

    long aciertosHumanos;
    long aciertosIA;

    long fotogramasIA;

    int maximoDisparos;

} EstadisticasSimulacion;

/* Obtener el nombre de una dificultad */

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

/* Preparar una partida completa */

static void prepararPartida(
    Partida *partida,
    ControlCombateGrafico *control,
    IAGrafica *iaGrafica,
    DificultadIA dificultad
)
{
    inicializarPartida(partida);

    configurarModoPartida(
        partida,
        MODO_PVE,
        dificultad
    );

    for (int i = 0; i < NUM_JUGADORES; i++)
    {
        colocarBarcosAleatoriamente(
            &partida->jugadores[i].tablero
        );

        for (int b = 0; b < NUM_BARCOS; b++)
        {
            assert(coordenadasValidas(
                partida->jugadores[i].tablero.barcos[b].fila,
                partida->jugadores[i].tablero.barcos[b].columna
            ));
        }
    }

    inicializarControlCombateGrafico(
        control,
        partida
    );

    inicializarIAGrafica(iaGrafica);

    assert(partida->turnoActual == 0);

    assert(!partida->finalizada);

    assert(partida->ganador == SIN_GANADOR);

    assert(control->jugadorVisible == 0);

    assert(
        control->estado ==
        COMBATE_GRAFICO_ESPERANDO_DISPARO
    );
}

/* Contar las casillas disparadas de un tablero */

static int contarCasillasDisparadas(
    const Tablero *tablero
)
{
    int cantidad = 0;

    for (int fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (
            int columna = 0;
            columna < TAM_TABLERO;
            columna++
        )
        {
            if (
                tablero->casillas[fila][columna].disparada
            )
            {
                cantidad++;
            }
        }
    }

    return cantidad;
}

/* Contar los impactos registrados en un tablero */

static int contarImpactosTablero(
    const Tablero *tablero
)
{
    int impactos = 0;

    for (int fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (
            int columna = 0;
            columna < TAM_TABLERO;
            columna++
        )
        {
            const Casilla *casilla =
                &tablero->casillas[fila][columna];

            if (
                casilla->disparada &&
                casilla->idBarco != SIN_BARCO
            )
            {
                impactos++;
            }
        }
    }

    return impactos;
}

/* Verificar las estadisticas de ambos jugadores */

static void verificarEstadisticas(
    const Partida *partida
)
{
    for (
        int atacante = 0;
        atacante < NUM_JUGADORES;
        atacante++
    )
    {
        int defensor = 1 - atacante;

        const Jugador *jugador =
            &partida->jugadores[atacante];

        const Tablero *tablero =
            &partida->jugadores[defensor].tablero;

        assert(jugador->disparos >= 0);

        assert(jugador->aciertos >= 0);

        assert(jugador->fallos >= 0);

        assert(
            jugador->disparos ==
            jugador->aciertos + jugador->fallos
        );

        assert(
            jugador->disparos ==
            contarCasillasDisparadas(tablero)
        );

        assert(
            jugador->aciertos ==
            contarImpactosTablero(tablero)
        );

        assert(
            jugador->disparos <=
            TAM_TABLERO * TAM_TABLERO
        );
    }

    const Jugador *jugadorIA =
        &partida->jugadores[1];

    assert(
        partida->ia.disparos ==
        jugadorIA->disparos
    );

    assert(
        partida->ia.aciertos ==
        jugadorIA->aciertos
    );

    assert(
        partida->ia.fallos ==
        jugadorIA->fallos
    );

    assert(
        partida->ia.barcosHundidos ==
        contarBarcosHundidos(
            &partida->jugadores[0].tablero
        )
    );
}

/* Verificar la memoria interna de la IA */

static void verificarMemoriaIA(
    const Partida *partida
)
{
    const Tablero *tablero =
        &partida->jugadores[0].tablero;

    for (int fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (
            int columna = 0;
            columna < TAM_TABLERO;
            columna++
        )
        {
            const Casilla *casilla =
                &tablero->casillas[fila][columna];

            CasillaIA memoria =
                partida->ia.memoria[fila][columna];

            if (!casilla->disparada)
            {
                assert(memoria == IA_DESCONOCIDA);
            }
            else if (casilla->idBarco == SIN_BARCO)
            {
                assert(memoria == IA_AGUA);
            }
            else
            {
                assert(
                    casilla->idBarco >= 0 &&
                    casilla->idBarco < NUM_BARCOS
                );

                const Barco *barco =
                    &tablero->barcos[casilla->idBarco];

                if (estaHundido(barco))
                {
                    assert(memoria == IA_HUNDIDO);
                }
                else
                {
                    assert(memoria == IA_IMPACTO);
                }
            }
        }
    }
}

/* Elegir un objetivo humano aleatorio */

static void seleccionarObjetivoHumano(
    ControlCombateGrafico *control,
    const Partida *partida
)
{
    CoordenadaIA disponibles[
        TAM_TABLERO * TAM_TABLERO
    ];

    int cantidad = 0;

    const Tablero *enemigo =
        &partida->jugadores[1].tablero;

    for (int fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (
            int columna = 0;
            columna < TAM_TABLERO;
            columna++
        )
        {
            if (disparoValido(
                enemigo,
                fila,
                columna
            ))
            {
                disponibles[cantidad].fila = fila;

                disponibles[cantidad].columna = columna;

                cantidad++;
            }
        }
    }

    assert(cantidad > 0);

    int indice = rand() % cantidad;

    assert(seleccionarObjetivoCombateGrafico(
        control,
        partida,
        disponibles[indice].fila,
        disponibles[indice].columna
    ));
}

/* Simular un disparo humano */

static void simularTurnoHumano(
    ControlCombateGrafico *control,
    Partida *partida
)
{
    assert(partida->turnoActual == 0);

    assert(puedeDispararCombateGrafico(
        control,
        partida
    ));

    assert(!puedeDispararIACombateGrafico(
        control,
        partida
    ));

    seleccionarObjetivoHumano(
        control,
        partida
    );

    int fila = control->filaObjetivo;

    int columna = control->columnaObjetivo;

    int disparosAnteriores =
        partida->jugadores[0].disparos;

    assert(!partida->jugadores[1].tablero
        .casillas[fila][columna].disparada);

    ResultadoDisparo resultado =
        ejecutarDisparoCombateGrafico(
            control,
            partida
        );

    assert(resultado != DISPARO_INVALIDO);

    assert(
        partida->jugadores[0].disparos ==
        disparosAnteriores + 1
    );

    assert(
        partida->jugadores[1].tablero
            .casillas[fila][columna].disparada
    );

    assert(control->ultimaFila == fila);

    assert(control->ultimaColumna == columna);

    assert(control->ultimoAtacante == 0);

    assert(control->ultimoResultado == resultado);

    assert(control->hayResultado);

    assert(control->jugadorVisible == 0);

    assert(
        control->estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    );

    /* Impedir un segundo disparo */

    assert(
        ejecutarDisparoCombateGrafico(
            control,
            partida
        ) == DISPARO_INVALIDO
    );

    assert(
        partida->jugadores[0].disparos ==
        disparosAnteriores + 1
    );
}

/* Simular el temporizador y disparo de la IA */

static int simularTurnoIA(
    ControlCombateGrafico *control,
    Partida *partida,
    IAGrafica *iaGrafica,
    float deltaTiempo
)
{
    assert(partida->turnoActual == 1);

    assert(control->jugadorVisible == 0);

    assert(puedeDispararIACombateGrafico(
        control,
        partida
    ));

    assert(!puedeDispararCombateGrafico(
        control,
        partida
    ));

    int disparosAnteriores =
        partida->jugadores[1].disparos;

    int fotogramas = 0;

    float tiempoSimulado = 0.0f;

    /* Guardar el estado anterior del tablero */

    int disparadasAntes[
        TAM_TABLERO
    ][
        TAM_TABLERO
    ];

    for (int fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (
            int columna = 0;
            columna < TAM_TABLERO;
            columna++
        )
        {
            disparadasAntes[fila][columna] =
                partida->jugadores[0].tablero
                    .casillas[fila][columna].disparada;
        }
    }

    EstadoIAGrafica estado;

    do
    {
        estado = actualizarIAGrafica(
            iaGrafica,
            control,
            partida,
            deltaTiempo
        );

        fotogramas++;

        tiempoSimulado += deltaTiempo;

        assert(
            fotogramas <= MAX_FOTOGRAMAS_IA
        );

        assert(estado != IA_GRAFICA_ERROR);

        float progreso =
            obtenerProgresoIAGrafica(iaGrafica);

        assert(progreso >= 0.0f);

        assert(progreso <= 1.0f);

        if (estado == IA_GRAFICA_ESPERANDO)
        {
            assert(
                partida->jugadores[1].disparos ==
                disparosAnteriores
            );

            assert(
                control->estado ==
                COMBATE_GRAFICO_TURNO_IA
            );
        }

    } while (estado == IA_GRAFICA_ESPERANDO);

    assert(
        estado == IA_GRAFICA_DISPARO_REALIZADO
    );

    /* Tolerancia para la precision de float */

    assert(
        tiempoSimulado + 0.001f >=
        iaGrafica->tiempoEspera
    );

    assert(
        tiempoSimulado <=
        iaGrafica->tiempoEspera +
        deltaTiempo + 0.001f
    );

    assert(
        partida->jugadores[1].disparos ==
        disparosAnteriores + 1
    );

    assert(
        obtenerProgresoIAGrafica(iaGrafica) ==
        1.0f
    );

    assert(control->ultimoAtacante == 1);

    assert(control->jugadorVisible == 0);

    assert(control->hayResultado);

    assert(
        control->estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    );

    assert(coordenadasValidas(
        control->ultimaFila,
        control->ultimaColumna
    ));

    int fila = control->ultimaFila;

    int columna = control->ultimaColumna;

    assert(!disparadasAntes[fila][columna]);

    assert(
        partida->jugadores[0].tablero
            .casillas[fila][columna].disparada
    );

    /* Comprobar que solo cambio una casilla */

    int cambios = 0;

    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            int disparada =
                partida->jugadores[0].tablero
                    .casillas[f][c].disparada;

            if (
                disparada != disparadasAntes[f][c]
            )
            {
                cambios++;
            }
        }
    }

    assert(cambios == 1);

    /* Impedir otro disparo automatico */

    assert(
        actualizarIAGrafica(
            iaGrafica,
            control,
            partida,
            10.0f
        ) == IA_GRAFICA_INACTIVA
    );

    assert(
        partida->jugadores[1].disparos ==
        disparosAnteriores + 1
    );

    assert(
        iaGrafica->tiempoAcumulado == 0.0f
    );

    return fotogramas;
}

/* Verificar el final real de una partida */

static void verificarFinal(
    ControlCombateGrafico *control,
    Partida *partida,
    IAGrafica *iaGrafica
)
{
    assert(partida->finalizada);

    assert(
        partida->ganador == 0 ||
        partida->ganador == 1
    );

    int perdedor =
        1 - partida->ganador;

    assert(comprobarVictoria(
        &partida->jugadores[perdedor].tablero
    ));

    assert(
        contarBarcosHundidos(
            &partida->jugadores[perdedor].tablero
        ) == NUM_BARCOS
    );

    assert(control->hayResultado);

    assert(
        control->ultimoResultado ==
        RESULTADO_HUNDIMIENTO
    );

    assert(
        control->ultimoAtacante ==
        partida->ganador
    );

    assert(victoriaGraficaVisible(
        control,
        partida
    ));

    ResultadoFinalGrafico esperado =
        partida->ganador == 0
            ? VICTORIA_GRAFICA_VICTORIA
            : VICTORIA_GRAFICA_DERROTA;

    assert(
        obtenerResultadoFinalVisible(
            control,
            partida
        ) == esperado
    );

    assert(!puedeDispararCombateGrafico(
        control,
        partida
    ));

    assert(!puedeDispararIACombateGrafico(
        control,
        partida
    ));

    assert(!combateListoParaResultados(
        control,
        partida
    ));

    int disparosIA =
        partida->jugadores[1].disparos;

    assert(
        actualizarIAGrafica(
            iaGrafica,
            control,
            partida,
            10.0f
        ) == IA_GRAFICA_INACTIVA
    );

    assert(
        partida->jugadores[1].disparos ==
        disparosIA
    );

    assert(continuarCombateGrafico(
        control,
        partida
    ));

    assert(
        control->estado ==
        COMBATE_GRAFICO_FINALIZADO
    );

    assert(combateListoParaResultados(
        control,
        partida
    ));

    assert(!victoriaGraficaVisible(
        control,
        partida
    ));
}

/* Simular una partida completa */

static void simularPartida(
    DificultadIA dificultad,
    float deltaTiempo,
    EstadisticasSimulacion *estadisticas
)
{
    Partida partida;

    ControlCombateGrafico control;

    IAGrafica iaGrafica;

    prepararPartida(
        &partida,
        &control,
        &iaGrafica,
        dificultad
    );

    int turnos = 0;

    while (!partida.finalizada)
    {
        assert(
            turnos < MAX_DISPAROS_PARTIDA
        );

        if (partida.turnoActual == 0)
        {
            simularTurnoHumano(
                &control,
                &partida
            );
        }
        else
        {
            estadisticas->fotogramasIA +=
                simularTurnoIA(
                    &control,
                    &partida,
                    &iaGrafica,
                    deltaTiempo
                );
        }

        turnos++;

        verificarEstadisticas(&partida);

        verificarMemoriaIA(&partida);

        assert(
            partida.jugadores[0].disparos +
            partida.jugadores[1].disparos ==
            turnos
        );

        if (!partida.finalizada)
        {
            assert(continuarCombateGrafico(
                &control,
                &partida
            ));

            assert(control.jugadorVisible == 0);

            if (partida.turnoActual == 0)
            {
                assert(
                    control.estado ==
                    COMBATE_GRAFICO_ESPERANDO_DISPARO
                );
            }
            else
            {
                assert(
                    control.estado ==
                    COMBATE_GRAFICO_TURNO_IA
                );
            }
        }
    }

    verificarFinal(
        &control,
        &partida,
        &iaGrafica
    );

    estadisticas->partidas++;

    if (partida.ganador == 0)
    {
        estadisticas->victoriasHumanas++;
    }
    else
    {
        estadisticas->victoriasIA++;
    }

    estadisticas->disparosHumanos +=
        partida.jugadores[0].disparos;

    estadisticas->disparosIA +=
        partida.jugadores[1].disparos;

    estadisticas->aciertosHumanos +=
        partida.jugadores[0].aciertos;

    estadisticas->aciertosIA +=
        partida.jugadores[1].aciertos;

    if (
        turnos > estadisticas->maximoDisparos
    )
    {
        estadisticas->maximoDisparos = turnos;
    }
}

/* Mostrar los resultados de una dificultad */

static void mostrarEstadisticasSimulacion(
    DificultadIA dificultad,
    const EstadisticasSimulacion *estadisticas
)
{
    float porcentajeIA =
        (float)estadisticas->victoriasIA /
        (float)estadisticas->partidas *
        100.0f;

    float mediaDisparosIA =
        (float)estadisticas->disparosIA /
        (float)estadisticas->partidas;

    float precisionIA =
        (float)estadisticas->aciertosIA /
        (float)estadisticas->disparosIA *
        100.0f;

    printf(
        "\n=== RESULTADOS: %s ===\n",
        nombreDificultad(dificultad)
    );

    printf(
        "Partidas completadas: %d\n",
        estadisticas->partidas
    );

    printf(
        "Victorias humanas: %d\n",
        estadisticas->victoriasHumanas
    );

    printf(
        "Victorias IA: %d\n",
        estadisticas->victoriasIA
    );

    printf(
        "Porcentaje victorias IA: %.2f%%\n",
        porcentajeIA
    );

    printf(
        "Disparos humanos: %ld\n",
        estadisticas->disparosHumanos
    );

    printf(
        "Disparos IA: %ld\n",
        estadisticas->disparosIA
    );

    printf(
        "Media disparos IA: %.2f\n",
        mediaDisparosIA
    );

    printf(
        "Precision IA: %.2f%%\n",
        precisionIA
    );

    printf(
        "Fotogramas IA simulados: %ld\n",
        estadisticas->fotogramasIA
    );

    printf(
        "Maximo disparos por partida: %d\n",
        estadisticas->maximoDisparos
    );
}

/* Ejecutar todas las simulaciones */

int main(void)
{
    srand(12345);

    DificultadIA dificultades[] =
    {
        IA_FACIL,
        IA_NORMAL,
        IA_DIFICIL
    };

    float tiemposFotograma[] =
    {
        1.0f / 30.0f,
        1.0f / 60.0f,
        1.0f / 120.0f,
        1.0f / 144.0f
    };

    int totalPartidas = 0;

    int totalVictoriasHumanas = 0;

    int totalVictoriasIA = 0;

    long totalDisparos = 0;

    long totalFotogramas = 0;

    printf(
        "\n====================================\n"
    );

    printf(
        " NAVAL ZERO - SIMULACIONES PVE\n"
    );

    printf(
        "====================================\n"
    );

    for (int d = 0; d < 3; d++)
    {
        EstadisticasSimulacion estadisticas = {0};

        printf(
            "\nIniciando dificultad %s...\n",
            nombreDificultad(dificultades[d])
        );

        for (
            int i = 0;
            i < PARTIDAS_POR_DIFICULTAD;
            i++
        )
        {
            float deltaTiempo =
                tiemposFotograma[i % 4];

            simularPartida(
                dificultades[d],
                deltaTiempo,
                &estadisticas
            );

            if ((i + 1) % 100 == 0)
            {
                printf(
                    "[OK] %d/%d partidas\n",
                    i + 1,
                    PARTIDAS_POR_DIFICULTAD
                );

                fflush(stdout);
            }
        }

        assert(
            estadisticas.partidas ==
            PARTIDAS_POR_DIFICULTAD
        );

        assert(
            estadisticas.victoriasHumanas +
            estadisticas.victoriasIA ==
            estadisticas.partidas
        );

        mostrarEstadisticasSimulacion(
            dificultades[d],
            &estadisticas
        );

        totalPartidas +=
            estadisticas.partidas;

        totalVictoriasHumanas +=
            estadisticas.victoriasHumanas;

        totalVictoriasIA +=
            estadisticas.victoriasIA;

        totalDisparos +=
            estadisticas.disparosHumanos +
            estadisticas.disparosIA;

        totalFotogramas +=
            estadisticas.fotogramasIA;
    }

    assert(
        totalPartidas ==
        3 * PARTIDAS_POR_DIFICULTAD
    );

    assert(
        totalVictoriasHumanas +
        totalVictoriasIA ==
        totalPartidas
    );

    /* Comprobar que ambos finales se han probado */

    assert(totalVictoriasHumanas > 0);

    assert(totalVictoriasIA > 0);

    printf(
        "\n====================================\n"
    );

    printf(
        " RESULTADO GLOBAL\n"
    );

    printf(
        "====================================\n"
    );

    printf(
        "PARTIDAS COMPLETADAS: %d/%d\n",
        totalPartidas,
        3 * PARTIDAS_POR_DIFICULTAD
    );

    printf(
        "VICTORIAS HUMANAS: %d\n",
        totalVictoriasHumanas
    );

    printf(
        "VICTORIAS IA: %d\n",
        totalVictoriasIA
    );

    printf(
        "DISPAROS VERIFICADOS: %ld\n",
        totalDisparos
    );

    printf(
        "FOTOGRAMAS IA SIMULADOS: %ld\n",
        totalFotogramas
    );

    printf(
        "PRUEBAS DE SIMULACION: 3/3\n"
    );

    printf(
        "\nTODAS LAS SIMULACIONES SUPERADAS\n"
    );

    return 0;
}