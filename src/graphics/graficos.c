#include <stdlib.h>
#include <time.h>

#include "raylib.h"
#include "graphics/graficos.h"
#include "graphics/escenas.h"
#include "ui/ui.h"
#include "ui/menu_grafico.h"
#include "graphics/contexto_grafico.h"
#include "ui/modo_grafico.h"
#include "ui/dificultad_grafica.h"
#include "graphics/preparacion_grafica.h"
#include "ui/privacidad_grafica.h"
#include "graphics/combate_grafico.h"
#include "graphics/acciones_combate.h"
#include "graphics/victoria_grafica.h"
#include "ai/ia_grafica.h"
#include "effects/control_animaciones.h"

/* Volver desde la fase de preparacion */

static void cancelarPreparacionGrafica(
    ContextoGrafico *contexto
)
{
    contexto->preparacion.estado =
        PREPARACION_CANCELADA;

    reiniciarIAGrafica(
        &contexto->iaGrafica
    );

    reiniciarAnimacionesContextoGrafico(
        contexto
    );

    reiniciarDetectorContextoGrafico(
        contexto
    );

    if (contexto->modo == MODO_PVE)
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_DIFICULTAD
        );
    }
    else
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_MODO_JUEGO
        );
    }
}

/* Gestionar la escena de colocacion */

static void dibujarEscenaColocacion(
    ContextoGrafico *contexto
)
{
    PreparacionGrafica *preparacion =
        &contexto->preparacion;

    Partida *partida =
        &contexto->partida;

    switch (preparacion->estado)
    {
        case PREPARACION_EN_CURSO:
        {
            int indice =
                preparacion->jugadorActual;

            if (
                indice < 0 ||
                indice >= NUM_JUGADORES
            )
            {
                ClearBackground(UI_FONDO);

                cancelarPreparacionGrafica(
                    contexto
                );

                return;
            }

            Jugador *jugador =
                &partida->jugadores[indice];

            AccionColocacion accion =
                dibujarColocacionGrafica(
                    &preparacion->colocacion,
                    &jugador->tablero,
                    jugador->id
                );

            procesarPreparacionGrafica(
                preparacion,
                partida,
                accion
            );

            break;
        }

        case PREPARACION_PRIVACIDAD:
        {
            AccionPrivacidad accion =
                dibujarPrivacidadGrafica(
                    partida->jugadores[1].id,
                    "El jugador anterior ha terminado su despliegue."
                );

            procesarPrivacidadPreparacion(
                preparacion,
                partida,
                accion
            );

            break;
        }

        case PREPARACION_COMPLETADA:

            ClearBackground(UI_FONDO);

            break;

        case PREPARACION_CANCELADA:

            ClearBackground(UI_FONDO);

            break;
    }

    /* Gestionar el resultado de la preparacion */

    if (
        preparacion->estado ==
        PREPARACION_COMPLETADA
    )
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_COMBATE
        );
    }
    else if (
        preparacion->estado ==
        PREPARACION_CANCELADA
    )
    {
        cancelarPreparacionGrafica(
            contexto
        );
    }
}

/* Comprobar si el combate espera una animacion */

static int combateEsperandoAnimacion(
    const ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return 0;
    }

    return existeEventoPendienteContextoGrafico(
               contexto
           ) ||
           existenAnimacionesCombateActivas(
               &contexto->animaciones
           );
}

/* Obtener la transicion correspondiente al turno */

