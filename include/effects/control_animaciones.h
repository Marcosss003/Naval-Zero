
#ifndef CONTROL_ANIMACIONES_H
#define CONTROL_ANIMACIONES_H

#include "raylib.h"

#include "effects/efectos_graficos.h"
#include "effects/particulas_graficas.h"
#include "effects/animacion_disparo.h"
#include "effects/efecto_agua.h"
#include "effects/efecto_impacto.h"
#include "effects/efecto_hundimiento.h"
#include "effects/radar_grafico.h"
#include "effects/transiciones_graficas.h"

#define COLOR_DISPARO_HUMANO \
    ((Color){117, 225, 176, 255})

#define COLOR_DISPARO_ENEMIGO \
    ((Color){241, 109, 86, 255})

/* Resultados exclusivamente visuales */

typedef enum
{
    ANIMACION_RESULTADO_NINGUNO,
    ANIMACION_RESULTADO_AGUA,
    ANIMACION_RESULTADO_IMPACTO,
    ANIMACION_RESULTADO_HUNDIMIENTO

} ResultadoAnimacionDisparo;

/* Evento visual pendiente de reproduccion */

typedef struct
{
    ResultadoAnimacionDisparo resultado;

    Vector2 destino;

    ZonaHundimientoGrafico zonaHundimiento;

    int pendiente;

} EventoAnimacionDisparo;

/* Controlador central */

typedef struct
{
    SistemaEfectosGraficos efectos;

    SistemaParticulasGraficas particulas;

    AnimacionDisparo disparo;

    RadarGrafico radar;

    TransicionGrafica transicion;

    EventoAnimacionDisparo eventoPendiente;

} ControlAnimaciones;

/* Inicializacion y reinicio */

void inicializarControlAnimaciones(
    ControlAnimaciones *control
);

void reiniciarControlAnimaciones(
    ControlAnimaciones *control
);

/* Gestion de disparos */

int iniciarDisparoAnimado(
    ControlAnimaciones *control,
    Vector2 origen,
    Vector2 destino,
    Color color,
    ResultadoAnimacionDisparo resultado,
    const ZonaHundimientoGrafico *zona
);

/* Gestion de transiciones */

int iniciarTransicionAnimada(
    ControlAnimaciones *control,
    TipoTransicionGrafica tipo
);

/* Gestion del radar */

void activarRadarAnimado(
    ControlAnimaciones *control
);

void desactivarRadarAnimado(
    ControlAnimaciones *control
);

/* Consultas del estado visual */

int disparoAnimadoActivo(
    const ControlAnimaciones *control
);

int existenAnimacionesCombateActivas(
    const ControlAnimaciones *control
);

int transicionAnimadaActiva(
    const ControlAnimaciones *control
);

int contarEfectosAnimados(
    const ControlAnimaciones *control
);

int contarParticulasAnimadas(
    const ControlAnimaciones *control
);

/* Actualizacion centralizada */

void actualizarControlAnimaciones(
    ControlAnimaciones *control,
    float deltaTiempo
);

/* Renderizado por capas */

void dibujarAnimacionesCombate(
    const ControlAnimaciones *control
);

void dibujarRadarAnimado(
    const ControlAnimaciones *control,
    Vector2 centro,
    float radio
);

void dibujarTransicionAnimada(
    const ControlAnimaciones *control,
    Rectangle zona
);

#endif
