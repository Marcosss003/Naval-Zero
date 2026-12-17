#ifndef DISPARO_GRAFICO_H
#define DISPARO_GRAFICO_H

#include "graphics/tablero_grafico.h"

typedef enum
{
    CASILLA_GRAFICA_DESCONOCIDA,
    CASILLA_GRAFICA_AGUA,
    CASILLA_GRAFICA_IMPACTO,
    CASILLA_GRAFICA_HUNDIDA

} EstadoCasillaGrafica;

EstadoCasillaGrafica obtenerEstadoCasillaGrafica(
    const Tablero *tablero,
    int fila,
    int columna
);

void dibujarDisparoGrafico(
    const TableroGrafico *grafico,
    const Tablero *tablero,
    int fila,
    int columna
);

void dibujarDisparosGraficos(
    const TableroGrafico *grafico,
    const Tablero *tablero
);

#endif