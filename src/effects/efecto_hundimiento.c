#include <stddef.h>
#include <math.h>

#include "effects/efecto_hundimiento.h"

/* Validar una posicion */

static int posicionHundimientoValida(
    Vector2 posicion
)
{
    return isfinite(posicion.x) &&
           isfinite(posicion.y);
}

/* Limitar el progreso */

static float limitarProgresoHundimiento(
    float progreso
)
{
    if (!isfinite(progreso) ||
        progreso < 0.0f)
    {
        return 0.0f;
    }

    if (progreso > 1.0f)
    {
        return 1.0f;
    }

    return progreso;
}

/* Preparar las casillas del barco hundido */

int prepararZonaHundimientoGrafico(
    ZonaHundimientoGrafico *zona,
    Vector2 centroInicial,
    float tamCasilla,
    int longitud,
    int vertical
)
{
    if (zona == NULL)
    {
        return 0;
    }

    *zona = (ZonaHundimientoGrafico){0};

    if (!posicionHundimientoValida(
            centroInicial
        ) ||
        !isfinite(tamCasilla) ||
        tamCasilla <= 0.0f ||
        longitud < 2 ||
        longitud > MAX_CASILLAS_HUNDIMIENTO ||
        (vertical != 0 && vertical != 1))
    {
        return 0;
    }

    for (int i = 0; i < longitud; i++)
    {
        Vector2 centro = centroInicial;

        if (vertical)
        {
            centro.y +=
                (float)i * tamCasilla;
        }
        else
        {
            centro.x +=
                (float)i * tamCasilla;
        }

        if (!posicionHundimientoValida(centro))
        {
            *zona = (ZonaHundimientoGrafico){0};

            return 0;
        }

        zona->centros[i] = centro;
    }

    zona->longitud = longitud;

    return 1;
}

/* Validar una zona de hundimiento */

static int zonaHundimientoValida(
    const ZonaHundimientoGrafico *zona
)
{
    if (zona == NULL ||
        zona->longitud < 2 ||
        zona->longitud > MAX_CASILLAS_HUNDIMIENTO)
    {
        return 0;
    }

    for (int i = 0;
         i < zona->longitud;
         i++)
    {
        if (!posicionHundimientoValida(
                zona->centros[i]
            ))
        {
            return 0;
        }
    }

    return 1;
}

/* Calcular la velocidad de una particula */

Vector2 calcularVelocidadParticulaHundimiento(
    int indice
)
{
    if (indice < 0 ||
        indice >= NUM_PARTICULAS_HUNDIMIENTO)
    {
        return (Vector2){0.0f, 0.0f};
    }

    float angulo =
        6.28318530718f *
        (float)indice /
        (float)NUM_PARTICULAS_HUNDIMIENTO;

    float variacion =
        (float)((indice * 11) % 17) /
        16.0f;

    float velocidad =
        VELOCIDAD_MINIMA_HUNDIMIENTO +
        (VELOCIDAD_MAXIMA_HUNDIMIENTO -
         VELOCIDAD_MINIMA_HUNDIMIENTO) *
        variacion;

    return (Vector2){
        cosf(angulo) * velocidad,
        sinf(angulo) * velocidad
    };
}

/* Obtener el color de una particula */

static Color obtenerColorParticulaHundimiento(
    int indice
)
{
    switch (indice % 3)
    {
        case 0:
            return COLOR_HUNDIMIENTO_ROJO;

        case 1:
            return COLOR_HUNDIMIENTO_NARANJA;

        default:
            return COLOR_HUNDIMIENTO_AMARILLO;
    }
}

/* Obtener el radio de una particula */

static float obtenerRadioParticulaHundimiento(
    int indice
)
{
    float variacion =
        (float)(indice % 6) / 5.0f;

    return RADIO_MINIMO_PARTICULA_HUNDIMIENTO +
           (RADIO_MAXIMO_PARTICULA_HUNDIMIENTO -
            RADIO_MINIMO_PARTICULA_HUNDIMIENTO) *
           variacion;
}

/* Calcular el progreso de un destello */

float calcularProgresoDestelloHundimiento(
    float progreso,
    int indiceCasilla
)
{
    if (!isfinite(progreso) ||
        indiceCasilla < 0 ||
        indiceCasilla >= MAX_CASILLAS_HUNDIMIENTO)
    {
        return -1.0f;
    }

    progreso =
        limitarProgresoHundimiento(progreso);

    float retrasoNormalizado =
        (float)indiceCasilla *
        RETRASO_DESTELLO_HUNDIMIENTO /
        DURACION_EFECTO_HUNDIMIENTO;

    if (progreso < retrasoNormalizado)
    {
        return -1.0f;
    }

    return limitarProgresoHundimiento(
        (progreso - retrasoNormalizado) /
        (1.0f - retrasoNormalizado)
    );
}

/* Generar las particulas de una casilla */

