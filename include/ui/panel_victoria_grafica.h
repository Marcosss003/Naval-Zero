#ifndef PANEL_VICTORIA_GRAFICA_H
#define PANEL_VICTORIA_GRAFICA_H

#include "raylib.h"
#include "graphics/victoria_grafica.h"

Color obtenerColorFinalGrafico(
    ResultadoFinalGrafico resultado
);

void dibujarPanelVictoriaGrafica(
    const ControlCombateGrafico *control,
    const Partida *partida
);

#endif