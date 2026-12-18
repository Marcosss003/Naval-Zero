
#ifndef CONTEXTO_GRAFICO_H
#define CONTEXTO_GRAFICO_H

#include "graphics/escenas.h"
#include "core/partida.h"
#include "graphics/preparacion_grafica.h"
#include "graphics/combate_grafico.h"
#include "ai/ia_grafica.h"
#include "effects/control_animaciones.h"
#include "effects/eventos_animacion.h"

/* Contexto general del videojuego */

typedef struct
{
    GestorEscenas escenas;

    ModoJuego modo;

    DificultadIA dificultad;

    Partida partida;

    PreparacionGrafica preparacion;

    CombateGrafico combate;

    IAGrafica iaGrafica;

    ControlAnimaciones animaciones;

    DetectorEventosAnimacion detectorEventos;

} ContextoGrafico;

/* Inicializar el contexto general */

void inicializarContextoGrafico(
    ContextoGrafico *contexto
);

/* Reiniciar los sistemas de animacion */

void reiniciarAnimacionesContextoGrafico(
    ContextoGrafico *contexto
);

/* Actualizar los sistemas de animacion */

void actualizarAnimacionesContextoGrafico(
    ContextoGrafico *contexto,
    float deltaTiempo
);

/* Reiniciar el detector de eventos */

void reiniciarDetectorContextoGrafico(
    ContextoGrafico *contexto
);

/* Sincronizar el detector con la partida */

int sincronizarDetectorContextoGrafico(
    ContextoGrafico *contexto
);

/* Procesar nuevos eventos de combate */

int procesarEventosContextoGrafico(
    ContextoGrafico *contexto
);

/* Comprobar si existe un disparo pendiente */

int existeEventoPendienteContextoGrafico(
    const ContextoGrafico *contexto
);

#endif
