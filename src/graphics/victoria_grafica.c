#include <stddef.h>

#include "graphics/victoria_grafica.h"

/* Comprobar si existe un ganador valido */

int existeGanadorGrafico(
    const Partida *partida
)
{
    if (partida == NULL)
    {
        return 0;
    }

    if (!partida->finalizada)
    {
        return 0;
    }

    if (
        partida->ganador < 0 ||
        partida->ganador >= NUM_JUGADORES
    )
    {
        return 0;
    }

    return 1;
}

/* Obtener el indice del jugador ganador */

int obtenerGanadorGrafico(
    const Partida *partida
)
{
    if (!existeGanadorGrafico(partida))
    {
        return SIN_GANADOR;
    }

    return partida->ganador;
}

/* Obtener el resultado desde una perspectiva */

ResultadoFinalGrafico obtenerResultadoFinalGrafico(
    const Partida *partida,
    int jugador
)
{
    if (!existeGanadorGrafico(partida))
    {
        return VICTORIA_GRAFICA_NINGUNA;
    }

    if (
        jugador < 0 ||
        jugador >= NUM_JUGADORES
    )
    {
        return VICTORIA_GRAFICA_NINGUNA;
    }

    if (partida->ganador == jugador)
    {
        return VICTORIA_GRAFICA_VICTORIA;
    }

    return VICTORIA_GRAFICA_DERROTA;
}

/* Comprobar si debe mostrarse el resultado final */

int victoriaGraficaVisible(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (
        control == NULL ||
        !existeGanadorGrafico(partida)
    )
    {
        return 0;
    }

    if (
        control->estado !=
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    )
    {
        return 0;
    }

    if (
        control->jugadorVisible < 0 ||
        control->jugadorVisible >= NUM_JUGADORES
    )
    {
        return 0;
    }

    if (!control->hayResultado)
    {
        return 0;
    }

    if (
        control->ultimoResultado !=
        RESULTADO_HUNDIMIENTO
    )
    {
        return 0;
    }

    if (
        control->ultimoAtacante !=
        partida->ganador
    )
    {
        return 0;
    }

    if (!coordenadasValidas(
        control->ultimaFila,
        control->ultimaColumna
    ))
    {
        return 0;
    }

    return 1;
}

/* Obtener el resultado final que debe mostrarse */

ResultadoFinalGrafico obtenerResultadoFinalVisible(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (!victoriaGraficaVisible(
        control,
        partida
    ))
    {
        return VICTORIA_GRAFICA_NINGUNA;
    }

    return obtenerResultadoFinalGrafico(
        partida,
        control->jugadorVisible
    );
}

/* Obtener el titulo del resultado final */

const char *obtenerTextoFinalGrafico(
    ResultadoFinalGrafico resultado
)
{
    switch (resultado)
    {
        case VICTORIA_GRAFICA_VICTORIA:

            return "VICTORIA";

        case VICTORIA_GRAFICA_DERROTA:

            return "DERROTA";

        default:

            return "";
    }
}

/* Obtener la descripcion del resultado final */

const char *obtenerDescripcionFinalGrafico(
    ResultadoFinalGrafico resultado
)
{
    switch (resultado)
    {
        case VICTORIA_GRAFICA_VICTORIA:

            return "FLOTA ENEMIGA DESTRUIDA";

        case VICTORIA_GRAFICA_DERROTA:

            return "FLOTA PROPIA DESTRUIDA";

        default:

            return "";
    }
}

/* Autorizar la transicion a los resultados */

int combateListoParaResultados(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (
        control == NULL ||
        !existeGanadorGrafico(partida)
    )
    {
        return 0;
    }

    return control->estado ==
           COMBATE_GRAFICO_FINALIZADO;
}