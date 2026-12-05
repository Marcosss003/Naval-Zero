#ifndef TABLERO_H
#define TABLERO_H

#define TAM_TABLERO 12
#define NUM_BARCOS 6

#define AGUA '~'
#define PORTAVIONES 'P'
#define CRUCERO 'C'
#define PATRULLERO 'T'

typedef struct
{
    char casillas[TAM_TABLERO][TAM_TABLERO];
} Tablero;

void inicializarTablero(Tablero *tablero);
void colocarBarcos(Tablero *tablero, int jugador);
void mostrarTablero(const Tablero *tablero);
void iniciarPartida(void);

#endif