
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tablero.h"
#include "colocacion.h"

void inicializarTablero(Tablero *tablero)
{
    int fila;
    int columna;

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            tablero->casillas[fila][columna].idBarco = SIN_BARCO;
            tablero->casillas[fila][columna].disparada = 0;
        }
    }

    inicializarFlota(tablero);
}

void inicializarFlota(Tablero *tablero)
{
    inicializarBarco(&tablero->barcos[0], 0, TIPO_PORTAVIONES);

    inicializarBarco(&tablero->barcos[1], 1, TIPO_CRUCERO);
    inicializarBarco(&tablero->barcos[2], 2, TIPO_CRUCERO);

    inicializarBarco(&tablero->barcos[3], 3, TIPO_PATRULLERO);
    inicializarBarco(&tablero->barcos[4], 4, TIPO_PATRULLERO);
    inicializarBarco(&tablero->barcos[5], 5, TIPO_PATRULLERO);
}

int coordenadasValidas(int fila, int columna)
{
    return fila >= 0 && fila < TAM_TABLERO &&
           columna >= 0 && columna < TAM_TABLERO;
}

int posicionValida(const Tablero *tablero, int idBarco,
                   int fila, int columna,
                   Orientacion orientacion)
{
    int i;
    int filaActual;
    int columnaActual;
    int longitud;

    if (idBarco < 0 || idBarco >= NUM_BARCOS)
    {
        return 0;
    }

    if (orientacion != HORIZONTAL && orientacion != VERTICAL)
    {
        return 0;
    }

    if (tablero->barcos[idBarco].fila != -1)
    {
        return 0;
    }

    if (!coordenadasValidas(fila, columna))
    {
        return 0;
    }

    longitud = tablero->barcos[idBarco].longitud;

    for (i = 0; i < longitud; i++)
    {
        filaActual = fila;
        columnaActual = columna;

        if (orientacion == VERTICAL)
        {
            filaActual += i;
        }
        else
        {
            columnaActual += i;
        }

        if (!coordenadasValidas(filaActual, columnaActual))
        {
            return 0;
        }

        if (tablero->casillas[filaActual][columnaActual].idBarco
            != SIN_BARCO)
        {
            return 0;
        }
    }

    return 1;
}

int colocarBarco(Tablero *tablero, int idBarco,
                 int fila, int columna,
                 Orientacion orientacion)
{
    int i;
    int filaActual;
    int columnaActual;

    if (!posicionValida(tablero, idBarco, fila,
                        columna, orientacion))
    {
        return 0;
    }

    posicionarBarco(&tablero->barcos[idBarco],
                    fila, columna, orientacion);

    for (i = 0; i < tablero->barcos[idBarco].longitud; i++)
    {
        filaActual = fila;
        columnaActual = columna;

        if (orientacion == VERTICAL)
        {
            filaActual += i;
        }
        else
        {
            columnaActual += i;
        }

        tablero->casillas[filaActual][columnaActual].idBarco =
            idBarco;
    }

    return 1;
}

void colocarBarcosAleatoriamente(Tablero *tablero)
{
    int idBarco;
    int fila;
    int columna;
    Orientacion orientacion;

    for (idBarco = 0; idBarco < NUM_BARCOS; idBarco++)
    {
        if (tablero->barcos[idBarco].fila != -1)
        {
            continue;
        }

        do
        {
            fila = rand() % TAM_TABLERO;
            columna = rand() % TAM_TABLERO;

            orientacion = rand() % 2 == 0
                          ? HORIZONTAL : VERTICAL;

        } while (!colocarBarco(tablero, idBarco,
                               fila, columna, orientacion));
    }
}

static char obtenerSimboloBarco(TipoBarco tipo)
{
    switch (tipo)
    {
        case TIPO_PORTAVIONES:
            return PORTAVIONES;

        case TIPO_CRUCERO:
            return CRUCERO;

        case TIPO_PATRULLERO:
            return PATRULLERO;

        default:
            return '?';
    }
}

static char obtenerSimboloCasilla(const Tablero *tablero,
                                  int fila, int columna,
                                  int ocultarBarcos)
{
    Casilla casilla = tablero->casillas[fila][columna];

    if (casilla.disparada)
    {
        if (casilla.idBarco == SIN_BARCO)
        {
            return DISPARO_AGUA;
        }

        return IMPACTO;
    }

    if (ocultarBarcos || casilla.idBarco == SIN_BARCO)
    {
        return AGUA;
    }

    return obtenerSimboloBarco(
        tablero->barcos[casilla.idBarco].tipo);
}

static void imprimirTablero(const Tablero *tablero,
                            int ocultarBarcos)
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
            printf(" %c ", obtenerSimboloCasilla(
                tablero, fila, columna, ocultarBarcos));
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

void mostrarTablero(const Tablero *tablero)
{
    imprimirTablero(tablero, 0);
}

void mostrarTableroEnemigo(const Tablero *tablero)
{
    imprimirTablero(tablero, 1);
}

void iniciarPartida(void)
{
    Tablero tablero1;
    Tablero tablero2;

    static int semillaInicializada = 0;

    if (!semillaInicializada)
    {
        srand((unsigned int)time(NULL));
        semillaInicializada = 1;
    }

    inicializarTablero(&tablero1);
    inicializarTablero(&tablero2);

    printf("\n==================================\n");
    printf("          NUEVA PARTIDA\n");
    printf("==================================\n");

    printf("\nDESPLIEGUE DEL JUGADOR 1\n");

    if (!prepararFlota(&tablero1))
    {
        printf("\nPartida cancelada.\n");
        return;
    }

    printf("\nPulsa ENTER para pasar al jugador 2...");
    getchar();

    system("cls");

    printf("\nDESPLIEGUE DEL JUGADOR 2\n");

    if (!prepararFlota(&tablero2))
    {
        printf("\nPartida cancelada.\n");
        return;
    }

    printf("\nPulsa ENTER para finalizar el despliegue...");
    getchar();

    system("cls");

    printf("\n==================================\n");
    printf("         FLOTAS PREPARADAS\n");
    printf("==================================\n");

    printf("\nAmbos jugadores estan preparados.\n");
    printf("El sistema de combate aun no esta disponible.\n");

    printf("\nPulsa ENTER para volver al menu principal...");
    getchar();
}
