#include <stdio.h>
#include "menu.h"

int main(void)
{
    int opcion;

    do
    {
        mostrarMenu();
        opcion = leerOpcion();

        switch (opcion)
        {
            case 1:
                printf("\nIniciando partida...\n");
                break;

            case 2:
                mostrarInstrucciones();
                break;

            case 3:
                printf("\nGracias por jugar a NAVAL ZERO.\n");
                break;
        }

    } while (opcion != 3);

    return 0;
}