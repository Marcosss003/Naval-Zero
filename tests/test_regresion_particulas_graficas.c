#include <stdio.h>
#include <stddef.h>
#include <math.h>

#include "effects/particulas_graficas.h"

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

/* Comparar vectores */

static int vectoresIguales(
    Vector2 a,
    Vector2 b
)
{
    return casiIguales(a.x, b.x) &&
           casiIguales(a.y, b.y);
}

/* Crear una particula de referencia */

static int crearParticulaPrueba(
    SistemaParticulasGraficas *sistema
)
{
    return crearParticulaGrafica(
        sistema,
        (Vector2){100.0f, 200.0f},
        (Vector2){20.0f, 10.0f},
        (Vector2){0.0f, 40.0f},
        ORANGE,
        4.0f,
        2.0f
    );
}

/* Grupo 1: inicializacion */

static void probarInicializacion(void)
{
    printf("\n--- INICIALIZACION ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    comprobar(
        MAX_PARTICULAS_GRAFICAS == 256,
        "Capacidad maxima configurada"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 0,
        "Sistema inicialmente vacio"
    );

    int todasLibres = 1;

    for (int i = 0;
         i < MAX_PARTICULAS_GRAFICAS;
         i++)
    {
        if (obtenerParticulaGrafica(
                &sistema,
                i
            ) != NULL)
        {
            todasLibres = 0;
        }
    }

    comprobar(
        todasLibres,
        "Todas las posiciones disponibles"
    );

    comprobar(
        contarParticulasGraficasActivas(
            NULL
        ) == 0,
        "Consulta de sistema nulo"
    );
}

/* Grupo 2: creacion */

static void probarCreacion(void)
{
    printf("\n--- CREACION ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    int indice =
        crearParticulaPrueba(&sistema);

    comprobar(
        indice == 0,
        "Primer indice disponible"
    );

    const ParticulaGrafica *particula =
        obtenerParticulaGrafica(
            &sistema,
            indice
        );

    comprobar(
        particula != NULL,
        "Particula creada correctamente"
    );

    comprobar(
        particula != NULL &&
        particula->activa,
        "Particula activa"
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->posicion,
            (Vector2){100.0f, 200.0f}
        ),
        "Posicion inicial correcta"
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->velocidad,
            (Vector2){20.0f, 10.0f}
        ),
        "Velocidad inicial correcta"
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->aceleracion,
            (Vector2){0.0f, 40.0f}
        ),
        "Aceleracion inicial correcta"
    );

    Color esperado = ORANGE;

    comprobar(
        particula != NULL &&
        particula->color.r == esperado.r &&
        particula->color.g == esperado.g &&
        particula->color.b == esperado.b &&
        particula->color.a == esperado.a,
        "Color correcto"
    );

    comprobar(
        particula != NULL &&
        casiIguales(
            particula->radio,
            4.0f
        ),
        "Radio inicial correcto"
    );

    comprobar(
        particula != NULL &&
        casiIguales(
            particula->duracion,
            2.0f
        ),
        "Duracion correcta"
    );

    comprobar(
        particula != NULL &&
        particula->tiempo == 0.0f,
        "Tiempo inicial correcto"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 1,
        "Una particula registrada"
    );
}

/* Grupo 3: movimiento y aceleracion */

static void probarMovimiento(void)
{
    printf("\n--- MOVIMIENTO ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    int indice =
        crearParticulaPrueba(&sistema);

    actualizarParticulasGraficas(
        &sistema,
        0.5f
    );

    const ParticulaGrafica *particula =
        obtenerParticulaGrafica(
            &sistema,
            indice
        );

    comprobar(
        particula != NULL,
        "Particula activa tras actualizar"
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->velocidad,
            (Vector2){20.0f, 30.0f}
        ),
        "Velocidad tras medio segundo"
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->posicion,
            (Vector2){110.0f, 215.0f}
        ),
        "Posicion tras medio segundo"
    );

    comprobar(
        particula != NULL &&
        casiIguales(
            particula->tiempo,
            0.5f
        ),
        "Tiempo acumulado correcto"
    );

    actualizarParticulasGraficas(
        &sistema,
        0.5f
    );

    particula = obtenerParticulaGrafica(
        &sistema,
        indice
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->velocidad,
            (Vector2){20.0f, 50.0f}
        ),
        "Velocidad tras un segundo"
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->posicion,
            (Vector2){120.0f, 240.0f}
        ),
        "Posicion tras un segundo"
    );

    comprobar(
        particula != NULL &&
        casiIguales(
            particula->tiempo,
            1.0f
        ),
        "Segundo incremento temporal"
    );
}

/* Grupo 4: progreso, opacidad y radio */

