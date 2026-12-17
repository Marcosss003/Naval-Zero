
#ifndef PARTIDA_H
#define PARTIDA_H

#include "core/tablero.h"
#include "core/combate.h"
#include "ai/ia.h"

#define NUM_JUGADORES 2
#define SIN_GANADOR -1

typedef enum
{
    MODO_PVP,
    MODO_PVE
} ModoJuego;

typedef enum
{
    JUGADOR_HUMANO,
    JUGADOR_IA
} TipoJugador;

typedef struct
{
    int id;

    TipoJugador tipo;

    Tablero tablero;

    int disparos;
    int aciertos;
    int fallos;

} Jugador;

typedef struct
{
    Jugador jugadores[NUM_JUGADORES];

    ModoJuego modo;

    InteligenciaArtificial ia;

    int turnoActual;
    int ganador;
    int finalizada;

} Partida;

void inicializarJugador(Jugador *jugador, int id);

void inicializarPartida(Partida *partida);

void configurarModoPartida(
    Partida *partida,
    ModoJuego modo,
    DificultadIA dificultad);

void cambiarTurno(Partida *partida);

ResultadoDisparo procesarDisparo(
    Partida *partida,
    int fila,
    int columna);

ResultadoDisparo ejecutarTurnoIA(
    Partida *partida,
    CoordenadaIA *objetivo);

void mostrarEstadisticas(const Partida *partida);

void iniciarPartida(void);

#endif
