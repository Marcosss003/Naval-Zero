#ifndef ANIMACION_DISPARO_H
#define ANIMACION_DISPARO_H

#include "raylib.h"
#include "effects/efectos_graficos.h"

#define MAX_ESTELA_DISPARO 12

#define RADIO_PROYECTIL 4.0f
#define RADIO_RESPLANDOR 10.0f

#define SEPARACION_ESTELA 0.018f

/* Estado de una animacion de disparo */

typedef struct
{
    Vector2 origen;
    Vector2 destino;

    Color color;

    int indiceEfecto;
    int activa;

    uint64_t generacionEfecto;

} AnimacionDisparo;

/* Inicializacion y reinicio */

void inicializarAnimacionDisparo(
    AnimacionDisparo *animacion
);

void reiniciarAnimacionDisparo(
    AnimacionDisparo *animacion,
    SistemaEfectosGraficos *efectos
);

/* Interpolacion del proyectil */

Vector2 interpolarPosicionDisparo(
    Vector2 origen,
    Vector2 destino,
    float progreso
);

/* Control de la animacion */

int iniciarAnimacionDisparo(
    AnimacionDisparo *animacion,
    SistemaEfectosGraficos *efectos,
    Vector2 origen,
    Vector2 destino,
    Color color
);

int animacionDisparoActiva(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
);

/* Consultas */

float obtenerProgresoAnimacionDisparo(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
);

Vector2 obtenerPosicionAnimacionDisparo(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
);

/* Actualizacion y renderizado */

void actualizarAnimacionDisparo(
    AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
);

void dibujarAnimacionDisparo(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
);

#endif