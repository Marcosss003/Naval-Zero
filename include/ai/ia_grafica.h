#ifndef IA_GRAFICA_H
#define IA_GRAFICA_H

#include "graphics/control_combate_grafico.h"

#define TIEMPO_ESPERA_IA 1.2f

typedef enum
{
    IA_GRAFICA_INACTIVA,
    IA_GRAFICA_ESPERANDO,
    IA_GRAFICA_DISPARO_REALIZADO,
    IA_GRAFICA_ERROR

} EstadoIAGrafica;

typedef struct
{
    float tiempoAcumulado;

    float tiempoEspera;

    EstadoIAGrafica estado;

} IAGrafica;

void inicializarIAGrafica(
    IAGrafica *iaGrafica
);

void reiniciarIAGrafica(
    IAGrafica *iaGrafica
);

float obtenerProgresoIAGrafica(
    const IAGrafica *iaGrafica
);

EstadoIAGrafica actualizarIAGrafica(
    IAGrafica *iaGrafica,
    ControlCombateGrafico *control,
    Partida *partida,
    float deltaTiempo
);

#endif