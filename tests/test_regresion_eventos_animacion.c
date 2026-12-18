#include <stdio.h>
#include <stddef.h>

#include "effects/eventos_animacion.h"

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

/* Preparar una partida de prueba */

static void prepararPartidaPrueba(
    Partida *partida,
    ControlCombateGrafico *control,
    DetectorEventosAnimacion *detector
)
{
    *partida = (Partida){0};

    *control = (ControlCombateGrafico){0};

    partida->modo = MODO_PVP;

    for (int i = 0; i < NUM_JUGADORES; i++)
    {
        inicializarTablero(
            &partida->jugadores[i].tablero
        );

        inicializarFlota(
            &partida->jugadores[i].tablero
        );

        partida->jugadores[i].id = i;

        partida->jugadores[i].tipo =
            JUGADOR_HUMANO;
    }

    control->estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    control->jugadorVisible = 0;

    control->ultimoAtacante = 0;

    control->hayResultado = 0;

    control->ultimaFila = -1;

    control->ultimaColumna = -1;

    control->ultimoResultado = DISPARO_INVALIDO;

    inicializarDetectorEventosAnimacion(
        detector
    );
}

/* Registrar un disparo real en el tablero */

static ResultadoDisparo registrarDisparoPrueba(
    Partida *partida,
    ControlCombateGrafico *control,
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

    control->estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    control->hayResultado = 1;

    control->ultimoAtacante = atacante;

    control->ultimaFila = fila;

    control->ultimaColumna = columna;

    control->ultimoResultado = resultado;

    control->jugadorVisible =
        partida->modo == MODO_PVP ?
        atacante : 0;

    return resultado;
}

/* Comprobar que un evento esta limpio */

static int eventoLimpio(
    const EventoCombateAnimado *evento
)
{
    return evento->identificador == 0 &&
           evento->atacante == -1 &&
           evento->defensor == -1 &&
           evento->jugadorVisible == -1 &&
           evento->fila == -1 &&
           evento->columna == -1 &&
           evento->resultado == DISPARO_INVALIDO;
}

/* Grupo 1: inicializacion y reinicio */

static void probarInicializacion(void)
{
    printf("\n--- INICIALIZACION Y REINICIO ---\n");

    DetectorEventosAnimacion detector;

    inicializarDetectorEventosAnimacion(
        &detector
    );

    comprobar(
        detector.ultimoDisparoProcesado == 0,
        "Detector inicialmente vacio"
    );

    detector.ultimoDisparoProcesado = 25;

    reiniciarDetectorEventosAnimacion(
        &detector
    );

    comprobar(
        detector.ultimoDisparoProcesado == 0,
        "Detector reiniciado correctamente"
    );

    inicializarDetectorEventosAnimacion(NULL);

    reiniciarDetectorEventosAnimacion(NULL);

    comprobar(
        1,
        "Inicializacion y reinicio nulos seguros"
    );
}

/* Grupo 2: recuento de disparos */

static void probarTotalDisparos(void)
{
    printf("\n--- RECUENTO DE DISPAROS ---\n");

    Partida partida = {0};

    comprobar(
        obtenerTotalDisparosAnimacion(
            &partida
        ) == 0,
        "Partida sin disparos"
    );

    partida.jugadores[0].disparos = 10;

    comprobar(
        obtenerTotalDisparosAnimacion(
            &partida
        ) == 10,
        "Disparos del primer jugador"
    );

    partida.jugadores[1].disparos = 15;

    comprobar(
        obtenerTotalDisparosAnimacion(
            &partida
        ) == 25,
        "Suma de disparos de ambos jugadores"
    );

    partida.jugadores[0].disparos =
        TAM_TABLERO * TAM_TABLERO;

    partida.jugadores[1].disparos =
        TAM_TABLERO * TAM_TABLERO;

    comprobar(
        obtenerTotalDisparosAnimacion(
            &partida
        ) ==
        NUM_JUGADORES * TAM_TABLERO * TAM_TABLERO,
        "Limite maximo de disparos"
    );

    partida.jugadores[0].disparos = -1;

    comprobar(
        obtenerTotalDisparosAnimacion(
            &partida
        ) == -1,
        "Contador negativo rechazado"
    );

    partida.jugadores[0].disparos =
        TAM_TABLERO * TAM_TABLERO + 1;

    comprobar(
        obtenerTotalDisparosAnimacion(
            &partida
        ) == -1,
        "Contador superior al limite rechazado"
    );

    partida.jugadores[0].disparos = 0;

    partida.jugadores[1].disparos = -1;

    comprobar(
        obtenerTotalDisparosAnimacion(
            &partida
        ) == -1,
        "Contador negativo del segundo jugador"
    );

    partida.jugadores[1].disparos =
        TAM_TABLERO * TAM_TABLERO + 1;

    comprobar(
        obtenerTotalDisparosAnimacion(
            &partida
        ) == -1,
        "Limite del segundo jugador protegido"
    );

    comprobar(
        obtenerTotalDisparosAnimacion(NULL) == -1,
        "Partida nula rechazada"
    );
}

