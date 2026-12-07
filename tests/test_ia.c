
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../ia.h"

/* PRUEBAS DE INICIALIZACION */

static void testInicializacionIA(void)
{
    InteligenciaArtificial ia;

    inicializarIA(&ia, IA_NORMAL);

    assert(ia.dificultad == IA_NORMAL);
    assert(ia.estado == IA_BUSQUEDA);

    printf("[OK] Inicializacion de IA.\n");
}

static void testMemoriaInicial(void)
{
    InteligenciaArtificial ia;
    int fila;
    int columna;

    inicializarIA(&ia, IA_FACIL);

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            assert(ia.memoria[fila][columna]
                   == IA_DESCONOCIDA);
        }
    }

    printf("[OK] Memoria inicial vacia.\n");
}

static void testEstadisticasIniciales(void)
{
    InteligenciaArtificial ia;

    inicializarIA(&ia, IA_DIFICIL);

    assert(ia.disparos == 0);
    assert(ia.aciertos == 0);
    assert(ia.fallos == 0);
    assert(ia.barcosHundidos == 0);

    printf("[OK] Estadisticas iniciales.\n");
}

/* PRUEBAS DE SELECCION DE DISPAROS */

static void testDisparoFacilValido(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo;

    inicializarIA(&ia, IA_FACIL);

    assert(seleccionarDisparoIA(&ia, &objetivo) == 1);

    assert(coordenadasValidas(
        objetivo.fila, objetivo.columna));

    printf("[OK] Disparo facil valido.\n");
}

static void testDisparosNoRepetidos(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo;
    int i;
    int dificultad;

    for (dificultad = IA_FACIL;
         dificultad <= IA_DIFICIL;
         dificultad++)
    {
        inicializarIA(&ia, (DificultadIA)dificultad);

        for (i = 0; i < TAM_TABLERO * TAM_TABLERO; i++)
        {
            assert(seleccionarDisparoIA(
                &ia, &objetivo) == 1);

            assert(coordenadasValidas(
                objetivo.fila, objetivo.columna));

            assert(ia.memoria[objetivo.fila]
                             [objetivo.columna]
                   == IA_DESCONOCIDA);

            registrarResultadoIA(
                &ia, objetivo, RESULTADO_AGUA);
        }

        assert(ia.disparos == TAM_TABLERO * TAM_TABLERO);
    }

    printf("[OK] Ausencia de disparos repetidos.\n");
}

static void testTableroAgotado(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo;
    int fila;
    int columna;
    int dificultad;

    for (dificultad = IA_FACIL;
         dificultad <= IA_DIFICIL;
         dificultad++)
    {
        inicializarIA(&ia, (DificultadIA)dificultad);

        for (fila = 0; fila < TAM_TABLERO; fila++)
        {
            for (columna = 0;
                 columna < TAM_TABLERO;
                 columna++)
            {
                ia.memoria[fila][columna] = IA_AGUA;
            }
        }

        assert(seleccionarDisparoIA(
            &ia, &objetivo) == 0);
    }

    printf("[OK] Tablero completamente explorado.\n");
}

static void testUltimaCasillaDisponible(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo;
    int fila;
    int columna;
    int dificultad;

    for (dificultad = IA_FACIL;
         dificultad <= IA_DIFICIL;
         dificultad++)
    {
        inicializarIA(&ia, (DificultadIA)dificultad);

        for (fila = 0; fila < TAM_TABLERO; fila++)
        {
            for (columna = 0;
                 columna < TAM_TABLERO;
                 columna++)
            {
                ia.memoria[fila][columna] = IA_AGUA;
            }
        }

        ia.memoria[11][10] = IA_DESCONOCIDA;

        assert(seleccionarDisparoIA(
            &ia, &objetivo) == 1);

        assert(objetivo.fila == 11);
        assert(objetivo.columna == 10);
    }

    printf("[OK] Ultima casilla disponible.\n");
}

