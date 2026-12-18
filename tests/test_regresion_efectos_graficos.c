#include <stdio.h>
#include <stddef.h>
#include <math.h>
#include <stdint.h>

#include "effects/efectos_graficos.h"

/* Contadores de pruebas */

static int pruebasTotales = 0;
static int pruebasCorrectas = 0;

/* Registrar el resultado de una prueba */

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

/* Grupo 1: duraciones */

static void probarDuraciones(void)
{
    printf("\n--- DURACIONES ---\n");

    comprobar(
        casiIguales(
            obtenerDuracionEfectoGrafico(
                EFECTO_DISPARO
            ),
            0.65f
        ),
        "Duracion del disparo"
    );

    comprobar(
        casiIguales(
            obtenerDuracionEfectoGrafico(
                EFECTO_AGUA
            ),
            1.30f
        ),
        "Duracion del agua"
    );

    comprobar(
        casiIguales(
            obtenerDuracionEfectoGrafico(
                EFECTO_IMPACTO
            ),
            1.20f
        ),
        "Duracion del impacto"
    );

    comprobar(
        casiIguales(
            obtenerDuracionEfectoGrafico(
                EFECTO_HUNDIMIENTO
            ),
            2.00f
        ),
        "Duracion del hundimiento"
    );

    comprobar(
        obtenerDuracionEfectoGrafico(
            EFECTO_NINGUNO
        ) == 0.0f,
        "Duracion de un efecto inexistente"
    );
}

/* Grupo 2: inicializacion */

static void probarInicializacion(void)
{
    printf("\n--- INICIALIZACION ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    comprobar(
        contarEfectosGraficosActivos(
            &sistema
        ) == 0,
        "Sistema inicialmente vacio"
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &sistema
        ),
        "No existen efectos activos"
    );

    comprobar(
        sistema.ultimaGeneracion == 0,
        "Generacion inicial igual a cero"
    );

    int correcto = 1;

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        if (obtenerEfectoGrafico(
                &sistema,
                i
            ) != NULL)
        {
            correcto = 0;
        }
    }

    comprobar(
        correcto,
        "Todas las posiciones estan libres"
    );
}

/* Grupo 3: creacion */

static void probarCreacion(void)
{
    printf("\n--- CREACION ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    int indice = crearEfectoGrafico(
        &sistema,
        EFECTO_AGUA,
        100.0f,
        200.0f
    );

    comprobar(
        indice == 0,
        "Primer indice disponible"
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &sistema,
            indice
        );

    comprobar(
        efecto != NULL,
        "Efecto creado correctamente"
    );

    comprobar(
        efecto != NULL &&
        efecto->tipo == EFECTO_AGUA,
        "Tipo de efecto correcto"
    );

    comprobar(
        efecto != NULL &&
        casiIguales(efecto->x, 100.0f) &&
        casiIguales(efecto->y, 200.0f),
        "Posicion correcta"
    );

    comprobar(
        efecto != NULL &&
        casiIguales(
            efecto->duracion,
            1.30f
        ),
        "Nueva duracion aplicada"
    );

    comprobar(
        efecto != NULL &&
        efecto->generacion != 0,
        "Generacion valida"
    );

    comprobar(
        efectoGraficoVisible(efecto),
        "Efecto visible inmediatamente"
    );
}

/* Grupo 4: ciclo de vida */

static void probarCicloVida(void)
{
    printf("\n--- CICLO DE VIDA ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    int indice =
        crearEfectoGraficoPersonalizado(
            &sistema,
            EFECTO_IMPACTO,
            100.0f,
            100.0f,
            2.0f
        );

    actualizarEfectosGraficos(
        &sistema,
        0.5f
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &sistema,
            indice
        );

    comprobar(
        efecto != NULL &&
        casiIguales(
            obtenerProgresoEfectoGrafico(
                efecto
            ),
            0.25f
        ),
        "Progreso del 25 por ciento"
    );

    actualizarEfectosGraficos(
        &sistema,
        0.5f
    );

    efecto = obtenerEfectoGrafico(
        &sistema,
        indice
    );

    comprobar(
        efecto != NULL &&
        casiIguales(
            obtenerProgresoEfectoGrafico(
                efecto
            ),
            0.5f
        ),
        "Progreso del 50 por ciento"
    );

    actualizarEfectosGraficos(
        &sistema,
        1.0f
    );

    comprobar(
        obtenerEfectoGrafico(
            &sistema,
            indice
        ) == NULL,
        "Efecto eliminado al finalizar"
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &sistema
        ),
        "Sistema vacio tras finalizar"
    );
}

