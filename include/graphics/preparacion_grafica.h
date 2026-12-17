#ifndef PREPARACION_GRAFICA_H
#define PREPARACION_GRAFICA_H

#include "core/partida.h"
#include "graphics/colocacion_grafica.h"
#include "ui/privacidad_grafica.h"

typedef enum
{
    PREPARACION_EN_CURSO,
    PREPARACION_PRIVACIDAD,
    PREPARACION_COMPLETADA,
    PREPARACION_CANCELADA

} EstadoPreparacion;

typedef struct
{
    ColocacionGrafica colocacion;

    int jugadorActual;

    EstadoPreparacion estado;

} PreparacionGrafica;

void iniciarPreparacionGrafica(
    PreparacionGrafica *preparacion,
    Partida *partida,
    ModoJuego modo,
    DificultadIA dificultad
);

void procesarPreparacionGrafica(
    PreparacionGrafica *preparacion,
    Partida *partida,
    AccionColocacion accion
);

void procesarPrivacidadPreparacion(
    PreparacionGrafica *preparacion,
    Partida *partida,
    AccionPrivacidad accion
);

#endif