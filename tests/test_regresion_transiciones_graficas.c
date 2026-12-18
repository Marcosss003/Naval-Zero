#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <math.h>

#include "effects/transiciones_graficas.h"

/* Contadores de pruebas */

static int pruebasTotales = 0;
static int pruebasCorrectas = 0;

/* Registrar una comprobacion */

static void comprobar(
    int condicion,
    const char *descripcion
)
{
    pruebasTotales++;

    if (condicion)
    {
        pruebasCorrectas++;
        printf("[OK] %s\n", descripcion);
    }
    else
    {
        printf("[ERROR] %s\n", descripcion);
    }
}

/* Comparar valores decimales */

static int casiIguales(float a, float b)
{
    return fabsf(a - b) < 0.0001f;
}

/* Comparar colores */

static int coloresIguales(Color a, Color b)
{
    return a.r == b.r &&
           a.g == b.g &&
           a.b == b.b &&
           a.a == b.a;
}

/* Grupo 1: configuracion */

static void probarConfiguracion(void)
{
    printf("\n--- CONFIGURACION ---\n");

    comprobar(
        casiIguales(
            DURACION_TRANSICION_GRAFICA, 0.80f
        ),
        "Duracion total de la transicion"
    );

    comprobar(
        casiIguales(
            PROPORCION_ENTRADA_TRANSICION, 0.25f
        ),
        "Proporcion de entrada"
    );

    comprobar(
        casiIguales(
            PROPORCION_SALIDA_TRANSICION, 0.25f
        ),
        "Proporcion de salida"
    );

    comprobar(
        casiIguales(
            ANCHO_PANEL_TRANSICION, 560.0f
        ),
        "Anchura del panel"
    );

    comprobar(
        casiIguales(
            ALTO_PANEL_TRANSICION, 80.0f
        ),
        "Altura del panel"
    );
}

/* Grupo 2: inicializacion */

static void probarInicializacion(void)
{
    printf("\n--- INICIALIZACION ---\n");

    TransicionGrafica transicion;

    inicializarTransicionGrafica(&transicion);

    comprobar(
        transicion.tipo == TRANSICION_NINGUNA,
        "Tipo inicial correcto"
    );

    comprobar(
        casiIguales(transicion.tiempo, 0.0f),
        "Tiempo inicial correcto"
    );

    comprobar(
        casiIguales(transicion.duracion, 0.80f),
        "Duracion inicial correcta"
    );

    comprobar(
        !transicionGraficaActiva(&transicion),
        "Transicion inicialmente inactiva"
    );

    comprobar(
        casiIguales(
            obtenerProgresoTransicionGrafica(
                &transicion
            ),
            0.0f
        ),
        "Progreso inicial nulo"
    );

    comprobar(
        casiIguales(
            obtenerOpacidadTransicionGrafica(
                &transicion
            ),
            0.0f
        ),
        "Opacidad inicial nula"
    );

    comprobar(
        obtenerFaseTransicionGrafica(
            &transicion
        ) == FASE_TRANSICION_INACTIVA,
        "Fase inicial inactiva"
    );
}

/* Grupo 3: tipos de transicion */

static void probarTipos(void)
{
    printf("\n--- TIPOS DE TRANSICION ---\n");

    TipoTransicionGrafica tipos[] = {
        TRANSICION_JUGADOR_1,
        TRANSICION_JUGADOR_2,
        TRANSICION_TURNO_IA
    };

    for (int i = 0; i < 3; i++)
    {
        TransicionGrafica transicion;

        inicializarTransicionGrafica(&transicion);

        comprobar(
            iniciarTransicionGrafica(
                &transicion, tipos[i]
            ) == 1,
            "Inicio de transicion valida"
        );

        comprobar(
            transicion.tipo == tipos[i],
            "Tipo almacenado correctamente"
        );

        comprobar(
            transicionGraficaActiva(&transicion),
            "Transicion activa"
        );

        comprobar(
            casiIguales(transicion.tiempo, 0.0f),
            "Temporizador iniciado desde cero"
        );

        comprobar(
            obtenerFaseTransicionGrafica(
                &transicion
            ) == FASE_TRANSICION_ENTRADA,
            "Fase de entrada inicial"
        );
    }
}

