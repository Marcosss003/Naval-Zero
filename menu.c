
#include <stdio.h>
#include <string.h>
#include "menu.h"

void mostrarMenu(void)
{
    printf("\n");
    printf("============================================\n");
    printf("                                            \n");
    printf("           N A V A L   Z E R O              \n");
    printf("                                            \n");
    printf("           TACTICAL NAVAL COMBAT            \n");
    printf("             MAGASA INTERACTIVE             \n");
    printf("                                            \n");
    printf("       Version 0.2.0 - Combat Update        \n");
    printf("                                            \n");
    printf("============================================\n");

    printf("\n              MENU PRINCIPAL\n\n");

    printf("    [1] Jugar\n");
    printf("    [2] Mejores puntuaciones\n");
    printf("    [3] Salir\n");

    printf("\n============================================\n");
    printf("Selecciona una opcion: ");
}

int leerOpcion(void)
{
    char entrada[32];
    int caracter;

    while (1)
    {
        if (fgets(entrada, sizeof(entrada), stdin) == NULL)
        {
            return 3;
        }

        if (strchr(entrada, '\n') == NULL && !feof(stdin))
        {
            while ((caracter = getchar()) != '\n' &&
                   caracter != EOF)
            {
            }
        }
        else
        {
            entrada[strcspn(entrada, "\n")] = '\0';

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
        }

        printf("Opcion no valida. Intentalo de nuevo: ");
    }
}

void mostrarPuntuaciones(void)
{
    int caracter;

    printf("\n============================================\n");
    printf("            MEJORES PUNTUACIONES            \n");
    printf("============================================\n");

    printf("\nFuncion en desarrollo.\n");
    printf("Disponible en una futura actualizacion.\n");

    printf("\nPulsa ENTER para volver al menu principal...");

    while ((caracter = getchar()) != '\n' &&
           caracter != EOF)
    {
    }
}
