#include <stdio.h>
#include <stddef.h>
#include <math.h>

#include "effects/control_animaciones.h"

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

/* Contar efectos de un tipo determinado */

static int contarEfectosTipo(
    const ControlAnimaciones *control,
    TipoEfectoGrafico tipo
)
{
    int cantidad = 0;

    for (int i = 0; i < MAX_EFECTOS_GRAFICOS; i++)
    {
        const EfectoGrafico *efecto =
            obtenerEfectoGrafico(
                &control->efectos, i
            );

        if (efecto != NULL &&
            efecto->tipo == tipo)
        {
            cantidad++;
        }
    }

    return cantidad;
}

/* Buscar el primer efecto de un tipo */

static const EfectoGrafico *buscarEfectoTipo(
    const ControlAnimaciones *control,
    TipoEfectoGrafico tipo
)
{
    for (int i = 0; i < MAX_EFECTOS_GRAFICOS; i++)
    {
        const EfectoGrafico *efecto =
            obtenerEfectoGrafico(
                &control->efectos, i
            );

        if (efecto != NULL &&
            efecto->tipo == tipo)
        {
            return efecto;
        }
    }

    return NULL;
}

/* Completar el recorrido del proyectil */

static void completarProyectil(
    ControlAnimaciones *control
)
{
    const EfectoGrafico *efecto =
        obtenerEfectoGraficoSeguro(
            &control->efectos,
            control->disparo.indiceEfecto,
            control->disparo.generacionEfecto
        );

    if (efecto != NULL)
    {
        float restante =
            efecto->duracion - efecto->tiempo;

        actualizarControlAnimaciones(
            control, restante
        );
    }
}

/* Grupo 1: inicializacion */

static void probarInicializacion(void)
{
    printf("\n--- INICIALIZACION ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    comprobar(
        contarEfectosAnimados(&control) == 0,
        "Sistema de efectos inicialmente vacio"
    );

    comprobar(
        contarParticulasAnimadas(&control) == 0,
        "Sistema de particulas inicialmente vacio"
    );

    comprobar(
        !disparoAnimadoActivo(&control),
        "Sin proyectil inicial"
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Sin animaciones de combate iniciales"
    );

    comprobar(
        !transicionAnimadaActiva(&control),
        "Sin transicion inicial"
    );

    comprobar(
        radarGraficoActivo(&control.radar),
        "Radar inicialmente activo"
    );

    comprobar(
        casiIguales(control.radar.angulo, 0.0f),
        "Angulo inicial del radar"
    );

    comprobar(
        casiIguales(control.radar.velocidad, 90.0f),
        "Velocidad inicial del radar"
    );

    comprobar(
        !control.eventoPendiente.pendiente,
        "Sin evento pendiente inicial"
    );

    comprobar(
        control.eventoPendiente.resultado ==
        ANIMACION_RESULTADO_NINGUNO,
        "Resultado inicial ninguno"
    );
}

/* Grupo 2: inicio de disparos */

static void probarInicioDisparos(void)
{
    printf("\n--- INICIO DE DISPAROS ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    Vector2 origen = {100.0f, 200.0f};
    Vector2 destino = {900.0f, 400.0f};

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_AGUA,
            NULL
        ) == 1,
        "Disparo iniciado correctamente"
    );

    comprobar(
        disparoAnimadoActivo(&control),
        "Proyectil activo"
    );

    comprobar(
        existenAnimacionesCombateActivas(&control),
        "Combate con animaciones activas"
    );

    comprobar(
        control.eventoPendiente.pendiente == 1,
        "Resultado pendiente de reproduccion"
    );

    comprobar(
        control.eventoPendiente.resultado ==
        ANIMACION_RESULTADO_AGUA,
        "Resultado de agua almacenado"
    );

    comprobar(
        vectoresIguales(
            control.eventoPendiente.destino,
            destino
        ),
        "Destino del evento correcto"
    );

    comprobar(
        vectoresIguales(
            control.disparo.origen,
            origen
        ),
        "Origen del proyectil correcto"
    );

    comprobar(
        vectoresIguales(
            control.disparo.destino,
            destino
        ),
        "Destino del proyectil correcto"
    );

    comprobar(
        contarEfectosAnimados(&control) == 1,
        "Un unico efecto activo"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_DISPARO
        ) == 1,
        "Efecto activo de tipo disparo"
    );

    comprobar(
        contarParticulasAnimadas(&control) == 0,
        "Sin particulas antes del impacto"
    );
}

