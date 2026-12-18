#include <stdio.h>
#include <stddef.h>
#include <math.h>

#include "effects/efecto_impacto.h"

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

static int vectoresIguales(
    Vector2 a,
    Vector2 b
)
{
    return casiIguales(a.x, b.x) &&
           casiIguales(a.y, b.y);
}

/* Comparar colores */

static int coloresIguales(
    Color a,
    Color b
)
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
        NUM_PARTICULAS_IMPACTO == 40,
        "Cantidad de particulas"
    );

    comprobar(
        casiIguales(
            VELOCIDAD_MINIMA_IMPACTO,
            30.0f
        ),
        "Velocidad minima"
    );

    comprobar(
        casiIguales(
            VELOCIDAD_MAXIMA_IMPACTO,
            80.0f
        ),
        "Velocidad maxima"
    );

    comprobar(
        casiIguales(
            RADIO_MINIMO_PARTICULA_IMPACTO,
            2.0f
        ),
        "Radio minimo de particula"
    );

    comprobar(
        casiIguales(
            RADIO_MAXIMO_PARTICULA_IMPACTO,
            4.5f
        ),
        "Radio maximo de particula"
    );

    comprobar(
        casiIguales(
            ACELERACION_IMPACTO,
            20.0f
        ),
        "Aceleracion de particulas"
    );

    comprobar(
        casiIguales(
            RADIO_MAXIMO_ONDA_IMPACTO,
            55.0f
        ),
        "Radio maximo de la onda"
    );

    comprobar(
        casiIguales(
            DURACION_EFECTO_IMPACTO,
            1.20f
        ),
        "Duracion del impacto"
    );
}

/* Grupo 2: velocidades */

static void probarVelocidades(void)
{
    printf("\n--- VELOCIDADES ---\n");

    int velocidadesValidas = 1;
    int direccionesValidas = 1;

    const float vueltaCompleta =
        6.28318530718f;

    for (int i = 0;
         i < NUM_PARTICULAS_IMPACTO;
         i++)
    {
        Vector2 velocidad =
            calcularVelocidadParticulaImpacto(i);

        float modulo = sqrtf(
            velocidad.x * velocidad.x +
            velocidad.y * velocidad.y
        );

        if (!isfinite(modulo) ||
            modulo < 29.9999f ||
            modulo > 80.0001f)
        {
            velocidadesValidas = 0;
        }

        float angulo =
            vueltaCompleta *
            (float)i /
            (float)NUM_PARTICULAS_IMPACTO;

        float magnitudEsperada =
            30.0f +
            50.0f *
            (float)((i * 7) % 11) /
            10.0f;

        Vector2 esperado = {
            cosf(angulo) * magnitudEsperada,
            sinf(angulo) * magnitudEsperada
        };

        if (!vectoresIguales(
                velocidad,
                esperado
            ))
        {
            direccionesValidas = 0;
        }
    }

    comprobar(
        velocidadesValidas,
        "Velocidades dentro de los limites"
    );

    comprobar(
        direccionesValidas,
        "Distribucion radial correcta"
    );

    Vector2 primera =
        calcularVelocidadParticulaImpacto(0);

    comprobar(
        vectoresIguales(
            primera,
            (Vector2){30.0f, 0.0f}
        ),
        "Primera particula hacia la derecha"
    );

    Vector2 segunda =
        calcularVelocidadParticulaImpacto(10);

    comprobar(
        casiIguales(segunda.x, 0.0f) &&
        segunda.y > 0.0f,
        "Particula hacia abajo"
    );

    Vector2 tercera =
        calcularVelocidadParticulaImpacto(20);

    comprobar(
        tercera.x < 0.0f &&
        casiIguales(tercera.y, 0.0f),
        "Particula hacia la izquierda"
    );

    Vector2 cuarta =
        calcularVelocidadParticulaImpacto(30);

    comprobar(
        casiIguales(cuarta.x, 0.0f) &&
        cuarta.y < 0.0f,
        "Particula hacia arriba"
    );

    comprobar(
        vectoresIguales(
            calcularVelocidadParticulaImpacto(-1),
            (Vector2){0.0f, 0.0f}
        ),
        "Indice negativo rechazado"
    );

    comprobar(
        vectoresIguales(
            calcularVelocidadParticulaImpacto(
                NUM_PARTICULAS_IMPACTO
            ),
            (Vector2){0.0f, 0.0f}
        ),
        "Indice fuera de rango rechazado"
    );
}

