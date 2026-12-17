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

/* Gestionar la escena de combate */

static void dibujarEscenaCombate(
    ContextoGrafico *contexto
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

    /* Dibujar y detectar una accion */

    AccionCombateGrafico accion =
        dibujarCombateGrafico(
            combate,
            partida,
            iaGrafica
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

        contexto->preparacion.estado =
            PREPARACION_CANCELADA;

        cambiarEscena(
            &contexto->escenas,
            ESCENA_MENU_PRINCIPAL
        );

        return;
    }

    /* Gestionar la finalizacion */

    if (combateListoParaResultados(
        &combate->control,
        partida
    ))
    {
        reiniciarIAGrafica(iaGrafica);

        cambiarEscena(
            &contexto->escenas,
            ESCENA_RESULTADOS
        );

        return;
    }

    /* Actualizar el temporizador enemigo */

    if (puedeDispararIACombateGrafico(
        &combate->control,
        partida
    ))
    {
        float deltaTiempo = 0.0f;

        /* No acumular tiempo del turno anterior */

        if (
            estadoAnterior ==
            COMBATE_GRAFICO_TURNO_IA
        )
        {
            deltaTiempo = GetFrameTime();
        }
        else
        {
            reiniciarIAGrafica(iaGrafica);
        }

        actualizarIAGrafica(
            iaGrafica,
            &combate->control,
            partida,
            deltaTiempo
        );
    }
    else
    {
        reiniciarIAGrafica(iaGrafica);
    }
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
    ContextoGrafico *contexto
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
                contexto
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

    /* Eliminar cualquier temporizador pendiente */

    if (escenaAnterior == ESCENA_COMBATE)
    {
        reiniciarIAGrafica(
            &contexto->iaGrafica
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

            if (
                contexto->preparacion.estado ==
                PREPARACION_COMPLETADA
            )
            {
                inicializarCombateGrafico(
                    &contexto->combate,
                    &contexto->partida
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

        BeginDrawing();

        dibujarEscena(
            &contexto
        );

        EndDrawing();

        gestionarCambioEscena(
            &contexto,
            escenaAnterior
        );
    }

    CloseWindow();
}