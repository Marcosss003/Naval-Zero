
#include <stddef.h>
#include <math.h>

#include "effects/control_animaciones.h"

/* Validaciones internas */

static int posicionAnimacionValida(
    Vector2 posicion
)
{
    return isfinite(posicion.x) &&
           isfinite(posicion.y);
}

static int resultadoAnimacionValido(
    ResultadoAnimacionDisparo resultado
)
{
    return resultado >= ANIMACION_RESULTADO_AGUA &&
           resultado <= ANIMACION_RESULTADO_HUNDIMIENTO;
}

static int zonaAnimacionValida(
    const ZonaHundimientoGrafico *zona
)
{
    if (zona == NULL)
    {
        return 0;
    }

    if (zona->longitud < 2 ||
        zona->longitud > MAX_CASILLAS_HUNDIMIENTO)
    {
        return 0;
    }

    for (int i = 0; i < zona->longitud; i++)
    {
        if (!posicionAnimacionValida(zona->centros[i]))
        {
            return 0;
        }
    }

    return 1;
}

/* Limpiar el evento visual pendiente */

static void limpiarEventoAnimacion(
    EventoAnimacionDisparo *evento
)
{
    if (evento == NULL)
    {
        return;
    }

    *evento = (EventoAnimacionDisparo){0};

    evento->resultado = ANIMACION_RESULTADO_NINGUNO;
}

/* Inicializar todos los sistemas visuales */

void inicializarControlAnimaciones(
    ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return;
    }

    inicializarEfectosGraficos(
        &control->efectos
    );

    inicializarParticulasGraficas(
        &control->particulas
    );

    inicializarAnimacionDisparo(
        &control->disparo
    );

    inicializarRadarGrafico(
        &control->radar
    );

    inicializarTransicionGrafica(
        &control->transicion
    );

    limpiarEventoAnimacion(
        &control->eventoPendiente
    );
}

/* Reiniciar todos los sistemas visuales */

void reiniciarControlAnimaciones(
    ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return;
    }

    reiniciarAnimacionDisparo(
        &control->disparo,
        &control->efectos
    );

    reiniciarEfectosGraficos(
        &control->efectos
    );

    reiniciarParticulasGraficas(
        &control->particulas
    );

    reiniciarRadarGrafico(
        &control->radar
    );

    reiniciarTransicionGrafica(
        &control->transicion
    );

    limpiarEventoAnimacion(
        &control->eventoPendiente
    );
}

/* Reproducir el resultado visual del disparo */

static void reproducirEventoAnimacion(
    ControlAnimaciones *control
)
{
    if (control == NULL ||
        !control->eventoPendiente.pendiente)
    {
        return;
    }

    EventoAnimacionDisparo evento =
        control->eventoPendiente;

    limpiarEventoAnimacion(
        &control->eventoPendiente
    );

    switch (evento.resultado)
    {
        case ANIMACION_RESULTADO_AGUA:

            crearEfectoAgua(
                &control->efectos,
                evento.destino
            );

            break;

        case ANIMACION_RESULTADO_IMPACTO:

            crearEfectoImpacto(
                &control->efectos,
                &control->particulas,
                evento.destino
            );

            break;

        case ANIMACION_RESULTADO_HUNDIMIENTO:

            if (crearEfectoHundimiento(
                    &control->efectos,
                    &control->particulas,
                    &evento.zonaHundimiento
                ) == 0)
            {
                /*
                 * Si no hay espacio suficiente
                 * para el hundimiento completo,
                 * intentar un impacto individual.
                 */

                crearEfectoImpacto(
                    &control->efectos,
                    &control->particulas,
                    evento.destino
                );
            }

            break;

        default:
            break;
    }
}

/* Iniciar un disparo con resultado pendiente */

int iniciarDisparoAnimado(
    ControlAnimaciones *control,
    Vector2 origen,
    Vector2 destino,
    Color color,
    ResultadoAnimacionDisparo resultado,
    const ZonaHundimientoGrafico *zona
)
{
    if (control == NULL)
    {
        return 0;
    }

    if (!posicionAnimacionValida(origen) ||
        !posicionAnimacionValida(destino) ||
        !resultadoAnimacionValido(resultado))
    {
        return 0;
    }

    if (control->eventoPendiente.pendiente ||
        disparoAnimadoActivo(control))
    {
        return 0;
    }

    if (resultado == ANIMACION_RESULTADO_HUNDIMIENTO &&
        !zonaAnimacionValida(zona))
    {
        return 0;
    }

    EventoAnimacionDisparo evento = {0};

    evento.resultado = resultado;

    evento.destino = destino;

    evento.pendiente = 1;

    if (resultado == ANIMACION_RESULTADO_HUNDIMIENTO)
    {
        evento.zonaHundimiento = *zona;
    }

    if (!iniciarAnimacionDisparo(
            &control->disparo,
            &control->efectos,
            origen,
            destino,
            color
        ))
    {
        return 0;
    }

    control->eventoPendiente = evento;

    return 1;
}

