#ifndef RADAR_GRAFICO_H
#define RADAR_GRAFICO_H

#include "raylib.h"

#define VELOCIDAD_RADAR_GRAFICO 90.0f

#define ANGULO_ESTELA_RADAR 65.0f

#define NUM_SEGMENTOS_ESTELA_RADAR 32
#define NUM_CIRCULOS_RADAR 4
#define NUM_MARCAS_RADAR 36

#define COLOR_PRINCIPAL_RADAR \
    ((Color){117, 225, 176, 255})

#define COLOR_FONDO_RADAR \
    ((Color){7, 21, 29, 255})

#define COLOR_REJILLA_RADAR \
    ((Color){54, 93, 99, 255})

/* Estado del radar */

typedef struct
{
    float angulo;
    float velocidad;

    int activo;

} RadarGrafico;

/* Inicializacion y reinicio */

void inicializarRadarGrafico(
    RadarGrafico *radar
);

void reiniciarRadarGrafico(
    RadarGrafico *radar
);

/* Control del radar */

void activarRadarGrafico(
    RadarGrafico *radar
);

void desactivarRadarGrafico(
    RadarGrafico *radar
);

int radarGraficoActivo(
    const RadarGrafico *radar
);

int configurarVelocidadRadarGrafico(
    RadarGrafico *radar,
    float velocidad
);

/* Propiedades matematicas */

float normalizarAnguloRadar(
    float angulo
);

float obtenerPeriodoRadarGrafico(
    const RadarGrafico *radar
);

float calcularOpacidadEstelaRadar(
    float progreso
);

Vector2 calcularPuntoRadarGrafico(
    Vector2 centro,
    float radio,
    float angulo
);

/* Actualizacion */

void actualizarRadarGrafico(
    RadarGrafico *radar,
    float deltaTiempo
);

/* Renderizado */

void dibujarRadarGrafico(
    const RadarGrafico *radar,
    Vector2 centro,
    float radio
);

#endif