
#include <stddef.h>
#include <limits.h>

#include "effects/eventos_animacion.h"

/* Validar un indice de jugador */

static int jugadorEventoValido(
    int jugador
)
{
    return jugador >= 0 &&
           jugador < NUM_JUGADORES;
}

/* Validar el resultado de un disparo */

static int resultadoEventoValido(
    ResultadoDisparo resultado
)
{
    return resultado == RESULTADO_AGUA ||
           resultado == RESULTADO_IMPACTO ||
           resultado == RESULTADO_HUNDIMIENTO;
}

/* Limpiar la informacion de un evento */

static void limpiarEventoCombateAnimado(
    EventoCombateAnimado *evento
)
{
    if (evento == NULL)
    {
        return;
    }

    *evento = (EventoCombateAnimado){0};

    evento->atacante = -1;

    evento->defensor = -1;

    evento->jugadorVisible = -1;

    evento->fila = -1;

    evento->columna = -1;

    evento->resultado = DISPARO_INVALIDO;
}

/* Inicializar el detector */

void inicializarDetectorEventosAnimacion(
    DetectorEventosAnimacion *detector
)
{
    if (detector == NULL)
    {
        return;
    }

    detector->ultimoDisparoProcesado = 0;
}

/* Reiniciar el detector */

void reiniciarDetectorEventosAnimacion(
    DetectorEventosAnimacion *detector
)
{
    inicializarDetectorEventosAnimacion(
        detector
    );
}

/* Obtener el total de disparos realizados */

int obtenerTotalDisparosAnimacion(
    const Partida *partida
)
{
    if (partida == NULL)
    {
        return -1;
    }

    int total = 0;

    for (int i = 0; i < NUM_JUGADORES; i++)
    {
        int disparos =
            partida->jugadores[i].disparos;

        if (disparos < 0 ||
            disparos > TAM_TABLERO * TAM_TABLERO)
        {
            return -1;
        }

        if (total > INT_MAX - disparos)
        {
            return -1;
        }

        total += disparos;
    }

    return total;
}

/* Sincronizar con los disparos existentes */

int sincronizarDetectorEventosAnimacion(
    DetectorEventosAnimacion *detector,
    const Partida *partida
)
{
    if (detector == NULL)
    {
        return 0;
    }

    int total =
        obtenerTotalDisparosAnimacion(
            partida
        );

    if (total < 0)
    {
        return 0;
    }

    detector->ultimoDisparoProcesado = total;

    return 1;
}

/* Validar la perspectiva del combate */

static int perspectivaEventoValida(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (!jugadorEventoValido(
            control->jugadorVisible
        ))
    {
        return 0;
    }

    if (partida->modo == MODO_PVP)
    {
        return control->jugadorVisible ==
               control->ultimoAtacante;
    }

    if (partida->modo == MODO_PVE)
    {
        return control->jugadorVisible == 0;
    }

    return 0;
}

/* Validar la informacion del ultimo disparo */

static int informacionEventoValida(
    const ControlCombateGrafico *control,
    const Partida *partida
)
{
    if (control->estado !=
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO)
    {
        return 0;
    }

    if (!control->hayResultado)
    {
        return 0;
    }

    if (!jugadorEventoValido(
            control->ultimoAtacante
        ))
    {
        return 0;
    }

    if (!coordenadasValidas(
            control->ultimaFila,
            control->ultimaColumna
        ))
    {
        return 0;
    }

    if (!resultadoEventoValido(
            control->ultimoResultado
        ))
    {
        return 0;
    }

    if (!perspectivaEventoValida(
            control,
            partida
        ))
    {
        return 0;
    }

    int defensor =
        1 - control->ultimoAtacante;

    const Tablero *tablero =
        &partida->jugadores[defensor].tablero;

    const Casilla *casilla =
        &tablero->casillas[
            control->ultimaFila
        ][
            control->ultimaColumna
        ];

    /* La casilla debe haber recibido un disparo */

    if (!casilla->disparada)
    {
        return 0;
    }

    /* Comprobar la coherencia del resultado */

    if (control->ultimoResultado == RESULTADO_AGUA)
    {
        return casilla->idBarco == SIN_BARCO;
    }

    if (casilla->idBarco == SIN_BARCO)
    {
        return 0;
    }

    if (control->ultimoResultado ==
        RESULTADO_HUNDIMIENTO)
    {
        InformacionHundimiento informacion;

        return obtenerInformacionHundimiento(
            tablero,
            control->ultimaFila,
            control->ultimaColumna,
            &informacion
        );
    }

    return 1;
}

/* Detectar un nuevo disparo */

int detectarEventoCombateAnimado(
    const DetectorEventosAnimacion *detector,
    const ControlCombateGrafico *control,
    const Partida *partida,
    EventoCombateAnimado *evento
)
{
    if (evento == NULL)
    {
        return 0;
    }

    limpiarEventoCombateAnimado(evento);

    if (detector == NULL ||
        control == NULL ||
        partida == NULL)
    {
        return 0;
    }

    if (!informacionEventoValida(
            control,
            partida
        ))
    {
        return 0;
    }

    int total =
        obtenerTotalDisparosAnimacion(
            partida
        );

    if (total <= 0 ||
        detector->ultimoDisparoProcesado < 0)
    {
        return 0;
    }

    /* No repetir eventos ya procesados */

    if (total <=
        detector->ultimoDisparoProcesado)
    {
        return 0;
    }

    /*
     * El detector debe recibir los disparos
     * consecutivamente.
     */

    if (total -
        detector->ultimoDisparoProcesado != 1)
    {
        return 0;
    }

    evento->identificador = total;

    evento->atacante =
        control->ultimoAtacante;

    evento->defensor =
        1 - evento->atacante;

    evento->jugadorVisible =
        control->jugadorVisible;

    evento->fila =
        control->ultimaFila;

    evento->columna =
        control->ultimaColumna;

    evento->resultado =
        control->ultimoResultado;

    return 1;
}

/* Confirmar el procesamiento del evento */

int confirmarEventoCombateAnimado(
    DetectorEventosAnimacion *detector,
    const EventoCombateAnimado *evento
)
{
    if (detector == NULL ||
        evento == NULL)
    {
        return 0;
    }

    if (detector->ultimoDisparoProcesado < 0 ||
        evento->identificador <=
        detector->ultimoDisparoProcesado)
    {
        return 0;
    }

    if (evento->identificador >
        NUM_JUGADORES * TAM_TABLERO * TAM_TABLERO)
    {
        return 0;
    }

    if (evento->identificador -
        detector->ultimoDisparoProcesado != 1)
    {
        return 0;
    }

    if (!jugadorEventoValido(evento->atacante) ||
        !jugadorEventoValido(evento->defensor) ||
        !jugadorEventoValido(evento->jugadorVisible))
    {
        return 0;
    }

    if (evento->defensor !=
        1 - evento->atacante)
    {
        return 0;
    }

    if (!coordenadasValidas(
            evento->fila,
            evento->columna
        ))
    {
        return 0;
    }

    if (!resultadoEventoValido(
            evento->resultado
        ))
    {
        return 0;
    }

    detector->ultimoDisparoProcesado =
        evento->identificador;

    return 1;
}
