#include <stddef.h>
#include <math.h>

#include "effects/transiciones_graficas.h"

/* Comprobar el tipo de transicion */

static int tipoTransicionValido(
    TipoTransicionGrafica tipo
)
{
    return tipo >= TRANSICION_JUGADOR_1 &&
           tipo <= TRANSICION_TURNO_IA;
}

/* Comprobar el estado de una transicion */

static int estadoTransicionValido(
    const TransicionGrafica *transicion
)
{
    if (transicion == NULL ||
        !transicion->activa)
    {
        return 0;
    }

    if (!tipoTransicionValido(
            transicion->tipo
        ))
    {
        return 0;
    }

    if (!isfinite(transicion->duracion) ||
        transicion->duracion <= 0.0f ||
        !isfinite(transicion->tiempo) ||
        transicion->tiempo < 0.0f ||
        transicion->tiempo >= transicion->duracion)
    {
        return 0;
    }

    return 1;
}

/* Comprobar una zona de dibujo */

static int zonaTransicionValida(
    Rectangle zona
)
{
    return isfinite(zona.x) &&
           isfinite(zona.y) &&
           isfinite(zona.width) &&
           isfinite(zona.height) &&
           zona.width > 0.0f &&
           zona.height > 0.0f;
}

/* Inicializar una transicion */

void inicializarTransicionGrafica(
    TransicionGrafica *transicion
)
{
    if (transicion == NULL)
    {
        return;
    }

    transicion->tipo = TRANSICION_NINGUNA;

    transicion->tiempo = 0.0f;

    transicion->duracion =
        DURACION_TRANSICION_GRAFICA;

    transicion->activa = 0;
}

/* Reiniciar una transicion */

void reiniciarTransicionGrafica(
    TransicionGrafica *transicion
)
{
    inicializarTransicionGrafica(
        transicion
    );
}

/* Iniciar una nueva transicion */

int iniciarTransicionGrafica(
    TransicionGrafica *transicion,
    TipoTransicionGrafica tipo
)
{
    if (transicion == NULL ||
        !tipoTransicionValido(tipo))
    {
        return 0;
    }

    /*
     * Evitar reiniciar una transicion
     * identica que ya esta activa.
     */

    if (estadoTransicionValido(transicion) &&
        transicion->tipo == tipo)
    {
        return 0;
    }

    inicializarTransicionGrafica(
        transicion
    );

    transicion->tipo = tipo;
    transicion->activa = 1;

    return 1;
}

/* Consultar si una transicion esta activa */

int transicionGraficaActiva(
    const TransicionGrafica *transicion
)
{
    return estadoTransicionValido(
        transicion
    );
}

/* Obtener el progreso normalizado */

float obtenerProgresoTransicionGrafica(
    const TransicionGrafica *transicion
)
{
    if (!estadoTransicionValido(transicion))
    {
        return 0.0f;
    }

    return transicion->tiempo /
           transicion->duracion;
}

/* Calcular la opacidad segun el progreso */

float calcularOpacidadTransicionGrafica(
    float progreso
)
{
    if (!isfinite(progreso) ||
        progreso <= 0.0f ||
        progreso >= 1.0f)
    {
        return 0.0f;
    }

    /* Fase de entrada */

    if (progreso <
        PROPORCION_ENTRADA_TRANSICION)
    {
        return progreso /
               PROPORCION_ENTRADA_TRANSICION;
    }

    /* Fase de salida */

    if (progreso >
        1.0f - PROPORCION_SALIDA_TRANSICION)
    {
        return (1.0f - progreso) /
               PROPORCION_SALIDA_TRANSICION;
    }

    /* Fase de permanencia */

    return 1.0f;
}

/* Obtener la opacidad actual */

float obtenerOpacidadTransicionGrafica(
    const TransicionGrafica *transicion
)
{
    if (!estadoTransicionValido(transicion))
    {
        return 0.0f;
    }

    float progreso =
        obtenerProgresoTransicionGrafica(
            transicion
        );

    return calcularOpacidadTransicionGrafica(
        progreso
    );
}

/* Obtener la fase actual */

FaseTransicionGrafica obtenerFaseTransicionGrafica(
    const TransicionGrafica *transicion
)
{
    if (!estadoTransicionValido(transicion))
    {
        return FASE_TRANSICION_INACTIVA;
    }

    float progreso =
        obtenerProgresoTransicionGrafica(
            transicion
        );

    if (progreso <
        PROPORCION_ENTRADA_TRANSICION)
    {
        return FASE_TRANSICION_ENTRADA;
    }

    if (progreso >
        1.0f - PROPORCION_SALIDA_TRANSICION)
    {
        return FASE_TRANSICION_SALIDA;
    }

    return FASE_TRANSICION_PERMANENCIA;
}

/* Obtener el titulo de la transicion */

const char *obtenerTextoTransicionGrafica(
    TipoTransicionGrafica tipo
)
{
    switch (tipo)
    {
        case TRANSICION_JUGADOR_1:
            return "TURNO DEL JUGADOR 1";

        case TRANSICION_JUGADOR_2:
            return "TURNO DEL JUGADOR 2";

        case TRANSICION_TURNO_IA:
            return "TURNO DE LA IA";

        default:
            return "";
    }
}

/* Obtener la descripcion */

const char *obtenerDescripcionTransicionGrafica(
    TipoTransicionGrafica tipo
)
{
    switch (tipo)
    {
        case TRANSICION_JUGADOR_1:
        case TRANSICION_JUGADOR_2:
            return "PREPARA TU ATAQUE";

        case TRANSICION_TURNO_IA:
            return "CALCULANDO OBJETIVO";

        default:
            return "";
    }
}

