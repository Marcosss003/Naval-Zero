
#ifndef COLOCACION_H
#define COLOCACION_H

#include "core/tablero.h"

int seleccionarModoColocacion(void);

int leerCoordenadas(int *fila, int *columna);

int leerOrientacion(Orientacion *orientacion);

int colocarBarcosManualmente(Tablero *tablero);

int prepararFlota(Tablero *tablero);

#endif
