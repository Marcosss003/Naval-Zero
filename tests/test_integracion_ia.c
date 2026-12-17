
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "core/partida.h"
#include "ai/ia.h"
#include "core/combate.h"
#include "core/tablero.h"

static void prepararPartidaIA(
    Partida *partida,
    DificultadIA dificultad)
{
    inicializarPartida(partida);

    configurarModoPartida(
        partida, MODO_PVE, dificultad);

    colocarBarcosAleatoriamente(
        &partida->jugadores[0].tablero);

    colocarBarcosAleatoriamente(
        &partida->jugadores[1].tablero);

    partida->turnoActual = 1;
}

/* PRUEBA 87 */

static void testModoPVP(void)
{
    Partida partida;

    inicializarPartida(&partida);

    assert(partida.modo == MODO_PVP);

    assert(partida.jugadores[0].tipo
           == JUGADOR_HUMANO);

    assert(partida.jugadores[1].tipo
           == JUGADOR_HUMANO);
}

/* PRUEBA 88 */

static void testModoPVEFacil(void)
{
    Partida partida;

    inicializarPartida(&partida);

    configurarModoPartida(
        &partida, MODO_PVE, IA_FACIL);

    assert(partida.modo == MODO_PVE);

    assert(partida.jugadores[0].tipo
           == JUGADOR_HUMANO);

    assert(partida.jugadores[1].tipo
           == JUGADOR_IA);

    assert(partida.ia.dificultad == IA_FACIL);
}

/* PRUEBA 89 */

static void testModoPVENormal(void)
{
    Partida partida;

    inicializarPartida(&partida);

    configurarModoPartida(
        &partida, MODO_PVE, IA_NORMAL);

    assert(partida.modo == MODO_PVE);

    assert(partida.jugadores[1].tipo
           == JUGADOR_IA);

    assert(partida.ia.dificultad == IA_NORMAL);
}

/* PRUEBA 90 */

static void testModoPVEDificil(void)
{
    Partida partida;

    inicializarPartida(&partida);

    configurarModoPartida(
        &partida, MODO_PVE, IA_DIFICIL);

    assert(partida.modo == MODO_PVE);

    assert(partida.jugadores[1].tipo
           == JUGADOR_IA);

    assert(partida.ia.dificultad == IA_DIFICIL);
}

/* PRUEBA 91 */

static void testRechazarIAEnPVP(void)
{
    Partida partida;
    CoordenadaIA objetivo;

    inicializarPartida(&partida);

    partida.turnoActual = 1;

    assert(ejecutarTurnoIA(&partida, &objetivo)
           == DISPARO_INVALIDO);

    assert(partida.ia.disparos == 0);
    assert(partida.turnoActual == 1);
}

/* PRUEBA 92 */

static void testRechazarIATurnoHumano(void)
{
    Partida partida;
    CoordenadaIA objetivo;

    prepararPartidaIA(&partida, IA_NORMAL);

    partida.turnoActual = 0;

    assert(ejecutarTurnoIA(&partida, &objetivo)
           == DISPARO_INVALIDO);

    assert(partida.ia.disparos == 0);
    assert(partida.turnoActual == 0);
}

/* PRUEBA 93 */

static void testRechazarIAPartidaFinalizada(void)
{
    Partida partida;
    CoordenadaIA objetivo;

    prepararPartidaIA(&partida, IA_DIFICIL);

    partida.finalizada = 1;

    assert(ejecutarTurnoIA(&partida, &objetivo)
           == DISPARO_INVALIDO);

    assert(partida.ia.disparos == 0);
}

/* PRUEBA 94 */

static void testPunterosNulos(void)
{
    Partida partida;
    CoordenadaIA objetivo;

    prepararPartidaIA(&partida, IA_NORMAL);

    assert(ejecutarTurnoIA(NULL, &objetivo)
           == DISPARO_INVALIDO);

    assert(ejecutarTurnoIA(&partida, NULL)
           == DISPARO_INVALIDO);

    assert(ejecutarTurnoIA(NULL, NULL)
           == DISPARO_INVALIDO);

    assert(partida.ia.disparos == 0);
}

/* PRUEBA 95 */

