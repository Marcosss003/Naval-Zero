
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "core/colocacion.h"

static int leerLinea(char *texto, int capacidad)
{
    int caracter;

    if (fgets(texto, capacidad, stdin) == NULL)
    {
        return 0;
    }

    if (strchr(texto, '\n') == NULL && !feof(stdin))
    {
        while ((caracter = getchar()) != '\n' &&
               caracter != EOF)
        {
        }

        return -1;
    }

    texto[strcspn(texto, "\n")] = '\0';

    return 1;
}

static const char *obtenerNombreBarco(TipoBarco tipo)
{
    switch (tipo)
    {
        case TIPO_PORTAVIONES:
            return "Portaviones";

        case TIPO_CRUCERO:
            return "Crucero";

        case TIPO_PATRULLERO:
            return "Patrullero";

        default:
            return "Desconocido";
    }
}

int seleccionarModoColocacion(void)
{
    char entrada[32];
    int resultado;

    printf("\n==================================\n");
    printf("       DESPLIEGUE DE FLOTA\n");
    printf("==================================\n");

    printf("\n[1] Colocacion manual\n");
    printf("[2] Colocacion aleatoria\n");
    printf("[3] Volver al menu principal\n");

    while (1)
    {
        printf("\nSelecciona una opcion: ");

        resultado = leerLinea(entrada, sizeof(entrada));

        if (resultado == 0)
        {
            return 3;
        }

        if (resultado == 1)
        {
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

        printf("Opcion no valida.\n");
    }
}

int leerCoordenadas(int *fila, int *columna)
{
    char entrada[32];
    char letra;
    int numero;
    int i;
    int resultado;

    while (1)
    {
        printf("Introduce coordenadas (A1-L12 o Q para cancelar): ");

        resultado = leerLinea(entrada, sizeof(entrada));

        if (resultado == 0)
        {
            return 0;
        }

        if (resultado == 1)
        {
            if (strcmp(entrada, "Q") == 0 ||
                strcmp(entrada, "q") == 0)
            {
                return 0;
            }

            letra = (char)toupper((unsigned char)entrada[0]);

            if (strlen(entrada) >= 2 &&
                strlen(entrada) <= 3 &&
                letra >= 'A' && letra <= 'L')
            {
                numero = 0;

                for (i = 1; entrada[i] != '\0'; i++)
                {
                    if (!isdigit((unsigned char)entrada[i]))
                    {
                        numero = -1;
                        break;
                    }

                    numero = numero * 10 + entrada[i] - '0';
                }

                if (numero >= 1 && numero <= TAM_TABLERO)
                {
                    *fila = letra - 'A';
                    *columna = numero - 1;

                    return 1;
                }
            }
        }

        printf("Coordenadas no validas.\n");
    }
}

int leerOrientacion(Orientacion *orientacion)
{
    char entrada[32];
    char opcion;
    int resultado;

    while (1)
    {
        printf("Orientacion (H/V o Q para cancelar): ");

        resultado = leerLinea(entrada, sizeof(entrada));

        if (resultado == 0)
        {
            return 0;
        }

        if (resultado == 1 && strlen(entrada) == 1)
        {
            opcion = (char)toupper(
                (unsigned char)entrada[0]);

            switch (opcion)
            {
                case 'H':
                    *orientacion = HORIZONTAL;
                    return 1;

                case 'V':
                    *orientacion = VERTICAL;
                    return 1;

                case 'Q':
                    return 0;
            }
        }

        printf("Orientacion no valida.\n");
    }
}

int colocarBarcosManualmente(Tablero *tablero)
{
    int idBarco;
    int fila;
    int columna;
    Orientacion orientacion;

    for (idBarco = 0; idBarco < NUM_BARCOS; idBarco++)
    {
        if (tablero->barcos[idBarco].fila != -1)
        {
            continue;
        }

        while (1)
        {
            mostrarTablero(tablero);

            printf("\nEmbarcacion %d de %d\n",
                   idBarco + 1, NUM_BARCOS);

            printf("Tipo: %s\n",
                   obtenerNombreBarco(
                       tablero->barcos[idBarco].tipo));

            printf("Longitud: %d casillas\n",
                   tablero->barcos[idBarco].longitud);

            if (!leerCoordenadas(&fila, &columna))
            {
                return 0;
            }

            if (!leerOrientacion(&orientacion))
            {
                return 0;
            }

            if (colocarBarco(tablero, idBarco,
                             fila, columna, orientacion))
            {
                printf("\nEmbarcacion colocada correctamente.\n");
                break;
            }

            printf("\nPosicion no valida.\n");
            printf("Comprueba los limites y solapamientos.\n");
        }
    }

    printf("\nFlota desplegada correctamente.\n");

    mostrarTablero(tablero);

    return 1;
}

int prepararFlota(Tablero *tablero)
{
    int modo;

    modo = seleccionarModoColocacion();

    switch (modo)
    {
        case 1:
            return colocarBarcosManualmente(tablero);

        case 2:
            colocarBarcosAleatoriamente(tablero);

            printf("\nFlota generada correctamente.\n");

            mostrarTablero(tablero);

            return 1;

        case 3:
            return 0;

        default:
            return 0;
    }
}
