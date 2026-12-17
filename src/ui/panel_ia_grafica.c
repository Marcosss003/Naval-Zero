#include <stddef.h>
#include <math.h>

#include "ui/panel_ia_grafica.h"
#include "ui/ui.h"

/* Comprobar si debe mostrarse el panel de la IA */

int panelIAGraficaVisible(
    const ControlCombateGrafico *control
)
{
    if (control == NULL)
    {
        return 0;
    }

    return control->estado ==
           COMBATE_GRAFICO_TURNO_IA &&
           control->jugadorVisible == 0;
}

/* Dibujar una barra de progreso */

void dibujarBarraProgresoIA(
    Rectangle area,
    float progreso,
    Color color
)
{
    /* Validar las dimensiones */

    if (
        !isfinite(area.x) ||
        !isfinite(area.y) ||
        !isfinite(area.width) ||
        !isfinite(area.height) ||
        area.width <= 0.0f ||
        area.height <= 0.0f
    )
    {
        return;
    }

    /* Validar el progreso */

    if (!isfinite(progreso))
    {
        progreso = 0.0f;
    }

    if (progreso < 0.0f)
    {
        progreso = 0.0f;
    }

    if (progreso > 1.0f)
    {
        progreso = 1.0f;
    }

    /* Dibujar el fondo */

    DrawRectangleRec(
        area,
        UI_FONDO
    );

    /* Calcular el area completada */

    Rectangle relleno = area;

    relleno.width =
        area.width * progreso;

    /* Dibujar el progreso */

    if (relleno.width > 0.0f)
    {
        DrawRectangleRec(
            relleno,
            color
        );
    }

    /* Dibujar el borde */

    DrawRectangleLinesEx(
        area,
        1.0f,
        UI_BORDE
    );
}

/* Obtener el mensaje del estado actual */

static const char *obtenerMensajeIAGrafica(
    EstadoIAGrafica estado
)
{
    switch (estado)
    {
        case IA_GRAFICA_INACTIVA:

            return "PREPARANDO ATAQUE";

        case IA_GRAFICA_ESPERANDO:

            return "CALCULANDO OBJETIVO";

        case IA_GRAFICA_DISPARO_REALIZADO:

            return "ATAQUE EJECUTADO";

        case IA_GRAFICA_ERROR:

            return "ERROR DE IA";

        default:

            return "ESTADO DESCONOCIDO";
    }
}

/* Obtener el color del estado actual */

static Color obtenerColorIAGrafica(
    EstadoIAGrafica estado
)
{
    switch (estado)
    {
        case IA_GRAFICA_INACTIVA:

            return UI_SECUNDARIO;

        case IA_GRAFICA_ESPERANDO:

        case IA_GRAFICA_DISPARO_REALIZADO:

            return UI_PRINCIPAL;

        case IA_GRAFICA_ERROR:

            return UI_PELIGRO;

        default:

            return UI_SECUNDARIO;
    }
}

/* Dibujar el panel completo de la IA */

void dibujarPanelIAGrafica(
    const IAGrafica *iaGrafica,
    const ControlCombateGrafico *control
)
{
    if (iaGrafica == NULL ||
        control == NULL)
    {
        return;
    }

    if (!panelIAGraficaVisible(control))
    {
        return;
    }

    /* Definir las dimensiones del panel */

    Rectangle panel =
    {
        548.0f,
        314.0f,
        184.0f,
        62.0f
    };

    Rectangle barra =
    {
        558.0f,
        341.0f,
        164.0f,
        10.0f
    };

    /* Obtener los datos del temporizador */

    float progreso =
        obtenerProgresoIAGrafica(
            iaGrafica
        );

    Color color =
        obtenerColorIAGrafica(
            iaGrafica->estado
        );

    const char *mensaje =
        obtenerMensajeIAGrafica(
            iaGrafica->estado
        );

    /* Dibujar el fondo del panel */

    DrawRectangleRec(
        panel,
        Fade(color, 0.08f)
    );

    DrawRectangleLinesEx(
        panel,
        1.0f,
        Fade(color, 0.65f)
    );

    /* Dibujar el mensaje */

    dibujarTextoCentrado(
        mensaje,
        640,
        321,
        12,
        color
    );

    /* Representar un posible error */

    if (iaGrafica->estado ==
        IA_GRAFICA_ERROR)
    {
        dibujarTextoCentrado(
            "ATAQUE NO DISPONIBLE",
            640,
            345,
            12,
            UI_PELIGRO
        );

        return;
    }

    /* Dibujar la barra de progreso */

    dibujarBarraProgresoIA(
        barra,
        progreso,
        color
    );

    /* Calcular el porcentaje */

    int porcentaje =
        (int)(progreso * 100.0f);

    /* Dibujar el porcentaje */

    dibujarTextoCentrado(
        TextFormat("%d%%", porcentaje),
        640,
        357,
        12,
        color
    );
}