#include <stdio.h>
#include <stddef.h>
#include <math.h>

#include "effects/efecto_hundimiento.h"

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

/* Comparar colores */

static int coloresIguales(Color a, Color b)
{
    return a.r == b.r &&
           a.g == b.g &&
           a.b == b.b &&
           a.a == b.a;
}

/* Contar los efectos visibles */

static int contarHundimientosVisibles(
    const SistemaEfectosGraficos *efectos
)
{
    int cantidad = 0;

    for (int i = 0; i < MAX_EFECTOS_GRAFICOS; i++)
    {
        const EfectoGrafico *efecto =
            obtenerEfectoGrafico(efectos, i);

        if (efecto != NULL &&
            efecto->tipo == EFECTO_HUNDIMIENTO &&
            efectoGraficoVisible(efecto))
        {
            cantidad++;
        }
    }

    return cantidad;
}

/* Grupo 1: configuracion */

static void probarConfiguracion(void)
{
    printf("\n--- CONFIGURACION ---\n");

    comprobar(
        MAX_CASILLAS_HUNDIMIENTO == 4,
        "Longitud maxima del barco"
    );

    comprobar(
        NUM_PARTICULAS_HUNDIMIENTO == 48,
        "Particulas por casilla"
    );

    comprobar(
        casiIguales(
            VELOCIDAD_MINIMA_HUNDIMIENTO, 25.0f
        ),
        "Velocidad minima"
    );

    comprobar(
        casiIguales(
            VELOCIDAD_MAXIMA_HUNDIMIENTO, 65.0f
        ),
        "Velocidad maxima"
    );

    comprobar(
        casiIguales(
            RADIO_MINIMO_PARTICULA_HUNDIMIENTO, 2.0f
        ),
        "Radio minimo de particula"
    );

    comprobar(
        casiIguales(
            RADIO_MAXIMO_PARTICULA_HUNDIMIENTO, 5.0f
        ),
        "Radio maximo de particula"
    );

    comprobar(
        casiIguales(
            ACELERACION_HUNDIMIENTO, 15.0f
        ),
        "Aceleracion vertical"
    );

    comprobar(
        casiIguales(
            RADIO_MAXIMO_ONDA_HUNDIMIENTO, 70.0f
        ),
        "Radio maximo de la onda"
    );

    comprobar(
        casiIguales(
            RETRASO_DESTELLO_HUNDIMIENTO, 0.20f
        ),
        "Retraso entre destellos"
    );

    comprobar(
        casiIguales(
            DURACION_EFECTO_HUNDIMIENTO, 2.0f
        ),
        "Duracion total del efecto"
    );

    comprobar(
        coloresIguales(
            COLOR_HUNDIMIENTO_ROJO,
            (Color){255, 65, 45, 255}
        ),
        "Color rojo"
    );

    comprobar(
        coloresIguales(
            COLOR_HUNDIMIENTO_NARANJA,
            (Color){255, 150, 50, 255}
        ),
        "Color naranja"
    );

    comprobar(
        coloresIguales(
            COLOR_HUNDIMIENTO_AMARILLO,
            (Color){255, 245, 190, 255}
        ),
        "Color amarillo"
    );
}

/* Grupo 2: preparacion de zonas */

static void probarZonas(void)
{
    printf("\n--- ZONAS DE HUNDIMIENTO ---\n");

    Vector2 origen = {100.0f, 200.0f};

    for (int longitud = 2; longitud <= 4; longitud++)
    {
        for (int vertical = 0; vertical <= 1; vertical++)
        {
            ZonaHundimientoGrafico zona = {0};

            printf(
                "\nLongitud: %d | Orientacion: %s\n",
                longitud,
                vertical ? "Vertical" : "Horizontal"
            );

            int preparada =
                prepararZonaHundimientoGrafico(
                    &zona,
                    origen,
                    36.0f,
                    longitud,
                    vertical
                );

            comprobar(
                preparada == 1,
                "Zona preparada correctamente"
            );

            comprobar(
                zona.longitud == longitud,
                "Longitud correcta"
            );

            int centrosCorrectos = preparada;

            for (int i = 0; i < longitud; i++)
            {
                Vector2 esperado = origen;

                if (vertical)
                {
                    esperado.y += (float)i * 36.0f;
                }
                else
                {
                    esperado.x += (float)i * 36.0f;
                }

                if (!vectoresIguales(
                        zona.centros[i],
                        esperado
                    ))
                {
                    centrosCorrectos = 0;
                }
            }

            comprobar(
                centrosCorrectos,
                "Centros de todas las casillas correctos"
            );
        }
    }
}