/* Obtener el color de la transicion */

Color obtenerColorTransicionGrafica(
    TipoTransicionGrafica tipo
)
{
    switch (tipo)
    {
        case TRANSICION_JUGADOR_1:
        case TRANSICION_JUGADOR_2:
            return COLOR_TRANSICION_HUMANO;

        case TRANSICION_TURNO_IA:
            return COLOR_TRANSICION_IA;

        default:
            return BLANK;
    }
}

/* Actualizar el temporizador */

void actualizarTransicionGrafica(
    TransicionGrafica *transicion,
    float deltaTiempo
)
{
    if (transicion == NULL ||
        !transicion->activa)
    {
        return;
    }

    if (!estadoTransicionValido(transicion))
    {
        reiniciarTransicionGrafica(
            transicion
        );

        return;
    }

    if (!isfinite(deltaTiempo) ||
        deltaTiempo <= 0.0f)
    {
        return;
    }

    float tiempoRestante =
        transicion->duracion -
        transicion->tiempo;

    if (deltaTiempo >= tiempoRestante)
    {
        reiniciarTransicionGrafica(
            transicion
        );

        return;
    }

    transicion->tiempo += deltaTiempo;

    if (!estadoTransicionValido(transicion))
    {
        reiniciarTransicionGrafica(
            transicion
        );
    }
}

/* Dibujar texto centrado */

static void dibujarTextoTransicionCentrado(
    const char *texto,
    float centroX,
    float posicionY,
    int tamTexto,
    Color color
)
{
    int anchoTexto =
        MeasureText(
            texto,
            tamTexto
        );

    DrawText(
        texto,
        (int)(centroX -
              (float)anchoTexto / 2.0f),
        (int)posicionY,
        tamTexto,
        color
    );
}

/* Calcular las dimensiones del panel */

static Rectangle calcularPanelTransicion(
    Rectangle zona,
    float opacidad
)
{
    float ancho =
        ANCHO_PANEL_TRANSICION;

    float alto =
        ALTO_PANEL_TRANSICION;

    if (ancho > zona.width * 0.90f)
    {
        ancho = zona.width * 0.90f;
    }

    if (alto > zona.height * 0.90f)
    {
        alto = zona.height * 0.90f;
    }

    /*
     * Pequeño efecto de desplazamiento
     * vertical durante la entrada y salida.
     */

    float desplazamiento =
        12.0f * (1.0f - opacidad);

    Rectangle panel = {
        zona.x + (zona.width - ancho) / 2.0f,
        zona.y + (zona.height - alto) / 2.0f
               - desplazamiento,
        ancho,
        alto
    };

    return panel;
}

/* Dibujar el fondo del panel */

static void dibujarFondoTransicion(
    Rectangle panel,
    Color color,
    float opacidad
)
{
    DrawRectangleRec(
        panel,
        Fade(
            COLOR_FONDO_TRANSICION,
            opacidad * 0.96f
        )
    );

    DrawRectangleRec(
        panel,
        Fade(
            color,
            opacidad * 0.08f
        )
    );

    DrawRectangleLinesEx(
        panel,
        1.5f,
        Fade(
            color,
            opacidad
        )
    );
}

/* Dibujar la barra de tiempo restante */

static void dibujarBarraTransicion(
    Rectangle panel,
    float progreso,
    float opacidad,
    Color color
)
{
    Rectangle barra = {
        panel.x,
        panel.y + panel.height - 3.0f,
        panel.width * (1.0f - progreso),
        3.0f
    };

    DrawRectangleRec(
        barra,
        Fade(
            color,
            opacidad
        )
    );
}

/* Dibujar una transicion completa */

void dibujarTransicionGrafica(
    const TransicionGrafica *transicion,
    Rectangle zona
)
{
    if (!estadoTransicionValido(transicion) ||
        !zonaTransicionValida(zona))
    {
        return;
    }

    /*
     * Evitar dibujar texto en zonas
     * demasiado pequeñas.
     */

    if (zona.width < 400.0f ||
        zona.height < 120.0f)
    {
        return;
    }

    float progreso =
        obtenerProgresoTransicionGrafica(
            transicion
        );

    float opacidad =
        obtenerOpacidadTransicionGrafica(
            transicion
        );

    if (opacidad <= 0.0f)
    {
        return;
    }

    Color color =
        obtenerColorTransicionGrafica(
            transicion->tipo
        );

    Rectangle panel =
        calcularPanelTransicion(
            zona,
            opacidad
        );

    dibujarFondoTransicion(
        panel,
        color,
        opacidad
    );

    float centroX =
        panel.x + panel.width / 2.0f;

    const char *titulo =
        obtenerTextoTransicionGrafica(
            transicion->tipo
        );

    const char *descripcion =
        obtenerDescripcionTransicionGrafica(
            transicion->tipo
        );

    int tamTitulo = 26;

    while (tamTitulo > 12 &&
           (float)MeasureText(titulo, tamTitulo) >
               panel.width - 20.0f)
    {
        tamTitulo--;
    }

    dibujarTextoTransicionCentrado(
        titulo,
        centroX,
        panel.y + 12.0f,
        tamTitulo,
        Fade(color, opacidad)
    );

    dibujarTextoTransicionCentrado(
        descripcion,
        centroX,
        panel.y + 48.0f,
        14,
        Fade(
            COLOR_TEXTO_TRANSICION,
            opacidad
        )
    );

    dibujarBarraTransicion(
        panel,
        progreso,
        opacidad,
        color
    );
}