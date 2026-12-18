
#ifndef PROYECTILES_GRAFICOS_H
#define PROYECTILES_GRAFICOS_H

#include "raylib.h"

#include "effects/control_animaciones.h"
#include "effects/eventos_animacion.h"
#include "graphics/combate_grafico.h"

/* Informacion necesaria para representar un disparo */

typedef struct
{
    Vector2 origen;

    Vector2 destino;

    Color color;

    ResultadoAnimacionDisparo resultado;

    ZonaHundimientoGrafico zonaHundimiento;

} ProyectilGrafico;

/* Obtener el centro de un tablero */

int obtenerCentroTableroProyectil(
    const TableroGrafico *tablero,
    Vector2 *centro
);

/* Obtener el centro de una casilla */

int obtenerCentroCasillaProyectil(
    const TableroGrafico *tablero,
    int fila,
    int columna,
    Vector2 *centro
);

/* Convertir un resultado logico en visual */

ResultadoAnimacionDisparo convertirResultadoProyectil(
    ResultadoDisparo resultado
);

/* Preparar la informacion visual del disparo */

int prepararProyectilGrafico(
    const EventoCombateAnimado *evento,
    const CombateGrafico *combate,
    const Partida *partida,
    ProyectilGrafico *proyectil
);

/* Iniciar la animacion de un proyectil */

int reproducirProyectilGrafico(
    ControlAnimaciones *control,
    const ProyectilGrafico *proyectil
);

/* Detectar y reproducir un nuevo evento */

int procesarEventoProyectilGrafico(
    DetectorEventosAnimacion *detector,
    ControlAnimaciones *control,
    const CombateGrafico *combate,
    const Partida *partida
);

#endif