/* Grupo 4: opacidad */

static void probarOpacidad(void)
{
    printf("\n--- OPACIDAD ---\n");

    float progresos[] = {
        0.0f,
        0.125f,
        0.25f,
        0.50f,
        0.75f,
        0.875f,
        1.0f
    };

    float opacidades[] = {
        0.0f,
        0.50f,
        1.0f,
        1.0f,
        1.0f,
        0.50f,
        0.0f
    };

    for (int i = 0; i < 7; i++)
    {
        comprobar(
            casiIguales(
                calcularOpacidadTransicionGrafica(
                    progresos[i]
                ),
                opacidades[i]
            ),
            "Opacidad correspondiente al progreso"
        );
    }

    comprobar(
        casiIguales(
            calcularOpacidadTransicionGrafica(-1.0f),
            0.0f
        ),
        "Progreso negativo rechazado"
    );

    comprobar(
        casiIguales(
            calcularOpacidadTransicionGrafica(2.0f),
            0.0f
        ),
        "Progreso superior al limite rechazado"
    );

    comprobar(
        casiIguales(
            calcularOpacidadTransicionGrafica(NAN),
            0.0f
        ),
        "Progreso no numerico rechazado"
    );

    comprobar(
        casiIguales(
            calcularOpacidadTransicionGrafica(
                INFINITY
            ),
            0.0f
        ),
        "Progreso infinito rechazado"
    );

    int opacidadesValidas = 1;

    for (int i = 0; i <= 1000; i++)
    {
        float progreso = (float)i / 1000.0f;

        float opacidad =
            calcularOpacidadTransicionGrafica(
                progreso
            );

        if (!isfinite(opacidad) ||
            opacidad < 0.0f ||
            opacidad > 1.0f)
        {
            opacidadesValidas = 0;
        }
    }

    comprobar(
        opacidadesValidas,
        "Opacidad siempre comprendida entre cero y uno"
    );
}

/* Grupo 5: fases de la transicion */

static void probarFases(void)
{
    printf("\n--- FASES ---\n");

    TransicionGrafica transicion;

    inicializarTransicionGrafica(&transicion);

    iniciarTransicionGrafica(
        &transicion,
        TRANSICION_JUGADOR_1
    );

    float progresos[] = {
        0.0f,
        0.125f,
        0.25f,
        0.50f,
        0.75f,
        0.875f
    };

    FaseTransicionGrafica fases[] = {
        FASE_TRANSICION_ENTRADA,
        FASE_TRANSICION_ENTRADA,
        FASE_TRANSICION_PERMANENCIA,
        FASE_TRANSICION_PERMANENCIA,
        FASE_TRANSICION_PERMANENCIA,
        FASE_TRANSICION_SALIDA
    };

    /*
     * Duracion de un segundo exclusivamente
     * para comprobar los limites normalizados.
     */

    transicion.duracion = 1.0f;

    for (int i = 0; i < 6; i++)
    {
        transicion.tiempo = progresos[i];

        comprobar(
            obtenerFaseTransicionGrafica(
                &transicion
            ) == fases[i],
            "Fase correspondiente al progreso"
        );
    }

    transicion.tiempo = transicion.duracion;

    comprobar(
        obtenerFaseTransicionGrafica(
            &transicion
        ) == FASE_TRANSICION_INACTIVA,
        "Fase inactiva al alcanzar la duracion"
    );
}

/* Grupo 6: ciclo de vida */

