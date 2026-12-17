#ifndef EFECTO_AGUA_H
#define EFECTO_AGUA_H

#include "raylib.h"
#include "effects/efectos_graficos.h"

#define NUM_ONDAS_AGUA 3
#define NUM_PARTICULAS_AGUA 8

#define RADIO_MINIMO_AGUA 4.0f
#define RADIO_MAXIMO_AGUA 48.0f

#define RETRASO_ONDAS_AGUA 0.16f
#define DISTANCIA_PARTICULAS_AGUA 32.0f

#define COLOR_EFECTO_AGUA \
    ((Color){120, 185, 230, 255})

#define COLOR_SALPICADURA_AGUA \
    ((Color){181, 229, 220, 255})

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