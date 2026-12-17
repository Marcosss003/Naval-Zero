#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>

#include "graphics/control_colocacion.h"

/* Funcion auxiliar para contar casillas ocupadas */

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

/* Funcion auxiliar para colocar una flota */

static void prepararFlotaManual(
    ControlColocacion *control,
    Tablero *tablero
)
{
    inicializarControlColocacion(
        control, tablero
    );

    assert(colocarBarcoActual(
        control, tablero, 0, 0
    ));

    assert(colocarBarcoActual(
        control, tablero, 2, 0
    ));

    assert(colocarBarcoActual(
        control, tablero, 4, 0
    ));

    assert(colocarBarcoActual(
        control, tablero, 6, 0
    ));

    assert(colocarBarcoActual(
        control, tablero, 8, 0
    ));

    assert(colocarBarcoActual(
        control, tablero, 10, 0
    ));
}

/* Prueba 136 */

static void testInicializacion(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(control.barcoActual == 0);
    assert(control.barcosColocados == 0);
    assert(control.orientacion == HORIZONTAL);
    assert(!colocacionCompleta(&control));
}

/* Prueba 137 */

static void testTableroVacio(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(contarCasillasOcupadas(&tablero) == 0);

    for (int i = 0; i < NUM_BARCOS; i++)
    {
        assert(tablero.barcos[i].fila == -1);
        assert(tablero.barcos[i].columna == -1);
    }
}

/* Prueba 138 */

static void testRotacionVertical(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    rotarBarcoActual(&control);

    assert(control.orientacion == VERTICAL);
}

/* Prueba 139 */

static void testDobleRotacion(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    rotarBarcoActual(&control);
    rotarBarcoActual(&control);

    assert(control.orientacion == HORIZONTAL);
}

/* Prueba 140 */

static void testPosicionHorizontal(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(validarColocacionActual(
        &control, &tablero, 0, 8
    ));
}

/* Prueba 141 */

static void testPosicionVertical(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    rotarBarcoActual(&control);

    assert(validarColocacionActual(
        &control, &tablero, 8, 11
    ));
}

/* Prueba 142 */

static void testDesbordamientoHorizontal(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(!validarColocacionActual(
        &control, &tablero, 0, 9
    ));
}

/* Prueba 143 */

static void testDesbordamientoVertical(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    rotarBarcoActual(&control);

    assert(!validarColocacionActual(
        &control, &tablero, 9, 0
    ));
}

/* Prueba 144 */

static void testCoordenadasNegativas(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(!validarColocacionActual(
        &control, &tablero, -1, 0
    ));

    assert(!validarColocacionActual(
        &control, &tablero, 0, -1
    ));
}

/* Prueba 145 */

static void testPrimerBarco(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(colocarBarcoActual(
        &control, &tablero, 0, 0
    ));

    assert(control.barcosColocados == 1);

    assert(tablero.barcos[0].fila == 0);
    assert(tablero.barcos[0].columna == 0);

    assert(contarCasillasOcupadas(&tablero) == 4);

    for (int c = 0; c < 4; c++)
    {
        assert(tablero.casillas[0][c].idBarco == 0);
    }
}

/* Prueba 146 */

static void testSuperposicion(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(colocarBarcoActual(
        &control, &tablero, 0, 0
    ));

    assert(!colocarBarcoActual(
        &control, &tablero, 0, 2
    ));

    assert(contarCasillasOcupadas(&tablero) == 4);
}

/* Prueba 147 */

static void testConservarEstado(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    rotarBarcoActual(&control);

    assert(!colocarBarcoActual(
        &control, &tablero, 11, 11
    ));

    assert(control.barcoActual == 0);
    assert(control.barcosColocados == 0);
    assert(control.orientacion == VERTICAL);

    assert(contarCasillasOcupadas(&tablero) == 0);
}

/* Prueba 148 */

static void testSiguienteBarco(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(colocarBarcoActual(
        &control, &tablero, 0, 0
    ));

    assert(control.barcoActual == 1);

    assert(colocarBarcoActual(
        &control, &tablero, 2, 0
    ));

    assert(control.barcoActual == 2);
    assert(control.barcosColocados == 2);
}

/* Prueba 149 */

static void testReinicioOrientacion(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    rotarBarcoActual(&control);

    assert(colocarBarcoActual(
        &control, &tablero, 0, 0
    ));

    assert(tablero.barcos[0].orientacion
           == VERTICAL);

    assert(control.orientacion == HORIZONTAL);
}

/* Prueba 150 */

static void testFlotaManualCompleta(void)
{
    ControlColocacion control;
    Tablero tablero;

    prepararFlotaManual(
        &control, &tablero
    );

    assert(colocacionCompleta(&control));

    assert(control.barcosColocados == NUM_BARCOS);
    assert(control.barcoActual == NUM_BARCOS);

    assert(contarCasillasOcupadas(&tablero) == 16);
}

/* Prueba 151 */

static void testBloqueoFlotaCompleta(void)
{
    ControlColocacion control;
    Tablero tablero;

    prepararFlotaManual(
        &control, &tablero
    );

    assert(!colocarBarcoActual(
        &control, &tablero, 11, 11
    ));

    rotarBarcoActual(&control);

    assert(control.orientacion == HORIZONTAL);
    assert(control.barcosColocados == NUM_BARCOS);
    assert(contarCasillasOcupadas(&tablero) == 16);
}

/* Prueba 152 */

static void testFlotaAleatoria(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    assert(colocarBarcoActual(
        &control, &tablero, 0, 0
    ));

    generarFlotaAleatoria(
        &control, &tablero
    );

    assert(colocacionCompleta(&control));
    assert(control.barcoActual == NUM_BARCOS);
    assert(control.barcosColocados == NUM_BARCOS);
    assert(control.orientacion == HORIZONTAL);

    assert(contarCasillasOcupadas(&tablero) == 16);
}