/* Iniciar una transicion de turno */

int iniciarTransicionAnimada(
    ControlAnimaciones *control,
    TipoTransicionGrafica tipo
)
{
    if (control == NULL)
    {
        return 0;
    }

    return iniciarTransicionGrafica(
        &control->transicion,
        tipo
    );
}

/* Activar y desactivar el radar */

void activarRadarAnimado(
    ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return;
    }

    activarRadarGrafico(
        &control->radar
    );
}

void desactivarRadarAnimado(
    ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return;
    }

    desactivarRadarGrafico(
        &control->radar
    );
}

/* Consultar si hay un proyectil activo */

int disparoAnimadoActivo(
    const ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return 0;
    }

    return animacionDisparoActiva(
        &control->disparo,
        &control->efectos
    );
}

/* Consultar las animaciones del combate */

int existenAnimacionesCombateActivas(
    const ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return 0;
    }

    return control->eventoPendiente.pendiente ||
           disparoAnimadoActivo(control) ||
           existenEfectosGraficosActivos(
               &control->efectos
           ) ||
           contarParticulasGraficasActivas(
               &control->particulas
           ) > 0;
}

/* Consultar las transiciones */

int transicionAnimadaActiva(
    const ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return 0;
    }

    return transicionGraficaActiva(
        &control->transicion
    );
}

/* Contadores de efectos y particulas */

int contarEfectosAnimados(
    const ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return 0;
    }

    return contarEfectosGraficosActivos(
        &control->efectos
    );
}

int contarParticulasAnimadas(
    const ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return 0;
    }

    return contarParticulasGraficasActivas(
        &control->particulas
    );
}

/* Actualizar efectos y particulas */

static void avanzarEfectosAnimados(
    ControlAnimaciones *control,
    float deltaTiempo
)
{
    if (deltaTiempo <= 0.0f)
    {
        return;
    }

    actualizarEfectosGraficos(
        &control->efectos,
        deltaTiempo
    );

    actualizarParticulasGraficas(
        &control->particulas,
        deltaTiempo
    );

    actualizarAnimacionDisparo(
        &control->disparo,
        &control->efectos
    );
}

/* Actualizar el controlador central */

void actualizarControlAnimaciones(
    ControlAnimaciones *control,
    float deltaTiempo
)
{
    if (control == NULL ||
        !isfinite(deltaTiempo) ||
        deltaTiempo <= 0.0f)
    {
        return;
    }

    actualizarRadarGrafico(
        &control->radar,
        deltaTiempo
    );

    actualizarTransicionGrafica(
        &control->transicion,
        deltaTiempo
    );

    if (control->eventoPendiente.pendiente)
    {
        const EfectoGrafico *efecto =
            obtenerEfectoGraficoSeguro(
                &control->efectos,
                control->disparo.indiceEfecto,
                control->disparo.generacionEfecto
            );

        if (efecto == NULL ||
            !disparoAnimadoActivo(control))
        {
            /*
             * El proyectil ya no existe.
             * Descartar el evento pendiente
             * para evitar efectos incorrectos.
             */

            limpiarEventoAnimacion(
                &control->eventoPendiente
            );

            actualizarAnimacionDisparo(
                &control->disparo,
                &control->efectos
            );

            avanzarEfectosAnimados(
                control,
                deltaTiempo
            );

            return;
        }

        float tiempoRestante =
            efecto->duracion - efecto->tiempo;

        if (deltaTiempo >= tiempoRestante)
        {
            avanzarEfectosAnimados(
                control,
                tiempoRestante
            );

            reproducirEventoAnimacion(
                control
            );

            float tiempoSobrante =
                deltaTiempo - tiempoRestante;

            avanzarEfectosAnimados(
                control,
                tiempoSobrante
            );

            return;
        }
    }

    avanzarEfectosAnimados(
        control,
        deltaTiempo
    );
}

/* Dibujar los efectos del combate */

void dibujarAnimacionesCombate(
    const ControlAnimaciones *control
)
{
    if (control == NULL)
    {
        return;
    }

    dibujarEfectosAgua(
        &control->efectos
    );

    dibujarEfectosImpacto(
        &control->efectos
    );

    dibujarEfectosHundimiento(
        &control->efectos
    );

    dibujarParticulasGraficas(
        &control->particulas
    );

    dibujarAnimacionDisparo(
        &control->disparo,
        &control->efectos
    );
}

/* Dibujar el radar */

void dibujarRadarAnimado(
    const ControlAnimaciones *control,
    Vector2 centro,
    float radio
)
{
    if (control == NULL)
    {
        return;
    }

    dibujarRadarGrafico(
        &control->radar,
        centro,
        radio
    );
}

/* Dibujar las transiciones */

void dibujarTransicionAnimada(
    const ControlAnimaciones *control,
    Rectangle zona
)
{
    if (control == NULL)
    {
        return;
    }

    dibujarTransicionGrafica(
        &control->transicion,
        zona
    );
}