static TipoTransicionGrafica obtenerTransicionTurno(
    const ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return TRANSICION_NINGUNA;
    }

    const Partida *partida =
        &contexto->partida;

    const ControlCombateGrafico *control =
        &contexto->combate.control;

    if (
        partida->finalizada ||
        partida->turnoActual < 0 ||
        partida->turnoActual >= NUM_JUGADORES
    )
    {
        return TRANSICION_NINGUNA;
    }

    if (
        control->estado ==
        COMBATE_GRAFICO_TURNO_IA
    )
    {
        if (
            partida->modo == MODO_PVE &&
            partida->jugadores[
                partida->turnoActual
            ].tipo == JUGADOR_IA
        )
        {
            return TRANSICION_TURNO_IA;
        }

        return TRANSICION_NINGUNA;
    }

    if (
        control->estado !=
        COMBATE_GRAFICO_ESPERANDO_DISPARO
    )
    {
        return TRANSICION_NINGUNA;
    }

    if (
        control->jugadorVisible !=
        partida->turnoActual
    )
    {
        return TRANSICION_NINGUNA;
    }

    if (
        partida->jugadores[
            partida->turnoActual
        ].tipo != JUGADOR_HUMANO
    )
    {
        return TRANSICION_NINGUNA;
    }

    if (partida->turnoActual == 0)
    {
        return TRANSICION_JUGADOR_1;
    }

    return TRANSICION_JUGADOR_2;
}

/* Iniciar la animacion de un nuevo turno */

static void iniciarTransicionTurno(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    TipoTransicionGrafica tipo =
        obtenerTransicionTurno(contexto);

    if (tipo == TRANSICION_NINGUNA)
    {
        return;
    }

    iniciarTransicionAnimada(
        &contexto->animaciones,
        tipo
    );
}

/* Gestionar los cambios de estado del combate */

static void gestionarTransicionCombate(
    ContextoGrafico *contexto,
    EstadoCombateGrafico estadoAnterior
)
{
    if (contexto == NULL)
    {
        return;
    }

    EstadoCombateGrafico estadoActual =
        contexto->combate.control.estado;

    /* Evitar reiniciar la animacion cada fotograma */

    if (estadoActual == estadoAnterior)
    {
        return;
    }

    switch (estadoActual)
    {
        case COMBATE_GRAFICO_ESPERANDO_DISPARO:
        case COMBATE_GRAFICO_TURNO_IA:

            iniciarTransicionTurno(
                contexto
            );

            break;

        case COMBATE_GRAFICO_MOSTRANDO_RESULTADO:
        case COMBATE_GRAFICO_PRIVACIDAD:
        case COMBATE_GRAFICO_FINALIZADO:
        case COMBATE_GRAFICO_CANCELADO:

            reiniciarTransicionGrafica(
                &contexto->animaciones.transicion
            );

            break;

        default:

            break;
    }
}

/* Dibujar la transicion del turno actual */

static void dibujarTransicionTurno(
    const ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    EstadoCombateGrafico estado =
        contexto->combate.control.estado;

    /* No mostrar transiciones durante la privacidad */

    if (
        estado !=
            COMBATE_GRAFICO_ESPERANDO_DISPARO &&
        estado !=
            COMBATE_GRAFICO_TURNO_IA
    )
    {
        return;
    }

    if (!transicionAnimadaActiva(
        &contexto->animaciones
    ))
    {
        return;
    }

    Rectangle zona =
    {
        0.0f,
        70.0f,
        (float)ANCHO_VENTANA,
        140.0f
    };

    dibujarTransicionAnimada(
        &contexto->animaciones,
        zona
    );
}

/* Filtrar las acciones durante una animacion */

static AccionCombateGrafico filtrarAccionAnimada(
    const ContextoGrafico *contexto,
    AccionCombateGrafico accion
)
{
    if (!combateEsperandoAnimacion(contexto))
    {
        return accion;
    }

    /*
     * Permitir abandonar el combate,
     * pero impedir avanzar de turno
     * mientras haya animaciones pendientes.
     */

    if (
        accion == ACCION_COMBATE_DISPARAR ||
        accion == ACCION_COMBATE_CONTINUAR ||
        accion == ACCION_COMBATE_CONFIRMAR_PRIVACIDAD
    )
    {
        return ACCION_COMBATE_NINGUNA;
    }

    return accion;
}

/* Gestionar la escena de combate */

