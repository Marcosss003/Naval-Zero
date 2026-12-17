#include <stddef.h>
#include <math.h>

#include "effects/efecto_agua.h"

/* Limitar el progreso entre 0 y 1 */

static float limitarProgresoAgua(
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

/* Calcular el progreso de una onda */

float calcularProgresoOndaAgua(
    float progreso,
    int indiceOnda
)
{
    if (!isfinite(progreso))
    {
        return -1.0f;
    }

    if (indiceOnda < 0 ||
        indiceOnda >= NUM_ONDAS_AGUA)
    {
        return -1.0f;
    }

    progreso =
        limitarProgresoAgua(progreso);

    float retraso =
        (float)indiceOnda *
        RETRASO_ONDAS_AGUA;

    if (progreso < retraso)
    {
        return -1.0f;
    }

    float progresoOnda =
        (progreso - retraso) /
        (1.0f - retraso);

    return limitarProgresoAgua(
        progresoOnda
    );
}

/* Calcular el radio de una onda */

float calcularRadioOndaAgua(
    float progreso
)
{
    progreso =
        limitarProgresoAgua(progreso);

    return RADIO_MINIMO_AGUA +
           (RADIO_MAXIMO_AGUA -
            RADIO_MINIMO_AGUA) *
           progreso;
}

/* Calcular la transparencia */

float calcularOpacidadOndaAgua(
    float progreso
)
{
    progreso =
        limitarProgresoAgua(progreso);

    float intensidad =
        1.0f - progreso;

    return intensidad * intensidad;
}

/* Crear un nuevo efecto de agua */

int crearEfectoAgua(
    SistemaEfectosGraficos *sistema,
    Vector2 posicion
)
{
    return crearEfectoGrafico(
        sistema,
        EFECTO_AGUA,
        posicion.x,
        posicion.y
    );
}

/* Comprobar si el efecto es valido */

static int efectoAguaValido(
    const EfectoGrafico *efecto
)
{
    if (efecto == NULL)
    {
        return 0;
    }

    if (!efecto->activo ||
        efecto->tipo != EFECTO_AGUA)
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

/* Dibujar una onda individual */

static void dibujarOndaAgua(
    Vector2 centro,
    float progreso
)
{
    if (progreso < 0.0f ||
        progreso >= 1.0f)
    {
        return;
    }

    float radio =
        calcularRadioOndaAgua(
            progreso
        );

    float opacidad =
        calcularOpacidadOndaAgua(
            progreso
        );

    float grosor =
        1.0f +
        (1.0f - progreso);

    float radioInterior =
        radio - grosor;

    if (radioInterior < 0.0f)
    {
        radioInterior = 0.0f;
    }

    Color color = Fade(
        COLOR_EFECTO_AGUA,
        opacidad
    );

    DrawRing(
        centro,
        radioInterior,
        radio,
        0.0f,
        360.0f,
        48,
        color
    );
}

/* Dibujar las ondas expansivas */

static void dibujarOndasAgua(
    Vector2 centro,
    float progreso
)
{
    for (int i = 0;
         i < NUM_ONDAS_AGUA;
         i++)
    {
        float progresoOnda =
            calcularProgresoOndaAgua(
                progreso,
                i
            );

        if (progresoOnda < 0.0f)
        {
            continue;
        }

        dibujarOndaAgua(
            centro,
            progresoOnda
        );
    }
}

/* Dibujar las particulas de agua */

static void dibujarParticulasAgua(
    Vector2 centro,
    float progreso
)
{
    const float vueltaCompleta =
        6.28318530718f;

    float distancia =
        3.0f +
        DISTANCIA_PARTICULAS_AGUA *
        progreso;

    float intensidad =
        1.0f - progreso;

    float radio =
        2.5f * intensidad;

    Color color = Fade(
        COLOR_SALPICADURA_AGUA,
        intensidad
    );

    for (int i = 0;
         i < NUM_PARTICULAS_AGUA;
         i++)
    {
        float angulo =
            vueltaCompleta *
            (float)i /
            (float)NUM_PARTICULAS_AGUA;

        Vector2 posicion;

        posicion.x =
            centro.x +
            cosf(angulo) * distancia;

        posicion.y =
            centro.y +
            sinf(angulo) * distancia;

        DrawCircleV(
            posicion,
            radio,
            color
        );
    }
}

/* Dibujar el destello central */

static void dibujarDestelloAgua(
    Vector2 centro,
    float progreso
)
{
    float intensidad =
        1.0f - progreso;

    DrawCircleV(
        centro,
        12.0f * intensidad,
        Fade(
            COLOR_EFECTO_AGUA,
            intensidad * 0.15f
        )
    );

    DrawCircleV(
        centro,
        6.0f * intensidad,
        Fade(
            COLOR_SALPICADURA_AGUA,
            intensidad
        )
    );
}

/* Dibujar un efecto de agua completo */

void dibujarEfectoAgua(
    const EfectoGrafico *efecto
)
{
    if (!efectoAguaValido(efecto))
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

    dibujarOndasAgua(
        centro,
        progreso
    );

    dibujarParticulasAgua(
        centro,
        progreso
    );

    dibujarDestelloAgua(
        centro,
        progreso
    );
}

/* Dibujar todos los efectos activos de agua */

void dibujarEfectosAgua(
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

        if (efecto->tipo == EFECTO_AGUA)
        {
            dibujarEfectoAgua(
                efecto
            );
        }
    }
}