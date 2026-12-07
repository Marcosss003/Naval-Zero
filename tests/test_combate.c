
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../combate.h"

void probarDisparoValido(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(disparoValido(&tablero, 0, 0) == 1);
    assert(disparoValido(&tablero, 11, 11) == 1);

    printf("[OK] Validacion de disparos\n");
}

void probarDisparoFueraDelTablero(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(realizarDisparo(&tablero, -1, 0)
           == DISPARO_INVALIDO);

    assert(realizarDisparo(&tablero, 0, -1)
           == DISPARO_INVALIDO);

    assert(realizarDisparo(&tablero, 12, 0)
           == DISPARO_INVALIDO);

    assert(realizarDisparo(&tablero, 0, 12)
           == DISPARO_INVALIDO);

    printf("[OK] Disparos fuera del tablero\n");
}

void probarDisparoAgua(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_AGUA);

    assert(tablero.casillas[0][0].disparada == 1);
    assert(tablero.casillas[0][0].idBarco == SIN_BARCO);

    printf("[OK] Disparo al agua\n");
}

void probarDisparoRepetido(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_AGUA);

    assert(disparoValido(&tablero, 0, 0) == 0);

    assert(realizarDisparo(&tablero, 0, 0)
           == DISPARO_INVALIDO);

    printf("[OK] Prevencion de disparos repetidos\n");
}

void probarImpacto(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 1, 1,
                        HORIZONTAL) == 1);

    assert(realizarDisparo(&tablero, 1, 1)
           == RESULTADO_IMPACTO);

    assert(tablero.barcos[0].impactos == 1);
    assert(tablero.casillas[1][1].disparada == 1);
    assert(estaHundido(&tablero.barcos[0]) == 0);

    printf("[OK] Registro de impactos\n");
}

void probarImpactoRepetido(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 1, 1,
                        HORIZONTAL) == 1);

    assert(realizarDisparo(&tablero, 1, 1)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 1, 1)
           == DISPARO_INVALIDO);

    assert(tablero.barcos[0].impactos == 1);

    printf("[OK] Prevencion de impactos duplicados\n");
}

void probarHundimiento(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 3, 2, 2,
                        HORIZONTAL) == 1);

    assert(realizarDisparo(&tablero, 2, 2)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 2, 3)
           == RESULTADO_HUNDIMIENTO);

    assert(tablero.barcos[3].impactos == 2);
    assert(estaHundido(&tablero.barcos[3]) == 1);

    printf("[OK] Hundimiento de embarcaciones\n");
}

void probarBarcosIndependientes(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 1, 0, 0,
                        HORIZONTAL) == 1);

    assert(colocarBarco(&tablero, 2, 5, 5,
                        VERTICAL) == 1);

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_IMPACTO);

    assert(tablero.barcos[1].impactos == 1);
    assert(tablero.barcos[2].impactos == 0);

    printf("[OK] Independencia entre embarcaciones\n");
}

void probarContadorHundidos(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(contarBarcosHundidos(&tablero) == 0);

    assert(colocarBarco(&tablero, 3, 0, 0,
                        HORIZONTAL) == 1);

    assert(colocarBarco(&tablero, 4, 1, 0,
                        HORIZONTAL) == 1);

    realizarDisparo(&tablero, 0, 0);
    realizarDisparo(&tablero, 0, 1);

    assert(contarBarcosHundidos(&tablero) == 1);

    realizarDisparo(&tablero, 1, 0);
    realizarDisparo(&tablero, 1, 1);

    assert(contarBarcosHundidos(&tablero) == 2);

    printf("[OK] Contador de barcos hundidos\n");
}

void probarVictoriaPrematura(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(comprobarVictoria(&tablero) == 0);

    assert(colocarBarco(&tablero, 3, 0, 0,
                        HORIZONTAL) == 1);

    realizarDisparo(&tablero, 0, 0);
    realizarDisparo(&tablero, 0, 1);

    assert(comprobarVictoria(&tablero) == 0);

    printf("[OK] Prevencion de victorias prematuras\n");
}

void probarVictoriaCompleta(void)
{
    Tablero tablero;
    int fila;
    int columna;
    int impactos = 0;
    int hundimientos = 0;
    ResultadoDisparo resultado;

    inicializarTablero(&tablero);
    colocarBarcosAleatoriamente(&tablero);

    assert(comprobarVictoria(&tablero) == 0);

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (tablero.casillas[fila][columna].idBarco
                != SIN_BARCO)
            {
                resultado = realizarDisparo(
                    &tablero, fila, columna);

                assert(resultado == RESULTADO_IMPACTO ||
                       resultado == RESULTADO_HUNDIMIENTO);

                impactos++;

                if (resultado == RESULTADO_HUNDIMIENTO)
                {
                    hundimientos++;
                }

                if (impactos < 16)
                {
                    assert(comprobarVictoria(&tablero) == 0);
                }
            }
        }
    }

    assert(impactos == 16);
    assert(hundimientos == NUM_BARCOS);
    assert(contarBarcosHundidos(&tablero) == NUM_BARCOS);
    assert(comprobarVictoria(&tablero) == 1);

    printf("[OK] Victoria tras destruir toda la flota\n");
}

int main(void)
{
    printf("\nNAVAL ZERO - UNIT TESTS\n");
    printf("Modulo: Combate\n\n");

    srand(12345);

    probarDisparoValido();
    probarDisparoFueraDelTablero();
    probarDisparoAgua();
    probarDisparoRepetido();
    probarImpacto();
    probarImpactoRepetido();
    probarHundimiento();
    probarBarcosIndependientes();
    probarContadorHundidos();
    probarVictoriaPrematura();
    probarVictoriaCompleta();

    printf("\nTodas las pruebas superadas.\n");

    return 0;
}
