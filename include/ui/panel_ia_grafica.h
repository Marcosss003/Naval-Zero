#ifndef PANEL_IA_GRAFICA_H
#define PANEL_IA_GRAFICA_H

#include "ai/ia_grafica.h"
#include "raylib.h"

int panelIAGraficaVisible(
    const ControlCombateGrafico *control
);

void dibujarBarraProgresoIA(
    Rectangle area,
    float progreso,
    Color color
);

void dibujarPanelIAGrafica(
    const IAGrafica *iaGrafica,
    const ControlCombateGrafico *control
);

#endif