static void testSeleccionInvalida(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo;

    inicializarIA(&ia, IA_FACIL);

    assert(seleccionarDisparoIA(NULL, &objetivo) == 0);
    assert(seleccionarDisparoIA(&ia, NULL) == 0);

    ia.dificultad = (DificultadIA)99;

    assert(seleccionarDisparoIA(&ia, &objetivo) == 0);

    printf("[OK] Seleccion con parametros invalidos.\n");
}

/* PRUEBAS DE REGISTRO DE RESULTADOS */

static void testRegistrarAgua(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo = {2, 3};

    inicializarIA(&ia, IA_FACIL);

    registrarResultadoIA(
        &ia, objetivo, RESULTADO_AGUA);

    assert(ia.memoria[2][3] == IA_AGUA);
    assert(ia.disparos == 1);
    assert(ia.fallos == 1);
    assert(ia.aciertos == 0);

    printf("[OK] Registro de agua.\n");
}

static void testRegistrarImpacto(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo = {4, 5};

    inicializarIA(&ia, IA_NORMAL);

    registrarResultadoIA(
        &ia, objetivo, RESULTADO_IMPACTO);

    assert(ia.memoria[4][5] == IA_IMPACTO);
    assert(ia.disparos == 1);
    assert(ia.aciertos == 1);
    assert(ia.fallos == 0);
    assert(ia.estado == IA_PERSECUCION);

    printf("[OK] Registro de impacto.\n");
}

static void testRegistrarHundimiento(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo = {4, 5};

    inicializarIA(&ia, IA_NORMAL);

    registrarResultadoIA(
        &ia, objetivo, RESULTADO_HUNDIMIENTO);

    assert(ia.memoria[4][5] == IA_HUNDIDO);
    assert(ia.disparos == 1);
    assert(ia.aciertos == 1);
    assert(ia.barcosHundidos == 1);

    printf("[OK] Registro de hundimiento.\n");
}

static void testRegistroRepetido(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo = {3, 3};

    inicializarIA(&ia, IA_NORMAL);

    registrarResultadoIA(
        &ia, objetivo, RESULTADO_IMPACTO);

    registrarResultadoIA(
        &ia, objetivo, RESULTADO_HUNDIMIENTO);

    assert(ia.memoria[3][3] == IA_IMPACTO);
    assert(ia.disparos == 1);
    assert(ia.aciertos == 1);
    assert(ia.barcosHundidos == 0);

    printf("[OK] Proteccion frente a registros repetidos.\n");
}

static void testRegistroInvalido(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo = {-1, 0};

    inicializarIA(&ia, IA_NORMAL);

    registrarResultadoIA(
        &ia, objetivo, RESULTADO_AGUA);

    objetivo.fila = 0;
    objetivo.columna = TAM_TABLERO;

    registrarResultadoIA(
        &ia, objetivo, RESULTADO_IMPACTO);

    objetivo.columna = 0;

    registrarResultadoIA(
        &ia, objetivo, DISPARO_INVALIDO);

    registrarResultadoIA(
        &ia, objetivo, (ResultadoDisparo)99);

    registrarResultadoIA(
        NULL, objetivo, RESULTADO_AGUA);

    assert(ia.disparos == 0);
    assert(ia.aciertos == 0);
    assert(ia.fallos == 0);
    assert(ia.barcosHundidos == 0);
    assert(ia.memoria[0][0] == IA_DESCONOCIDA);

    printf("[OK] Proteccion frente a registros invalidos.\n");
}

/* PRUEBAS DE DIFICULTAD NORMAL */

static void testPersecucionNormal(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA impacto = {5, 5};
    CoordenadaIA objetivo;
    int distancia;

    inicializarIA(&ia, IA_NORMAL);

    registrarResultadoIA(
        &ia, impacto, RESULTADO_IMPACTO);

    assert(seleccionarDisparoIA(
        &ia, &objetivo) == 1);

    distancia = abs(objetivo.fila - impacto.fila)
              + abs(objetivo.columna - impacto.columna);

    assert(distancia == 1);

    printf("[OK] Persecucion en dificultad normal.\n");
}

