#include <stdio.h>
#include <stddef.h>
#include <math.h>

#include "effects/proyectiles_graficos.h"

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

/* Comprobar que un proyectil esta limpio */

static int proyectilLimpio(
    const ProyectilGrafico *proyectil
)
{
    return vectoresIguales(
               proyectil->origen,
               (Vector2){0}
           ) &&
           vectoresIguales(
               proyectil->destino,
               (Vector2){0}
           ) &&
           coloresIguales(
               proyectil->color,
               (Color){0}
           ) &&
           proyectil->resultado ==
               ANIMACION_RESULTADO_NINGUNO &&
           proyectil->zonaHundimiento.longitud == 0;
}

/* Preparar el entorno de pruebas */

static void prepararEntorno(
    Partida *partida,
    CombateGrafico *combate,
    DetectorEventosAnimacion *detector,
    ControlAnimaciones *animaciones
)
{
    *partida = (Partida){0};

    *combate = (CombateGrafico){0};

    partida->modo = MODO_PVP;

    for (int i = 0; i < NUM_JUGADORES; i++)
    {
        partida->jugadores[i].id = i;

        partida->jugadores[i].tipo =
            JUGADOR_HUMANO;

        inicializarTablero(
            &partida->jugadores[i].tablero
        );

        inicializarFlota(
            &partida->jugadores[i].tablero
        );
    }

    inicializarTableroGrafico(
        &combate->tableroPropio,
        100,
        150,
        36
    );

    inicializarTableroGrafico(
        &combate->tableroEnemigo,
        700,
        150,
        36
    );

    combate->control.estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    combate->control.jugadorVisible = 0;

    inicializarDetectorEventosAnimacion(
        detector
    );

    inicializarControlAnimaciones(
        animaciones
    );
}

/* Registrar un disparo real */

static ResultadoDisparo registrarDisparo(
    Partida *partida,
    CombateGrafico *combate,
    int atacante,
    int fila,
    int columna
)
{
    int defensor = 1 - atacante;

    ResultadoDisparo resultado =
        realizarDisparo(
            &partida->jugadores[defensor].tablero,
            fila,
            columna
        );

    if (resultado == DISPARO_INVALIDO)
    {
        return resultado;
    }

    partida->jugadores[atacante].disparos++;

    if (resultado == RESULTADO_AGUA)
    {
        partida->jugadores[atacante].fallos++;
    }
    else
    {
        partida->jugadores[atacante].aciertos++;
    }

    combate->control.estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    combate->control.hayResultado = 1;

    combate->control.ultimoAtacante = atacante;

    combate->control.ultimaFila = fila;

    combate->control.ultimaColumna = columna;

    combate->control.ultimoResultado = resultado;

    combate->control.jugadorVisible =
        partida->modo == MODO_PVP ?
        atacante : 0;

    return resultado;
}

/* Grupo 1: centro del tablero */

static void probarCentroTablero(void)
{
    printf("\n--- CENTRO DEL TABLERO ---\n");

    TableroGrafico tablero = {
        .x = 100,
        .y = 150,
        .tamCasilla = 36
    };

    Vector2 centro;

    comprobar(
        obtenerCentroTableroProyectil(
            &tablero, &centro
        ) == 1,
        "Centro del tablero calculado"
    );

    comprobar(
        vectoresIguales(
            centro,
            (Vector2){316.0f, 366.0f}
        ),
        "Centro del tablero propio correcto"
    );

    tablero.x = 700;

    comprobar(
        obtenerCentroTableroProyectil(
            &tablero, &centro
        ) == 1 &&
        vectoresIguales(
            centro,
            (Vector2){916.0f, 366.0f}
        ),
        "Centro del tablero enemigo correcto"
    );

    tablero.x = -100;
    tablero.y = -200;
    tablero.tamCasilla = 20;

    comprobar(
        obtenerCentroTableroProyectil(
            &tablero, &centro
        ) == 1 &&
        vectoresIguales(
            centro,
            (Vector2){20.0f, -80.0f}
        ),
        "Coordenadas negativas admitidas"
    );

    tablero.tamCasilla = 1;

    comprobar(
        obtenerCentroTableroProyectil(
            &tablero, &centro
        ) == 1 &&
        vectoresIguales(
            centro,
            (Vector2){-94.0f, -194.0f}
        ),
        "Tamano minimo positivo admitido"
    );

    tablero.tamCasilla = 0;

    comprobar(
        obtenerCentroTableroProyectil(
            &tablero, &centro
        ) == 0,
        "Tamano cero rechazado"
    );

    comprobar(
        vectoresIguales(
            centro, (Vector2){0}
        ),
        "Centro limpiado tras error"
    );

    tablero.tamCasilla = -36;

    comprobar(
        obtenerCentroTableroProyectil(
            &tablero, &centro
        ) == 0,
        "Tamano negativo rechazado"
    );

    comprobar(
        obtenerCentroTableroProyectil(
            NULL, &centro
        ) == 0,
        "Tablero nulo rechazado"
    );

    comprobar(
        obtenerCentroTableroProyectil(
            &tablero, NULL
        ) == 0,
        "Salida nula rechazada"
    );
}

