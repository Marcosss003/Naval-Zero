#include <stddef.h>

#include "raylib.h"
#include "graphics/colocacion_grafica.h"
#include "graphics/barco_grafico.h"
#include "ui/ui.h"

/* Obtener el nombre de una embarcacion */

static const char *obtenerNombreBarcoGrafico(
    TipoBarco tipo
)
{
    switch (tipo)
    {
        case TIPO_PORTAVIONES:
            return "PORTAVIONES";

        case TIPO_CRUCERO:
            return "CRUCERO";

        case TIPO_PATRULLERO:
            return "PATRULLERO";

        default:
            return "DESCONOCIDO";
    }
}

/* Inicializar la pantalla */

void inicializarColocacionGrafica(
    ColocacionGrafica *colocacion,
    Tablero *tablero
)
{
    if (colocacion == NULL ||
        tablero == NULL)
    {
        return;
    }

    inicializarTableroGrafico(
        &colocacion->tableroGrafico,
        120,
        215,
        TAM_CASILLA_GRAFICA
    );

    inicializarControlColocacion(
        &colocacion->control,
        tablero
    );

    colocacion->filaSeleccionada = -1;
    colocacion->columnaSeleccionada = -1;
}

/* Dibujar la previsualizacion del barco */

static void dibujarPrevisualizacion(
    const ColocacionGrafica *colocacion,
    const Tablero *tablero,
    int fila,
    int columna
)
{
    const ControlColocacion *control =
        &colocacion->control;

    if (colocacionCompleta(control) ||
        control->barcoActual < 0 ||
        control->barcoActual >= NUM_BARCOS)
    {
        return;
    }

    const Barco *barco =
        &tablero->barcos[
            control->barcoActual
        ];

    int valida =
        validarColocacionActual(
            control,
            tablero,
            fila,
            columna
        );

    Color color =
        valida
            ? UI_PRINCIPAL
            : UI_PELIGRO;

    for (int i = 0;
         i < barco->longitud;
         i++)
    {
        int filaActual = fila;
        int columnaActual = columna;

        if (control->orientacion == HORIZONTAL)
        {
            columnaActual += i;
        }
        else
        {
            filaActual += i;
        }

        if (!coordenadasValidas(
                filaActual,
                columnaActual))
        {
            continue;
        }

        Rectangle casilla =
            obtenerRectanguloCasilla(
                &colocacion->tableroGrafico,
                filaActual,
                columnaActual
            );

        DrawRectangleRec(
            casilla,
            Fade(color, 0.30f)
        );

        DrawRectangleLinesEx(
            casilla,
            2.0f,
            color
        );
    }

    if (valida)
    {
        Barco muestra = *barco;

        muestra.fila = fila;
        muestra.columna = columna;
        muestra.orientacion =
            control->orientacion;

        dibujarBarcoGrafico(
            &colocacion->tableroGrafico,
            &muestra
        );
    }
}

/* Dibujar informacion de la posicion */

static void dibujarEstadoPosicion(
    const ColocacionGrafica *colocacion,
    const Tablero *tablero,
    int sobreTablero,
    int fila,
    int columna
)
{
    const ControlColocacion *control =
        &colocacion->control;

    if (colocacionCompleta(control))
    {
        dibujarTextoCentrado(
            "FLOTA PREPARADA",
            336,
            178,
            16,
            UI_PRINCIPAL
        );

        return;
    }

    const char *orientacion =
        control->orientacion == HORIZONTAL
            ? "HORIZONTAL"
            : "VERTICAL";

    if (!sobreTablero)
    {
        dibujarTextoCentrado(
            TextFormat(
                "%s | SELECCIONA UNA CASILLA",
                orientacion
            ),
            336,
            178,
            16,
            UI_SECUNDARIO
        );

        return;
    }

    int valida =
        validarColocacionActual(
            control,
            tablero,
            fila,
            columna
        );

    dibujarTextoCentrado(
        TextFormat(
            "%c%d | %s | %s",
            'A' + fila,
            columna + 1,
            orientacion,
            valida
                ? "VALIDA"
                : "INVALIDA"
        ),
        336,
        178,
        16,
        valida
            ? UI_PRINCIPAL
            : UI_PELIGRO
    );
}

