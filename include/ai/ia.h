
#ifndef IA_H
#define IA_H

#include "core/combate.h"

typedef enum
{
    IA_FACIL,
    IA_NORMAL,
    IA_DIFICIL
} DificultadIA;

typedef enum
{
    IA_BUSQUEDA,
    IA_PERSECUCION
} EstadoIA;

typedef enum
{
    IA_DESCONOCIDA,
    IA_AGUA,
    IA_IMPACTO,
    IA_HUNDIDO
} CasillaIA;

typedef struct
{
    int fila;
    int columna;
} CoordenadaIA;

typedef struct
{
    DificultadIA dificultad;
    EstadoIA estado;

    CasillaIA memoria[TAM_TABLERO][TAM_TABLERO];

    int disparos;
    int aciertos;
    int fallos;
    int barcosHundidos;

} InteligenciaArtificial;

void inicializarIA(InteligenciaArtificial *ia,
                   DificultadIA dificultad);

int seleccionarDisparoIA(const InteligenciaArtificial *ia,
                         CoordenadaIA *objetivo);

void registrarResultadoIA(InteligenciaArtificial *ia,
                          CoordenadaIA objetivo,
                          ResultadoDisparo resultado);

int registrarHundimientoIA(
    InteligenciaArtificial *ia,
    const InformacionHundimiento *informacion);

#endif
