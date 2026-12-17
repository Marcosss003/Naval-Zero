#ifndef ESCENAS_H
#define ESCENAS_H

typedef enum
{
    ESCENA_MENU_PRINCIPAL,
    ESCENA_MODO_JUEGO,
    ESCENA_DIFICULTAD,
    ESCENA_COLOCACION,
    ESCENA_COMBATE,
    ESCENA_RESULTADOS,
    ESCENA_PUNTUACIONES,
    ESCENA_SALIR
} TipoEscena;

typedef struct
{
    TipoEscena actual;
    TipoEscena anterior;
} GestorEscenas;

void inicializarEscenas(GestorEscenas *gestor);

void cambiarEscena(
    GestorEscenas *gestor,
    TipoEscena nuevaEscena
);

TipoEscena obtenerEscenaActual(
    const GestorEscenas *gestor
);

TipoEscena obtenerEscenaAnterior(
    const GestorEscenas *gestor
);

const char *obtenerNombreEscena(TipoEscena escena);

#endif