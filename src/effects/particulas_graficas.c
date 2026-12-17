#include <stddef.h>
#include <math.h>

#include "effects/particulas_graficas.h"

/* Comprobar si un vector es valido */

static int vectorParticulaValido(
    Vector2 vector
)
{
    return isfinite(vector.x) &&
           isfinite(vector.y);
}

/* Limpiar una particula */

static void limpiarParticulaGrafica(
    ParticulaGrafica *particula
)
{
    if (particula == NULL)
    {
        return;
    }

    *particula = (ParticulaGrafica){0};
}

/* Buscar un espacio disponible */

static int buscarParticulaDisponible(
    const SistemaParticulasGraficas *sistema
)
{
    if (sistema == NULL)
    {
        return -1;
    }

    for (int i = 0;
         i < MAX_PARTICULAS_GRAFICAS;
         i++)
    {
        if (!sistema->particulas[i].activa)
        {
            return i;
        }
    }

    return -1;
}

/* Comprobar el estado de una particula */

static int particulaGraficaValida(
    const ParticulaGrafica *particula
)
{
    if (particula == NULL ||
        !particula->activa)
    {
        return 0;
    }

    if (!vectorParticulaValido(
            particula->posicion
        ) ||
        !vectorParticulaValido(
            particula->velocidad
        ) ||
        !vectorParticulaValido(
            particula->aceleracion
        ))
    {
        return 0;
    }

    if (!isfinite(particula->radio) ||
        particula->radio <= 0.0f)
    {
        return 0;
    }

    if (!isfinite(particula->duracion) ||
        particula->duracion <= 0.0f ||
        !isfinite(particula->tiempo) ||
        particula->tiempo < 0.0f ||
        particula->tiempo >= particula->duracion)
    {
        return 0;
    }

    return 1;
}

/* Inicializar el sistema */

void inicializarParticulasGraficas(
    SistemaParticulasGraficas *sistema
)
{
    if (sistema == NULL)
    {
        return;
    }

    for (int i = 0;
         i < MAX_PARTICULAS_GRAFICAS;
         i++)
    {
        limpiarParticulaGrafica(
            &sistema->particulas[i]
        );
    }
}

/* Reiniciar el sistema */

void reiniciarParticulasGraficas(
    SistemaParticulasGraficas *sistema
)
{
    inicializarParticulasGraficas(
        sistema
    );
}

/* Crear una particula */

int crearParticulaGrafica(
    SistemaParticulasGraficas *sistema,
    Vector2 posicion,
    Vector2 velocidad,
    Vector2 aceleracion,
    Color color,
    float radio,
    float duracion
)
{
    if (sistema == NULL)
    {
        return -1;
    }

    if (!vectorParticulaValido(posicion) ||
        !vectorParticulaValido(velocidad) ||
        !vectorParticulaValido(aceleracion))
    {
        return -1;
    }

    if (!isfinite(radio) ||
        radio <= 0.0f ||
        !isfinite(duracion) ||
        duracion <= 0.0f)
    {
        return -1;
    }

    int indice =
        buscarParticulaDisponible(
            sistema
        );

    if (indice == -1)
    {
        return -1;
    }

    ParticulaGrafica *particula =
        &sistema->particulas[indice];

    particula->posicion = posicion;
    particula->velocidad = velocidad;
    particula->aceleracion = aceleracion;

    particula->color = color;

    particula->radio = radio;
    particula->tiempo = 0.0f;
    particula->duracion = duracion;

    particula->activa = 1;

    return indice;
}

/* Contar las particulas activas */

int contarParticulasGraficasActivas(
    const SistemaParticulasGraficas *sistema
)
{
    if (sistema == NULL)
    {
        return 0;
    }

    int cantidad = 0;

    for (int i = 0;
         i < MAX_PARTICULAS_GRAFICAS;
         i++)
    {
        if (sistema->particulas[i].activa)
        {
            cantidad++;
        }
    }

    return cantidad;
}

/* Consultar una particula activa */

