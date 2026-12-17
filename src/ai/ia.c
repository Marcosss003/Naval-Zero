
#include <stdlib.h>
#include "ai/ia.h"

void inicializarIA(InteligenciaArtificial *ia,
                   DificultadIA dificultad)
{
    int fila;
    int columna;

    ia->dificultad = dificultad;
    ia->estado = IA_BUSQUEDA;

    ia->disparos = 0;
    ia->aciertos = 0;
    ia->fallos = 0;
    ia->barcosHundidos = 0;

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            ia->memoria[fila][columna] = IA_DESCONOCIDA;
        }
    }
}

static int seleccionarDisparoAleatorio(
    const InteligenciaArtificial *ia,
    CoordenadaIA *objetivo)
{
    CoordenadaIA disponibles[TAM_TABLERO * TAM_TABLERO];

    int cantidad = 0;
    int fila;
    int columna;
    int indice;

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (ia->memoria[fila][columna] == IA_DESCONOCIDA)
            {
                disponibles[cantidad].fila = fila;
                disponibles[cantidad].columna = columna;

                cantidad++;
            }
        }
    }

    if (cantidad == 0)
    {
        return 0;
    }

    indice = rand() % cantidad;

    *objetivo = disponibles[indice];

    return 1;
}

static int esImpacto(
    const InteligenciaArtificial *ia,
    int fila, int columna)
{
    if (!coordenadasValidas(fila, columna))
    {
        return 0;
    }

    return ia->memoria[fila][columna] == IA_IMPACTO;
}

static int tieneImpactoAdyacente(
    const InteligenciaArtificial *ia,
    int fila, int columna)
{
    int direcciones[4][2] =
    {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1}
    };

    int i;
    int filaVecina;
    int columnaVecina;

    for (i = 0; i < 4; i++)
    {
        filaVecina = fila + direcciones[i][0];
        columnaVecina = columna + direcciones[i][1];

        if (esImpacto(ia, filaVecina, columnaVecina))
        {
            return 1;
        }
    }

    return 0;
}

static int seleccionarDisparoPersecucion(
    const InteligenciaArtificial *ia,
    CoordenadaIA *objetivo)
{
    CoordenadaIA candidatos[TAM_TABLERO * TAM_TABLERO];

    int cantidad = 0;
    int fila;
    int columna;
    int indice;

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (ia->memoria[fila][columna] == IA_DESCONOCIDA)
            {
                if (tieneImpactoAdyacente(ia, fila, columna))
                {
                    candidatos[cantidad].fila = fila;
                    candidatos[cantidad].columna = columna;

                    cantidad++;
                }
            }
        }
    }

    if (cantidad == 0)
    {
        return 0;
    }

    indice = rand() % cantidad;

    *objetivo = candidatos[indice];

    return 1;
}

static int seleccionarDisparoNormal(
    const InteligenciaArtificial *ia,
    CoordenadaIA *objetivo)
{
    if (seleccionarDisparoPersecucion(ia, objetivo))
    {
        return 1;
    }

    return seleccionarDisparoAleatorio(ia, objetivo);
}

static int tieneImpactosAlineados(
    const InteligenciaArtificial *ia,
    int fila, int columna)
{
    int direcciones[4][2] =
    {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1}
    };

    int i;
    int filaPrimera;
    int columnaPrimera;
    int filaSegunda;
    int columnaSegunda;

    for (i = 0; i < 4; i++)
    {
        filaPrimera = fila + direcciones[i][0];
        columnaPrimera = columna + direcciones[i][1];

        filaSegunda = fila + 2 * direcciones[i][0];
        columnaSegunda = columna + 2 * direcciones[i][1];

        if (esImpacto(ia, filaPrimera, columnaPrimera)
            && esImpacto(ia, filaSegunda, columnaSegunda))
        {
            return 1;
        }
    }

    return 0;
}

static int seleccionarDisparoOrientado(
    const InteligenciaArtificial *ia,
    CoordenadaIA *objetivo)
{
    CoordenadaIA candidatos[TAM_TABLERO * TAM_TABLERO];

    int cantidad = 0;
    int fila;
    int columna;
    int indice;

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (ia->memoria[fila][columna] == IA_DESCONOCIDA)
            {
                if (tieneImpactosAlineados(ia, fila, columna))
                {
                    candidatos[cantidad].fila = fila;
                    candidatos[cantidad].columna = columna;

                    cantidad++;
                }
            }
        }
    }

    if (cantidad == 0)
    {
        return 0;
    }

    indice = rand() % cantidad;

    *objetivo = candidatos[indice];

    return 1;
}