static void probarCicloVida(void)
{
    printf("\n--- CICLO DE VIDA ---\n");

    TransicionGrafica transicion;

    inicializarTransicionGrafica(&transicion);

    comprobar(
        iniciarTransicionGrafica(
            &transicion,
            TRANSICION_JUGADOR_1
        ) == 1,
        "Transicion iniciada"
    );

    actualizarTransicionGrafica(
        &transicion, 0.10f
    );

    comprobar(
        casiIguales(transicion.tiempo, 0.10f),
        "Tiempo acumulado de entrada"
    );

    comprobar(
        casiIguales(
            obtenerProgresoTransicionGrafica(
                &transicion
            ),
            0.125f
        ),
        "Progreso durante la entrada"
    );

    comprobar(
        casiIguales(
            obtenerOpacidadTransicionGrafica(
                &transicion
            ),
            0.50f
        ),
        "Opacidad durante la entrada"
    );

    comprobar(
        obtenerFaseTransicionGrafica(
            &transicion
        ) == FASE_TRANSICION_ENTRADA,
        "Fase de entrada activa"
    );

    actualizarTransicionGrafica(
        &transicion, 0.30f
    );

    comprobar(
        casiIguales(transicion.tiempo, 0.40f),
        "Tiempo acumulado de permanencia"
    );

    comprobar(
        casiIguales(
            obtenerProgresoTransicionGrafica(
                &transicion
            ),
            0.50f
        ),
        "Progreso intermedio"
    );

    comprobar(
        casiIguales(
            obtenerOpacidadTransicionGrafica(
                &transicion
            ),
            1.0f
        ),
        "Opacidad completa durante la permanencia"
    );

    comprobar(
        obtenerFaseTransicionGrafica(
            &transicion
        ) == FASE_TRANSICION_PERMANENCIA,
        "Fase de permanencia activa"
    );

    actualizarTransicionGrafica(
        &transicion, 0.30f
    );

    comprobar(
        casiIguales(transicion.tiempo, 0.70f),
        "Tiempo acumulado de salida"
    );

    comprobar(
        casiIguales(
            obtenerOpacidadTransicionGrafica(
                &transicion
            ),
            0.50f
        ),
        "Opacidad durante la salida"
    );

    comprobar(
        obtenerFaseTransicionGrafica(
            &transicion
        ) == FASE_TRANSICION_SALIDA,
        "Fase de salida activa"
    );

    float restante =
        transicion.duracion - transicion.tiempo;

    actualizarTransicionGrafica(
        &transicion, restante
    );

    comprobar(
        !transicionGraficaActiva(&transicion),
        "Transicion finalizada"
    );

    comprobar(
        transicion.tipo == TRANSICION_NINGUNA,
        "Tipo restaurado tras finalizar"
    );

    comprobar(
        casiIguales(transicion.tiempo, 0.0f),
        "Temporizador reiniciado"
    );

    comprobar(
        casiIguales(
            obtenerOpacidadTransicionGrafica(
                &transicion
            ),
            0.0f
        ),
        "Sin opacidad residual"
    );

    comprobar(
        obtenerFaseTransicionGrafica(
            &transicion
        ) == FASE_TRANSICION_INACTIVA,
        "Sin fase activa residual"
    );

    actualizarTransicionGrafica(
        &transicion, 10.0f
    );

    comprobar(
        !transicionGraficaActiva(&transicion) &&
        casiIguales(transicion.tiempo, 0.0f),
        "Actualizacion inactiva sin cambios"
    );
}

/* Grupo 7: sustitucion y reinicio */