/* Grupo 3: colores */

static void probarColores(void)
{
    printf("\n--- COLORES ---\n");

    Color rojo = COLOR_IMPACTO_ROJO;
    Color naranja = COLOR_IMPACTO_NARANJA;
    Color amarillo = COLOR_IMPACTO_AMARILLO;

    comprobar(
        coloresIguales(
            rojo,
            (Color){255, 90, 65, 255}
        ),
        "Nuevo color rojo"
    );

    comprobar(
        coloresIguales(
            naranja,
            (Color){255, 165, 65, 255}
        ),
        "Nuevo color naranja"
    );

    comprobar(
        coloresIguales(
            amarillo,
            (Color){255, 240, 180, 255}
        ),
        "Nuevo color amarillo"
    );

    comprobar(
        coloresIguales(
            obtenerColorParticulaImpacto(0),
            rojo
        ),
        "Primera particula roja"
    );

    comprobar(
        coloresIguales(
            obtenerColorParticulaImpacto(1),
            naranja
        ),
        "Segunda particula naranja"
    );

    comprobar(
        coloresIguales(
            obtenerColorParticulaImpacto(2),
            amarillo
        ),
        "Tercera particula amarilla"
    );

    int secuenciaCorrecta = 1;

    Color colores[] = {
        rojo,
        naranja,
        amarillo
    };

    for (int i = 0;
         i < NUM_PARTICULAS_IMPACTO;
         i++)
    {
        if (!coloresIguales(
                obtenerColorParticulaImpacto(i),
                colores[i % 3]
            ))
        {
            secuenciaCorrecta = 0;
        }
    }

    comprobar(
        secuenciaCorrecta,
        "Secuencia de colores correcta"
    );

    comprobar(
        coloresIguales(
            obtenerColorParticulaImpacto(-1),
            BLANK
        ),
        "Color de indice negativo"
    );

    comprobar(
        coloresIguales(
            obtenerColorParticulaImpacto(
                NUM_PARTICULAS_IMPACTO
            ),
            BLANK
        ),
        "Color de indice fuera de rango"
    );
}

/* Grupo 4: onda expansiva */

static void probarOnda(void)
{
    printf("\n--- ONDA EXPANSIVA ---\n");

    comprobar(
        casiIguales(
            calcularRadioOndaImpacto(0.0f),
            5.0f
        ),
        "Radio inicial"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaImpacto(0.25f),
            17.5f
        ),
        "Radio al 25 por ciento"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaImpacto(0.5f),
            30.0f
        ),
        "Radio al 50 por ciento"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaImpacto(0.75f),
            42.5f
        ),
        "Radio al 75 por ciento"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaImpacto(1.0f),
            55.0f
        ),
        "Radio final"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaImpacto(-1.0f),
            5.0f
        ),
        "Limite inferior"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaImpacto(2.0f),
            55.0f
        ),
        "Limite superior"
    );

    comprobar(
        casiIguales(
            calcularRadioOndaImpacto(NAN),
            5.0f
        ),
        "Progreso no numerico"
    );
}

/* Grupo 5: generacion de particulas */

