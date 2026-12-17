#include <stdio.h>
#include <stddef.h>
#include <assert.h>
#include "graphics/tablero_grafico.h"

/* Prueba 116 */

static void testInicializacion(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    assert(grafico.x == 100);
    assert(grafico.y == 215);
    assert(grafico.tamCasilla == 36);
}

/* Prueba 117 */

static void testTamanoCero(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 0
    );

    assert(
        grafico.tamCasilla ==
        TAM_CASILLA_GRAFICA
    );
}

/* Prueba 118 */

static void testTamanoNegativo(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, -10
    );

    assert(
        grafico.tamCasilla ==
        TAM_CASILLA_GRAFICA
    );
}

/* Prueba 119 */

static void testInicializacionNula(void)
{
    inicializarTableroGrafico(
        NULL, 100, 215, 36
    );
}

/* Prueba 120 */

static void testRectanguloA1(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Rectangle rectangulo =
        obtenerRectanguloCasilla(
            &grafico, 0, 0
        );

    assert(rectangulo.x == 100.0f);
    assert(rectangulo.y == 215.0f);
    assert(rectangulo.width == 36.0f);
    assert(rectangulo.height == 36.0f);
}

/* Prueba 121 */

static void testRectanguloL12(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Rectangle rectangulo =
        obtenerRectanguloCasilla(
            &grafico, 11, 11
        );

    assert(rectangulo.x == 496.0f);
    assert(rectangulo.y == 611.0f);
    assert(rectangulo.width == 36.0f);
    assert(rectangulo.height == 36.0f);
}

/* Prueba 122 */

static void testRectanguloIntermedio(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Rectangle rectangulo =
        obtenerRectanguloCasilla(
            &grafico, 3, 5
        );

    assert(rectangulo.x == 280.0f);
    assert(rectangulo.y == 323.0f);
    assert(rectangulo.width == 36.0f);
    assert(rectangulo.height == 36.0f);
}

/* Prueba 123 */

static void testRectanguloFilaInvalida(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Rectangle inferior =
        obtenerRectanguloCasilla(
            &grafico, -1, 0
        );

    Rectangle superior =
        obtenerRectanguloCasilla(
            &grafico, TAM_TABLERO, 0
        );

    assert(inferior.width == 0.0f);
    assert(inferior.height == 0.0f);

    assert(superior.width == 0.0f);
    assert(superior.height == 0.0f);
}

/* Prueba 124 */

static void testRectanguloColumnaInvalida(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Rectangle inferior =
        obtenerRectanguloCasilla(
            &grafico, 0, -1
        );

    Rectangle superior =
        obtenerRectanguloCasilla(
            &grafico, 0, TAM_TABLERO
        );

    assert(inferior.width == 0.0f);
    assert(inferior.height == 0.0f);

    assert(superior.width == 0.0f);
    assert(superior.height == 0.0f);
}

/* Prueba 125 */

static void testRectanguloNulo(void)
{
    Rectangle rectangulo =
        obtenerRectanguloCasilla(
            NULL, 0, 0
        );

    assert(rectangulo.x == 0.0f);
    assert(rectangulo.y == 0.0f);
    assert(rectangulo.width == 0.0f);
    assert(rectangulo.height == 0.0f);
}

/* Prueba 126 */

static void testDetectarA1(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Vector2 posicion = {100.0f, 215.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            &columna
        ) == 1
    );

    assert(fila == 0);
    assert(columna == 0);
}

/* Prueba 127 */

static void testDetectarL12(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Vector2 posicion = {531.0f, 646.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            &columna
        ) == 1
    );

    assert(fila == 11);
    assert(columna == 11);
}

/* Prueba 128 */

static void testDetectarIntermedia(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Vector2 posicion = {298.0f, 341.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            &columna
        ) == 1
    );

    assert(fila == 3);
    assert(columna == 5);
}

/* Prueba 129 */

static void testLimiteIzquierdo(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Vector2 posicion = {99.0f, 300.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            &columna
        ) == 0
    );

    assert(fila == -1);
    assert(columna == -1);
}

/* Prueba 130 */

static void testLimiteSuperior(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Vector2 posicion = {200.0f, 214.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            &columna
        ) == 0
    );
}

/* Prueba 131 */

static void testLimiteDerecho(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Vector2 posicion = {532.0f, 300.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            &columna
        ) == 0
    );
}

/* Prueba 132 */

static void testLimiteInferior(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Vector2 posicion = {200.0f, 647.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            &columna
        ) == 0
    );
}

/* Prueba 133 */

