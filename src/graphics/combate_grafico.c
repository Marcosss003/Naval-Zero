#include <stddef.h>

#include "graphics/combate_grafico.h"
#include "graphics/barco_grafico.h"
#include "graphics/disparo_grafico.h"
#include "graphics/objetivo_grafico.h"
#include "graphics/resultado_grafico.h"
#include "ui/privacidad_grafica.h"
#include "ui/panel_ia_grafica.h"
#include "ui/panel_victoria_grafica.h"
#include "ui/ui.h"

/* Inicializar la pantalla de combate */

void inicializarCombateGrafico(
    CombateGrafico *combate,
    const Partida *partida
)
{
    if (combate == NULL)
    {
        return;
    }

    inicializarTableroGrafico(
        &combate->tableroPropio,
        80,
        215,
        TAM_CASILLA_GRAFICA
    );

    inicializarTableroGrafico(
        &combate->tableroEnemigo,
        768,
        215,
        TAM_CASILLA_GRAFICA
    );

    inicializarControlCombateGrafico(
        &combate->control,
        partida
    );
}

/* Dibujar una estadistica del panel */

static void dibujarEstadisticaCombate(
    const char *nombre,
    const char *valor,
    int posicionY
)
{
    int tamano = 16;

    DrawText(
        nombre,
        548,
        posicionY,
        tamano,
        UI_TEXTO
    );

    int anchoValor =
        MeasureText(valor, tamano);

    DrawText(
        valor,
        732 - anchoValor,
        posicionY,
        tamano,
        UI_PRINCIPAL
    );
}

/* Dibujar el estado actual del combate */

static void dibujarEstadoCombate(
    const ControlCombateGrafico *control
)
{
    switch (control->estado)
    {
        case COMBATE_GRAFICO_ESPERANDO_DISPARO:

            dibujarTextoCentrado(
                "TU TURNO",
                640,
                290,
                18,
                UI_PRINCIPAL
            );

            break;

        case COMBATE_GRAFICO_MOSTRANDO_RESULTADO:

            dibujarTextoCentrado(
                control->ultimoAtacante ==
                control->jugadorVisible
                    ? "ULTIMO DISPARO"
                    : "DISPARO RECIBIDO",
                640,
                290,
                16,
                UI_SECUNDARIO
            );

            break;

        case COMBATE_GRAFICO_TURNO_IA:

            dibujarTextoCentrado(
                "TURNO DE LA IA",
                640,
                290,
                18,
                UI_SECUNDARIO
            );

            break;

        default:

            break;
    }
}

/* Dibujar el objetivo, resultado o progreso de IA */

static void dibujarInformacionObjetivo(
    const ControlCombateGrafico *control,
    const IAGrafica *iaGrafica
)
{
    if (
        iaGrafica != NULL &&
        panelIAGraficaVisible(control)
    )
    {
        dibujarPanelIAGrafica(
            iaGrafica,
            control
        );

        return;
    }

    if (resultadoGraficoVisible(control))
    {
        dibujarPanelResultadoGrafico(control);

        return;
    }

    if (
        control->estado ==
        COMBATE_GRAFICO_ESPERANDO_DISPARO &&
        coordenadasValidas(
            control->filaObjetivo,
            control->columnaObjetivo
        )
    )
    {
        dibujarTextoCentrado(
            TextFormat(
                "%c%d",
                'A' + control->filaObjetivo,
                control->columnaObjetivo + 1
            ),
            640,
            325,
            34,
            UI_PRINCIPAL
        );

        return;
    }

    dibujarTextoCentrado(
        "--",
        640,
        325,
        30,
        UI_SECUNDARIO
    );
}

/* Dibujar las estadisticas del jugador visible */