/* Grupo 3: secuencia de agua */

static void probarSecuenciaAgua(void)
{
    printf("\n--- PROYECTIL Y AGUA ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    Vector2 origen = {100.0f, 200.0f};
    Vector2 destino = {900.0f, 400.0f};

    iniciarDisparoAnimado(
        &control,
        origen,
        destino,
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_AGUA,
        NULL
    );

    actualizarControlAnimaciones(
        &control,
        DURACION_EFECTO_DISPARO * 0.5f
    );

    comprobar(
        disparoAnimadoActivo(&control),
        "Proyectil activo a mitad del recorrido"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_AGUA
        ) == 0,
        "Agua no reproducida prematuramente"
    );

    comprobar(
        control.eventoPendiente.pendiente,
        "Evento conservado durante el recorrido"
    );

    completarProyectil(&control);

    comprobar(
        !disparoAnimadoActivo(&control),
        "Proyectil finalizado"
    );

    comprobar(
        !control.eventoPendiente.pendiente,
        "Evento pendiente consumido"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_DISPARO
        ) == 0,
        "Sin proyectiles residuales"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_AGUA
        ) == 1,
        "Salpicadura creada al llegar"
    );

    const EfectoGrafico *agua =
        buscarEfectoTipo(
            &control, EFECTO_AGUA
        );

    comprobar(
        agua != NULL &&
        casiIguales(agua->tiempo, 0.0f),
        "Salpicadura iniciada desde cero"
    );

    comprobar(
        agua != NULL &&
        vectoresIguales(
            (Vector2){agua->x, agua->y},
            destino
        ),
        "Salpicadura situada en el destino"
    );

    comprobar(
        contarParticulasAnimadas(&control) == 0,
        "Agua sin particulas del sistema central"
    );

    comprobar(
        existenAnimacionesCombateActivas(&control),
        "Combate activo durante la salpicadura"
    );

    actualizarControlAnimaciones(
        &control,
        DURACION_EFECTO_AGUA
    );

    comprobar(
        contarEfectosAnimados(&control) == 0,
        "Salpicadura finalizada"
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Secuencia de agua completada"
    );
}

/* Grupo 4: secuencia de impacto */

static void probarSecuenciaImpacto(void)
{
    printf("\n--- PROYECTIL E IMPACTO ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    Vector2 origen = {100.0f, 200.0f};
    Vector2 destino = {900.0f, 400.0f};

    iniciarDisparoAnimado(
        &control,
        origen,
        destino,
        COLOR_DISPARO_ENEMIGO,
        ANIMACION_RESULTADO_IMPACTO,
        NULL
    );

    actualizarControlAnimaciones(
        &control,
        DURACION_EFECTO_DISPARO * 0.5f
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_IMPACTO
        ) == 0,
        "Impacto no reproducido prematuramente"
    );

    comprobar(
        contarParticulasAnimadas(&control) == 0,
        "Sin particulas antes de llegar"
    );

    completarProyectil(&control);

    comprobar(
        !disparoAnimadoActivo(&control),
        "Proyectil de impacto finalizado"
    );

    comprobar(
        !control.eventoPendiente.pendiente,
        "Evento de impacto consumido"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_IMPACTO
        ) == 1,
        "Efecto central de impacto creado"
    );

    comprobar(
        contarParticulasAnimadas(&control) ==
        NUM_PARTICULAS_IMPACTO,
        "Cantidad correcta de particulas de impacto"
    );

    int posicionesCorrectas = 1;

    for (int i = 0; i < NUM_PARTICULAS_IMPACTO; i++)
    {
        const ParticulaGrafica *particula =
            obtenerParticulaGrafica(
                &control.particulas, i
            );

        if (particula == NULL ||
            !vectoresIguales(
                particula->posicion,
                destino
            ))
        {
            posicionesCorrectas = 0;
        }
    }

    comprobar(
        posicionesCorrectas,
        "Particulas originadas en el impacto"
    );

    comprobar(
        existenAnimacionesCombateActivas(&control),
        "Combate activo durante el impacto"
    );

    actualizarControlAnimaciones(
        &control,
        DURACION_EFECTO_IMPACTO
    );

    comprobar(
        contarEfectosAnimados(&control) == 0,
        "Efecto de impacto finalizado"
    );

    comprobar(
        contarParticulasAnimadas(&control) == 0,
        "Particulas de impacto finalizadas"
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Secuencia de impacto completada"
    );
}

