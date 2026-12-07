

#ifndef TABLERO_H
#define TABLERO_H

#include "barco.h"

#define TAM_TABLERO 12
#define NUM_BARCOS 6

#define SIN_BARCO -1

#define AGUA '~'
#define PORTAVIONES 'P'
#define CRUCERO 'C'
#define PATRULLERO 'T'
#define IMPACTO 'X'
#define DISPARO_AGUA 'O'

typedef struct
{
    int idBarco;
    int disparada;
} Casilla;

typedef struct
{
    Casilla casillas[TAM_TABLERO][TAM_TABLERO];
    Barco barcos[NUM_BARCOS];
} Tablero;

void inicializarTablero(Tablero *tablero);

void inicializarFlota(Tablero *tablero);

int coordenadasValidas(int fila, int columna);

int posicionValida(const Tablero *tablero, int idBarco,
                   int fila, int columna,
                   Orientacion orientacion);

int colocarBarco(Tablero *tablero, int idBarco,
                 int fila, int columna,
                 Orientacion orientacion);

void colocarBarcosAleatoriamente(Tablero *tablero);

void mostrarTablero(const Tablero *tablero);

void mostrarTableroEnemigo(const Tablero *tablero);

void iniciarPartida(void);

#endif
