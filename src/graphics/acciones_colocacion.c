#include <stddef.h>

#include "graphics/acciones_colocacion.h"

/* Limpiar las coordenadas seleccionadas */

static void limpiarSeleccion(
    ColocacionGrafica *colocacion
)
{
    colocacion->filaSeleccionada = -1;
    colocacion->columnaSeleccionada = -1;
}

/* Procesar las acciones comunes de colocacion */

int procesarAccionColocacion(
    ColocacionGrafica *colocacion,
    Tablero *tablero,
    AccionColocacion accion
)
{
    if (colocacion == NULL ||
        tablero == NULL)
    {
        return 0;
    }

    ControlColocacion *control =
        &colocacion->control;

    switch (accion)
    {
        case ACCION_COLOCACION_ROTAR:

            if (colocacionCompleta(control))
            {
                return 0;
            }

            rotarBarcoActual(control);

            limpiarSeleccion(colocacion);

            return 1;

        case ACCION_COLOCACION_COLOCAR:
        {
            int resultado =
                colocarBarcoActual(
                    control,
                    tablero,
                    colocacion->filaSeleccionada,
                    colocacion->columnaSeleccionada
                );

            limpiarSeleccion(colocacion);

            return resultado;
        }

        case ACCION_COLOCACION_ALEATORIA:

            generarFlotaAleatoria(
                control,
                tablero
            );

            limpiarSeleccion(colocacion);

            return 1;

        case ACCION_COLOCACION_REINICIAR:

            reiniciarColocacion(
                control,
                tablero
            );

            limpiarSeleccion(colocacion);

            return 1;

        case ACCION_COLOCACION_NINGUNA:
        case ACCION_COLOCACION_VOLVER:
        case ACCION_COLOCACION_CONTINUAR:

            return 0;

        default:

            return 0;
    }
}