static void dibujarEstadisticasCombate(
    const Jugador *jugador,
    const Tablero *tableroEnemigo
)
{
    int hundidos =
        contarBarcosHundidos(tableroEnemigo);

    float precision = 0.0f;

    if (jugador->disparos > 0)
    {
        precision =
            (float)jugador->aciertos /
            (float)jugador->disparos *
            100.0f;
    }

    dibujarEstadisticaCombate(
        "DISPAROS",
        TextFormat("%d", jugador->disparos),
        400
    );

    dibujarEstadisticaCombate(
        "ACIERTOS",
        TextFormat("%d", jugador->aciertos),
        426
    );

    dibujarEstadisticaCombate(
        "FALLOS",
        TextFormat("%d", jugador->fallos),
        452
    );

    dibujarEstadisticaCombate(
        "HUNDIDOS",
        TextFormat("%d/%d", hundidos, NUM_BARCOS),
        478
    );

    dibujarEstadisticaCombate(
        "PRECISION",
        TextFormat("%.1f%%", precision),
        504
    );
}

/* Dibujar los botones de combate */

static AccionCombateGrafico dibujarBotonesCombate(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    Rectangle botonContinuar =
    {
        548,
        540,
        184,
        42
    };

    Rectangle botonAbandonar =
    {
        548,
        592,
        184,
        42
    };

    int mostrarResultado =
        control->estado ==
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    const char *textoContinuar;

    if (mostrarResultado)
    {
        textoContinuar = "CONTINUAR";
    }
    else if (
        control->estado ==
        COMBATE_GRAFICO_TURNO_IA
    )
    {
        textoContinuar = "ESPERANDO";
    }
    else
    {
        textoContinuar = "APUNTAR";
    }

    int continuarPulsado =
        dibujarBoton(
            botonContinuar,
            textoContinuar,
            mostrarResultado
        );

    int abandonarPulsado =
        dibujarBoton(
            botonAbandonar,
            "ABANDONAR",
            !partida->finalizada
        );

    if (abandonarPulsado)
    {
        return ACCION_COMBATE_ABANDONAR;
    }

    if (continuarPulsado)
    {
        return ACCION_COMBATE_CONTINUAR;
    }

    return ACCION_COMBATE_NINGUNA;
}

/* Dibujar el panel central */

static AccionCombateGrafico dibujarPanelCombate(
    const ControlCombateGrafico *control,
    const Partida *partida,
    const Jugador *jugador,
    const Tablero *tableroEnemigo,
    const IAGrafica *iaGrafica
)
{
    Rectangle panel =
    {
        534,
        215,
        212,
        432
    };

    dibujarPanel(panel);

    dibujarTextoCentrado(
        "CONTROL TACTICO",
        640,
        230,
        16,
        UI_SECUNDARIO
    );

    dibujarTextoCentrado(
        TextFormat("JUGADOR %d", jugador->id),
        640,
        252,
        24,
        UI_PRINCIPAL
    );

    dibujarSeparador(
        548,
        282,
        184
    );

    dibujarEstadoCombate(control);

    dibujarInformacionObjetivo(
        control,
        iaGrafica
    );

    dibujarSeparador(
        548,
        382,
        184
    );

    dibujarEstadisticasCombate(
        jugador,
        tableroEnemigo
    );

    return dibujarBotonesCombate(
        control,
        partida
    );
}

/* Comprobar si pueden mostrarse los tableros */

static int perspectivaCombateValida(
    const ControlCombateGrafico *control
)
{
    if (
        control->jugadorVisible < 0 ||
        control->jugadorVisible >= NUM_JUGADORES
    )
    {
        return 0;
    }

    switch (control->estado)
    {
        case COMBATE_GRAFICO_ESPERANDO_DISPARO:
        case COMBATE_GRAFICO_MOSTRANDO_RESULTADO:
        case COMBATE_GRAFICO_TURNO_IA:

            return 1;

        default:

            return 0;
    }
}

/* Dibujar una pantalla sin informacion privada */

static void dibujarCombateBloqueado(
    EstadoCombateGrafico estado
)
{
    const char *mensaje;

    switch (estado)
    {
        case COMBATE_GRAFICO_PRIVACIDAD:

            mensaje = "PERSPECTIVA PROTEGIDA";

            break;

        case COMBATE_GRAFICO_FINALIZADO:

            mensaje = "COMBATE FINALIZADO";

            break;

        case COMBATE_GRAFICO_CANCELADO:

            mensaje = "COMBATE CANCELADO";

            break;

        default:

            mensaje = "COMBATE NO DISPONIBLE";

            break;
    }

    dibujarTextoCentrado(
        mensaje,
        640,
        320,
        32,
        UI_PRINCIPAL
    );
}

