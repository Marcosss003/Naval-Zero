#include <stddef.h>

#include "graphics/control_combate_grafico.h"

/* Comprobar un indice de jugador */

static int jugadorValido(int jugador)
{
    return jugador >= 0 &&
           jugador < NUM_JUGADORES;
}

/* Limpiar las coordenadas seleccionadas */

void limpiarObjetivoCombateGrafico(
    ControlCombateGrafico *control
)
{
    if (control == NULL)
    {
        return;
    }

    control->filaObjetivo = -1;
    control->columnaObjetivo = -1;
}

/* Limpiar la informacion del ultimo disparo */

static void limpiarResultadoCombateGrafico(
    ControlCombateGrafico *control
)
{
    control->ultimaFila = -1;
    control->ultimaColumna = -1;

    control->ultimoAtacante = -1;

    control->ultimoResultado = DISPARO_INVALIDO;

    control->hayResultado = 0;
}

/* Registrar el resultado de un disparo */

static void registrarResultadoCombateGrafico(
    ControlCombateGrafico *control,
    int atacante,
    int fila,
    int columna,
    ResultadoDisparo resultado,
    int jugadorVisible
)
{
    control->ultimaFila = fila;
    control->ultimaColumna = columna;

    control->ultimoAtacante = atacante;

    control->ultimoResultado = resultado;

    control->hayResultado = 1;

    control->jugadorVisible = jugadorVisible;

    control->estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;
}

/* Inicializar el controlador */

void inicializarControlCombateGrafico(
    ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (control == NULL)
    {
        return;
    }

    control->estado = COMBATE_GRAFICO_CANCELADO;

    control->jugadorVisible = -1;

    limpiarObjetivoCombateGrafico(control);

    limpiarResultadoCombateGrafico(control);

    if (partida == NULL ||
        !jugadorValido(partida->turnoActual))
    {
        return;
    }

    if (partida->modo != MODO_PVP &&
        partida->modo != MODO_PVE)
    {
        return;
    }

    if (partida->finalizada)
    {
        control->estado =
            COMBATE_GRAFICO_FINALIZADO;

        return;
    }

    /* Privacidad antes del primer turno PvP */

    if (partida->modo == MODO_PVP)
    {
        control->estado =
            COMBATE_GRAFICO_PRIVACIDAD;

        return;
    }

    /* Mantener la perspectiva humana en PvE */

    control->jugadorVisible = 0;

    if (
        partida->jugadores[
            partida->turnoActual
        ].tipo == JUGADOR_IA
    )
    {
        control->estado =
            COMBATE_GRAFICO_TURNO_IA;
    }
    else
    {
        control->estado =
            COMBATE_GRAFICO_ESPERANDO_DISPARO;
    }
}

/* Comprobar si el jugador puede disparar */

int puedeDispararCombateGrafico(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (control == NULL ||
        partida == NULL)
    {
        return 0;
    }

    if (control->estado !=
        COMBATE_GRAFICO_ESPERANDO_DISPARO)
    {
        return 0;
    }

    if (partida->finalizada)
    {
        return 0;
    }

    if (!jugadorValido(partida->turnoActual) ||
        !jugadorValido(control->jugadorVisible))
    {
        return 0;
    }

    if (partida->turnoActual !=
        control->jugadorVisible)
    {
        return 0;
    }

    if (
        partida->jugadores[
            partida->turnoActual
        ].tipo != JUGADOR_HUMANO
    )
    {
        return 0;
    }

    return 1;
}

/* Comprobar si la inteligencia artificial puede disparar */

int puedeDispararIACombateGrafico(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (control == NULL ||
        partida == NULL)
    {
        return 0;
    }

    if (control->estado !=
        COMBATE_GRAFICO_TURNO_IA)
    {
        return 0;
    }

    if (partida->modo != MODO_PVE ||
        partida->finalizada)
    {
        return 0;
    }

    if (partida->turnoActual != 1)
    {
        return 0;
    }

    if (control->jugadorVisible != 0)
    {
        return 0;
    }

    if (partida->jugadores[0].tipo != JUGADOR_HUMANO ||
        partida->jugadores[1].tipo != JUGADOR_IA)
    {
        return 0;
    }

    return 1;
}

/* Seleccionar una casilla enemiga */

int seleccionarObjetivoCombateGrafico(
    ControlCombateGrafico *control,
    const Partida *partida,
    int fila,
    int columna
)
{
    if (control == NULL)
    {
        return 0;
    }

    limpiarObjetivoCombateGrafico(control);

    if (!puedeDispararCombateGrafico(
        control,
        partida
    ))
    {
        return 0;
    }

    if (!coordenadasValidas(fila, columna))
    {
        return 0;
    }

    int defensor =
        1 - partida->turnoActual;

    const Tablero *tableroEnemigo =
        &partida->jugadores[defensor].tablero;

    if (!disparoValido(
        tableroEnemigo,
        fila,
        columna
    ))
    {
        return 0;
    }

    control->filaObjetivo = fila;
    control->columnaObjetivo = columna;

    return 1;
}

