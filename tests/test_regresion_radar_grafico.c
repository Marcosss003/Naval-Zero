#include <stdio.h>
#include <stddef.h>
#include <math.h>

#include "effects/radar_grafico.h"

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

/* Comparar vectores */

static int vectoresIguales(Vector2 a, Vector2 b)
{
    return casiIguales(a.x, b.x) &&
           casiIguales(a.y, b.y);
}

/* Grupo 1: configuracion */

static void probarConfiguracion(void)
{
    printf("\n--- CONFIGURACION ---\n");

    comprobar(
        casiIguales(VELOCIDAD_RADAR_GRAFICO, 90.0f),
        "Velocidad angular predeterminada"
    );

    comprobar(
        casiIguales(ANGULO_ESTELA_RADAR, 65.0f),
        "Amplitud angular de la estela"
    );

    comprobar(
        NUM_SEGMENTOS_ESTELA_RADAR == 32,
        "Cantidad de segmentos de la estela"
    );

    comprobar(
        NUM_CIRCULOS_RADAR == 4,
        "Cantidad de circulos concentricos"
    );

    comprobar(
        NUM_MARCAS_RADAR == 36,
        "Cantidad de marcas angulares"
    );
}

/* Grupo 2: inicializacion y reinicio */

static void probarInicializacion(void)
{
    printf("\n--- INICIALIZACION Y REINICIO ---\n");

    RadarGrafico radar;

    inicializarRadarGrafico(&radar);

    comprobar(
        casiIguales(radar.angulo, 0.0f),
        "Angulo inicial correcto"
    );

    comprobar(
        casiIguales(radar.velocidad, 90.0f),
        "Velocidad inicial correcta"
    );

    comprobar(
        radarGraficoActivo(&radar),
        "Radar activo inicialmente"
    );

    comprobar(
        casiIguales(
            obtenerPeriodoRadarGrafico(&radar),
            4.0f
        ),
        "Periodo inicial de cuatro segundos"
    );

    radar.angulo = 180.0f;

    configurarVelocidadRadarGrafico(
        &radar, 180.0f
    );

    desactivarRadarGrafico(&radar);

    reiniciarRadarGrafico(&radar);

    comprobar(
        casiIguales(radar.angulo, 0.0f),
        "Angulo restaurado"
    );

    comprobar(
        casiIguales(radar.velocidad, 90.0f),
        "Velocidad restaurada"
    );

    comprobar(
        radarGraficoActivo(&radar),
        "Radar reactivado tras reiniciar"
    );
}

/* Grupo 3: normalizacion angular */

static void probarNormalizacion(void)
{
    printf("\n--- NORMALIZACION ANGULAR ---\n");

    comprobar(
        casiIguales(
            normalizarAnguloRadar(0.0f), 0.0f
        ),
        "Angulo cero"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(90.0f), 90.0f
        ),
        "Angulo positivo valido"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(359.0f), 359.0f
        ),
        "Angulo cercano al limite"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(360.0f), 0.0f
        ),
        "Una vuelta completa"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(450.0f), 90.0f
        ),
        "Una vuelta y un cuarto"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(1080.0f), 0.0f
        ),
        "Tres vueltas completas"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(-90.0f), 270.0f
        ),
        "Angulo negativo"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(-450.0f), 270.0f
        ),
        "Angulo negativo con vuelta completa"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(NAN), 0.0f
        ),
        "Angulo no numerico"
    );

    comprobar(
        casiIguales(
            normalizarAnguloRadar(INFINITY), 0.0f
        ),
        "Angulo infinito"
    );
}

/* Grupo 4: velocidad y periodo */

static void probarVelocidad(void)
{
    printf("\n--- VELOCIDAD Y PERIODO ---\n");

    RadarGrafico radar;

    inicializarRadarGrafico(&radar);

    comprobar(
        configurarVelocidadRadarGrafico(
            &radar, 180.0f
        ) == 1,
        "Configuracion de velocidad valida"
    );

    comprobar(
        casiIguales(radar.velocidad, 180.0f),
        "Nueva velocidad almacenada"
    );

    comprobar(
        casiIguales(
            obtenerPeriodoRadarGrafico(&radar),
            2.0f
        ),
        "Periodo de dos segundos"
    );

    comprobar(
        configurarVelocidadRadarGrafico(
            &radar, 45.0f
        ) == 1,
        "Configuracion de velocidad reducida"
    );

    comprobar(
        casiIguales(
            obtenerPeriodoRadarGrafico(&radar),
            8.0f
        ),
        "Periodo de ocho segundos"
    );

    comprobar(
        configurarVelocidadRadarGrafico(
            &radar, 0.0f
        ) == 0,
        "Velocidad cero rechazada"
    );

    comprobar(
        configurarVelocidadRadarGrafico(
            &radar, -90.0f
        ) == 0,
        "Velocidad negativa rechazada"
    );

    comprobar(
        configurarVelocidadRadarGrafico(
            &radar, NAN
        ) == 0,
        "Velocidad no numerica rechazada"
    );

    comprobar(
        configurarVelocidadRadarGrafico(
            &radar, INFINITY
        ) == 0,
        "Velocidad infinita rechazada"
    );

    comprobar(
        casiIguales(radar.velocidad, 45.0f),
        "Velocidad anterior conservada"
    );
}