static void testDisparoIA(void)
{
    Partida partida;
    CoordenadaIA objetivo;
    ResultadoDisparo resultado;

    prepararPartidaIA(&partida, IA_FACIL);

    resultado = ejecutarTurnoIA(
        &partida, &objetivo);

    assert(resultado != DISPARO_INVALIDO);

    assert(coordenadasValidas(
        objetivo.fila, objetivo.columna));

    assert(partida.jugadores[0].tablero
           .casillas[objetivo.fila]
                    [objetivo.columna].disparada == 1);

    assert(partida.jugadores[1].tablero
           .casillas[objetivo.fila]
                    [objetivo.columna].disparada == 0);

    assert(partida.turnoActual == 0);
}

/* PRUEBA 96 */

static void testEstadisticasIA(void)
{
    Partida partida;
    CoordenadaIA objetivo;
    ResultadoDisparo resultado;

    prepararPartidaIA(&partida, IA_NORMAL);

    resultado = ejecutarTurnoIA(
        &partida, &objetivo);

    assert(resultado != DISPARO_INVALIDO);

    assert(partida.ia.disparos == 1);

    assert(partida.jugadores[1].disparos == 1);

    assert(partida.jugadores[0].disparos == 0);

    assert(partida.ia.aciertos
           == partida.jugadores[1].aciertos);

    assert(partida.ia.fallos
           == partida.jugadores[1].fallos);

    assert(partida.ia.aciertos
           + partida.ia.fallos == 1);

    if (resultado == RESULTADO_AGUA)
    {
        assert(partida.ia.fallos == 1);
        assert(partida.ia.aciertos == 0);
    }
    else
    {
        assert(partida.ia.aciertos == 1);
        assert(partida.ia.fallos == 0);
    }
}

/* PRUEBA 97 */

static void testMemoriaIA(void)
{
    Partida partida;
    CoordenadaIA objetivo;
    ResultadoDisparo resultado;

    CasillaIA estadoEsperado;

    prepararPartidaIA(&partida, IA_DIFICIL);

    resultado = ejecutarTurnoIA(
        &partida, &objetivo);

    assert(resultado != DISPARO_INVALIDO);

    switch (resultado)
    {
        case RESULTADO_AGUA:
            estadoEsperado = IA_AGUA;
            break;

        case RESULTADO_IMPACTO:
            estadoEsperado = IA_IMPACTO;
            break;

        case RESULTADO_HUNDIMIENTO:
            estadoEsperado = IA_HUNDIDO;
            break;

        default:
            assert(0);
            return;
    }

    assert(partida.ia.memoria
           [objetivo.fila][objetivo.columna]
           == estadoEsperado);
}

/* PRUEBA 98 */

static void testHundimientoCompletoIA(void)
{
    Partida partida;
    CoordenadaIA objetivo;
    CoordenadaIA primerImpacto;

    ResultadoDisparo resultado;

    int fila;
    int columna;

    inicializarPartida(&partida);

    configurarModoPartida(
        &partida, MODO_PVE, IA_DIFICIL);

    assert(colocarBarco(
        &partida.jugadores[0].tablero,
        3, 5, 5, HORIZONTAL));

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0;
             columna < TAM_TABLERO;
             columna++)
        {
            if (fila == 5
                && (columna == 5 || columna == 6))
            {
                continue;
            }

            resultado = realizarDisparo(
                &partida.jugadores[0].tablero,
                fila, columna);

            assert(resultado == RESULTADO_AGUA);

            objetivo.fila = fila;
            objetivo.columna = columna;

            registrarResultadoIA(
                &partida.ia, objetivo, resultado);

            partida.jugadores[1].disparos++;
            partida.jugadores[1].fallos++;
        }
    }

    primerImpacto.fila = 5;
    primerImpacto.columna = 5;

    resultado = realizarDisparo(
        &partida.jugadores[0].tablero, 5, 5);

    assert(resultado == RESULTADO_IMPACTO);

    registrarResultadoIA(
        &partida.ia, primerImpacto, resultado);

    partida.jugadores[1].disparos++;
    partida.jugadores[1].aciertos++;

    partida.turnoActual = 1;

    resultado = ejecutarTurnoIA(
        &partida, &objetivo);

    assert(resultado == RESULTADO_HUNDIMIENTO);

    assert(objetivo.fila == 5);
    assert(objetivo.columna == 6);

    assert(partida.ia.memoria[5][5]
           == IA_HUNDIDO);

    assert(partida.ia.memoria[5][6]
           == IA_HUNDIDO);

    assert(partida.ia.barcosHundidos == 1);

    assert(partida.ia.estado == IA_BUSQUEDA);

    assert(estaHundido(
        &partida.jugadores[0].tablero.barcos[3]));
}

