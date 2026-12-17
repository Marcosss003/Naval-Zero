
#include <stdio.h>
#include <string.h>

#include "console/menu.h"

void mostrarMenu(void)
{
    printf("\n==========================================\n");
    printf("               NAVAL ZERO\n");
    printf("          TACTICAL NAVAL COMBAT\n");
    printf("            MAGASA INTERACTIVE\n");
    printf("==========================================\n");

    printf(" Version 0.3.0 - Artificial Intelligence\n");

    printf("==========================================\n");

    printf("\n[1] Jugar\n");
    printf("[2] Mejores puntuaciones\n");
    printf("[3] Salir\n");

    printf("\n==========================================\n");
    printf(" MODOS DE JUEGO DISPONIBLES\n");
    printf("------------------------------------------\n");

    printf(" Jugador vs Jugador\n");
    printf(" Jugador vs Ordenador\n");
    printf(" Dificultades: Facil / Normal / Dificil\n");

    printf("==========================================\n");

    printf("\nSelecciona una opcion: ");
}

int leerOpcion(void)
{
    char entrada[32];

    int caracter;

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
    {
        return 3;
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

    return 0;
}

void mostrarPuntuaciones(void)
{
    int caracter;

    printf("\n==========================================\n");
    printf("          MEJORES PUNTUACIONES\n");
    printf("==========================================\n");

    printf("\nFuncionalidad en desarrollo.\n");

    printf("\nDisponible en futuras versiones.\n");

    printf("\nPulsa ENTER para volver al menu principal...");

    while ((caracter = getchar()) != '\n'
           && caracter != EOF)
    {
    }
}
