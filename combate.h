
#ifndef COMBATE_H
#define COMBATE_H

#include "tablero.h"

typedef enum
{
    DISPARO_INVALIDO,
    RESULTADO_AGUA,
    RESULTADO_IMPACTO,
    RESULTADO_HUNDIMIENTO
} ResultadoDisparo;

int disparoValido(const Tablero *tablero,
                  int fila, int columna);

ResultadoDisparo realizarDisparo(Tablero *tablero,
                               int fila, int columna);

int contarBarcosHundidos(const Tablero *tablero);

int comprobarVictoria(const Tablero *tablero);

#endif