static void probarReinicio(void)
{
    printf("\n--- SUSTITUCION Y REINICIO ---\n");

    TransicionGrafica transicion;

    inicializarTransicionGrafica(&transicion);

    iniciarTransicionGrafica(
        &transicion,
        TRANSICION_JUGADOR_1
    );

    actualizarTransicionGrafica(
        &transicion, 0.40f
    );

    comprobar(
        iniciarTransicionGrafica(
            &transicion,
            TRANSICION_JUGADOR_1
        ) == 0,
        "Transicion duplicada rechazada"
    );

    comprobar(
        casiIguales(transicion.tiempo, 0.40f),
        "Tiempo conservado tras duplicado"
    );

    comprobar(
        iniciarTransicionGrafica(
            &transicion,
            TRANSICION_JUGADOR_2
        ) == 1,
        "Nueva transicion aceptada"
    );

    comprobar(
        transicion.tipo == TRANSICION_JUGADOR_2,
        "Tipo sustituido correctamente"
    );

    comprobar(
        casiIguales(transicion.tiempo, 0.0f),
        "Nueva transicion desde cero"
    );

    comprobar(
        transicionGraficaActiva(&transicion),
        "Nueva transicion activa"
    );

    comprobar(
        iniciarTransicionGrafica(
            &transicion,
            TRANSICION_TURNO_IA
        ) == 1,
        "Sustitucion por turno de la IA"
    );

    comprobar(
        transicion.tipo == TRANSICION_TURNO_IA,
        "Tipo de inteligencia artificial correcto"
    );

    reiniciarTransicionGrafica(&transicion);

    comprobar(
        !transicionGraficaActiva(&transicion),
        "Reinicio manual desactiva la transicion"
    );

    comprobar(
        transicion.tipo == TRANSICION_NINGUNA,
        "Reinicio manual restaura el tipo"
    );

    comprobar(
        casiIguales(transicion.tiempo, 0.0f),
        "Reinicio manual restaura el tiempo"
    );

    comprobar(
        casiIguales(transicion.duracion, 0.80f),
        "Reinicio manual restaura la duracion"
    );
}

/* Grupo 8: textos y colores */

static void probarTextosColores(void)
{
    printf("\n--- TEXTOS Y COLORES ---\n");

    TipoTransicionGrafica tipos[] = {
        TRANSICION_JUGADOR_1,
        TRANSICION_JUGADOR_2,
        TRANSICION_TURNO_IA
    };

    const char *titulos[] = {
        "TURNO DEL JUGADOR 1",
        "TURNO DEL JUGADOR 2",
        "TURNO DE LA IA"
    };

    const char *descripciones[] = {
        "PREPARA TU ATAQUE",
        "PREPARA TU ATAQUE",
        "CALCULANDO OBJETIVO"
    };

    Color colores[] = {
        COLOR_TRANSICION_HUMANO,
        COLOR_TRANSICION_HUMANO,
        COLOR_TRANSICION_IA
    };

    for (int i = 0; i < 3; i++)
    {
        comprobar(
            strcmp(
                obtenerTextoTransicionGrafica(
                    tipos[i]
                ),
                titulos[i]
            ) == 0,
            "Titulo de transicion correcto"
        );

        comprobar(
            strcmp(
                obtenerDescripcionTransicionGrafica(
                    tipos[i]
                ),
                descripciones[i]
            ) == 0,
            "Descripcion de transicion correcta"
        );

        comprobar(
            coloresIguales(
                obtenerColorTransicionGrafica(
                    tipos[i]
                ),
                colores[i]
            ),
            "Color de transicion correcto"
        );
    }

    comprobar(
        strcmp(
            obtenerTextoTransicionGrafica(
                TRANSICION_NINGUNA
            ),
            ""
        ) == 0,
        "Titulo vacio sin transicion"
    );

    comprobar(
        strcmp(
            obtenerDescripcionTransicionGrafica(
                TRANSICION_NINGUNA
            ),
            ""
        ) == 0,
        "Descripcion vacia sin transicion"
    );

    comprobar(
        coloresIguales(
            obtenerColorTransicionGrafica(
                TRANSICION_NINGUNA
            ),
            BLANK
        ),
        "Color transparente sin transicion"
    );
}

