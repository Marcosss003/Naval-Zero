#ifndef CONTROL_COLOCACION_H
#define CONTROL_COLOCACION_H

#include "core/tablero.h"

typedef struct
{
    int barcoActual;
    int barcosColocados;
    Orientacion orientacion;

} ControlColocacion;

void inicializarControlColocacion(
    ControlColocacion *control,
    Tablero *tablero
);

void rotarBarcoActual(
    ControlColocacion *control
);

int colocacionCompleta(
    const ControlColocacion *control
);

int validarColocacionActual(
    const ControlColocacion *control,
    const Tablero *tablero,
    int fila,
    int columna
);

int colocarBarcoActual(
    ControlColocacion *control,
    Tablero *tablero,
    int fila,
    int columna
);

void generarFlotaAleatoria(
    ControlColocacion *control,
    Tablero *tablero
);

void reiniciarColocacion(
    ControlColocacion *control,
    Tablero *tablero
);

#endif