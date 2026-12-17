#include <stddef.h>
#include "raylib.h"
#include "graphics/barco_grafico.h"
#include "ui/ui.h"

/* Colores de las embarcaciones */

static const Color COLOR_CASCO =
{
    40, 91, 79, 255
};

static const Color COLOR_CUBIERTA =
{
    24, 57, 57, 255
};

/* Validar los datos del barco */

static int barcoDibujable(
    const Barco *barco
)
{
    if (barco == NULL)
    {
        return 0;
    }

    if (!coordenadasValidas(
            barco->fila,
            barco->columna))
    {
        return 0;
    }

    switch (barco->tipo)
    {
        case TIPO_PORTAVIONES:

            if (barco->longitud != 4)
            {
                return 0;
            }

            break;

        case TIPO_CRUCERO:

            if (barco->longitud != 3)
            {
                return 0;
            }

            break;

        case TIPO_PATRULLERO:

            if (barco->longitud != 2)
            {
                return 0;
            }

            break;

        default:

            return 0;
    }

    if (barco->orientacion == HORIZONTAL)
    {
        return barco->columna +
               barco->longitud <= TAM_TABLERO;
    }

    if (barco->orientacion == VERTICAL)
    {
        return barco->fila +
               barco->longitud <= TAM_TABLERO;
    }

    return 0;
}

/* Transformar coordenadas locales */

static Vector2 transformarPunto(
    Vector2 origen,
    float x,
    float y,
    Orientacion orientacion
)
{
    Vector2 punto;

    if (orientacion == HORIZONTAL)
    {
        punto.x = origen.x + x;
        punto.y = origen.y + y;
    }
    else
    {
        punto.x = origen.x - y;
        punto.y = origen.y + x;
    }

    return punto;
}

/* Dibujar una linea del barco */

static void dibujarLineaLocal(
    Vector2 origen,
    float x1,
    float y1,
    float x2,
    float y2,
    Orientacion orientacion,
    float grosor,
    Color color
)
{
    Vector2 inicio =
        transformarPunto(
            origen, x1, y1, orientacion
        );

    Vector2 final =
        transformarPunto(
            origen, x2, y2, orientacion
        );

    DrawLineEx(
        inicio,
        final,
        grosor,
        color
    );
}

/* Dibujar un rectangulo local */

static void dibujarRectanguloLocal(
    Vector2 origen,
    float x,
    float y,
    float ancho,
    float alto,
    Orientacion orientacion,
    Color color
)
{
    Vector2 centro =
        transformarPunto(
            origen,
            x + ancho / 2.0f,
            y + alto / 2.0f,
            orientacion
        );

    Rectangle rectangulo =
    {
        centro.x,
        centro.y,
        ancho,
        alto
    };

    Vector2 pivote =
    {
        ancho / 2.0f,
        alto / 2.0f
    };

    float rotacion =
        orientacion == HORIZONTAL
            ? 0.0f
            : 90.0f;

    DrawRectanglePro(
        rectangulo,
        pivote,
        rotacion,
        color
    );
}

/* Dibujar el casco */

static void dibujarCasco(
    Vector2 origen,
    float longitud,
    float ancho,
    Orientacion orientacion
)
{
    float mitad = ancho / 2.0f;

    float punta = ancho * 0.45f;

    Vector2 vertices[6] =
    {
        transformarPunto(
            origen, punta, -mitad,
            orientacion
        ),

        transformarPunto(
            origen, longitud - punta,
            -mitad, orientacion
        ),

        transformarPunto(
            origen, longitud, 0,
            orientacion
        ),

        transformarPunto(
            origen, longitud - punta,
            mitad, orientacion
        ),

        transformarPunto(
            origen, punta, mitad,
            orientacion
        ),

        transformarPunto(
            origen, 0, 0,
            orientacion
        )
    };

    Vector2 centro =
        transformarPunto(
            origen,
            longitud / 2.0f,
            0,
            orientacion
        );

    for (int i = 0; i < 6; i++)
    {
        int siguiente = (i + 1) % 6;

        DrawTriangle(
            centro,
            vertices[siguiente],
            vertices[i],
            COLOR_CASCO
        );
    }

    for (int i = 0; i < 6; i++)
    {
        int siguiente = (i + 1) % 6;

        DrawLineEx(
            vertices[i],
            vertices[siguiente],
            1.5f,
            UI_PRINCIPAL
        );
    }
}

/* Dibujar el portaviones */

