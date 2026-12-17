
#include "core/barco.h"

void inicializarBarco(Barco *barco, int id, TipoBarco tipo)
{
    barco->id = id;
    barco->tipo = tipo;
    barco->fila = -1;
    barco->columna = -1;
    barco->orientacion = HORIZONTAL;
    barco->impactos = 0;

    switch (tipo)
    {
        case TIPO_PORTAVIONES:
            barco->longitud = 4;
            break;

        case TIPO_CRUCERO:
            barco->longitud = 3;
            break;

        case TIPO_PATRULLERO:
            barco->longitud = 2;
            break;

        default:
            barco->longitud = 0;
            break;
    }
}

void posicionarBarco(Barco *barco, int fila, int columna,
                     Orientacion orientacion)
{
    barco->fila = fila;
    barco->columna = columna;
    barco->orientacion = orientacion;
}

void registrarImpacto(Barco *barco)
{
    if (barco->impactos < barco->longitud)
    {
        barco->impactos++;
    }
}

int estaHundido(const Barco *barco)
{
    return barco->longitud > 0 &&
           barco->impactos >= barco->longitud;
}
