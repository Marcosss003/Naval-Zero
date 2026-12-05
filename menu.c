#include <stdio.h>
#include "menu.h"

void mostrarMenu(void)
{
    printf("\n==================================\n");
    printf("            NAVAL ZERO\n");
    printf("           Version 0.1.0\n");
    printf("==================================\n");

    printf("\n          MENU PRINCIPAL\n\n");

    printf("    [1] Jugar\n");
    printf("    [2] Mejores puntuaciones\n");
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

void mostrarPuntuaciones(void)
{
    printf("\n==================================\n");
    printf("       MEJORES PUNTUACIONES\n");
    printf("==================================\n");

    printf("\nFuncion no disponible en esta version.\n");

    printf("\nPulsa ENTER para volver al menu principal...");
    getchar();
}