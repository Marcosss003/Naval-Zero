#ifndef TRANSICIONES_GRAFICAS_H
#define TRANSICIONES_GRAFICAS_H

#include "raylib.h"

#define DURACION_TRANSICION_GRAFICA 0.80f

#define PROPORCION_ENTRADA_TRANSICION 0.25f
#define PROPORCION_SALIDA_TRANSICION 0.25f

#define ANCHO_PANEL_TRANSICION 560.0f
#define ALTO_PANEL_TRANSICION 80.0f

#define COLOR_TRANSICION_HUMANO \
    ((Color){117, 225, 176, 255})

#define COLOR_TRANSICION_IA \
    ((Color){241, 109, 86, 255})

#define COLOR_FONDO_TRANSICION \
    ((Color){7, 21, 29, 255})

#define COLOR_TEXTO_TRANSICION \
    ((Color){181, 229, 220, 255})

/* Tipos de transiciones disponibles */

typedef enum
{
    TRANSICION_NINGUNA,
    TRANSICION_JUGADOR_1,
    TRANSICION_JUGADOR_2,
    TRANSICION_TURNO_IA

} TipoTransicionGrafica;

/* Fases de una transicion */

typedef enum
{
    FASE_TRANSICION_INACTIVA,
    FASE_TRANSICION_ENTRADA,
    FASE_TRANSICION_PERMANENCIA,
    FASE_TRANSICION_SALIDA

} FaseTransicionGrafica;

/* Estado de una transicion */

typedef struct
{
    TipoTransicionGrafica tipo;

    float tiempo;
    float duracion;

    int activa;

} TransicionGrafica;

/* Inicializacion y reinicio */

void inicializarTransicionGrafica(
    TransicionGrafica *transicion
);

void reiniciarTransicionGrafica(
    TransicionGrafica *transicion
);

/* Control de transiciones */

int iniciarTransicionGrafica(
    TransicionGrafica *transicion,
    TipoTransicionGrafica tipo
);

int transicionGraficaActiva(
    const TransicionGrafica *transicion
);

/* Propiedades de la animacion */

float obtenerProgresoTransicionGrafica(
    const TransicionGrafica *transicion
);

float calcularOpacidadTransicionGrafica(
    float progreso
);

float obtenerOpacidadTransicionGrafica(
    const TransicionGrafica *transicion
);

FaseTransicionGrafica obtenerFaseTransicionGrafica(
    const TransicionGrafica *transicion
);

/* Propiedades visuales */

const char *obtenerTextoTransicionGrafica(
    TipoTransicionGrafica tipo
);

const char *obtenerDescripcionTransicionGrafica(
    TipoTransicionGrafica tipo
);

Color obtenerColorTransicionGrafica(
    TipoTransicionGrafica tipo
);

/* Actualizacion y renderizado */

void actualizarTransicionGrafica(
    TransicionGrafica *transicion,
    float deltaTiempo
);

void dibujarTransicionGrafica(
    const TransicionGrafica *transicion,
    Rectangle zona
);

#endif