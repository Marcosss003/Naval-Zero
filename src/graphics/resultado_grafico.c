#include <stddef.h>

#include "graphics/resultado_grafico.h"
#include "ui/ui.h"

/* Comprobar si existe un resultado visible */

int resultadoGraficoVisible(
    const ControlCombateGrafico *control
)
{
    if (control == NULL)
    {
        return 0;
    }

    if (
        control->estado !=
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO ||
        !control->hayResultado
    )
    {
        return 0;
    }

    if (
        control->jugadorVisible < 0 ||
        control->jugadorVisible >= NUM_JUGADORES ||
        control->ultimoAtacante < 0 ||
        control->ultimoAtacante >= NUM_JUGADORES
    )
    {
        return 0;
    }

    if (!coordenadasValidas(
        control->ultimaFila,
        control->ultimaColumna
    ))
    {
        return 0;
    }

    switch (control->ultimoResultado)
    {
        case RESULTADO_AGUA:
        case RESULTADO_IMPACTO:
        case RESULTADO_HUNDIMIENTO:

            return 1;

        default:

            return 0;
    }
}

/* Determinar el tablero que recibio el disparo */

DestinoResultadoGrafico obtenerDestinoResultadoGrafico(
    const ControlCombateGrafico *control
)
{
    if (!resultadoGraficoVisible(control))
    {
        return DESTINO_RESULTADO_NINGUNO;
    }

    if (
        control->ultimoAtacante ==
        control->jugadorVisible
    )
    {
        return DESTINO_RESULTADO_ENEMIGO;
    }

    return DESTINO_RESULTADO_PROPIO;
}

/* Comprobar si el jugador visible recibio el ataque */

int resultadoRecibidoGrafico(
    const ControlCombateGrafico *control
)
{
    return obtenerDestinoResultadoGrafico(control)
           == DESTINO_RESULTADO_PROPIO;
}

/* Obtener el nombre del resultado */

const char *obtenerTextoResultadoGrafico(
    ResultadoDisparo resultado
)
{
    switch (resultado)
    {
        case RESULTADO_AGUA:

            return "AGUA";

        case RESULTADO_IMPACTO:

            return "IMPACTO";

        case RESULTADO_HUNDIMIENTO:

            return "HUNDIMIENTO";

        default:

            return "SIN RESULTADO";
    }
}

/* Obtener una descripcion de un ataque propio */

const char *obtenerDescripcionResultadoGrafico(
    ResultadoDisparo resultado
)
{
    switch (resultado)
    {
        case RESULTADO_AGUA:

            return "SIN CONTACTO";

        case RESULTADO_IMPACTO:

            return "BLANCO DANADO";

        case RESULTADO_HUNDIMIENTO:

            return "BLANCO DESTRUIDO";

        default:

            return "SIN INFORMACION";
    }
}

/* Obtener una descripcion de un ataque recibido */

const char *obtenerDescripcionResultadoRecibidoGrafico(
    ResultadoDisparo resultado
)
{
    switch (resultado)
    {
        case RESULTADO_AGUA:

            return "ATAQUE FALLIDO";

        case RESULTADO_IMPACTO:

            return "NUESTRA FLOTA DANADA";

        case RESULTADO_HUNDIMIENTO:

            return "BARCO PROPIO PERDIDO";

        default:

            return "SIN INFORMACION";
    }
}

/* Obtener el color del resultado */

Color obtenerColorResultadoGrafico(
    ResultadoDisparo resultado
)
{
    switch (resultado)
    {
        case RESULTADO_AGUA:

            return UI_SECUNDARIO;

        case RESULTADO_IMPACTO:
        case RESULTADO_HUNDIMIENTO:

            return UI_PELIGRO;

        default:

            return UI_TEXTO;
    }
}

/* Obtener el color del marco segun la perspectiva */

Color obtenerColorMarcoResultadoGrafico(
    const ControlCombateGrafico *control
)
{
    DestinoResultadoGrafico destino =
        obtenerDestinoResultadoGrafico(control);

    switch (destino)
    {
        case DESTINO_RESULTADO_PROPIO:

            return UI_PELIGRO;

        case DESTINO_RESULTADO_ENEMIGO:

            return UI_PRINCIPAL;

        default:

            return UI_SECUNDARIO;
    }
}

/* Dibujar las esquinas de una casilla atacada */