/* Grupo 3: velocidades */

static void probarVelocidades(void)
{
    printf("\n--- VELOCIDADES ---\n");

    int magnitudesCorrectas = 1;
    int direccionesCorrectas = 1;

    for (int i = 0; i < NUM_PARTICULAS_HUNDIMIENTO; i++)
    {
        Vector2 velocidad =
            calcularVelocidadParticulaHundimiento(i);

        float magnitud = sqrtf(
            velocidad.x * velocidad.x +
            velocidad.y * velocidad.y
        );

        if (!isfinite(magnitud) ||
            magnitud < 24.9999f ||
            magnitud > 65.0001f)
        {
            magnitudesCorrectas = 0;
        }

        float angulo =
            6.28318530718f *
            (float)i /
            (float)NUM_PARTICULAS_HUNDIMIENTO;

        float rapidez =
            25.0f +
            40.0f *
            (float)((i * 11) % 17) / 16.0f;

        Vector2 esperado = {
            cosf(angulo) * rapidez,
            sinf(angulo) * rapidez
        };

        if (!vectoresIguales(velocidad, esperado))
        {
            direccionesCorrectas = 0;
        }
    }

    comprobar(
        magnitudesCorrectas,
        "Velocidades dentro de los limites"
    );

    comprobar(
        direccionesCorrectas,
        "Distribucion radial correcta"
    );

    comprobar(
        vectoresIguales(
            calcularVelocidadParticulaHundimiento(0),
            (Vector2){25.0f, 0.0f}
        ),
        "Primera particula hacia la derecha"
    );

    comprobar(
        vectoresIguales(
            calcularVelocidadParticulaHundimiento(-1),
            (Vector2){0.0f, 0.0f}
        ),
        "Indice negativo rechazado"
    );

    comprobar(
        vectoresIguales(
            calcularVelocidadParticulaHundimiento(
                NUM_PARTICULAS_HUNDIMIENTO
            ),
            (Vector2){0.0f, 0.0f}
        ),
        "Indice fuera de rango rechazado"
    );
}

/* Grupo 4: progreso de los destellos */

static void probarDestellos(void)
{
    printf("\n--- DESTELLOS ---\n");

    for (int i = 0; i < MAX_CASILLAS_HUNDIMIENTO; i++)
    {
        float retraso =
            (float)i *
            RETRASO_DESTELLO_HUNDIMIENTO /
            DURACION_EFECTO_HUNDIMIENTO;

        comprobar(
            casiIguales(
                calcularProgresoDestelloHundimiento(
                    retraso, i
                ),
                0.0f
            ),
            "Inicio del destello"
        );

        comprobar(
            casiIguales(
                calcularProgresoDestelloHundimiento(
                    retraso + (1.0f - retraso) * 0.5f,
                    i
                ),
                0.5f
            ),
            "Progreso intermedio del destello"
        );

        comprobar(
            casiIguales(
                calcularProgresoDestelloHundimiento(
                    1.0f, i
                ),
                1.0f
            ),
            "Progreso final del destello"
        );

        if (i > 0)
        {
            comprobar(
                calcularProgresoDestelloHundimiento(
                    retraso * 0.5f, i
                ) < 0.0f,
                "Destello pendiente antes del retraso"
            );
        }
    }

    comprobar(
        calcularProgresoDestelloHundimiento(
            NAN, 0
        ) < 0.0f,
        "Progreso no numerico rechazado"
    );

    comprobar(
        calcularProgresoDestelloHundimiento(
            0.5f, -1
        ) < 0.0f,
        "Indice negativo rechazado"
    );

    comprobar(
        calcularProgresoDestelloHundimiento(
            0.5f, MAX_CASILLAS_HUNDIMIENTO
        ) < 0.0f,
        "Indice fuera de rango rechazado"
    );
}