/* Grupo 9: entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    TransicionGrafica transicion;

    inicializarTransicionGrafica(&transicion);

    comprobar(
        iniciarTransicionGrafica(
            NULL,
            TRANSICION_JUGADOR_1
        ) == 0,
        "Puntero nulo rechazado"
    );

    comprobar(
        iniciarTransicionGrafica(
            &transicion,
            TRANSICION_NINGUNA
        ) == 0,
        "Tipo ninguno rechazado"
    );

    comprobar(
        iniciarTransicionGrafica(
            &transicion,
            (TipoTransicionGrafica)99
        ) == 0,
        "Tipo desconocido rechazado"
    );

    comprobar(
        !transicionGraficaActiva(NULL),
        "Consulta de puntero nulo"
    );

    comprobar(
        casiIguales(
            obtenerProgresoTransicionGrafica(NULL),
            0.0f
        ),
        "Progreso con puntero nulo"
    );

    comprobar(
        casiIguales(
            obtenerOpacidadTransicionGrafica(NULL),
            0.0f
        ),
        "Opacidad con puntero nulo"
    );

    comprobar(
        obtenerFaseTransicionGrafica(NULL) ==
        FASE_TRANSICION_INACTIVA,
        "Fase con puntero nulo"
    );

    iniciarTransicionGrafica(
        &transicion,
        TRANSICION_JUGADOR_1
    );

    actualizarTransicionGrafica(
        &transicion, 0.25f
    );

    float tiemposInvalidos[] = {
        0.0f,
        -1.0f,
        NAN,
        INFINITY
    };

    for (int i = 0; i < 4; i++)
    {
        actualizarTransicionGrafica(
            &transicion,
            tiemposInvalidos[i]
        );

        comprobar(
            casiIguales(transicion.tiempo, 0.25f) &&
            transicionGraficaActiva(&transicion),
            "Tiempo invalido ignorado"
        );
    }

    comprobar(
        iniciarTransicionGrafica(
            &transicion,
            (TipoTransicionGrafica)99
        ) == 0 &&
        transicion.tipo == TRANSICION_JUGADOR_1 &&
        casiIguales(transicion.tiempo, 0.25f),
        "Tipo invalido conserva la transicion anterior"
    );

    transicion.duracion = 0.0f;

    comprobar(
        !transicionGraficaActiva(&transicion),
        "Duracion invalida detectada"
    );

    actualizarTransicionGrafica(
        &transicion, 0.10f
    );

    comprobar(
        !transicion.activa &&
        transicion.tipo == TRANSICION_NINGUNA &&
        casiIguales(transicion.duracion, 0.80f),
        "Estado invalido reiniciado"
    );

    iniciarTransicionGrafica(
        &transicion,
        TRANSICION_TURNO_IA
    );

    transicion.tiempo = NAN;

    actualizarTransicionGrafica(
        &transicion, 0.10f
    );

    comprobar(
        !transicionGraficaActiva(&transicion) &&
        casiIguales(transicion.tiempo, 0.0f),
        "Temporizador invalido reiniciado"
    );

    iniciarTransicionGrafica(
        &transicion,
        TRANSICION_JUGADOR_2
    );

    actualizarTransicionGrafica(
        &transicion, 1000.0f
    );

    comprobar(
        !transicionGraficaActiva(&transicion),
        "Actualizacion de gran duracion segura"
    );

    inicializarTransicionGrafica(NULL);
    reiniciarTransicionGrafica(NULL);
    actualizarTransicionGrafica(NULL, 1.0f);

    comprobar(
        1,
        "Operaciones con puntero nulo sin bloqueo"
    );
}

/* Programa principal */

int main(void)
{
    printf("====================================\n");
    printf(" NAVAL ZERO - TRANSICIONES GRAFICAS\n");
    printf(" PRUEBAS DE REGRESION v0.4.0\n");
    printf("====================================\n");

    probarConfiguracion();
    probarInicializacion();
    probarTipos();
    probarOpacidad();
    probarFases();
    probarCicloVida();
    probarReinicio();
    probarTextosColores();
    probarEntradasInvalidas();

    printf("\n====================================\n");

    printf(
        "Pruebas totales: %d\n",
        pruebasTotales
    );

    printf(
        "Pruebas correctas: %d\n",
        pruebasCorrectas
    );

    printf(
        "Pruebas fallidas: %d\n",
        pruebasTotales - pruebasCorrectas
    );

    printf("====================================\n");

    if (pruebasCorrectas == pruebasTotales)
    {
        printf("RESULTADO: TODAS SUPERADAS\n");

        return 0;
    }

    printf("RESULTADO: EXISTEN FALLOS\n");

    return 1;
}
