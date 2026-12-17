
#include <stdio.h>
#include "console/menu.h"
#include "core/partida.h"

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
                iniciarPartida();
                break;

            case 2:
                mostrarPuntuaciones();
                break;

            case 3:
                printf("\nGracias por jugar a NAVAL ZERO.\n");
                break;
        }

    } while (opcion != 3);

    return 0;
}
