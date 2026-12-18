#include <stdio.h>
#include <stddef.h>
#include <math.h>

#include "effects/efecto_agua.h"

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

/* Grupo 1: configuracion visual */

static void probarConfiguracion(void)
{
    printf("\n--- CONFIGURACION ---\n");

    comprobar(
        NUM_ONDAS_AGUA == 4,
        "Cantidad de ondas"
    );

    comprobar(
        NUM_PARTICULAS_AGUA == 16,
        "Cantidad de particulas"
    );

    comprobar(
        casiIguales(
            RADIO_MINIMO_AGUA,
            4.0f
        ),
        "Radio minimo"
    );

    comprobar(
        casiIguales(
            RADIO_MAXIMO_AGUA,
            60.0f
        ),
        "Radio maximo"
    );

    comprobar(
        casiIguales(
            RETRASO_ONDAS_AGUA,
            0.14f
        ),
        "Retraso entre ondas"
    );

    comprobar(
        casiIguales(
            DISTANCIA_PARTICULAS_AGUA,
            44.0f
        ),
        "Distancia de las particulas"
    );

    comprobar(
        casiIguales(
            DURACION_EFECTO_AGUA,
            1.30f
        ),
        "Duracion del efecto"
    );

    Color colorOnda =
        COLOR_EFECTO_AGUA;

    comprobar(
        colorOnda.r == 100 &&
        colorOnda.g == 195 &&
        colorOnda.b == 255 &&
        colorOnda.a == 255,
        "Color de las ondas"
    );

    Color colorSalpicadura =
        COLOR_SALPICADURA_AGUA;

    comprobar(
        colorSalpicadura.r == 200 &&
        colorSalpicadura.g == 240 &&
        colorSalpicadura.b == 255 &&
        colorSalpicadura.a == 255,
        "Color de las salpicaduras"
    );
}

/* Grupo 2: progreso de las ondas */

static void probarProgresoOndas(void)
{
    printf("\n--- PROGRESO DE ONDAS ---\n");

    comprobar(
        casiIguales(
            calcularProgresoOndaAgua(
                0.0f,
                0
            ),
            0.0f
        ),
        "Primera onda al inicio"
    );

    comprobar(
        casiIguales(
            calcularProgresoOndaAgua(
                0.5f,
                0
            ),
            0.5f
        ),
        "Primera onda al 50 por ciento"
    );

    comprobar(
        casiIguales(
            calcularProgresoOndaAgua(
                1.0f,
                0
            ),
            1.0f
        ),
        "Primera onda finalizada"
    );

    comprobar(
        calcularProgresoOndaAgua(
            0.10f,
            1
        ) < 0.0f,
        "Segunda onda pendiente"
    );

    comprobar(
        casiIguales(
            calcularProgresoOndaAgua(
                0.14f,
                1
            ),
            0.0f
        ),
        "Inicio de la segunda onda"
    );

    comprobar(
        casiIguales(
            calcularProgresoOndaAgua(
                0.57f,
                1
            ),
            0.5f
        ),
        "Segunda onda a mitad de recorrido"
    );

    comprobar(
        calcularProgresoOndaAgua(
            0.20f,
            2
        ) < 0.0f,
        "Tercera onda pendiente"
    );

    comprobar(
        casiIguales(
            calcularProgresoOndaAgua(
                0.28f,
                2
            ),
            0.0f
        ),
        "Inicio de la tercera onda"
    );

    comprobar(
        calcularProgresoOndaAgua(
            0.40f,
            3
        ) < 0.0f,
        "Cuarta onda pendiente"
    );

    comprobar(
        casiIguales(
            calcularProgresoOndaAgua(
                3.0f * RETRASO_ONDAS_AGUA,
                3
            ),
            0.0f
        ),
        "Inicio de la cuarta onda"
    );

    int todasFinalizadas = 1;

    for (int i = 0;
         i < NUM_ONDAS_AGUA;
         i++)
    {
        if (!casiIguales(
                calcularProgresoOndaAgua(
                    1.0f,
                    i
                ),
                1.0f
            ))
        {
            todasFinalizadas = 0;
        }
    }

    comprobar(
        todasFinalizadas,
        "Todas las ondas finalizan juntas"
    );
}

