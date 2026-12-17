#ifndef CONTEXTO_GRAFICO_H
#define CONTEXTO_GRAFICO_H

#include "graphics/escenas.h"
#include "core/partida.h"
#include "graphics/preparacion_grafica.h"
#include "graphics/combate_grafico.h"
#include "ai/ia_grafica.h"

typedef struct
{
    GestorEscenas escenas;

    ModoJuego modo;
    DificultadIA dificultad;

    Partida partida;

    PreparacionGrafica preparacion;

    CombateGrafico combate;

    IAGrafica iaGrafica;

} ContextoGrafico;

void inicializarContextoGrafico(
    ContextoGrafico *contexto
);

#endif