/* Grupo 5: particulas de una casilla */

static void probarParticulas(void)
{
    printf("\n--- PARTICULAS ---\n");

    SistemaParticulasGraficas particulas;

    inicializarParticulasGraficas(&particulas);

    Vector2 centro = {500.0f, 350.0f};

    comprobar(
        generarParticulasHundimiento(
            &particulas, centro
        ) == 48,
        "Generacion de 48 particulas"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 48,
        "48 particulas activas"
    );

    Color colores[] = {
        COLOR_HUNDIMIENTO_ROJO,
        COLOR_HUNDIMIENTO_NARANJA,
        COLOR_HUNDIMIENTO_AMARILLO
    };

    int posicionesCorrectas = 1;
    int velocidadesCorrectas = 1;
    int aceleracionesCorrectas = 1;
    int coloresCorrectos = 1;
    int radiosCorrectos = 1;
    int duracionesCorrectas = 1;

    for (int i = 0; i < 48; i++)
    {
        const ParticulaGrafica *particula =
            obtenerParticulaGrafica(&particulas, i);

        if (particula == NULL)
        {
            posicionesCorrectas = 0;
            velocidadesCorrectas = 0;
            aceleracionesCorrectas = 0;
            coloresCorrectos = 0;
            radiosCorrectos = 0;
            duracionesCorrectas = 0;

            continue;
        }

        if (!vectoresIguales(
                particula->posicion, centro
            ))
        {
            posicionesCorrectas = 0;
        }

        if (!vectoresIguales(
                particula->velocidad,
                calcularVelocidadParticulaHundimiento(i)
            ))
        {
            velocidadesCorrectas = 0;
        }

        if (!vectoresIguales(
                particula->aceleracion,
                (Vector2){0.0f, 15.0f}
            ))
        {
            aceleracionesCorrectas = 0;
        }

        if (!coloresIguales(
                particula->color,
                colores[i % 3]
            ))
        {
            coloresCorrectos = 0;
        }

        float radioEsperado =
            2.0f + 3.0f * (float)(i % 6) / 5.0f;

        if (!casiIguales(
                particula->radio, radioEsperado
            ))
        {
            radiosCorrectos = 0;
        }

        if (!casiIguales(particula->duracion, 2.0f) ||
            particula->tiempo != 0.0f)
        {
            duracionesCorrectas = 0;
        }
    }

    comprobar(
        posicionesCorrectas,
        "Posiciones iniciales correctas"
    );

    comprobar(
        velocidadesCorrectas,
        "Velocidades correctas"
    );

    comprobar(
        aceleracionesCorrectas,
        "Aceleraciones correctas"
    );

    comprobar(
        coloresCorrectos,
        "Secuencia de colores correcta"
    );

    comprobar(
        radiosCorrectos,
        "Variacion de radios correcta"
    );

    comprobar(
        duracionesCorrectas,
        "Duraciones y tiempos iniciales correctos"
    );
}

/* Grupo 6: hundimientos completos */

