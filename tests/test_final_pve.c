#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "graphics/victoria_grafica.h"
#include "ai/ia_grafica.h"

/* Preparar una partida PvE */

static void prepararPartida(
    Partida *partida,
    ControlCombateGrafico *control
)
{
    inicializarPartida(partida);

    configurarModoPartida(
        partida,
        MODO_PVE,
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

/* Preparar un resultado final simulado */

static void prepararFinal(
    Partida *partida,
    ControlCombateGrafico *control,
    int ganador
)
{
    prepararPartida(
        partida,
        control
    );

    partida->finalizada = 1;

    partida->ganador = ganador;

    partida->turnoActual = ganador;

    control->estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    control->jugadorVisible = 0;

    control->ultimoAtacante = ganador;

    control->ultimoResultado =
        RESULTADO_HUNDIMIENTO;

    control->ultimaFila = 2;

    control->ultimaColumna = 4;

    control->hayResultado = 1;
}

/* Registrar una prueba */

static void registrarPrueba(
    int numero,
    const char *descripcion
)
{
    printf(
        "[OK] %02d - %s\n",
        numero,
        descripcion
    );
}

int main(void)
{
    srand(12345);

    Partida partida;

    ControlCombateGrafico control;

    IAGrafica iaGrafica;

    printf(
        "\n=== PRUEBAS DE FINAL PVE ===\n\n"
    );

    /* 01. Partida en curso */

    prepararPartida(
        &partida,
        &control
    );

    assert(
        obtenerResultadoFinalVisible(
            &control,
            &partida
        ) == VICTORIA_GRAFICA_NINGUNA
    );

    registrarPrueba(1, "Partida en curso");

    /* 02. Victoria humana */

    prepararFinal(
        &partida,
        &control,
        0
    );

    assert(
        obtenerResultadoFinalVisible(
            &control,
            &partida
        ) == VICTORIA_GRAFICA_VICTORIA
    );

    registrarPrueba(2, "Victoria humana");

    /* 03. Derrota humana */

    prepararFinal(
        &partida,
        &control,
        1
    );

    assert(
        obtenerResultadoFinalVisible(
            &control,
            &partida
        ) == VICTORIA_GRAFICA_DERROTA
    );

    registrarPrueba(3, "Derrota humana");

    /* 04. Texto de victoria */

    assert(strcmp(
        obtenerTextoFinalGrafico(
            VICTORIA_GRAFICA_VICTORIA
        ),
        "VICTORIA"
    ) == 0);

    registrarPrueba(4, "Texto de victoria");

    /* 05. Texto de derrota */

    assert(strcmp(
        obtenerTextoFinalGrafico(
            VICTORIA_GRAFICA_DERROTA
        ),
        "DERROTA"
    ) == 0);

    registrarPrueba(5, "Texto de derrota");

    /* 06. Texto sin resultado */

    assert(strcmp(
        obtenerTextoFinalGrafico(
            VICTORIA_GRAFICA_NINGUNA
        ),
        ""
    ) == 0);

    registrarPrueba(6, "Texto sin resultado");

    /* 07. Descripcion de victoria */

    assert(strcmp(
        obtenerDescripcionFinalGrafico(
            VICTORIA_GRAFICA_VICTORIA
        ),
        "FLOTA ENEMIGA DESTRUIDA"
    ) == 0);

    registrarPrueba(7, "Descripcion de victoria");

    /* 08. Descripcion de derrota */

    assert(strcmp(
        obtenerDescripcionFinalGrafico(
            VICTORIA_GRAFICA_DERROTA
        ),
        "FLOTA PROPIA DESTRUIDA"
    ) == 0);

    registrarPrueba(8, "Descripcion de derrota");

    /* 09. Descripcion sin resultado */

    assert(strcmp(
        obtenerDescripcionFinalGrafico(
            VICTORIA_GRAFICA_NINGUNA
        ),
        ""
    ) == 0);

    registrarPrueba(9, "Descripcion vacia");

    /* 10. Partida nula */

    assert(
        obtenerResultadoFinalVisible(
            &control,
            NULL
        ) == VICTORIA_GRAFICA_NINGUNA
    );

    registrarPrueba(10, "Partida nula");

    /* 11. Controlador nulo */

    assert(
        obtenerResultadoFinalVisible(
            NULL,
            &partida
        ) == VICTORIA_GRAFICA_NINGUNA
    );

    registrarPrueba(11, "Controlador nulo");

    /* 12. Ganador invalido */

    prepararFinal(
        &partida,
        &control,
        0
    );

    partida.ganador = SIN_GANADOR;

    assert(!victoriaGraficaVisible(
        &control,
        &partida
    ));

    registrarPrueba(12, "Ganador invalido");

    /* 13. Perspectiva invalida */

    prepararFinal(
        &partida,
        &control,
        0
    );

    control.jugadorVisible = -1;

    assert(!victoriaGraficaVisible(
        &control,
        &partida
    ));

    registrarPrueba(13, "Perspectiva invalida");

    /* 14. Coordenadas invalidas */

    prepararFinal(
        &partida,
        &control,
        0
    );

    control.ultimaFila = -1;

    assert(!victoriaGraficaVisible(
        &control,
        &partida
    ));

    registrarPrueba(14, "Coordenadas invalidas");

    /* 15. Resultado sin hundimiento */

    prepararFinal(
        &partida,
        &control,
        0
    );

    control.ultimoResultado =
        RESULTADO_IMPACTO;

    assert(!victoriaGraficaVisible(
        &control,
        &partida
    ));

    registrarPrueba(15, "Resultado sin hundimiento");

    /* 16. Atacante distinto del ganador */

    prepararFinal(
        &partida,
        &control,
        0
    );

    control.ultimoAtacante = 1;

    assert(!victoriaGraficaVisible(
        &control,
        &partida
    ));

    registrarPrueba(16, "Atacante inconsistente");

    /* 17. Resultado inexistente */

    prepararFinal(
        &partida,
        &control,
        0
    );

    control.hayResultado = 0;

    assert(!victoriaGraficaVisible(
        &control,
        &partida
    ));

    registrarPrueba(17, "Resultado inexistente");

    /* 18. Privacidad */

    prepararFinal(
        &partida,
        &control,
        0
    );

    control.estado =
        COMBATE_GRAFICO_PRIVACIDAD;

    assert(!victoriaGraficaVisible(
        &control,
        &partida
    ));

    registrarPrueba(18, "Privacidad protegida");

    /* 19. Bloquear disparos humanos */

    prepararFinal(
        &partida,
        &control,
        0
    );

    assert(!puedeDispararCombateGrafico(
        &control,
        &partida
    ));

    assert(
        ejecutarDisparoCombateGrafico(
            &control,
            &partida
        ) == DISPARO_INVALIDO
    );

    registrarPrueba(19, "Disparos humanos bloqueados");

    /* 20. Bloquear disparos de la IA */

    prepararFinal(
        &partida,
        &control,
        1
    );

    control.estado =
        COMBATE_GRAFICO_TURNO_IA;

    assert(!puedeDispararIACombateGrafico(
        &control,
        &partida
    ));

    assert(
        ejecutarDisparoIACombateGrafico(
            &control,
            &partida
        ) == DISPARO_INVALIDO
    );

    registrarPrueba(20, "Disparos IA bloqueados");

    /* 21. Reiniciar temporizador tras finalizar */

    inicializarIAGrafica(&iaGrafica);

    iaGrafica.estado =
        IA_GRAFICA_ESPERANDO;

    iaGrafica.tiempoAcumulado = 1.0f;

    int disparosAnteriores =
        partida.jugadores[1].disparos;

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            5.0f
        ) == IA_GRAFICA_INACTIVA
    );

    assert(
        iaGrafica.tiempoAcumulado == 0.0f
    );

    assert(
        partida.jugadores[1].disparos ==
        disparosAnteriores
    );

    registrarPrueba(21, "Temporizador finalizado");

    /* 22. Esperar confirmacion del jugador */

    prepararFinal(
        &partida,
        &control,
        0
    );

    assert(!combateListoParaResultados(
        &control,
        &partida
    ));

    registrarPrueba(22, "Esperar confirmacion");

    /* 23. Continuar tras una victoria */

    assert(continuarCombateGrafico(
        &control,
        &partida
    ));

    assert(
        control.estado ==
        COMBATE_GRAFICO_FINALIZADO
    );

    assert(combateListoParaResultados(
        &control,
        &partida
    ));

    registrarPrueba(23, "Transicion tras victoria");

    /* 24. Continuar tras una derrota */

    prepararFinal(
        &partida,
        &control,
        1
    );

    assert(continuarCombateGrafico(
        &control,
        &partida
    ));

    assert(combateListoParaResultados(
        &control,
        &partida
    ));

    assert(
        partida.ganador == 1
    );

    registrarPrueba(24, "Transicion tras derrota");

    /* 25. Verificar todas las perspectivas */

    int combinaciones = 0;

    for (int modo = 0; modo < 2; modo++)
    {
        for (
            int ganador = 0;
            ganador < NUM_JUGADORES;
            ganador++
        )
        {
            for (
                int visible = 0;
                visible < NUM_JUGADORES;
                visible++
            )
            {
                prepararFinal(
                    &partida,
                    &control,
                    ganador
                );

                configurarModoPartida(
                    &partida,
                    modo == 0
                        ? MODO_PVP
                        : MODO_PVE,
                    IA_NORMAL
                );

                partida.finalizada = 1;

                partida.ganador = ganador;

                partida.turnoActual = ganador;

                control.jugadorVisible = visible;

                ResultadoFinalGrafico esperado =
                    visible == ganador
                        ? VICTORIA_GRAFICA_VICTORIA
                        : VICTORIA_GRAFICA_DERROTA;

                assert(
                    obtenerResultadoFinalVisible(
                        &control,
                        &partida
                    ) == esperado
                );

                combinaciones++;
            }
        }
    }

    assert(combinaciones == 8);

    registrarPrueba(25, "Todas las perspectivas");

    printf(
        "\nCOMBINACIONES VERIFICADAS: %d/8\n",
        combinaciones
    );

    printf(
        "PRUEBAS SUPERADAS: 25/25\n"
    );

    return 0;
}