#include <stddef.h>
#include <math.h>

#include "ai/ia_grafica.h"

/* Inicializar el temporizador de la IA */

void inicializarIAGrafica(
    IAGrafica *iaGrafica
)
{
    if (iaGrafica == NULL)
    {
        return;
    }

    iaGrafica->tiempoAcumulado = 0.0f;

    iaGrafica->tiempoEspera =
        TIEMPO_ESPERA_IA;

    iaGrafica->estado =
        IA_GRAFICA_INACTIVA;
}

/* Reiniciar el temporizador */

void reiniciarIAGrafica(
    IAGrafica *iaGrafica
)
{
    if (iaGrafica == NULL)
    {
        return;
    }

    iaGrafica->tiempoAcumulado = 0.0f;

    iaGrafica->estado =
        IA_GRAFICA_INACTIVA;
}

/* Obtener el progreso del temporizador */

float obtenerProgresoIAGrafica(
    const IAGrafica *iaGrafica
)
{
    if (iaGrafica == NULL)
    {
        return 0.0f;
    }

    if (
        !isfinite(iaGrafica->tiempoEspera) ||
        iaGrafica->tiempoEspera <= 0.0f ||
        !isfinite(iaGrafica->tiempoAcumulado)
    )
    {
        return 0.0f;
    }

    float progreso =
        iaGrafica->tiempoAcumulado /
        iaGrafica->tiempoEspera;

    if (progreso < 0.0f)
    {
        return 0.0f;
    }

    if (progreso > 1.0f)
    {
        return 1.0f;
    }

    return progreso;
}

/* Actualizar el temporizador de la IA */

EstadoIAGrafica actualizarIAGrafica(
    IAGrafica *iaGrafica,
    ControlCombateGrafico *control,
    Partida *partida,
    float deltaTiempo
)
{
    /* Validar los punteros */

    if (iaGrafica == NULL)
    {
        return IA_GRAFICA_ERROR;
    }

    if (control == NULL ||
        partida == NULL)
    {
        reiniciarIAGrafica(iaGrafica);

        iaGrafica->estado =
            IA_GRAFICA_ERROR;

        return iaGrafica->estado;
    }

    /* Comprobar si existe un turno valido */

    if (!puedeDispararIACombateGrafico(
        control,
        partida
    ))
    {
        reiniciarIAGrafica(iaGrafica);

        return iaGrafica->estado;
    }

    /* Evitar reintentos automaticos tras un error */

    if (iaGrafica->estado ==
        IA_GRAFICA_ERROR)
    {
        return iaGrafica->estado;
    }

    /* Validar la configuracion temporal */

    if (
        !isfinite(iaGrafica->tiempoEspera) ||
        iaGrafica->tiempoEspera <= 0.0f
    )
    {
        iaGrafica->estado =
            IA_GRAFICA_ERROR;

        return iaGrafica->estado;
    }

    /* Comenzar un nuevo turno de la IA */

    if (iaGrafica->estado !=
        IA_GRAFICA_ESPERANDO)
    {
        iaGrafica->tiempoAcumulado = 0.0f;

        iaGrafica->estado =
            IA_GRAFICA_ESPERANDO;
    }

    /* Ignorar tiempos invalidos */

    if (
        !isfinite(deltaTiempo) ||
        deltaTiempo <= 0.0f
    )
    {
        return iaGrafica->estado;
    }

    /* Acumular el tiempo transcurrido */

    float tiempoRestante =
        iaGrafica->tiempoEspera -
        iaGrafica->tiempoAcumulado;

    if (deltaTiempo < tiempoRestante)
    {
        iaGrafica->tiempoAcumulado +=
            deltaTiempo;

        return iaGrafica->estado;
    }

    /* Limitar el tiempo al valor maximo */

    iaGrafica->tiempoAcumulado =
        iaGrafica->tiempoEspera;

    /* Ejecutar un unico ataque enemigo */

    ResultadoDisparo resultado =
        ejecutarDisparoIACombateGrafico(
            control,
            partida
        );

    /* Comprobar el resultado del motor */

    if (resultado == DISPARO_INVALIDO)
    {
        iaGrafica->estado =
            IA_GRAFICA_ERROR;

        return iaGrafica->estado;
    }

    /* Registrar la ejecucion correcta */

    iaGrafica->estado =
        IA_GRAFICA_DISPARO_REALIZADO;

    return iaGrafica->estado;
}