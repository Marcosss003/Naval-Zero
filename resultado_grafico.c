#include <stddef.h>

#include "resultado_grafico.h"
#include "ui.h"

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

/* Obtener una descripcion tactica */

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
        obtenerColorResultadoGrafico(
            control->ultimoResultado
        );

    DrawRectangleRec(
        casilla,
        Fade(color, 0.08f)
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

    Color color =
        obtenerColorResultadoGrafico(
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
        Fade(color, 0.08f)
    );

    DrawRectangleLinesEx(
        area,
        1.0f,
        Fade(color, 0.65f)
    );

    dibujarTextoCentrado(
        obtenerTextoResultadoGrafico(
            control->ultimoResultado
        ),
        640,
        319,
        18,
        color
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
        UI_TEXTO
    );

    dibujarTextoCentrado(
        obtenerDescripcionResultadoGrafico(
            control->ultimoResultado
        ),
        640,
        360,
        12,
        color
    );
}