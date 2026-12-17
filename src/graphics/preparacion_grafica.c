#include <stddef.h>

#include "graphics/preparacion_grafica.h"
#include "graphics/acciones_colocacion.h"

/* Iniciar la preparacion de una partida */

void iniciarPreparacionGrafica(
    PreparacionGrafica *preparacion,
    Partida *partida,
    ModoJuego modo,
    DificultadIA dificultad
)
{
    if (preparacion == NULL ||
        partida == NULL)
    {
        return;
    }

    preparacion->estado =
        PREPARACION_CANCELADA;

    preparacion->jugadorActual = 0;

    if (modo != MODO_PVE &&
        modo != MODO_PVP)
    {
        return;
    }

    if (dificultad != IA_FACIL &&
        dificultad != IA_NORMAL &&
        dificultad != IA_DIFICIL)
    {
        return;
    }

    inicializarPartida(partida);

    configurarModoPartida(
        partida,
        modo,
        dificultad
    );

    inicializarColocacionGrafica(
        &preparacion->colocacion,
        &partida->jugadores[0].tablero
    );

    preparacion->estado =
        PREPARACION_EN_CURSO;
}

/* Completar la preparacion del modo PvE */

static void completarPreparacionPvE(
    PreparacionGrafica *preparacion,
    Partida *partida
)
{
    if (!colocacionCompleta(
            &preparacion->colocacion.control))
    {
        return;
    }

    colocarBarcosAleatoriamente(
        &partida->jugadores[1].tablero
    );

    partida->turnoActual = 0;

    preparacion->estado =
        PREPARACION_COMPLETADA;
}

/* Completar el despliegue de un jugador PvP */

static void completarPreparacionPvP(
    PreparacionGrafica *preparacion,
    Partida *partida
)
{
    if (!colocacionCompleta(
            &preparacion->colocacion.control))
    {
        return;
    }

    if (preparacion->jugadorActual == 0)
    {
        preparacion->jugadorActual = 1;

        preparacion->estado =
            PREPARACION_PRIVACIDAD;
    }
    else if (preparacion->jugadorActual == 1)
    {
        partida->turnoActual = 0;

        preparacion->estado =
            PREPARACION_COMPLETADA;
    }
}

/* Procesar las acciones de preparacion */

void procesarPreparacionGrafica(
    PreparacionGrafica *preparacion,
    Partida *partida,
    AccionColocacion accion
)
{
    if (preparacion == NULL ||
        partida == NULL)
    {
        return;
    }

    if (preparacion->estado !=
        PREPARACION_EN_CURSO)
    {
        return;
    }

    if (partida->modo != MODO_PVE &&
        partida->modo != MODO_PVP)
    {
        return;
    }

    if (preparacion->jugadorActual < 0 ||
        preparacion->jugadorActual >= NUM_JUGADORES)
    {
        return;
    }

    Tablero *tablero =
        &partida->jugadores[
            preparacion->jugadorActual
        ].tablero;

    switch (accion)
    {
        case ACCION_COLOCACION_VOLVER:

            preparacion->estado =
                PREPARACION_CANCELADA;

            break;

        case ACCION_COLOCACION_CONTINUAR:

            if (partida->modo == MODO_PVE)
            {
                completarPreparacionPvE(
                    preparacion,
                    partida
                );
            }
            else
            {
                completarPreparacionPvP(
                    preparacion,
                    partida
                );
            }

            break;

        default:

            procesarAccionColocacion(
                &preparacion->colocacion,
                tablero,
                accion
            );

            break;
    }
}

/* Procesar la transicion de privacidad */

void procesarPrivacidadPreparacion(
    PreparacionGrafica *preparacion,
    Partida *partida,
    AccionPrivacidad accion
)
{
    if (preparacion == NULL ||
        partida == NULL)
    {
        return;
    }

    if (preparacion->estado !=
        PREPARACION_PRIVACIDAD)
    {
        return;
    }

    if (partida->modo != MODO_PVP ||
        preparacion->jugadorActual != 1)
    {
        return;
    }

    switch (accion)
    {
        case PRIVACIDAD_CONFIRMAR:

            inicializarColocacionGrafica(
                &preparacion->colocacion,
                &partida->jugadores[1].tablero
            );

            preparacion->estado =
                PREPARACION_EN_CURSO;

            break;

        case PRIVACIDAD_CANCELAR:

            preparacion->estado =
                PREPARACION_CANCELADA;

            break;

        case PRIVACIDAD_NINGUNA:

            break;
    }
}