/* Grupo 3: sincronizacion */

static void probarSincronizacion(void)
{
    printf("\n--- SINCRONIZACION ---\n");

    Partida partida = {0};

    DetectorEventosAnimacion detector;

    inicializarDetectorEventosAnimacion(
        &detector
    );

    comprobar(
        sincronizarDetectorEventosAnimacion(
            &detector, &partida
        ) == 1,
        "Sincronizacion de partida nueva"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 0,
        "Sincronizacion inicial desde cero"
    );

    partida.jugadores[0].disparos = 12;

    partida.jugadores[1].disparos = 8;

    comprobar(
        sincronizarDetectorEventosAnimacion(
            &detector, &partida
        ) == 1,
        "Sincronizacion de partida existente"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 20,
        "Total existente almacenado"
    );

    partida.jugadores[0].disparos = -1;

    comprobar(
        sincronizarDetectorEventosAnimacion(
            &detector, &partida
        ) == 0,
        "Partida invalida rechazada"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 20,
        "Estado anterior conservado"
    );

    comprobar(
        sincronizarDetectorEventosAnimacion(
            NULL, &partida
        ) == 0,
        "Detector nulo rechazado"
    );

    comprobar(
        sincronizarDetectorEventosAnimacion(
            &detector, NULL
        ) == 0,
        "Partida nula rechazada"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 20,
        "Sin cambios tras sincronizacion invalida"
    );
}

/* Grupo 4: deteccion de agua */

static void probarEventoAgua(void)
{
    printf("\n--- EVENTO DE AGUA ---\n");

    Partida partida;
    ControlCombateGrafico control;
    DetectorEventosAnimacion detector;
    EventoCombateAnimado evento;

    prepararPartidaPrueba(
        &partida, &control, &detector
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 0,
        "Sin evento antes del primer disparo"
    );

    comprobar(
        eventoLimpio(&evento),
        "Evento inicialmente limpio"
    );

    comprobar(
        registrarDisparoPrueba(
            &partida, &control, 0, 3, 5
        ) == RESULTADO_AGUA,
        "Disparo real de agua"
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 1,
        "Evento de agua detectado"
    );

    comprobar(
        evento.identificador == 1,
        "Identificador del primer disparo"
    );

    comprobar(
        evento.atacante == 0,
        "Atacante correcto"
    );

    comprobar(
        evento.defensor == 1,
        "Defensor correcto"
    );

    comprobar(
        evento.jugadorVisible == 0,
        "Perspectiva correcta"
    );

    comprobar(
        evento.fila == 3,
        "Fila correcta"
    );

    comprobar(
        evento.columna == 5,
        "Columna correcta"
    );

    comprobar(
        evento.resultado == RESULTADO_AGUA,
        "Resultado de agua correcto"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 0,
        "Detectar no consume el evento"
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &evento
        ) == 1,
        "Evento confirmado correctamente"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 1,
        "Identificador confirmado almacenado"
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 0,
        "Evento confirmado no vuelve a detectarse"
    );

    comprobar(
        eventoLimpio(&evento),
        "Evento duplicado deja salida limpia"
    );
}

/* Grupo 5: impacto y hundimiento */

