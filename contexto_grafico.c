#include <stddef.h>

#include "contexto_grafico.h"

/* Inicializar el contexto general del videojuego */

void inicializarContextoGrafico(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    inicializarEscenas(
        &contexto->escenas
    );

    contexto->modo = MODO_PVP;

    contexto->dificultad = IA_NORMAL;

    inicializarPartida(
        &contexto->partida
    );

    contexto->preparacion =
        (PreparacionGrafica){0};

    contexto->preparacion.estado =
        PREPARACION_CANCELADA;

    contexto->preparacion.jugadorActual = 0;
}