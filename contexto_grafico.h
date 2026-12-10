#ifndef CONTEXTO_GRAFICO_H
#define CONTEXTO_GRAFICO_H

#include "escenas.h"
#include "partida.h"
#include "preparacion_grafica.h"
#include "combate_grafico.h"

typedef struct
{
    GestorEscenas escenas;

    ModoJuego modo;
    DificultadIA dificultad;

    Partida partida;

    PreparacionGrafica preparacion;

    CombateGrafico combate;

} ContextoGrafico;

void inicializarContextoGrafico(
    ContextoGrafico *contexto
);

#endif