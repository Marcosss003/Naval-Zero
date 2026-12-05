#include <stdio.h>
#include "tablero.h"

void inicializarTablero(Tablero *tablero)
{
    int fila;
    int columna;

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            tablero->casillas[fila][columna] = AGUA;
        }
    }
}

static void colocarBarco(Tablero *tablero, int fila,
                         int columna, int longitud,
                         int vertical, char tipo)
{
    int i;

    for (i = 0; i < longitud; i++)
    {
        if (vertical == 1)
        {
            tablero->casillas[fila + i][columna] = tipo;
        }
        else
        {
            tablero->casillas[fila][columna + i] = tipo;
        }
    }
}

void colocarBarcos(Tablero *tablero, int jugador)
{
    if (jugador == 1)
    {
        // Portaviones
        colocarBarco(tablero, 1, 1, 4, 0, PORTAVIONES);

        // Cruceros
        colocarBarco(tablero, 3, 7, 3, 1, CRUCERO);
        colocarBarco(tablero, 8, 2, 3, 0, CRUCERO);

        // Patrulleros
        colocarBarco(tablero, 1, 9, 2, 0, PATRULLERO);
        colocarBarco(tablero, 5, 3, 2, 1, PATRULLERO);
        colocarBarco(tablero, 10, 8, 2, 0, PATRULLERO);
    }
    else if (jugador == 2)
    {
        // Portaviones
        colocarBarco(tablero, 2, 2, 4, 1, PORTAVIONES);

        // Cruceros
        colocarBarco(tablero, 1, 7, 3, 0, CRUCERO);
        colocarBarco(tablero, 7, 6, 3, 1, CRUCERO);

        // Patrulleros
        colocarBarco(tablero, 4, 9, 2, 0, PATRULLERO);
        colocarBarco(tablero, 9, 1, 2, 0, PATRULLERO);
        colocarBarco(tablero, 10, 10, 2, 1, PATRULLERO);
    }
}

void mostrarTablero(const Tablero *tablero)
{
    int fila;
    int columna;

    printf("\n    ");

    for (columna = 0; columna < TAM_TABLERO; columna++)
    {
        printf("%2d ", columna + 1);
    }

    printf("\n   +");

    for (columna = 0; columna < TAM_TABLERO; columna++)
    {
        printf("---");
    }

    printf("+\n");

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        printf(" %c |", 'A' + fila);

        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            printf(" %c ", tablero->casillas[fila][columna]);
        }

        printf("|\n");
    }

    printf("   +");

    for (columna = 0; columna < TAM_TABLERO; columna++)
    {
        printf("---");
    }

    printf("+\n");
}

void iniciarPartida(void)
{
    Tablero tablero1;
    Tablero tablero2;

    inicializarTablero(&tablero1);
    inicializarTablero(&tablero2);

    colocarBarcos(&tablero1, 1);
    colocarBarcos(&tablero2, 2);

    printf("\n==================================\n");
    printf("          NUEVA PARTIDA\n");
    printf("==================================\n");

    printf("\nTABLERO DEL JUGADOR 1\n");
    mostrarTablero(&tablero1);

    printf("\nTABLERO DEL JUGADOR 2\n");
    mostrarTablero(&tablero2);

    printf("\nLEYENDA:\n");
    printf("~ : Agua\n");
    printf("P : Portaviones\n");
    printf("C : Crucero\n");
    printf("T : Patrullero\n");

    printf("\nPulsa ENTER para volver al menu principal...");
    getchar();
}