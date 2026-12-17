#include <stddef.h>
#include "raylib.h"
#include "graphics/tablero_grafico.h"
#include "ui/ui.h"

/* Inicializacion del tablero grafico */

void inicializarTableroGrafico(
    TableroGrafico *grafico,
    int x,
    int y,
    int tamCasilla
)
{
    if (grafico == NULL)
    {
        return;
    }

    grafico->x = x;
    grafico->y = y;

    grafico->tamCasilla =
        tamCasilla > 0
            ? tamCasilla
            : TAM_CASILLA_GRAFICA;
}

/* Obtener el rectangulo de una casilla */

Rectangle obtenerRectanguloCasilla(
    const TableroGrafico *grafico,
    int fila,
    int columna
)
{
    Rectangle rectangulo = {0};

    if (grafico == NULL ||
        !coordenadasValidas(fila, columna))
    {
        return rectangulo;
    }

    rectangulo.x =
        (float)(grafico->x +
                columna * grafico->tamCasilla);

    rectangulo.y =
        (float)(grafico->y +
                fila * grafico->tamCasilla);

    rectangulo.width =
        (float)grafico->tamCasilla;

    rectangulo.height =
        (float)grafico->tamCasilla;

    return rectangulo;
}

/* Convertir una posicion en coordenadas */

int obtenerCasillaDesdePosicion(
    const TableroGrafico *grafico,
    Vector2 posicion,
    int *fila,
    int *columna
)
{
    if (grafico == NULL ||
        fila == NULL ||
        columna == NULL ||
        grafico->tamCasilla <= 0)
    {
        return 0;
    }

    int dimension =
        TAM_TABLERO * grafico->tamCasilla;

    float posicionRelativaX =
        posicion.x - grafico->x;

    float posicionRelativaY =
        posicion.y - grafico->y;

    if (posicionRelativaX < 0 ||
        posicionRelativaY < 0 ||
        posicionRelativaX >= dimension ||
        posicionRelativaY >= dimension)
    {
        return 0;
    }

    int filaCalculada =
        (int)(posicionRelativaY /
              grafico->tamCasilla);

    int columnaCalculada =
        (int)(posicionRelativaX /
              grafico->tamCasilla);

    if (!coordenadasValidas(
            filaCalculada,
            columnaCalculada))
    {
        return 0;
    }

    *fila = filaCalculada;
    *columna = columnaCalculada;

    return 1;
}

/* Dibujar coordenadas del tablero */

static void dibujarCoordenadas(
    const TableroGrafico *grafico
)
{
    for (int i = 0; i < TAM_TABLERO; i++)
    {
        int centroX =
            grafico->x +
            i * grafico->tamCasilla +
            grafico->tamCasilla / 2;

        int centroY =
            grafico->y +
            i * grafico->tamCasilla +
            grafico->tamCasilla / 2;

        dibujarTextoCentrado(
            TextFormat("%d", i + 1),
            centroX,
            grafico->y - 25,
            16,
            UI_SECUNDARIO
        );

        dibujarTextoCentrado(
            TextFormat("%c", 'A' + i),
            grafico->x - 20,
            centroY - 8,
            16,
            UI_SECUNDARIO
        );
    }
}

/* Dibujar tablero completo */

void dibujarTableroGrafico(
    const TableroGrafico *grafico,
    const char *titulo
)
{
    if (grafico == NULL ||
        grafico->tamCasilla <= 0)
    {
        return;
    }

    int dimension =
        TAM_TABLERO * grafico->tamCasilla;

    dibujarTextoCentrado(
        titulo,
        grafico->x + dimension / 2,
        grafico->y - 60,
        24,
        UI_PRINCIPAL
    );

    dibujarCoordenadas(grafico);

    for (int fila = 0;
         fila < TAM_TABLERO;
         fila++)
    {
        for (int columna = 0;
             columna < TAM_TABLERO;
             columna++)
        {
            Rectangle casilla =
                obtenerRectanguloCasilla(
                    grafico,
                    fila,
                    columna
                );

            DrawRectangleRec(
                casilla,
                UI_PANEL
            );

            DrawRectangleLinesEx(
                casilla,
                1.0f,
                UI_BORDE
            );
        }
    }

    Rectangle borde =
    {
        (float)grafico->x,
        (float)grafico->y,
        (float)dimension,
        (float)dimension
    };

    DrawRectangleLinesEx(
        borde,
        2.0f,
        UI_PRINCIPAL
    );
}

/* Resaltar una casilla */

void dibujarCasillaSeleccionada(
    const TableroGrafico *grafico,
    int fila,
    int columna
)
{
    if (grafico == NULL ||
        !coordenadasValidas(fila, columna))
    {
        return;
    }

    Rectangle casilla =
        obtenerRectanguloCasilla(
            grafico,
            fila,
            columna
        );

    DrawRectangleRec(
        casilla,
        Fade(UI_PRINCIPAL, 0.20f)
    );

    DrawRectangleLinesEx(
        casilla,
        2.0f,
        UI_PRINCIPAL
    );
}