/* Grupo 5: rotacion */

static void probarRotacion(void)
{
    printf("\n--- ROTACION ---\n");

    RadarGrafico radar;

    inicializarRadarGrafico(&radar);

    actualizarRadarGrafico(&radar, 0.5f);

    comprobar(
        casiIguales(radar.angulo, 45.0f),
        "Rotacion tras medio segundo"
    );

    actualizarRadarGrafico(&radar, 0.5f);

    comprobar(
        casiIguales(radar.angulo, 90.0f),
        "Rotacion tras un segundo"
    );

    actualizarRadarGrafico(&radar, 1.0f);

    comprobar(
        casiIguales(radar.angulo, 180.0f),
        "Rotacion tras dos segundos"
    );

    actualizarRadarGrafico(&radar, 1.0f);

    comprobar(
        casiIguales(radar.angulo, 270.0f),
        "Rotacion tras tres segundos"
    );

    actualizarRadarGrafico(&radar, 1.0f);

    comprobar(
        casiIguales(radar.angulo, 0.0f),
        "Vuelta completa tras cuatro segundos"
    );

    actualizarRadarGrafico(&radar, 4.5f);

    comprobar(
        casiIguales(radar.angulo, 45.0f),
        "Actualizacion superior a una vuelta"
    );

    actualizarRadarGrafico(&radar, 4000.0f);

    comprobar(
        casiIguales(radar.angulo, 45.0f),
        "Conservacion tras mil vueltas completas"
    );

    configurarVelocidadRadarGrafico(
        &radar, 180.0f
    );

    actualizarRadarGrafico(&radar, 0.5f);

    comprobar(
        casiIguales(radar.angulo, 135.0f),
        "Rotacion con velocidad personalizada"
    );

    radar.angulo = 350.0f;

    configurarVelocidadRadarGrafico(
        &radar, 90.0f
    );

    actualizarRadarGrafico(&radar, 0.5f);

    comprobar(
        casiIguales(radar.angulo, 35.0f),
        "Cruce del limite de 360 grados"
    );
}

/* Grupo 6: activacion y pausa */

static void probarActivacion(void)
{
    printf("\n--- ACTIVACION Y PAUSA ---\n");

    RadarGrafico radar;

    inicializarRadarGrafico(&radar);

    actualizarRadarGrafico(&radar, 1.0f);

    desactivarRadarGrafico(&radar);

    comprobar(
        !radarGraficoActivo(&radar),
        "Radar desactivado"
    );

    actualizarRadarGrafico(&radar, 2.0f);

    comprobar(
        casiIguales(radar.angulo, 90.0f),
        "Rotacion detenida durante la pausa"
    );

    activarRadarGrafico(&radar);

    comprobar(
        radarGraficoActivo(&radar),
        "Radar reactivado"
    );

    comprobar(
        casiIguales(radar.angulo, 90.0f),
        "Angulo conservado al reactivar"
    );

    actualizarRadarGrafico(&radar, 1.0f);

    comprobar(
        casiIguales(radar.angulo, 180.0f),
        "Rotacion reanudada correctamente"
    );
}

/* Grupo 7: opacidad de la estela */

static void probarEstela(void)
{
    printf("\n--- OPACIDAD DE LA ESTELA ---\n");

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(0.0f),
            1.0f
        ),
        "Opacidad inicial completa"
    );

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(0.25f),
            0.5625f
        ),
        "Opacidad al 25 por ciento"
    );

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(0.5f),
            0.25f
        ),
        "Opacidad al 50 por ciento"
    );

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(0.75f),
            0.0625f
        ),
        "Opacidad al 75 por ciento"
    );

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(1.0f),
            0.0f
        ),
        "Opacidad final nula"
    );

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(-1.0f),
            1.0f
        ),
        "Limite inferior del progreso"
    );

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(2.0f),
            0.0f
        ),
        "Limite superior del progreso"
    );

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(NAN),
            0.0f
        ),
        "Progreso no numerico rechazado"
    );

    comprobar(
        casiIguales(
            calcularOpacidadEstelaRadar(INFINITY),
            0.0f
        ),
        "Progreso infinito rechazado"
    );

    int decreciente = 1;

    float anterior = 1.0f;

    for (int i = 1; i <= 100; i++)
    {
        float progreso = (float)i / 100.0f;

        float actual =
            calcularOpacidadEstelaRadar(progreso);

        if (!isfinite(actual) ||
            actual < 0.0f ||
            actual > anterior)
        {
            decreciente = 0;
        }

        anterior = actual;
    }

    comprobar(
        decreciente,
        "Desvanecimiento progresivo de la estela"
    );
}