static void probarImpactoHundimiento(void)
{
    printf("\n--- IMPACTO Y HUNDIMIENTO ---\n");

    Partida partida;
    ControlCombateGrafico control;
    DetectorEventosAnimacion detector;
    EventoCombateAnimado evento;

    prepararPartidaPrueba(
        &partida, &control, &detector
    );

    Tablero *tablero =
        &partida.jugadores[1].tablero;

    int idBarco = 0;

    comprobar(
        colocarBarco(
            tablero,
            idBarco,
            2,
            2,
            HORIZONTAL
        ) == 1,
        "Barco colocado correctamente"
    );

    int longitud =
        tablero->barcos[idBarco].longitud;

    comprobar(
        longitud >= 2 && longitud <= 4,
        "Longitud valida del barco"
    );

    comprobar(
        registrarDisparoPrueba(
            &partida, &control, 0, 2, 2
        ) == RESULTADO_IMPACTO,
        "Primer impacto real"
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 1,
        "Evento de impacto detectado"
    );

    comprobar(
        evento.resultado == RESULTADO_IMPACTO,
        "Resultado de impacto correcto"
    );

    comprobar(
        evento.identificador == 1,
        "Identificador del primer impacto"
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &evento
        ) == 1,
        "Impacto confirmado"
    );

    int intermediosCorrectos = 1;

    for (int i = 1; i < longitud - 1; i++)
    {
        if (registrarDisparoPrueba(
                &partida,
                &control,
                0,
                2,
                2 + i
            ) != RESULTADO_IMPACTO)
        {
            intermediosCorrectos = 0;
        }

        if (!detectarEventoCombateAnimado(
                &detector,
                &control,
                &partida,
                &evento
            ))
        {
            intermediosCorrectos = 0;
        }

        if (evento.identificador != i + 1 ||
            evento.resultado != RESULTADO_IMPACTO)
        {
            intermediosCorrectos = 0;
        }

        if (!confirmarEventoCombateAnimado(
                &detector, &evento
            ))
        {
            intermediosCorrectos = 0;
        }
    }

    comprobar(
        intermediosCorrectos,
        "Impactos intermedios procesados en orden"
    );

    comprobar(
        registrarDisparoPrueba(
            &partida,
            &control,
            0,
            2,
            2 + longitud - 1
        ) == RESULTADO_HUNDIMIENTO,
        "Hundimiento real del barco"
    );

    comprobar(
        estaHundido(
            &tablero->barcos[idBarco]
        ),
        "Barco completamente hundido"
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 1,
        "Evento de hundimiento detectado"
    );

    comprobar(
        evento.resultado ==
        RESULTADO_HUNDIMIENTO,
        "Resultado de hundimiento correcto"
    );

    comprobar(
        evento.identificador == longitud,
        "Identificador final correcto"
    );

    comprobar(
        evento.fila == 2 &&
        evento.columna == 2 + longitud - 1,
        "Coordenadas del ultimo impacto"
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &evento
        ) == 1,
        "Hundimiento confirmado"
    );

    comprobar(
        detector.ultimoDisparoProcesado ==
        longitud,
        "Todos los disparos procesados"
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 0,
        "Hundimiento no reproducido dos veces"
    );
}

/* Grupo 6: perspectiva PvP */

static void probarPerspectivaPVP(void)
{
    printf("\n--- PERSPECTIVA PVP ---\n");

    for (int atacante = 0;
         atacante < NUM_JUGADORES;
         atacante++)
    {
        Partida partida;
        ControlCombateGrafico control;
        DetectorEventosAnimacion detector;
        EventoCombateAnimado evento;

        prepararPartidaPrueba(
            &partida, &control, &detector
        );

        registrarDisparoPrueba(
            &partida,
            &control,
            atacante,
            4,
            4
        );

        comprobar(
            detectarEventoCombateAnimado(
                &detector,
                &control,
                &partida,
                &evento
            ) == 1,
            "Evento PVP con perspectiva correcta"
        );

        comprobar(
            evento.atacante == atacante &&
            evento.defensor == 1 - atacante,
            "Jugadores PVP correctos"
        );

        comprobar(
            evento.jugadorVisible == atacante,
            "Jugador visible coincide con atacante"
        );

        control.jugadorVisible = 1 - atacante;

        comprobar(
            detectarEventoCombateAnimado(
                &detector,
                &control,
                &partida,
                &evento
            ) == 0,
            "Perspectiva PVP incorrecta rechazada"
        );

        comprobar(
            eventoLimpio(&evento),
            "Evento PVP incorrecto limpiado"
        );
    }
}