static int seleccionarDisparoDamero(
    const InteligenciaArtificial *ia,
    CoordenadaIA *objetivo)
{
    CoordenadaIA candidatos[TAM_TABLERO * TAM_TABLERO];

    int cantidad = 0;
    int fila;
    int columna;
    int indice;

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (ia->memoria[fila][columna] == IA_DESCONOCIDA
                && (fila + columna) % 2 == 0)
            {
                candidatos[cantidad].fila = fila;
                candidatos[cantidad].columna = columna;

                cantidad++;
            }
        }
    }

    if (cantidad == 0)
    {
        return 0;
    }

    indice = rand() % cantidad;

    *objetivo = candidatos[indice];

    return 1;
}

static int seleccionarDisparoDificil(
    const InteligenciaArtificial *ia,
    CoordenadaIA *objetivo)
{
    if (seleccionarDisparoOrientado(ia, objetivo))
    {
        return 1;
    }

    if (seleccionarDisparoPersecucion(ia, objetivo))
    {
        return 1;
    }

    if (seleccionarDisparoDamero(ia, objetivo))
    {
        return 1;
    }

    return seleccionarDisparoAleatorio(ia, objetivo);
}

static void actualizarEstadoIA(InteligenciaArtificial *ia)
{
    int fila;
    int columna;

    ia->estado = IA_BUSQUEDA;

    if (ia->dificultad == IA_FACIL)
    {
        return;
    }

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (ia->memoria[fila][columna] == IA_DESCONOCIDA)
            {
                if (tieneImpactoAdyacente(ia, fila, columna))
                {
                    ia->estado = IA_PERSECUCION;

                    return;
                }
            }
        }
    }
}

int seleccionarDisparoIA(const InteligenciaArtificial *ia,
                         CoordenadaIA *objetivo)
{
    if (ia == NULL || objetivo == NULL)
    {
        return 0;
    }

    switch (ia->dificultad)
    {
        case IA_FACIL:
            return seleccionarDisparoAleatorio(ia, objetivo);

        case IA_NORMAL:
            return seleccionarDisparoNormal(ia, objetivo);

        case IA_DIFICIL:
            return seleccionarDisparoDificil(ia, objetivo);

        default:
            return 0;
    }
}

void registrarResultadoIA(InteligenciaArtificial *ia,
                          CoordenadaIA objetivo,
                          ResultadoDisparo resultado)
{
    int fila = objetivo.fila;
    int columna = objetivo.columna;

    if (ia == NULL)
    {
        return;
    }

    if (!coordenadasValidas(fila, columna))
    {
        return;
    }

    if (ia->memoria[fila][columna] != IA_DESCONOCIDA)
    {
        return;
    }

    switch (resultado)
    {
        case RESULTADO_AGUA:

            ia->memoria[fila][columna] = IA_AGUA;

            ia->disparos++;
            ia->fallos++;

            break;

        case RESULTADO_IMPACTO:

            ia->memoria[fila][columna] = IA_IMPACTO;

            ia->disparos++;
            ia->aciertos++;

            break;

        case RESULTADO_HUNDIMIENTO:

            ia->memoria[fila][columna] = IA_HUNDIDO;

            ia->disparos++;
            ia->aciertos++;
            ia->barcosHundidos++;

            break;

        case DISPARO_INVALIDO:
        default:

            return;
    }

    actualizarEstadoIA(ia);
}

int registrarHundimientoIA(
    InteligenciaArtificial *ia,
    const InformacionHundimiento *informacion)
{
    int i;
    int fila;
    int columna;
    int hundimientoConfirmado = 0;

    if (ia == NULL || informacion == NULL)
    {
        return 0;
    }

    if (informacion->longitud < 2
        || informacion->longitud > 4)
    {
        return 0;
    }

    if (informacion->orientacion != HORIZONTAL
        && informacion->orientacion != VERTICAL)
    {
        return 0;
    }

    if (!coordenadasValidas(informacion->fila,
                           informacion->columna))
    {
        return 0;
    }

    for (i = 0; i < informacion->longitud; i++)
    {
        fila = informacion->fila;
        columna = informacion->columna;

        if (informacion->orientacion == HORIZONTAL)
        {
            columna += i;
        }
        else
        {
            fila += i;
        }

        if (!coordenadasValidas(fila, columna))
        {
            return 0;
        }

        if (ia->memoria[fila][columna] != IA_IMPACTO
            && ia->memoria[fila][columna] != IA_HUNDIDO)
        {
            return 0;
        }

        if (ia->memoria[fila][columna] == IA_HUNDIDO)
        {
            hundimientoConfirmado = 1;
        }
    }

    if (!hundimientoConfirmado)
    {
        return 0;
    }

    for (i = 0; i < informacion->longitud; i++)
    {
        fila = informacion->fila;
        columna = informacion->columna;

        if (informacion->orientacion == HORIZONTAL)
        {
            columna += i;
        }
        else
        {
            fila += i;
        }

        ia->memoria[fila][columna] = IA_HUNDIDO;
    }

    actualizarEstadoIA(ia);

    return 1;
}