/* Grupo 8: coordenadas polares */

static void probarCoordenadas(void)
{
    printf("\n--- COORDENADAS POLARES ---\n");

    Vector2 centro = {200.0f, 200.0f};

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 100.0f, 0.0f
            ),
            (Vector2){200.0f, 100.0f}
        ),
        "Angulo cero hacia arriba"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 100.0f, 90.0f
            ),
            (Vector2){300.0f, 200.0f}
        ),
        "Angulo 90 hacia la derecha"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 100.0f, 180.0f
            ),
            (Vector2){200.0f, 300.0f}
        ),
        "Angulo 180 hacia abajo"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 100.0f, 270.0f
            ),
            (Vector2){100.0f, 200.0f}
        ),
        "Angulo 270 hacia la izquierda"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 100.0f, 360.0f
            ),
            (Vector2){200.0f, 100.0f}
        ),
        "Vuelta completa en coordenadas"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 100.0f, -90.0f
            ),
            (Vector2){100.0f, 200.0f}
        ),
        "Coordenadas con angulo negativo"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 100.0f, 45.0f
            ),
            (Vector2){270.71068f, 129.28932f}
        ),
        "Coordenadas diagonales"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 0.0f, 90.0f
            ),
            centro
        ),
        "Radio cero devuelve el centro"
    );

    int radiosCorrectos = 1;

    for (int i = 0; i < 360; i++)
    {
        Vector2 punto =
            calcularPuntoRadarGrafico(
                centro, 100.0f, (float)i
            );

        float x = punto.x - centro.x;
        float y = punto.y - centro.y;

        float distancia = sqrtf(x * x + y * y);

        if (!casiIguales(distancia, 100.0f))
        {
            radiosCorrectos = 0;
        }
    }

    comprobar(
        radiosCorrectos,
        "Radio constante durante toda la rotacion"
    );
}

/* Grupo 9: entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    RadarGrafico radar;

    inicializarRadarGrafico(&radar);

    radar.angulo = 45.0f;

    actualizarRadarGrafico(&radar, 0.0f);

    comprobar(
        casiIguales(radar.angulo, 45.0f),
        "Tiempo cero ignorado"
    );

    actualizarRadarGrafico(&radar, -1.0f);

    comprobar(
        casiIguales(radar.angulo, 45.0f),
        "Tiempo negativo ignorado"
    );

    actualizarRadarGrafico(&radar, NAN);

    comprobar(
        casiIguales(radar.angulo, 45.0f),
        "Tiempo no numerico ignorado"
    );

    actualizarRadarGrafico(&radar, INFINITY);

    comprobar(
        casiIguales(radar.angulo, 45.0f),
        "Tiempo infinito ignorado"
    );

    comprobar(
        !radarGraficoActivo(NULL),
        "Consulta de radar nulo"
    );

    comprobar(
        configurarVelocidadRadarGrafico(
            NULL, 90.0f
        ) == 0,
        "Configuracion de radar nulo"
    );

    comprobar(
        casiIguales(
            obtenerPeriodoRadarGrafico(NULL),
            0.0f
        ),
        "Periodo de radar nulo"
    );

    radar.velocidad = 0.0f;

    comprobar(
        casiIguales(
            obtenerPeriodoRadarGrafico(&radar),
            0.0f
        ),
        "Periodo con velocidad invalida"
    );

    actualizarRadarGrafico(&radar, 1.0f);

    comprobar(
        casiIguales(radar.angulo, 45.0f),
        "Sin rotacion con velocidad invalida"
    );

    Vector2 centro = {200.0f, 200.0f};

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, -100.0f, 90.0f
            ),
            centro
        ),
        "Radio negativo rechazado"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, INFINITY, 90.0f
            ),
            centro
        ),
        "Radio infinito rechazado"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                centro, 100.0f, NAN
            ),
            centro
        ),
        "Angulo no numerico rechazado"
    );

    comprobar(
        vectoresIguales(
            calcularPuntoRadarGrafico(
                (Vector2){NAN, 200.0f},
                100.0f,
                90.0f
            ),
            (Vector2){0.0f, 0.0f}
        ),
        "Centro invalido rechazado"
    );

    inicializarRadarGrafico(NULL);
    reiniciarRadarGrafico(NULL);
    activarRadarGrafico(NULL);
    desactivarRadarGrafico(NULL);
    actualizarRadarGrafico(NULL, 1.0f);

    comprobar(
        1,
        "Operaciones con puntero nulo sin bloqueo"
    );
}

/* Programa principal */

int main(void)
{
    printf("====================================\n");
    printf(" NAVAL ZERO - RADAR GRAFICO\n");
    printf(" PRUEBAS DE REGRESION v0.4.0\n");
    printf("====================================\n");

    probarConfiguracion();
    probarInicializacion();
    probarNormalizacion();
    probarVelocidad();
    probarRotacion();
    probarActivacion();
    probarEstela();
    probarCoordenadas();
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