/* Gestionar la pantalla de privacidad PvP */

static AccionCombateGrafico dibujarPrivacidadCombate(
    ControlCombateGrafico *control,
    const Partida *partida
)
{
    limpiarObjetivoCombateGrafico(control);

    if (
        partida->modo != MODO_PVP ||
        partida->finalizada ||
        partida->turnoActual < 0 ||
        partida->turnoActual >= NUM_JUGADORES
    )
    {
        ClearBackground(UI_FONDO);

        dibujarEncabezado(
            "OPERACIONES NAVALES"
        );

        dibujarCombateBloqueado(
            COMBATE_GRAFICO_PRIVACIDAD
        );

        dibujarPiePantalla();

        return ACCION_COMBATE_NINGUNA;
    }

    int jugador =
        partida->jugadores[
            partida->turnoActual
        ].id;

    AccionPrivacidad accion =
        dibujarPrivacidadGrafica(
            jugador,
            "Es tu turno de combate."
        );

    switch (accion)
    {
        case PRIVACIDAD_CONFIRMAR:

            return ACCION_COMBATE_CONFIRMAR_PRIVACIDAD;

        case PRIVACIDAD_CANCELAR:

            return ACCION_COMBATE_ABANDONAR;

        case PRIVACIDAD_NINGUNA:
        default:

            return ACCION_COMBATE_NINGUNA;
    }
}

/* Dibujar el barrido animado del radar enemigo */

static void dibujarRadarEnemigoAnimado(
    const TableroGrafico *tablero,
    const ControlAnimaciones *animaciones
)
{
    if (
        tablero == NULL ||
        animaciones == NULL ||
        !radarGraficoActivo(&animaciones->radar)
    )
    {
        return;
    }

    float dimension =
        (float)TAM_TABLERO *
        (float)tablero->tamCasilla;

    if (dimension <= 0.0f)
    {
        return;
    }

    Vector2 centro =
    {
        (float)tablero->x + dimension / 2.0f,
        (float)tablero->y + dimension / 2.0f
    };

    float radio =
        dimension * 0.46f;

    float angulo =
        animaciones->radar.angulo;

    float anchoSegmento =
        ANGULO_ESTELA_RADAR /
        (float)NUM_SEGMENTOS_ESTELA_RADAR;

    /* Limitar el renderizado al tablero */

    BeginScissorMode(
        (int)tablero->x,
        (int)tablero->y,
        (int)dimension,
        (int)dimension
    );

    /* Dibujar los circulos concentricos */

    for (
        int i = 1;
        i <= NUM_CIRCULOS_RADAR;
        i++
    )
    {
        float radioCirculo =
            radio *
            (float)i /
            (float)NUM_CIRCULOS_RADAR;

        DrawCircleLinesV(
            centro,
            radioCirculo,
            Fade(UI_PRINCIPAL, 0.18f)
        );
    }

    /* Dibujar la estela transparente */

    for (
        int i = 0;
        i < NUM_SEGMENTOS_ESTELA_RADAR;
        i++
    )
    {
        float progreso =
            (float)i /
            (float)NUM_SEGMENTOS_ESTELA_RADAR;

        float anguloFinal =
            angulo -
            (float)i * anchoSegmento;

        float anguloInicial =
            anguloFinal - anchoSegmento;

        Vector2 puntoInicial =
            calcularPuntoRadarGrafico(
                centro,
                radio,
                anguloInicial
            );

        Vector2 puntoFinal =
            calcularPuntoRadarGrafico(
                centro,
                radio,
                anguloFinal
            );

        float opacidad =
            calcularOpacidadEstelaRadar(
                progreso
            );

        DrawTriangle(
            centro,
            puntoFinal,
            puntoInicial,
            Fade(
                UI_PRINCIPAL,
                opacidad * 0.20f
            )
        );
    }

    /* Dibujar la linea de barrido */

    Vector2 extremo =
        calcularPuntoRadarGrafico(
            centro,
            radio,
            angulo
        );

    DrawLineEx(
        centro,
        extremo,
        5.0f,
        Fade(UI_PRINCIPAL, 0.08f)
    );

    DrawLineEx(
        centro,
        extremo,
        2.0f,
        Fade(UI_PRINCIPAL, 0.65f)
    );

    DrawCircleV(
        centro,
        3.0f,
        Fade(UI_PRINCIPAL, 0.65f)
    );

    EndScissorMode();
}

