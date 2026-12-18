#ifndef EFECTOS_GRAFICOS_H
#define EFECTOS_GRAFICOS_H

#include <stdint.h>

#define MAX_EFECTOS_GRAFICOS 32

/* Duracion de los efectos graficos en segundos */

#define DURACION_EFECTO_DISPARO 0.65f
#define DURACION_EFECTO_AGUA 1.30f
#define DURACION_EFECTO_IMPACTO 1.20f
#define DURACION_EFECTO_HUNDIMIENTO 2.00f

/* Tipos de efectos graficos */

typedef enum
{
    EFECTO_NINGUNO,
    EFECTO_DISPARO,
    EFECTO_AGUA,
    EFECTO_IMPACTO,
    EFECTO_HUNDIMIENTO

} TipoEfectoGrafico;

/* Estado individual de un efecto */

typedef struct
{
    TipoEfectoGrafico tipo;

    float x;
    float y;

    float tiempo;
    float duracion;

    int activo;

    float retraso;

    uint64_t generacion;

} EfectoGrafico;

/* Gestor de efectos graficos */

typedef struct
{
    EfectoGrafico efectos[MAX_EFECTOS_GRAFICOS];

    uint64_t ultimaGeneracion;

} SistemaEfectosGraficos;

/* Inicializacion y reinicio */

void inicializarEfectosGraficos(
    SistemaEfectosGraficos *sistema
);

void reiniciarEfectosGraficos(
    SistemaEfectosGraficos *sistema
);

/* Propiedades de los efectos */

float obtenerDuracionEfectoGrafico(
    TipoEfectoGrafico tipo
);

float obtenerProgresoEfectoGrafico(
    const EfectoGrafico *efecto
);

float obtenerProgresoVisibleEfectoGrafico(
    const EfectoGrafico *efecto
);

int efectoGraficoVisible(
    const EfectoGrafico *efecto
);

/* Consultas del sistema */

int contarEfectosGraficosActivos(
    const SistemaEfectosGraficos *sistema
);

int existenEfectosGraficosActivos(
    const SistemaEfectosGraficos *sistema
);

/* Creacion de efectos */

int crearEfectoGrafico(
    SistemaEfectosGraficos *sistema,
    TipoEfectoGrafico tipo,
    float x,
    float y
);

int crearEfectoGraficoPersonalizado(
    SistemaEfectosGraficos *sistema,
    TipoEfectoGrafico tipo,
    float x,
    float y,
    float duracion
);

int crearEfectoGraficoConRetraso(
    SistemaEfectosGraficos *sistema,
    TipoEfectoGrafico tipo,
    float x,
    float y,
    float duracion,
    float retraso
);

/* Actualizacion y desactivacion */

void actualizarEfectosGraficos(
    SistemaEfectosGraficos *sistema,
    float deltaTiempo
);

int desactivarEfectoGrafico(
    SistemaEfectosGraficos *sistema,
    int indice
);

/* Acceso a los efectos */

const EfectoGrafico *obtenerEfectoGrafico(
    const SistemaEfectosGraficos *sistema,
    int indice
);

const EfectoGrafico *obtenerEfectoGraficoSeguro(
    const SistemaEfectosGraficos *sistema,
    int indice,
    uint64_t generacion
);

#endif