/* Grupo 5: secuencia de hundimiento */

static void probarSecuenciaHundimiento(void)
{
    printf("\n--- PROYECTIL Y HUNDIMIENTO ---\n");

    for (int longitud = 2; longitud <= 4; longitud++)
    {
        ControlAnimaciones control;
        ZonaHundimientoGrafico zona = {0};

        inicializarControlAnimaciones(&control);

        Vector2 origen = {100.0f, 200.0f};
        Vector2 destino = {900.0f, 400.0f};

        prepararZonaHundimientoGrafico(
            &zona,
            destino,
            36.0f,
            longitud,
            0
        );

        printf("\nBarco de %d casillas\n", longitud);

        comprobar(
            iniciarDisparoAnimado(
                &control,
                origen,
                destino,
                COLOR_DISPARO_HUMANO,
                ANIMACION_RESULTADO_HUNDIMIENTO,
                &zona
            ) == 1,
            "Disparo de hundimiento iniciado"
        );

        comprobar(
            control.eventoPendiente.zonaHundimiento
                .longitud == longitud,
            "Longitud del barco almacenada"
        );

        zona.centros[0].x = -999.0f;

        comprobar(
            vectoresIguales(
                control.eventoPendiente
                    .zonaHundimiento.centros[0],
                destino
            ),
            "Zona almacenada mediante copia independiente"
        );

        actualizarControlAnimaciones(
            &control,
            DURACION_EFECTO_DISPARO * 0.5f
        );

        comprobar(
            contarEfectosTipo(
                &control, EFECTO_HUNDIMIENTO
            ) == 0,
            "Hundimiento no reproducido prematuramente"
        );

        comprobar(
            contarParticulasAnimadas(&control) == 0,
            "Sin particulas antes del hundimiento"
        );

        completarProyectil(&control);

        comprobar(
            !disparoAnimadoActivo(&control),
            "Proyectil de hundimiento finalizado"
        );

        comprobar(
            !control.eventoPendiente.pendiente,
            "Evento de hundimiento consumido"
        );

        comprobar(
            contarEfectosTipo(
                &control, EFECTO_HUNDIMIENTO
            ) == longitud,
            "Un efecto por casilla del barco"
        );

        comprobar(
            contarParticulasAnimadas(&control) ==
            longitud * NUM_PARTICULAS_HUNDIMIENTO,
            "Cantidad total de particulas correcta"
        );

        const EfectoGrafico *primero =
            buscarEfectoTipo(
                &control, EFECTO_HUNDIMIENTO
            );

        comprobar(
            primero != NULL &&
            vectoresIguales(
                (Vector2){primero->x, primero->y},
                destino
            ),
            "Hundimiento utiliza la zona original"
        );

        comprobar(
            existenAnimacionesCombateActivas(&control),
            "Combate activo durante el hundimiento"
        );

        actualizarControlAnimaciones(
            &control,
            DURACION_EFECTO_HUNDIMIENTO
        );

        comprobar(
            contarEfectosAnimados(&control) == 0,
            "Todos los destellos finalizados"
        );

        comprobar(
            contarParticulasAnimadas(&control) == 0,
            "Todas las particulas finalizadas"
        );

        comprobar(
            !existenAnimacionesCombateActivas(&control),
            "Secuencia de hundimiento completada"
        );
    }
}

/* Grupo 6: tiempo sobrante */