/* Dibujar la barra de progreso */

static void dibujarProgresoColocacion(
    const ControlColocacion *control
)
{
    Rectangle fondo =
    {
        670,
        412,
        520,
        10
    };

    float progreso =
        (float)control->barcosColocados /
        NUM_BARCOS;

    Rectangle relleno = fondo;

    relleno.width *= progreso;

    DrawRectangleRec(
        fondo,
        UI_BORDE
    );

    DrawRectangleRec(
        relleno,
        UI_PRINCIPAL
    );

    DrawText(
        "BARCOS COLOCADOS",
        670,
        380,
        18,
        UI_SECUNDARIO
    );

    const char *contador =
        TextFormat(
            "%d/%d",
            control->barcosColocados,
            NUM_BARCOS
        );

    DrawText(
        contador,
        1190 - MeasureText(contador, 22),
        378,
        22,
        UI_PRINCIPAL
    );
}

/* Dibujar una muestra del barco actual */

static void dibujarMuestraBarco(
    const Barco *barco
)
{
    if (barco == NULL)
    {
        return;
    }

    Barco muestra = *barco;

    muestra.fila = 0;
    muestra.columna = 0;
    muestra.orientacion = HORIZONTAL;

    int ancho =
        muestra.longitud *
        TAM_CASILLA_GRAFICA;

    TableroGrafico graficoMuestra;

    inicializarTableroGrafico(
        &graficoMuestra,
        930 - ancho / 2,
        320,
        TAM_CASILLA_GRAFICA
    );

    for (int i = 0;
         i < muestra.longitud;
         i++)
    {
        Rectangle casilla =
            obtenerRectanguloCasilla(
                &graficoMuestra,
                0,
                i
            );

        DrawRectangleRec(
            casilla,
            UI_FONDO
        );

        DrawRectangleLinesEx(
            casilla,
            1.0f,
            UI_BORDE
        );
    }

    dibujarBarcoGrafico(
        &graficoMuestra,
        &muestra
    );
}

/* Dibujar informacion de la flota */

static void dibujarInformacionFlota(
    const ControlColocacion *control,
    const Tablero *tablero
)
{
    if (colocacionCompleta(control))
    {
        dibujarTextoCentrado(
            "FLOTA COMPLETA",
            930,
            285,
            30,
            UI_PRINCIPAL
        );

        dibujarTextoCentrado(
            "LISTA PARA EL COMBATE",
            930,
            335,
            20,
            UI_TEXTO
        );

        return;
    }

    if (control->barcoActual < 0 ||
        control->barcoActual >= NUM_BARCOS)
    {
        return;
    }

    const Barco *barco =
        &tablero->barcos[
            control->barcoActual
        ];

    DrawText(
        "BARCO ACTUAL",
        670,
        285,
        18,
        UI_SECUNDARIO
    );

    const char *nombre =
        obtenerNombreBarcoGrafico(
            barco->tipo
        );

    DrawText(
        nombre,
        1190 - MeasureText(nombre, 22),
        282,
        22,
        UI_PRINCIPAL
    );

    dibujarMuestraBarco(barco);
}

/* Dibujar los botones de control */

static AccionColocacion dibujarControles(
    const ControlColocacion *control
)
{
    Rectangle botonRotar =
    {
        670, 444, 250, 50
    };

    Rectangle botonAleatorio =
    {
        940, 444, 250, 50
    };

    Rectangle botonReiniciar =
    {
        670, 512, 250, 50
    };

    Rectangle botonVolver =
    {
        940, 512, 250, 50
    };

    Rectangle botonContinuar =
    {
        670, 580, 520, 50
    };

    AccionColocacion accion =
        ACCION_COLOCACION_NINGUNA;

    int completa =
        colocacionCompleta(control);

    if (dibujarBoton(
            botonRotar,
            "ROTAR [R]",
            !completa))
    {
        accion =
            ACCION_COLOCACION_ROTAR;
    }

    if (dibujarBoton(
            botonAleatorio,
            "ALEATORIO",
            1))
    {
        accion =
            ACCION_COLOCACION_ALEATORIA;
    }

    if (dibujarBoton(
            botonReiniciar,
            "REINICIAR",
            1))
    {
        accion =
            ACCION_COLOCACION_REINICIAR;
    }

    if (dibujarBoton(
            botonVolver,
            "VOLVER",
            1))
    {
        accion =
            ACCION_COLOCACION_VOLVER;
    }

    if (dibujarBoton(
            botonContinuar,
            "CONTINUAR",
            completa))
    {
        accion =
            ACCION_COLOCACION_CONTINUAR;
    }

    return accion;
}

