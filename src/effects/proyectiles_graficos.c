
#include <stddef.h>

#include "effects/proyectiles_graficos.h"

/* Validar un indice de jugador */

static int jugadorProyectilValido(
    int jugador
)
{
    return jugador >= 0 &&
           jugador < NUM_JUGADORES;
}

/* Obtener el centro de un tablero */

int obtenerCentroTableroProyectil(
    const TableroGrafico *tablero,
    Vector2 *centro
)
{
    if (centro == NULL)
    {
        return 0;
    }

    *centro = (Vector2){0};

    if (tablero == NULL ||
        tablero->tamCasilla <= 0)
    {
        return 0;
    }

    float dimension =
        (float)TAM_TABLERO *
        (float)tablero->tamCasilla;

    centro->x =
        (float)tablero->x +
        dimension / 2.0f;

    centro->y =
        (float)tablero->y +
        dimension / 2.0f;

    return 1;
}

/* Obtener el centro de una casilla */

int obtenerCentroCasillaProyectil(
    const TableroGrafico *tablero,
    int fila,
    int columna,
    Vector2 *centro
)
{
    if (centro == NULL)
    {
        return 0;
    }

    *centro = (Vector2){0};

    if (tablero == NULL ||
        tablero->tamCasilla <= 0 ||
        !coordenadasValidas(fila, columna))
    {
        return 0;
    }

    Rectangle casilla =
        obtenerRectanguloCasilla(
            tablero,
            fila,
            columna
        );

    centro->x =
        casilla.x +
        casilla.width / 2.0f;

    centro->y =
        casilla.y +
        casilla.height / 2.0f;

    return 1;
}

/* Convertir un resultado logico en visual */

ResultadoAnimacionDisparo convertirResultadoProyectil(
    ResultadoDisparo resultado
)
{
    switch (resultado)
    {
        case RESULTADO_AGUA:

            return ANIMACION_RESULTADO_AGUA;

        case RESULTADO_IMPACTO:

            return ANIMACION_RESULTADO_IMPACTO;

        case RESULTADO_HUNDIMIENTO:

            return ANIMACION_RESULTADO_HUNDIMIENTO;

        case DISPARO_INVALIDO:
        default:

            return ANIMACION_RESULTADO_NINGUNO;
    }
}

/* Validar el evento contra el estado actual */

static int eventoProyectilValido(
    const EventoCombateAnimado *evento,
    const CombateGrafico *combate,
    const Partida *partida
)
{
    if (evento == NULL ||
        combate == NULL ||
        partida == NULL)
    {
        return 0;
    }

    if (!jugadorProyectilValido(evento->atacante) ||
        !jugadorProyectilValido(evento->defensor) ||
        !jugadorProyectilValido(evento->jugadorVisible))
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

    const ControlCombateGrafico *control =
        &combate->control;

    if (control->estado !=
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO)
    {
        return 0;
    }

    if (!control->hayResultado)
    {
        return 0;
    }

    if (evento->jugadorVisible !=
        control->jugadorVisible)
    {
        return 0;
    }

    if (evento->atacante !=
        control->ultimoAtacante)
    {
        return 0;
    }

    if (evento->fila != control->ultimaFila ||
        evento->columna != control->ultimaColumna ||
        evento->resultado != control->ultimoResultado)
    {
        return 0;
    }

    if (evento->identificador <= 0 ||
        evento->identificador !=
        obtenerTotalDisparosAnimacion(partida))
    {
        return 0;
    }

    if (partida->modo == MODO_PVP)
    {
        if (evento->jugadorVisible !=
            evento->atacante)
        {
            return 0;
        }
    }
    else if (partida->modo == MODO_PVE)
    {
        if (evento->jugadorVisible != 0)
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }

    const Tablero *tablero =
        &partida->jugadores[
            evento->defensor
        ].tablero;

    const Casilla *casilla =
        &tablero->casillas[
            evento->fila
        ][
            evento->columna
        ];

    if (!casilla->disparada)
    {
        return 0;
    }

    if (evento->resultado == RESULTADO_AGUA)
    {
        return casilla->idBarco == SIN_BARCO;
    }

    if (evento->resultado == RESULTADO_IMPACTO ||
        evento->resultado == RESULTADO_HUNDIMIENTO)
    {
        return casilla->idBarco != SIN_BARCO;
    }

    return 0;
}

/* Preparar la zona visual de un hundimiento */

