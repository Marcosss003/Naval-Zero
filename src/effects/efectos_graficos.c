#include <stddef.h>
#include <math.h>

#include "effects/efectos_graficos.h"

/* Comprobar el tipo de efecto */

static int tipoEfectoValido(
    TipoEfectoGrafico tipo
)
{
    return tipo >= EFECTO_DISPARO &&
           tipo <= EFECTO_HUNDIMIENTO;
}

/* Comprobar un indice */

static int indiceEfectoValido(
    int indice
)
{
    return indice >= 0 &&
           indice < MAX_EFECTOS_GRAFICOS;
}

/* Limpiar un efecto */

static void limpiarEfectoGrafico(
    EfectoGrafico *efecto
)
{
    if (efecto == NULL)
    {
        return;
    }

    *efecto = (EfectoGrafico){0};
}

/* Buscar una posicion disponible */

static int buscarEfectoDisponible(
    const SistemaEfectosGraficos *sistema
)
{
    if (sistema == NULL)
    {
        return -1;
    }

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        if (!sistema->efectos[i].activo)
        {
            return i;
        }
    }

    return -1;
}

/* Validar el estado de un efecto */

static int estadoEfectoValido(
    const EfectoGrafico *efecto
)
{
    if (efecto == NULL ||
        !efecto->activo ||
        !tipoEfectoValido(efecto->tipo))
    {
        return 0;
    }

    return isfinite(efecto->x) &&
           isfinite(efecto->y) &&
           isfinite(efecto->tiempo) &&
           isfinite(efecto->duracion) &&
           isfinite(efecto->retraso) &&
           efecto->duracion > 0.0f &&
           efecto->tiempo >= 0.0f &&
           efecto->tiempo < efecto->duracion &&
           efecto->retraso >= 0.0f &&
           efecto->retraso < efecto->duracion &&
           efecto->generacion != 0;
}

/* Limitar un progreso entre cero y uno */

static float limitarProgresoEfecto(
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

/* Inicializar el gestor */

void inicializarEfectosGraficos(
    SistemaEfectosGraficos *sistema
)
{
    if (sistema == NULL)
    {
        return;
    }

    sistema->ultimaGeneracion = 0;

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        limpiarEfectoGrafico(
            &sistema->efectos[i]
        );
    }
}

/* Reiniciar sin reutilizar generaciones */

void reiniciarEfectosGraficos(
    SistemaEfectosGraficos *sistema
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
        limpiarEfectoGrafico(
            &sistema->efectos[i]
        );
    }
}

/* Obtener la duracion predeterminada */

float obtenerDuracionEfectoGrafico(
    TipoEfectoGrafico tipo
)
{
    switch (tipo)
    {
        case EFECTO_DISPARO:
            return DURACION_EFECTO_DISPARO;

        case EFECTO_AGUA:
            return DURACION_EFECTO_AGUA;

        case EFECTO_IMPACTO:
            return DURACION_EFECTO_IMPACTO;

        case EFECTO_HUNDIMIENTO:
            return DURACION_EFECTO_HUNDIMIENTO;

        default:
            return 0.0f;
    }
}

/* Obtener el progreso total */

float obtenerProgresoEfectoGrafico(
    const EfectoGrafico *efecto
)
{
    if (!estadoEfectoValido(efecto))
    {
        return 0.0f;
    }

    return limitarProgresoEfecto(
        efecto->tiempo / efecto->duracion
    );
}

/* Comprobar si un efecto es visible */

int efectoGraficoVisible(
    const EfectoGrafico *efecto
)
{
    if (!estadoEfectoValido(efecto))
    {
        return 0;
    }

    return efecto->tiempo >= efecto->retraso;
}

/* Obtener el progreso de la fase visible */

float obtenerProgresoVisibleEfectoGrafico(
    const EfectoGrafico *efecto
)
{
    if (!efectoGraficoVisible(efecto))
    {
        return 0.0f;
    }

    float tiempoVisible =
        efecto->tiempo - efecto->retraso;

    float duracionVisible =
        efecto->duracion - efecto->retraso;

    return limitarProgresoEfecto(
        tiempoVisible / duracionVisible
    );
}

/* Contar los efectos activos */

int contarEfectosGraficosActivos(
    const SistemaEfectosGraficos *sistema
)
{
    if (sistema == NULL)
    {
        return 0;
    }

    int cantidad = 0;

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        if (sistema->efectos[i].activo)
        {
            cantidad++;
        }
    }

    return cantidad;
}

/* Comprobar si existen efectos activos */