static void probarApariencia(void)
{
    printf("\n--- APARIENCIA ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    int indice =
        crearParticulaPrueba(&sistema);

    const float progresos[] = {
        0.0f,
        0.25f,
        0.50f,
        0.75f
    };

    const float opacidades[] = {
        1.0f,
        0.75f,
        0.50f,
        0.25f
    };

    const float radios[] = {
        4.0f,
        3.0f,
        2.0f,
        1.0f
    };

    for (int i = 0; i < 4; i++)
    {
        if (i > 0)
        {
            actualizarParticulasGraficas(
                &sistema,
                0.5f
            );
        }

        const ParticulaGrafica *particula =
            obtenerParticulaGrafica(
                &sistema,
                indice
            );

        printf(
            "\nProgreso esperado: %.0f%%\n",
            progresos[i] * 100.0f
        );

        comprobar(
            particula != NULL &&
            casiIguales(
                obtenerProgresoParticulaGrafica(
                    particula
                ),
                progresos[i]
            ),
            "Progreso correcto"
        );

        comprobar(
            particula != NULL &&
            casiIguales(
                obtenerOpacidadParticulaGrafica(
                    particula
                ),
                opacidades[i]
            ),
            "Opacidad correcta"
        );

        comprobar(
            particula != NULL &&
            casiIguales(
                obtenerRadioParticulaGrafica(
                    particula
                ),
                radios[i]
            ),
            "Radio actual correcto"
        );
    }
}

/* Grupo 5: ciclo de vida */

static void probarCicloVida(void)
{
    printf("\n--- CICLO DE VIDA ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    int indice =
        crearParticulaPrueba(&sistema);

    actualizarParticulasGraficas(
        &sistema,
        1.5f
    );

    comprobar(
        obtenerParticulaGrafica(
            &sistema,
            indice
        ) != NULL,
        "Particula activa antes de finalizar"
    );

    actualizarParticulasGraficas(
        &sistema,
        0.5f
    );

    comprobar(
        obtenerParticulaGrafica(
            &sistema,
            indice
        ) == NULL,
        "Particula eliminada al finalizar"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 0,
        "Sin particulas residuales"
    );

    int nuevoIndice =
        crearParticulaPrueba(&sistema);

    comprobar(
        nuevoIndice == indice,
        "Posicion liberada y reutilizada"
    );

    actualizarParticulasGraficas(
        &sistema,
        100.0f
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 0,
        "Actualizacion de gran duracion"
    );
}

/* Grupo 6: capacidad maxima */

static void probarCapacidad(void)
{
    printf("\n--- CAPACIDAD ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    int creadas = 0;

    for (int i = 0;
         i < MAX_PARTICULAS_GRAFICAS;
         i++)
    {
        if (crearParticulaPrueba(
                &sistema
            ) >= 0)
        {
            creadas++;
        }
    }

    comprobar(
        creadas == 256,
        "Creacion de 256 particulas"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 256,
        "Capacidad maxima alcanzada"
    );

    comprobar(
        crearParticulaPrueba(
            &sistema
        ) == -1,
        "Rechazo de particula adicional"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 256,
        "Sin alteracion de particulas activas"
    );

    actualizarParticulasGraficas(
        &sistema,
        2.0f
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 0,
        "Liberacion de todas las particulas"
    );

    comprobar(
        crearParticulaPrueba(
            &sistema
        ) == 0,
        "Sistema disponible nuevamente"
    );
}

/* Grupo 7: duraciones independientes */

static void probarDuraciones(void)
{
    printf("\n--- DURACIONES ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    int primera = crearParticulaGrafica(
        &sistema,
        (Vector2){0.0f, 0.0f},
        (Vector2){10.0f, 0.0f},
        (Vector2){0.0f, 0.0f},
        RED,
        3.0f,
        1.0f
    );

    int segunda = crearParticulaGrafica(
        &sistema,
        (Vector2){0.0f, 0.0f},
        (Vector2){10.0f, 0.0f},
        (Vector2){0.0f, 0.0f},
        YELLOW,
        3.0f,
        2.0f
    );

    comprobar(
        primera >= 0 &&
        segunda >= 0 &&
        primera != segunda,
        "Particulas independientes"
    );

    actualizarParticulasGraficas(
        &sistema,
        1.0f
    );

    comprobar(
        obtenerParticulaGrafica(
            &sistema,
            primera
        ) == NULL,
        "Primera particula finalizada"
    );

    const ParticulaGrafica *particula =
        obtenerParticulaGrafica(
            &sistema,
            segunda
        );

    comprobar(
        particula != NULL,
        "Segunda particula permanece activa"
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->posicion,
            (Vector2){10.0f, 0.0f}
        ),
        "Movimiento sin aceleracion"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 1,
        "Una particula restante"
    );

    actualizarParticulasGraficas(
        &sistema,
        1.0f
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 0,
        "Ambas particulas finalizadas"
    );
}

/* Grupo 8: reinicio */

static void probarReinicio(void)
{
    printf("\n--- REINICIO ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    for (int i = 0; i < 20; i++)
    {
        crearParticulaPrueba(
            &sistema
        );
    }

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 20,
        "Particulas previas al reinicio"
    );

    reiniciarParticulasGraficas(
        &sistema
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 0,
        "Reinicio elimina las particulas"
    );

    comprobar(
        obtenerParticulaGrafica(
            &sistema,
            0
        ) == NULL,
        "Referencia inactiva tras reiniciar"
    );

    comprobar(
        crearParticulaPrueba(
            &sistema
        ) == 0,
        "Nueva particula tras reiniciar"
    );
}

/* Grupo 9: entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    Vector2 cero = {0.0f, 0.0f};

    comprobar(
        crearParticulaPrueba(NULL) == -1,
        "Sistema nulo rechazado"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            (Vector2){NAN, 0.0f},
            cero,
            cero,
            RED,
            4.0f,
            2.0f
        ) == -1,
        "Posicion invalida"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            cero,
            (Vector2){INFINITY, 0.0f},
            cero,
            RED,
            4.0f,
            2.0f
        ) == -1,
        "Velocidad invalida"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            cero,
            cero,
            (Vector2){NAN, 0.0f},
            RED,
            4.0f,
            2.0f
        ) == -1,
        "Aceleracion invalida"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            cero,
            cero,
            cero,
            RED,
            0.0f,
            2.0f
        ) == -1,
        "Radio igual a cero"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            cero,
            cero,
            cero,
            RED,
            -1.0f,
            2.0f
        ) == -1,
        "Radio negativo"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            cero,
            cero,
            cero,
            RED,
            NAN,
            2.0f
        ) == -1,
        "Radio no numerico"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            cero,
            cero,
            cero,
            RED,
            4.0f,
            0.0f
        ) == -1,
        "Duracion igual a cero"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            cero,
            cero,
            cero,
            RED,
            4.0f,
            -1.0f
        ) == -1,
        "Duracion negativa"
    );

    comprobar(
        crearParticulaGrafica(
            &sistema,
            cero,
            cero,
            cero,
            RED,
            4.0f,
            INFINITY
        ) == -1,
        "Duracion infinita"
    );

    comprobar(
        obtenerParticulaGrafica(
            &sistema,
            -1
        ) == NULL,
        "Indice negativo"
    );

    comprobar(
        obtenerParticulaGrafica(
            &sistema,
            MAX_PARTICULAS_GRAFICAS
        ) == NULL,
        "Indice fuera de rango"
    );

    comprobar(
        obtenerParticulaGrafica(
            NULL,
            0
        ) == NULL,
        "Consulta de sistema nulo"
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 0,
        "Sin particulas invalidas registradas"
    );

    int indice =
        crearParticulaPrueba(&sistema);

    actualizarParticulasGraficas(
        &sistema,
        -1.0f
    );

    actualizarParticulasGraficas(
        &sistema,
        NAN
    );

    actualizarParticulasGraficas(
        &sistema,
        INFINITY
    );

    actualizarParticulasGraficas(
        &sistema,
        0.0f
    );

    const ParticulaGrafica *particula =
        obtenerParticulaGrafica(
            &sistema,
            indice
        );

    comprobar(
        particula != NULL &&
        particula->tiempo == 0.0f,
        "Incrementos temporales invalidos"
    );

    comprobar(
        particula != NULL &&
        vectoresIguales(
            particula->posicion,
            (Vector2){100.0f, 200.0f}
        ),
        "Posicion conservada"
    );

    comprobar(
        obtenerProgresoParticulaGrafica(
            NULL
        ) == 0.0f,
        "Progreso de particula nula"
    );

    comprobar(
        obtenerOpacidadParticulaGrafica(
            NULL
        ) == 0.0f,
        "Opacidad de particula nula"
    );

    comprobar(
        obtenerRadioParticulaGrafica(
            NULL
        ) == 0.0f,
        "Radio de particula nula"
    );
}

/* Grupo 10: recuperacion de estados invalidos */

static void probarEstadosInvalidos(void)
{
    printf("\n--- ESTADOS INVALIDOS ---\n");

    SistemaParticulasGraficas sistema;

    inicializarParticulasGraficas(
        &sistema
    );

    int indice =
        crearParticulaPrueba(&sistema);

    comprobar(
        indice >= 0 &&
        indice < MAX_PARTICULAS_GRAFICAS,
        "Particula de prueba disponible"
    );

    if (indice < 0 ||
        indice >= MAX_PARTICULAS_GRAFICAS)
    {
        return;
    }

    sistema.particulas[indice].velocidad.x =
        NAN;

    comprobar(
        obtenerParticulaGrafica(
            &sistema,
            indice
        ) == NULL,
        "Estado invalido no accesible"
    );

    actualizarParticulasGraficas(
        &sistema,
        0.1f
    );

    comprobar(
        contarParticulasGraficasActivas(
            &sistema
        ) == 0,
        "Particula invalida eliminada"
    );

    comprobar(
        crearParticulaPrueba(
            &sistema
        ) == indice,
        "Posicion recuperada correctamente"
    );
}

/* Programa principal */

int main(void)
{
    printf(
        "====================================\n"
    );

    printf(
        " NAVAL ZERO - PARTICULAS GRAFICAS\n"
    );

    printf(
        " PRUEBAS DE REGRESION v0.4.0\n"
    );

    printf(
        "====================================\n"
    );

    probarInicializacion();
    probarCreacion();
    probarMovimiento();
    probarApariencia();
    probarCicloVida();
    probarCapacidad();
    probarDuraciones();
    probarReinicio();
    probarEntradasInvalidas();
    probarEstadosInvalidos();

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