/* Grupo 2: centro de las casillas */

static void probarCentroCasillas(void)
{
    printf("\n--- CENTRO DE LAS CASILLAS ---\n");

    TableroGrafico tablero = {
        .x = 700,
        .y = 150,
        .tamCasilla = 36
    };

    Vector2 centro;

    comprobar(
        obtenerCentroCasillaProyectil(
            &tablero, 0, 0, &centro
        ) == 1,
        "Primera casilla calculada"
    );

    comprobar(
        vectoresIguales(
            centro,
            (Vector2){718.0f, 168.0f}
        ),
        "Centro de la primera casilla"
    );

    comprobar(
        obtenerCentroCasillaProyectil(
            &tablero, 11, 11, &centro
        ) == 1,
        "Ultima casilla calculada"
    );

    comprobar(
        vectoresIguales(
            centro,
            (Vector2){1114.0f, 564.0f}
        ),
        "Centro de la ultima casilla"
    );

    int todasCorrectas = 1;

    for (int fila = 0;
         fila < TAM_TABLERO;
         fila++)
    {
        for (int columna = 0;
             columna < TAM_TABLERO;
             columna++)
        {
            Vector2 esperado = {
                718.0f + columna * 36.0f,
                168.0f + fila * 36.0f
            };

            if (!obtenerCentroCasillaProyectil(
                    &tablero,
                    fila,
                    columna,
                    &centro
                ) ||
                !vectoresIguales(
                    centro, esperado
                ))
            {
                todasCorrectas = 0;
            }
        }
    }

    comprobar(
        todasCorrectas,
        "Centros correctos de las 144 casillas"
    );

    tablero.tamCasilla = 35;

    comprobar(
        obtenerCentroCasillaProyectil(
            &tablero, 0, 0, &centro
        ) == 1 &&
        vectoresIguales(
            centro,
            (Vector2){717.5f, 167.5f}
        ),
        "Centro decimal con tamano impar"
    );

    comprobar(
        !obtenerCentroCasillaProyectil(
            &tablero, -1, 0, &centro
        ),
        "Fila negativa rechazada"
    );

    comprobar(
        !obtenerCentroCasillaProyectil(
            &tablero, 0, -1, &centro
        ),
        "Columna negativa rechazada"
    );

    comprobar(
        !obtenerCentroCasillaProyectil(
            &tablero, TAM_TABLERO, 0, &centro
        ),
        "Fila fuera del tablero rechazada"
    );

    comprobar(
        !obtenerCentroCasillaProyectil(
            &tablero, 0, TAM_TABLERO, &centro
        ),
        "Columna fuera del tablero rechazada"
    );

    comprobar(
        vectoresIguales(
            centro, (Vector2){0}
        ),
        "Salida limpia tras coordenadas invalidas"
    );

    tablero.tamCasilla = 0;

    comprobar(
        !obtenerCentroCasillaProyectil(
            &tablero, 0, 0, &centro
        ),
        "Casilla de tamano cero rechazada"
    );

    tablero.tamCasilla = -1;

    comprobar(
        !obtenerCentroCasillaProyectil(
            &tablero, 0, 0, &centro
        ),
        "Casilla de tamano negativo rechazada"
    );

    comprobar(
        !obtenerCentroCasillaProyectil(
            NULL, 0, 0, &centro
        ),
        "Tablero nulo rechazado"
    );

    comprobar(
        !obtenerCentroCasillaProyectil(
            &tablero, 0, 0, NULL
        ),
        "Centro nulo rechazado"
    );
}

/* Grupo 3: conversion de resultados */

static void probarConversionResultados(void)
{
    printf("\n--- CONVERSION DE RESULTADOS ---\n");

    comprobar(
        convertirResultadoProyectil(
            RESULTADO_AGUA
        ) == ANIMACION_RESULTADO_AGUA,
        "Conversion de agua"
    );

    comprobar(
        convertirResultadoProyectil(
            RESULTADO_IMPACTO
        ) == ANIMACION_RESULTADO_IMPACTO,
        "Conversion de impacto"
    );

    comprobar(
        convertirResultadoProyectil(
            RESULTADO_HUNDIMIENTO
        ) == ANIMACION_RESULTADO_HUNDIMIENTO,
        "Conversion de hundimiento"
    );

    comprobar(
        convertirResultadoProyectil(
            DISPARO_INVALIDO
        ) == ANIMACION_RESULTADO_NINGUNO,
        "Conversion de disparo invalido"
    );

    comprobar(
        convertirResultadoProyectil(
            (ResultadoDisparo)99
        ) == ANIMACION_RESULTADO_NINGUNO,
        "Resultado desconocido rechazado"
    );
}

