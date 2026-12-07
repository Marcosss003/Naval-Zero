
#include "combate.h"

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