int generarParticulasHundimiento(
    SistemaParticulasGraficas *particulas,
    Vector2 posicion
)
{
    if (particulas == NULL ||
        !posicionHundimientoValida(posicion))
    {
        return 0;
    }

    Vector2 aceleracion = {
        0.0f,
        ACELERACION_HUNDIMIENTO
    };

    int cantidad = 0;

    for (int i = 0;
         i < NUM_PARTICULAS_HUNDIMIENTO;
         i++)
    {
        int indice =
            crearParticulaGrafica(
                particulas,
                posicion,
                calcularVelocidadParticulaHundimiento(i),
                aceleracion,
                obtenerColorParticulaHundimiento(i),
                obtenerRadioParticulaHundimiento(i),
                DURACION_EFECTO_HUNDIMIENTO
            );

        if (indice == -1)
        {
            break;
        }

        cantidad++;
    }

    return cantidad;
}

/* Crear los efectos de un barco hundido */

int crearEfectoHundimiento(
    SistemaEfectosGraficos *efectos,
    SistemaParticulasGraficas *particulas,
    const ZonaHundimientoGrafico *zona
)
{
    if (efectos == NULL ||
        particulas == NULL ||
        !zonaHundimientoValida(zona))
    {
        return 0;
    }

    int disponibles =
        MAX_EFECTOS_GRAFICOS -
        contarEfectosGraficosActivos(efectos);

    if (disponibles < zona->longitud)
    {
        return 0;
    }

    int indices[MAX_CASILLAS_HUNDIMIENTO];

    int creados = 0;

    for (int i = 0;
         i < zona->longitud;
         i++)
    {
        float retraso =
            (float)i *
            RETRASO_DESTELLO_HUNDIMIENTO;

        int indice =
            crearEfectoGraficoConRetraso(
                efectos,
                EFECTO_HUNDIMIENTO,
                zona->centros[i].x,
                zona->centros[i].y,
                DURACION_EFECTO_HUNDIMIENTO,
                retraso
            );

        if (indice == -1)
        {
            /*
             * Cancelar los efectos ya creados
             * si no se completa el hundimiento.
             */

            for (int j = 0; j < creados; j++)
            {
                desactivarEfectoGrafico(
                    efectos,
                    indices[j]
                );
            }

            return 0;
        }

        indices[creados] = indice;

        creados++;
    }

    /* Generar las particulas */

    for (int i = 0;
         i < zona->longitud;
         i++)
    {
        generarParticulasHundimiento(
            particulas,
            zona->centros[i]
        );
    }

    return creados;
}

/* Dibujar la onda expansiva */

static void dibujarOndaHundimiento(
    Vector2 centro,
    float progreso
)
{
    float radio =
        5.0f +
        (RADIO_MAXIMO_ONDA_HUNDIMIENTO -
         5.0f) *
        progreso;

    float intensidad =
        1.0f - progreso;

    DrawRing(
        centro,
        radio - 3.0f,
        radio,
        0.0f,
        360.0f,
        48,
        Fade(
            COLOR_HUNDIMIENTO_ROJO,
            intensidad * intensidad
        )
    );
}

/* Dibujar el resplandor */

static void dibujarResplandorHundimiento(
    Vector2 centro,
    float progreso
)
{
    float intensidad =
        1.0f - progreso;

    DrawCircleV(
        centro,
        28.0f * intensidad,
        Fade(
            COLOR_HUNDIMIENTO_ROJO,
            0.18f * intensidad
        )
    );

    DrawCircleV(
        centro,
        18.0f * intensidad,
        Fade(
            COLOR_HUNDIMIENTO_NARANJA,
            0.40f * intensidad
        )
    );
}

/* Dibujar el destello central */

static void dibujarDestelloHundimiento(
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
            COLOR_HUNDIMIENTO_NARANJA,
            intensidad
        )
    );

    DrawCircleV(
        centro,
        6.0f * intensidad,
        Fade(
            COLOR_HUNDIMIENTO_AMARILLO,
            intensidad
        )
    );
}

/* Dibujar un efecto de hundimiento */

void dibujarEfectoHundimiento(
    const EfectoGrafico *efecto
)
{
    if (efecto == NULL ||
        efecto->tipo != EFECTO_HUNDIMIENTO ||
        !efectoGraficoVisible(efecto))
    {
        return;
    }

    float progreso =
        obtenerProgresoVisibleEfectoGrafico(
            efecto
        );

    if (progreso >= 1.0f)
    {
        return;
    }

    Vector2 centro = {
        efecto->x,
        efecto->y
    };

    dibujarOndaHundimiento(
        centro,
        progreso
    );

    dibujarResplandorHundimiento(
        centro,
        progreso
    );

    dibujarDestelloHundimiento(
        centro,
        progreso
    );
}

/* Dibujar todos los hundimientos */

void dibujarEfectosHundimiento(
    const SistemaEfectosGraficos *efectos
)
{
    if (efectos == NULL)
    {
        return;
    }

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        const EfectoGrafico *efecto =
            obtenerEfectoGrafico(
                efectos,
                i
            );

        if (efecto != NULL &&
            efecto->tipo == EFECTO_HUNDIMIENTO)
        {
            dibujarEfectoHundimiento(
                efecto
            );
        }
    }
}