static void dibujarEscenaCombate(
    ContextoGrafico *contexto,
    float deltaTiempo
)
{
    CombateGrafico *combate =
        &contexto->combate;

    Partida *partida =
        &contexto->partida;

    IAGrafica *iaGrafica =
        &contexto->iaGrafica;

    /* Guardar el estado al comenzar el fotograma */

    EstadoCombateGrafico estadoAnterior =
        combate->control.estado;

    /* Recuperar posibles eventos pendientes */

    procesarEventosContextoGrafico(
        contexto
    );

    /* Dibujar el combate con el radar animado */

    AccionCombateGrafico accion =
        dibujarCombateGraficoAnimado(
            combate,
            partida,
            iaGrafica,
            &contexto->animaciones
        );

    /* Dibujar las animaciones de combate */

    if (
        combate->control.estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO
    )
    {
        dibujarAnimacionesCombate(
            &contexto->animaciones
        );
    }

    /* Dibujar la transicion sobre la interfaz */

    dibujarTransicionTurno(
        contexto
    );

    /* Filtrar acciones incompatibles */

    accion = filtrarAccionAnimada(
        contexto,
        accion
    );

    /* Procesar primero las acciones humanas */

    procesarAccionCombate(
        combate,
        partida,
        accion
    );

    /* Gestionar la cancelacion */

    if (
        combate->control.estado ==
        COMBATE_GRAFICO_CANCELADO
    )
    {
        reiniciarIAGrafica(iaGrafica);

        reiniciarAnimacionesContextoGrafico(
            contexto
        );

        reiniciarDetectorContextoGrafico(
            contexto
        );

        contexto->preparacion.estado =
            PREPARACION_CANCELADA;

        cambiarEscena(
            &contexto->escenas,
            ESCENA_MENU_PRINCIPAL
        );

        return;
    }

    /* Detectar disparos del jugador humano */

    procesarEventosContextoGrafico(
        contexto
    );

    /* Limpiar efectos al cambiar de perspectiva */

    if (
        combate->control.estado ==
        COMBATE_GRAFICO_PRIVACIDAD &&
        estadoAnterior != COMBATE_GRAFICO_PRIVACIDAD
    )
    {
        reiniciarAnimacionesContextoGrafico(
            contexto
        );
    }

    /* Detectar cambios de turno del jugador */

    gestionarTransicionCombate(
        contexto,
        estadoAnterior
    );

    /* Gestionar la finalizacion */

    if (combateListoParaResultados(
        &combate->control,
        partida
    ))
    {
        if (combateEsperandoAnimacion(contexto))
        {
            return;
        }

        reiniciarIAGrafica(iaGrafica);

        cambiarEscena(
            &contexto->escenas,
            ESCENA_RESULTADOS
        );

        return;
    }

    /* Guardar el estado anterior a la IA */

    EstadoCombateGrafico estadoAntesIA =
        combate->control.estado;

    /* Actualizar el temporizador enemigo */

    if (puedeDispararIACombateGrafico(
        &combate->control,
        partida
    ))
    {
        float tiempoIA = 0.0f;

        /* No acumular tiempo del turno anterior */

        if (
            estadoAnterior ==
            COMBATE_GRAFICO_TURNO_IA
        )
        {
            tiempoIA = deltaTiempo;
        }
        else
        {
            reiniciarIAGrafica(iaGrafica);
        }

        /* No disparar durante efectos pendientes */

        if (!combateEsperandoAnimacion(contexto))
        {
            actualizarIAGrafica(
                iaGrafica,
                &combate->control,
                partida,
                tiempoIA
            );
        }
    }
    else
    {
        reiniciarIAGrafica(iaGrafica);
    }

    /* Detectar disparos realizados por la IA */

    procesarEventosContextoGrafico(
        contexto
    );

    /* Gestionar los cambios provocados por la IA */

    gestionarTransicionCombate(
        contexto,
        estadoAntesIA
    );
}

/* Dibujar los resultados provisionales */

