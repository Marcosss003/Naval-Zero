#include <stddef.h>
#include <math.h>

#include "effects/efecto_impacto.h"

/* Limitar el progreso */

static float limitarProgresoImpacto(
    float progreso
)
{
    if (!isfinite(progreso))
    {
        return 0.0f;
    }

    if (progreso < 0.0f)
    {
        return 0.0f;
    }

    if (progreso > 1.0f)
    {
        return 1.0f;
    }

    return progreso;
}

/* Calcular la velocidad de una particula */

Vector2 calcularVelocidadParticulaImpacto(
    int indice
)
{
    if (indice < 0 ||
        indice >= NUM_PARTICULAS_IMPACTO)
    {
        return (Vector2){0.0f, 0.0f};
    }

    const float vueltaCompleta =
        6.28318530718f;

    float angulo =
        vueltaCompleta *
        (float)indice /
        (float)NUM_PARTICULAS_IMPACTO;

    float variacion =
        (float)((indice * 7) % 11) /
        10.0f;

    float velocidad =
        VELOCIDAD_MINIMA_IMPACTO +
        (VELOCIDAD_MAXIMA_IMPACTO -
         VELOCIDAD_MINIMA_IMPACTO) *
        variacion;

    Vector2 resultado;

    resultado.x =
        cosf(angulo) * velocidad;

    resultado.y =
        sinf(angulo) * velocidad;

    return resultado;
}

/* Obtener el color de una particula */

Color obtenerColorParticulaImpacto(
    int indice
)
{
    if (indice < 0 ||
        indice >= NUM_PARTICULAS_IMPACTO)
    {
        return BLANK;
    }

    switch (indice % 3)
    {
        case 0:
            return COLOR_IMPACTO_ROJO;

        case 1:
            return COLOR_IMPACTO_NARANJA;

        default:
            return COLOR_IMPACTO_AMARILLO;
    }
}

/* Calcular el radio de una particula */

static float calcularRadioParticulaImpacto(
    int indice
)
{
    float variacion =
        (float)(indice % 5) / 4.0f;

    return RADIO_MINIMO_PARTICULA_IMPACTO +
           (RADIO_MAXIMO_PARTICULA_IMPACTO -
            RADIO_MINIMO_PARTICULA_IMPACTO) *
           variacion;
}

/* Calcular el radio de la onda expansiva */

float calcularRadioOndaImpacto(
    float progreso
)
{
    progreso =
        limitarProgresoImpacto(progreso);

    return 5.0f +
           (RADIO_MAXIMO_ONDA_IMPACTO -
            5.0f) *
           progreso;
}

/* Generar los fragmentos de una explosion */

int generarParticulasImpacto(
    SistemaParticulasGraficas *particulas,
    Vector2 posicion
)
{
    if (particulas == NULL ||
        !isfinite(posicion.x) ||
        !isfinite(posicion.y))
    {
        return 0;
    }

    int cantidad = 0;

    Vector2 aceleracion = {
        0.0f,
        ACELERACION_IMPACTO
    };

    for (int i = 0;
         i < NUM_PARTICULAS_IMPACTO;
         i++)
    {
        Vector2 velocidad =
            calcularVelocidadParticulaImpacto(
                i
            );

        Color color =
            obtenerColorParticulaImpacto(
                i
            );

        float radio =
            calcularRadioParticulaImpacto(
                i
            );

        int indice = crearParticulaGrafica(
            particulas,
            posicion,
            velocidad,
            aceleracion,
            color,
            radio,
            DURACION_EFECTO_IMPACTO
        );

        if (indice == -1)
        {
            break;
        }

        cantidad++;
    }

    return cantidad;
}

/* Crear un efecto completo de impacto */

int crearEfectoImpacto(
    SistemaEfectosGraficos *efectos,
    SistemaParticulasGraficas *particulas,
    Vector2 posicion
)
{
    if (efectos == NULL ||
        particulas == NULL)
    {
        return -1;
    }

    int indice = crearEfectoGrafico(
        efectos,
        EFECTO_IMPACTO,
        posicion.x,
        posicion.y
    );

    if (indice == -1)
    {
        return -1;
    }

    generarParticulasImpacto(
        particulas,
        posicion
    );

    return indice;
}

/* Comprobar el estado del efecto */

static int efectoImpactoValido(
    const EfectoGrafico *efecto
)
{
    if (efecto == NULL ||
        !efecto->activo ||
        efecto->tipo != EFECTO_IMPACTO)
    {
        return 0;
    }

    if (!isfinite(efecto->x) ||
        !isfinite(efecto->y))
    {
        return 0;
    }

    if (!isfinite(efecto->duracion) ||
        efecto->duracion <= 0.0f ||
        !isfinite(efecto->tiempo) ||
        efecto->tiempo < 0.0f ||
        efecto->tiempo >= efecto->duracion)
    {
        return 0;
    }

    return 1;
}

/* Dibujar la onda expansiva */

static void dibujarOndaImpacto(
    Vector2 centro,
    float progreso
)
{
    float radio =
        calcularRadioOndaImpacto(
            progreso
        );

    float intensidad =
        1.0f - progreso;

    float opacidad =
        intensidad * intensidad;

    DrawRing(
        centro,
        radio - 2.0f,
        radio,
        0.0f,
        360.0f,
        48,
        Fade(
            COLOR_IMPACTO_ROJO,
            opacidad
        )
    );
}

/* Dibujar el resplandor de la explosion */

static void dibujarResplandorImpacto(
    Vector2 centro,
    float progreso
)
{
    float intensidad =
        1.0f - progreso;

    DrawCircleV(
        centro,
        22.0f * intensidad,
        Fade(
            COLOR_IMPACTO_ROJO,
            intensidad * 0.15f
        )
    );

    DrawCircleV(
        centro,
        14.0f * intensidad,
        Fade(
            COLOR_IMPACTO_NARANJA,
            intensidad * 0.35f
        )
    );
}

/* Dibujar el destello central */

static void dibujarDestelloImpacto(
    Vector2 centro,
    float progreso
)
{
    float intensidad =
        1.0f - progreso;

    DrawCircleV(
        centro,
        9.0f * intensidad,
        Fade(
            COLOR_IMPACTO_NARANJA,
            intensidad
        )
    );

    DrawCircleV(
        centro,
        4.5f * intensidad,
        Fade(
            COLOR_IMPACTO_AMARILLO,
            intensidad
        )
    );
}

/* Dibujar un efecto individual */

void dibujarEfectoImpacto(
    const EfectoGrafico *efecto
)
{
    if (!efectoImpactoValido(efecto))
    {
        return;
    }

    Vector2 centro = {
        efecto->x,
        efecto->y
    };

    float progreso =
        obtenerProgresoEfectoGrafico(
            efecto
        );

    if (progreso >= 1.0f)
    {
        return;
    }

    dibujarOndaImpacto(
        centro,
        progreso
    );

    dibujarResplandorImpacto(
        centro,
        progreso
    );

    dibujarDestelloImpacto(
        centro,
        progreso
    );
}

/* Dibujar todos los impactos activos */

void dibujarEfectosImpacto(
    const SistemaEfectosGraficos *sistema
)
{
    if (sistema == NULL)
    {
        return;
    }

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        const EfectoGrafico *efecto =
            obtenerEfectoGrafico(
                sistema,
                i
            );

        if (efecto == NULL)
        {
            continue;
        }

        if (efecto->tipo == EFECTO_IMPACTO)
        {
            dibujarEfectoImpacto(
                efecto
            );
        }
    }
}