/* Grupo 5: efectos con retraso */

static void probarRetrasos(void)
{
    printf("\n--- RETRASOS ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    int indice =
        crearEfectoGraficoConRetraso(
            &sistema,
            EFECTO_HUNDIMIENTO,
            100.0f,
            100.0f,
            2.0f,
            0.5f
        );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &sistema,
            indice
        );

    comprobar(
        efecto != NULL &&
        !efectoGraficoVisible(efecto),
        "Efecto inicialmente invisible"
    );

    comprobar(
        existenEfectosGraficosActivos(
            &sistema
        ),
        "Efecto pendiente contabilizado"
    );

    actualizarEfectosGraficos(
        &sistema,
        0.25f
    );

    efecto = obtenerEfectoGrafico(
        &sistema,
        indice
    );

    comprobar(
        efecto != NULL &&
        !efectoGraficoVisible(efecto),
        "Invisible antes del retraso"
    );

    actualizarEfectosGraficos(
        &sistema,
        0.25f
    );

    efecto = obtenerEfectoGrafico(
        &sistema,
        indice
    );

    comprobar(
        efecto != NULL &&
        efectoGraficoVisible(efecto),
        "Visible al terminar el retraso"
    );

    comprobar(
        efecto != NULL &&
        casiIguales(
            obtenerProgresoVisibleEfectoGrafico(
                efecto
            ),
            0.0f
        ),
        "Inicio del progreso visible"
    );

    actualizarEfectosGraficos(
        &sistema,
        0.75f
    );

    efecto = obtenerEfectoGrafico(
        &sistema,
        indice
    );

    comprobar(
        efecto != NULL &&
        casiIguales(
            obtenerProgresoVisibleEfectoGrafico(
                efecto
            ),
            0.5f
        ),
        "Mitad de la fase visible"
    );

    actualizarEfectosGraficos(
        &sistema,
        0.75f
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &sistema
        ),
        "Finalizacion del efecto retrasado"
    );
}

/* Grupo 6: capacidad maxima */

static void probarCapacidad(void)
{
    printf("\n--- CAPACIDAD ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    int creados = 0;

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        if (crearEfectoGrafico(
                &sistema,
                EFECTO_AGUA,
                (float)i,
                100.0f
            ) >= 0)
        {
            creados++;
        }
    }

    comprobar(
        creados == 32,
        "Creacion de 32 efectos"
    );

    comprobar(
        contarEfectosGraficosActivos(
            &sistema
        ) == 32,
        "Capacidad maxima alcanzada"
    );

    comprobar(
        crearEfectoGrafico(
            &sistema,
            EFECTO_AGUA,
            0.0f,
            0.0f
        ) == -1,
        "Rechazo de un efecto adicional"
    );

    comprobar(
        desactivarEfectoGrafico(
            &sistema,
            5
        ),
        "Liberacion de una posicion"
    );

    comprobar(
        crearEfectoGrafico(
            &sistema,
            EFECTO_IMPACTO,
            0.0f,
            0.0f
        ) == 5,
        "Reutilizacion de posicion libre"
    );
}

/* Grupo 7: generaciones y reinicio */