static void probarTiempoSobrante(void)
{
    printf("\n--- TIEMPO SOBRANTE ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    Vector2 origen = {100.0f, 200.0f};
    Vector2 destino = {900.0f, 400.0f};

    iniciarDisparoAnimado(
        &control,
        origen,
        destino,
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_AGUA,
        NULL
    );

    actualizarControlAnimaciones(
        &control,
        DURACION_EFECTO_DISPARO + 0.25f
    );

    comprobar(
        !disparoAnimadoActivo(&control),
        "Proyectil finalizado en una actualizacion"
    );

    comprobar(
        !control.eventoPendiente.pendiente,
        "Evento reproducido en la misma actualizacion"
    );

    const EfectoGrafico *agua =
        buscarEfectoTipo(
            &control, EFECTO_AGUA
        );

    comprobar(
        agua != NULL,
        "Salpicadura creada"
    );

    comprobar(
        agua != NULL &&
        casiIguales(agua->tiempo, 0.25f),
        "Tiempo sobrante aplicado a la salpicadura"
    );

    comprobar(
        agua != NULL &&
        casiIguales(
            obtenerProgresoEfectoGrafico(agua),
            0.25f / DURACION_EFECTO_AGUA
        ),
        "Progreso correcto del efecto resultante"
    );

    reiniciarControlAnimaciones(&control);

    iniciarDisparoAnimado(
        &control,
        origen,
        destino,
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_IMPACTO,
        NULL
    );

    actualizarControlAnimaciones(
        &control,
        DURACION_EFECTO_DISPARO + 0.25f
    );

    const EfectoGrafico *impacto =
        buscarEfectoTipo(
            &control, EFECTO_IMPACTO
        );

    comprobar(
        impacto != NULL &&
        casiIguales(impacto->tiempo, 0.25f),
        "Tiempo sobrante aplicado al impacto"
    );

    const ParticulaGrafica *particula =
        obtenerParticulaGrafica(
            &control.particulas, 0
        );

    comprobar(
        particula != NULL &&
        casiIguales(particula->tiempo, 0.25f),
        "Tiempo sobrante aplicado a las particulas"
    );

    comprobar(
        particula != NULL &&
        !vectoresIguales(
            particula->posicion, destino
        ),
        "Particulas desplazadas durante el sobrante"
    );

    reiniciarControlAnimaciones(&control);

    iniciarDisparoAnimado(
        &control,
        origen,
        destino,
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_AGUA,
        NULL
    );

    actualizarControlAnimaciones(
        &control,
        DURACION_EFECTO_DISPARO +
        DURACION_EFECTO_AGUA + 0.1f
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Secuencia completa en una actualizacion larga"
    );

    comprobar(
        contarEfectosAnimados(&control) == 0,
        "Sin efectos residuales tras tiempo sobrante"
    );
}

/* Grupo 7: disparos simultaneos */

static void probarDisparosSimultaneos(void)
{
    printf("\n--- DISPAROS SIMULTANEOS ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    Vector2 origen = {100.0f, 200.0f};
    Vector2 destino = {900.0f, 400.0f};
    Vector2 otroDestino = {800.0f, 300.0f};

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_AGUA,
            NULL
        ) == 1,
        "Primer disparo aceptado"
    );

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            otroDestino,
            COLOR_DISPARO_ENEMIGO,
            ANIMACION_RESULTADO_IMPACTO,
            NULL
        ) == 0,
        "Segundo proyectil simultaneo rechazado"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_DISPARO
        ) == 1,
        "Solo un proyectil activo"
    );

    comprobar(
        control.eventoPendiente.resultado ==
        ANIMACION_RESULTADO_AGUA,
        "Resultado original conservado"
    );

    comprobar(
        vectoresIguales(
            control.eventoPendiente.destino,
            destino
        ),
        "Destino original conservado"
    );

    completarProyectil(&control);

    actualizarControlAnimaciones(
        &control,
        DURACION_EFECTO_AGUA
    );

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            otroDestino,
            COLOR_DISPARO_ENEMIGO,
            ANIMACION_RESULTADO_IMPACTO,
            NULL
        ) == 1,
        "Nuevo disparo aceptado tras finalizar"
    );

    comprobar(
        control.eventoPendiente.resultado ==
        ANIMACION_RESULTADO_IMPACTO,
        "Nuevo resultado almacenado"
    );

    comprobar(
        vectoresIguales(
            control.eventoPendiente.destino,
            otroDestino
        ),
        "Nuevo destino almacenado"
    );
}