/* Dibujar la pantalla de combate con animaciones */

AccionCombateGrafico dibujarCombateGraficoAnimado(
    CombateGrafico *combate,
    const Partida *partida,
    const IAGrafica *iaGrafica,
    const ControlAnimaciones *animaciones
)
{
    if (
        combate == NULL ||
        partida == NULL
    )
    {
        return ACCION_COMBATE_NINGUNA;
    }

    ControlCombateGrafico *control =
        &combate->control;

    if (
        control->estado ==
        COMBATE_GRAFICO_PRIVACIDAD
    )
    {
        return dibujarPrivacidadCombate(
            control,
            partida
        );
    }

    ClearBackground(UI_FONDO);

    dibujarEncabezado(
        "OPERACIONES NAVALES"
    );

    if (!perspectivaCombateValida(control))
    {
        limpiarObjetivoCombateGrafico(control);

        dibujarCombateBloqueado(
            control->estado
        );

        dibujarPiePantalla();

        return ACCION_COMBATE_NINGUNA;
    }

    int indicePropio =
        control->jugadorVisible;

    int indiceEnemigo =
        1 - indicePropio;

    const Jugador *jugador =
        &partida->jugadores[indicePropio];

    const Tablero *tableroPropio =
        &jugador->tablero;

    const Tablero *tableroEnemigo =
        &partida->jugadores[indiceEnemigo].tablero;

    AccionObjetivoGrafico accionObjetivo =
        detectarAccionObjetivoGrafico(
            control,
            partida,
            &combate->tableroEnemigo
        );

    /* Dibujar la flota propia */

    dibujarTableroGrafico(
        &combate->tableroPropio,
        "FLOTA PROPIA"
    );

    dibujarFlotaGrafica(
        &combate->tableroPropio,
        tableroPropio
    );

    dibujarDisparosGraficos(
        &combate->tableroPropio,
        tableroPropio
    );

    /* Dibujar el tablero enemigo */

    dibujarTableroGrafico(
        &combate->tableroEnemigo,
        "RADAR ENEMIGO"
    );

    /* Dibujar el radar antes de los disparos */

    dibujarRadarEnemigoAnimado(
        &combate->tableroEnemigo,
        animaciones
    );

    dibujarDisparosGraficos(
        &combate->tableroEnemigo,
        tableroEnemigo
    );

    dibujarObjetivoGrafico(
        control,
        partida,
        &combate->tableroEnemigo
    );

    /* Destacar el ultimo disparo */

    dibujarUltimoDisparoGrafico(
        control,
        &combate->tableroPropio,
        &combate->tableroEnemigo
    );

    /* Dibujar el panel de informacion */

    AccionCombateGrafico accionPanel =
        dibujarPanelCombate(
            control,
            partida,
            jugador,
            tableroEnemigo,
            iaGrafica
        );

    /* Mostrar la victoria o derrota si corresponde */

    dibujarPanelVictoriaGrafica(
        control,
        partida
    );

    dibujarPiePantalla();

    if (accionPanel != ACCION_COMBATE_NINGUNA)
    {
        return accionPanel;
    }

    if (
        accionObjetivo ==
        ACCION_OBJETIVO_DISPARAR
    )
    {
        return ACCION_COMBATE_DISPARAR;
    }

    return ACCION_COMBATE_NINGUNA;
}

/* Mantener la compatibilidad con el renderizado anterior */

AccionCombateGrafico dibujarCombateGrafico(
    CombateGrafico *combate,
    const Partida *partida,
    const IAGrafica *iaGrafica
)
{
    return dibujarCombateGraficoAnimado(
        combate,
        partida,
        iaGrafica,
        NULL
    );
}
