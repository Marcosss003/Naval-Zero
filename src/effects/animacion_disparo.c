#include <stddef.h>
#include <math.h>

#include "effects/animacion_disparo.h"

/* Validar una posicion */

static int posicionDisparoValida(
    Vector2 posicion
)
{
    return isfinite(posicion.x) &&
           isfinite(posicion.y);
}

/* Limitar el progreso */

static float limitarProgresoDisparo(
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

/* Obtener el efecto asociado de forma segura */

static const EfectoGrafico *obtenerEfectoDisparo(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
)
{
    if (animacion == NULL ||
        efectos == NULL ||
        !animacion->activa)
    {
        return NULL;
    }

    const EfectoGrafico *efecto =
        obtenerEfectoGraficoSeguro(
            efectos,
            animacion->indiceEfecto,
            animacion->generacionEfecto
        );

    if (efecto == NULL ||
        efecto->tipo != EFECTO_DISPARO)
    {
        return NULL;
    }

    if (efecto->x != animacion->destino.x ||
        efecto->y != animacion->destino.y)
    {
        return NULL;
    }

    return efecto;
}

/* Inicializar una animacion */

void inicializarAnimacionDisparo(
    AnimacionDisparo *animacion
)
{
    if (animacion == NULL)
    {
        return;
    }

    animacion->origen =
        (Vector2){0.0f, 0.0f};

    animacion->destino =
        (Vector2){0.0f, 0.0f};

    animacion->color = WHITE;

    animacion->indiceEfecto = -1;
    animacion->generacionEfecto = 0;

    animacion->activa = 0;
}

/* Reiniciar una animacion */

void reiniciarAnimacionDisparo(
    AnimacionDisparo *animacion,
    SistemaEfectosGraficos *efectos
)
{
    if (animacion == NULL)
    {
        return;
    }

    if (obtenerEfectoDisparo(
            animacion,
            efectos
        ) != NULL)
    {
        desactivarEfectoGrafico(
            efectos,
            animacion->indiceEfecto
        );
    }

    inicializarAnimacionDisparo(
        animacion
    );
}

/* Interpolar la posicion del proyectil */

Vector2 interpolarPosicionDisparo(
    Vector2 origen,
    Vector2 destino,
    float progreso
)
{
    if (!posicionDisparoValida(origen) ||
        !posicionDisparoValida(destino))
    {
        return (Vector2){0.0f, 0.0f};
    }

    progreso =
        limitarProgresoDisparo(progreso);

    Vector2 posicion = {
        origen.x * (1.0f - progreso) +
        destino.x * progreso,

        origen.y * (1.0f - progreso) +
        destino.y * progreso
    };

    return posicion;
}

/* Iniciar una animacion */

int iniciarAnimacionDisparo(
    AnimacionDisparo *animacion,
    SistemaEfectosGraficos *efectos,
    Vector2 origen,
    Vector2 destino,
    Color color
)
{
    if (animacion == NULL ||
        efectos == NULL ||
        !posicionDisparoValida(origen) ||
        !posicionDisparoValida(destino))
    {
        return 0;
    }

    if (animacionDisparoActiva(
            animacion,
            efectos
        ))
    {
        return 0;
    }

    inicializarAnimacionDisparo(
        animacion
    );

    int indice =
        crearEfectoGrafico(
            efectos,
            EFECTO_DISPARO,
            destino.x,
            destino.y
        );

    if (indice == -1)
    {
        return 0;
    }

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            efectos,
            indice
        );

    if (efecto == NULL)
    {
        desactivarEfectoGrafico(
            efectos,
            indice
        );

        return 0;
    }

    animacion->origen = origen;
    animacion->destino = destino;

    animacion->color = color;

    animacion->indiceEfecto = indice;

    animacion->generacionEfecto =
        efecto->generacion;

    animacion->activa = 1;

    return 1;
}

/* Comprobar si la animacion esta activa */

int animacionDisparoActiva(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
)
{
    return obtenerEfectoDisparo(
        animacion,
        efectos
    ) != NULL;
}

/* Obtener el progreso de la animacion */

float obtenerProgresoAnimacionDisparo(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
)
{
    const EfectoGrafico *efecto =
        obtenerEfectoDisparo(
            animacion,
            efectos
        );

    if (efecto == NULL)
    {
        return 0.0f;
    }

    return obtenerProgresoEfectoGrafico(
        efecto
    );
}

/* Obtener la posicion actual */

Vector2 obtenerPosicionAnimacionDisparo(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
)
{
    if (animacion == NULL)
    {
        return (Vector2){0.0f, 0.0f};
    }

    if (!animacionDisparoActiva(
            animacion,
            efectos
        ))
    {
        return animacion->destino;
    }

    return interpolarPosicionDisparo(
        animacion->origen,
        animacion->destino,
        obtenerProgresoAnimacionDisparo(
            animacion,
            efectos
        )
    );
}

/* Actualizar el estado de la animacion */

void actualizarAnimacionDisparo(
    AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
)
{
    if (animacion == NULL ||
        !animacion->activa)
    {
        return;
    }

    if (!animacionDisparoActiva(
            animacion,
            efectos
        ))
    {
        animacion->activa = 0;

        animacion->indiceEfecto = -1;

        animacion->generacionEfecto = 0;
    }
}

/* Dibujar la estela del proyectil */

static void dibujarEstelaDisparo(
    const AnimacionDisparo *animacion,
    float progreso
)
{
    for (int i = MAX_ESTELA_DISPARO;
         i >= 1;
         i--)
    {
        float progresoEstela =
            progreso -
            (float)i * SEPARACION_ESTELA;

        if (progresoEstela < 0.0f)
        {
            continue;
        }

        Vector2 posicion =
            interpolarPosicionDisparo(
                animacion->origen,
                animacion->destino,
                progresoEstela
            );

        float intensidad =
            1.0f -
            (float)i /
            (float)(MAX_ESTELA_DISPARO + 1);

        float radio =
            RADIO_PROYECTIL * intensidad;

        DrawCircleV(
            posicion,
            radio,
            Fade(
                animacion->color,
                intensidad * 0.75f
            )
        );
    }
}

/* Dibujar el resplandor */

static void dibujarResplandorDisparo(
    Vector2 posicion,
    Color color
)
{
    DrawCircleV(
        posicion,
        RADIO_RESPLANDOR,
        Fade(color, 0.12f)
    );

    DrawCircleV(
        posicion,
        RADIO_RESPLANDOR * 0.65f,
        Fade(color, 0.25f)
    );
}

/* Dibujar el proyectil */

static void dibujarProyectilDisparo(
    Vector2 posicion,
    Color color
)
{
    DrawCircleV(
        posicion,
        RADIO_PROYECTIL,
        color
    );

    DrawCircleV(
        posicion,
        RADIO_PROYECTIL * 0.50f,
        WHITE
    );
}

/* Dibujar la animacion completa */

void dibujarAnimacionDisparo(
    const AnimacionDisparo *animacion,
    const SistemaEfectosGraficos *efectos
)
{
    if (!animacionDisparoActiva(
            animacion,
            efectos
        ))
    {
        return;
    }

    float progreso =
        obtenerProgresoAnimacionDisparo(
            animacion,
            efectos
        );

    Vector2 posicion =
        obtenerPosicionAnimacionDisparo(
            animacion,
            efectos
        );

    dibujarEstelaDisparo(
        animacion,
        progreso
    );

    dibujarResplandorDisparo(
        posicion,
        animacion->color
    );

    dibujarProyectilDisparo(
        posicion,
        animacion->color
    );
}