static void testPersecucionEnEsquina(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA impacto = {0, 0};
    CoordenadaIA objetivo;

    inicializarIA(&ia, IA_NORMAL);

    registrarResultadoIA(
        &ia, impacto, RESULTADO_IMPACTO);

    assert(seleccionarDisparoIA(
        &ia, &objetivo) == 1);

    assert(
        (objetivo.fila == 0 && objetivo.columna == 1)
        ||
        (objetivo.fila == 1 && objetivo.columna == 0)
    );

    printf("[OK] Persecucion en esquina del tablero.\n");
}

/* PRUEBAS DE DIFICULTAD DIFICIL */

static void testBusquedaDamero(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA objetivo;
    int i;

    inicializarIA(&ia, IA_DIFICIL);

    for (i = 0; i < 72; i++)
    {
        assert(seleccionarDisparoIA(
            &ia, &objetivo) == 1);

        assert((objetivo.fila + objetivo.columna)
               % 2 == 0);

        registrarResultadoIA(
            &ia, objetivo, RESULTADO_AGUA);
    }

    assert(seleccionarDisparoIA(
        &ia, &objetivo) == 1);

    assert((objetivo.fila + objetivo.columna)
           % 2 == 1);

    printf("[OK] Busqueda mediante patron de damero.\n");
}

static void testOrientacionHorizontal(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA impacto1 = {5, 5};
    CoordenadaIA impacto2 = {5, 6};
    CoordenadaIA objetivo;

    inicializarIA(&ia, IA_DIFICIL);

    registrarResultadoIA(
        &ia, impacto1, RESULTADO_IMPACTO);

    registrarResultadoIA(
        &ia, impacto2, RESULTADO_IMPACTO);

    assert(seleccionarDisparoIA(
        &ia, &objetivo) == 1);

    assert(objetivo.fila == 5);

    assert(objetivo.columna == 4
           || objetivo.columna == 7);

    printf("[OK] Deteccion de orientacion horizontal.\n");
}

static void testOrientacionVertical(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA impacto1 = {5, 5};
    CoordenadaIA impacto2 = {6, 5};
    CoordenadaIA objetivo;

    inicializarIA(&ia, IA_DIFICIL);

    registrarResultadoIA(
        &ia, impacto1, RESULTADO_IMPACTO);

    registrarResultadoIA(
        &ia, impacto2, RESULTADO_IMPACTO);

    assert(seleccionarDisparoIA(
        &ia, &objetivo) == 1);

    assert(objetivo.columna == 5);

    assert(objetivo.fila == 4
           || objetivo.fila == 7);

    printf("[OK] Deteccion de orientacion vertical.\n");
}

/* PRUEBAS DE MEMORIA DE HUNDIMIENTOS */

static void testMemoriaHundimientoHorizontal(void)
{
    InteligenciaArtificial ia;

    CoordenadaIA impacto1 = {4, 3};
    CoordenadaIA impacto2 = {4, 4};
    CoordenadaIA impacto3 = {4, 5};

    InformacionHundimiento informacion =
    {
        4, 3, 3, HORIZONTAL
    };

    inicializarIA(&ia, IA_NORMAL);

    registrarResultadoIA(
        &ia, impacto1, RESULTADO_IMPACTO);

    registrarResultadoIA(
        &ia, impacto2, RESULTADO_IMPACTO);

    registrarResultadoIA(
        &ia, impacto3, RESULTADO_HUNDIMIENTO);

    assert(registrarHundimientoIA(
        &ia, &informacion) == 1);

    assert(ia.memoria[4][3] == IA_HUNDIDO);
    assert(ia.memoria[4][4] == IA_HUNDIDO);
    assert(ia.memoria[4][5] == IA_HUNDIDO);

    assert(ia.disparos == 3);
    assert(ia.aciertos == 3);
    assert(ia.barcosHundidos == 1);
    assert(ia.estado == IA_BUSQUEDA);

    /* Repetir la actualizacion no altera estadisticas. */

    assert(registrarHundimientoIA(
        &ia, &informacion) == 1);

    assert(ia.disparos == 3);
    assert(ia.aciertos == 3);
    assert(ia.barcosHundidos == 1);

    printf("[OK] Memoria de hundimiento horizontal.\n");
}