/* Grupo 4: proyectiles PvP */

static void probarProyectilesPVP(void)
{
    printf("\n--- PROYECTILES PVP ---\n");

    for (int atacante = 0;
         atacante < NUM_JUGADORES;
         atacante++)
    {
        Partida partida;
        CombateGrafico combate;
        DetectorEventosAnimacion detector;
        ControlAnimaciones animaciones;
        EventoCombateAnimado evento;
        ProyectilGrafico proyectil;

        prepararEntorno(
            &partida,
            &combate,
            &detector,
            &animaciones
        );

        comprobar(
            registrarDisparo(
                &partida,
                &combate,
                atacante,
                3,
                5
            ) == RESULTADO_AGUA,
            "Disparo real PVP"
        );

        comprobar(
            detectarEventoCombateAnimado(
                &detector,
                &combate.control,
                &partida,
                &evento
            ) == 1,
            "Evento PVP detectado"
        );

        comprobar(
            prepararProyectilGrafico(
                &evento,
                &combate,
                &partida,
                &proyectil
            ) == 1,
            "Proyectil PVP preparado"
        );

        comprobar(
            vectoresIguales(
                proyectil.origen,
                (Vector2){316.0f, 366.0f}
            ),
            "Origen en centro del tablero propio"
        );

        comprobar(
            vectoresIguales(
                proyectil.destino,
                (Vector2){898.0f, 276.0f}
            ),
            "Destino en casilla enemiga"
        );

        comprobar(
            coloresIguales(
                proyectil.color,
                COLOR_DISPARO_HUMANO
            ),
            "Color del disparo propio"
        );

        comprobar(
            proyectil.resultado ==
            ANIMACION_RESULTADO_AGUA,
            "Resultado visual de agua"
        );

        comprobar(
            proyectil.zonaHundimiento.longitud == 0,
            "Sin zona de hundimiento"
        );

        comprobar(
            detector.ultimoDisparoProcesado == 0,
            "Preparar no confirma el evento"
        );
    }
}

/* Grupo 5: proyectiles PvE */

static void probarProyectilesPVE(void)
{
    printf("\n--- PROYECTILES PVE ---\n");

    for (int atacante = 0;
         atacante < NUM_JUGADORES;
         atacante++)
    {
        Partida partida;
        CombateGrafico combate;
        DetectorEventosAnimacion detector;
        ControlAnimaciones animaciones;
        EventoCombateAnimado evento;
        ProyectilGrafico proyectil;

        prepararEntorno(
            &partida,
            &combate,
            &detector,
            &animaciones
        );

        partida.modo = MODO_PVE;

        partida.jugadores[1].tipo = JUGADOR_IA;

        comprobar(
            registrarDisparo(
                &partida,
                &combate,
                atacante,
                3,
                5
            ) == RESULTADO_AGUA,
            "Disparo real PVE"
        );

        comprobar(
            detectarEventoCombateAnimado(
                &detector,
                &combate.control,
                &partida,
                &evento
            ) == 1,
            "Evento PVE detectado"
        );

        comprobar(
            prepararProyectilGrafico(
                &evento,
                &combate,
                &partida,
                &proyectil
            ) == 1,
            "Proyectil PVE preparado"
        );

        Vector2 origenEsperado =
            atacante == 0 ?
            (Vector2){316.0f, 366.0f} :
            (Vector2){916.0f, 366.0f};

        Vector2 destinoEsperado =
            atacante == 0 ?
            (Vector2){898.0f, 276.0f} :
            (Vector2){298.0f, 276.0f};

        Color colorEsperado =
            atacante == 0 ?
            COLOR_DISPARO_HUMANO :
            COLOR_DISPARO_ENEMIGO;

        comprobar(
            vectoresIguales(
                proyectil.origen,
                origenEsperado
            ),
            "Origen correcto segun atacante"
        );

        comprobar(
            vectoresIguales(
                proyectil.destino,
                destinoEsperado
            ),
            "Destino correcto segun atacante"
        );

        comprobar(
            coloresIguales(
                proyectil.color,
                colorEsperado
            ),
            "Color correcto segun perspectiva"
        );

        comprobar(
            evento.jugadorVisible == 0,
            "Perspectiva humana conservada"
        );

        comprobar(
            proyectil.resultado ==
            ANIMACION_RESULTADO_AGUA,
            "Resultado visual correcto"
        );

        comprobar(
            proyectil.zonaHundimiento.longitud == 0,
            "Sin zona de hundimiento"
        );
    }
}