const ParticulaGrafica *obtenerParticulaGrafica(
    const SistemaParticulasGraficas *sistema,
    int indice
)
{
    if (sistema == NULL)
    {
        return NULL;
    }

    if (indice < 0 ||
        indice >= MAX_PARTICULAS_GRAFICAS)
    {
        return NULL;
    }

    const ParticulaGrafica *particula =
        &sistema->particulas[indice];

    if (!particulaGraficaValida(particula))
    {
        return NULL;
    }

    return particula;
}

/* Obtener el progreso normalizado */

float obtenerProgresoParticulaGrafica(
    const ParticulaGrafica *particula
)
{
    if (!particulaGraficaValida(particula))
    {
        return 0.0f;
    }

    return particula->tiempo /
           particula->duracion;
}

/* Obtener la opacidad */

float obtenerOpacidadParticulaGrafica(
    const ParticulaGrafica *particula
)
{
    if (!particulaGraficaValida(particula))
    {
        return 0.0f;
    }

    return 1.0f -
           obtenerProgresoParticulaGrafica(
               particula
           );
}

/* Obtener el radio actual */

float obtenerRadioParticulaGrafica(
    const ParticulaGrafica *particula
)
{
    if (!particulaGraficaValida(particula))
    {
        return 0.0f;
    }

    return particula->radio *
           obtenerOpacidadParticulaGrafica(
               particula
           );
}

/* Actualizar una particula */

static void actualizarParticulaGrafica(
    ParticulaGrafica *particula,
    float deltaTiempo
)
{
    if (!particulaGraficaValida(particula))
    {
        limpiarParticulaGrafica(particula);

        return;
    }

    float tiempoRestante =
        particula->duracion -
        particula->tiempo;

    if (deltaTiempo >= tiempoRestante)
    {
        limpiarParticulaGrafica(particula);

        return;
    }

    /* Integracion de Euler semiimplicita */

    particula->velocidad.x +=
        particula->aceleracion.x *
        deltaTiempo;

    particula->velocidad.y +=
        particula->aceleracion.y *
        deltaTiempo;

    particula->posicion.x +=
        particula->velocidad.x *
        deltaTiempo;

    particula->posicion.y +=
        particula->velocidad.y *
        deltaTiempo;

    particula->tiempo += deltaTiempo;

    /* Comprobar el resultado de la actualizacion */

    if (!particulaGraficaValida(particula))
    {
        limpiarParticulaGrafica(particula);
    }
}

/* Actualizar todas las particulas */

void actualizarParticulasGraficas(
    SistemaParticulasGraficas *sistema,
    float deltaTiempo
)
{
    if (sistema == NULL)
    {
        return;
    }

    if (!isfinite(deltaTiempo) ||
        deltaTiempo <= 0.0f)
    {
        return;
    }

    for (int i = 0;
         i < MAX_PARTICULAS_GRAFICAS;
         i++)
    {
        ParticulaGrafica *particula =
            &sistema->particulas[i];

        if (particula->activa)
        {
            actualizarParticulaGrafica(
                particula,
                deltaTiempo
            );
        }
    }
}

/* Dibujar una particula */

static void dibujarParticulaGrafica(
    const ParticulaGrafica *particula
)
{
    if (!particulaGraficaValida(particula))
    {
        return;
    }

    float radio =
        obtenerRadioParticulaGrafica(
            particula
        );

    float opacidad =
        obtenerOpacidadParticulaGrafica(
            particula
        );

    Color color = particula->color;

    color.a = (unsigned char)(
        (float)color.a * opacidad
    );

    DrawCircleV(
        particula->posicion,
        radio,
        color
    );
}

/* Dibujar todas las particulas activas */

void dibujarParticulasGraficas(
    const SistemaParticulasGraficas *sistema
)
{
    if (sistema == NULL)
    {
        return;
    }

    for (int i = 0;
         i < MAX_PARTICULAS_GRAFICAS;
         i++)
    {
        if (sistema->particulas[i].activa)
        {
            dibujarParticulaGrafica(
                &sistema->particulas[i]
            );
        }
    }
}