static void probarParticulas(void)
{
    printf("\n--- PARTICULAS ---\n");

    SistemaParticulasGraficas particulas;

    inicializarParticulasGraficas(
        &particulas
    );

    Vector2 centro = {
        500.0f,
        350.0f
    };

    int cantidad =
        generarParticulasImpacto(
            &particulas,
            centro
        );

    comprobar(
        cantidad == 40,
        "Generacion de 40 particulas"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 40,
        "40 particulas activas"
    );

    int posicionesCorrectas = 1;
    int velocidadesCorrectas = 1;
    int aceleracionesCorrectas = 1;
    int coloresCorrectos = 1;
    int radiosCorrectos = 1;
    int duracionesCorrectas = 1;
    int tiemposCorrectos = 1;

    for (int i = 0; i < 40; i++)
    {
        const ParticulaGrafica *particula =
            obtenerParticulaGrafica(
                &particulas,
                i
            );

        if (particula == NULL)
        {
            posicionesCorrectas = 0;
            velocidadesCorrectas = 0;
            aceleracionesCorrectas = 0;
            coloresCorrectos = 0;
            radiosCorrectos = 0;
            duracionesCorrectas = 0;
            tiemposCorrectos = 0;

            continue;
        }

        if (!vectoresIguales(
                particula->posicion,
                centro
            ))
        {
            posicionesCorrectas = 0;
        }

        if (!vectoresIguales(
                particula->velocidad,
                calcularVelocidadParticulaImpacto(i)
            ))
        {
            velocidadesCorrectas = 0;
        }

        if (!vectoresIguales(
                particula->aceleracion,
                (Vector2){0.0f, 20.0f}
            ))
        {
            aceleracionesCorrectas = 0;
        }

        if (!coloresIguales(
                particula->color,
                obtenerColorParticulaImpacto(i)
            ))
        {
            coloresCorrectos = 0;
        }

        float radioEsperado =
            2.0f +
            2.5f * (float)(i % 5) / 4.0f;

        if (!casiIguales(
                particula->radio,
                radioEsperado
            ))
        {
            radiosCorrectos = 0;
        }

        if (!casiIguales(
                particula->duracion,
                1.20f
            ))
        {
            duracionesCorrectas = 0;
        }

        if (particula->tiempo != 0.0f)
        {
            tiemposCorrectos = 0;
        }
    }

    comprobar(
        posicionesCorrectas,
        "Posiciones iniciales correctas"
    );

    comprobar(
        velocidadesCorrectas,
        "Velocidades asignadas correctamente"
    );

    comprobar(
        aceleracionesCorrectas,
        "Aceleraciones correctas"
    );

    comprobar(
        coloresCorrectos,
        "Colores asignados correctamente"
    );

    comprobar(
        radiosCorrectos,
        "Variacion de radios correcta"
    );

    comprobar(
        duracionesCorrectas,
        "Duraciones correctas"
    );

    comprobar(
        tiemposCorrectos,
        "Tiempos iniciales correctos"
    );
}

/* Grupo 6: creacion del impacto */

static void probarCreacion(void)
{
    printf("\n--- CREACION ---\n");

    SistemaEfectosGraficos efectos;
    SistemaParticulasGraficas particulas;

    inicializarEfectosGraficos(&efectos);
    inicializarParticulasGraficas(&particulas);

    int indice = crearEfectoImpacto(
        &efectos,
        &particulas,
        (Vector2){500.0f, 350.0f}
    );

    comprobar(
        indice >= 0,
        "Impacto creado correctamente"
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &efectos,
            indice
        );

    comprobar(
        efecto != NULL,
        "Efecto central disponible"
    );

    comprobar(
        efecto != NULL &&
        efecto->tipo == EFECTO_IMPACTO,
        "Tipo de efecto correcto"
    );

    comprobar(
        efecto != NULL &&
        casiIguales(efecto->x, 500.0f) &&
        casiIguales(efecto->y, 350.0f),
        "Centro del impacto correcto"
    );

    comprobar(
        efecto != NULL &&
        casiIguales(
            efecto->duracion,
            1.20f
        ),
        "Duracion central correcta"
    );

    comprobar(
        contarEfectosGraficosActivos(
            &efectos
        ) == 1,
        "Un efecto central registrado"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 40,
        "Explosion completa generada"
    );

    comprobar(
        efectoGraficoVisible(efecto),
        "Impacto visible inmediatamente"
    );
}

/* Grupo 7: ciclo de vida */

static void probarCicloVida(void)
{
    printf("\n--- CICLO DE VIDA ---\n");

    SistemaEfectosGraficos efectos;
    SistemaParticulasGraficas particulas;

    inicializarEfectosGraficos(&efectos);
    inicializarParticulasGraficas(&particulas);

    int indice = crearEfectoImpacto(
        &efectos,
        &particulas,
        (Vector2){500.0f, 350.0f}
    );

    comprobar(
        indice >= 0,
        "Impacto disponible"
    );

    float mitad =
        DURACION_EFECTO_IMPACTO * 0.5f;

    actualizarEfectosGraficos(
        &efectos,
        mitad
    );

    actualizarParticulasGraficas(
        &particulas,
        mitad
    );

    const EfectoGrafico *efecto =
        obtenerEfectoGrafico(
            &efectos,
            indice
        );

    comprobar(
        efecto != NULL &&
        casiIguales(
            obtenerProgresoEfectoGrafico(efecto),
            0.5f
        ),
        "Impacto a mitad de duracion"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 40,
        "Particulas activas a mitad de tiempo"
    );

    const ParticulaGrafica *particula =
        obtenerParticulaGrafica(
            &particulas,
            0
        );

    comprobar(
        particula != NULL &&
        casiIguales(
            obtenerProgresoParticulaGrafica(
                particula
            ),
            0.5f
        ),
        "Progreso de particula sincronizado"
    );

    comprobar(
        particula != NULL &&
        casiIguales(
            obtenerOpacidadParticulaGrafica(
                particula
            ),
            0.5f
        ),
        "Opacidad de particula reducida"
    );

    actualizarEfectosGraficos(
        &efectos,
        mitad
    );

    actualizarParticulasGraficas(
        &particulas,
        mitad
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &efectos
        ),
        "Impacto finalizado"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 0,
        "Todas las particulas eliminadas"
    );
}