/* Grupo 8: radar */

static void probarRadar(void)
{
    printf("\n--- CONTROL DEL RADAR ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    actualizarControlAnimaciones(
        &control, 1.0f
    );

    comprobar(
        casiIguales(control.radar.angulo, 90.0f),
        "Radar actualizado por el controlador"
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Radar independiente del combate"
    );

    desactivarRadarAnimado(&control);

    comprobar(
        !radarGraficoActivo(&control.radar),
        "Radar desactivado"
    );

    actualizarControlAnimaciones(
        &control, 2.0f
    );

    comprobar(
        casiIguales(control.radar.angulo, 90.0f),
        "Radar detenido mientras esta desactivado"
    );

    activarRadarAnimado(&control);

    comprobar(
        radarGraficoActivo(&control.radar),
        "Radar reactivado"
    );

    actualizarControlAnimaciones(
        &control, 1.0f
    );

    comprobar(
        casiIguales(control.radar.angulo, 180.0f),
        "Rotacion reanudada"
    );
}

/* Grupo 9: transiciones */

static void probarTransiciones(void)
{
    printf("\n--- CONTROL DE TRANSICIONES ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    comprobar(
        iniciarTransicionAnimada(
            &control,
            TRANSICION_JUGADOR_1
        ) == 1,
        "Transicion iniciada"
    );

    comprobar(
        transicionAnimadaActiva(&control),
        "Transicion activa"
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Transicion independiente del combate"
    );

    actualizarControlAnimaciones(
        &control, 0.40f
    );

    comprobar(
        casiIguales(
            control.transicion.tiempo, 0.40f
        ),
        "Transicion actualizada centralmente"
    );

    comprobar(
        casiIguales(
            obtenerOpacidadTransicionGrafica(
                &control.transicion
            ),
            1.0f
        ),
        "Opacidad completa en permanencia"
    );

    comprobar(
        iniciarTransicionAnimada(
            &control,
            TRANSICION_TURNO_IA
        ) == 1,
        "Transicion sustituida por turno de IA"
    );

    comprobar(
        control.transicion.tipo ==
        TRANSICION_TURNO_IA,
        "Tipo de transicion actualizado"
    );

    comprobar(
        casiIguales(
            control.transicion.tiempo, 0.0f
        ),
        "Nueva transicion desde cero"
    );

    actualizarControlAnimaciones(
        &control,
        DURACION_TRANSICION_GRAFICA
    );

    comprobar(
        !transicionAnimadaActiva(&control),
        "Transicion finalizada"
    );
}

/* Grupo 10: actualizacion simultanea */

static void probarActualizacionSimultanea(void)
{
    printf("\n--- ACTUALIZACION SIMULTANEA ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    iniciarTransicionAnimada(
        &control,
        TRANSICION_JUGADOR_1
    );

    iniciarDisparoAnimado(
        &control,
        (Vector2){100.0f, 200.0f},
        (Vector2){900.0f, 400.0f},
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_AGUA,
        NULL
    );

    actualizarControlAnimaciones(
        &control, 0.25f
    );

    comprobar(
        disparoAnimadoActivo(&control),
        "Proyectil actualizado simultaneamente"
    );

    comprobar(
        transicionAnimadaActiva(&control),
        "Transicion actualizada simultaneamente"
    );

    comprobar(
        casiIguales(
            control.transicion.tiempo, 0.25f
        ),
        "Tiempo de transicion correcto"
    );

    comprobar(
        casiIguales(
            control.radar.angulo, 22.5f
        ),
        "Radar actualizado simultaneamente"
    );

    actualizarControlAnimaciones(
        &control, 0.75f
    );

    comprobar(
        !disparoAnimadoActivo(&control),
        "Proyectil finalizado"
    );

    comprobar(
        !transicionAnimadaActiva(&control),
        "Transicion finalizada"
    );

    comprobar(
        casiIguales(control.radar.angulo, 90.0f),
        "Radar sin duplicacion del tiempo sobrante"
    );

    const EfectoGrafico *agua =
        buscarEfectoTipo(
            &control, EFECTO_AGUA
        );

    comprobar(
        agua != NULL &&
        casiIguales(agua->tiempo, 0.35f),
        "Tiempo correcto del efecto de agua"
    );
}