/* Grupo 3: expansion de las ondas */

static void probarRadios(void)
{
    printf("\n--- RADIOS ---\n");

    comprobar(
        casiIguales(
            calcularRadioOndaAgua(0.0f),
            4.0f
        ),
        "Radio inicial"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaAgua(0.25f),
            18.0f
        ),
        "Radio al 25 por ciento"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaAgua(0.5f),
            32.0f
        ),
        "Radio al 50 por ciento"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaAgua(0.75f),
            46.0f
        ),
        "Radio al 75 por ciento"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaAgua(1.0f),
            60.0f
        ),
        "Radio final"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaAgua(-1.0f),
            4.0f
        ),
        "Limite inferior del radio"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaAgua(2.0f),
            60.0f
        ),
        "Limite superior del radio"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaAgua(NAN),
            4.0f
        ),
        "Radio con progreso invalido"
    );
}

/* Grupo 4: opacidad */

static void probarOpacidad(void)
{
    printf("\n--- OPACIDAD ---\n");

    comprobar(
        casiIguales(
            calcularOpacidadOndaAgua(0.0f),
            1.0f
        ),
        "Opacidad inicial"
    );

    comprobar(
        casiIguales(
            calcularOpacidadOndaAgua(0.25f),
            0.5625f
        ),
        "Opacidad al 25 por ciento"
    );

    comprobar(
        casiIguales(
            calcularOpacidadOndaAgua(0.5f),
            0.25f
        ),
        "Opacidad al 50 por ciento"
    );

    comprobar(
        casiIguales(
            calcularOpacidadOndaAgua(0.75f),
            0.0625f
        ),
        "Opacidad al 75 por ciento"
    );

    comprobar(
        casiIguales(
            calcularOpacidadOndaAgua(1.0f),
            0.0f
        ),
        "Opacidad final"
    );

    comprobar(
        casiIguales(
            calcularOpacidadOndaAgua(-1.0f),
            1.0f
        ),
        "Limite inferior del progreso"
    );

    comprobar(
        casiIguales(
            calcularOpacidadOndaAgua(2.0f),
            0.0f
        ),
        "Limite superior del progreso"
    );

    comprobar(
        casiIguales(
            calcularOpacidadOndaAgua(NAN),
            1.0f
        ),
        "Opacidad con progreso invalido"
    );
}

/* Grupo 5: creacion del efecto */

static void probarCreacion(void)
{
    printf("\n--- CREACION ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    int indice = crearEfectoAgua(
        &sistema,
        (Vector2){500.0f, 350.0f}
    );

    comprobar(
        indice >= 0,
        "Efecto de agua creado"
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &sistema,
            indice
        );

    comprobar(
        efecto != NULL,
        "Efecto disponible"
    );

    comprobar(
        efecto != NULL &&
        efecto->tipo == EFECTO_AGUA,
        "Tipo de efecto correcto"
    );

    comprobar(
        efecto != NULL &&
        casiIguales(efecto->x, 500.0f) &&
        casiIguales(efecto->y, 350.0f),
        "Centro del efecto correcto"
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
        efecto->tiempo == 0.0f,
        "Tiempo inicial correcto"
    );

    comprobar(
        efectoGraficoVisible(efecto),
        "Efecto visible inmediatamente"
    );

    comprobar(
        contarEfectosGraficosActivos(
            &sistema
        ) == 1,
        "Un unico efecto registrado"
    );
}

/* Grupo 6: ciclo de vida */

