#include <stddef.h>
#include <math.h>

#include "effects/radar_grafico.h"

/* Comprobar una posicion */

static int posicionRadarValida(
    Vector2 posicion
)
{
    return isfinite(posicion.x) &&
           isfinite(posicion.y);
}

/* Normalizar un angulo entre 0 y 360 */

float normalizarAnguloRadar(
    float angulo
)
{
    if (!isfinite(angulo))
    {
        return 0.0f;
    }

    angulo = fmodf(
        angulo,
        360.0f
    );

    if (angulo < 0.0f)
    {
        angulo += 360.0f;
    }

    if (angulo >= 360.0f)
    {
        angulo = 0.0f;
    }

    return angulo;
}

/* Inicializar el radar */

void inicializarRadarGrafico(
    RadarGrafico *radar
)
{
    if (radar == NULL)
    {
        return;
    }

    radar->angulo = 0.0f;

    radar->velocidad =
        VELOCIDAD_RADAR_GRAFICO;

    radar->activo = 1;
}

/* Reiniciar el radar */

void reiniciarRadarGrafico(
    RadarGrafico *radar
)
{
    inicializarRadarGrafico(radar);
}

/* Activar el radar */

void activarRadarGrafico(
    RadarGrafico *radar
)
{
    if (radar == NULL)
    {
        return;
    }

    radar->activo = 1;
}

/* Desactivar el radar */

void desactivarRadarGrafico(
    RadarGrafico *radar
)
{
    if (radar == NULL)
    {
        return;
    }

    radar->activo = 0;
}

/* Consultar el estado del radar */

int radarGraficoActivo(
    const RadarGrafico *radar
)
{
    if (radar == NULL)
    {
        return 0;
    }

    return radar->activo != 0;
}

/* Configurar la velocidad angular */

int configurarVelocidadRadarGrafico(
    RadarGrafico *radar,
    float velocidad
)
{
    if (radar == NULL)
    {
        return 0;
    }

    if (!isfinite(velocidad) ||
        velocidad <= 0.0f)
    {
        return 0;
    }

    float periodo =
        360.0f / velocidad;

    if (!isfinite(periodo) ||
        periodo <= 0.0f)
    {
        return 0;
    }

    radar->velocidad = velocidad;

    return 1;
}

/* Obtener la duracion de una vuelta */

float obtenerPeriodoRadarGrafico(
    const RadarGrafico *radar
)
{
    if (radar == NULL ||
        !isfinite(radar->velocidad) ||
        radar->velocidad <= 0.0f)
    {
        return 0.0f;
    }

    float periodo =
        360.0f / radar->velocidad;

    if (!isfinite(periodo) ||
        periodo <= 0.0f)
    {
        return 0.0f;
    }

    return periodo;
}

/* Calcular la opacidad de la estela */

float calcularOpacidadEstelaRadar(
    float progreso
)
{
    if (!isfinite(progreso))
    {
        return 0.0f;
    }

    if (progreso < 0.0f)
    {
        progreso = 0.0f;
    }

    if (progreso > 1.0f)
    {
        progreso = 1.0f;
    }

    float intensidad =
        1.0f - progreso;

    return intensidad * intensidad;
}

/* Convertir coordenadas polares */

Vector2 calcularPuntoRadarGrafico(
    Vector2 centro,
    float radio,
    float angulo
)
{
    if (!posicionRadarValida(centro))
    {
        return (Vector2){0.0f, 0.0f};
    }

    if (!isfinite(radio) ||
        radio < 0.0f ||
        !isfinite(angulo))
    {
        return centro;
    }

    const float gradosARadianes =
        0.01745329252f;

    float radianes =
        (normalizarAnguloRadar(angulo) -
         90.0f) *
        gradosARadianes;

    Vector2 punto = {
        centro.x + cosf(radianes) * radio,
        centro.y + sinf(radianes) * radio
    };

    if (!posicionRadarValida(punto))
    {
        return centro;
    }

    return punto;
}

/* Actualizar el angulo del radar */

void actualizarRadarGrafico(
    RadarGrafico *radar,
    float deltaTiempo
)
{
    if (!radarGraficoActivo(radar))
    {
        return;
    }

    if (!isfinite(deltaTiempo) ||
        deltaTiempo <= 0.0f)
    {
        return;
    }

    float periodo =
        obtenerPeriodoRadarGrafico(
            radar
        );

    if (periodo <= 0.0f)
    {
        return;
    }

    /*
     * Eliminar las vueltas completas
     * antes de calcular el desplazamiento.
     */

    float tiempoReducido =
        fmodf(deltaTiempo, periodo);

    float desplazamiento =
        tiempoReducido *
        radar->velocidad;

    radar->angulo =
        normalizarAnguloRadar(
            normalizarAnguloRadar(
                radar->angulo
            ) +
            desplazamiento
        );
}

/* Dibujar el fondo circular */

