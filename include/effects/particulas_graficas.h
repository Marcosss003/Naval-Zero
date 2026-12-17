#ifndef PARTICULAS_GRAFICAS_H
#define PARTICULAS_GRAFICAS_H

#include "raylib.h"

#define MAX_PARTICULAS_GRAFICAS 256

/* Informacion de una particula */

typedef struct
{
    Vector2 posicion;
    Vector2 velocidad;
    Vector2 aceleracion;

    Color color;

    float radio;
    float tiempo;
    float duracion;

    int activa;

} ParticulaGrafica;

/* Gestor general de particulas */

typedef struct
{
    ParticulaGrafica particulas[
        MAX_PARTICULAS_GRAFICAS
    ];

} SistemaParticulasGraficas;

/* Inicializacion y reinicio */

void inicializarParticulasGraficas(
    SistemaParticulasGraficas *sistema
);

void reiniciarParticulasGraficas(
    SistemaParticulasGraficas *sistema
);

/* Creacion de particulas */

int crearParticulaGrafica(
    SistemaParticulasGraficas *sistema,
    Vector2 posicion,
    Vector2 velocidad,
    Vector2 aceleracion,
    Color color,
    float radio,
    float duracion
);

/* Consultar particulas */

int contarParticulasGraficasActivas(
    const SistemaParticulasGraficas *sistema
);

const ParticulaGrafica *obtenerParticulaGrafica(
    const SistemaParticulasGraficas *sistema,
    int indice
);

/* Propiedades visuales */

float obtenerProgresoParticulaGrafica(
    const ParticulaGrafica *particula
);

float obtenerOpacidadParticulaGrafica(
    const ParticulaGrafica *particula
);

float obtenerRadioParticulaGrafica(
    const ParticulaGrafica *particula
);

/* Actualizacion y renderizado */

void actualizarParticulasGraficas(
    SistemaParticulasGraficas *sistema,
    float deltaTiempo
);

void dibujarParticulasGraficas(
    const SistemaParticulasGraficas *sistema
);

#endif