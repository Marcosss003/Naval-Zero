#ifndef EFECTO_HUNDIMIENTO_H
#define EFECTO_HUNDIMIENTO_H

#include "raylib.h"
#include "effects/efectos_graficos.h"
#include "effects/particulas_graficas.h"

#define MAX_CASILLAS_HUNDIMIENTO 4

#define NUM_PARTICULAS_HUNDIMIENTO 32

#define VELOCIDAD_MINIMA_HUNDIMIENTO 60.0f
#define VELOCIDAD_MAXIMA_HUNDIMIENTO 150.0f

#define RADIO_MINIMO_PARTICULA_HUNDIMIENTO 1.5f
#define RADIO_MAXIMO_PARTICULA_HUNDIMIENTO 4.0f

#define ACELERACION_HUNDIMIENTO 45.0f

#define RADIO_MAXIMO_ONDA_HUNDIMIENTO 56.0f

#define RETRASO_DESTELLO_HUNDIMIENTO 0.10f

#define COLOR_HUNDIMIENTO_ROJO \
    ((Color){241, 109, 86, 255})

#define COLOR_HUNDIMIENTO_NARANJA \
    ((Color){255, 176, 94, 255})

#define COLOR_HUNDIMIENTO_AMARILLO \
    ((Color){255, 230, 173, 255})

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