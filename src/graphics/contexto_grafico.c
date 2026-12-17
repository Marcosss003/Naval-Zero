#include <stddef.h>

#include "graphics/contexto_grafico.h"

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
}