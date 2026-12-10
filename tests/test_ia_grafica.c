#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>
#include <math.h>

#include "../ia_grafica.h"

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

/* Comparar valores de tipo float */

static int valoresIguales(float a, float b)
{
    return fabsf(a - b) < 0.0001f;
}

/* Preparar una partida completa */

static void prepararPartida(
    Partida *partida,
    ControlCombateGrafico *control,
    IAGrafica *iaGrafica,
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

    inicializarIAGrafica(iaGrafica);
}

/* Preparar un turno enemigo independiente */

static void prepararTurnoIA(
    Partida *partida,
    ControlCombateGrafico *control,
    IAGrafica *iaGrafica,
    DificultadIA dificultad
)
{
    prepararPartida(
        partida,
        control,
        iaGrafica,
        MODO_PVE,
        dificultad
    );

    partida->turnoActual = 1;

    inicializarControlCombateGrafico(
        control,
        partida
    );

    assert(puedeDispararIACombateGrafico(
        control,
        partida
    ));
}

/* Ejecutar un disparo humano valido */

static void ejecutarTurnoHumano(
    ControlCombateGrafico *control,
    Partida *partida
)
{
    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            if (seleccionarObjetivoCombateGrafico(
                control,
                partida,
                f,
                c
            ))
            {
                assert(
                    ejecutarDisparoCombateGrafico(
                        control,
                        partida
                    ) != DISPARO_INVALIDO
                );

                assert(continuarCombateGrafico(
                    control,
                    partida
                ));

                return;
            }
        }
    }

    assert(0);
}

/* Simular el temporizador a determinados FPS */

static int simularFotogramas(
    int fps,
    DificultadIA dificultad
)
{
    Partida partida;
    ControlCombateGrafico control;
    IAGrafica iaGrafica;

    prepararTurnoIA(
        &partida,
        &control,
        &iaGrafica,
        dificultad
    );

    float deltaTiempo =
        1.0f / (float)fps;

    int fotogramas = 0;

    EstadoIAGrafica estado =
        IA_GRAFICA_INACTIVA;

    while (estado != IA_GRAFICA_DISPARO_REALIZADO)
    {
        assert(fotogramas < fps * 3);

        estado = actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            deltaTiempo
        );

        fotogramas++;

        assert(estado != IA_GRAFICA_ERROR);

        if (estado == IA_GRAFICA_ESPERANDO)
        {
            assert(
                partida.jugadores[1].disparos == 0
            );
        }
    }

    float tiempoSimulado =
        (float)fotogramas * deltaTiempo;

    /* Admitir el redondeo de float y un fotograma */

    assert(
        tiempoSimulado >=
        TIEMPO_ESPERA_IA - 0.0001f
    );

    assert(
        tiempoSimulado <=
        TIEMPO_ESPERA_IA +
        deltaTiempo + 0.0001f
    );

    assert(partida.jugadores[1].disparos == 1);

    assert(control.jugadorVisible == 0);

    assert(control.ultimoAtacante == 1);

    assert(
        control.estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    );

    /* Simular otro segundo sin confirmar */

    for (int i = 0; i < fps; i++)
    {
        assert(
            actualizarIAGrafica(
                &iaGrafica,
                &control,
                &partida,
                deltaTiempo
            ) == IA_GRAFICA_INACTIVA
        );
    }

    assert(partida.jugadores[1].disparos == 1);

    return fotogramas;
}

/* Programa principal */

