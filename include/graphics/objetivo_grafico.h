#ifndef OBJETIVO_GRAFICO_H
#define OBJETIVO_GRAFICO_H

#include "graphics/tablero_grafico.h"
#include "graphics/control_combate_grafico.h"

typedef enum
{
    ACCION_OBJETIVO_NINGUNA,
    ACCION_OBJETIVO_DISPARAR

} AccionObjetivoGrafico;

int actualizarObjetivoGrafico(
    ControlCombateGrafico *control,
    const Partida *partida,
    const TableroGrafico *graficoEnemigo,
    Vector2 posicion
);

void dibujarObjetivoGrafico(
    const ControlCombateGrafico *control,
    const Partida *partida,
    const TableroGrafico *graficoEnemigo
);

AccionObjetivoGrafico detectarAccionObjetivoGrafico(
    ControlCombateGrafico *control,
    const Partida *partida,
    const TableroGrafico *graficoEnemigo
);

#endif