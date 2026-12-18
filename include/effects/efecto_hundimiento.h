#ifndef EFECTO_HUNDIMIENTO_H
#define EFECTO_HUNDIMIENTO_H

#include "raylib.h"
#include "effects/efectos_graficos.h"
#include "effects/particulas_graficas.h"

/* Longitud maxima de un barco */

#define MAX_CASILLAS_HUNDIMIENTO 4

/* Cantidad de particulas por casilla */

#define NUM_PARTICULAS_HUNDIMIENTO 48

/* Velocidad de las particulas */

#define VELOCIDAD_MINIMA_HUNDIMIENTO 25.0f
#define VELOCIDAD_MAXIMA_HUNDIMIENTO 65.0f

/* Dimensiones de las particulas */

#define RADIO_MINIMO_PARTICULA_HUNDIMIENTO 2.0f
#define RADIO_MAXIMO_PARTICULA_HUNDIMIENTO 5.0f

/* Aceleracion vertical */

#define ACELERACION_HUNDIMIENTO 15.0f

/* Dimension maxima de la onda expansiva */

#define RADIO_MAXIMO_ONDA_HUNDIMIENTO 70.0f

/* Retraso entre explosiones consecutivas */

#define RETRASO_DESTELLO_HUNDIMIENTO 0.20f

/* Paleta de colores del hundimiento */

#define COLOR_HUNDIMIENTO_ROJO \
    ((Color){255, 65, 45, 255})

#define COLOR_HUNDIMIENTO_NARANJA \
    ((Color){255, 150, 50, 255})

#define COLOR_HUNDIMIENTO_AMARILLO \
    ((Color){255, 245, 190, 255})

/* Informacion visual del barco hundido */

typedef struct
{
    Vector2 centros[MAX_CASILLAS_HUNDIMIENTO];

    int longitud;

} ZonaHundimientoGrafico;

/* Preparar la zona del hundimiento */

int prepararZonaHundimientoGrafico(
    ZonaHundimientoGrafico *zona,
    Vector2 centroInicial,
    float tamCasilla,
    int longitud,
    int vertical
);

/* Calcular propiedades de las particulas */

Vector2 calcularVelocidadParticulaHundimiento(
    int indice
);

float calcularProgresoDestelloHundimiento(
    float progreso,
    int indiceCasilla
);

/* Generar particulas */

int generarParticulasHundimiento(
    SistemaParticulasGraficas *particulas,
    Vector2 posicion
);

/* Crear el efecto */

int crearEfectoHundimiento(
    SistemaEfectosGraficos *efectos,
    SistemaParticulasGraficas *particulas,
    const ZonaHundimientoGrafico *zona
);

/* Dibujar los efectos */

void dibujarEfectoHundimiento(
    const EfectoGrafico *efecto
);

void dibujarEfectosHundimiento(
    const SistemaEfectosGraficos *sistema
);

#endif
