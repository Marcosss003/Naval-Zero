#ifndef CONTROL_COMBATE_GRAFICO_H
#define CONTROL_COMBATE_GRAFICO_H

#include "core/partida.h"

typedef enum
{
    COMBATE_GRAFICO_PRIVACIDAD,
    COMBATE_GRAFICO_ESPERANDO_DISPARO,
    COMBATE_GRAFICO_MOSTRANDO_RESULTADO,
    COMBATE_GRAFICO_TURNO_IA,
    COMBATE_GRAFICO_FINALIZADO,
    COMBATE_GRAFICO_CANCELADO

} EstadoCombateGrafico;

typedef struct
{
    EstadoCombateGrafico estado;

    int jugadorVisible;

    int filaObjetivo;
    int columnaObjetivo;

    int ultimaFila;
    int ultimaColumna;

    int ultimoAtacante;

    ResultadoDisparo ultimoResultado;

    int hayResultado;

} ControlCombateGrafico;

void inicializarControlCombateGrafico(
    ControlCombateGrafico *control,
    const Partida *partida
);

void limpiarObjetivoCombateGrafico(
    ControlCombateGrafico *control
);

int puedeDispararCombateGrafico(
    const ControlCombateGrafico *control,
    const Partida *partida
);

int puedeDispararIACombateGrafico(
    const ControlCombateGrafico *control,
    const Partida *partida
);

int seleccionarObjetivoCombateGrafico(
    ControlCombateGrafico *control,
    const Partida *partida,
    int fila,
    int columna
);

ResultadoDisparo ejecutarDisparoCombateGrafico(
    ControlCombateGrafico *control,
    Partida *partida
);

ResultadoDisparo ejecutarDisparoIACombateGrafico(
    ControlCombateGrafico *control,
    Partida *partida
);

int confirmarPrivacidadCombateGrafico(
    ControlCombateGrafico *control,
    const Partida *partida
);

int continuarCombateGrafico(
    ControlCombateGrafico *control,
    const Partida *partida
);

void cancelarCombateGrafico(
    ControlCombateGrafico *control
);

#endif