/* Grupo 8: capacidad limitada */

static void probarCapacidad(void)
{
    printf("\n--- CAPACIDAD LIMITADA ---\n");

    SistemaEfectosGraficos efectos;
    SistemaParticulasGraficas particulas;

    inicializarEfectosGraficos(&efectos);
    inicializarParticulasGraficas(&particulas);

    Vector2 cero = {0.0f, 0.0f};

    for (int i = 0;
         i < MAX_PARTICULAS_GRAFICAS - 6;
         i++)
    {
        crearParticulaGrafica(
            &particulas,
            cero,
            cero,
            cero,
            WHITE,
            2.0f,
            5.0f
        );
    }

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 250,
        "250 posiciones previamente ocupadas"
    );

    int cantidad =
        generarParticulasImpacto(
            &particulas,
            (Vector2){500.0f, 350.0f}
        );

    comprobar(
        cantidad == 6,
        "Generacion parcial de seis particulas"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 256,
        "Capacidad maxima respetada"
    );

    comprobar(
        generarParticulasImpacto(
            &particulas,
            cero
        ) == 0,
        "Sin generacion con sistema lleno"
    );

    int indice = crearEfectoImpacto(
        &efectos,
        &particulas,
        cero
    );

    comprobar(
        indice >= 0,
        "Onda disponible sin espacio para particulas"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 256,
        "Sin desbordamiento de particulas"
    );

    reiniciarEfectosGraficos(&efectos);
    reiniciarParticulasGraficas(&particulas);

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        crearEfectoGrafico(
            &efectos,
            EFECTO_AGUA,
            0.0f,
            0.0f
        );
    }

    comprobar(
        crearEfectoImpacto(
            &efectos,
            &particulas,
            cero
        ) == -1,
        "Impacto rechazado con efectos llenos"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 0,
        "Sin particulas de impactos rechazados"
    );
}

/* Grupo 9: entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    SistemaEfectosGraficos efectos;
    SistemaParticulasGraficas particulas;

    inicializarEfectosGraficos(&efectos);
    inicializarParticulasGraficas(&particulas);

    Vector2 centro = {
        500.0f,
        350.0f
    };

    comprobar(
        generarParticulasImpacto(
            NULL,
            centro
        ) == 0,
        "Sistema de particulas nulo"
    );

    comprobar(
        generarParticulasImpacto(
            &particulas,
            (Vector2){NAN, 0.0f}
        ) == 0,
        "Posicion no numerica"
    );

    comprobar(
        generarParticulasImpacto(
            &particulas,
            (Vector2){0.0f, INFINITY}
        ) == 0,
        "Posicion infinita"
    );

    comprobar(
        crearEfectoImpacto(
            NULL,
            &particulas,
            centro
        ) == -1,
        "Sistema de efectos nulo"
    );

    comprobar(
        crearEfectoImpacto(
            &efectos,
            NULL,
            centro
        ) == -1,
        "Sistema de particulas nulo en impacto"
    );

    comprobar(
        crearEfectoImpacto(
            &efectos,
            &particulas,
            (Vector2){NAN, 0.0f}
        ) == -1,
        "Impacto con coordenadas invalidas"
    );

    comprobar(
        !existenEfectosGraficosActivos(
            &efectos
        ),
        "Sin efectos invalidos registrados"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 0,
        "Sin particulas invalidas registradas"
    );
}

/* Programa principal */

int main(void)
{
    printf(
        "====================================\n"
    );

    printf(
        " NAVAL ZERO - EFECTO DE IMPACTO\n"
    );

    printf(
        " PRUEBAS DE REGRESION v0.4.0\n"
    );

    printf(
        "====================================\n"
    );

    probarConfiguracion();
    probarVelocidades();
    probarColores();
    probarOnda();
    probarParticulas();
    probarCreacion();
    probarCicloVida();
    probarCapacidad();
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
