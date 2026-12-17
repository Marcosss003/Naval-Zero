#include <stddef.h>

#include "raylib.h"
#include "ui/privacidad_grafica.h"
#include "ui/ui.h"
#include "graphics/graficos.h"

/* Dibujar el simbolo de privacidad */

static void dibujarCandado(void)
{
    Vector2 centro = {640, 254};

    DrawCircleV(
        centro,
        50.0f,
        UI_FONDO
    );

    DrawCircleLines(
        640,
        254,
        50.0f,
        UI_PRINCIPAL
    );

    DrawRing(
        (Vector2){640, 244},
        12.0f,
        16.0f,
        180.0f,
        360.0f,
        32,
        UI_PRINCIPAL
    );

    Rectangle cuerpo =
    {
        618,
        244,
        44,
        34
    };

    DrawRectangleLinesEx(
        cuerpo,
        3.0f,
        UI_PRINCIPAL
    );

    DrawCircle(
        640,
        258,
        4.0f,
        UI_PRINCIPAL
    );

    DrawLineEx(
        (Vector2){640, 258},
        (Vector2){640, 267},
        3.0f,
        UI_PRINCIPAL
    );
}

/* Dibujar la pantalla de privacidad */

AccionPrivacidad dibujarPrivacidadGrafica(
    int jugador,
    const char *mensaje
)
{
    ClearBackground(UI_FONDO);

    dibujarEncabezado(
        "PROTOCOLO DE PRIVACIDAD"
    );

    Rectangle panel =
    {
        200,
        175,
        880,
        465
    };

    dibujarPanel(panel);

    dibujarCandado();

    dibujarTextoCentrado(
        TextFormat("JUGADOR %d", jugador),
        ANCHO_VENTANA / 2,
        330,
        38,
        UI_PRINCIPAL
    );

    if (mensaje != NULL)
    {
        dibujarTextoCentrado(
            mensaje,
            ANCHO_VENTANA / 2,
            390,
            20,
            UI_TEXTO
        );
    }

    dibujarTextoCentrado(
        "Confirma cuando estes preparado.",
        ANCHO_VENTANA / 2,
        430,
        18,
        UI_SECUNDARIO
    );

    Rectangle botonConfirmar =
    {
        420,
        475,
        440,
        60
    };

    Rectangle botonCancelar =
    {
        420,
        560,
        440,
        50
    };

    AccionPrivacidad accion =
        PRIVACIDAD_NINGUNA;

    if (dibujarBoton(
            botonConfirmar,
            "ESTOY LISTO",
            1))
    {
        accion =
            PRIVACIDAD_CONFIRMAR;
    }

    if (dibujarBoton(
            botonCancelar,
            "CANCELAR PARTIDA",
            1))
    {
        accion =
            PRIVACIDAD_CANCELAR;
    }

    dibujarPiePantalla();

    return accion;
}