
#ifndef COMBATE_H
#define COMBATE_H

#include "core/tablero.h"

typedef enum
{
    DISPARO_INVALIDO,
    RESULTADO_AGUA,
    RESULTADO_IMPACTO,
    RESULTADO_HUNDIMIENTO

} ResultadoDisparo;

typedef struct
{
    int fila;
    int columna;
    int longitud;
    Orientacion orientacion;

} InformacionHundimiento;

int disparoValido(const Tablero *tablero,
                  int fila, int columna);

ResultadoDisparo realizarDisparo(Tablero *tablero,
                                int fila, int columna);

int contarBarcosHundidos(const Tablero *tablero);

int comprobarVictoria(const Tablero *tablero);

int obtenerInformacionHundimiento(
    const Tablero *tablero,
    int fila,
    int columna,
    InformacionHundimiento *informacion);

#endif