static void dibujarEscenaResultados(
    ContextoGrafico *contexto
)
{
    const Partida *partida =
        &contexto->partida;

    int ganador =
        obtenerGanadorGrafico(partida);

    Rectangle panel =
    {
        240,
        175,
        800,
        350
    };

    Rectangle botonVolver =
    {
        440,
        550,
        400,
        60
    };

    ClearBackground(UI_FONDO);

    dibujarEncabezado(
        "RESULTADOS DE COMBATE"
    );

    dibujarPanel(panel);

    if (ganador != SIN_GANADOR)
    {
        const Jugador *jugador =
            &partida->jugadores[ganador];

        float precision = 0.0f;

        if (jugador->disparos > 0)
        {
            precision =
                (float)jugador->aciertos /
                (float)jugador->disparos *
                100.0f;
        }

        const char *titulo =
            "VICTORIA";

        Color color =
            UI_PRINCIPAL;

        if (
            partida->modo == MODO_PVE &&
            jugador->tipo == JUGADOR_IA
        )
        {
            titulo = "DERROTA";

            color = UI_PELIGRO;
        }

        dibujarTextoCentrado(
            titulo,
            ANCHO_VENTANA / 2,
            200,
            48,
            color
        );

        dibujarTextoCentrado(
            TextFormat(
                "GANADOR: JUGADOR %d",
                jugador->id
            ),
            ANCHO_VENTANA / 2,
            270,
            26,
            UI_TEXTO
        );

        dibujarSeparador(
            300,
            315,
            680
        );

        dibujarTextoCentrado(
            TextFormat(
                "DISPAROS: %d",
                jugador->disparos
            ),
            ANCHO_VENTANA / 2,
            340,
            22,
            UI_TEXTO
        );

        dibujarTextoCentrado(
            TextFormat(
                "ACIERTOS: %d",
                jugador->aciertos
            ),
            ANCHO_VENTANA / 2,
            375,
            22,
            UI_TEXTO
        );

        dibujarTextoCentrado(
            TextFormat(
                "FALLOS: %d",
                jugador->fallos
            ),
            ANCHO_VENTANA / 2,
            410,
            22,
            UI_TEXTO
        );

        dibujarTextoCentrado(
            TextFormat(
                "PRECISION: %.1f%%",
                precision
            ),
            ANCHO_VENTANA / 2,
            445,
            24,
            UI_PRINCIPAL
        );

        dibujarTextoCentrado(
            "Informe de combate provisional",
            ANCHO_VENTANA / 2,
            490,
            16,
            UI_SECUNDARIO
        );
    }
    else
    {
        dibujarTextoCentrado(
            "RESULTADO NO DISPONIBLE",
            ANCHO_VENTANA / 2,
            320,
            28,
            UI_PELIGRO
        );
    }

    if (dibujarBoton(
        botonVolver,
        "VOLVER AL MENU",
        1
    ))
    {
        contexto->preparacion.estado =
            PREPARACION_CANCELADA;

        reiniciarIAGrafica(
            &contexto->iaGrafica
        );

        reiniciarAnimacionesContextoGrafico(
            contexto
        );

        reiniciarDetectorContextoGrafico(
            contexto
        );

        cambiarEscena(
            &contexto->escenas,
            ESCENA_MENU_PRINCIPAL
        );
    }

    dibujarPiePantalla();
}

/* Dibujar las pantallas pendientes */

static void dibujarEscenaProvisional(
    ContextoGrafico *contexto
)
{
    TipoEscena escena =
        obtenerEscenaActual(
            &contexto->escenas
        );

    Rectangle botonVolver =
    {
        440,
        540,
        400,
        60
    };

    ClearBackground(UI_FONDO);

    dibujarEncabezado(
        obtenerNombreEscena(escena)
    );

    dibujarTextoCentrado(
        "PANTALLA EN DESARROLLO",
        ANCHO_VENTANA / 2,
        260,
        32,
        UI_PRINCIPAL
    );

    dibujarTextoCentrado(
        "Disponible proximamente",
        ANCHO_VENTANA / 2,
        320,
        20,
        UI_SECUNDARIO
    );

    if (dibujarBoton(
        botonVolver,
        "VOLVER AL MENU",
        1
    ))
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_MENU_PRINCIPAL
        );
    }

    dibujarPiePantalla();
}

/* Gestion del renderizado */