static void probarGeneraciones(void)
{
    printf("\n--- GENERACIONES ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    int indice = crearEfectoGrafico(
        &sistema,
        EFECTO_DISPARO,
        0.0f,
        0.0f
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &sistema,
            indice
        );

    comprobar(
        efecto != NULL,
        "Primer efecto disponible"
    );

    if (efecto == NULL)
    {
        return;
    }

    uint64_t generacionAnterior =
        efecto->generacion;

    comprobar(
        obtenerEfectoGraficoSeguro(
            &sistema,
            indice,
            generacionAnterior
        ) != NULL,
        "Acceso mediante generacion valida"
    );

    desactivarEfectoGrafico(
        &sistema,
        indice
    );

    int nuevoIndice =
        crearEfectoGrafico(
            &sistema,
            EFECTO_AGUA,
            0.0f,
            0.0f
        );

    comprobar(
        nuevoIndice == indice,
        "Reutilizacion del mismo indice"
    );

    comprobar(
        obtenerEfectoGraficoSeguro(
            &sistema,
            nuevoIndice,
            generacionAnterior
        ) == NULL,
        "Rechazo de referencia antigua"
    );

    uint64_t ultimaGeneracion =
        sistema.ultimaGeneracion;

    reiniciarEfectosGraficos(
        &sistema
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &sistema
        ),
        "Reinicio elimina todos los efectos"
    );

    comprobar(
        sistema.ultimaGeneracion ==
        ultimaGeneracion,
        "Reinicio conserva la generacion"
    );

    nuevoIndice = crearEfectoGrafico(
        &sistema,
        EFECTO_IMPACTO,
        0.0f,
        0.0f
    );

    efecto = obtenerEfectoGrafico(
        &sistema,
        nuevoIndice
    );

    comprobar(
        efecto != NULL &&
        efecto->generacion >
        ultimaGeneracion,
        "Nueva generacion tras reiniciar"
    );

    sistema.ultimaGeneracion =
        UINT64_MAX;

    comprobar(
        crearEfectoGrafico(
            &sistema,
            EFECTO_AGUA,
            0.0f,
            0.0f
        ) == -1,
        "Proteccion contra desbordamiento"
    );
}

/* Grupo 8: entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    comprobar(
        crearEfectoGrafico(
            NULL,
            EFECTO_AGUA,
            0.0f,
            0.0f
        ) == -1,
        "Sistema nulo"
    );

    comprobar(
        crearEfectoGrafico(
            &sistema,
            EFECTO_NINGUNO,
            0.0f,
            0.0f
        ) == -1,
        "Tipo invalido"
    );

    comprobar(
        crearEfectoGrafico(
            &sistema,
            EFECTO_AGUA,
            NAN,
            0.0f
        ) == -1,
        "Coordenada no numerica"
    );

    comprobar(
        crearEfectoGraficoPersonalizado(
            &sistema,
            EFECTO_AGUA,
            0.0f,
            0.0f,
            -1.0f
        ) == -1,
        "Duracion negativa"
    );

    comprobar(
        crearEfectoGraficoConRetraso(
            &sistema,
            EFECTO_AGUA,
            0.0f,
            0.0f,
            1.0f,
            1.0f
        ) == -1,
        "Retraso igual a la duracion"
    );

    comprobar(
        obtenerEfectoGrafico(
            &sistema,
            -1
        ) == NULL,
        "Indice negativo"
    );

    comprobar(
        obtenerEfectoGrafico(
            &sistema,
            MAX_EFECTOS_GRAFICOS
        ) == NULL,
        "Indice fuera de rango"
    );

    int indice = crearEfectoGrafico(
        &sistema,
        EFECTO_AGUA,
        0.0f,
        0.0f
    );

    actualizarEfectosGraficos(
        &sistema,
        -1.0f
    );

    actualizarEfectosGraficos(
        &sistema,
        NAN
    );

    actualizarEfectosGraficos(
        &sistema,
        INFINITY
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &sistema,
            indice
        );

    comprobar(
        efecto != NULL &&
        efecto->tiempo == 0.0f,
        "Tiempos invalidos ignorados"
    );

    actualizarEfectosGraficos(
        &sistema,
        100.0f
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &sistema
        ),
        "Actualizacion de gran duracion"
    );
}

/* Programa principal de pruebas */

int main(void)
{
    printf(
        "====================================\n"
    );

    printf(
        " NAVAL ZERO - EFECTOS GRAFICOS\n"
    );

    printf(
        " PRUEBAS DE REGRESION v0.4.0\n"
    );

    printf(
        "====================================\n"
    );

    probarDuraciones();
    probarInicializacion();
    probarCreacion();
    probarCicloVida();
    probarRetrasos();
    probarCapacidad();
    probarGeneraciones();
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
