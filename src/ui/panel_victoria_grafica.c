#include "ui/panel_victoria_grafica.h"
#include "ui/ui.h"

/* Obtener el color del resultado final */

Color obtenerColorFinalGrafico(
    ResultadoFinalGrafico resultado
)
{
    switch (resultado)
    {
        case VICTORIA_GRAFICA_VICTORIA:

            return UI_PRINCIPAL;

        case VICTORIA_GRAFICA_DERROTA:

            return UI_PELIGRO;

        default:

            return UI_SECUNDARIO;
    }
}

/* Dibujar el aviso de victoria o derrota */

void dibujarPanelVictoriaGrafica(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    ResultadoFinalGrafico resultado =
        obtenerResultadoFinalVisible(
            control,
            partida
        );

    if (
        resultado ==
        VICTORIA_GRAFICA_NINGUNA
    )
    {
        return;
    }

    Color color =
        obtenerColorFinalGrafico(resultado);

    Rectangle panel =
    {
        440,
        153,
        400,
        52
    };

    DrawRectangleRec(
        panel,
        UI_PANEL
    );

    DrawRectangleRec(
        panel,
        Fade(color, 0.10f)
    );

    DrawRectangleLinesEx(
        panel,
        1.5f,
        color
    );

    dibujarTextoCentrado(
        obtenerTextoFinalGrafico(resultado),
        640,
        157,
        24,
        color
    );

    dibujarTextoCentrado(
        obtenerDescripcionFinalGrafico(resultado),
        640,
        184,
        12,
        color
    );
}