static void testPunterosNulos(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 100, 215, 36
    );

    Vector2 posicion = {120.0f, 230.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            NULL,
            posicion,
            &fila,
            &columna
        ) == 0
    );

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            NULL,
            &columna
        ) == 0
    );

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            NULL
        ) == 0
    );
}

/* Prueba 134 */

static void testTamanoPersonalizado(void)
{
    TableroGrafico grafico;

    inicializarTableroGrafico(
        &grafico, 50, 80, 20
    );

    assert(grafico.tamCasilla == 20);

    Rectangle rectangulo =
        obtenerRectanguloCasilla(
            &grafico, 2, 4
        );

    assert(rectangulo.x == 130.0f);
    assert(rectangulo.y == 120.0f);
    assert(rectangulo.width == 20.0f);
    assert(rectangulo.height == 20.0f);

    Vector2 posicion = {140.0f, 130.0f};

    int fila = -1;
    int columna = -1;

    assert(
        obtenerCasillaDesdePosicion(
            &grafico,
            posicion,
            &fila,
            &columna
        ) == 1
    );

    assert(fila == 2);
    assert(columna == 4);
}

/* Prueba 135 */

static void testConversionCompleta(void)
{
    TableroGrafico tableros[2];

    inicializarTableroGrafico(
        &tableros[0], 100, 215, 36
    );

    inicializarTableroGrafico(
        &tableros[1], 750, 215, 36
    );

    int casillasComprobadas = 0;

    for (int t = 0; t < 2; t++)
    {
        for (int f = 0; f < TAM_TABLERO; f++)
        {
            for (int c = 0;
                 c < TAM_TABLERO;
                 c++)
            {
                Rectangle rectangulo =
                    obtenerRectanguloCasilla(
                        &tableros[t], f, c
                    );

                Vector2 centro =
                {
                    rectangulo.x +
                        rectangulo.width / 2.0f,

                    rectangulo.y +
                        rectangulo.height / 2.0f
                };

                int fila = -1;
                int columna = -1;

                assert(
                    obtenerCasillaDesdePosicion(
                        &tableros[t],
                        centro,
                        &fila,
                        &columna
                    ) == 1
                );

                assert(fila == f);
                assert(columna == c);

                casillasComprobadas++;
            }
        }
    }

    assert(casillasComprobadas == 288);

    printf(
        "      Casillas comprobadas: %d/288\n",
        casillasComprobadas
    );
}

/* Ejecucion de las pruebas */

int main(void)
{
    printf("====================================\n");
    printf(" NAVAL ZERO - GRAPHICAL COORDINATES\n");
    printf("====================================\n\n");

    testInicializacion();
    printf("[OK] 116 - Inicializacion\n");

    testTamanoCero();
    printf("[OK] 117 - Tamano cero\n");

    testTamanoNegativo();
    printf("[OK] 118 - Tamano negativo\n");

    testInicializacionNula();
    printf("[OK] 119 - Inicializacion nula\n");

    testRectanguloA1();
    printf("[OK] 120 - Rectangulo A1\n");

    testRectanguloL12();
    printf("[OK] 121 - Rectangulo L12\n");

    testRectanguloIntermedio();
    printf("[OK] 122 - Rectangulo intermedio\n");

    testRectanguloFilaInvalida();
    printf("[OK] 123 - Fila invalida\n");

    testRectanguloColumnaInvalida();
    printf("[OK] 124 - Columna invalida\n");

    testRectanguloNulo();
    printf("[OK] 125 - Rectangulo nulo\n");

    testDetectarA1();
    printf("[OK] 126 - Detectar A1\n");

    testDetectarL12();
    printf("[OK] 127 - Detectar L12\n");

    testDetectarIntermedia();
    printf("[OK] 128 - Detectar intermedia\n");

    testLimiteIzquierdo();
    printf("[OK] 129 - Limite izquierdo\n");

    testLimiteSuperior();
    printf("[OK] 130 - Limite superior\n");

    testLimiteDerecho();
    printf("[OK] 131 - Limite derecho\n");

    testLimiteInferior();
    printf("[OK] 132 - Limite inferior\n");

    testPunterosNulos();
    printf("[OK] 133 - Punteros nulos\n");

    testTamanoPersonalizado();
    printf("[OK] 134 - Tamano personalizado\n");

    testConversionCompleta();
    printf("[OK] 135 - Conversion completa\n");

    printf("\n====================================\n");
    printf(" RESULTADO: 20/20 PRUEBAS SUPERADAS\n");
    printf("====================================\n");

    return 0;
}