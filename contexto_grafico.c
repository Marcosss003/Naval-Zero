#include <stddef.h>
#include "contexto_grafico.h"

void inicializarContextoGrafico(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    inicializarEscenas(&contexto->escenas);

    contexto->modo = MODO_PVP;
    contexto->dificultad = IA_NORMAL;

    inicializarPartida(&contexto->partida);
}