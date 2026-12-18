#ifndef COMBATE_GRAFICO_H
#define COMBATE_GRAFICO_H

#include "graphics/control_combate_grafico.h"
#include "graphics/tablero_grafico.h"
#include "ai/ia_grafica.h"
#include "effects/control_animaciones.h"

typedef enum
{
    ACCION_COMBATE_NINGUNA,
    ACCION_COMBATE_DISPARAR,
    ACCION_COMBATE_CONTINUAR,
    ACCION_COMBATE_ABANDONAR,
    ACCION_COMBATE_CONFIRMAR_PRIVACIDAD

} AccionCombateGrafico;

typedef struct
{
    TableroGrafico tableroPropio;
    TableroGrafico tableroEnemigo;

    ControlCombateGrafico control;

} CombateGrafico;

/* Inicializacion */

void inicializarCombateGrafico(
    CombateGrafico *combate,
    const Partida *partida
);

/* Renderizado convencional */

AccionCombateGrafico dibujarCombateGrafico(
    CombateGrafico *combate,
    const Partida *partida,
    const IAGrafica *iaGrafica
);

/* Renderizado con animaciones */

AccionCombateGrafico dibujarCombateGraficoAnimado(
    CombateGrafico *combate,
    const Partida *partida,
    const IAGrafica *iaGrafica,
    const ControlAnimaciones *animaciones
);

#endif
