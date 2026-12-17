
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "core/combate.h"

void testDisparoValido(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(disparoValido(&tablero, 0, 0) == 1);

    printf("[OK] Disparo valido.\n");
}

void testDisparoFueraTablero(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(disparoValido(&tablero, -1, 0) == 0);
    assert(disparoValido(&tablero, 0, -1) == 0);
    assert(disparoValido(&tablero, 12, 0) == 0);
    assert(disparoValido(&tablero, 0, 12) == 0);

    printf("[OK] Disparo fuera del tablero.\n");
}

void testDisparoAgua(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_AGUA);

    assert(tablero.casillas[0][0].disparada == 1);

    printf("[OK] Disparo al agua.\n");
}

void testDisparoRepetido(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_AGUA);

    assert(realizarDisparo(&tablero, 0, 0)
           == DISPARO_INVALIDO);

    printf("[OK] Disparo repetido.\n");
}

void testImpacto(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 0, 0, HORIZONTAL));

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_IMPACTO);

    assert(tablero.barcos[0].impactos == 1);

    printf("[OK] Impacto sobre embarcacion.\n");
}

void testImpactoRepetido(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 0, 0, HORIZONTAL));

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 0, 0)
           == DISPARO_INVALIDO);

    assert(tablero.barcos[0].impactos == 1);

    printf("[OK] Impacto repetido.\n");
}

void testHundimiento(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 3, 0, 0, HORIZONTAL));

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 0, 1)
           == RESULTADO_HUNDIMIENTO);

    assert(estaHundido(&tablero.barcos[3]));

    printf("[OK] Hundimiento de embarcacion.\n");
}

void testBarcosIndependientes(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 3, 0, 0, HORIZONTAL));
    assert(colocarBarco(&tablero, 4, 2, 0, HORIZONTAL));

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_IMPACTO);

    assert(tablero.barcos[3].impactos == 1);
    assert(tablero.barcos[4].impactos == 0);

    printf("[OK] Independencia entre embarcaciones.\n");
}

void testContarBarcosHundidos(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 3, 0, 0, HORIZONTAL));
    assert(colocarBarco(&tablero, 4, 2, 0, HORIZONTAL));

    assert(contarBarcosHundidos(&tablero) == 0);

    realizarDisparo(&tablero, 0, 0);
    realizarDisparo(&tablero, 0, 1);

    assert(contarBarcosHundidos(&tablero) == 1);

    realizarDisparo(&tablero, 2, 0);
    realizarDisparo(&tablero, 2, 1);

    assert(contarBarcosHundidos(&tablero) == 2);

    printf("[OK] Contador de barcos hundidos.\n");
}

void testVictoriaPrematura(void)
{
    Tablero tablero;

    inicializarTablero(&tablero);

    assert(comprobarVictoria(&tablero) == 0);

    assert(colocarBarco(&tablero, 3, 0, 0, HORIZONTAL));

    realizarDisparo(&tablero, 0, 0);
    realizarDisparo(&tablero, 0, 1);

    assert(comprobarVictoria(&tablero) == 0);

    printf("[OK] Prevencion de victoria prematura.\n");
}

void testVictoriaCompleta(void)
{
    Tablero tablero;
    int fila;
    int columna;
    int impactos = 0;
    int hundimientos = 0;
    ResultadoDisparo resultado;

    srand(12345);

    inicializarTablero(&tablero);
    colocarBarcosAleatoriamente(&tablero);

    for (fila = 0; fila < TAM_TABLERO; fila++)
    {
        for (columna = 0; columna < TAM_TABLERO; columna++)
        {
            if (tablero.casillas[fila][columna].idBarco
                != SIN_BARCO)
            {
                resultado = realizarDisparo(
                    &tablero, fila, columna);

                assert(resultado == RESULTADO_IMPACTO
                       || resultado == RESULTADO_HUNDIMIENTO);

                impactos++;

                if (resultado == RESULTADO_HUNDIMIENTO)
                {
                    hundimientos++;
                }
            }
        }
    }

    assert(impactos == 16);
    assert(hundimientos == NUM_BARCOS);
    assert(contarBarcosHundidos(&tablero) == NUM_BARCOS);
    assert(comprobarVictoria(&tablero) == 1);

    printf("[OK] Victoria completa.\n");
}

void testInformacionHundimientoHorizontal(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 3, 4, 3, HORIZONTAL));

    assert(realizarDisparo(&tablero, 4, 3)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 4, 4)
           == RESULTADO_HUNDIMIENTO);

    assert(obtenerInformacionHundimiento(
        &tablero, 4, 4, &informacion) == 1);

    assert(informacion.fila == 4);
    assert(informacion.columna == 3);
    assert(informacion.longitud == 2);
    assert(informacion.orientacion == HORIZONTAL);

    printf("[OK] Informacion de hundimiento horizontal.\n");
}