/* PRUEBA 99 */

static void testVictoriaIA(void)
{
    Partida partida;
    CoordenadaIA objetivo;
    ResultadoDisparo resultado;

    int disparos = 0;

    prepararPartidaIA(&partida, IA_DIFICIL);

    while (!partida.finalizada
           && disparos < TAM_TABLERO * TAM_TABLERO)
    {
        partida.turnoActual = 1;

        resultado = ejecutarTurnoIA(
            &partida, &objetivo);

        assert(resultado != DISPARO_INVALIDO);

        disparos++;
    }

    assert(partida.finalizada == 1);

    assert(partida.ganador == 1);

    assert(partida.ia.barcosHundidos
           == NUM_BARCOS);

    assert(partida.ia.aciertos == 16);

    assert(partida.ia.disparos == disparos);

    assert(partida.jugadores[1].disparos
           == disparos);

    assert(comprobarVictoria(
        &partida.jugadores[0].tablero));

    assert(disparos <= TAM_TABLERO * TAM_TABLERO);
}

/* PRUEBA 100 */

static void testIndependenciaPartidas(void)
{
    Partida primera;
    Partida segunda;

    CoordenadaIA objetivo;
    ResultadoDisparo resultado;

    int fila;
    int columna;

    prepararPartidaIA(&primera, IA_DIFICIL);
    prepararPartidaIA(&segunda, IA_FACIL);

    resultado = ejecutarTurnoIA(
        &primera, &objetivo);

    assert(resultado != DISPARO_INVALIDO);

    assert(primera.ia.disparos == 1);

    assert(segunda.ia.disparos == 0);
    assert(segunda.ia.aciertos == 0);
    assert(segunda.ia.fallos == 0);

    assert(primera.ia.dificultad == IA_DIFICIL);
    assert(segunda.ia.dificultad == IA_FACIL);

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0;
             columna < TAM_TABLERO;
             columna++)
        {
            assert(segunda.ia.memoria[fila][columna]
                   == IA_DESCONOCIDA);

            assert(segunda.jugadores[0].tablero
                   .casillas[fila][columna].disparada
                   == 0);
        }
    }
}

int main(void)
{
    srand(12345);

    printf("\n==========================================\n");
    printf("      NAVAL ZERO - INTEGRACION IA\n");
    printf("==========================================\n\n");

    testModoPVP();
    printf("[OK] 87 - Inicializacion PvP\n");

    testModoPVEFacil();
    printf("[OK] 88 - Configuracion PvE facil\n");

    testModoPVENormal();
    printf("[OK] 89 - Configuracion PvE normal\n");

    testModoPVEDificil();
    printf("[OK] 90 - Configuracion PvE dificil\n");

    testRechazarIAEnPVP();
    printf("[OK] 91 - Rechazar IA en PvP\n");

    testRechazarIATurnoHumano();
    printf("[OK] 92 - Rechazar IA en turno humano\n");

    testRechazarIAPartidaFinalizada();
    printf("[OK] 93 - Rechazar IA en partida finalizada\n");

    testPunterosNulos();
    printf("[OK] 94 - Validacion de punteros nulos\n");

    testDisparoIA();
    printf("[OK] 95 - Ejecucion de disparo IA\n");

    testEstadisticasIA();
    printf("[OK] 96 - Actualizacion de estadisticas\n");

    testMemoriaIA();
    printf("[OK] 97 - Actualizacion de memoria\n");

    testHundimientoCompletoIA();
    printf("[OK] 98 - Registro completo de hundimiento\n");

    testVictoriaIA();
    printf("[OK] 99 - Victoria del ordenador\n");

    testIndependenciaPartidas();
    printf("[OK] 100 - Independencia entre partidas\n");

    printf("\n==========================================\n");
    printf(" RESULTADO: 14/14 PRUEBAS SUPERADAS\n");
    printf("==========================================\n");

    return 0;
}