/* Grupo 11: reinicio completo */

static void probarReinicio(void)
{
    printf("\n--- REINICIO COMPLETO ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    iniciarDisparoAnimado(
        &control,
        (Vector2){100.0f, 200.0f},
        (Vector2){900.0f, 400.0f},
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_IMPACTO,
        NULL
    );

    iniciarTransicionAnimada(
        &control,
        TRANSICION_JUGADOR_2
    );

    actualizarControlAnimaciones(
        &control, 0.25f
    );

    desactivarRadarAnimado(&control);

    reiniciarControlAnimaciones(&control);

    comprobar(
        !disparoAnimadoActivo(&control),
        "Proyectil eliminado tras reiniciar"
    );

    comprobar(
        !control.eventoPendiente.pendiente,
        "Evento pendiente eliminado"
    );

    comprobar(
        control.eventoPendiente.resultado ==
        ANIMACION_RESULTADO_NINGUNO,
        "Resultado pendiente restaurado"
    );

    comprobar(
        contarEfectosAnimados(&control) == 0,
        "Efectos eliminados"
    );

    comprobar(
        contarParticulasAnimadas(&control) == 0,
        "Particulas eliminadas"
    );

    comprobar(
        !transicionAnimadaActiva(&control),
        "Transicion eliminada"
    );

    comprobar(
        radarGraficoActivo(&control.radar),
        "Radar reactivado tras reiniciar"
    );

    comprobar(
        casiIguales(control.radar.angulo, 0.0f),
        "Angulo del radar restaurado"
    );

    comprobar(
        casiIguales(control.radar.velocidad, 90.0f),
        "Velocidad del radar restaurada"
    );

    actualizarControlAnimaciones(
        &control, 5.0f
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Evento cancelado no reaparece"
    );

    iniciarDisparoAnimado(
        &control,
        (Vector2){100.0f, 200.0f},
        (Vector2){900.0f, 400.0f},
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_IMPACTO,
        NULL
    );

    completarProyectil(&control);

    comprobar(
        contarParticulasAnimadas(&control) ==
        NUM_PARTICULAS_IMPACTO,
        "Particulas creadas antes del segundo reinicio"
    );

    reiniciarControlAnimaciones(&control);

    comprobar(
        contarParticulasAnimadas(&control) == 0,
        "Particulas activas eliminadas al reiniciar"
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Sistema completamente limpio"
    );
}

/* Grupo 12: referencias invalidas */

static void probarReferenciasInvalidas(void)
{
    printf("\n--- REFERENCIAS INVALIDAS ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    iniciarDisparoAnimado(
        &control,
        (Vector2){100.0f, 200.0f},
        (Vector2){900.0f, 400.0f},
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_AGUA,
        NULL
    );

    int indice = control.disparo.indiceEfecto;

    uint64_t generacion =
        control.disparo.generacionEfecto;

    desactivarEfectoGrafico(
        &control.efectos, indice
    );

    comprobar(
        !disparoAnimadoActivo(&control),
        "Proyectil eliminado externamente"
    );

    comprobar(
        control.eventoPendiente.pendiente,
        "Evento pendiente antes de actualizar"
    );

    int nuevoIndice = crearEfectoGrafico(
        &control.efectos,
        EFECTO_DISPARO,
        900.0f,
        400.0f
    );

    comprobar(
        nuevoIndice == indice,
        "Posicion del efecto reutilizada"
    );

    const EfectoGrafico *nuevo =
        obtenerEfectoGrafico(
            &control.efectos, nuevoIndice
        );

    comprobar(
        nuevo != NULL &&
        nuevo->generacion != generacion,
        "Nueva generacion independiente"
    );

    comprobar(
        !disparoAnimadoActivo(&control),
        "Referencia antigua no recupera otro proyectil"
    );

    actualizarControlAnimaciones(
        &control, 0.10f
    );

    comprobar(
        !control.eventoPendiente.pendiente,
        "Evento invalido descartado"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_AGUA
        ) == 0,
        "Sin salpicadura incorrecta"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_DISPARO
        ) == 1,
        "Efecto independiente conservado"
    );
}