static void dibujarFondoRadar(
    Vector2 centro,
    float radio
)
{
    DrawCircleV(
        centro,
        radio,
        COLOR_FONDO_RADAR
    );
}

/* Dibujar los circulos concentricos */

static void dibujarCirculosRadar(
    Vector2 centro,
    float radio
)
{
    for (int i = 1;
         i <= NUM_CIRCULOS_RADAR;
         i++)
    {
        float radioCirculo =
            radio *
            (float)i /
            (float)NUM_CIRCULOS_RADAR;

        DrawCircleLinesV(
            centro,
            radioCirculo,
            Fade(
                COLOR_PRINCIPAL_RADAR,
                0.30f
            )
        );
    }
}

/* Dibujar las lineas radiales */

static void dibujarLineasRadar(
    Vector2 centro,
    float radio
)
{
    for (int i = 0; i < 12; i++)
    {
        float angulo =
            (float)i * 30.0f;

        Vector2 extremo =
            calcularPuntoRadarGrafico(
                centro,
                radio,
                angulo
            );

        DrawLineV(
            centro,
            extremo,
            COLOR_REJILLA_RADAR
        );
    }
}

/* Dibujar las marcas angulares */

static void dibujarMarcasRadar(
    Vector2 centro,
    float radio
)
{
    for (int i = 0;
         i < NUM_MARCAS_RADAR;
         i++)
    {
        float angulo =
            (float)i *
            360.0f /
            (float)NUM_MARCAS_RADAR;

        float radioInterior =
            radio * 0.96f;

        float radioExterior =
            radio * 1.04f;

        if (i % 3 == 0)
        {
            radioExterior =
                radio * 1.08f;
        }

        Vector2 inicio =
            calcularPuntoRadarGrafico(
                centro,
                radioInterior,
                angulo
            );

        Vector2 fin =
            calcularPuntoRadarGrafico(
                centro,
                radioExterior,
                angulo
            );

        DrawLineV(
            inicio,
            fin,
            Fade(
                COLOR_PRINCIPAL_RADAR,
                0.60f
            )
        );
    }
}

/* Dibujar la estela luminosa */

static void dibujarEstelaRadar(
    const RadarGrafico *radar,
    Vector2 centro,
    float radio
)
{
    float anchoSegmento =
        ANGULO_ESTELA_RADAR /
        (float)NUM_SEGMENTOS_ESTELA_RADAR;

    for (int i = 0;
         i < NUM_SEGMENTOS_ESTELA_RADAR;
         i++)
    {
        float progreso =
            (float)i /
            (float)NUM_SEGMENTOS_ESTELA_RADAR;

        float anguloFinal =
            radar->angulo -
            (float)i * anchoSegmento;

        float anguloInicial =
            anguloFinal - anchoSegmento;

        Vector2 puntoInicial =
            calcularPuntoRadarGrafico(
                centro,
                radio,
                anguloInicial
            );

        Vector2 puntoFinal =
            calcularPuntoRadarGrafico(
                centro,
                radio,
                anguloFinal
            );

        float opacidad =
            calcularOpacidadEstelaRadar(
                progreso
            );

        DrawTriangle(
            centro,
            puntoFinal,
            puntoInicial,
            Fade(
                COLOR_PRINCIPAL_RADAR,
                opacidad * 0.55f
            )
        );
    }
}

/* Dibujar la linea de barrido */

static void dibujarBarridoRadar(
    const RadarGrafico *radar,
    Vector2 centro,
    float radio
)
{
    Vector2 extremo =
        calcularPuntoRadarGrafico(
            centro,
            radio,
            radar->angulo
        );

    DrawLineEx(
        centro,
        extremo,
        5.0f,
        Fade(
            COLOR_PRINCIPAL_RADAR,
            0.12f
        )
    );

    DrawLineEx(
        centro,
        extremo,
        2.0f,
        COLOR_PRINCIPAL_RADAR
    );
}

/* Dibujar el centro del radar */

static void dibujarCentroRadar(
    Vector2 centro,
    float radio
)
{
    DrawCircleV(
        centro,
        radio * 0.04f,
        COLOR_PRINCIPAL_RADAR
    );
}

/* Dibujar el radar completo */

void dibujarRadarGrafico(
    const RadarGrafico *radar,
    Vector2 centro,
    float radio
)
{
    if (!radarGraficoActivo(radar))
    {
        return;
    }

    if (!posicionRadarValida(centro) ||
        !isfinite(radio) ||
        radio <= 0.0f)
    {
        return;
    }

    if (!isfinite(radar->angulo))
    {
        return;
    }

    dibujarFondoRadar(
        centro,
        radio
    );

    dibujarCirculosRadar(
        centro,
        radio
    );

    dibujarLineasRadar(
        centro,
        radio
    );

    dibujarEstelaRadar(
        radar,
        centro,
        radio
    );

    dibujarBarridoRadar(
        radar,
        centro,
        radio
    );

    dibujarMarcasRadar(
        centro,
        radio
    );

    dibujarCentroRadar(
        centro,
        radio
    );
}