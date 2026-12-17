
#ifndef BARCO_H
#define BARCO_H

typedef enum
{
    TIPO_PORTAVIONES,
    TIPO_CRUCERO,
    TIPO_PATRULLERO
} TipoBarco;

typedef enum
{
    HORIZONTAL,
    VERTICAL
} Orientacion;

typedef struct
{
    int id;
    TipoBarco tipo;
    int longitud;
    int fila;
    int columna;
    Orientacion orientacion;
    int impactos;
} Barco;

void inicializarBarco(Barco *barco, int id, TipoBarco tipo);

void posicionarBarco(Barco *barco, int fila, int columna,
                     Orientacion orientacion);

void registrarImpacto(Barco *barco);

int estaHundido(const Barco *barco);

#endif