/* Grupo 6: impacto */

static void probarImpacto(void)
{
    printf("\n--- PROYECTIL DE IMPACTO ---\n");

    Partida partida;
    CombateGrafico combate;
    DetectorEventosAnimacion detector;
    ControlAnimaciones animaciones;
    EventoCombateAnimado evento;
    ProyectilGrafico proyectil;

    prepararEntorno(
        &partida,
        &combate,
        &detector,
        &animaciones
    );

    comprobar(
        colocarBarco(
            &partida.jugadores[1].tablero,
            0, 2, 2, HORIZONTAL
        ) == 1,
        "Barco colocado"
    );

    comprobar(
        registrarDisparo(
            &partida,
            &combate,
            0, 2, 2
        ) == RESULTADO_IMPACTO,
        "Impacto real registrado"
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &combate.control,
            &partida,
            &evento
        ) == 1,
        "Evento de impacto detectado"
    );

    comprobar(
        prepararProyectilGrafico(
            &evento,
            &combate,
            &partida,
            &proyectil
        ) == 1,
        "Proyectil de impacto preparado"
    );

    comprobar(
        proyectil.resultado ==
        ANIMACION_RESULTADO_IMPACTO,
        "Resultado visual de impacto"
    );

    comprobar(
        vectoresIguales(
            proyectil.destino,
            (Vector2){790.0f, 240.0f}
        ),
        "Centro de la casilla impactada"
    );

    comprobar(
        proyectil.zonaHundimiento.longitud == 0,
        "Impacto sin zona de hundimiento"
    );
}

/* Grupo 7: zonas de hundimiento */

static void probarHundimientos(void)
{
    printf("\n--- ZONAS DE HUNDIMIENTO ---\n");

    for (int atacante = 0;
         atacante < NUM_JUGADORES;
         atacante++)
    {
        for (int vertical = 0;
             vertical <= 1;
             vertical++)
        {
            Partida partida;
            CombateGrafico combate;
            DetectorEventosAnimacion detector;
            ControlAnimaciones animaciones;
            EventoCombateAnimado evento;
            ProyectilGrafico proyectil;

            prepararEntorno(
                &partida,
                &combate,
                &detector,
                &animaciones
            );

            partida.modo = MODO_PVE;

            partida.jugadores[1].tipo =
                JUGADOR_IA;

            Tablero *tablero =
                &partida.jugadores[
                    1 - atacante
                ].tablero;

            Orientacion orientacion =
                vertical ? VERTICAL : HORIZONTAL;

            comprobar(
                colocarBarco(
                    tablero,
                    0,
                    2,
                    3,
                    orientacion
                ) == 1,
                "Barco de prueba colocado"
            );

            int longitud =
                tablero->barcos[0].longitud;

            ResultadoDisparo resultado =
                DISPARO_INVALIDO;

            int fila = 2;
            int columna = 3;

            for (int i = 0;
                 i < longitud;
                 i++)
            {
                fila = 2 + (vertical ? i : 0);

                columna = 3 + (vertical ? 0 : i);

                resultado = registrarDisparo(
                    &partida,
                    &combate,
                    atacante,
                    fila,
                    columna
                );
            }

            comprobar(
                resultado == RESULTADO_HUNDIMIENTO,
                "Hundimiento real completado"
            );

            detector.ultimoDisparoProcesado =
                longitud - 1;

            comprobar(
                detectarEventoCombateAnimado(
                    &detector,
                    &combate.control,
                    &partida,
                    &evento
                ) == 1,
                "Evento de hundimiento detectado"
            );

            comprobar(
                prepararProyectilGrafico(
                    &evento,
                    &combate,
                    &partida,
                    &proyectil
                ) == 1,
                "Proyectil de hundimiento preparado"
            );

            comprobar(
                proyectil.resultado ==
                ANIMACION_RESULTADO_HUNDIMIENTO,
                "Resultado visual de hundimiento"
            );

            comprobar(
                proyectil.zonaHundimiento.longitud ==
                longitud,
                "Longitud visual correcta"
            );

            float xBase =
                atacante == 0 ? 700.0f : 100.0f;

            int centrosCorrectos = 1;

            for (int i = 0;
                 i < longitud;
                 i++)
            {
                Vector2 esperado = {
                    xBase + 18.0f +
                    (3 + (vertical ? 0 : i)) * 36.0f,

                    168.0f +
                    (2 + (vertical ? i : 0)) * 36.0f
                };

                if (!vectoresIguales(
                        proyectil.zonaHundimiento
                            .centros[i],
                        esperado
                    ))
                {
                    centrosCorrectos = 0;
                }
            }

            comprobar(
                centrosCorrectos,
                "Centros del barco correctamente calculados"
            );

            comprobar(
                vectoresIguales(
                    proyectil.destino,
                    (Vector2){
                        xBase + 18.0f + columna * 36.0f,
                        168.0f + fila * 36.0f
                    }
                ),
                "Destino en el ultimo impacto"
            );

            comprobar(
                coloresIguales(
                    proyectil.color,
                    atacante == 0 ?
                    COLOR_DISPARO_HUMANO :
                    COLOR_DISPARO_ENEMIGO
                ),
                "Color correcto del hundimiento"
            );
        }
    }
}