static void probarHundimientos(void)
{
    printf("\n--- HUNDIMIENTOS COMPLETOS ---\n");

    for (int longitud = 2; longitud <= 4; longitud++)
    {
        SistemaEfectosGraficos efectos;
        SistemaParticulasGraficas particulas;
        ZonaHundimientoGrafico zona = {0};

        inicializarEfectosGraficos(&efectos);
        inicializarParticulasGraficas(&particulas);

        prepararZonaHundimientoGrafico(
            &zona,
            (Vector2){500.0f, 350.0f},
            36.0f,
            longitud,
            0
        );

        printf("\nBarco de %d casillas\n", longitud);

        comprobar(
            crearEfectoHundimiento(
                &efectos, &particulas, &zona
            ) == longitud,
            "Hundimiento creado correctamente"
        );

        comprobar(
            contarEfectosGraficosActivos(
                &efectos
            ) == longitud,
            "Cantidad de efectos centrales correcta"
        );

        comprobar(
            contarParticulasGraficasActivas(
                &particulas
            ) == longitud * 48,
            "Cantidad total de particulas correcta"
        );

        comprobar(
            contarHundimientosVisibles(
                &efectos
            ) == 1,
            "Solo el primer destello visible al inicio"
        );

        int centrosCorrectos = 1;
        int retrasosCorrectos = 1;
        int tiposCorrectos = 1;
        int duracionesCorrectas = 1;

        for (int i = 0; i < longitud; i++)
        {
            const EfectoGrafico *efecto =
                obtenerEfectoGrafico(&efectos, i);

            if (efecto == NULL)
            {
                centrosCorrectos = 0;
                retrasosCorrectos = 0;
                tiposCorrectos = 0;
                duracionesCorrectas = 0;

                continue;
            }

            if (!vectoresIguales(
                    (Vector2){efecto->x, efecto->y},
                    zona.centros[i]
                ))
            {
                centrosCorrectos = 0;
            }

            if (!casiIguales(
                    efecto->retraso,
                    (float)i * 0.20f
                ))
            {
                retrasosCorrectos = 0;
            }

            if (efecto->tipo != EFECTO_HUNDIMIENTO)
            {
                tiposCorrectos = 0;
            }

            if (!casiIguales(efecto->duracion, 2.0f))
            {
                duracionesCorrectas = 0;
            }
        }

        comprobar(
            centrosCorrectos,
            "Efectos centrados en las casillas"
        );

        comprobar(
            retrasosCorrectos,
            "Retrasos escalonados correctos"
        );

        comprobar(
            tiposCorrectos,
            "Tipos de efectos correctos"
        );

        comprobar(
            duracionesCorrectas,
            "Duraciones totales correctas"
        );

        int origenesCorrectos = 1;

        for (int i = 0; i < longitud * 48; i++)
        {
            const ParticulaGrafica *particula =
                obtenerParticulaGrafica(&particulas, i);

            if (particula == NULL ||
                !vectoresIguales(
                    particula->posicion,
                    zona.centros[i / 48]
                ))
            {
                origenesCorrectos = 0;
            }
        }

        comprobar(
            origenesCorrectos,
            "Particulas distribuidas por todo el barco"
        );
    }
}

/* Grupo 7: ciclo de vida corregido */

