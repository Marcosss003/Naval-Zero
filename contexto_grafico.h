#ifndef CONTEXTO_GRAFICO_H
#define CONTEXTO_GRAFICO_H

#include "escenas.h"
#include "partida.h"
#include "preparacion_grafica.h"

typedef struct
{
    GestorEscenas escenas;

    ModoJuego modo;
    DificultadIA dificultad;

    Partida partida;

    PreparacionGrafica preparacion;

} ContextoGrafico;

void inicializarContextoGrafico(
    ContextoGrafico *contexto
);

#endif