static void probarCicloVida(void)
{
    printf("\n--- CICLO DE VIDA ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    int indice = crearEfectoAgua(
        &sistema,
        (Vector2){500.0f, 350.0f}
    );

    comprobar(
        indice >= 0,
        "Inicio del ciclo de vida"
    );

    float mitad =
        DURACION_EFECTO_AGUA * 0.5f;

    actualizarEfectosGraficos(
        &sistema,
        mitad
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &sistema,
            indice
        );

    comprobar(
        efecto != NULL,
        "Efecto activo a mitad de duracion"
    );

    comprobar(
        efecto != NULL &&
        casiIguales(
            obtenerProgresoEfectoGrafico(
                efecto
            ),
            0.5f
        ),
        "Progreso temporal correcto"
    );

    int ondasVisibles = 0;

    for (int i = 0;
         i < NUM_ONDAS_AGUA;
         i++)
    {
        if (calcularProgresoOndaAgua(
                0.5f,
                i
            ) >= 0.0f)
        {
            ondasVisibles++;
        }
    }

    comprobar(
        ondasVisibles == 4,
        "Cuatro ondas iniciadas a mitad de tiempo"
    );

    actualizarEfectosGraficos(
        &sistema,
        mitad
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
        "Sin efectos residuales"
    );
}

/* Grupo 7: efectos simultaneos */

static void probarEfectosSimultaneos(void)
{
    printf("\n--- EFECTOS SIMULTANEOS ---\n");

    SistemaEfectosGraficos sistema;

    inicializarEfectosGraficos(
        &sistema
    );

    int primero = crearEfectoAgua(
        &sistema,
        (Vector2){100.0f, 100.0f}
    );

    float mitad =
        DURACION_EFECTO_AGUA * 0.5f;

    actualizarEfectosGraficos(
        &sistema,
        mitad
    );

    int segundo = crearEfectoAgua(
        &sistema,
        (Vector2){200.0f, 200.0f}
    );

    comprobar(
        primero >= 0 &&
        segundo >= 0 &&
        primero != segundo,
        "Efectos con indices diferentes"
    );

    comprobar(
        contarEfectosGraficosActivos(
            &sistema
        ) == 2,
        "Dos efectos simultaneos"
    );

    actualizarEfectosGraficos(
        &sistema,
        mitad
    );

    comprobar(
        obtenerEfectoGrafico(
            &sistema,
            primero
        ) == NULL,
        "Primer efecto finalizado"
    );

    comprobar(
        obtenerEfectoGrafico(
            &sistema,
            segundo
        ) != NULL,
        "Segundo efecto permanece activo"
    );

    actualizarEfectosGraficos(
        &sistema,
        mitad
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &sistema
        ),
        "Ambos efectos finalizados"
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
        calcularProgresoOndaAgua(
            0.5f,
            -1
        ) < 0.0f,
        "Indice de onda negativo"
    );

    comprobar(
        calcularProgresoOndaAgua(
            0.5f,
            NUM_ONDAS_AGUA
        ) < 0.0f,
        "Indice de onda fuera de rango"
    );

    comprobar(
        calcularProgresoOndaAgua(
            NAN,
            0
        ) < 0.0f,
        "Progreso no numerico"
    );

    comprobar(
        calcularProgresoOndaAgua(
            INFINITY,
            0
        ) < 0.0f,
        "Progreso infinito"
    );

    comprobar(
        crearEfectoAgua(
            NULL,
            (Vector2){100.0f, 100.0f}
        ) == -1,
        "Sistema nulo rechazado"
    );

    comprobar(
        crearEfectoAgua(
            &sistema,
            (Vector2){NAN, 100.0f}
        ) == -1,
        "Coordenada no numerica"
    );

    comprobar(
        crearEfectoAgua(
            &sistema,
            (Vector2){100.0f, INFINITY}
        ) == -1,
        "Coordenada infinita"
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &sistema
        ),
        "Sin efectos invalidos registrados"
    );

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        crearEfectoAgua(
            &sistema,
            (Vector2){(float)i, 100.0f}
        );
    }

    comprobar(
        crearEfectoAgua(
            &sistema,
            (Vector2){500.0f, 350.0f}
        ) == -1,
        "Sistema lleno correctamente protegido"
    );
}

/* Programa principal */

int main(void)
{
    printf(
        "====================================\n"
    );

    printf(
        " NAVAL ZERO - EFECTO DE AGUA\n"
    );

    printf(
        " PRUEBAS DE REGRESION v0.4.0\n"
    );

    printf(
        "====================================\n"
    );

    probarConfiguracion();
    probarProgresoOndas();
    probarRadios();
    probarOpacidad();
    probarCreacion();
    probarCicloVida();
    probarEfectosSimultaneos();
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
