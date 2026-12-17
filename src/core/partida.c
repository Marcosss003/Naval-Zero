
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "core/partida.h"
#include "core/colocacion.h"

void inicializarJugador(Jugador *jugador, int id)
{
    jugador->id = id;
    jugador->tipo = JUGADOR_HUMANO;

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
        inicializarJugador(
            &partida->jugadores[i], i + 1);
    }

    partida->modo = MODO_PVP;

    inicializarIA(&partida->ia, IA_NORMAL);

    partida->turnoActual = 0;
    partida->ganador = SIN_GANADOR;
    partida->finalizada = 0;
}

void configurarModoPartida(
    Partida *partida,
    ModoJuego modo,
    DificultadIA dificultad)
{
    partida->modo = modo;

    partida->jugadores[0].tipo = JUGADOR_HUMANO;

    if (modo == MODO_PVE)
    {
        partida->jugadores[1].tipo = JUGADOR_IA;
    }
    else
    {
        partida->jugadores[1].tipo = JUGADOR_HUMANO;
    }

    inicializarIA(&partida->ia, dificultad);
}

void cambiarTurno(Partida *partida)
{
    if (!partida->finalizada)
    {
        partida->turnoActual =
            1 - partida->turnoActual;
    }
}

ResultadoDisparo procesarDisparo(
    Partida *partida,
    int fila,
    int columna)
{
    Jugador *atacante;
    Jugador *defensor;

    ResultadoDisparo resultado;

    if (partida->finalizada)
    {
        return DISPARO_INVALIDO;
    }

    atacante =
        &partida->jugadores[partida->turnoActual];

    defensor =
        &partida->jugadores[1 - partida->turnoActual];

    resultado = realizarDisparo(
        &defensor->tablero, fila, columna);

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

ResultadoDisparo ejecutarTurnoIA(
    Partida *partida,
    CoordenadaIA *objetivo)
{
    Jugador *defensor;

    ResultadoDisparo resultado;

    InformacionHundimiento informacion;

    if (partida == NULL || objetivo == NULL)
    {
        return DISPARO_INVALIDO;
    }

    if (partida->finalizada)
    {
        return DISPARO_INVALIDO;
    }

    if (partida->modo != MODO_PVE)
    {
        return DISPARO_INVALIDO;
    }

    if (partida->jugadores[partida->turnoActual].tipo
        != JUGADOR_IA)
    {
        return DISPARO_INVALIDO;
    }

    if (!seleccionarDisparoIA(
        &partida->ia, objetivo))
    {
        return DISPARO_INVALIDO;
    }

    defensor =
        &partida->jugadores[1 - partida->turnoActual];

    resultado = procesarDisparo(
        partida,
        objetivo->fila,
        objetivo->columna);

    if (resultado == DISPARO_INVALIDO)
    {
        return DISPARO_INVALIDO;
    }

    registrarResultadoIA(
        &partida->ia,
        *objetivo,
        resultado);

    if (resultado == RESULTADO_HUNDIMIENTO)
    {
        if (obtenerInformacionHundimiento(
            &defensor->tablero,
            objetivo->fila,
            objetivo->columna,
            &informacion))
        {
            if (!registrarHundimientoIA(
                &partida->ia, &informacion))
            {
                fprintf(stderr,
                    "\n[ERROR] Memoria de IA inconsistente.\n");
            }
        }
        else
        {
            fprintf(stderr,
                "\n[ERROR] Informacion de hundimiento no disponible.\n");
        }
    }

    return resultado;
}

static const char *obtenerNombreDificultad(
    DificultadIA dificultad)
{
    switch (dificultad)
    {
        case IA_FACIL:
            return "FACIL";

        case IA_NORMAL:
            return "NORMAL";

        case IA_DIFICIL:
            return "DIFICIL";

        default:
            return "DESCONOCIDA";
    }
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
            precision =
                100.0f * jugador->aciertos
                / jugador->disparos;
        }

        if (jugador->tipo == JUGADOR_IA)
        {
            printf("\nORDENADOR (%s)\n",
                obtenerNombreDificultad(
                    partida->ia.dificultad));
        }
        else
        {
            printf("\nJUGADOR %d\n", jugador->id);
        }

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

static void mostrarResultadoDisparo(
    ResultadoDisparo resultado)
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

    while ((caracter = getchar()) != '\n'
           && caracter != EOF)
    {
    }
}