static void dibujarEscena(
    ContextoGrafico *contexto,
    float deltaTiempo
)
{
    switch (obtenerEscenaActual(
        &contexto->escenas
    ))
    {
        case ESCENA_MENU_PRINCIPAL:

            dibujarMenuGrafico(
                &contexto->escenas
            );

            break;

        case ESCENA_MODO_JUEGO:

            dibujarSeleccionModo(
                contexto
            );

            break;

        case ESCENA_DIFICULTAD:

            dibujarSeleccionDificultad(
                contexto
            );

            break;

        case ESCENA_COLOCACION:

            dibujarEscenaColocacion(
                contexto
            );

            break;

        case ESCENA_COMBATE:

            dibujarEscenaCombate(
                contexto,
                deltaTiempo
            );

            break;

        case ESCENA_RESULTADOS:

            dibujarEscenaResultados(
                contexto
            );

            break;

        case ESCENA_PUNTUACIONES:

            dibujarEscenaProvisional(
                contexto
            );

            break;

        case ESCENA_SALIR:

            break;
    }
}

/* Gestionar la entrada a una nueva escena */

static void gestionarCambioEscena(
    ContextoGrafico *contexto,
    TipoEscena escenaAnterior
)
{
    TipoEscena escenaActual =
        obtenerEscenaActual(
            &contexto->escenas
        );

    if (escenaActual == escenaAnterior)
    {
        return;
    }

    /* Limpiar sistemas al abandonar el combate */

    if (escenaAnterior == ESCENA_COMBATE)
    {
        reiniciarIAGrafica(
            &contexto->iaGrafica
        );

        reiniciarAnimacionesContextoGrafico(
            contexto
        );

        reiniciarDetectorContextoGrafico(
            contexto
        );
    }

    switch (escenaActual)
    {
        case ESCENA_COLOCACION:
        {
            DificultadIA dificultad =
                contexto->modo == MODO_PVP
                    ? IA_NORMAL
                    : contexto->dificultad;

            reiniciarIAGrafica(
                &contexto->iaGrafica
            );

            reiniciarAnimacionesContextoGrafico(
                contexto
            );

            reiniciarDetectorContextoGrafico(
                contexto
            );

            iniciarPreparacionGrafica(
                &contexto->preparacion,
                &contexto->partida,
                contexto->modo,
                dificultad
            );

            break;
        }

        case ESCENA_COMBATE:

            reiniciarIAGrafica(
                &contexto->iaGrafica
            );

            reiniciarAnimacionesContextoGrafico(
                contexto
            );

            reiniciarDetectorContextoGrafico(
                contexto
            );

            if (
                contexto->preparacion.estado ==
                PREPARACION_COMPLETADA
            )
            {
                inicializarCombateGrafico(
                    &contexto->combate,
                    &contexto->partida
                );

                sincronizarDetectorContextoGrafico(
                    contexto
                );

                /* Iniciar la transicion del primer turno */

                iniciarTransicionTurno(
                    contexto
                );
            }
            else
            {
                cancelarCombateGrafico(
                    &contexto->combate.control
                );

                cambiarEscena(
                    &contexto->escenas,
                    ESCENA_MENU_PRINCIPAL
                );
            }

            break;

        default:

            break;
    }
}

/* Bucle principal grafico */

void iniciarInterfazGrafica(void)
{
    srand((unsigned int)time(NULL));

    ContextoGrafico contexto;

    inicializarContextoGrafico(
        &contexto
    );

    InitWindow(
        ANCHO_VENTANA,
        ALTO_VENTANA,
        "NAVAL ZERO v0.4.0"
    );

    SetTargetFPS(FPS_OBJETIVO);

    while (
        !WindowShouldClose() &&
        obtenerEscenaActual(
            &contexto.escenas
        ) != ESCENA_SALIR
    )
    {
        TipoEscena escenaAnterior =
            obtenerEscenaActual(
                &contexto.escenas
            );

        /* Obtener el tiempo del fotograma */

        float deltaTiempo =
            GetFrameTime();

        /* Actualizar los sistemas visuales */

        actualizarAnimacionesContextoGrafico(
            &contexto,
            deltaTiempo
        );

        BeginDrawing();

        dibujarEscena(
            &contexto,
            deltaTiempo
        );

        EndDrawing();

        gestionarCambioEscena(
            &contexto,
            escenaAnterior
        );
    }

    CloseWindow();
}
