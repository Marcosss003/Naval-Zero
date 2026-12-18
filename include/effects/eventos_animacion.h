
#ifndef EVENTOS_ANIMACION_H
#define EVENTOS_ANIMACION_H

#include "core/partida.h"
#include "graphics/control_combate_grafico.h"

/* Evento generado por un disparo real */

typedef struct
{
    int identificador;

    int atacante;

    int defensor;

    int jugadorVisible;

    int fila;

    int columna;

    ResultadoDisparo resultado;

} EventoCombateAnimado;

/* Estado del detector de eventos */

typedef struct
{
    int ultimoDisparoProcesado;

} DetectorEventosAnimacion;

/* Inicializar el detector */

void inicializarDetectorEventosAnimacion(
    DetectorEventosAnimacion *detector
);

/* Reiniciar el detector */

void reiniciarDetectorEventosAnimacion(
    DetectorEventosAnimacion *detector
);

/* Sincronizar con una partida existente */

int sincronizarDetectorEventosAnimacion(
    DetectorEventosAnimacion *detector,
    const Partida *partida
);

/* Obtener el numero acumulado de disparos */

int obtenerTotalDisparosAnimacion(
    const Partida *partida
);

/* Detectar un nuevo evento sin consumirlo */

int detectarEventoCombateAnimado(
    const DetectorEventosAnimacion *detector,
    const ControlCombateGrafico *control,
    const Partida *partida,
    EventoCombateAnimado *evento
);

/* Confirmar que el evento ha sido procesado */

int confirmarEventoCombateAnimado(
    DetectorEventosAnimacion *detector,
    const EventoCombateAnimado *evento
);

#endif