static void dibujarPortaviones(
    Vector2 origen,
    float longitud,
    float ancho,
    Orientacion orientacion
)
{
    dibujarRectanguloLocal(
        origen,
        ancho * 0.6f,
        -ancho * 0.35f,
        longitud - ancho * 1.2f,
        ancho * 0.7f,
        orientacion,
        COLOR_CUBIERTA
    );

    /* Pista de aterrizaje */

    for (float x = ancho;
         x < longitud - ancho;
         x += ancho * 0.65f)
    {
        dibujarLineaLocal(
            origen,
            x,
            ancho * 0.08f,
            x + ancho * 0.35f,
            ancho * 0.08f,
            orientacion,
            1.5f,
            UI_PRINCIPAL
        );
    }

    /* Torre de control */

    dibujarRectanguloLocal(
        origen,
        longitud * 0.38f,
        -ancho * 0.38f,
        ancho * 0.85f,
        ancho * 0.30f,
        orientacion,
        UI_PRINCIPAL
    );
}

/* Dibujar una torreta */

static void dibujarTorreta(
    Vector2 origen,
    float x,
    float ancho,
    Orientacion orientacion
)
{
    Vector2 centro =
        transformarPunto(
            origen,
            x,
            0,
            orientacion
        );

    DrawCircleV(
        centro,
        ancho * 0.20f,
        UI_PRINCIPAL
    );

    dibujarLineaLocal(
        origen,
        x,
        0,
        x + ancho * 0.40f,
        0,
        orientacion,
        ancho * 0.10f,
        UI_PRINCIPAL
    );
}

/* Dibujar el crucero */

static void dibujarCrucero(
    Vector2 origen,
    float longitud,
    float ancho,
    Orientacion orientacion
)
{
    dibujarRectanguloLocal(
        origen,
        longitud * 0.35f,
        -ancho * 0.28f,
        longitud * 0.25f,
        ancho * 0.56f,
        orientacion,
        COLOR_CUBIERTA
    );

    dibujarRectanguloLocal(
        origen,
        longitud * 0.42f,
        -ancho * 0.18f,
        longitud * 0.12f,
        ancho * 0.36f,
        orientacion,
        UI_PRINCIPAL
    );

    dibujarTorreta(
        origen,
        longitud * 0.22f,
        ancho,
        orientacion
    );

    dibujarTorreta(
        origen,
        longitud * 0.75f,
        ancho,
        orientacion
    );
}

/* Dibujar el patrullero */

static void dibujarPatrullero(
    Vector2 origen,
    float longitud,
    float ancho,
    Orientacion orientacion
)
{
    dibujarRectanguloLocal(
        origen,
        longitud * 0.25f,
        -ancho * 0.28f,
        longitud * 0.30f,
        ancho * 0.56f,
        orientacion,
        UI_PRINCIPAL
    );

    dibujarTorreta(
        origen,
        longitud * 0.72f,
        ancho,
        orientacion
    );
}

/* Dibujar una embarcacion completa */

void dibujarBarcoGrafico(
    const TableroGrafico *grafico,
    const Barco *barco
)
{
    if (grafico == NULL ||
        grafico->tamCasilla <= 0 ||
        !barcoDibujable(barco))
    {
        return;
    }

    Rectangle primeraCasilla =
        obtenerRectanguloCasilla(
            grafico,
            barco->fila,
            barco->columna
        );

    float margen =
        grafico->tamCasilla * 0.12f;

    float longitud =
        barco->longitud *
        grafico->tamCasilla -
        margen * 2.0f;

    float ancho =
        grafico->tamCasilla * 0.72f;

    Vector2 origen;

    if (barco->orientacion == HORIZONTAL)
    {
        origen.x =
            primeraCasilla.x + margen;

        origen.y =
            primeraCasilla.y +
            primeraCasilla.height / 2.0f;
    }
    else
    {
        origen.x =
            primeraCasilla.x +
            primeraCasilla.width / 2.0f;

        origen.y =
            primeraCasilla.y + margen;
    }

    dibujarCasco(
        origen,
        longitud,
        ancho,
        barco->orientacion
    );

    switch (barco->tipo)
    {
        case TIPO_PORTAVIONES:

            dibujarPortaviones(
                origen,
                longitud,
                ancho,
                barco->orientacion
            );

            break;

        case TIPO_CRUCERO:

            dibujarCrucero(
                origen,
                longitud,
                ancho,
                barco->orientacion
            );

            break;

        case TIPO_PATRULLERO:

            dibujarPatrullero(
                origen,
                longitud,
                ancho,
                barco->orientacion
            );

            break;
    }
}

/* Dibujar la flota completa */

void dibujarFlotaGrafica(
    const TableroGrafico *grafico,
    const Tablero *tablero
)
{
    if (grafico == NULL ||
        tablero == NULL)
    {
        return;
    }

    for (int i = 0; i < NUM_BARCOS; i++)
    {
        dibujarBarcoGrafico(
            grafico,
            &tablero->barcos[i]
        );
    }
}