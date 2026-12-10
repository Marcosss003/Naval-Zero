#ifndef BARCO_GRAFICO_H
#define BARCO_GRAFICO_H

#include "barco.h"
#include "tablero_grafico.h"

void dibujarBarcoGrafico(
    const TableroGrafico *grafico,
    const Barco *barco
);

void dibujarFlotaGrafica(
    const TableroGrafico *grafico,
    const Tablero *tablero
);

#endif