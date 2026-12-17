#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>

#include "graphics/disparo_grafico.h"
#include "core/combate.h"

/* Mostrar una prueba superada */

static void pruebaSuperada(
    int id,
    const char *nombre
)
{
    printf("[OK] %d - %s\n", id, nombre);
}

/* Verificar el estado visual de una casilla */

static void verificarEstado(
    const Tablero *tablero,
    int fila,
    int columna,
    EstadoCasillaGrafica esperado
)
{
    assert(
        obtenerEstadoCasillaGrafica(
            tablero,
            fila,
            columna
        ) == esperado
    );
}

/* Simular combates sobre flotas aleatorias */

static void probarFlotasAleatorias(void)
{
    for (int simulacion = 0;
         simulacion < 1000;
         simulacion++)
    {
        Tablero tablero;

        inicializarTablero(&tablero);

        colocarBarcosAleatoriamente(&tablero);

        /* Todas las posiciones deben estar ocultas */

        for (int f = 0; f < TAM_TABLERO; f++)
        {
            for (int c = 0; c < TAM_TABLERO; c++)
            {
                verificarEstado(
                    &tablero,
                    f,
                    c,
                    CASILLA_GRAFICA_DESCONOCIDA
                );
            }
        }

        /* Disparar sobre todas las casillas */

        for (int f = 0; f < TAM_TABLERO; f++)
        {
            for (int c = 0; c < TAM_TABLERO; c++)
            {
                ResultadoDisparo resultado =
                    realizarDisparo(
                        &tablero,
                        f,
                        c
                    );

                EstadoCasillaGrafica esperado;

                switch (resultado)
                {
                    case RESULTADO_AGUA:

                        esperado = CASILLA_GRAFICA_AGUA;

                        break;

                    case RESULTADO_IMPACTO:

                        esperado = CASILLA_GRAFICA_IMPACTO;

                        break;

                    case RESULTADO_HUNDIMIENTO:

                        esperado = CASILLA_GRAFICA_HUNDIDA;

                        break;

                    default:

                        assert(0);

                        esperado =
                            CASILLA_GRAFICA_DESCONOCIDA;

                        break;
                }

                verificarEstado(
                    &tablero,
                    f,
                    c,
                    esperado
                );
            }
        }

        /* Verificar el estado final */

        int aguas = 0;
        int hundidas = 0;

        for (int f = 0; f < TAM_TABLERO; f++)
        {
            for (int c = 0; c < TAM_TABLERO; c++)
            {
                EstadoCasillaGrafica estado =
                    obtenerEstadoCasillaGrafica(
                        &tablero,
                        f,
                        c
                    );

                if (estado == CASILLA_GRAFICA_AGUA)
                {
                    aguas++;
                }
                else if (
                    estado == CASILLA_GRAFICA_HUNDIDA
                )
                {
                    hundidas++;
                }
                else
                {
                    assert(0);
                }
            }
        }

        assert(aguas == 128);
        assert(hundidas == 16);
        assert(comprobarVictoria(&tablero));
    }
}

