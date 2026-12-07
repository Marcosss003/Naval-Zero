
#ifndef PARTIDA_H
#define PARTIDA_H

#include "tablero.h"
#include "combate.h"

#define NUM_JUGADORES 2
#define SIN_GANADOR -1

typedef struct
{
    int id;
    Tablero tablero;
    int disparos;
    int aciertos;
    int fallos;
} Jugador;

typedef struct
{
    Jugador jugadores[NUM_JUGADORES];
    int turnoActual;
    int ganador;
    int finalizada;
} Partida;

void inicializarJugador(Jugador *jugador, int id);

void inicializarPartida(Partida *partida);

void cambiarTurno(Partida *partida);

ResultadoDisparo procesarDisparo(Partida *partida,
                               int fila, int columna);

void mostrarEstadisticas(const Partida *partida);

void iniciarPartida(void);

#endif
