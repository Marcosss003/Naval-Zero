#ifndef EFECTO_IMPACTO_H
#define EFECTO_IMPACTO_H

#include "raylib.h"
#include "effects/efectos_graficos.h"
#include "effects/particulas_graficas.h"

/* Cantidad de particulas de la explosion */

#define NUM_PARTICULAS_IMPACTO 40

/* Velocidad de desplazamiento de las particulas */

#define VELOCIDAD_MINIMA_IMPACTO 30.0f
#define VELOCIDAD_MAXIMA_IMPACTO 80.0f

/* Dimensiones de las particulas */

#define RADIO_MINIMO_PARTICULA_IMPACTO 2.0f
#define RADIO_MAXIMO_PARTICULA_IMPACTO 4.5f

/* Aceleracion vertical */

#define ACELERACION_IMPACTO 20.0f

/* Dimension maxima de la onda expansiva */

#define RADIO_MAXIMO_ONDA_IMPACTO 55.0f

/* Paleta de colores de la explosion */

#define COLOR_IMPACTO_ROJO \
    ((Color){255, 90, 65, 255})

#define COLOR_IMPACTO_NARANJA \
    ((Color){255, 165, 65, 255})

#define COLOR_IMPACTO_AMARILLO \
    ((Color){255, 240, 180, 255})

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
