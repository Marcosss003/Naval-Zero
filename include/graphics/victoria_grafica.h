#ifndef VICTORIA_GRAFICA_H
#define VICTORIA_GRAFICA_H

#include "graphics/control_combate_grafico.h"

typedef enum
{
    VICTORIA_GRAFICA_NINGUNA,
    VICTORIA_GRAFICA_VICTORIA,
    VICTORIA_GRAFICA_DERROTA

} ResultadoFinalGrafico;

int existeGanadorGrafico(
    const Partida *partida
);

int obtenerGanadorGrafico(
    const Partida *partida
);

ResultadoFinalGrafico obtenerResultadoFinalGrafico(
    const Partida *partida,
    int jugador
);

int victoriaGraficaVisible(
    const ControlCombateGrafico *control,
    const Partida *partida
);

ResultadoFinalGrafico obtenerResultadoFinalVisible(
    const ControlCombateGrafico *control,
    const Partida *partida
);

const char *obtenerTextoFinalGrafico(
    ResultadoFinalGrafico resultado
);

const char *obtenerDescripcionFinalGrafico(
    ResultadoFinalGrafico resultado
);

int combateListoParaResultados(
    const ControlCombateGrafico *control,
    const Partida *partida
);

#endif