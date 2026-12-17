#include <stddef.h>
#include "ui/ui.h"
#include "graphics/graficos.h"

/* Paleta de colores */

const Color UI_FONDO = {7, 21, 29, 255};
const Color UI_PANEL = {11, 36, 43, 255};
const Color UI_PRINCIPAL = {117, 225, 176, 255};
const Color UI_TEXTO = {181, 229, 220, 255};
const Color UI_BORDE = {54, 93, 99, 255};
const Color UI_HOVER = {33, 75, 69, 255};
const Color UI_PELIGRO = {241, 109, 86, 255};
const Color UI_DESHABILITADO = {82, 104, 108, 255};
const Color UI_SECUNDARIO = {120, 159, 158, 255};

/* Texto centrado */

void dibujarTextoCentrado(
    const char *texto,
    int centroX,
    int posicionY,
    int tamano,
    Color color
)
{
    if (texto == NULL || tamano <= 0)
    {
        return;
    }

    int anchoTexto = MeasureText(texto, tamano);

    DrawText(
        texto,
        centroX - anchoTexto / 2,
        posicionY,
        tamano,
        color
    );
}

/* Paneles */

void dibujarPanel(Rectangle area)
{
    DrawRectangleRec(area, UI_PANEL);

    DrawRectangleLinesEx(
        area,
        1.0f,
        UI_BORDE
    );
}

/* Separadores */

void dibujarSeparador(
    int x,
    int y,
    int ancho
)
{
    DrawLine(
        x,
        y,
        x + ancho,
        y,
        UI_BORDE
    );
}

/* Encabezado */

void dibujarEncabezado(
    const char *subtitulo
)
{
    dibujarTextoCentrado(
        "NAVAL ZERO",
        ANCHO_VENTANA / 2,
        35,
        56,
        UI_PRINCIPAL
    );

    dibujarTextoCentrado(
        subtitulo,
        ANCHO_VENTANA / 2,
        105,
        20,
        UI_SECUNDARIO
    );

    dibujarSeparador(
        60,
        145,
        ANCHO_VENTANA - 120
    );
}

/* Pie de pantalla */

void dibujarPiePantalla(void)
{
    const char *estudio = "MAGASA INTERACTIVE";

    dibujarSeparador(
        60,
        ALTO_VENTANA - 55,
        ANCHO_VENTANA - 120
    );

    DrawText(
        "v0.4.0 - Graphics Update",
        60,
        ALTO_VENTANA - 35,
        16,
        UI_SECUNDARIO
    );

    DrawText(
        estudio,
        ANCHO_VENTANA - 60 -
            MeasureText(estudio, 16),
        ALTO_VENTANA - 35,
        16,
        UI_SECUNDARIO
    );
}

/* Estado del boton */

EstadoBoton obtenerEstadoBoton(
    Rectangle area,
    int habilitado
)
{
    if (!habilitado)
    {
        return BOTON_DESHABILITADO;
    }

    Vector2 posicionRaton = GetMousePosition();

    if (CheckCollisionPointRec(posicionRaton, area))
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            return BOTON_PULSADO;
        }

        return BOTON_HOVER;
    }

    return BOTON_NORMAL;
}

/* Boton interactivo */

int dibujarBoton(
    Rectangle area,
    const char *texto,
    int habilitado
)
{
    EstadoBoton estado =
        obtenerEstadoBoton(area, habilitado);

    Color fondo = UI_PANEL;
    Color borde = UI_PRINCIPAL;
    Color colorTexto = UI_PRINCIPAL;

    switch (estado)
    {
        case BOTON_NORMAL:
            break;

        case BOTON_HOVER:
            fondo = UI_HOVER;
            break;

        case BOTON_PULSADO:
            fondo = UI_PRINCIPAL;
            colorTexto = UI_FONDO;
            break;

        case BOTON_DESHABILITADO:
            borde = UI_DESHABILITADO;
            colorTexto = UI_DESHABILITADO;
            break;
    }

    DrawRectangleRec(area, fondo);

    DrawRectangleLinesEx(
        area,
        2.0f,
        borde
    );

    dibujarTextoCentrado(
        texto,
        (int)(area.x + area.width / 2.0f),
        (int)(area.y + (area.height - 24) / 2.0f),
        24,
        colorTexto
    );

    return habilitado &&
           estado == BOTON_PULSADO &&
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}