/* Grupo 8: reproduccion */

static void probarReproduccion(void)
{
    printf("\n--- REPRODUCCION DE PROYECTILES ---\n");

    ControlAnimaciones animaciones;

    inicializarControlAnimaciones(
        &animaciones
    );

    ProyectilGrafico proyectil = {
        .origen = {316.0f, 366.0f},
        .destino = {898.0f, 276.0f},
        .color = COLOR_DISPARO_HUMANO,
        .resultado = ANIMACION_RESULTADO_AGUA
    };

    comprobar(
        reproducirProyectilGrafico(
            &animaciones, &proyectil
        ) == 1,
        "Proyectil reproducido"
    );

    comprobar(
        disparoAnimadoActivo(&animaciones),
        "Animacion de disparo activa"
    );

    comprobar(
        vectoresIguales(
            animaciones.disparo.origen,
            proyectil.origen
        ),
        "Origen transferido correctamente"
    );

    comprobar(
        vectoresIguales(
            animaciones.disparo.destino,
            proyectil.destino
        ),
        "Destino transferido correctamente"
    );

    comprobar(
        coloresIguales(
            animaciones.disparo.color,
            proyectil.color
        ),
        "Color transferido correctamente"
    );

    comprobar(
        animaciones.eventoPendiente.resultado ==
        ANIMACION_RESULTADO_AGUA,
        "Resultado pendiente correcto"
    );

    comprobar(
        reproducirProyectilGrafico(
            &animaciones, &proyectil
        ) == 0,
        "Proyectil simultaneo rechazado"
    );

    actualizarControlAnimaciones(
        &animaciones,
        DURACION_EFECTO_DISPARO
    );

    comprobar(
        !disparoAnimadoActivo(&animaciones),
        "Proyectil finalizado"
    );

    comprobar(
        !animaciones.eventoPendiente.pendiente,
        "Resultado pendiente consumido"
    );

    comprobar(
        contarEfectosAnimados(&animaciones) == 1,
        "Salpicadura resultante activa"
    );

    actualizarControlAnimaciones(
        &animaciones,
        DURACION_EFECTO_AGUA
    );

    comprobar(
        !existenAnimacionesCombateActivas(
            &animaciones
        ),
        "Secuencia completamente finalizada"
    );

    proyectil.resultado =
        ANIMACION_RESULTADO_HUNDIMIENTO;

    comprobar(
        !reproducirProyectilGrafico(
            &animaciones, &proyectil
        ),
        "Hundimiento sin zona rechazado"
    );

    prepararZonaHundimientoGrafico(
        &proyectil.zonaHundimiento,
        proyectil.destino,
        36.0f,
        3,
        0
    );

    comprobar(
        reproducirProyectilGrafico(
            &animaciones, &proyectil
        ) == 1,
        "Proyectil de hundimiento reproducido"
    );

    comprobar(
        animaciones.eventoPendiente
            .zonaHundimiento.longitud == 3,
        "Zona transferida al controlador"
    );

    actualizarControlAnimaciones(
        &animaciones,
        DURACION_EFECTO_DISPARO
    );

    comprobar(
        contarEfectosAnimados(&animaciones) == 3,
        "Tres efectos de hundimiento activos"
    );

    comprobar(
        contarParticulasAnimadas(&animaciones) ==
        3 * NUM_PARTICULAS_HUNDIMIENTO,
        "Particulas de hundimiento correctas"
    );
}

/* Grupo 9: procesamiento de eventos */

