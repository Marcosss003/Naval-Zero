#include <stdio.h>
#include <stddef.h>
#include <math.h>
#include <stdint.h>

#include "effects/animacion_disparo.h"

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

        printf(
            "[OK] %s\n",
            descripcion
        );
    }
    else
    {
        printf(
            "[ERROR] %s\n",
            descripcion
        );
    }
}

/* Comparar valores decimales */

static int casiIguales(
    float a,
    float b
)
{
    return fabsf(a - b) < 0.0001f;
}

/* Comparar posiciones */

static int posicionesIguales(
    Vector2 a,
    Vector2 b
)
{
    return casiIguales(a.x, b.x) &&
           casiIguales(a.y, b.y);
}

/* Grupo 1: configuracion visual */

static void probarConfiguracion(void)
{
    printf("\n--- CONFIGURACION ---\n");

    comprobar(
        MAX_ESTELA_DISPARO == 20,
        "Cantidad de puntos de estela"
    );

    comprobar(
        casiIguales(
            RADIO_PROYECTIL,
            5.5f
        ),
        "Radio del proyectil"
    );

    comprobar(
        casiIguales(
            RADIO_RESPLANDOR,
            14.0f
        ),
        "Radio del resplandor"
    );

    comprobar(
        casiIguales(
            SEPARACION_ESTELA,
            0.015f
        ),
        "Separacion de la estela"
    );

    comprobar(
        casiIguales(
            DURACION_EFECTO_DISPARO,
            0.65f
        ),
        "Nueva duracion del disparo"
    );
}

/* Grupo 2: inicializacion */

static void probarInicializacion(void)
{
    printf("\n--- INICIALIZACION ---\n");

    AnimacionDisparo animacion;

    inicializarAnimacionDisparo(
        &animacion
    );

    comprobar(
        animacion.activa == 0,
        "Animacion inicialmente inactiva"
    );

    comprobar(
        animacion.indiceEfecto == -1,
        "Indice inicialmente invalido"
    );

    comprobar(
        animacion.generacionEfecto == 0,
        "Generacion inicial igual a cero"
    );

    comprobar(
        posicionesIguales(
            animacion.origen,
            (Vector2){0.0f, 0.0f}
        ),
        "Origen inicial correcto"
    );

    comprobar(
        posicionesIguales(
            animacion.destino,
            (Vector2){0.0f, 0.0f}
        ),
        "Destino inicial correcto"
    );
}

/* Grupo 3: interpolacion */

static void probarInterpolacion(void)
{
    printf("\n--- INTERPOLACION ---\n");

    Vector2 origen = {
        100.0f,
        200.0f
    };

    Vector2 destino = {
        900.0f,
        400.0f
    };

    comprobar(
        posicionesIguales(
            interpolarPosicionDisparo(
                origen,
                destino,
                0.0f
            ),
            origen
        ),
        "Posicion inicial"
    );

    comprobar(
        posicionesIguales(
            interpolarPosicionDisparo(
                origen,
                destino,
                0.25f
            ),
            (Vector2){300.0f, 250.0f}
        ),
        "Posicion al 25 por ciento"
    );

    comprobar(
        posicionesIguales(
            interpolarPosicionDisparo(
                origen,
                destino,
                0.5f
            ),
            (Vector2){500.0f, 300.0f}
        ),
        "Posicion al 50 por ciento"
    );

    comprobar(
        posicionesIguales(
            interpolarPosicionDisparo(
                origen,
                destino,
                0.75f
            ),
            (Vector2){700.0f, 350.0f}
        ),
        "Posicion al 75 por ciento"
    );

    comprobar(
        posicionesIguales(
            interpolarPosicionDisparo(
                origen,
                destino,
                1.0f
            ),
            destino
        ),
        "Posicion final"
    );

    comprobar(
        posicionesIguales(
            interpolarPosicionDisparo(
                origen,
                destino,
                -1.0f
            ),
            origen
        ),
        "Limite inferior del progreso"
    );

    comprobar(
        posicionesIguales(
            interpolarPosicionDisparo(
                origen,
                destino,
                2.0f
            ),
            destino
        ),
        "Limite superior del progreso"
    );

    comprobar(
        posicionesIguales(
            interpolarPosicionDisparo(
                origen,
                destino,
                NAN
            ),
            origen
        ),
        "Progreso no numerico"
    );
}

/* Grupo 4: inicio de la animacion */

