#include <stddef.h>

#include "graphics/escenas.h"
#include "graphics/preparacion_grafica.h"
#include "graphics/contexto_grafico.h"
#include "effects/proyectiles_graficos.h"

/* Inicializar el contexto general del videojuego */

void inicializarContextoGrafico(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    /* Inicializar el gestor de escenas */

    inicializarEscenas(
        &contexto->escenas
    );

    /* Configuracion inicial de la partida */

    contexto->modo = MODO_PVP;

    contexto->dificultad = IA_NORMAL;

    inicializarPartida(
        &contexto->partida
    );

    /* Inicializar la preparacion grafica */

    contexto->preparacion =
        (PreparacionGrafica){0};

    contexto->preparacion.estado =
        PREPARACION_CANCELADA;

    contexto->preparacion.jugadorActual = 0;

    /* Inicializar el almacenamiento del combate */

    contexto->combate =
        (CombateGrafico){0};

    contexto->combate.control.estado =
        COMBATE_GRAFICO_CANCELADO;

    contexto->combate.control.jugadorVisible = -1;

    limpiarObjetivoCombateGrafico(
        &contexto->combate.control
    );

    /* Inicializar el temporizador de la IA */

    inicializarIAGrafica(
        &contexto->iaGrafica
    );

    /* Inicializar el controlador de animaciones */

    inicializarControlAnimaciones(
        &contexto->animaciones
    );

    /* Inicializar el detector de eventos */

    inicializarDetectorEventosAnimacion(
        &contexto->detectorEventos
    );
}

/* Reiniciar las animaciones del contexto */

void reiniciarAnimacionesContextoGrafico(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    reiniciarControlAnimaciones(
        &contexto->animaciones
    );
}

/* Actualizar las animaciones del contexto */

void actualizarAnimacionesContextoGrafico(
    ContextoGrafico *contexto,
    float deltaTiempo
)
{
    if (contexto == NULL)
    {
        return;
    }

    actualizarControlAnimaciones(
        &contexto->animaciones,
        deltaTiempo
    );
}

/* Reiniciar el detector de eventos */

void reiniciarDetectorContextoGrafico(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    reiniciarDetectorEventosAnimacion(
        &contexto->detectorEventos
    );
}

/* Sincronizar el detector con la partida actual */

int sincronizarDetectorContextoGrafico(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return 0;
    }

    return sincronizarDetectorEventosAnimacion(
        &contexto->detectorEventos,
        &contexto->partida
    );
}

/* Procesar nuevos eventos del combate */

int procesarEventosContextoGrafico(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return 0;
    }

    if (obtenerEscenaActual(
            &contexto->escenas
        ) != ESCENA_COMBATE)
    {
        return 0;
    }

    return procesarEventoProyectilGrafico(
        &contexto->detectorEventos,
        &contexto->animaciones,
        &contexto->combate,
        &contexto->partida
    );
}

/* Comprobar si existe un disparo sin procesar */

int existeEventoPendienteContextoGrafico(
    const ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return 0;
    }

    if (obtenerEscenaActual(
            &contexto->escenas
        ) != ESCENA_COMBATE)
    {
        return 0;
    }

    EventoCombateAnimado evento;

    return detectarEventoCombateAnimado(
        &contexto->detectorEventos,
        &contexto->combate.control,
        &contexto->partida,
        &evento
    );
}
