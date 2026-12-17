#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

#include "graphics/escenas.h"

static void prueba101(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);

    assert(obtenerEscenaActual(&gestor) ==
           ESCENA_MENU_PRINCIPAL);
}

static void prueba102(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);

    assert(obtenerEscenaAnterior(&gestor) ==
           ESCENA_MENU_PRINCIPAL);
}

static void prueba103(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);

    cambiarEscena(&gestor, ESCENA_MODO_JUEGO);

    assert(obtenerEscenaActual(&gestor) ==
           ESCENA_MODO_JUEGO);
}

static void prueba104(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);

    cambiarEscena(&gestor, ESCENA_MODO_JUEGO);

    assert(obtenerEscenaAnterior(&gestor) ==
           ESCENA_MENU_PRINCIPAL);
}

static void prueba105(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);

    cambiarEscena(&gestor, ESCENA_MODO_JUEGO);
    cambiarEscena(&gestor, ESCENA_DIFICULTAD);
    cambiarEscena(&gestor, ESCENA_COLOCACION);
    cambiarEscena(&gestor, ESCENA_COMBATE);
    cambiarEscena(&gestor, ESCENA_RESULTADOS);

    assert(obtenerEscenaActual(&gestor) ==
           ESCENA_RESULTADOS);

    assert(obtenerEscenaAnterior(&gestor) ==
           ESCENA_COMBATE);
}

static void prueba106(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);

    cambiarEscena(&gestor, ESCENA_COMBATE);
    cambiarEscena(&gestor, ESCENA_COMBATE);

    assert(obtenerEscenaActual(&gestor) ==
           ESCENA_COMBATE);

    assert(obtenerEscenaAnterior(&gestor) ==
           ESCENA_MENU_PRINCIPAL);
}

static void prueba107(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);
    cambiarEscena(&gestor, ESCENA_COMBATE);

    cambiarEscena(&gestor, (TipoEscena)-1);

    assert(obtenerEscenaActual(&gestor) ==
           ESCENA_COMBATE);

    assert(obtenerEscenaAnterior(&gestor) ==
           ESCENA_MENU_PRINCIPAL);
}

static void prueba108(void)
{
    GestorEscenas gestor;

    inicializarEscenas(&gestor);
    cambiarEscena(&gestor, ESCENA_DIFICULTAD);

    cambiarEscena(&gestor, (TipoEscena)999);

    assert(obtenerEscenaActual(&gestor) ==
           ESCENA_DIFICULTAD);

    assert(obtenerEscenaAnterior(&gestor) ==
           ESCENA_MENU_PRINCIPAL);
}

static void prueba109(void)
{
    inicializarEscenas(NULL);
}

static void prueba110(void)
{
    cambiarEscena(NULL, ESCENA_COMBATE);
}

static void prueba111(void)
{
    assert(obtenerEscenaActual(NULL) ==
           ESCENA_SALIR);
}

static void prueba112(void)
{
    assert(obtenerEscenaAnterior(NULL) ==
           ESCENA_SALIR);
}

static void prueba113(void)
{
    const char *nombres[] =
    {
        "MENU PRINCIPAL",
        "MODO DE JUEGO",
        "DIFICULTAD",
        "COLOCACION DE BARCOS",
        "COMBATE NAVAL",
        "RESULTADOS",
        "PUNTUACIONES",
        "SALIR"
    };

    for (int i = ESCENA_MENU_PRINCIPAL;
         i <= ESCENA_SALIR;
         i++)
    {
        assert(strcmp(
            obtenerNombreEscena((TipoEscena)i),
            nombres[i]
        ) == 0);
    }
}

static void prueba114(void)
{
    assert(strcmp(
        obtenerNombreEscena((TipoEscena)999),
        "ESCENA DESCONOCIDA"
    ) == 0);
}

static void prueba115(void)
{
    GestorEscenas gestor1;
    GestorEscenas gestor2;

    inicializarEscenas(&gestor1);
    inicializarEscenas(&gestor2);

    cambiarEscena(&gestor1, ESCENA_COMBATE);
    cambiarEscena(&gestor2, ESCENA_PUNTUACIONES);

    assert(obtenerEscenaActual(&gestor1) ==
           ESCENA_COMBATE);

    assert(obtenerEscenaActual(&gestor2) ==
           ESCENA_PUNTUACIONES);

    cambiarEscena(&gestor1, ESCENA_RESULTADOS);

    assert(obtenerEscenaActual(&gestor2) ==
           ESCENA_PUNTUACIONES);

    assert(obtenerEscenaAnterior(&gestor2) ==
           ESCENA_MENU_PRINCIPAL);
}

int main(void)
{
    printf("==========================================\n");
    printf(" NAVAL ZERO - PRUEBAS DE ESCENAS\n");
    printf("==========================================\n\n");

    prueba101();
    printf("[OK] 101 - Escena inicial correcta\n");

    prueba102();
    printf("[OK] 102 - Escena anterior inicial\n");

    prueba103();
    printf("[OK] 103 - Cambio de escena\n");

    prueba104();
    printf("[OK] 104 - Registro de escena anterior\n");

    prueba105();
    printf("[OK] 105 - Transiciones consecutivas\n");

    prueba106();
    printf("[OK] 106 - Transicion redundante\n");

    prueba107();
    printf("[OK] 107 - Escena negativa rechazada\n");

    prueba108();
    printf("[OK] 108 - Escena fuera de rango rechazada\n");

    prueba109();
    printf("[OK] 109 - Inicializacion NULL\n");

    prueba110();
    printf("[OK] 110 - Cambio de escena NULL\n");

    prueba111();
    printf("[OK] 111 - Consulta actual NULL\n");

    prueba112();
    printf("[OK] 112 - Consulta anterior NULL\n");

    prueba113();
    printf("[OK] 113 - Nombres de escenas correctos\n");

    prueba114();
    printf("[OK] 114 - Escena desconocida\n");

    prueba115();
    printf("[OK] 115 - Independencia entre gestores\n");

    printf("\n==========================================\n");
    printf(" RESULTADO: 15/15 PRUEBAS SUPERADAS\n");
    printf("==========================================\n");

    return 0;
}