static int prepararHundimientoProyectil(
    const EventoCombateAnimado *evento,
    const Partida *partida,
    const TableroGrafico *tableroDestino,
    ZonaHundimientoGrafico *zona
)
{
    if (evento == NULL ||
        partida == NULL ||
        tableroDestino == NULL ||
        zona == NULL)
    {
        return 0;
    }

    const Tablero *tablero =
        &partida->jugadores[
            evento->defensor
        ].tablero;

    InformacionHundimiento informacion;

    if (!obtenerInformacionHundimiento(
            tablero,
            evento->fila,
            evento->columna,
            &informacion
        ))
    {
        return 0;
    }

    if (informacion.longitud < 2 ||
        informacion.longitud >
        MAX_CASILLAS_HUNDIMIENTO)
    {
        return 0;
    }

    if (informacion.orientacion != HORIZONTAL &&
        informacion.orientacion != VERTICAL)
    {
        return 0;
    }

    int vertical =
        informacion.orientacion == VERTICAL;

    int ultimaFila =
        informacion.fila +
        (vertical ? informacion.longitud - 1 : 0);

    int ultimaColumna =
        informacion.columna +
        (vertical ? 0 : informacion.longitud - 1);

    if (!coordenadasValidas(
            ultimaFila,
            ultimaColumna
        ))
    {
        return 0;
    }

    Vector2 centroInicial;

    if (!obtenerCentroCasillaProyectil(
            tableroDestino,
            informacion.fila,
            informacion.columna,
            &centroInicial
        ))
    {
        return 0;
    }

    return prepararZonaHundimientoGrafico(
        zona,
        centroInicial,
        (float)tableroDestino->tamCasilla,
        informacion.longitud,
        vertical
    );
}

/* Preparar la informacion visual del proyectil */

int prepararProyectilGrafico(
    const EventoCombateAnimado *evento,
    const CombateGrafico *combate,
    const Partida *partida,
    ProyectilGrafico *proyectil
)
{
    if (proyectil == NULL)
    {
        return 0;
    }

    *proyectil = (ProyectilGrafico){0};

    if (!eventoProyectilValido(
            evento,
            combate,
            partida
        ))
    {
        return 0;
    }

    int disparoPropio =
        evento->atacante ==
        evento->jugadorVisible;

    const TableroGrafico *tableroOrigen =
        disparoPropio
            ? &combate->tableroPropio
            : &combate->tableroEnemigo;

    const TableroGrafico *tableroDestino =
        disparoPropio
            ? &combate->tableroEnemigo
            : &combate->tableroPropio;

    ProyectilGrafico preparado = {0};

    if (!obtenerCentroTableroProyectil(
            tableroOrigen,
            &preparado.origen
        ))
    {
        return 0;
    }

    if (!obtenerCentroCasillaProyectil(
            tableroDestino,
            evento->fila,
            evento->columna,
            &preparado.destino
        ))
    {
        return 0;
    }

    preparado.color =
        disparoPropio
            ? COLOR_DISPARO_HUMANO
            : COLOR_DISPARO_ENEMIGO;

    preparado.resultado =
        convertirResultadoProyectil(
            evento->resultado
        );

    if (preparado.resultado ==
        ANIMACION_RESULTADO_NINGUNO)
    {
        return 0;
    }

    if (preparado.resultado ==
        ANIMACION_RESULTADO_HUNDIMIENTO)
    {
        if (!prepararHundimientoProyectil(
                evento,
                partida,
                tableroDestino,
                &preparado.zonaHundimiento
            ))
        {
            return 0;
        }
    }

    *proyectil = preparado;

    return 1;
}

/* Reproducir la animacion del disparo */

int reproducirProyectilGrafico(
    ControlAnimaciones *control,
    const ProyectilGrafico *proyectil
)
{
    if (control == NULL ||
        proyectil == NULL)
    {
        return 0;
    }

    const ZonaHundimientoGrafico *zona =
        NULL;

    if (proyectil->resultado ==
        ANIMACION_RESULTADO_HUNDIMIENTO)
    {
        zona =
            &proyectil->zonaHundimiento;
    }

    return iniciarDisparoAnimado(
        control,
        proyectil->origen,
        proyectil->destino,
        proyectil->color,
        proyectil->resultado,
        zona
    );
}

/* Detectar y reproducir un nuevo disparo */

int procesarEventoProyectilGrafico(
    DetectorEventosAnimacion *detector,
    ControlAnimaciones *control,
    const CombateGrafico *combate,
    const Partida *partida
)
{
    if (detector == NULL ||
        control == NULL ||
        combate == NULL ||
        partida == NULL)
    {
        return 0;
    }

    EventoCombateAnimado evento;

    if (!detectarEventoCombateAnimado(
            detector,
            &combate->control,
            partida,
            &evento
        ))
    {
        return 0;
    }

    ProyectilGrafico proyectil;

    if (!prepararProyectilGrafico(
            &evento,
            combate,
            partida,
            &proyectil
        ))
    {
        return 0;
    }

    /*
     * Validar la confirmacion sobre una copia.
     * El detector real solo se modifica cuando
     * la animacion se ha iniciado correctamente.
     */

    DetectorEventosAnimacion detectorTemporal =
        *detector;

    if (!confirmarEventoCombateAnimado(
            &detectorTemporal,
            &evento
        ))
    {
        return 0;
    }

    if (!reproducirProyectilGrafico(
            control,
            &proyectil
        ))
    {
        return 0;
    }

    *detector = detectorTemporal;

    return 1;
}