/* Ejecutar un disparo humano */

ResultadoDisparo ejecutarDisparoCombateGrafico(
    ControlCombateGrafico *control,
    Partida *partida
)
{
    if (!puedeDispararCombateGrafico(
        control,
        partida
    ))
    {
        return DISPARO_INVALIDO;
    }

    int fila =
        control->filaObjetivo;

    int columna =
        control->columnaObjetivo;

    if (!seleccionarObjetivoCombateGrafico(
        control,
        partida,
        fila,
        columna
    ))
    {
        return DISPARO_INVALIDO;
    }

    /* Guardar el atacante antes del cambio de turno */

    int atacante =
        partida->turnoActual;

    ResultadoDisparo resultado =
        procesarDisparo(
            partida,
            fila,
            columna
        );

    limpiarObjetivoCombateGrafico(control);

    if (resultado == DISPARO_INVALIDO)
    {
        return DISPARO_INVALIDO;
    }

    /* Registrar el resultado conservando la perspectiva */

    registrarResultadoCombateGrafico(
        control,
        atacante,
        fila,
        columna,
        resultado,
        atacante
    );

    return resultado;
}

/* Ejecutar un disparo de la inteligencia artificial */

ResultadoDisparo ejecutarDisparoIACombateGrafico(
    ControlCombateGrafico *control,
    Partida *partida
)
{
    if (!puedeDispararIACombateGrafico(
        control,
        partida
    ))
    {
        return DISPARO_INVALIDO;
    }

    CoordenadaIA objetivo = {-1, -1};

    int atacante =
        partida->turnoActual;

    ResultadoDisparo resultado =
        ejecutarTurnoIA(
            partida,
            &objetivo
        );

    limpiarObjetivoCombateGrafico(control);

    if (resultado == DISPARO_INVALIDO)
    {
        return DISPARO_INVALIDO;
    }

    /* Registrar el ataque desde la perspectiva humana */

    registrarResultadoCombateGrafico(
        control,
        atacante,
        objetivo.fila,
        objetivo.columna,
        resultado,
        0
    );

    return resultado;
}

/* Confirmar el cambio privado de jugador */

int confirmarPrivacidadCombateGrafico(
    ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (control == NULL ||
        partida == NULL)
    {
        return 0;
    }

    if (control->estado !=
        COMBATE_GRAFICO_PRIVACIDAD)
    {
        return 0;
    }

    if (partida->modo != MODO_PVP ||
        partida->finalizada ||
        !jugadorValido(partida->turnoActual))
    {
        return 0;
    }

    if (
        partida->jugadores[
            partida->turnoActual
        ].tipo != JUGADOR_HUMANO
    )
    {
        return 0;
    }

    control->jugadorVisible =
        partida->turnoActual;

    limpiarObjetivoCombateGrafico(control);

    limpiarResultadoCombateGrafico(control);

    control->estado =
        COMBATE_GRAFICO_ESPERANDO_DISPARO;

    return 1;
}

/* Continuar despues de mostrar un resultado */

int continuarCombateGrafico(
    ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (control == NULL ||
        partida == NULL)
    {
        return 0;
    }

    if (control->estado !=
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO ||
        !control->hayResultado)
    {
        return 0;
    }

    if (!jugadorValido(partida->turnoActual))
    {
        return 0;
    }

    limpiarObjetivoCombateGrafico(control);

    /* Comprobar si existe un ganador */

    if (partida->finalizada)
    {
        control->estado =
            COMBATE_GRAFICO_FINALIZADO;

        return 1;
    }

    /* Ocultar ambas flotas durante el cambio PvP */

    if (partida->modo == MODO_PVP)
    {
        control->jugadorVisible = -1;

        limpiarResultadoCombateGrafico(control);

        control->estado =
            COMBATE_GRAFICO_PRIVACIDAD;

        return 1;
    }

    /* Mantener la perspectiva humana en PvE */

    if (partida->modo == MODO_PVE)
    {
        control->jugadorVisible = 0;

        if (
            partida->jugadores[
                partida->turnoActual
            ].tipo == JUGADOR_IA
        )
        {
            control->estado =
                COMBATE_GRAFICO_TURNO_IA;
        }
        else
        {
            control->estado =
                COMBATE_GRAFICO_ESPERANDO_DISPARO;
        }

        return 1;
    }

    return 0;
}

/* Cancelar el combate grafico */

void cancelarCombateGrafico(
    ControlCombateGrafico *control
)
{
    if (control == NULL)
    {
        return;
    }

    if (control->estado ==
        COMBATE_GRAFICO_FINALIZADO)
    {
        return;
    }

    control->estado =
        COMBATE_GRAFICO_CANCELADO;

    control->jugadorVisible = -1;

    limpiarObjetivoCombateGrafico(control);

    limpiarResultadoCombateGrafico(control);
}