static void testMemoriaHundimientoVertical(void)
{
    InteligenciaArtificial ia;

    CoordenadaIA impacto1 = {3, 7};
    CoordenadaIA impacto2 = {4, 7};

    InformacionHundimiento informacion =
    {
        3, 7, 2, VERTICAL
    };

    inicializarIA(&ia, IA_DIFICIL);

    registrarResultadoIA(
        &ia, impacto1, RESULTADO_IMPACTO);

    registrarResultadoIA(
        &ia, impacto2, RESULTADO_HUNDIMIENTO);

    assert(registrarHundimientoIA(
        &ia, &informacion) == 1);

    assert(ia.memoria[3][7] == IA_HUNDIDO);
    assert(ia.memoria[4][7] == IA_HUNDIDO);

    assert(ia.estado == IA_BUSQUEDA);
    assert(ia.barcosHundidos == 1);

    printf("[OK] Memoria de hundimiento vertical.\n");
}

static void testMemoriaBarcosAdyacentes(void)
{
    InteligenciaArtificial ia;

    CoordenadaIA impacto1 = {0, 0};
    CoordenadaIA impacto2 = {0, 1};
    CoordenadaIA otroBarco = {1, 0};

    InformacionHundimiento informacion =
    {
        0, 0, 2, HORIZONTAL
    };

    inicializarIA(&ia, IA_DIFICIL);

    registrarResultadoIA(
        &ia, otroBarco, RESULTADO_IMPACTO);

    registrarResultadoIA(
        &ia, impacto1, RESULTADO_IMPACTO);

    registrarResultadoIA(
        &ia, impacto2, RESULTADO_HUNDIMIENTO);

    assert(registrarHundimientoIA(
        &ia, &informacion) == 1);

    assert(ia.memoria[0][0] == IA_HUNDIDO);
    assert(ia.memoria[0][1] == IA_HUNDIDO);

    assert(ia.memoria[1][0] == IA_IMPACTO);
    assert(ia.memoria[1][1] == IA_DESCONOCIDA);

    assert(ia.estado == IA_PERSECUCION);
    assert(ia.barcosHundidos == 1);

    printf("[OK] Conservacion de impactos adyacentes.\n");
}

static void testInformacionHundimientoInvalida(void)
{
    InteligenciaArtificial ia;
    CoordenadaIA impacto = {0, 0};
    CoordenadaIA hundimiento = {0, 1};

    InformacionHundimiento informacion =
    {
        0, 0, 2, HORIZONTAL
    };

    inicializarIA(&ia, IA_NORMAL);

    registrarResultadoIA(
        &ia, impacto, RESULTADO_IMPACTO);

    /* No existe un hundimiento confirmado. */

    assert(registrarHundimientoIA(
        &ia, &informacion) == 0);

    registrarResultadoIA(
        &ia, hundimiento, RESULTADO_HUNDIMIENTO);

    /* Longitud invalida. */

    informacion.longitud = 5;

    assert(registrarHundimientoIA(
        &ia, &informacion) == 0);

    /* Coordenadas fuera del tablero. */

    informacion.longitud = 2;
    informacion.fila = -1;

    assert(registrarHundimientoIA(
        &ia, &informacion) == 0);

    informacion.fila = 11;
    informacion.columna = 11;

    assert(registrarHundimientoIA(
        &ia, &informacion) == 0);

    /* Orientacion invalida. */

    informacion.fila = 0;
    informacion.columna = 0;
    informacion.orientacion = (Orientacion)99;

    assert(registrarHundimientoIA(
        &ia, &informacion) == 0);

    /* Incluye una casilla no alcanzada. */

    informacion.orientacion = HORIZONTAL;
    informacion.longitud = 3;

    assert(registrarHundimientoIA(
        &ia, &informacion) == 0);

    /* Punteros nulos. */

    assert(registrarHundimientoIA(
        NULL, &informacion) == 0);

    assert(registrarHundimientoIA(
        &ia, NULL) == 0);

    /* La memoria debe permanecer intacta. */

    assert(ia.memoria[0][0] == IA_IMPACTO);
    assert(ia.memoria[0][1] == IA_HUNDIDO);
    assert(ia.memoria[0][2] == IA_DESCONOCIDA);

    assert(ia.disparos == 2);
    assert(ia.aciertos == 2);
    assert(ia.barcosHundidos == 1);

    printf("[OK] Rechazo de informacion invalida.\n");
}

