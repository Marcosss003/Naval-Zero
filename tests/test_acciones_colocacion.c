#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>

#include "graphics/acciones_colocacion.h"

/* Contar las casillas ocupadas */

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

/* Verificar una flota completa */

static void verificarFlota(
    const Tablero *tablero
)
{
    assert(contarCasillasOcupadas(tablero) == 16);

    for (int i = 0; i < NUM_BARCOS; i++)
    {
        const Barco *barco =
            &tablero->barcos[i];

        int cantidad = 0;

        for (int f = 0; f < TAM_TABLERO; f++)
        {
            for (int c = 0; c < TAM_TABLERO; c++)
            {
                if (tablero->casillas[f][c].idBarco == i)
                {
                    cantidad++;
                }
            }
        }

        assert(cantidad == barco->longitud);

        for (int j = 0; j < barco->longitud; j++)
        {
            int fila = barco->fila;
            int columna = barco->columna;

            if (barco->orientacion == HORIZONTAL)
            {
                columna += j;
            }
            else
            {
                fila += j;
            }

            assert(coordenadasValidas(fila, columna));

            assert(
                tablero->casillas[fila][columna].idBarco
                == i
            );
        }
    }
}

/* Mostrar una prueba superada */

static void pruebaSuperada(
    int id,
    const char *nombre
)
{
    printf("[OK] %d - %s\n", id, nombre);
}

int main(void)
{
    srand(12345);

    Tablero tablero;

    ColocacionGrafica colocacion;

    inicializarColocacionGrafica(
        &colocacion,
        &tablero
    );

    /* Prueba 156 */

    assert(colocacion.control.barcosColocados == 0);
    assert(colocacion.control.barcoActual == 0);
    assert(colocacion.control.orientacion == HORIZONTAL);
    assert(contarCasillasOcupadas(&tablero) == 0);

    pruebaSuperada(156, "Inicializacion correcta");

    /* Prueba 157 */

    assert(procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_ROTAR
    ));

    assert(colocacion.control.orientacion == VERTICAL);

    pruebaSuperada(157, "Rotacion vertical");

    /* Prueba 158 */

    assert(procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_ROTAR
    ));

    assert(colocacion.control.orientacion == HORIZONTAL);

    pruebaSuperada(158, "Segunda rotacion horizontal");

    /* Prueba 159 */

    colocacion.filaSeleccionada = 0;
    colocacion.columnaSeleccionada = 0;

    assert(procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_COLOCAR
    ));

    assert(colocacion.control.barcosColocados == 1);
    assert(colocacion.control.barcoActual == 1);
    assert(contarCasillasOcupadas(&tablero) == 4);

    pruebaSuperada(159, "Colocacion valida");

    /* Prueba 160 */

    assert(colocacion.filaSeleccionada == -1);
    assert(colocacion.columnaSeleccionada == -1);

    pruebaSuperada(160, "Limpieza de coordenadas");

    /* Prueba 161 */

    colocacion.filaSeleccionada = 0;
    colocacion.columnaSeleccionada = 2;

    assert(!procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_COLOCAR
    ));

    assert(colocacion.control.barcosColocados == 1);
    assert(contarCasillasOcupadas(&tablero) == 4);

    pruebaSuperada(161, "Superposicion rechazada");

    /* Prueba 162 */

    colocacion.filaSeleccionada = -1;
    colocacion.columnaSeleccionada = 0;

    assert(!procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_COLOCAR
    ));

    assert(colocacion.control.barcosColocados == 1);

    pruebaSuperada(162, "Coordenadas negativas rechazadas");

    /* Prueba 163 */

    colocacion.filaSeleccionada = 5;
    colocacion.columnaSeleccionada = 11;

    assert(!procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_COLOCAR
    ));

    assert(contarCasillasOcupadas(&tablero) == 4);

    pruebaSuperada(163, "Desbordamiento rechazado");

    /* Prueba 164 */

    assert(procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_ALEATORIA
    ));

    assert(colocacionCompleta(&colocacion.control));

    verificarFlota(&tablero);

    pruebaSuperada(164, "Generacion aleatoria");

    /* Prueba 165 */

    for (int i = 0; i < 1000; i++)
    {
        assert(procesarAccionColocacion(
            &colocacion,
            &tablero,
            ACCION_COLOCACION_ALEATORIA
        ));

        assert(colocacionCompleta(&colocacion.control));

        verificarFlota(&tablero);
    }

    pruebaSuperada(165, "1000 regeneraciones validas");

    /* Prueba 166 */

    assert(!procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_ROTAR
    ));

    assert(colocacion.control.orientacion == HORIZONTAL);

    pruebaSuperada(166, "Rotacion bloqueada");

    /* Prueba 167 */

    assert(procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_REINICIAR
    ));

    assert(contarCasillasOcupadas(&tablero) == 0);
    assert(colocacion.control.barcosColocados == 0);
    assert(colocacion.control.barcoActual == 0);
    assert(colocacion.control.orientacion == HORIZONTAL);
    assert(colocacion.filaSeleccionada == -1);
    assert(colocacion.columnaSeleccionada == -1);

    pruebaSuperada(167, "Reinicio completo");

    /* Prueba 168 */

    colocacion.filaSeleccionada = 2;
    colocacion.columnaSeleccionada = 2;

    assert(procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_COLOCAR
    ));

    assert(colocacion.control.barcosColocados == 1);

    pruebaSuperada(168, "Colocacion despues de reiniciar");

    /* Prueba 169 */

    assert(!procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_NINGUNA
    ));

    assert(!procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_VOLVER
    ));

    assert(!procesarAccionColocacion(
        &colocacion,
        &tablero,
        ACCION_COLOCACION_CONTINUAR
    ));

    assert(colocacion.control.barcosColocados == 1);
    assert(contarCasillasOcupadas(&tablero) == 4);

    pruebaSuperada(169, "Acciones de navegacion ignoradas");

    /* Prueba 170 */

    assert(!procesarAccionColocacion(
        NULL,
        &tablero,
        ACCION_COLOCACION_ROTAR
    ));

    assert(!procesarAccionColocacion(
        &colocacion,
        NULL,
        ACCION_COLOCACION_REINICIAR
    ));

    assert(!procesarAccionColocacion(
        NULL,
        NULL,
        ACCION_COLOCACION_ALEATORIA
    ));

    pruebaSuperada(170, "Seguridad ante punteros nulos");

    printf("\n====================================\n");
    printf("RESULTADO: 15/15 PRUEBAS SUPERADAS\n");
    printf("REGENERACIONES DE FLOTA: 1000\n");
    printf("====================================\n");

    return 0;
}