static void probarCicloVida(void)
{
    printf("\n--- CICLO DE VIDA ---\n");

    SistemaEfectosGraficos efectos;
    SistemaParticulasGraficas particulas;
    ZonaHundimientoGrafico zona = {0};

    inicializarEfectosGraficos(&efectos);
    inicializarParticulasGraficas(&particulas);

    prepararZonaHundimientoGrafico(
        &zona,
        (Vector2){500.0f, 350.0f},
        36.0f,
        4,
        0
    );

    comprobar(
        crearEfectoHundimiento(
            &efectos, &particulas, &zona
        ) == 4,
        "Hundimiento de cuatro casillas iniciado"
    );

    comprobar(
        contarHundimientosVisibles(&efectos) == 1,
        "Un destello visible al inicio"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 192,
        "Todas las particulas generadas al inicio"
    );

    /* Tiempo acumulado: 0.25 segundos */

    actualizarEfectosGraficos(&efectos, 0.25f);
    actualizarParticulasGraficas(&particulas, 0.25f);

    comprobar(
        contarHundimientosVisibles(&efectos) == 2,
        "Dos destellos visibles a los 0.25 segundos"
    );

    /* Tiempo acumulado: 0.50 segundos */

    actualizarEfectosGraficos(&efectos, 0.25f);
    actualizarParticulasGraficas(&particulas, 0.25f);

    comprobar(
        contarHundimientosVisibles(&efectos) == 3,
        "Tres destellos visibles a los 0.50 segundos"
    );

    /* Tiempo acumulado: 0.75 segundos */

    actualizarEfectosGraficos(&efectos, 0.25f);
    actualizarParticulasGraficas(&particulas, 0.25f);

    comprobar(
        contarHundimientosVisibles(&efectos) == 4,
        "Cuatro destellos visibles a los 0.75 segundos"
    );

    /* Tiempo acumulado: 1.75 segundos */

    actualizarEfectosGraficos(&efectos, 1.0f);
    actualizarParticulasGraficas(&particulas, 1.0f);

    comprobar(
        contarEfectosGraficosActivos(&efectos) == 4,
        "Cuatro efectos activos a los 1.75 segundos"
    );

    comprobar(
        contarHundimientosVisibles(&efectos) == 4,
        "Cuatro destellos visibles antes de finalizar"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 192,
        "Particulas activas antes de finalizar"
    );

    /*
     * Verificar el progreso visible de cada destello.
     * El retraso forma parte de la duracion total.
     */

    int progresosCorrectos = 1;

    for (int i = 0; i < 4; i++)
    {
        const EfectoGrafico *efecto =
            obtenerEfectoGrafico(&efectos, i);

        float retraso = (float)i * 0.20f;

        float progresoEsperado =
            (1.75f - retraso) /
            (2.0f - retraso);

        if (efecto == NULL ||
            !casiIguales(
                obtenerProgresoVisibleEfectoGrafico(
                    efecto
                ),
                progresoEsperado
            ))
        {
            progresosCorrectos = 0;
        }
    }

    comprobar(
        progresosCorrectos,
        "Progreso visible independiente de cada destello"
    );

    /* Tiempo acumulado: 2.00 segundos */

    actualizarEfectosGraficos(&efectos, 0.25f);
    actualizarParticulasGraficas(&particulas, 0.25f);

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 0,
        "Particulas finalizadas a los dos segundos"
    );

    comprobar(
        contarEfectosGraficosActivos(&efectos) == 0,
        "Todos los efectos finalizados a los dos segundos"
    );

    comprobar(
        contarHundimientosVisibles(&efectos) == 0,
        "Ningun destello visible tras finalizar"
    );

    /* Tiempo acumulado: 2.25 segundos */

    actualizarEfectosGraficos(&efectos, 0.25f);
    actualizarParticulasGraficas(&particulas, 0.25f);

    comprobar(
        contarEfectosGraficosActivos(&efectos) == 0,
        "Sin efectos residuales a los 2.25 segundos"
    );

    /* Tiempo acumulado: 2.50 segundos */

    actualizarEfectosGraficos(&efectos, 0.25f);
    actualizarParticulasGraficas(&particulas, 0.25f);

    comprobar(
        contarEfectosGraficosActivos(&efectos) == 0,
        "Sin efectos residuales a los 2.50 segundos"
    );

    /* Tiempo acumulado: 2.75 segundos */

    actualizarEfectosGraficos(&efectos, 0.25f);
    actualizarParticulasGraficas(&particulas, 0.25f);

    comprobar(
        !existenEfectosGraficosActivos(&efectos),
        "Hundimiento completamente finalizado"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 0,
        "Sin particulas residuales"
    );
}

/* Grupo 8: capacidad limitada */

static void probarCapacidad(void)
{
    printf("\n--- CAPACIDAD LIMITADA ---\n");

    SistemaEfectosGraficos efectos;
    SistemaParticulasGraficas particulas;
    ZonaHundimientoGrafico zona = {0};

    inicializarEfectosGraficos(&efectos);
    inicializarParticulasGraficas(&particulas);

    Vector2 cero = {0.0f, 0.0f};

    prepararZonaHundimientoGrafico(
        &zona, cero, 36.0f, 4, 0
    );

    for (int i = 0; i < MAX_EFECTOS_GRAFICOS - 3; i++)
    {
        crearEfectoGrafico(
            &efectos, EFECTO_AGUA, 0.0f, 0.0f
        );
    }

    comprobar(
        contarEfectosGraficosActivos(
            &efectos
        ) == MAX_EFECTOS_GRAFICOS - 3,
        "Tres posiciones de efectos disponibles"
    );

    comprobar(
        crearEfectoHundimiento(
            &efectos, &particulas, &zona
        ) == 0,
        "Hundimiento rechazado por falta de espacio"
    );

    comprobar(
        contarEfectosGraficosActivos(
            &efectos
        ) == MAX_EFECTOS_GRAFICOS - 3,
        "Efectos anteriores conservados"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 0,
        "Sin particulas de hundimientos rechazados"
    );

    reiniciarEfectosGraficos(&efectos);

    for (int i = 0; i < 250; i++)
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
        "250 particulas previamente ocupadas"
    );

    comprobar(
        crearEfectoHundimiento(
            &efectos, &particulas, &zona
        ) == 4,
        "Hundimiento central con particulas limitadas"
    );

    comprobar(
        contarEfectosGraficosActivos(&efectos) == 4,
        "Cuatro efectos centrales conservados"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &particulas
        ) == 256,
        "Capacidad maxima de particulas respetada"
    );

    comprobar(
        generarParticulasHundimiento(
            &particulas, cero
        ) == 0,
        "Sin desbordamiento de particulas"
    );
}