static int leerOpcionPartida(void)
{
    char entrada[32];

    int caracter;

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
    {
        return -1;
    }

    if (strchr(entrada, '\n') == NULL)
    {
        if (!feof(stdin))
        {
            while ((caracter = getchar()) != '\n'
                   && caracter != EOF)
            {
            }

            return 0;
        }
    }

    entrada[strcspn(entrada, "\r\n")] = '\0';

    if (strcmp(entrada, "1") == 0)
    {
        return 1;
    }

    if (strcmp(entrada, "2") == 0)
    {
        return 2;
    }

    if (strcmp(entrada, "3") == 0)
    {
        return 3;
    }

    if (strcmp(entrada, "4") == 0)
    {
        return 4;
    }

    return 0;
}

static int seleccionarModoJuego(ModoJuego *modo)
{
    int opcion;

    while (1)
    {
        system("cls");

        printf("\n==================================\n");
        printf("          MODO DE JUEGO\n");
        printf("==================================\n");

        printf("\n[1] Jugador vs Jugador\n");
        printf("[2] Jugador vs Ordenador\n");
        printf("[3] Volver al menu principal\n");

        printf("\nSelecciona una opcion: ");

        opcion = leerOpcionPartida();

        switch (opcion)
        {
            case 1:

                *modo = MODO_PVP;

                return 1;

            case 2:

                *modo = MODO_PVE;

                return 1;

            case 3:
            case -1:

                return 0;

            default:

                printf("\nOpcion no valida.\n");
                printf("Pulsa ENTER para continuar...");
                esperarEnter();

                break;
        }
    }
}

static int seleccionarDificultadIA(
    DificultadIA *dificultad)
{
    int opcion;

    while (1)
    {
        system("cls");

        printf("\n==================================\n");
        printf("        NIVEL DE DIFICULTAD\n");
        printf("==================================\n");

        printf("\n[1] Facil\n");
        printf("[2] Normal\n");
        printf("[3] Dificil\n");
        printf("[4] Volver\n");

        printf("\nSelecciona una dificultad: ");

        opcion = leerOpcionPartida();

        switch (opcion)
        {
            case 1:

                *dificultad = IA_FACIL;

                return 1;

            case 2:

                *dificultad = IA_NORMAL;

                return 1;

            case 3:

                *dificultad = IA_DIFICIL;

                return 1;

            case 4:
            case -1:

                return 0;

            default:

                printf("\nOpcion no valida.\n");
                printf("Pulsa ENTER para continuar...");
                esperarEnter();

                break;
        }
    }
}

static int prepararFlotasPartida(Partida *partida)
{
    int i;

    Jugador *jugador;

    for (i = 0; i < NUM_JUGADORES; i++)
    {
        jugador = &partida->jugadores[i];

        system("cls");

        if (jugador->tipo == JUGADOR_IA)
        {
            colocarBarcosAleatoriamente(
                &jugador->tablero);

            printf("\n==================================\n");
            printf("        FLOTA DEL ORDENADOR\n");
            printf("==================================\n");

            printf("\nFlota enemiga desplegada.\n");
            printf("Dificultad: %s\n",
                obtenerNombreDificultad(
                    partida->ia.dificultad));

            printf("\nPulsa ENTER para continuar...");
            esperarEnter();
        }
        else
        {
            printf("\nDESPLIEGUE DEL JUGADOR %d\n",
                jugador->id);

            if (!prepararFlota(&jugador->tablero))
            {
                return 0;
            }

            printf("\nPulsa ENTER para continuar...");
            esperarEnter();
        }
    }

    return 1;
}