static void dibujarMarcoResultado(
    Rectangle casilla,
    Color color
)
{
    float margen =
        casilla.width * 0.06f;

    float longitud =
        casilla.width * 0.25f;

    float grosor =
        casilla.width * 0.065f;

    float izquierda =
        casilla.x + margen;

    float derecha =
        casilla.x + casilla.width - margen;

    float superior =
        casilla.y + margen;

    float inferior =
        casilla.y + casilla.height - margen;

    /* Esquina superior izquierda */

    DrawLineEx(
        (Vector2){izquierda, superior},
        (Vector2){izquierda + longitud, superior},
        grosor,
        color
    );

    DrawLineEx(
        (Vector2){izquierda, superior},
        (Vector2){izquierda, superior + longitud},
        grosor,
        color
    );

    /* Esquina superior derecha */

    DrawLineEx(
        (Vector2){derecha, superior},
        (Vector2){derecha - longitud, superior},
        grosor,
        color
    );

    DrawLineEx(
        (Vector2){derecha, superior},
        (Vector2){derecha, superior + longitud},
        grosor,
        color
    );

    /* Esquina inferior izquierda */

    DrawLineEx(
        (Vector2){izquierda, inferior},
        (Vector2){izquierda + longitud, inferior},
        grosor,
        color
    );

    DrawLineEx(
        (Vector2){izquierda, inferior},
        (Vector2){izquierda, inferior - longitud},
        grosor,
        color
    );

    /* Esquina inferior derecha */

    DrawLineEx(
        (Vector2){derecha, inferior},
        (Vector2){derecha - longitud, inferior},
        grosor,
        color
    );

    DrawLineEx(
        (Vector2){derecha, inferior},
        (Vector2){derecha, inferior - longitud},
        grosor,
        color
    );
}

/* Destacar la ultima casilla atacada */

void dibujarUltimoDisparoGrafico(
    const ControlCombateGrafico *control,
    const TableroGrafico *tableroPropio,
    const TableroGrafico *tableroEnemigo
)
{
    DestinoResultadoGrafico destino =
        obtenerDestinoResultadoGrafico(control);

    const TableroGrafico *grafico = NULL;

    switch (destino)
    {
        case DESTINO_RESULTADO_PROPIO:

            grafico = tableroPropio;

            break;

        case DESTINO_RESULTADO_ENEMIGO:

            grafico = tableroEnemigo;

            break;

        default:

            return;
    }

    if (
        grafico == NULL ||
        grafico->tamCasilla <= 0
    )
    {
        return;
    }

    Rectangle casilla =
        obtenerRectanguloCasilla(
            grafico,
            control->ultimaFila,
            control->ultimaColumna
        );

    Color color =
        obtenerColorMarcoResultadoGrafico(
            control
        );

    float opacidad =
        resultadoRecibidoGrafico(control)
            ? 0.18f
            : 0.08f;

    DrawRectangleRec(
        casilla,
        Fade(color, opacidad)
    );

    dibujarMarcoResultado(
        casilla,
        color
    );
}

/* Dibujar la informacion del ultimo resultado */

void dibujarPanelResultadoGrafico(
    const ControlCombateGrafico *control
)
{
    if (!resultadoGraficoVisible(control))
    {
        return;
    }

    int recibido =
        resultadoRecibidoGrafico(control);

    Color colorResultado =
        obtenerColorResultadoGrafico(
            control->ultimoResultado
        );

    Color colorMarco =
        obtenerColorMarcoResultadoGrafico(
            control
        );

    const char *descripcion =
        recibido
            ? obtenerDescripcionResultadoRecibidoGrafico(
                control->ultimoResultado
              )
            : obtenerDescripcionResultadoGrafico(
                control->ultimoResultado
              );

    Rectangle area =
    {
        548,
        314,
        184,
        62
    };

    DrawRectangleRec(
        area,
        Fade(
            colorMarco,
            recibido ? 0.12f : 0.08f
        )
    );

    DrawRectangleLinesEx(
        area,
        1.0f,
        Fade(colorMarco, 0.65f)
    );

    dibujarTextoCentrado(
        obtenerTextoResultadoGrafico(
            control->ultimoResultado
        ),
        640,
        319,
        18,
        colorResultado
    );

    dibujarTextoCentrado(
        TextFormat(
            "%c%d",
            'A' + control->ultimaFila,
            control->ultimaColumna + 1
        ),
        640,
        340,
        16,
        colorMarco
    );

    dibujarTextoCentrado(
        descripcion,
        640,
        360,
        12,
        colorResultado
    );
}