void testInformacionHundimientoVertical(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 1, 2, 5, VERTICAL));

    assert(realizarDisparo(&tablero, 2, 5)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 3, 5)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 4, 5)
           == RESULTADO_HUNDIMIENTO);

    assert(obtenerInformacionHundimiento(
        &tablero, 4, 5, &informacion) == 1);

    assert(informacion.fila == 2);
    assert(informacion.columna == 5);
    assert(informacion.longitud == 3);
    assert(informacion.orientacion == VERTICAL);

    printf("[OK] Informacion de hundimiento vertical.\n");
}

void testInformacionBarcoSinAtacar(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 0, 0, HORIZONTAL));

    assert(obtenerInformacionHundimiento(
        &tablero, 0, 0, &informacion) == 0);

    printf("[OK] Proteccion de barcos sin atacar.\n");
}

void testInformacionBarcoParcialmenteAlcanzado(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 0, 0, 0, HORIZONTAL));

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_IMPACTO);

    assert(obtenerInformacionHundimiento(
        &tablero, 0, 0, &informacion) == 0);

    printf("[OK] Proteccion de barcos no hundidos.\n");
}

void testInformacionDisparoAgua(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(realizarDisparo(&tablero, 5, 5)
           == RESULTADO_AGUA);

    assert(obtenerInformacionHundimiento(
        &tablero, 5, 5, &informacion) == 0);

    printf("[OK] Consulta de disparo al agua.\n");
}

void testInformacionCoordenadasInvalidas(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(obtenerInformacionHundimiento(
        &tablero, -1, 0, &informacion) == 0);

    assert(obtenerInformacionHundimiento(
        &tablero, 0, -1, &informacion) == 0);

    assert(obtenerInformacionHundimiento(
        &tablero, 12, 0, &informacion) == 0);

    assert(obtenerInformacionHundimiento(
        &tablero, 0, 12, &informacion) == 0);

    printf("[OK] Consulta de coordenadas invalidas.\n");
}

void testInformacionPunterosNulos(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(obtenerInformacionHundimiento(
        NULL, 0, 0, &informacion) == 0);

    assert(obtenerInformacionHundimiento(
        &tablero, 0, 0, NULL) == 0);

    assert(obtenerInformacionHundimiento(
        NULL, 0, 0, NULL) == 0);

    printf("[OK] Proteccion frente a punteros NULL.\n");
}

void testInformacionBarcosAdyacentes(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 3, 0, 0, HORIZONTAL));
    assert(colocarBarco(&tablero, 4, 1, 0, HORIZONTAL));

    assert(realizarDisparo(&tablero, 1, 0)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 0, 0)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 0, 1)
           == RESULTADO_HUNDIMIENTO);

    assert(obtenerInformacionHundimiento(
        &tablero, 0, 1, &informacion) == 1);

    assert(informacion.fila == 0);
    assert(informacion.columna == 0);
    assert(informacion.longitud == 2);
    assert(informacion.orientacion == HORIZONTAL);

    assert(obtenerInformacionHundimiento(
        &tablero, 1, 0, &informacion) == 0);

    assert(tablero.barcos[4].impactos == 1);
    assert(!estaHundido(&tablero.barcos[4]));

    printf("[OK] Informacion de barcos adyacentes.\n");
}

void testInformacionImpactosAnteriores(void)
{
    Tablero tablero;
    InformacionHundimiento informacion;

    inicializarTablero(&tablero);

    assert(colocarBarco(&tablero, 3, 10, 10, HORIZONTAL));

    assert(realizarDisparo(&tablero, 10, 10)
           == RESULTADO_IMPACTO);

    assert(realizarDisparo(&tablero, 10, 11)
           == RESULTADO_HUNDIMIENTO);

    assert(obtenerInformacionHundimiento(
        &tablero, 10, 10, &informacion) == 1);

    assert(informacion.fila == 10);
    assert(informacion.columna == 10);
    assert(informacion.longitud == 2);
    assert(informacion.orientacion == HORIZONTAL);

    printf("[OK] Consulta de impactos anteriores.\n");
}

int main(void)
{
    printf("\n==================================\n");
    printf("       PRUEBAS DE COMBATE\n");
    printf("==================================\n\n");

    testDisparoValido();
    testDisparoFueraTablero();
    testDisparoAgua();
    testDisparoRepetido();
    testImpacto();
    testImpactoRepetido();
    testHundimiento();
    testBarcosIndependientes();
    testContarBarcosHundidos();
    testVictoriaPrematura();
    testVictoriaCompleta();

    testInformacionHundimientoHorizontal();
    testInformacionHundimientoVertical();
    testInformacionBarcoSinAtacar();
    testInformacionBarcoParcialmenteAlcanzado();
    testInformacionDisparoAgua();
    testInformacionCoordenadasInvalidas();
    testInformacionPunterosNulos();
    testInformacionBarcosAdyacentes();
    testInformacionImpactosAnteriores();

    printf("\n==================================\n");
    printf("     20/20 PRUEBAS SUPERADAS\n");
    printf("==================================\n");

    return 0;
}
