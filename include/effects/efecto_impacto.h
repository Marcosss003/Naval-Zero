#ifndef EFECTO_IMPACTO_H
#define EFECTO_IMPACTO_H

#include "raylib.h"
#include "effects/efectos_graficos.h"
#include "effects/particulas_graficas.h"

#define NUM_PARTICULAS_IMPACTO 24

#define VELOCIDAD_MINIMA_IMPACTO 45.0f
#define VELOCIDAD_MAXIMA_IMPACTO 110.0f

#define RADIO_MINIMO_PARTICULA_IMPACTO 1.5f
#define RADIO_MAXIMO_PARTICULA_IMPACTO 3.5f

#define ACELERACION_IMPACTO 35.0f

#define RADIO_MAXIMO_ONDA_IMPACTO 38.0f

#define COLOR_IMPACTO_ROJO \
    ((Color){241, 109, 86, 255})

#define COLOR_IMPACTO_NARANJA \
    ((Color){255, 176, 94, 255})

#define COLOR_IMPACTO_AMARILLO \
    ((Color){255, 230, 173, 255})

/* Obtener propiedades de la explosion */

Vector2 calcularVelocidadParticulaImpacto(
    int indice
);

Color obtenerColorParticulaImpacto(
    int indice
);

float calcularRadioOndaImpacto(
    float progreso
);

/* Generar las particulas */

int generarParticulasImpacto(
    SistemaParticulasGraficas *particulas,
    Vector2 posicion
);

/* Crear una explosion completa */

int crearEfectoImpacto(
    SistemaEfectosGraficos *efectos,
    SistemaParticulasGraficas *particulas,
    Vector2 posicion
);

/* Dibujar los efectos */

void dibujarEfectoImpacto(
    const EfectoGrafico *efecto
);

void dibujarEfectosImpacto(
    const SistemaEfectosGraficos *sistema
);

#endif