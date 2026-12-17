
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "core/colocacion.h"

static void prepararEntrada(const char *entrada)
{
    FILE *archivo;

    archivo = fopen("entrada_test.txt", "w");

    if (archivo == NULL)
    {
        fprintf(stderr, "Error al crear archivo temporal.\n");
        exit(EXIT_FAILURE);
    }

    fputs(entrada, archivo);
    fclose(archivo);

    if (freopen("entrada_test.txt", "r", stdin) == NULL)
    {
        fprintf(stderr, "Error al redirigir la entrada.\n");
        exit(EXIT_FAILURE);
    }
}

void probarModoManual(void)
{
    prepararEntrada("1\n");

    assert(seleccionarModoColocacion() == 1);

    printf("[OK] Seleccion del modo manual\n");
}

void probarModoAleatorio(void)
{
    prepararEntrada("2\n");

    assert(seleccionarModoColocacion() == 2);

    printf("[OK] Seleccion del modo aleatorio\n");
}

void probarCancelacionMenu(void)
{
    prepararEntrada("3\n");

    assert(seleccionarModoColocacion() == 3);

    printf("[OK] Cancelacion del menu\n");
}

void probarModoIncorrecto(void)
{
    prepararEntrada("8\nhola\n2\n");

    assert(seleccionarModoColocacion() == 2);

    printf("[OK] Rechazo de opciones incorrectas\n");
}

void probarCoordenadasValidas(void)
{
    int fila;
    int columna;

    prepararEntrada("B5\n");

    assert(leerCoordenadas(&fila, &columna) == 1);

    assert(fila == 1);
    assert(columna == 4);

    printf("[OK] Lectura de coordenadas validas\n");
}

void probarCoordenadasLimite(void)
{
    int fila;
    int columna;

    prepararEntrada("A1\nL12\n");

    assert(leerCoordenadas(&fila, &columna) == 1);
    assert(fila == 0);
    assert(columna == 0);

    assert(leerCoordenadas(&fila, &columna) == 1);
    assert(fila == 11);
    assert(columna == 11);

    printf("[OK] Coordenadas limite\n");
}

void probarMinusculas(void)
{
    int fila;
    int columna;

    prepararEntrada("c7\n");

    assert(leerCoordenadas(&fila, &columna) == 1);

    assert(fila == 2);
    assert(columna == 6);

    printf("[OK] Coordenadas en minusculas\n");
}

void probarCoordenadasIncorrectas(void)
{
    int fila;
    int columna;

    prepararEntrada("M5\nA13\nA0\nHola\nD4\n");

    assert(leerCoordenadas(&fila, &columna) == 1);

    assert(fila == 3);
    assert(columna == 3);

    printf("[OK] Rechazo de coordenadas incorrectas\n");
}

void probarOrientacionHorizontal(void)
{
    Orientacion orientacion;

    prepararEntrada("H\n");

    assert(leerOrientacion(&orientacion) == 1);
    assert(orientacion == HORIZONTAL);

    printf("[OK] Orientacion horizontal\n");
}

void probarOrientacionVertical(void)
{
    Orientacion orientacion;

    prepararEntrada("v\n");

    assert(leerOrientacion(&orientacion) == 1);
    assert(orientacion == VERTICAL);

    printf("[OK] Orientacion vertical\n");
}

void probarOrientacionIncorrecta(void)
{
    Orientacion orientacion;

    prepararEntrada("X\n5\nH\n");

    assert(leerOrientacion(&orientacion) == 1);
    assert(orientacion == HORIZONTAL);

    printf("[OK] Rechazo de orientaciones incorrectas\n");
}

void probarCancelacionCoordenadas(void)
{
    int fila;
    int columna;

    prepararEntrada("Q\n");

    assert(leerCoordenadas(&fila, &columna) == 0);

    printf("[OK] Cancelacion de coordenadas\n");
}

void probarCancelacionOrientacion(void)
{
    Orientacion orientacion;

    prepararEntrada("Q\n");

    assert(leerOrientacion(&orientacion) == 0);

    printf("[OK] Cancelacion de orientacion\n");
}

void probarDespliegueManual(void)
{
    Tablero tablero;
    int i;
    int fila;
    int columna;
    int ocupadas = 0;

    inicializarTablero(&tablero);

    prepararEntrada(
        "1\n"
        "B2\nH\n"
        "D8\nV\n"
        "I3\nH\n"
        "B10\nH\n"
        "F4\nV\n"
        "K9\nH\n"
    );

    assert(prepararFlota(&tablero) == 1);

    for (i = 0; i < NUM_BARCOS; i++)
    {
        assert(tablero.barcos[i].fila != -1);
        assert(tablero.barcos[i].columna != -1);
    }

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (tablero.casillas[fila][columna].idBarco
                != SIN_BARCO)
            {
                ocupadas++;
            }
        }
    }

    assert(ocupadas == 16);

    printf("[OK] Despliegue manual completo\n");
}

void probarDespliegueAleatorio(void)
{
    Tablero tablero;
    int i;

    inicializarTablero(&tablero);

    prepararEntrada("2\n");

    assert(prepararFlota(&tablero) == 1);

    for (i = 0; i < NUM_BARCOS; i++)
    {
        assert(tablero.barcos[i].fila != -1);
        assert(tablero.barcos[i].columna != -1);
    }

    printf("[OK] Despliegue aleatorio completo\n");
}

void probarCancelacionDespliegue(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    prepararEntrada("1\nQ\n");

    assert(prepararFlota(&tablero) == 0);

    printf("[OK] Cancelacion del despliegue\n");
}

int main(void)
{
    printf("\nNAVAL ZERO - UNIT TESTS\n");
    printf("Modulo: Colocacion\n\n");

    probarModoManual();
    probarModoAleatorio();
    probarCancelacionMenu();
    probarModoIncorrecto();

    probarCoordenadasValidas();
    probarCoordenadasLimite();
    probarMinusculas();
    probarCoordenadasIncorrectas();

    probarOrientacionHorizontal();
    probarOrientacionVertical();
    probarOrientacionIncorrecta();

    probarCancelacionCoordenadas();
    probarCancelacionOrientacion();

    probarDespliegueManual();
    probarDespliegueAleatorio();
    probarCancelacionDespliegue();

    fclose(stdin);
    remove("entrada_test.txt");

    printf("\nTodas las pruebas superadas.\n");

    return 0;
}
