
#include <stddef.h>
#include "core/combate.h"

int disparoValido(const Tablero *tablero,
                  int fila, int columna)
{
    if (!coordenadasValidas(fila, columna))
    {
        return 0;
    }

    if (tablero->casillas[fila][columna].disparada)
    {
        return 0;
    }

    return 1;
}

ResultadoDisparo realizarDisparo(Tablero *tablero,
                                int fila, int columna)
{
    int idBarco;

    if (!disparoValido(tablero, fila, columna))
    {
        return DISPARO_INVALIDO;
    }

    tablero->casillas[fila][columna].disparada = 1;

    idBarco = tablero->casillas[fila][columna].idBarco;

    if (idBarco == SIN_BARCO)
    {
        return RESULTADO_AGUA;
    }

    registrarImpacto(&tablero->barcos[idBarco]);

    if (estaHundido(&tablero->barcos[idBarco]))
    {
        return RESULTADO_HUNDIMIENTO;
    }

    return RESULTADO_IMPACTO;
}

int contarBarcosHundidos(const Tablero *tablero)
{
    int i;
    int hundidos = 0;

    for (i = 0; i < NUM_BARCOS; i++)
    {
        if (estaHundido(&tablero->barcos[i]))
        {
            hundidos++;
        }
    }

    return hundidos;
}

int comprobarVictoria(const Tablero *tablero)
{
    return contarBarcosHundidos(tablero) == NUM_BARCOS;
}

int obtenerInformacionHundimiento(
    const Tablero *tablero,
    int fila,
    int columna,
    InformacionHundimiento *informacion)
{
    int idBarco;
    const Barco *barco;

    if (tablero == NULL || informacion == NULL)
    {
        return 0;
    }

    if (!coordenadasValidas(fila, columna))
    {
        return 0;
    }

    if (!tablero->casillas[fila][columna].disparada)
    {
        return 0;
    }

    idBarco = tablero->casillas[fila][columna].idBarco;

    if (idBarco < 0 || idBarco >= NUM_BARCOS)
    {
        return 0;
    }

    barco = &tablero->barcos[idBarco];

    if (!estaHundido(barco))
    {
        return 0;
    }

    informacion->fila = barco->fila;
    informacion->columna = barco->columna;
    informacion->longitud = barco->longitud;
    informacion->orientacion = barco->orientacion;

    return 1;
}
