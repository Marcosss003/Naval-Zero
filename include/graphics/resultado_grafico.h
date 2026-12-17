#ifndef RESULTADO_GRAFICO_H
#define RESULTADO_GRAFICO_H

#include "graphics/control_combate_grafico.h"
#include "graphics/tablero_grafico.h"

typedef enum
{
    DESTINO_RESULTADO_NINGUNO,
    DESTINO_RESULTADO_PROPIO,
    DESTINO_RESULTADO_ENEMIGO

} DestinoResultadoGrafico;

int resultadoGraficoVisible(
    const ControlCombateGrafico *control
);

DestinoResultadoGrafico obtenerDestinoResultadoGrafico(
    const ControlCombateGrafico *control
);

int resultadoRecibidoGrafico(
    const ControlCombateGrafico *control
);

const char *obtenerTextoResultadoGrafico(
    ResultadoDisparo resultado
);

const char *obtenerDescripcionResultadoGrafico(
    ResultadoDisparo resultado
);

const char *obtenerDescripcionResultadoRecibidoGrafico(
    ResultadoDisparo resultado
);

Color obtenerColorResultadoGrafico(
    ResultadoDisparo resultado
);

Color obtenerColorMarcoResultadoGrafico(
    const ControlCombateGrafico *control
);

void dibujarUltimoDisparoGrafico(
    const ControlCombateGrafico *control,
    const TableroGrafico *tableroPropio,
    const TableroGrafico *tableroEnemigo
);

void dibujarPanelResultadoGrafico(
    const ControlCombateGrafico *control
);

#endif