/* SIMULACIONES DE COMBATE */

static void simularCombate(DificultadIA dificultad)
{
    InteligenciaArtificial ia;
    Tablero tablero;
    CoordenadaIA objetivo;
    ResultadoDisparo resultado;
    InformacionHundimiento informacion;

    int disparos = 0;

    inicializarIA(&ia, dificultad);

    inicializarTablero(&tablero);
    colocarBarcosAleatoriamente(&tablero);

    while (!comprobarVictoria(&tablero))
    {
        assert(disparos < TAM_TABLERO * TAM_TABLERO);

        assert(seleccionarDisparoIA(
            &ia, &objetivo) == 1);

        assert(coordenadasValidas(
            objetivo.fila, objetivo.columna));

        resultado = realizarDisparo(
            &tablero,
            objetivo.fila,
            objetivo.columna);

        assert(resultado != DISPARO_INVALIDO);

        registrarResultadoIA(
            &ia, objetivo, resultado);

        if (resultado == RESULTADO_HUNDIMIENTO)
        {
            assert(obtenerInformacionHundimiento(
                &tablero,
                objetivo.fila,
                objetivo.columna,
                &informacion) == 1);

            assert(registrarHundimientoIA(
                &ia, &informacion) == 1);
        }

        disparos++;
    }

    assert(comprobarVictoria(&tablero) == 1);
    assert(ia.barcosHundidos == NUM_BARCOS);
    assert(ia.aciertos == 16);
    assert(ia.disparos == disparos);
    assert(ia.disparos == ia.aciertos + ia.fallos);
    assert(ia.estado == IA_BUSQUEDA);

    assert(disparos <= TAM_TABLERO * TAM_TABLERO);
}

static void testSimulacionFacil(void)
{
    int i;

    srand(12345);

    for (i = 0; i < 100; i++)
    {
        simularCombate(IA_FACIL);
    }

    printf("[OK] 100 simulaciones de dificultad facil.\n");
}

static void testSimulacionNormal(void)
{
    int i;

    srand(12345);

    for (i = 0; i < 100; i++)
    {
        simularCombate(IA_NORMAL);
    }

    printf("[OK] 100 simulaciones de dificultad normal.\n");
}

static void testSimulacionDificil(void)
{
    int i;

    srand(12345);

    for (i = 0; i < 100; i++)
    {
        simularCombate(IA_DIFICIL);
    }

    printf("[OK] 100 simulaciones de dificultad dificil.\n");
}

/* PROGRAMA PRINCIPAL DE PRUEBAS */

int main(void)
{
    srand(12345);

    printf("\n==================================\n");
    printf("          PRUEBAS DE IA\n");
    printf("==================================\n\n");

    testInicializacionIA();
    testMemoriaInicial();
    testEstadisticasIniciales();

    testDisparoFacilValido();
    testDisparosNoRepetidos();
    testTableroAgotado();
    testUltimaCasillaDisponible();
    testSeleccionInvalida();

    testRegistrarAgua();
    testRegistrarImpacto();
    testRegistrarHundimiento();
    testRegistroRepetido();
    testRegistroInvalido();

    testPersecucionNormal();
    testPersecucionEnEsquina();

    testBusquedaDamero();
    testOrientacionHorizontal();
    testOrientacionVertical();

    testMemoriaHundimientoHorizontal();
    testMemoriaHundimientoVertical();
    testMemoriaBarcosAdyacentes();
    testInformacionHundimientoInvalida();

    testSimulacionFacil();
    testSimulacionNormal();
    testSimulacionDificil();

    printf("\n==================================\n");
    printf("     25/25 PRUEBAS SUPERADAS\n");
    printf("     300 COMBATES SIMULADOS\n");
    printf("==================================\n");

    return 0;
}