/* Detectar las acciones del raton y teclado */

static AccionColocacion detectarInteraccion(
    ColocacionGrafica *colocacion,
    const Tablero *tablero,
    int sobreTablero,
    int fila,
    int columna
)
{
    colocacion->filaSeleccionada = -1;
    colocacion->columnaSeleccionada = -1;

    if (colocacionCompleta(
            &colocacion->control))
    {
        return ACCION_COLOCACION_NINGUNA;
    }

    /* Rotar mediante teclado o clic derecho */

    if (IsKeyPressed(KEY_R) ||
        (sobreTablero &&
         IsMouseButtonPressed(
             MOUSE_BUTTON_RIGHT)))
    {
        return ACCION_COLOCACION_ROTAR;
    }

    /* Colocar mediante clic izquierdo */

    if (sobreTablero &&
        IsMouseButtonPressed(
            MOUSE_BUTTON_LEFT))
    {
        if (validarColocacionActual(
                &colocacion->control,
                tablero,
                fila,
                columna))
        {
            colocacion->filaSeleccionada =
                fila;

            colocacion->columnaSeleccionada =
                columna;

            return ACCION_COLOCACION_COLOCAR;
        }
    }

    return ACCION_COLOCACION_NINGUNA;
}

/* Dibujar la pantalla completa */

AccionColocacion dibujarColocacionGrafica(
    ColocacionGrafica *colocacion,
    const Tablero *tablero,
    int jugador
)
{
    if (colocacion == NULL ||
        tablero == NULL)
    {
        return ACCION_COLOCACION_NINGUNA;
    }

    Vector2 raton =
        GetMousePosition();

    int fila = -1;
    int columna = -1;

    int sobreTablero =
        obtenerCasillaDesdePosicion(
            &colocacion->tableroGrafico,
            raton,
            &fila,
            &columna
        );

    AccionColocacion accionInteraccion =
        detectarInteraccion(
            colocacion,
            tablero,
            sobreTablero,
            fila,
            columna
        );

    ClearBackground(UI_FONDO);

    dibujarEncabezado(
        "COLOCACION DE BARCOS"
    );

    dibujarTableroGrafico(
        &colocacion->tableroGrafico,
        "FLOTA PROPIA"
    );

    dibujarFlotaGrafica(
        &colocacion->tableroGrafico,
        tablero
    );

    if (sobreTablero)
    {
        dibujarPrevisualizacion(
            colocacion,
            tablero,
            fila,
            columna
        );
    }

    dibujarEstadoPosicion(
        colocacion,
        tablero,
        sobreTablero,
        fila,
        columna
    );

    Rectangle panel =
    {
        640,
        175,
        580,
        472
    };

    dibujarPanel(panel);

    dibujarTextoCentrado(
        "CONTROL DE FLOTA",
        930,
        195,
        26,
        UI_PRINCIPAL
    );

    dibujarTextoCentrado(
        TextFormat("JUGADOR %d", jugador),
        930,
        235,
        18,
        UI_SECUNDARIO
    );

    dibujarSeparador(
        670,
        272,
        520
    );

    dibujarInformacionFlota(
        &colocacion->control,
        tablero
    );

    dibujarProgresoColocacion(
        &colocacion->control
    );

    AccionColocacion accionBoton =
        dibujarControles(
            &colocacion->control
        );

    dibujarPiePantalla();

    /* Los botones tienen prioridad */

    if (accionBoton !=
        ACCION_COLOCACION_NINGUNA)
    {
        return accionBoton;
    }

    return accionInteraccion;
}