static int ejecutarTurnoHumano(Partida *partida)
{
    Jugador *atacante;
    Jugador *defensor;

    ResultadoDisparo resultado;

    int fila;
    int columna;

    atacante =
        &partida->jugadores[partida->turnoActual];

    defensor =
        &partida->jugadores[1 - partida->turnoActual];

    system("cls");

    printf("\n==================================\n");
    printf("       TURNO DEL JUGADOR %d\n",
        atacante->id);
    printf("==================================\n");

    if (partida->modo == MODO_PVP)
    {
        printf("\nPulsa ENTER cuando estes preparado...");
        esperarEnter();
    }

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
            return 0;
        }

        resultado = procesarDisparo(
            partida, fila, columna);

        mostrarResultadoDisparo(resultado);

    } while (resultado == DISPARO_INVALIDO);

    printf("\nRADAR ENEMIGO ACTUALIZADO\n");

    mostrarTableroEnemigo(&defensor->tablero);

    printf("\nPulsa ENTER para continuar...");
    esperarEnter();

    return 1;
}

static int mostrarTurnoOrdenador(Partida *partida)
{
    CoordenadaIA objetivo;

    ResultadoDisparo resultado;

    system("cls");

    printf("\n==================================\n");
    printf("        TURNO DEL ORDENADOR\n");
    printf("==================================\n");

    printf("\nDificultad: %s\n",
        obtenerNombreDificultad(
            partida->ia.dificultad));

    printf("\nEl ordenador selecciona su objetivo...\n");

    resultado = ejecutarTurnoIA(
        partida, &objetivo);

    if (resultado == DISPARO_INVALIDO)
    {
        printf("\nError durante el turno del ordenador.\n");

        return 0;
    }

    printf("\nEl ordenador dispara a %c%d.\n",
        'A' + objetivo.fila,
        objetivo.columna + 1);

    mostrarResultadoDisparo(resultado);

    printf("\nTU FLOTA ACTUALIZADA\n");

    mostrarTablero(&partida->jugadores[0].tablero);

    printf("\nPulsa ENTER para continuar...");
    esperarEnter();

    return 1;
}

static void mostrarResultadoFinal(
    const Partida *partida)
{
    system("cls");

    printf("\n==================================\n");

    if (partida->modo == MODO_PVE)
    {
        if (partida->ganador == 0)
        {
            printf("             VICTORIA\n");
            printf("==================================\n");

            printf("\nHas derrotado al ordenador.\n");
        }
        else
        {
            printf("             DERROTA\n");
            printf("==================================\n");

            printf("\nEl ordenador ha destruido tu flota.\n");
        }

        printf("\nDificultad: %s\n",
            obtenerNombreDificultad(
                partida->ia.dificultad));
    }
    else
    {
        printf("             VICTORIA\n");
        printf("==================================\n");

        printf("\nEl jugador %d ha ganado la partida.\n",
            partida->jugadores[partida->ganador].id);
    }

    mostrarEstadisticas(partida);

    printf("\nPulsa ENTER para volver al menu principal...");
    esperarEnter();
}

void iniciarPartida(void)
{
    Partida partida;

    ModoJuego modo;

    DificultadIA dificultad = IA_NORMAL;

    static int semillaInicializada = 0;

    if (!semillaInicializada)
    {
        srand((unsigned int)time(NULL));

        semillaInicializada = 1;
    }

    inicializarPartida(&partida);

    while (1)
    {
        if (!seleccionarModoJuego(&modo))
        {
            return;
        }

        if (modo == MODO_PVE)
        {
            if (!seleccionarDificultadIA(&dificultad))
            {
                if (feof(stdin))
                {
                    return;
                }

                continue;
            }
        }

        break;
    }

    configurarModoPartida(
        &partida, modo, dificultad);

    if (!prepararFlotasPartida(&partida))
    {
        printf("\nPartida cancelada.\n");

        return;
    }

    while (!partida.finalizada)
    {
        if (partida.jugadores[partida.turnoActual].tipo
            == JUGADOR_IA)
        {
            if (!mostrarTurnoOrdenador(&partida))
            {
                printf("\nPartida interrumpida.\n");

                return;
            }
        }
        else
        {
            if (!ejecutarTurnoHumano(&partida))
            {
                printf("\nPartida cancelada.\n");

                return;
            }
        }
    }

    mostrarResultadoFinal(&partida);
}
