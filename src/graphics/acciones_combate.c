#include <stddef.h>

#include "graphics/acciones_combate.h"

/* Procesar una accion de la interfaz de combate */

int procesarAccionCombate(
    CombateGrafico *combate,
    Partida *partida,
    AccionCombateGrafico accion
)
{
    if (
        combate == NULL ||
        partida == NULL
    )
    {
        return 0;
    }

    ControlCombateGrafico *control =
        &combate->control;

    /* Bloquear acciones en combates terminados */

    if (
        control->estado == COMBATE_GRAFICO_FINALIZADO ||
        control->estado == COMBATE_GRAFICO_CANCELADO
    )
    {
        return 0;
    }

    switch (accion)
    {
        case ACCION_COMBATE_DISPARAR:
        {
            ResultadoDisparo resultado =
                ejecutarDisparoCombateGrafico(
                    control,
                    partida
                );

            return resultado != DISPARO_INVALIDO;
        }

        case ACCION_COMBATE_CONTINUAR:

            return continuarCombateGrafico(
                control,
                partida
            );

        case ACCION_COMBATE_CONFIRMAR_PRIVACIDAD:

            if (
                partida->modo != MODO_PVP ||
                partida->finalizada ||
                control->estado !=
                    COMBATE_GRAFICO_PRIVACIDAD
            )
            {
                return 0;
            }

            return confirmarPrivacidadCombateGrafico(
                control,
                partida
            );

        case ACCION_COMBATE_ABANDONAR:

            if (partida->finalizada)
            {
                return 0;
            }

            cancelarCombateGrafico(control);

            return control->estado ==
                   COMBATE_GRAFICO_CANCELADO;

        case ACCION_COMBATE_NINGUNA:
        default:

            return 0;
    }
}