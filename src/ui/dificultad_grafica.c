#include <stddef.h>
#include "raylib.h"
#include "ui/dificultad_grafica.h"
#include "graphics/graficos.h"
#include "ui/ui.h"

static const Color COLOR_NORMAL =
{
    229, 195, 106, 255
};

/* Indicador visual de dificultad */

static void dibujarIndicadorDificultad(
    int centroX,
    int posicionY,
    int nivel,
    Color color
)
{
    for (int i = 0; i < 3; i++)
    {
        int altura = 20 + i * 18;

        Rectangle barra =
        {
            centroX - 55.0f + i * 40.0f,
            posicionY + 60.0f - altura,
            30.0f,
            (float)altura
        };

        Color colorBarra =
            i < nivel
                ? color
                : Fade(color, 0.15f);

        DrawRectangleRec(
            barra,
            colorBarra
        );
    }
}

/* Panel reutilizable de dificultad */

static int dibujarPanelDificultad(
    Rectangle panel,
    const char *nombre,
    const char *descripcion1,
    const char *descripcion2,
    const char *descripcion3,
    int nivel,
    Color color
)
{
    int centroX =
        (int)(panel.x + panel.width / 2.0f);

    Rectangle boton =
    {
        panel.x + 25.0f,
        panel.y + 290.0f,
        panel.width - 50.0f,
        60.0f
    };

    dibujarPanel(panel);

    DrawRectangleLinesEx(
        panel,
        2.0f,
        Fade(color, 0.65f)
    );

    dibujarIndicadorDificultad(
        centroX,
        (int)panel.y + 30,
        nivel,
        color
    );

    dibujarTextoCentrado(
        nombre,
        centroX,
        (int)panel.y + 115,
        36,
        color
    );

    dibujarSeparador(
        (int)panel.x + 30,
        (int)panel.y + 170,
        (int)panel.width - 60
    );

    dibujarTextoCentrado(
        descripcion1,
        centroX,
        (int)panel.y + 190,
        17,
        UI_TEXTO
    );

    dibujarTextoCentrado(
        descripcion2,
        centroX,
        (int)panel.y + 220,
        17,
        UI_TEXTO
    );

    dibujarTextoCentrado(
        descripcion3,
        centroX,
        (int)panel.y + 250,
        17,
        UI_SECUNDARIO
    );

    return dibujarBoton(
        boton,
        "SELECCIONAR",
        1
    );
}

/* Almacenar dificultad y avanzar */

static void seleccionarDificultad(
    ContextoGrafico *contexto,
    DificultadIA dificultad
)
{
    contexto->modo = MODO_PVE;
    contexto->dificultad = dificultad;

    cambiarEscena(
        &contexto->escenas,
        ESCENA_COLOCACION
    );
}

/* Pantalla de seleccion de dificultad */

void dibujarSeleccionDificultad(
    ContextoGrafico *contexto
)
{
    if (contexto == NULL)
    {
        return;
    }

    Rectangle panelFacil =
    {
        60,
        180,
        360,
        380
    };

    Rectangle panelNormal =
    {
        460,
        180,
        360,
        380
    };

    Rectangle panelDificil =
    {
        860,
        180,
        360,
        380
    };

    Rectangle botonVolver =
    {
        440,
        590,
        400,
        55
    };

    ClearBackground(UI_FONDO);

    dibujarEncabezado(
        "SELECCION DE DIFICULTAD"
    );

    if (dibujarPanelDificultad(
            panelFacil,
            "FACIL",
            "Disparos aleatorios",
            "Memoria de disparos",
            "Ideal para principiantes",
            1,
            UI_PRINCIPAL))
    {
        seleccionarDificultad(
            contexto,
            IA_FACIL
        );
    }

    if (dibujarPanelDificultad(
            panelNormal,
            "NORMAL",
            "Busqueda y persecucion",
            "Ataques a casillas adyacentes",
            "Desafio equilibrado",
            2,
            COLOR_NORMAL))
    {
        seleccionarDificultad(
            contexto,
            IA_NORMAL
        );
    }

    if (dibujarPanelDificultad(
            panelDificil,
            "DIFICIL",
            "Busqueda en damero",
            "Deteccion de orientacion",
            "Maximo desafio tactico",
            3,
            UI_PELIGRO))
    {
        seleccionarDificultad(
            contexto,
            IA_DIFICIL
        );
    }

    if (dibujarBoton(
            botonVolver,
            "VOLVER",
            1))
    {
        cambiarEscena(
            &contexto->escenas,
            ESCENA_MODO_JUEGO
        );
    }

    dibujarPiePantalla();
}