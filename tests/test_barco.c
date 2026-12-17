
#include <stdio.h>
#include <assert.h>
#include "core/barco.h"

void probarInicializacion(void)
{
    Barco barco;

    inicializarBarco(&barco, 1, TIPO_PORTAVIONES);

    assert(barco.id == 1);
    assert(barco.longitud == 4);
    assert(barco.impactos == 0);
    assert(barco.fila == -1);
    assert(barco.columna == -1);

    inicializarBarco(&barco, 2, TIPO_CRUCERO);
    assert(barco.longitud == 3);

    inicializarBarco(&barco, 3, TIPO_PATRULLERO);
    assert(barco.longitud == 2);

    printf("[OK] Inicializacion de embarcaciones\n");
}

void probarPosicionamiento(void)
{
    Barco barco;

    inicializarBarco(&barco, 1, TIPO_PORTAVIONES);
    posicionarBarco(&barco, 2, 3, VERTICAL);

    assert(barco.fila == 2);
    assert(barco.columna == 3);
    assert(barco.orientacion == VERTICAL);

    printf("[OK] Posicionamiento de embarcaciones\n");
}

void probarImpactos(void)
{
    Barco barco;

    inicializarBarco(&barco, 1, TIPO_CRUCERO);

    registrarImpacto(&barco);

    assert(barco.impactos == 1);
    assert(estaHundido(&barco) == 0);

    printf("[OK] Registro de impactos\n");
}

void probarHundimiento(void)
{
    Barco barco;

    inicializarBarco(&barco, 1, TIPO_PATRULLERO);

    registrarImpacto(&barco);
    assert(estaHundido(&barco) == 0);

    registrarImpacto(&barco);
    assert(estaHundido(&barco) == 1);

    printf("[OK] Deteccion de hundimientos\n");
}

void probarLimiteImpactos(void)
{
    Barco barco;

    inicializarBarco(&barco, 1, TIPO_PATRULLERO);

    registrarImpacto(&barco);
    registrarImpacto(&barco);
    registrarImpacto(&barco);

    assert(barco.impactos == 2);

    printf("[OK] Limite de impactos\n");
}

int main(void)
{
    printf("\nNAVAL ZERO - UNIT TESTS\n");
    printf("Modulo: Barco\n\n");

    probarInicializacion();
    probarPosicionamiento();
    probarImpactos();
    probarHundimiento();
    probarLimiteImpactos();

    printf("\nTodas las pruebas superadas.\n");

    return 0;
}