int main(void)
{
    srand(12345);

    Tablero tablero;

    inicializarTablero(&tablero);

    /* Prueba 196 */

    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            verificarEstado(
                &tablero,
                f,
                c,
                CASILLA_GRAFICA_DESCONOCIDA
            );
        }
    }

    pruebaSuperada(196, "Tablero vacio desconocido");

    /* Prueba 197 */

    assert(colocarBarco(
        &tablero,
        0,
        0,
        0,
        HORIZONTAL
    ));

    for (int c = 0; c < 4; c++)
    {
        verificarEstado(
            &tablero,
            0,
            c,
            CASILLA_GRAFICA_DESCONOCIDA
        );
    }

    pruebaSuperada(197, "Embarcacion oculta");

    /* Prueba 198 */

    assert(
        realizarDisparo(&tablero, 5, 5)
        == RESULTADO_AGUA
    );

    verificarEstado(
        &tablero,
        5,
        5,
        CASILLA_GRAFICA_AGUA
    );

    pruebaSuperada(198, "Disparo al agua");

    /* Prueba 199 */

    assert(
        realizarDisparo(&tablero, 0, 0)
        == RESULTADO_IMPACTO
    );

    verificarEstado(
        &tablero,
        0,
        0,
        CASILLA_GRAFICA_IMPACTO
    );

    pruebaSuperada(199, "Primer impacto");

    /* Prueba 200 */

    for (int c = 1; c < 4; c++)
    {
        verificarEstado(
            &tablero,
            0,
            c,
            CASILLA_GRAFICA_DESCONOCIDA
        );
    }

    pruebaSuperada(200, "Resto del barco oculto");

    /* Prueba 201 */

    assert(
        realizarDisparo(&tablero, 0, 1)
        == RESULTADO_IMPACTO
    );

    verificarEstado(
        &tablero,
        0,
        1,
        CASILLA_GRAFICA_IMPACTO
    );

    pruebaSuperada(201, "Segundo impacto");

    /* Prueba 202 */

    assert(
        realizarDisparo(&tablero, 0, 2)
        == RESULTADO_IMPACTO
    );

    verificarEstado(
        &tablero,
        0,
        2,
        CASILLA_GRAFICA_IMPACTO
    );

    pruebaSuperada(202, "Tercer impacto");

    /* Prueba 203 */

    assert(
        realizarDisparo(&tablero, 0, 3)
        == RESULTADO_HUNDIMIENTO
    );

    verificarEstado(
        &tablero,
        0,
        3,
        CASILLA_GRAFICA_HUNDIDA
    );

    pruebaSuperada(203, "Portaviones hundido");

    /* Prueba 204 */

    for (int c = 0; c < 4; c++)
    {
        verificarEstado(
            &tablero,
            0,
            c,
            CASILLA_GRAFICA_HUNDIDA
        );
    }

    pruebaSuperada(204, "Impactos anteriores actualizados");

    /* Prueba 205 */

    verificarEstado(
        &tablero,
        5,
        5,
        CASILLA_GRAFICA_AGUA
    );

    pruebaSuperada(205, "Agua conservada");

    /* Prueba 206 */

    assert(
        realizarDisparo(&tablero, 0, 0)
        == DISPARO_INVALIDO
    );

    verificarEstado(
        &tablero,
        0,
        0,
        CASILLA_GRAFICA_HUNDIDA
    );

    assert(tablero.barcos[0].impactos == 4);

    pruebaSuperada(206, "Disparo repetido rechazado");

    /* Prueba 207 */

    assert(colocarBarco(
        &tablero,
        3,
        2,
        8,
        VERTICAL
    ));

    verificarEstado(
        &tablero,
        2,
        8,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    verificarEstado(
        &tablero,
        3,
        8,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    pruebaSuperada(207, "Embarcaciones independientes");

    /* Prueba 208 */

    assert(
        realizarDisparo(&tablero, 2, 8)
        == RESULTADO_IMPACTO
    );

    verificarEstado(
        &tablero,
        2,
        8,
        CASILLA_GRAFICA_IMPACTO
    );

    verificarEstado(
        &tablero,
        3,
        8,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    pruebaSuperada(208, "Impacto vertical");

    /* Prueba 209 */

    assert(
        realizarDisparo(&tablero, 3, 8)
        == RESULTADO_HUNDIMIENTO
    );

    verificarEstado(
        &tablero,
        2,
        8,
        CASILLA_GRAFICA_HUNDIDA
    );

    verificarEstado(
        &tablero,
        3,
        8,
        CASILLA_GRAFICA_HUNDIDA
    );

    pruebaSuperada(209, "Hundimiento vertical");

    /* Prueba 210 */

    assert(colocarBarco(
        &tablero,
        4,
        11,
        10,
        HORIZONTAL
    ));

    assert(
        realizarDisparo(&tablero, 11, 10)
        == RESULTADO_IMPACTO
    );

    assert(
        realizarDisparo(&tablero, 11, 11)
        == RESULTADO_HUNDIMIENTO
    );

    verificarEstado(
        &tablero,
        11,
        10,
        CASILLA_GRAFICA_HUNDIDA
    );

    verificarEstado(
        &tablero,
        11,
        11,
        CASILLA_GRAFICA_HUNDIDA
    );

    pruebaSuperada(210, "Hundimiento en limite");

    /* Prueba 211 */

    verificarEstado(
        &tablero,
        -1,
        0,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    verificarEstado(
        &tablero,
        0,
        -1,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    pruebaSuperada(211, "Coordenadas negativas");

    /* Prueba 212 */

    verificarEstado(
        &tablero,
        TAM_TABLERO,
        0,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    verificarEstado(
        &tablero,
        0,
        TAM_TABLERO,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    pruebaSuperada(212, "Coordenadas fuera del tablero");

    /* Prueba 213 */

    verificarEstado(
        NULL,
        0,
        0,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    dibujarDisparoGrafico(
        NULL,
        &tablero,
        0,
        0
    );

    dibujarDisparosGraficos(
        NULL,
        &tablero
    );

    pruebaSuperada(213, "Punteros nulos");

    /* Prueba 214 */

    tablero.casillas[6][6].disparada = 1;
    tablero.casillas[6][6].idBarco = NUM_BARCOS;

    verificarEstado(
        &tablero,
        6,
        6,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    tablero.casillas[6][6].idBarco = -2;

    verificarEstado(
        &tablero,
        6,
        6,
        CASILLA_GRAFICA_DESCONOCIDA
    );

    pruebaSuperada(214, "Identificador invalido");

    /* Prueba 215 */

    probarFlotasAleatorias();

    pruebaSuperada(215, "1000 flotas simuladas");

    printf("\n====================================\n");
    printf("RESULTADO: 20/20 PRUEBAS SUPERADAS\n");
    printf("FLOTAS SIMULADAS: 1000\n");
    printf("DISPAROS SIMULADOS: 144000\n");
    printf("====================================\n");

    return 0;
}