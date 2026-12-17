#include <stddef.h>

#include "graphics/objetivo_grafico.h"
#include "ui/ui.h"

/* Actualizar el objetivo seleccionado */

int actualizarObjetivoGrafico(
    ControlCombateGrafico *control,
    const Partida *partida,
    const TableroGrafico *graficoEnemigo,
    Vector2 posicion
)
{
    if (control == NULL)
    {
        return 0;
    }

    limpiarObjetivoCombateGrafico(control);

    if (partida == NULL ||
        graficoEnemigo == NULL)
    {
        return 0;
    }

    if (!puedeDispararCombateGrafico(
        control,
        partida
    ))
    {
        return 0;
    }

    int fila = -1;
    int columna = -1;

    if (!obtenerCasillaDesdePosicion(
        graficoEnemigo,
        posicion,
        &fila,
        &columna
    ))
    {
        return 0;
    }

    return seleccionarObjetivoCombateGrafico(
        control,
        partida,
        fila,
        columna
    );
}

/* Dibujar las esquinas de la mira */

static void dibujarEsquinasObjetivo(
    Rectangle casilla
)
{
    float margen =
        casilla.width * 0.08f;

    float longitud =
        casilla.width * 0.22f;

    float grosor =
        casilla.width * 0.055f;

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
        UI_PRINCIPAL
    );

    DrawLineEx(
        (Vector2){izquierda, superior},
        (Vector2){izquierda, superior + longitud},
        grosor,
        UI_PRINCIPAL
    );

    /* Esquina superior derecha */

    DrawLineEx(
        (Vector2){derecha, superior},
        (Vector2){derecha - longitud, superior},
        grosor,
        UI_PRINCIPAL
    );

    DrawLineEx(
        (Vector2){derecha, superior},
        (Vector2){derecha, superior + longitud},
        grosor,
        UI_PRINCIPAL
    );

    /* Esquina inferior izquierda */

    DrawLineEx(
        (Vector2){izquierda, inferior},
        (Vector2){izquierda + longitud, inferior},
        grosor,
        UI_PRINCIPAL
    );

    DrawLineEx(
        (Vector2){izquierda, inferior},
        (Vector2){izquierda, inferior - longitud},
        grosor,
        UI_PRINCIPAL
    );

    /* Esquina inferior derecha */

    DrawLineEx(
        (Vector2){derecha, inferior},
        (Vector2){derecha - longitud, inferior},
        grosor,
        UI_PRINCIPAL
    );

    DrawLineEx(
        (Vector2){derecha, inferior},
        (Vector2){derecha, inferior - longitud},
        grosor,
        UI_PRINCIPAL
    );
}

/* Dibujar la mira central */

static void dibujarMiraObjetivo(
    Rectangle casilla
)
{
    Vector2 centro =
    {
        casilla.x + casilla.width / 2.0f,
        casilla.y + casilla.height / 2.0f
    };

    float radio =
        casilla.width * 0.23f;

    float alcance =
        casilla.width * 0.40f;

    float separacion =
        casilla.width * 0.27f;

    float grosor =
        casilla.width * 0.045f;

    /* Circulo central */

    DrawRing(
        centro,
        radio - grosor,
        radio,
        0.0f,
        360.0f,
        32,
        UI_PRINCIPAL
    );

    /* Punto central */

    DrawCircleV(
        centro,
        casilla.width * 0.035f,
        UI_PRINCIPAL
    );

    /* Linea superior */

    DrawLineEx(
        (Vector2){
            centro.x,
            centro.y - alcance
        },
        (Vector2){
            centro.x,
            centro.y - separacion
        },
        grosor,
        UI_PRINCIPAL
    );

    /* Linea inferior */

    DrawLineEx(
        (Vector2){
            centro.x,
            centro.y + separacion
        },
        (Vector2){
            centro.x,
            centro.y + alcance
        },
        grosor,
        UI_PRINCIPAL
    );

    /* Linea izquierda */

    DrawLineEx(
        (Vector2){
            centro.x - alcance,
            centro.y
        },
        (Vector2){
            centro.x - separacion,
            centro.y
        },
        grosor,
        UI_PRINCIPAL
    );

    /* Linea derecha */

    DrawLineEx(
        (Vector2){
            centro.x + separacion,
            centro.y
        },
        (Vector2){
            centro.x + alcance,
            centro.y
        },
        grosor,
        UI_PRINCIPAL
    );
}

/* Dibujar el objetivo seleccionado */

void dibujarObjetivoGrafico(
    const ControlCombateGrafico *control,
    const Partida *partida,
    const TableroGrafico *graficoEnemigo
)
{
    if (control == NULL ||
        partida == NULL ||
        graficoEnemigo == NULL ||
        graficoEnemigo->tamCasilla <= 0)
    {
        return;
    }

    if (!puedeDispararCombateGrafico(
        control,
        partida
    ))
    {
        return;
    }

    int fila =
        control->filaObjetivo;

    int columna =
        control->columnaObjetivo;

    if (!coordenadasValidas(fila, columna))
    {
        return;
    }

    int defensor =
        1 - partida->turnoActual;

    const Tablero *tableroEnemigo =
        &partida->jugadores[defensor].tablero;

    if (!disparoValido(
        tableroEnemigo,
        fila,
        columna
    ))
    {
        return;
    }

    Rectangle casilla =
        obtenerRectanguloCasilla(
            graficoEnemigo,
            fila,
            columna
        );

    DrawRectangleRec(
        casilla,
        Fade(UI_PRINCIPAL, 0.15f)
    );

    dibujarEsquinasObjetivo(casilla);

    dibujarMiraObjetivo(casilla);
}

/* Detectar una orden de disparo */

AccionObjetivoGrafico detectarAccionObjetivoGrafico(
    ControlCombateGrafico *control,
    const Partida *partida,
    const TableroGrafico *graficoEnemigo
)
{
    Vector2 posicion =
        GetMousePosition();

    if (!actualizarObjetivoGrafico(
        control,
        partida,
        graficoEnemigo,
        posicion
    ))
    {
        return ACCION_OBJETIVO_NINGUNA;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return ACCION_OBJETIVO_DISPARAR;
    }

    return ACCION_OBJETIVO_NINGUNA;
}