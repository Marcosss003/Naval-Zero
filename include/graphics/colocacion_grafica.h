#ifndef COLOCACION_GRAFICA_H
#define COLOCACION_GRAFICA_H

#include "graphics/control_colocacion.h"
#include "graphics/tablero_grafico.h"

typedef enum
{
    ACCION_COLOCACION_NINGUNA,
    ACCION_COLOCACION_ROTAR,
    ACCION_COLOCACION_ALEATORIA,
    ACCION_COLOCACION_REINICIAR,
    ACCION_COLOCACION_VOLVER,
    ACCION_COLOCACION_CONTINUAR,
    ACCION_COLOCACION_COLOCAR

} AccionColocacion;

typedef struct
{
    TableroGrafico tableroGrafico;
    ControlColocacion control;

    int filaSeleccionada;
    int columnaSeleccionada;

} ColocacionGrafica;

void inicializarColocacionGrafica(
    ColocacionGrafica *colocacion,
    Tablero *tablero
);

AccionColocacion dibujarColocacionGrafica(
    ColocacionGrafica *colocacion,
    const Tablero *tablero,
    int jugador
);

#endif