
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "partida.h"
#include "colocacion.h"

void inicializarJugador(Jugador *jugador, int id)
{
    jugador->id = id;
    jugador->disparos = 0;
    jugador->aciertos = 0;
    jugador->fallos = 0;

    inicializarTablero(&jugador->tablero);
}

void inicializarPartida(Partida *partida)
{
    int i;

    for (i = 0; i < NUM_JUGADORES; i++)
    {
        inicializarJugador(&partida->jugadores[i], i + 1);
    }

    partida->turnoActual = 0;
    partida->ganador = SIN_GANADOR;
    partida->finalizada = 0;
}

void cambiarTurno(Partida *partida)
{
    if (!partida->finalizada)
    {
        partida->turnoActual = 1 - partida->turnoActual;
    }
}

ResultadoDisparo procesarDisparo(Partida *partida,
                               int fila, int columna)
{
    Jugador *atacante;
    Jugador *defensor;
    ResultadoDisparo resultado;

    if (partida->finalizada)
    {
        return DISPARO_INVALIDO;
    }

    atacante = &partida->jugadores[partida->turnoActual];

    defensor = &partida->jugadores[1 - partida->turnoActual];

    resultado = realizarDisparo(&defensor->tablero,
                               fila, columna);

    if (resultado == DISPARO_INVALIDO)
    {
        return DISPARO_INVALIDO;
    }

    atacante->disparos++;

    if (resultado == RESULTADO_AGUA)
    {
        atacante->fallos++;
    }
    else
    {
        atacante->aciertos++;
    }

    if (comprobarVictoria(&defensor->tablero))
    {
        partida->ganador = partida->turnoActual;
        partida->finalizada = 1;
    }
    else
    {
        cambiarTurno(partida);
    }

    return resultado;
}

void mostrarEstadisticas(const Partida *partida)
{
    int i;
    float precision;
    const Jugador *jugador;

    printf("\n==================================\n");
    printf("       ESTADISTICAS FINALES\n");
    printf("==================================\n");

    for (i = 0; i < NUM_JUGADORES; i++)
    {
        jugador = &partida->jugadores[i];

        precision = 0.0f;

        if (jugador->disparos > 0)
        {
            precision = 100.0f * jugador->aciertos
                        / jugador->disparos;
        }

        printf("\nJUGADOR %d\n", jugador->id);
        printf("----------------------------------\n");

        printf("Disparos: %d\n", jugador->disparos);
        printf("Aciertos: %d\n", jugador->aciertos);
        printf("Fallos: %d\n", jugador->fallos);
        printf("Precision: %.2f%%\n", precision);

        printf("Barcos enemigos hundidos: %d/%d\n",
               contarBarcosHundidos(
                   &partida->jugadores[1 - i].tablero),
               NUM_BARCOS);
    }
}

static void mostrarResultadoDisparo(ResultadoDisparo resultado)
{
    switch (resultado)
    {
        case RESULTADO_AGUA:
            printf("\nAGUA. Disparo fallido.\n");
            break;

        case RESULTADO_IMPACTO:
            printf("\nIMPACTO. Embarcacion alcanzada.\n");
            break;

        case RESULTADO_HUNDIMIENTO:
            printf("\nHUNDIMIENTO. Embarcacion destruida.\n");
            break;

        case DISPARO_INVALIDO:
            printf("\nDisparo no valido. Intentalo de nuevo.\n");
            break;
    }
}

static void esperarEnter(void)
{
    int caracter;

    while ((caracter = getchar()) != '\n' &&
           caracter != EOF)
    {
    }
}

void iniciarPartida(void)
{
    Partida partida;
    Jugador *atacante;
    Jugador *defensor;
    ResultadoDisparo resultado;

    int i;
    int fila;
    int columna;

    static int semillaInicializada = 0;

    if (!semillaInicializada)
    {
        srand((unsigned int)time(NULL));
        semillaInicializada = 1;
    }

    inicializarPartida(&partida);

    printf("\n==================================\n");
    printf("          NUEVA PARTIDA\n");
    printf("==================================\n");

    for (i = 0; i < NUM_JUGADORES; i++)
    {
        system("cls");

        printf("\nDESPLIEGUE DEL JUGADOR %d\n", i + 1);

        if (!prepararFlota(&partida.jugadores[i].tablero))
        {
            printf("\nPartida cancelada.\n");
            return;
        }

        printf("\nPulsa ENTER para continuar...");
        esperarEnter();
    }

    while (!partida.finalizada)
    {
        atacante = &partida.jugadores[partida.turnoActual];

        defensor = &partida.jugadores[1 - partida.turnoActual];

        system("cls");

        printf("\n==================================\n");
        printf("       TURNO DEL JUGADOR %d\n",
               atacante->id);
        printf("==================================\n");

        printf("\nPulsa ENTER cuando estes preparado...");
        esperarEnter();

        printf("\nTU FLOTA\n");
        mostrarTablero(&atacante->tablero);

        printf("\nRADAR ENEMIGO\n");
        mostrarTableroEnemigo(&defensor->tablero);

        printf("\nBarcos enemigos hundidos: %d/%d\n",
               contarBarcosHundidos(&defensor->tablero),
               NUM_BARCOS);

        do
        {
            printf("\nSelecciona tu objetivo.\n");

            if (!leerCoordenadas(&fila, &columna))
            {
                printf("\nPartida cancelada.\n");
                return;
            }

            resultado = procesarDisparo(&partida,
                                       fila, columna);

            mostrarResultadoDisparo(resultado);

        } while (resultado == DISPARO_INVALIDO);

        printf("\nRADAR ENEMIGO ACTUALIZADO\n");
        mostrarTableroEnemigo(&defensor->tablero);

        printf("\nPulsa ENTER para continuar...");
        esperarEnter();
    }

    system("cls");

    printf("\n==================================\n");
    printf("             VICTORIA\n");
    printf("==================================\n");

    printf("\nEl jugador %d ha ganado la partida.\n",
           partida.jugadores[partida.ganador].id);

    mostrarEstadisticas(&partida);

    printf("\nPulsa ENTER para volver al menu principal...");
    esperarEnter();
}
