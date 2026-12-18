#ifndef EFECTO_AGUA_H
#define EFECTO_AGUA_H

#include "raylib.h"
#include "effects/efectos_graficos.h"

/* Configuracion de ondas y salpicaduras */

#define NUM_ONDAS_AGUA 4
#define NUM_PARTICULAS_AGUA 16

/* Dimensiones de las ondas expansivas */

#define RADIO_MINIMO_AGUA 4.0f
#define RADIO_MAXIMO_AGUA 60.0f

/* Separacion temporal relativa entre ondas */

#define RETRASO_ONDAS_AGUA 0.14f

/* Distancia maxima de las salpicaduras */

#define DISTANCIA_PARTICULAS_AGUA 44.0f

/* Colores del efecto de agua */

#define COLOR_EFECTO_AGUA \
    ((Color){100, 195, 255, 255})

#define COLOR_SALPICADURA_AGUA \
    ((Color){200, 240, 255, 255})

/* Calcular las propiedades de las ondas */

float calcularProgresoOndaAgua(
    float progreso,
    int indiceOnda
);

float calcularRadioOndaAgua(
    float progreso
);

float calcularOpacidadOndaAgua(
    float progreso
);

/* Crear un efecto de agua */

int crearEfectoAgua(
    SistemaEfectosGraficos *sistema,
    Vector2 posicion
);

/* Dibujar un efecto individual */

void dibujarEfectoAgua(
    const EfectoGrafico *efecto
);

/* Dibujar todos los efectos de agua */

void dibujarEfectosAgua(
    const SistemaEfectosGraficos *sistema
);

#endif
