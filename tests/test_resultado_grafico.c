#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

#include "graphics/resultado_grafico.h"
#include "ui/ui.h"

static int pruebasSuperadas = 0;

/* Registrar una prueba superada */

static void pruebaSuperada(const char *nombre)
{
    pruebasSuperadas++;

    printf(
        "[OK] %d - %s\n",
        pruebasSuperadas,
        nombre
    );
}

/* Preparar un resultado grafico valido */

static void prepararResultado(
    ControlCombateGrafico *control
)
{
    *control = (ControlCombateGrafico){0};

    control->estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    control->jugadorVisible = 0;
    control->ultimoAtacante = 0;

    control->ultimaFila = 4;
    control->ultimaColumna = 7;

    control->ultimoResultado =
        RESULTADO_IMPACTO;

    control->hayResultado = 1;
}

/* Comparar dos colores */

static int coloresIguales(Color a, Color b)
{
    return a.r == b.r &&
           a.g == b.g &&
           a.b == b.b &&
           a.a == b.a;
}

/* Programa principal */

int main(void)
{
    ControlCombateGrafico control;

    prepararResultado(&control);

    /* Prueba 1 */

    assert(resultadoGraficoVisible(&control));

    pruebaSuperada("Resultado valido visible");

    /* Prueba 2 */

    control.ultimoResultado = RESULTADO_AGUA;

    assert(resultadoGraficoVisible(&control));

    pruebaSuperada("Agua visible");

    /* Prueba 3 */

    control.ultimoResultado = RESULTADO_HUNDIMIENTO;

    assert(resultadoGraficoVisible(&control));

    pruebaSuperada("Hundimiento visible");

    /* Prueba 4 */

    control.ultimoResultado = DISPARO_INVALIDO;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Resultado invalido oculto");

    /* Prueba 5 */

    prepararResultado(&control);

    control.hayResultado = 0;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Ausencia de resultado");

    /* Prueba 6 */

    prepararResultado(&control);

    control.estado = COMBATE_GRAFICO_PRIVACIDAD;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Resultado oculto en privacidad");

    /* Prueba 7 */

    prepararResultado(&control);

    control.estado =
        COMBATE_GRAFICO_ESPERANDO_DISPARO;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Resultado temporal eliminado");

    /* Prueba 8 */

    prepararResultado(&control);

    control.estado = COMBATE_GRAFICO_TURNO_IA;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Resultado oculto durante turno IA");

    /* Prueba 9 */

    prepararResultado(&control);

    control.estado = COMBATE_GRAFICO_FINALIZADO;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Resultado oculto tras finalizar");

    /* Prueba 10 */

    prepararResultado(&control);

    control.estado = COMBATE_GRAFICO_CANCELADO;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Resultado oculto tras cancelar");

    /* Prueba 11 */

    prepararResultado(&control);

    control.jugadorVisible = -1;

    assert(!resultadoGraficoVisible(&control));

    control.jugadorVisible = NUM_JUGADORES;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Perspectivas invalidas protegidas");

    /* Prueba 12 */

    prepararResultado(&control);

    control.ultimoAtacante = -1;

    assert(!resultadoGraficoVisible(&control));

    control.ultimoAtacante = NUM_JUGADORES;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Atacantes invalidos protegidos");

    /* Prueba 13 */

    prepararResultado(&control);

    control.ultimaFila = -1;

    assert(!resultadoGraficoVisible(&control));

    control.ultimaFila = TAM_TABLERO;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Filas invalidas protegidas");

    /* Prueba 14 */

    prepararResultado(&control);

    control.ultimaColumna = -1;

    assert(!resultadoGraficoVisible(&control));

    control.ultimaColumna = TAM_TABLERO;

    assert(!resultadoGraficoVisible(&control));

    pruebaSuperada("Columnas invalidas protegidas");

    /* Prueba 15 */

    prepararResultado(&control);

    assert(
        obtenerDestinoResultadoGrafico(&control) ==
        DESTINO_RESULTADO_ENEMIGO
    );

    control.jugadorVisible = 1;
    control.ultimoAtacante = 1;

    assert(
        obtenerDestinoResultadoGrafico(&control) ==
        DESTINO_RESULTADO_ENEMIGO
    );

    pruebaSuperada("Disparo propio sobre radar enemigo");

    /* Prueba 16 */

    prepararResultado(&control);

    control.ultimoAtacante = 1;

    assert(
        obtenerDestinoResultadoGrafico(&control) ==
        DESTINO_RESULTADO_PROPIO
    );

    control.jugadorVisible = 1;
    control.ultimoAtacante = 0;

    assert(
        obtenerDestinoResultadoGrafico(&control) ==
        DESTINO_RESULTADO_PROPIO
    );

    pruebaSuperada("Disparo recibido sobre flota propia");

    /* Prueba 17 */

    prepararResultado(&control);

    control.hayResultado = 0;

    assert(
        obtenerDestinoResultadoGrafico(&control) ==
        DESTINO_RESULTADO_NINGUNO
    );

    pruebaSuperada("Destino inexistente");

    /* Prueba 18 */

    assert(strcmp(
        obtenerTextoResultadoGrafico(RESULTADO_AGUA),
        "AGUA"
    ) == 0);

    assert(strcmp(
        obtenerTextoResultadoGrafico(RESULTADO_IMPACTO),
        "IMPACTO"
    ) == 0);

    assert(strcmp(
        obtenerTextoResultadoGrafico(RESULTADO_HUNDIMIENTO),
        "HUNDIMIENTO"
    ) == 0);

    assert(strcmp(
        obtenerTextoResultadoGrafico(DISPARO_INVALIDO),
        "SIN RESULTADO"
    ) == 0);

    assert(strcmp(
        obtenerDescripcionResultadoGrafico(RESULTADO_AGUA),
        "SIN CONTACTO"
    ) == 0);

    assert(strcmp(
        obtenerDescripcionResultadoGrafico(RESULTADO_IMPACTO),
        "BLANCO DANADO"
    ) == 0);

    assert(strcmp(
        obtenerDescripcionResultadoGrafico(RESULTADO_HUNDIMIENTO),
        "BLANCO DESTRUIDO"
    ) == 0);

    pruebaSuperada("Textos tacticos correctos");

    /* Prueba 19 */

    assert(coloresIguales(
        obtenerColorResultadoGrafico(RESULTADO_AGUA),
        UI_SECUNDARIO
    ));

    assert(coloresIguales(
        obtenerColorResultadoGrafico(RESULTADO_IMPACTO),
        UI_PELIGRO
    ));

    assert(coloresIguales(
        obtenerColorResultadoGrafico(RESULTADO_HUNDIMIENTO),
        UI_PELIGRO
    ));

    assert(coloresIguales(
        obtenerColorResultadoGrafico(DISPARO_INVALIDO),
        UI_TEXTO
    ));

    pruebaSuperada("Colores tacticos correctos");

    /* Prueba 20 */

    assert(!resultadoGraficoVisible(NULL));

    assert(
        obtenerDestinoResultadoGrafico(NULL) ==
        DESTINO_RESULTADO_NINGUNO
    );

    dibujarUltimoDisparoGrafico(NULL, NULL, NULL);

    dibujarPanelResultadoGrafico(NULL);

    pruebaSuperada("Punteros nulos protegidos");

    assert(pruebasSuperadas == 20);

    printf("\n====================================\n");
    printf("RESULTADO: %d/20 PRUEBAS\n", pruebasSuperadas);
    printf("RESULTADOS GRAFICOS SUPERADOS\n");
    printf("====================================\n");

    return 0;
}