static void probarProcesamiento(void)
{
    printf("\n--- PROCESAMIENTO DE EVENTOS ---\n");

    Partida partida;
    CombateGrafico combate;
    DetectorEventosAnimacion detector;
    ControlAnimaciones animaciones;

    prepararEntorno(
        &partida,
        &combate,
        &detector,
        &animaciones
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            &detector,
            &animaciones,
            &combate,
            &partida
        ),
        "Sin evento antes de disparar"
    );

    registrarDisparo(
        &partida, &combate, 0, 3, 5
    );

    comprobar(
        procesarEventoProyectilGrafico(
            &detector,
            &animaciones,
            &combate,
            &partida
        ) == 1,
        "Primer evento procesado"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 1,
        "Primer evento confirmado"
    );

    comprobar(
        disparoAnimadoActivo(&animaciones),
        "Primer proyectil activo"
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            &detector,
            &animaciones,
            &combate,
            &partida
        ),
        "Evento duplicado rechazado"
    );

    comprobar(
        contarEfectosAnimados(&animaciones) == 1,
        "Sin proyectiles duplicados"
    );

    registrarDisparo(
        &partida, &combate, 1, 4, 6
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            &detector,
            &animaciones,
            &combate,
            &partida
        ),
        "Segundo evento espera al primer proyectil"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 1,
        "Evento rechazado no se confirma"
    );

    actualizarControlAnimaciones(
        &animaciones,
        DURACION_EFECTO_DISPARO +
        DURACION_EFECTO_AGUA + 0.1f
    );

    comprobar(
        !existenAnimacionesCombateActivas(
            &animaciones
        ),
        "Primera secuencia finalizada"
    );

    comprobar(
        procesarEventoProyectilGrafico(
            &detector,
            &animaciones,
            &combate,
            &partida
        ) == 1,
        "Segundo evento recuperado"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 2,
        "Segundo evento confirmado"
    );

    comprobar(
        disparoAnimadoActivo(&animaciones),
        "Segundo proyectil activo"
    );

    comprobar(
        vectoresIguales(
            animaciones.disparo.destino,
            (Vector2){934.0f, 312.0f}
        ),
        "Destino del segundo proyectil correcto"
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            &detector,
            &animaciones,
            &combate,
            &partida
        ),
        "Segundo evento no se repite"
    );
}

/* Grupo 10: capacidad y confirmacion segura */

static void probarCapacidad(void)
{
    printf("\n--- CAPACIDAD Y CONFIRMACION ---\n");

    Partida partida;
    CombateGrafico combate;
    DetectorEventosAnimacion detector;
    ControlAnimaciones animaciones;

    prepararEntorno(
        &partida,
        &combate,
        &detector,
        &animaciones
    );

    registrarDisparo(
        &partida, &combate, 0, 3, 5
    );

    for (int i = 0;
         i < MAX_EFECTOS_GRAFICOS;
         i++)
    {
        crearEfectoGraficoPersonalizado(
            &animaciones.efectos,
            EFECTO_AGUA,
            0.0f,
            0.0f,
            10.0f
        );
    }

    comprobar(
        contarEfectosAnimados(&animaciones) ==
        MAX_EFECTOS_GRAFICOS,
        "Sistema de efectos completamente ocupado"
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            &detector,
            &animaciones,
            &combate,
            &partida
        ),
        "Evento rechazado por falta de capacidad"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 0,
        "Evento no confirmado por falta de capacidad"
    );

    comprobar(
        !animaciones.eventoPendiente.pendiente,
        "Sin evento visual parcialmente iniciado"
    );

    reiniciarControlAnimaciones(
        &animaciones
    );

    comprobar(
        procesarEventoProyectilGrafico(
            &detector,
            &animaciones,
            &combate,
            &partida
        ) == 1,
        "Evento recuperado al liberar capacidad"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 1,
        "Confirmacion realizada tras iniciar"
    );

    comprobar(
        disparoAnimadoActivo(&animaciones),
        "Proyectil recuperado correctamente"
    );
}

/* Grupo 11: eventos invalidos */

