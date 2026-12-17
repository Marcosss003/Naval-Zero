
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "core/partida.h"

void probarInicializacionJugador(void)
{
    Jugador jugador;

    inicializarJugador(&jugador, 1);

    assert(jugador.id == 1);
    assert(jugador.disparos == 0);
    assert(jugador.aciertos == 0);
    assert(jugador.fallos == 0);

    assert(jugador.tablero.casillas[0][0].idBarco
           == SIN_BARCO);

    printf("[OK] Inicializacion del jugador\n");
}

void probarInicializacionPartida(void)
{
    Partida partida;

    inicializarPartida(&partida);

    assert(partida.jugadores[0].id == 1);
    assert(partida.jugadores[1].id == 2);

    assert(partida.turnoActual == 0);
    assert(partida.ganador == SIN_GANADOR);
    assert(partida.finalizada == 0);

    printf("[OK] Inicializacion de la partida\n");
}

void probarCambioTurno(void)
{
    Partida partida;

    inicializarPartida(&partida);

    cambiarTurno(&partida);

    assert(partida.turnoActual == 1);

    cambiarTurno(&partida);

    assert(partida.turnoActual == 0);

    printf("[OK] Cambio de turno\n");
}

void probarDisparoInvalido(void)
{
    Partida partida;

    inicializarPartida(&partida);

    assert(procesarDisparo(&partida, -1, 0)
           == DISPARO_INVALIDO);

    assert(partida.turnoActual == 0);
    assert(partida.jugadores[0].disparos == 0);
    assert(partida.jugadores[0].aciertos == 0);
    assert(partida.jugadores[0].fallos == 0);

    printf("[OK] Disparo invalido sin perder turno\n");
}

void probarDisparoAgua(void)
{
    Partida partida;

    inicializarPartida(&partida);

    assert(procesarDisparo(&partida, 0, 0)
           == RESULTADO_AGUA);

    assert(partida.jugadores[0].disparos == 1);
    assert(partida.jugadores[0].fallos == 1);
    assert(partida.jugadores[0].aciertos == 0);

    assert(partida.turnoActual == 1);

    printf("[OK] Estadisticas de disparo al agua\n");
}

void probarDisparoImpacto(void)
{
    Partida partida;

    inicializarPartida(&partida);

    assert(colocarBarco(
        &partida.jugadores[1].tablero,
        0, 0, 0, HORIZONTAL) == 1);

    assert(procesarDisparo(&partida, 0, 0)
           == RESULTADO_IMPACTO);

    assert(partida.jugadores[0].disparos == 1);
    assert(partida.jugadores[0].aciertos == 1);
    assert(partida.jugadores[0].fallos == 0);

    assert(partida.turnoActual == 1);

    printf("[OK] Estadisticas de impacto\n");
}

void probarDisparoRepetido(void)
{
    Partida partida;

    inicializarPartida(&partida);

    assert(procesarDisparo(&partida, 0, 0)
           == RESULTADO_AGUA);

    assert(procesarDisparo(&partida, 1, 1)
           == RESULTADO_AGUA);

    assert(partida.turnoActual == 0);

    assert(procesarDisparo(&partida, 0, 0)
           == DISPARO_INVALIDO);

    assert(partida.turnoActual == 0);
    assert(partida.jugadores[0].disparos == 1);
    assert(partida.jugadores[0].fallos == 1);

    printf("[OK] Disparo repetido sin perder turno\n");
}

void probarIndependenciaJugadores(void)
{
    Partida partida;

    inicializarPartida(&partida);

    assert(procesarDisparo(&partida, 0, 0)
           == RESULTADO_AGUA);

    assert(partida.jugadores[0].tablero
           .casillas[0][0].disparada == 0);

    assert(partida.jugadores[1].tablero
           .casillas[0][0].disparada == 1);

    assert(partida.jugadores[0].disparos == 1);
    assert(partida.jugadores[1].disparos == 0);

    printf("[OK] Independencia entre jugadores\n");
}

void probarVictoriaJugador(int ganadorEsperado)
{
    Partida partida;

    int fila;
    int columna;
    int disparosEnemigos = 0;
    int impactos = 0;
    int defensor = 1 - ganadorEsperado;

    ResultadoDisparo resultado;

    inicializarPartida(&partida);

    colocarBarcosAleatoriamente(
        &partida.jugadores[defensor].tablero);

    if (ganadorEsperado == 1)
    {
        assert(procesarDisparo(&partida, 0, 0)
               == RESULTADO_AGUA);

        disparosEnemigos++;
    }

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (partida.jugadores[defensor].tablero
                .casillas[fila][columna].idBarco
                != SIN_BARCO)
            {
                assert(partida.turnoActual
                       == ganadorEsperado);

                resultado = procesarDisparo(
                    &partida, fila, columna);

                assert(resultado == RESULTADO_IMPACTO ||
                       resultado == RESULTADO_HUNDIMIENTO);

                impactos++;

                if (impactos < 16)
                {
                    assert(partida.finalizada == 0);
                    assert(partida.ganador == SIN_GANADOR);
                }

                if (!partida.finalizada)
                {
                    assert(procesarDisparo(
                        &partida,
                        disparosEnemigos / TAM_TABLERO,
                        disparosEnemigos % TAM_TABLERO)
                        == RESULTADO_AGUA);

                    disparosEnemigos++;
                }
            }
        }
    }

    assert(impactos == 16);
    assert(partida.finalizada == 1);
    assert(partida.ganador == ganadorEsperado);
    assert(partida.turnoActual == ganadorEsperado);

    assert(partida.jugadores[ganadorEsperado].disparos
           == 16);

    assert(partida.jugadores[ganadorEsperado].aciertos
           == 16);

    assert(partida.jugadores[ganadorEsperado].fallos
           == 0);

    assert(contarBarcosHundidos(
        &partida.jugadores[defensor].tablero)
        == NUM_BARCOS);

    printf("[OK] Victoria del jugador %d\n",
           ganadorEsperado + 1);
}

void probarPartidaFinalizada(void)
{
    Partida partida;

    inicializarPartida(&partida);

    partida.finalizada = 1;
    partida.ganador = 0;

    assert(procesarDisparo(&partida, 0, 0)
           == DISPARO_INVALIDO);

    assert(partida.jugadores[0].disparos == 0);

    assert(partida.jugadores[1].tablero
           .casillas[0][0].disparada == 0);

    cambiarTurno(&partida);

    assert(partida.turnoActual == 0);
    assert(partida.ganador == 0);

    printf("[OK] Bloqueo de partida finalizada\n");
}

int main(void)
{
    printf("\nNAVAL ZERO - UNIT TESTS\n");
    printf("Modulo: Partida\n\n");

    srand(12345);

    probarInicializacionJugador();
    probarInicializacionPartida();
    probarCambioTurno();
    probarDisparoInvalido();
    probarDisparoAgua();
    probarDisparoImpacto();
    probarDisparoRepetido();
    probarIndependenciaJugadores();
    probarVictoriaJugador(0);
    probarVictoriaJugador(1);
    probarPartidaFinalizada();

    printf("\nTodas las pruebas superadas.\n");

    return 0;
}
