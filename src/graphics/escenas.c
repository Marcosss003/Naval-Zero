#include <stddef.h>
#include "graphics/escenas.h"

static int escenaValida(TipoEscena escena)
{
    return escena >= ESCENA_MENU_PRINCIPAL &&
           escena <= ESCENA_SALIR;
}

void inicializarEscenas(GestorEscenas *gestor)
{
    if (gestor == NULL)
    {
        return;
    }

    gestor->actual = ESCENA_MENU_PRINCIPAL;
    gestor->anterior = ESCENA_MENU_PRINCIPAL;
}

void cambiarEscena(
    GestorEscenas *gestor,
    TipoEscena nuevaEscena
)
{
    if (gestor == NULL)
    {
        return;
    }

    if (!escenaValida(nuevaEscena))
    {
        return;
    }

    if (gestor->actual == nuevaEscena)
    {
        return;
    }

    gestor->anterior = gestor->actual;
    gestor->actual = nuevaEscena;
}

TipoEscena obtenerEscenaActual(
    const GestorEscenas *gestor
)
{
    if (gestor == NULL)
    {
        return ESCENA_SALIR;
    }

    return gestor->actual;
}

TipoEscena obtenerEscenaAnterior(
    const GestorEscenas *gestor
)
{
    if (gestor == NULL)
    {
        return ESCENA_SALIR;
    }

    return gestor->anterior;
}

const char *obtenerNombreEscena(TipoEscena escena)
{
    switch (escena)
    {
        case ESCENA_MENU_PRINCIPAL:
            return "MENU PRINCIPAL";

        case ESCENA_MODO_JUEGO:
            return "MODO DE JUEGO";

        case ESCENA_DIFICULTAD:
            return "DIFICULTAD";

        case ESCENA_COLOCACION:
            return "COLOCACION DE BARCOS";

        case ESCENA_COMBATE:
            return "COMBATE NAVAL";

        case ESCENA_RESULTADOS:
            return "RESULTADOS";

        case ESCENA_PUNTUACIONES:
            return "PUNTUACIONES";

        case ESCENA_SALIR:
            return "SALIR";

        default:
            return "ESCENA DESCONOCIDA";
    }
}