static void probarEventosInvalidos(void)
{
    printf("\n--- EVENTOS INVALIDOS ---\n");

    Partida partida;
    CombateGrafico combate;
    DetectorEventosAnimacion detector;
    ControlAnimaciones animaciones;
    EventoCombateAnimado evento;
    ProyectilGrafico proyectil;

    prepararEntorno(
        &partida,
        &combate,
        &detector,
        &animaciones
    );

    registrarDisparo(
        &partida, &combate, 0, 3, 5
    );

    detectarEventoCombateAnimado(
        &detector,
        &combate.control,
        &partida,
        &evento
    );

    EventoCombateAnimado original = evento;

    evento.atacante = -1;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Atacante negativo rechazado"
    );

    evento = original;
    evento.defensor = NUM_JUGADORES;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Defensor fuera de rango rechazado"
    );

    evento = original;
    evento.defensor = evento.atacante;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Atacante y defensor iguales rechazados"
    );

    evento = original;
    evento.jugadorVisible = -1;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Jugador visible invalido rechazado"
    );

    evento = original;
    evento.fila = -1;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Fila negativa rechazada"
    );

    evento = original;
    evento.columna = TAM_TABLERO;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Columna fuera del tablero rechazada"
    );

    evento = original;
    evento.identificador = 0;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Identificador cero rechazado"
    );

    evento = original;
    evento.identificador++;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Identificador incoherente rechazado"
    );

    evento = original;
    evento.fila++;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Fila distinta al ultimo disparo rechazada"
    );

    evento = original;
    evento.columna++;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Columna distinta al ultimo disparo rechazada"
    );

    evento = original;
    evento.resultado = RESULTADO_IMPACTO;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Resultado distinto al original rechazado"
    );

    evento = original;
    evento.atacante = 1;
    evento.defensor = 0;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Atacante distinto al original rechazado"
    );

    evento = original;
    evento.jugadorVisible = 1;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Perspectiva distinta al control rechazada"
    );

    comprobar(
        proyectilLimpio(&proyectil),
        "Proyectil limpio tras errores"
    );

    comprobar(
        prepararProyectilGrafico(
            &original, &combate,
            &partida, &proyectil
        ) == 1,
        "Evento original sigue siendo valido"
    );
}

/* Grupo 12: estados incoherentes */

static void probarEstadosInvalidos(void)
{
    printf("\n--- ESTADOS INCOHERENTES ---\n");

    Partida partida;
    CombateGrafico combate;
    DetectorEventosAnimacion detector;
    ControlAnimaciones animaciones;
    EventoCombateAnimado evento;
    ProyectilGrafico proyectil;

    prepararEntorno(
        &partida,
        &combate,
        &detector,
        &animaciones
    );

    registrarDisparo(
        &partida, &combate, 0, 3, 5
    );

    detectarEventoCombateAnimado(
        &detector,
        &combate.control,
        &partida,
        &evento
    );

    combate.control.estado =
        COMBATE_GRAFICO_ESPERANDO_DISPARO;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Estado sin resultado rechazado"
    );

    combate.control.estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    combate.control.hayResultado = 0;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Ausencia de resultado rechazada"
    );

    combate.control.hayResultado = 1;

    partida.modo = (ModoJuego)99;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Modo desconocido rechazado"
    );

    partida.modo = MODO_PVP;

    combate.control.jugadorVisible = 1;
    evento.jugadorVisible = 1;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Perspectiva PVP incorrecta rechazada"
    );

    partida.modo = MODO_PVE;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Perspectiva PVE incorrecta rechazada"
    );

    partida.modo = MODO_PVP;

    combate.control.jugadorVisible = 0;
    evento.jugadorVisible = 0;

    Casilla *casilla =
        &partida.jugadores[1].tablero
            .casillas[3][5];

    casilla->disparada = 0;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Casilla no disparada rechazada"
    );

    casilla->disparada = 1;
    casilla->idBarco = 0;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Resultado de agua sobre barco rechazado"
    );

    casilla->idBarco = SIN_BARCO;

    evento.resultado = RESULTADO_IMPACTO;

    combate.control.ultimoResultado =
        RESULTADO_IMPACTO;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Impacto sobre agua rechazado"
    );

    evento.resultado = RESULTADO_HUNDIMIENTO;

    combate.control.ultimoResultado =
        RESULTADO_HUNDIMIENTO;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Hundimiento sobre agua rechazado"
    );

    evento.resultado = RESULTADO_AGUA;

    combate.control.ultimoResultado =
        RESULTADO_AGUA;

    combate.tableroPropio.tamCasilla = 0;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Tablero de origen invalido rechazado"
    );

    combate.tableroPropio.tamCasilla = 36;

    combate.tableroEnemigo.tamCasilla = 0;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Tablero de destino invalido rechazado"
    );

    comprobar(
        proyectilLimpio(&proyectil),
        "Sin datos parciales tras error geometrico"
    );

    combate.tableroEnemigo.tamCasilla = 36;

    comprobar(
        prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ) == 1,
        "Preparacion recuperada tras corregir estado"
    );
}

/* Grupo 13: hundimientos invalidos */

