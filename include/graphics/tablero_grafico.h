#ifndef TABLERO_GRAFICO_H
#define TABLERO_GRAFICO_H

#include "raylib.h"
#include "core/tablero.h"

#define TAM_CASILLA_GRAFICA 36

typedef struct
{
    int x;
    int y;
    int tamCasilla;

} TableroGrafico;

void inicializarTableroGrafico(
    TableroGrafico *grafico,
    int x,
    int y,
    int tamCasilla
);

Rectangle obtenerRectanguloCasilla(
    const TableroGrafico *grafico,
    int fila,
    int columna
);

int obtenerCasillaDesdePosicion(
    const TableroGrafico *grafico,
    Vector2 posicion,
    int *fila,
    int *columna
);

void dibujarTableroGrafico(
    const TableroGrafico *grafico,
    const char *titulo
);

void dibujarCasillaSeleccionada(
    const TableroGrafico *grafico,
    int fila,
    int columna
);

#endif