/* Grupo 9: entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    SistemaEfectosGraficos efectos;
    SistemaParticulasGraficas particulas;
    ZonaHundimientoGrafico zona = {0};

    inicializarEfectosGraficos(&efectos);
    inicializarParticulasGraficas(&particulas);

    Vector2 cero = {0.0f, 0.0f};

    comprobar(
        prepararZonaHundimientoGrafico(
            NULL, cero, 36.0f, 4, 0
        ) == 0,
        "Zona nula rechazada"
    );

    comprobar(
        prepararZonaHundimientoGrafico(
            &zona, cero, 36.0f, 1, 0
        ) == 0,
        "Longitud inferior rechazada"
    );

    comprobar(
        prepararZonaHundimientoGrafico(
            &zona, cero, 36.0f, 5, 0
        ) == 0,
        "Longitud superior rechazada"
    );

    comprobar(
        prepararZonaHundimientoGrafico(
            &zona, cero, 0.0f, 4, 0
        ) == 0,
        "Tamano de casilla nulo rechazado"
    );

    comprobar(
        prepararZonaHundimientoGrafico(
            &zona, cero, -36.0f, 4, 0
        ) == 0,
        "Tamano negativo rechazado"
    );

    comprobar(
        prepararZonaHundimientoGrafico(
            &zona, cero, INFINITY, 4, 0
        ) == 0,
        "Tamano infinito rechazado"
    );

    comprobar(
        prepararZonaHundimientoGrafico(
            &zona, cero, 36.0f, 4, 2
        ) == 0,
        "Orientacion invalida rechazada"
    );

    comprobar(
        prepararZonaHundimientoGrafico(
            &zona,
            (Vector2){NAN, 0.0f},
            36.0f,
            4,
            0
        ) == 0,
        "Posicion no numerica rechazada"
    );

    comprobar(
        zona.longitud == 0,
        "Zona invalida reiniciada"
    );

    comprobar(
        generarParticulasHundimiento(
            NULL, cero
        ) == 0,
        "Sistema de particulas nulo"
    );

    comprobar(
        generarParticulasHundimiento(
            &particulas,
            (Vector2){INFINITY, 0.0f}
        ) == 0,
        "Posicion infinita rechazada"
    );

    comprobar(
        crearEfectoHundimiento(
            &efectos, &particulas, NULL
        ) == 0,
        "Hundimiento con zona nula"
    );

    comprobar(
        crearEfectoHundimiento(
            &efectos, &particulas, &zona
        ) == 0,
        "Hundimiento con zona invalida"
    );

    prepararZonaHundimientoGrafico(
        &zona, cero, 36.0f, 4, 0
    );

    comprobar(
        crearEfectoHundimiento(
            NULL, &particulas, &zona
        ) == 0,
        "Sistema de efectos nulo"
    );

    comprobar(
        crearEfectoHundimiento(
            &efectos, NULL, &zona
        ) == 0,
        "Sistema de particulas nulo en hundimiento"
    );

    zona.centros[2].x = NAN;

    comprobar(
        crearEfectoHundimiento(
            &efectos, &particulas, &zona
        ) == 0,
        "Centro de casilla invalido rechazado"
    );

    comprobar(
        !existenEfectosGraficosActivos(&efectos),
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
    printf("====================================\n");
    printf(" NAVAL ZERO - EFECTO HUNDIMIENTO\n");
    printf(" PRUEBAS DE REGRESION v0.4.0\n");
    printf("====================================\n");

    probarConfiguracion();
    probarZonas();
    probarVelocidades();
    probarDestellos();
    probarParticulas();
    probarHundimientos();
    probarCicloVida();
    probarCapacidad();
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
