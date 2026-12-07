#ifndef CONTEXTO_GRAFICO_H
#define CONTEXTO_GRAFICO_H

#include "escenas.h"
#include "partida.h"

typedef struct
{
    GestorEscenas escenas;

    ModoJuego modo;
    DificultadIA dificultad;

    Partida partida;

} ContextoGrafico;

void inicializarContextoGrafico(
    ContextoGrafico *contexto
);

#endif