/* Grupo 13: capacidad y alternativa visual */

static void probarCapacidad(void)
{
    printf("\n--- CAPACIDAD Y ALTERNATIVA VISUAL ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    Vector2 origen = {100.0f, 200.0f};
    Vector2 destino = {900.0f, 400.0f};

    for (int i = 0; i < MAX_EFECTOS_GRAFICOS; i++)
    {
        crearEfectoGraficoPersonalizado(
            &control.efectos,
            EFECTO_AGUA,
            0.0f,
            0.0f,
            10.0f
        );
    }

    comprobar(
        contarEfectosAnimados(&control) ==
        MAX_EFECTOS_GRAFICOS,
        "Capacidad maxima ocupada"
    );

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_AGUA,
            NULL
        ) == 0,
        "Disparo rechazado sin espacio"
    );

    comprobar(
        !control.eventoPendiente.pendiente,
        "Sin evento pendiente de disparo rechazado"
    );

    reiniciarControlAnimaciones(&control);

    ZonaHundimientoGrafico zona = {0};

    prepararZonaHundimientoGrafico(
        &zona, destino, 36.0f, 4, 0
    );

    for (int i = 0; i < MAX_EFECTOS_GRAFICOS - 1; i++)
    {
        crearEfectoGraficoPersonalizado(
            &control.efectos,
            EFECTO_AGUA,
            0.0f,
            0.0f,
            10.0f
        );
    }

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_HUNDIMIENTO,
            &zona
        ) == 1,
        "Proyectil ocupa la ultima posicion disponible"
    );

    completarProyectil(&control);

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_HUNDIMIENTO
        ) == 0,
        "Hundimiento completo rechazado por capacidad"
    );

    comprobar(
        contarEfectosTipo(
            &control, EFECTO_IMPACTO
        ) == 1,
        "Impacto alternativo reproducido"
    );

    comprobar(
        contarParticulasAnimadas(&control) ==
        NUM_PARTICULAS_IMPACTO,
        "Particulas del impacto alternativo"
    );

    comprobar(
        contarEfectosAnimados(&control) ==
        MAX_EFECTOS_GRAFICOS,
        "Capacidad maxima respetada"
    );

    comprobar(
        !control.eventoPendiente.pendiente,
        "Evento consumido mediante alternativa visual"
    );
}

