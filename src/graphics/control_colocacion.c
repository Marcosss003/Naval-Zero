#include <stddef.h>
#include "graphics/control_colocacion.h"

/* Inicializar el proceso de colocacion */

void inicializarControlColocacion(
    ControlColocacion *control,
    Tablero *tablero
)
{
    if (control == NULL ||
        tablero == NULL)
    {
        return;
    }

    inicializarTablero(tablero);

    control->barcoActual = 0;
    control->barcosColocados = 0;
    control->orientacion = HORIZONTAL;
}

/* Cambiar la orientacion del barco */

void rotarBarcoActual(
    ControlColocacion *control
)
{
    if (control == NULL ||
        colocacionCompleta(control))
    {
        return;
    }

    control->orientacion =
        control->orientacion == HORIZONTAL
            ? VERTICAL
            : HORIZONTAL;
}

/* Comprobar si la flota esta completa */

int colocacionCompleta(
    const ControlColocacion *control
)
{
    if (control == NULL)
    {
        return 0;
    }

    return control->barcosColocados ==
           NUM_BARCOS;
}

/* Validar la posicion seleccionada */

int validarColocacionActual(
    const ControlColocacion *control,
    const Tablero *tablero,
    int fila,
    int columna
)
{
    if (control == NULL ||
        tablero == NULL ||
        colocacionCompleta(control))
    {
        return 0;
    }

    if (control->barcoActual < 0 ||
        control->barcoActual >= NUM_BARCOS)
    {
        return 0;
    }

    return posicionValida(
        tablero,
        control->barcoActual,
        fila,
        columna,
        control->orientacion
    );
}

/* Colocar la embarcacion seleccionada */

int colocarBarcoActual(
    ControlColocacion *control,
    Tablero *tablero,
    int fila,
    int columna
)
{
    if (!validarColocacionActual(
            control,
            tablero,
            fila,
            columna))
    {
        return 0;
    }

    if (!colocarBarco(
            tablero,
            control->barcoActual,
            fila,
            columna,
            control->orientacion))
    {
        return 0;
    }

    control->barcosColocados++;
    control->barcoActual++;

    control->orientacion = HORIZONTAL;

    return 1;
}

/* Generar una flota completa aleatoria */

void generarFlotaAleatoria(
    ControlColocacion *control,
    Tablero *tablero
)
{
    if (control == NULL ||
        tablero == NULL)
    {
        return;
    }

    inicializarTablero(tablero);

    colocarBarcosAleatoriamente(
        tablero
    );

    control->barcoActual = NUM_BARCOS;
    control->barcosColocados = NUM_BARCOS;
    control->orientacion = HORIZONTAL;
}

/* Reiniciar el proceso */

void reiniciarColocacion(
    ControlColocacion *control,
    Tablero *tablero
)
{
    inicializarControlColocacion(
        control,
        tablero
    );
}