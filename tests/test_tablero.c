
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "core/tablero.h"

void probarInicializacion(void)
{
    Tablero tablero;
    int fila;
    int columna;

    inicializarTablero(&tablero);

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            assert(tablero.casillas[fila][columna].idBarco
                   == SIN_BARCO);

            assert(tablero.casillas[fila][columna].disparada
                   == 0);
        }
    }

    printf("[OK] Inicializacion del tablero\n");
}

void probarFlota(void)
{
    Tablero tablero;
    int i;
    int longitudTotal = 0;

    inicializarTablero(&tablero);

    for (i = 0; i < NUM_BARCOS; i++)
    {
        assert(tablero.barcos[i].id == i);
        assert(tablero.barcos[i].impactos == 0);
        assert(tablero.barcos[i].fila == -1);

        longitudTotal += tablero.barcos[i].longitud;
    }

    assert(longitudTotal == 16);

    printf("[OK] Inicializacion de la flota\n");
}

void probarCoordenadas(void)
{
    assert(coordenadasValidas(0, 0) == 1);
    assert(coordenadasValidas(11, 11) == 1);

    assert(coordenadasValidas(-1, 0) == 0);
    assert(coordenadasValidas(0, -1) == 0);
    assert(coordenadasValidas(12, 0) == 0);
    assert(coordenadasValidas(0, 12) == 0);

    printf("[OK] Validacion de coordenadas\n");
}

void probarColocacionHorizontal(void)
{
    Tablero tablero;
    int i;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 2, 3,
                        HORIZONTAL) == 1);

    for (i = 0; i < 4; i++)
    {
        assert(tablero.casillas[2][3 + i].idBarco == 0);
    }

    printf("[OK] Colocacion horizontal\n");
}

void probarColocacionVertical(void)
{
    Tablero tablero;
    int i;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 2, 3,
                        VERTICAL) == 1);

    for (i = 0; i < 4; i++)
    {
        assert(tablero.casillas[2 + i][3].idBarco == 0);
    }

    printf("[OK] Colocacion vertical\n");
}

void probarLimites(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 0, 10,
                        HORIZONTAL) == 0);

    assert(colocarBarco(&tablero, 0, 10, 0,
                        VERTICAL) == 0);

    assert(tablero.barcos[0].fila == -1);

    printf("[OK] Limites del tablero\n");
}

void probarSolapamiento(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 2, 2,
                        HORIZONTAL) == 1);

    assert(colocarBarco(&tablero, 1, 1, 3,
                        VERTICAL) == 0);

    assert(tablero.barcos[1].fila == -1);

    printf("[OK] Prevencion de solapamientos\n");
}

void probarColocacionRepetida(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 0, 0,
                        HORIZONTAL) == 1);

    assert(colocarBarco(&tablero, 0, 5, 5,
                        VERTICAL) == 0);

    printf("[OK] Prevencion de colocacion repetida\n");
}

void probarFlotaAleatoria(void)
{
    Tablero tablero;
    int partida;
    int fila;
    int columna;
    int id;
    int i;
    int ocupadas;
    int contador[NUM_BARCOS];

    srand(12345);

    for (partida = 0; partida < 1000; partida++)
    {
        inicializarTablero(&tablero);
        colocarBarcosAleatoriamente(&tablero);

        ocupadas = 0;

        for (i = 0; i < NUM_BARCOS; i++)
        {
            contador[i] = 0;
        }

        for (fila = 0; fila < TAM_TABLERO; fila++)
        {
            for (columna = 0; columna < TAM_TABLERO; columna++)
            {
                id = tablero.casillas[fila][columna].idBarco;

                if (id != SIN_BARCO)
                {
                    assert(id >= 0 && id < NUM_BARCOS);

                    contador[id]++;
                    ocupadas++;
                }
            }
        }

        assert(ocupadas == 16);

        for (i = 0; i < NUM_BARCOS; i++)
        {
            assert(tablero.barcos[i].fila != -1);

            assert(contador[i] ==
                   tablero.barcos[i].longitud);
        }
    }

    printf("[OK] Generacion de 1000 flotas aleatorias\n");
}

int main(void)
{
    printf("\nNAVAL ZERO - UNIT TESTS\n");
    printf("Modulo: Tablero\n\n");

    probarInicializacion();
    probarFlota();
    probarCoordenadas();
    probarColocacionHorizontal();
    probarColocacionVertical();
    probarLimites();
    probarSolapamiento();
    probarColocacionRepetida();
    probarFlotaAleatoria();

    printf("\nTodas las pruebas superadas.\n");

    return 0;
}
