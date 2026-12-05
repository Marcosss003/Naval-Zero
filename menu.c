#include <stdio.h>
#include "menu.h"ç

void mostrarMenu(void)
{
    printf("\n==================================\n");
    printf("            NAVAL ZERO\n");
    printf("           Version 0.1.0\n");
    printf("==================================\n");
    printf("\n          MENU PRINCIPAL\n\n");
    printf("    [1] Jugar\n");
    printf("    [2] Instrucciones\n");
    printf("    [3] Salir\n");
    printf("\n==================================\n");
    printf("Selecciona una opcion: ");
}

int leerOpcion(void)
{
    int opcion;
    int caracter;

    while (1)
    {
        if (scanf("%d", &opcion) == 1)
        {
            caracter = getchar();

            if (caracter == '\n' || caracter == EOF)
            {
                if (opcion >= 1 && opcion <= 3)
                {
                    return opcion;
                }
            }
        }
        else
        {
            caracter = getchar();
        }

        if (caracter == EOF)
        {
            return 3;
        }

        while (caracter != '\n' && caracter != EOF)
        {
            caracter = getchar();
        }

        printf("Opcion no valida. Intentalo de nuevo: ");
    }
}

void mostrarInstrucciones(void)
{
    printf("\n==================================\n");
    printf("          INSTRUCCIONES\n");
    printf("==================================\n\n");

    printf("1. La partida enfrenta a dos jugadores.\n");
    printf("2. Cada jugador dispone de un tablero de 12x12.\n");
    printf("3. Cada jugador cuenta con seis barcos.\n");
    printf("4. Los jugadores disparan por turnos.\n");
    printf("5. El objetivo es hundir la flota enemiga.\n");
    printf("6. Gana quien destruya todos los barcos rivales.\n");

    printf("\n==================================\n");
    printf("Pulsa ENTER para volver al menu principal...");
    getchar();
}