int main(void)
{
    srand(12345);

    Partida partida;
    ControlCombateGrafico control;
    IAGrafica iaGrafica;

    /* Prueba 1 */

    inicializarIAGrafica(&iaGrafica);

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        0.0f
    ));

    assert(
        iaGrafica.estado ==
        IA_GRAFICA_INACTIVA
    );

    pruebaSuperada("Inicializacion correcta");

    /* Prueba 2 */

    assert(valoresIguales(
        iaGrafica.tiempoEspera,
        1.2f
    ));

    pruebaSuperada("Tiempo predeterminado correcto");

    /* Prueba 3 */

    iaGrafica.tiempoAcumulado = 0.8f;
    iaGrafica.estado = IA_GRAFICA_ESPERANDO;

    reiniciarIAGrafica(&iaGrafica);

    assert(iaGrafica.tiempoAcumulado == 0.0f);

    assert(
        iaGrafica.estado ==
        IA_GRAFICA_INACTIVA
    );

    pruebaSuperada("Reinicio del temporizador");

    /* Prueba 4 */

    iaGrafica.tiempoEspera = 2.0f;

    reiniciarIAGrafica(&iaGrafica);

    assert(iaGrafica.tiempoEspera == 2.0f);

    pruebaSuperada("Reinicio conserva configuracion");

    /* Prueba 5 */

    inicializarIAGrafica(&iaGrafica);

    assert(
        obtenerProgresoIAGrafica(&iaGrafica)
        == 0.0f
    );

    pruebaSuperada("Progreso inicial igual a cero");

    /* Prueba 6 */

    prepararTurnoIA(
        &partida,
        &control,
        &iaGrafica,
        IA_NORMAL
    );

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            0.3f
        ) == IA_GRAFICA_ESPERANDO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        0.3f
    ));

    pruebaSuperada("Primer incremento temporal");

    /* Prueba 7 */

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            0.3f
        ) == IA_GRAFICA_ESPERANDO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        0.6f
    ));

    pruebaSuperada("Acumulacion entre fotogramas");

    /* Prueba 8 */

    assert(valoresIguales(
        obtenerProgresoIAGrafica(&iaGrafica),
        0.5f
    ));

    pruebaSuperada("Progreso del cincuenta por ciento");

    /* Prueba 9 */

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            0.5f
        ) == IA_GRAFICA_ESPERANDO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        1.1f
    ));

    assert(partida.jugadores[1].disparos == 0);

    pruebaSuperada("Espera respetada antes del limite");

    /* Prueba 10 */

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            0.2f
        ) == IA_GRAFICA_DISPARO_REALIZADO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        TIEMPO_ESPERA_IA
    ));

    assert(
        obtenerProgresoIAGrafica(&iaGrafica)
        == 1.0f
    );

    pruebaSuperada("Limite temporal alcanzado");

    /* Prueba 11 */

    assert(partida.jugadores[1].disparos == 1);

    assert(partida.ia.disparos == 1);

    pruebaSuperada("Disparo automatico ejecutado");

    /* Prueba 12 */

    assert(control.jugadorVisible == 0);
    assert(control.ultimoAtacante == 1);
    assert(control.hayResultado);

    assert(
        control.estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    );

    pruebaSuperada("Resultado enemigo registrado");

    /* Prueba 13 */

    for (int i = 0; i < 1000; i++)
    {
        assert(
            actualizarIAGrafica(
                &iaGrafica,
                &control,
                &partida,
                1.0f / 60.0f
            ) == IA_GRAFICA_INACTIVA
        );
    }

    assert(partida.jugadores[1].disparos == 1);

    pruebaSuperada("1000 actualizaciones sin duplicados");

    /* Prueba 14 */

    assert(continuarCombateGrafico(
        &control,
        &partida
    ));

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            5.0f
        ) == IA_GRAFICA_INACTIVA
    );

    assert(iaGrafica.tiempoAcumulado == 0.0f);

    pruebaSuperada("Temporizador inactivo en turno humano");

    /* Prueba 15 */

    ejecutarTurnoHumano(
        &control,
        &partida
    );

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            0.2f
        ) == IA_GRAFICA_ESPERANDO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        0.2f
    ));

    assert(partida.jugadores[1].disparos == 1);

    pruebaSuperada("Nuevo turno con temporizador limpio");

    /* Prueba 16 */

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            0.0f
        ) == IA_GRAFICA_ESPERANDO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        0.2f
    ));

    pruebaSuperada("Incremento cero ignorado");

    /* Prueba 17 */

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            -1.0f
        ) == IA_GRAFICA_ESPERANDO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        0.2f
    ));

    pruebaSuperada("Incremento negativo ignorado");

    /* Prueba 18 */

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            NAN
        ) == IA_GRAFICA_ESPERANDO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        0.2f
    ));

    pruebaSuperada("Valor NaN ignorado");

    /* Prueba 19 */

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            INFINITY
        ) == IA_GRAFICA_ESPERANDO
    );

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        0.2f
    ));

    pruebaSuperada("Valor infinito ignorado");

    /* Prueba 20 */

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            100.0f
        ) == IA_GRAFICA_DISPARO_REALIZADO
    );

    assert(partida.jugadores[1].disparos == 2);

    assert(valoresIguales(
        iaGrafica.tiempoAcumulado,
        TIEMPO_ESPERA_IA
    ));

    pruebaSuperada("Incremento grande limitado");

    /* Prueba 21 */

    prepararPartida(
        &partida,
        &control,
        &iaGrafica,
        MODO_PVP,
        IA_NORMAL
    );

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            5.0f
        ) == IA_GRAFICA_INACTIVA
    );

    assert(partida.jugadores[1].disparos == 0);

    pruebaSuperada("IA desactivada en PvP");

    /* Prueba 22 */

    prepararTurnoIA(
        &partida,
        &control,
        &iaGrafica,
        IA_NORMAL
    );

    actualizarIAGrafica(
        &iaGrafica,
        &control,
        &partida,
        0.5f
    );

    cancelarCombateGrafico(&control);

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            5.0f
        ) == IA_GRAFICA_INACTIVA
    );

    assert(iaGrafica.tiempoAcumulado == 0.0f);

    assert(partida.jugadores[1].disparos == 0);

    pruebaSuperada("Cancelacion durante la espera");

    /* Prueba 23 */

    prepararTurnoIA(
        &partida,
        &control,
        &iaGrafica,
        IA_NORMAL
    );

    partida.finalizada = 1;
    partida.ganador = 0;

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            &partida,
            5.0f
        ) == IA_GRAFICA_INACTIVA
    );

    assert(partida.jugadores[1].disparos == 0);

    pruebaSuperada("Partida finalizada protegida");

    /* Prueba 24 */

    inicializarIAGrafica(NULL);
    reiniciarIAGrafica(NULL);

    assert(obtenerProgresoIAGrafica(NULL) == 0.0f);

    assert(
        actualizarIAGrafica(
            NULL,
            &control,
            &partida,
            1.0f
        ) == IA_GRAFICA_ERROR
    );

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            NULL,
            &partida,
            1.0f
        ) == IA_GRAFICA_ERROR
    );

    assert(
        actualizarIAGrafica(
            &iaGrafica,
            &control,
            NULL,
            1.0f
        ) == IA_GRAFICA_ERROR
    );

    pruebaSuperada("Punteros nulos protegidos");

    /* Prueba 25 */

    float tiemposInvalidos[] =
    {
        0.0f,
        -1.0f,
        NAN,
        INFINITY
    };

    for (int i = 0; i < 4; i++)
    {
        prepararTurnoIA(
            &partida,
            &control,
            &iaGrafica,
            IA_NORMAL
        );

        iaGrafica.tiempoEspera =
            tiemposInvalidos[i];

        assert(
            actualizarIAGrafica(
                &iaGrafica,
                &control,
                &partida,
                5.0f
            ) == IA_GRAFICA_ERROR
        );

        assert(
            obtenerProgresoIAGrafica(&iaGrafica)
            == 0.0f
        );

        /* El error impide reintentos automaticos */

        iaGrafica.tiempoEspera =
            TIEMPO_ESPERA_IA;

        assert(
            actualizarIAGrafica(
                &iaGrafica,
                &control,
                &partida,
                5.0f
            ) == IA_GRAFICA_ERROR
        );

        assert(partida.jugadores[1].disparos == 0);

        reiniciarIAGrafica(&iaGrafica);

        assert(
            actualizarIAGrafica(
                &iaGrafica,
                &control,
                &partida,
                2.0f
            ) == IA_GRAFICA_DISPARO_REALIZADO
        );
    }

    pruebaSuperada("Configuraciones invalidas y recuperacion");

    /* Prueba 26 */

    int frames30 =
        simularFotogramas(30, IA_NORMAL);

    pruebaSuperada("Temporizador a 30 FPS");

    /* Prueba 27 */

    int frames60 =
        simularFotogramas(60, IA_NORMAL);

    pruebaSuperada("Temporizador a 60 FPS");

    /* Prueba 28 */

    int frames120 =
        simularFotogramas(120, IA_NORMAL);

    pruebaSuperada("Temporizador a 120 FPS");

    /* Prueba 29 */

    int frames144 =
        simularFotogramas(144, IA_NORMAL);

    pruebaSuperada("Temporizador a 144 FPS");

    /* Prueba 30 */

    DificultadIA dificultades[] =
    {
        IA_FACIL,
        IA_NORMAL,
        IA_DIFICIL
    };

    int frecuencias[] =
    {
        30,
        60,
        120,
        144
    };

    int simulaciones = 0;

    for (int d = 0; d < 3; d++)
    {
        for (int f = 0; f < 4; f++)
        {
            for (int i = 0; i < 100; i++)
            {
                simularFotogramas(
                    frecuencias[f],
                    dificultades[d]
                );

                simulaciones++;
            }
        }
    }

    assert(simulaciones == 1200);

    pruebaSuperada("1200 simulaciones del temporizador");

    assert(pruebasSuperadas == 30);

    printf("\n====================================\n");

    printf(
        "RESULTADO: %d/30 PRUEBAS\n",
        pruebasSuperadas
    );

    printf(
        "SIMULACIONES: %d/1200\n",
        simulaciones
    );

    printf("\nPRECISION TEMPORAL\n");

    printf(
        "30 FPS:  %d frames - %.4f s\n",
        frames30,
        (float)frames30 / 30.0f
    );

    printf(
        "60 FPS:  %d frames - %.4f s\n",
        frames60,
        (float)frames60 / 60.0f
    );

    printf(
        "120 FPS: %d frames - %.4f s\n",
        frames120,
        (float)frames120 / 120.0f
    );

    printf(
        "144 FPS: %d frames - %.4f s\n",
        frames144,
        (float)frames144 / 144.0f
    );

    printf("\nTEMPORIZADOR DE IA SUPERADO\n");

    printf("====================================\n");

    return 0;
}