/* Grupo 14: entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    ControlAnimaciones control;

    inicializarControlAnimaciones(&control);

    Vector2 origen = {100.0f, 200.0f};
    Vector2 destino = {900.0f, 400.0f};

    comprobar(
        iniciarDisparoAnimado(
            NULL,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_AGUA,
            NULL
        ) == 0,
        "Controlador nulo rechazado"
    );

    comprobar(
        iniciarDisparoAnimado(
            &control,
            (Vector2){NAN, 200.0f},
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_AGUA,
            NULL
        ) == 0,
        "Origen no numerico rechazado"
    );

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            (Vector2){INFINITY, 400.0f},
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_AGUA,
            NULL
        ) == 0,
        "Destino infinito rechazado"
    );

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_NINGUNO,
            NULL
        ) == 0,
        "Resultado ninguno rechazado"
    );

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            (ResultadoAnimacionDisparo)99,
            NULL
        ) == 0,
        "Resultado desconocido rechazado"
    );

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_HUNDIMIENTO,
            NULL
        ) == 0,
        "Hundimiento sin zona rechazado"
    );

    ZonaHundimientoGrafico zona = {0};

    zona.longitud = 1;

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_HUNDIMIENTO,
            &zona
        ) == 0,
        "Zona demasiado pequena rechazada"
    );

    zona.longitud = MAX_CASILLAS_HUNDIMIENTO + 1;

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_HUNDIMIENTO,
            &zona
        ) == 0,
        "Zona demasiado grande rechazada"
    );

    zona.longitud = 2;
    zona.centros[0] = destino;
    zona.centros[1] = (Vector2){NAN, 400.0f};

    comprobar(
        iniciarDisparoAnimado(
            &control,
            origen,
            destino,
            COLOR_DISPARO_HUMANO,
            ANIMACION_RESULTADO_HUNDIMIENTO,
            &zona
        ) == 0,
        "Centro de hundimiento invalido rechazado"
    );

    comprobar(
        !existenAnimacionesCombateActivas(&control),
        "Entradas invalidas no generan animaciones"
    );

    iniciarDisparoAnimado(
        &control,
        origen,
        destino,
        COLOR_DISPARO_HUMANO,
        ANIMACION_RESULTADO_AGUA,
        NULL
    );

    iniciarTransicionAnimada(
        &control,
        TRANSICION_JUGADOR_1
    );

    float tiemposInvalidos[] = {
        0.0f,
        -1.0f,
        NAN,
        INFINITY
    };

    for (int i = 0; i < 4; i++)
    {
        actualizarControlAnimaciones(
            &control,
            tiemposInvalidos[i]
        );

        comprobar(
            disparoAnimadoActivo(&control) &&
            control.eventoPendiente.pendiente &&
            casiIguales(
                control.transicion.tiempo, 0.0f
            ) &&
            casiIguales(
                control.radar.angulo, 0.0f
            ) &&
            casiIguales(
                obtenerProgresoAnimacionDisparo(
                    &control.disparo,
                    &control.efectos
                ),
                0.0f
            ),
            "Tiempo invalido ignorado por todos los sistemas"
        );
    }

    comprobar(
        !disparoAnimadoActivo(NULL),
        "Consulta de disparo con controlador nulo"
    );

    comprobar(
        !existenAnimacionesCombateActivas(NULL),
        "Consulta de combate con controlador nulo"
    );

    comprobar(
        !transicionAnimadaActiva(NULL),
        "Consulta de transicion con controlador nulo"
    );

    comprobar(
        contarEfectosAnimados(NULL) == 0,
        "Contador de efectos con controlador nulo"
    );

    comprobar(
        contarParticulasAnimadas(NULL) == 0,
        "Contador de particulas con controlador nulo"
    );

    comprobar(
        iniciarTransicionAnimada(
            NULL, TRANSICION_JUGADOR_1
        ) == 0,
        "Inicio de transicion con controlador nulo"
    );

    inicializarControlAnimaciones(NULL);
    reiniciarControlAnimaciones(NULL);
    activarRadarAnimado(NULL);
    desactivarRadarAnimado(NULL);
    actualizarControlAnimaciones(NULL, 1.0f);

    dibujarAnimacionesCombate(NULL);

    dibujarRadarAnimado(
        NULL,
        (Vector2){0.0f, 0.0f},
        100.0f
    );

    dibujarTransicionAnimada(
        NULL,
        (Rectangle){0.0f, 0.0f, 560.0f, 140.0f}
    );

    comprobar(
        1,
        "Operaciones con controlador nulo sin bloqueo"
    );
}

/* Programa principal */

int main(void)
{
    printf("====================================\n");
    printf(" NAVAL ZERO - CONTROL DE ANIMACIONES\n");
    printf(" PRUEBAS DE REGRESION v0.4.0\n");
    printf("====================================\n");

    probarInicializacion();
    probarInicioDisparos();
    probarSecuenciaAgua();
    probarSecuenciaImpacto();
    probarSecuenciaHundimiento();
    probarTiempoSobrante();
    probarDisparosSimultaneos();
    probarRadar();
    probarTransiciones();
    probarActualizacionSimultanea();
    probarReinicio();
    probarReferenciasInvalidas();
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
