#include <stddef.h>

#include "graphics/disparo_grafico.h"
#include "ui/ui.h"

/* Obtener el estado visual de una casilla */

EstadoCasillaGrafica obtenerEstadoCasillaGrafica(
    const Tablero *tablero,
    int fila,
    int columna
)
{
    if (tablero == NULL ||
        !coordenadasValidas(fila, columna))
    {
        return CASILLA_GRAFICA_DESCONOCIDA;
    }

    const Casilla *casilla =
        &tablero->casillas[fila][columna];

    if (!casilla->disparada)
    {
        return CASILLA_GRAFICA_DESCONOCIDA;
    }

    if (casilla->idBarco == SIN_BARCO)
    {
        return CASILLA_GRAFICA_AGUA;
    }

    if (casilla->idBarco < 0 ||
        casilla->idBarco >= NUM_BARCOS)
    {
        return CASILLA_GRAFICA_DESCONOCIDA;
    }

    const Barco *barco =
        &tablero->barcos[casilla->idBarco];

    if (estaHundido(barco))
    {
        return CASILLA_GRAFICA_HUNDIDA;
    }

    return CASILLA_GRAFICA_IMPACTO;
}

/* Obtener el centro de una casilla */

static Vector2 obtenerCentroCasilla(
    Rectangle casilla
)
{
    Vector2 centro =
    {
        casilla.x + casilla.width / 2.0f,
        casilla.y + casilla.height / 2.0f
    };

    return centro;
}

/* Dibujar un disparo al agua */

static void dibujarAguaGrafica(
    Rectangle casilla
)
{
    Vector2 centro =
        obtenerCentroCasilla(casilla);

    float radio =
        casilla.width * 0.18f;

    DrawRing(
        centro,
        radio * 0.70f,
        radio,
        0.0f,
        360.0f,
        32,
        UI_SECUNDARIO
    );

    DrawCircleV(
        centro,
        casilla.width * 0.035f,
        UI_SECUNDARIO
    );
}

/* Dibujar una cruz de impacto */

static void dibujarCruzImpacto(
    Rectangle casilla,
    Color color
)
{
    Vector2 centro =
        obtenerCentroCasilla(casilla);

    float distancia =
        casilla.width * 0.23f;

    float grosor =
        casilla.width * 0.075f;

    Vector2 superiorIzquierda =
    {
        centro.x - distancia,
        centro.y - distancia
    };

    Vector2 inferiorDerecha =
    {
        centro.x + distancia,
        centro.y + distancia
    };

    Vector2 superiorDerecha =
    {
        centro.x + distancia,
        centro.y - distancia
    };

    Vector2 inferiorIzquierda =
    {
        centro.x - distancia,
        centro.y + distancia
    };

    DrawLineEx(
        superiorIzquierda,
        inferiorDerecha,
        grosor,
        color
    );

    DrawLineEx(
        superiorDerecha,
        inferiorIzquierda,
        grosor,
        color
    );
}

/* Dibujar un impacto */

static void dibujarImpactoGrafico(
    Rectangle casilla
)
{
    DrawRectangleRec(
        casilla,
        Fade(UI_PELIGRO, 0.12f)
    );

    dibujarCruzImpacto(
        casilla,
        UI_PELIGRO
    );
}

/* Dibujar una casilla de barco hundido */

static void dibujarHundimientoGrafico(
    Rectangle casilla
)
{
    DrawRectangleRec(
        casilla,
        Fade(UI_PELIGRO, 0.30f)
    );

    float margen =
        casilla.width * 0.10f;

    Rectangle borde =
    {
        casilla.x + margen,
        casilla.y + margen,
        casilla.width - margen * 2.0f,
        casilla.height - margen * 2.0f
    };

    DrawRectangleLinesEx(
        borde,
        casilla.width * 0.045f,
        UI_PELIGRO
    );

    dibujarCruzImpacto(
        casilla,
        UI_PELIGRO
    );
}

/* Dibujar el disparo de una casilla */

void dibujarDisparoGrafico(
    const TableroGrafico *grafico,
    const Tablero *tablero,
    int fila,
    int columna
)
{
    if (grafico == NULL ||
        tablero == NULL ||
        !coordenadasValidas(fila, columna) ||
        grafico->tamCasilla <= 0)
    {
        return;
    }

    EstadoCasillaGrafica estado =
        obtenerEstadoCasillaGrafica(
            tablero,
            fila,
            columna
        );

    if (estado == CASILLA_GRAFICA_DESCONOCIDA)
    {
        return;
    }

    Rectangle casilla =
        obtenerRectanguloCasilla(
            grafico,
            fila,
            columna
        );

    switch (estado)
    {
        case CASILLA_GRAFICA_AGUA:

            dibujarAguaGrafica(casilla);

            break;

        case CASILLA_GRAFICA_IMPACTO:

            dibujarImpactoGrafico(casilla);

            break;

        case CASILLA_GRAFICA_HUNDIDA:

            dibujarHundimientoGrafico(casilla);

            break;

        case CASILLA_GRAFICA_DESCONOCIDA:

            break;
    }
}

/* Dibujar todos los disparos de un tablero */

void dibujarDisparosGraficos(
    const TableroGrafico *grafico,
    const Tablero *tablero
)
{
    if (grafico == NULL ||
        tablero == NULL)
    {
        return;
    }

    for (int fila = 0;
         fila < TAM_TABLERO;
         fila++)
    {
        for (int columna = 0;
             columna < TAM_TABLERO;
             columna++)
        {
            dibujarDisparoGrafico(
                grafico,
                tablero,
                fila,
                columna
            );
        }
    }
}