/* Grupo 7: perspectiva PvE */

static void probarPerspectivaPVE(void)
{
    printf("\n--- PERSPECTIVA PVE ---\n");

    for (int atacante = 0;
         atacante < NUM_JUGADORES;
         atacante++)
    {
        Partida partida;
        ControlCombateGrafico control;
        DetectorEventosAnimacion detector;
        EventoCombateAnimado evento;

        prepararPartidaPrueba(
            &partida, &control, &detector
        );

        partida.modo = MODO_PVE;

        partida.jugadores[1].tipo = JUGADOR_IA;

        registrarDisparoPrueba(
            &partida,
            &control,
            atacante,
            5,
            5
        );

        comprobar(
            detectarEventoCombateAnimado(
                &detector,
                &control,
                &partida,
                &evento
            ) == 1,
            "Evento PVE detectado"
        );

        comprobar(
            evento.atacante == atacante,
            "Atacante PVE correcto"
        );

        comprobar(
            evento.defensor == 1 - atacante,
            "Defensor PVE correcto"
        );

        comprobar(
            evento.jugadorVisible == 0,
            "Perspectiva humana conservada"
        );

        control.jugadorVisible = 1;

        comprobar(
            detectarEventoCombateAnimado(
                &detector,
                &control,
                &partida,
                &evento
            ) == 0,
            "Perspectiva de IA rechazada"
        );

        comprobar(
            eventoLimpio(&evento),
            "Evento PVE incorrecto limpiado"
        );
    }
}

/* Grupo 8: orden y duplicados */

static void probarOrdenEventos(void)
{
    printf("\n--- ORDEN Y DUPLICADOS ---\n");

    Partida partida;
    ControlCombateGrafico control;
    DetectorEventosAnimacion detector;
    EventoCombateAnimado evento;
    EventoCombateAnimado copia;

    prepararPartidaPrueba(
        &partida, &control, &detector
    );

    registrarDisparoPrueba(
        &partida, &control, 0, 0, 0
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 1,
        "Primer evento detectado"
    );

    copia = evento;

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 1,
        "Evento no confirmado sigue disponible"
    );

    comprobar(
        evento.identificador ==
        copia.identificador,
        "Identificador pendiente estable"
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &evento
        ) == 1,
        "Primer evento confirmado"
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &copia
        ) == 0,
        "Confirmacion duplicada rechazada"
    );

    registrarDisparoPrueba(
        &partida, &control, 1, 0, 1
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 1,
        "Segundo evento detectado"
    );

    comprobar(
        evento.identificador == 2,
        "Identificador consecutivo correcto"
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &evento
        ) == 1,
        "Segundo evento confirmado"
    );

    registrarDisparoPrueba(
        &partida, &control, 0, 0, 2
    );

    registrarDisparoPrueba(
        &partida, &control, 1, 0, 3
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 0,
        "Salto de identificadores rechazado"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 2,
        "Detector conserva ultimo evento confirmado"
    );

    comprobar(
        sincronizarDetectorEventosAnimacion(
            &detector, &partida
        ) == 1,
        "Resincronizacion correcta"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 4,
        "Detector sincronizado con cuatro disparos"
    );

    registrarDisparoPrueba(
        &partida, &control, 0, 0, 4
    );

    comprobar(
        detectarEventoCombateAnimado(
            &detector,
            &control,
            &partida,
            &evento
        ) == 1,
        "Deteccion reanudada tras sincronizar"
    );

    comprobar(
        evento.identificador == 5,
        "Identificador posterior correcto"
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &evento
        ) == 1,
        "Evento posterior confirmado"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 5,
        "Secuencia final correcta"
    );
}

/* Grupo 9: incoherencias del combate */

