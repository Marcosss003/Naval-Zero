#ifndef UI_H
#define UI_H

#include "raylib.h"

/* Paleta de colores */

extern const Color UI_FONDO;
extern const Color UI_PANEL;
extern const Color UI_PRINCIPAL;
extern const Color UI_TEXTO;
extern const Color UI_BORDE;
extern const Color UI_HOVER;
extern const Color UI_PELIGRO;
extern const Color UI_DESHABILITADO;
extern const Color UI_SECUNDARIO;

/* Estados de los botones */

typedef enum
{
    BOTON_NORMAL,
    BOTON_HOVER,
    BOTON_PULSADO,
    BOTON_DESHABILITADO
} EstadoBoton;

/* Componentes graficos */

void dibujarTextoCentrado(
    const char *texto,
    int centroX,
    int posicionY,
    int tamano,
    Color color
);

void dibujarPanel(Rectangle area);

void dibujarSeparador(
    int x,
    int y,
    int ancho
);

void dibujarEncabezado(
    const char *subtitulo
);

void dibujarPiePantalla(void);

/* Botones interactivos */

EstadoBoton obtenerEstadoBoton(
    Rectangle area,
    int habilitado
);

int dibujarBoton(
    Rectangle area,
    const char *texto,
    int habilitado
);

#endif