int existenEfectosGraficosActivos(
    const SistemaEfectosGraficos *sistema
)
{
    return contarEfectosGraficosActivos(
        sistema
    ) > 0;
}

/* Crear un efecto predeterminado */

int crearEfectoGrafico(
    SistemaEfectosGraficos *sistema,
    TipoEfectoGrafico tipo,
    float x,
    float y
)
{
    return crearEfectoGraficoConRetraso(
        sistema,
        tipo,
        x,
        y,
        obtenerDuracionEfectoGrafico(tipo),
        0.0f
    );
}

/* Crear un efecto personalizado */

int crearEfectoGraficoPersonalizado(
    SistemaEfectosGraficos *sistema,
    TipoEfectoGrafico tipo,
    float x,
    float y,
    float duracion
)
{
    return crearEfectoGraficoConRetraso(
        sistema,
        tipo,
        x,
        y,
        duracion,
        0.0f
    );
}

/* Crear un efecto con retraso inicial */

int crearEfectoGraficoConRetraso(
    SistemaEfectosGraficos *sistema,
    TipoEfectoGrafico tipo,
    float x,
    float y,
    float duracion,
    float retraso
)
{
    if (sistema == NULL ||
        !tipoEfectoValido(tipo))
    {
        return -1;
    }

    if (!isfinite(x) ||
        !isfinite(y) ||
        !isfinite(duracion) ||
        !isfinite(retraso) ||
        duracion <= 0.0f ||
        retraso < 0.0f ||
        retraso >= duracion)
    {
        return -1;
    }

    int indice =
        buscarEfectoDisponible(sistema);

    if (indice == -1)
    {
        return -1;
    }

    /*
     * Evitar el desbordamiento y la
     * reutilizacion de identificadores.
     */

    if (sistema->ultimaGeneracion == UINT64_MAX)
    {
        return -1;
    }

    sistema->ultimaGeneracion++;

    EfectoGrafico *efecto =
        &sistema->efectos[indice];

    limpiarEfectoGrafico(efecto);

    efecto->tipo = tipo;

    efecto->x = x;
    efecto->y = y;

    efecto->tiempo = 0.0f;
    efecto->duracion = duracion;
    efecto->retraso = retraso;

    efecto->generacion =
        sistema->ultimaGeneracion;

    efecto->activo = 1;

    return indice;
}

/* Actualizar todos los efectos */

void actualizarEfectosGraficos(
    SistemaEfectosGraficos *sistema,
    float deltaTiempo
)
{
    if (sistema == NULL ||
        !isfinite(deltaTiempo) ||
        deltaTiempo <= 0.0f)
    {
        return;
    }

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        EfectoGrafico *efecto =
            &sistema->efectos[i];

        if (!efecto->activo)
        {
            continue;
        }

        if (!estadoEfectoValido(efecto))
        {
            limpiarEfectoGrafico(efecto);
            continue;
        }

        float tiempoRestante =
            efecto->duracion -
            efecto->tiempo;

        if (deltaTiempo >= tiempoRestante)
        {
            limpiarEfectoGrafico(efecto);
            continue;
        }

        efecto->tiempo += deltaTiempo;

        if (!estadoEfectoValido(efecto))
        {
            limpiarEfectoGrafico(efecto);
        }
    }
}

/* Desactivar un efecto */

int desactivarEfectoGrafico(
    SistemaEfectosGraficos *sistema,
    int indice
)
{
    if (sistema == NULL ||
        !indiceEfectoValido(indice))
    {
        return 0;
    }

    if (!sistema->efectos[indice].activo)
    {
        return 0;
    }

    limpiarEfectoGrafico(
        &sistema->efectos[indice]
    );

    return 1;
}

/* Obtener un efecto mediante su indice */

const EfectoGrafico *obtenerEfectoGrafico(
    const SistemaEfectosGraficos *sistema,
    int indice
)
{
    if (sistema == NULL ||
        !indiceEfectoValido(indice))
    {
        return NULL;
    }

    const EfectoGrafico *efecto =
        &sistema->efectos[indice];

    if (!estadoEfectoValido(efecto))
    {
        return NULL;
    }

    return efecto;
}

/* Obtener un efecto mediante indice y generacion */

const EfectoGrafico *obtenerEfectoGraficoSeguro(
    const SistemaEfectosGraficos *sistema,
    int indice,
    uint64_t generacion
)
{
    if (generacion == 0)
    {
        return NULL;
    }

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            sistema,
            indice
        );

    if (efecto == NULL ||
        efecto->generacion != generacion)
    {
        return NULL;
    }

    return efecto;
}