static void probarCoherencia(void)
{
    printf("\n--- COHERENCIA DEL COMBATE ---\n");

    Partida partida;
    ControlCombateGrafico control;
    DetectorEventosAnimacion detector;
    EventoCombateAnimado evento;

    prepararPartidaPrueba(
        &partida, &control, &detector
    );

    registrarDisparoPrueba(
        &partida, &control, 0, 6, 6
    );

    ControlCombateGrafico original = control;

    control.estado =
        COMBATE_GRAFICO_ESPERANDO_DISPARO;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Estado sin resultado rechazado"
    );

    control = original;

    control.hayResultado = 0;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Ausencia de resultado rechazada"
    );

    control = original;

    control.ultimoAtacante = -1;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Atacante negativo rechazado"
    );

    control = original;

    control.ultimoAtacante = NUM_JUGADORES;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Atacante fuera de rango rechazado"
    );

    control = original;

    control.ultimaFila = -1;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Fila negativa rechazada"
    );

    control = original;

    control.ultimaColumna = TAM_TABLERO;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Columna fuera del tablero rechazada"
    );

    control = original;

    control.ultimoResultado = DISPARO_INVALIDO;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Resultado invalido rechazado"
    );

    control = original;

    control.ultimoResultado =
        (ResultadoDisparo)99;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Resultado desconocido rechazado"
    );

    control = original;

    control.jugadorVisible = -1;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Jugador visible invalido rechazado"
    );

    control = original;

    partida.modo = (ModoJuego)99;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Modo desconocido rechazado"
    );

    partida.modo = MODO_PVP;

    control.ultimaFila = 7;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Casilla no disparada rechazada"
    );

    control = original;

    control.ultimoResultado = RESULTADO_IMPACTO;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Impacto sobre agua rechazado"
    );

    control.ultimoResultado =
        RESULTADO_HUNDIMIENTO;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Hundimiento sobre agua rechazado"
    );

    prepararPartidaPrueba(
        &partida, &control, &detector
    );

    colocarBarco(
        &partida.jugadores[1].tablero,
        0,
        2,
        2,
        HORIZONTAL
    );

    registrarDisparoPrueba(
        &partida, &control, 0, 2, 2
    );

    control.ultimoResultado = RESULTADO_AGUA;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Agua sobre barco rechazada"
    );

    control.ultimoResultado =
        RESULTADO_HUNDIMIENTO;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Hundimiento prematuro rechazado"
    );

    control.ultimoResultado = RESULTADO_IMPACTO;

    comprobar(
        detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ) == 1,
        "Evento coherente aceptado"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 0,
        "Validaciones no consumen eventos"
    );
}

/* Grupo 10: confirmaciones invalidas */

static void probarConfirmacionesInvalidas(void)
{
    printf("\n--- CONFIRMACIONES INVALIDAS ---\n");

    DetectorEventosAnimacion detector;

    inicializarDetectorEventosAnimacion(
        &detector
    );

    EventoCombateAnimado valido = {
        .identificador = 1,
        .atacante = 0,
        .defensor = 1,
        .jugadorVisible = 0,
        .fila = 3,
        .columna = 4,
        .resultado = RESULTADO_AGUA
    };

    EventoCombateAnimado evento = valido;

    evento.identificador = 0;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Identificador cero rechazado"
    );

    evento = valido;

    evento.identificador = 2;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Identificador no consecutivo rechazado"
    );

    evento = valido;

    evento.identificador =
        NUM_JUGADORES * TAM_TABLERO * TAM_TABLERO + 1;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Identificador superior al maximo rechazado"
    );

    evento = valido;

    evento.atacante = -1;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Atacante invalido rechazado"
    );

    evento = valido;

    evento.defensor = NUM_JUGADORES;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Defensor invalido rechazado"
    );

    evento = valido;

    evento.defensor = evento.atacante;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Atacante y defensor iguales rechazados"
    );

    evento = valido;

    evento.jugadorVisible = -1;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Jugador visible invalido rechazado"
    );

    evento = valido;

    evento.fila = TAM_TABLERO;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Fila invalida rechazada"
    );

    evento = valido;

    evento.columna = -1;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Columna invalida rechazada"
    );

    evento = valido;

    evento.resultado = DISPARO_INVALIDO;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &evento
        ),
        "Resultado invalido rechazado"
    );

    comprobar(
        !confirmarEventoCombateAnimado(
            NULL, &valido
        ),
        "Detector nulo rechazado"
    );

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, NULL
        ),
        "Evento nulo rechazado"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 0,
        "Confirmaciones invalidas no alteran detector"
    );

    detector.ultimoDisparoProcesado = -1;

    comprobar(
        !confirmarEventoCombateAnimado(
            &detector, &valido
        ),
        "Estado negativo del detector rechazado"
    );

    reiniciarDetectorEventosAnimacion(
        &detector
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &valido
        ) == 1,
        "Confirmacion valida tras reiniciar"
    );

    comprobar(
        detector.ultimoDisparoProcesado == 1,
        "Estado final correcto"
    );
}