static void probarHundimientosInvalidos(void)
{
    printf("\n--- HUNDIMIENTOS INVALIDOS ---\n");

    Partida partida;
    CombateGrafico combate;
    DetectorEventosAnimacion detector;
    ControlAnimaciones animaciones;
    EventoCombateAnimado evento;
    ProyectilGrafico proyectil;

    prepararEntorno(
        &partida,
        &combate,
        &detector,
        &animaciones
    );

    Tablero *tablero =
        &partida.jugadores[1].tablero;

    colocarBarco(
        tablero, 0, 2, 2, HORIZONTAL
    );

    registrarDisparo(
        &partida, &combate, 0, 2, 2
    );

    detectarEventoCombateAnimado(
        &detector,
        &combate.control,
        &partida,
        &evento
    );

    evento.resultado = RESULTADO_HUNDIMIENTO;

    combate.control.ultimoResultado =
        RESULTADO_HUNDIMIENTO;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Hundimiento prematuro rechazado"
    );

    int longitud = tablero->barcos[0].longitud;

    for (int i = 1; i < longitud; i++)
    {
        registrarDisparo(
            &partida,
            &combate,
            0,
            2,
            2 + i
        );
    }

    detector.ultimoDisparoProcesado =
        longitud - 1;

    detectarEventoCombateAnimado(
        &detector,
        &combate.control,
        &partida,
        &evento
    );

    Barco original = tablero->barcos[0];

    tablero->barcos[0].orientacion =
        (Orientacion)99;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Orientacion invalida rechazada"
    );

    tablero->barcos[0] = original;

    tablero->barcos[0].longitud = 1;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Longitud inferior al minimo rechazada"
    );

    tablero->barcos[0] = original;

    tablero->barcos[0].longitud =
        MAX_CASILLAS_HUNDIMIENTO + 1;

    tablero->barcos[0].impactos =
        tablero->barcos[0].longitud;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Longitud superior al maximo rechazada"
    );

    tablero->barcos[0] = original;

    tablero->barcos[0].columna =
        TAM_TABLERO - 1;

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ),
        "Barco fuera del tablero rechazado"
    );

    tablero->barcos[0] = original;

    comprobar(
        prepararProyectilGrafico(
            &evento, &combate,
            &partida, &proyectil
        ) == 1,
        "Hundimiento valido recuperado"
    );
}

/* Grupo 14: punteros y entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- ENTRADAS INVALIDAS ---\n");

    Partida partida;
    CombateGrafico combate;
    DetectorEventosAnimacion detector;
    ControlAnimaciones animaciones;
    EventoCombateAnimado evento;
    ProyectilGrafico proyectil;

    prepararEntorno(
        &partida,
        &combate,
        &detector,
        &animaciones
    );

    registrarDisparo(
        &partida, &combate, 0, 3, 5
    );

    detectarEventoCombateAnimado(
        &detector,
        &combate.control,
        &partida,
        &evento
    );

    comprobar(
        !prepararProyectilGrafico(
            NULL, &combate,
            &partida, &proyectil
        ),
        "Evento nulo rechazado"
    );

    comprobar(
        !prepararProyectilGrafico(
            &evento, NULL,
            &partida, &proyectil
        ),
        "Combate nulo rechazado"
    );

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            NULL, &proyectil
        ),
        "Partida nula rechazada"
    );

    comprobar(
        !prepararProyectilGrafico(
            &evento, &combate,
            &partida, NULL
        ),
        "Proyectil de salida nulo rechazado"
    );

    comprobar(
        proyectilLimpio(&proyectil),
        "Salida limpia tras entradas nulas"
    );

    comprobar(
        !reproducirProyectilGrafico(
            NULL, &proyectil
        ),
        "Controlador nulo rechazado"
    );

    comprobar(
        !reproducirProyectilGrafico(
            &animaciones, NULL
        ),
        "Proyectil nulo rechazado"
    );

    comprobar(
        !reproducirProyectilGrafico(
            &animaciones, &proyectil
        ),
        "Proyectil sin resultado rechazado"
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            NULL, &animaciones,
            &combate, &partida
        ),
        "Procesamiento con detector nulo"
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            &detector, NULL,
            &combate, &partida
        ),
        "Procesamiento con controlador nulo"
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            &detector, &animaciones,
            NULL, &partida
        ),
        "Procesamiento con combate nulo"
    );

    comprobar(
        !procesarEventoProyectilGrafico(
            &detector, &animaciones,
            &combate, NULL
        ),
        "Procesamiento con partida nula"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 0,
        "Entradas invalidas no confirman eventos"
    );

    comprobar(
        !existenAnimacionesCombateActivas(
            &animaciones
        ),
        "Entradas invalidas no crean animaciones"
    );
}

/* Programa principal */

int main(void)
{
    printf("====================================\n");
    printf(" NAVAL ZERO - PROYECTILES GRAFICOS\n");
    printf(" PRUEBAS DE REGRESION v0.4.0\n");
    printf("====================================\n");

    probarCentroTablero();
    probarCentroCasillas();
    probarConversionResultados();
    probarProyectilesPVP();
    probarProyectilesPVE();
    probarImpacto();
    probarHundimientos();
    probarReproduccion();
    probarProcesamiento();
    probarCapacidad();
    probarEventosInvalidos();
    probarEstadosInvalidos();
    probarHundimientosInvalidos();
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