static void probarInicio(void)
{
    printf("\n--- INICIO ---\n");

    SistemaEfectosGraficos efectos;
    AnimacionDisparo animacion;

    inicializarEfectosGraficos(
        &efectos
    );

    inicializarAnimacionDisparo(
        &animacion
    );

    Vector2 origen = {
        100.0f,
        200.0f
    };

    Vector2 destino = {
        900.0f,
        400.0f
    };

    comprobar(
        iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            origen,
            destino,
            GREEN
        ),
        "Inicio correcto del disparo"
    );

    comprobar(
        animacionDisparoActiva(
            &animacion,
            &efectos
        ),
        "Animacion activa"
    );

    comprobar(
        contarEfectosGraficosActivos(
            &efectos
        ) == 1,
        "Un efecto asociado"
    );

    comprobar(
        animacion.generacionEfecto != 0,
        "Generacion asignada"
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGraficoSeguro(
            &efectos,
            animacion.indiceEfecto,
            animacion.generacionEfecto
        );

    comprobar(
        efecto != NULL &&
        efecto->tipo == EFECTO_DISPARO,
        "Tipo de efecto asociado"
    );

    comprobar(
        efecto != NULL &&
        casiIguales(
            efecto->duracion,
            0.65f
        ),
        "Duracion aplicada correctamente"
    );

    comprobar(
        posicionesIguales(
            obtenerPosicionAnimacionDisparo(
                &animacion,
                &efectos
            ),
            origen
        ),
        "Proyectil situado en el origen"
    );

    comprobar(
        !iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            origen,
            destino,
            RED
        ),
        "Rechazo de un segundo disparo"
    );

    comprobar(
        contarEfectosGraficosActivos(
            &efectos
        ) == 1,
        "Sin efectos duplicados"
    );
}

/* Grupo 5: movimiento y finalizacion */

static void probarMovimiento(void)
{
    printf("\n--- MOVIMIENTO ---\n");

    SistemaEfectosGraficos efectos;
    AnimacionDisparo animacion;

    inicializarEfectosGraficos(
        &efectos
    );

    inicializarAnimacionDisparo(
        &animacion
    );

    Vector2 origen = {
        100.0f,
        200.0f
    };

    Vector2 destino = {
        900.0f,
        400.0f
    };

    comprobar(
        iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            origen,
            destino,
            GREEN
        ),
        "Inicio de la prueba de movimiento"
    );

    float mitad =
        DURACION_EFECTO_DISPARO * 0.5f;

    actualizarEfectosGraficos(
        &efectos,
        mitad
    );

    actualizarAnimacionDisparo(
        &animacion,
        &efectos
    );

    comprobar(
        casiIguales(
            obtenerProgresoAnimacionDisparo(
                &animacion,
                &efectos
            ),
            0.5f
        ),
        "Progreso del 50 por ciento"
    );

    comprobar(
        posicionesIguales(
            obtenerPosicionAnimacionDisparo(
                &animacion,
                &efectos
            ),
            (Vector2){500.0f, 300.0f}
        ),
        "Posicion intermedia correcta"
    );

    comprobar(
        animacionDisparoActiva(
            &animacion,
            &efectos
        ),
        "Disparo activo durante el recorrido"
    );

    actualizarEfectosGraficos(
        &efectos,
        mitad
    );

    actualizarAnimacionDisparo(
        &animacion,
        &efectos
    );

    comprobar(
        !animacionDisparoActiva(
            &animacion,
            &efectos
        ),
        "Disparo finalizado"
    );

    comprobar(
        posicionesIguales(
            obtenerPosicionAnimacionDisparo(
                &animacion,
                &efectos
            ),
            destino
        ),
        "Proyectil alcanza el destino"
    );

    comprobar(
        animacion.indiceEfecto == -1,
        "Indice liberado"
    );

    comprobar(
        animacion.generacionEfecto == 0,
        "Referencia de generacion eliminada"
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &efectos
        ),
        "Sin efectos residuales"
    );
}

/* Grupo 6: reinicio */

static void probarReinicio(void)
{
    printf("\n--- REINICIO ---\n");

    SistemaEfectosGraficos efectos;
    AnimacionDisparo animacion;

    inicializarEfectosGraficos(
        &efectos
    );

    inicializarAnimacionDisparo(
        &animacion
    );

    comprobar(
        iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            (Vector2){100.0f, 100.0f},
            (Vector2){900.0f, 400.0f},
            GREEN
        ),
        "Disparo previo al reinicio"
    );

    reiniciarAnimacionDisparo(
        &animacion,
        &efectos
    );

    comprobar(
        !animacion.activa,
        "Animacion desactivada"
    );

    comprobar(
        animacion.indiceEfecto == -1,
        "Indice reiniciado"
    );

    comprobar(
        animacion.generacionEfecto == 0,
        "Generacion reiniciada"
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &efectos
        ),
        "Efecto asociado eliminado"
    );

    comprobar(
        iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            (Vector2){900.0f, 400.0f},
            (Vector2){100.0f, 100.0f},
            RED
        ),
        "Nuevo disparo tras reiniciar"
    );
}