/* Prueba 153 */

static void testMilFlotasAleatorias(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    for (int prueba = 0;
         prueba < 1000;
         prueba++)
    {
        generarFlotaAleatoria(
            &control, &tablero
        );

        assert(colocacionCompleta(&control));

        assert(
            contarCasillasOcupadas(&tablero)
            == 16
        );

        int casillasPorBarco[NUM_BARCOS] = {0};

        for (int f = 0; f < TAM_TABLERO; f++)
        {
            for (int c = 0; c < TAM_TABLERO; c++)
            {
                int id =
                    tablero.casillas[f][c].idBarco;

                if (id != SIN_BARCO)
                {
                    assert(id >= 0);
                    assert(id < NUM_BARCOS);

                    casillasPorBarco[id]++;
                }
            }
        }

        for (int i = 0; i < NUM_BARCOS; i++)
        {
            const Barco *barco =
                &tablero.barcos[i];

            assert(coordenadasValidas(
                barco->fila,
                barco->columna
            ));

            assert(
                barco->orientacion == HORIZONTAL ||
                barco->orientacion == VERTICAL
            );

            assert(
                casillasPorBarco[i]
                == barco->longitud
            );

            for (int j = 0;
                 j < barco->longitud;
                 j++)
            {
                int f = barco->fila;
                int c = barco->columna;

                if (barco->orientacion == HORIZONTAL)
                {
                    c += j;
                }
                else
                {
                    f += j;
                }

                assert(coordenadasValidas(f, c));

                assert(
                    tablero.casillas[f][c].idBarco
                    == i
                );
            }
        }
    }

    printf(
        "      Flotas aleatorias validadas: 1000/1000\n"
    );
}

/* Prueba 154 */

static void testReinicioColocacion(void)
{
    ControlColocacion control;
    Tablero tablero;

    prepararFlotaManual(
        &control, &tablero
    );

    reiniciarColocacion(
        &control, &tablero
    );

    assert(control.barcoActual == 0);
    assert(control.barcosColocados == 0);
    assert(control.orientacion == HORIZONTAL);

    assert(!colocacionCompleta(&control));

    assert(contarCasillasOcupadas(&tablero) == 0);

    for (int i = 0; i < NUM_BARCOS; i++)
    {
        assert(tablero.barcos[i].fila == -1);
        assert(tablero.barcos[i].columna == -1);
    }
}

/* Prueba 155 */

static void testPunterosNulos(void)
{
    ControlColocacion control;
    Tablero tablero;

    inicializarControlColocacion(
        &control, &tablero
    );

    inicializarControlColocacion(NULL, &tablero);
    inicializarControlColocacion(&control, NULL);

    rotarBarcoActual(NULL);

    assert(!colocacionCompleta(NULL));

    assert(!validarColocacionActual(
        NULL, &tablero, 0, 0
    ));

    assert(!validarColocacionActual(
        &control, NULL, 0, 0
    ));

    assert(!colocarBarcoActual(
        NULL, &tablero, 0, 0
    ));

    assert(!colocarBarcoActual(
        &control, NULL, 0, 0
    ));

    generarFlotaAleatoria(NULL, &tablero);
    generarFlotaAleatoria(&control, NULL);

    reiniciarColocacion(NULL, &tablero);
    reiniciarColocacion(&control, NULL);

    assert(control.barcoActual == 0);
    assert(control.barcosColocados == 0);
    assert(contarCasillasOcupadas(&tablero) == 0);
}

/* Ejecucion de las pruebas */

int main(void)
{
    srand(12345);

    printf("====================================\n");
    printf(" NAVAL ZERO - PLACEMENT CONTROLLER\n");
    printf("====================================\n\n");

    testInicializacion();
    printf("[OK] 136 - Inicializacion\n");

    testTableroVacio();
    printf("[OK] 137 - Tablero vacio\n");

    testRotacionVertical();
    printf("[OK] 138 - Rotacion vertical\n");

    testDobleRotacion();
    printf("[OK] 139 - Doble rotacion\n");

    testPosicionHorizontal();
    printf("[OK] 140 - Posicion horizontal\n");

    testPosicionVertical();
    printf("[OK] 141 - Posicion vertical\n");

    testDesbordamientoHorizontal();
    printf("[OK] 142 - Desbordamiento horizontal\n");

    testDesbordamientoVertical();
    printf("[OK] 143 - Desbordamiento vertical\n");

    testCoordenadasNegativas();
    printf("[OK] 144 - Coordenadas negativas\n");

    testPrimerBarco();
    printf("[OK] 145 - Primer barco\n");

    testSuperposicion();
    printf("[OK] 146 - Superposicion\n");

    testConservarEstado();
    printf("[OK] 147 - Conservacion del estado\n");

    testSiguienteBarco();
    printf("[OK] 148 - Siguiente barco\n");

    testReinicioOrientacion();
    printf("[OK] 149 - Reinicio de orientacion\n");

    testFlotaManualCompleta();
    printf("[OK] 150 - Flota manual completa\n");

    testBloqueoFlotaCompleta();
    printf("[OK] 151 - Bloqueo de flota completa\n");

    testFlotaAleatoria();
    printf("[OK] 152 - Flota aleatoria\n");

    testMilFlotasAleatorias();
    printf("[OK] 153 - Mil flotas aleatorias\n");

    testReinicioColocacion();
    printf("[OK] 154 - Reinicio de colocacion\n");

    testPunterosNulos();
    printf("[OK] 155 - Punteros nulos\n");

    printf("\n====================================\n");
    printf(" RESULTADO: 20/20 PRUEBAS SUPERADAS\n");
    printf("====================================\n");

    return 0;
}