/* Grupo 11: limites y entradas invalidas */

static void probarEntradasInvalidas(void)
{
    printf("\n--- LIMITES Y ENTRADAS INVALIDAS ---\n");

    Partida partida;
    ControlCombateGrafico control;
    DetectorEventosAnimacion detector;
    EventoCombateAnimado evento;

    prepararPartidaPrueba(
        &partida, &control, &detector
    );

    registrarDisparoPrueba(
        &partida, &control, 0, 1, 1
    );

    comprobar(
        !detectarEventoCombateAnimado(
            NULL, &control, &partida, &evento
        ),
        "Deteccion con detector nulo"
    );

    comprobar(
        eventoLimpio(&evento),
        "Salida limpia con detector nulo"
    );

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, NULL, &partida, &evento
        ),
        "Deteccion con control nulo"
    );

    comprobar(
        eventoLimpio(&evento),
        "Salida limpia con control nulo"
    );

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, NULL, &evento
        ),
        "Deteccion con partida nula"
    );

    comprobar(
        eventoLimpio(&evento),
        "Salida limpia con partida nula"
    );

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, NULL
        ),
        "Deteccion con salida nula"
    );

    detector.ultimoDisparoProcesado = -1;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Detector con estado negativo rechazado"
    );

    detector.ultimoDisparoProcesado = 2;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Total inferior al ultimo evento rechazado"
    );

    detector.ultimoDisparoProcesado = 0;

    partida.jugadores[0].disparos = 0;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Resultado sin disparos contabilizados"
    );

    partida.jugadores[0].disparos = -1;

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Contador invalido durante deteccion"
    );

    int maximo =
        NUM_JUGADORES * TAM_TABLERO * TAM_TABLERO;

    partida.jugadores[0].disparos =
        TAM_TABLERO * TAM_TABLERO;

    partida.jugadores[1].disparos =
        TAM_TABLERO * TAM_TABLERO;

    detector.ultimoDisparoProcesado = maximo - 1;

    comprobar(
        detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ) == 1,
        "Ultimo identificador permitido detectado"
    );

    comprobar(
        evento.identificador == maximo,
        "Identificador maximo correcto"
    );

    comprobar(
        confirmarEventoCombateAnimado(
            &detector, &evento
        ) == 1,
        "Identificador maximo confirmado"
    );

    comprobar(
        detector.ultimoDisparoProcesado == maximo,
        "Limite maximo almacenado"
    );

    comprobar(
        !detectarEventoCombateAnimado(
            &detector, &control, &partida, &evento
        ),
        "Ultimo evento no se repite"
    );

    comprobar(
        eventoLimpio(&evento),
        "Salida limpia al alcanzar el limite"
    );
}

/* Programa principal */

int main(void)
{
    printf("====================================\n");
    printf(" NAVAL ZERO - DETECTOR DE EVENTOS\n");
    printf(" PRUEBAS DE REGRESION v0.4.0\n");
    printf("====================================\n");

    probarInicializacion();
    probarTotalDisparos();
    probarSincronizacion();
    probarEventoAgua();
    probarImpactoHundimiento();
    probarPerspectivaPVP();
    probarPerspectivaPVE();
    probarOrdenEventos();
    probarCoherencia();
    probarConfirmacionesInvalidas();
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