/* Grupo 7: referencias antiguas */

static void probarReferenciasAntiguas(void)
{
    printf("\n--- REFERENCIAS ANTIGUAS ---\n");

    SistemaEfectosGraficos efectos;
    AnimacionDisparo animacion;

    inicializarEfectosGraficos(
        &efectos
    );

    inicializarAnimacionDisparo(
        &animacion
    );

    comprobar(
        iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            (Vector2){100.0f, 100.0f},
            (Vector2){900.0f, 400.0f},
            GREEN
        ),
        "Disparo original creado"
    );

    int indice =
        animacion.indiceEfecto;

    uint64_t generacion =
        animacion.generacionEfecto;

    desactivarEfectoGrafico(
        &efectos,
        indice
    );

    int nuevoIndice =
        crearEfectoGrafico(
            &efectos,
            EFECTO_DISPARO,
            900.0f,
            400.0f
        );

    comprobar(
        nuevoIndice == indice,
        "Posicion del efecto reutilizada"
    );

    comprobar(
        obtenerEfectoGraficoSeguro(
            &efectos,
            nuevoIndice,
            generacion
        ) == NULL,
        "Generacion antigua rechazada"
    );

    comprobar(
        !animacionDisparoActiva(
            &animacion,
            &efectos
        ),
        "Animacion antigua invalidada"
    );

    reiniciarAnimacionDisparo(
        &animacion,
        &efectos
    );

    comprobar(
        obtenerEfectoGrafico(
            &efectos,
            nuevoIndice
        ) != NULL,
        "El reinicio conserva el nuevo efecto"
    );

    comprobar(
        animacion.generacionEfecto == 0,
        "Referencia antigua eliminada"
    );
}

/* Grupo 8: entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    SistemaEfectosGraficos efectos;
    AnimacionDisparo animacion;

    inicializarEfectosGraficos(
        &efectos
    );

    inicializarAnimacionDisparo(
        &animacion
    );

    Vector2 origen = {
        100.0f,
        100.0f
    };

    Vector2 destino = {
        900.0f,
        400.0f
    };

    comprobar(
        !iniciarAnimacionDisparo(
            NULL,
            &efectos,
            origen,
            destino,
            GREEN
        ),
        "Animacion nula rechazada"
    );

    comprobar(
        !iniciarAnimacionDisparo(
            &animacion,
            NULL,
            origen,
            destino,
            GREEN
        ),
        "Sistema nulo rechazado"
    );

    comprobar(
        !iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            (Vector2){NAN, 100.0f},
            destino,
            GREEN
        ),
        "Origen invalido rechazado"
    );

    comprobar(
        !iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            origen,
            (Vector2){INFINITY, 400.0f},
            GREEN
        ),
        "Destino invalido rechazado"
    );

    comprobar(
        !animacionDisparoActiva(
            NULL,
            &efectos
        ),
        "Consulta de animacion nula"
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &efectos
        ),
        "Sin efectos tras entradas invalidas"
    );

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        crearEfectoGrafico(
            &efectos,
            EFECTO_AGUA,
            (float)i,
            100.0f
        );
    }

    comprobar(
        !iniciarAnimacionDisparo(
            &animacion,
            &efectos,
            origen,
            destino,
            GREEN
        ),
        "Disparo rechazado con sistema lleno"
    );

    comprobar(
        !animacion.activa,
        "Animacion permanece inactiva"
    );
}

/* Programa principal */

int main(void)
{
    printf(
        "====================================\n"
    );

    printf(
        " NAVAL ZERO - ANIMACION DISPARO\n"
    );

    printf(
        " PRUEBAS DE REGRESION v0.4.0\n"
    );

    printf(
        "====================================\n"
    );

    probarConfiguracion();
    probarInicializacion();
    probarInterpolacion();
    probarInicio();
    probarMovimiento();
    probarReinicio();
    probarReferenciasAntiguas();
    probarEntradasInvalidas();

    printf(
        "\n====================================\n"
    );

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

    printf(
        "====================================\n"
    );

    if (pruebasCorrectas == pruebasTotales)
    {
        printf(
            "RESULTADO: TODAS SUPERADAS\n"
        );

        return 0;
    }

    printf(
        "RESULTADO: EXISTEN FALLOS\n"
    );

    return 1;
}
