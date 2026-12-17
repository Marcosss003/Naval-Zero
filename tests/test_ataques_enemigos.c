#include <stdio.h>
#include <stddef.h>
#include <assert.h>
#include <string.h>

#include "graphics/resultado_grafico.h"
#include "ui/ui.h"

/* Preparar un resultado de combate */

static ControlCombateGrafico crearResultado(
    int visible,
    int atacante,
    ResultadoDisparo resultado
)
{
    ControlCombateGrafico control = {0};

    control.estado =
        COMBATE_GRAFICO_MOSTRANDO_RESULTADO;

    control.jugadorVisible = visible;

    control.ultimoAtacante = atacante;

    control.ultimaFila = 1;

    control.ultimaColumna = 2;

    control.ultimoResultado = resultado;

    control.hayResultado = 1;

    return control;
}

/* Comparar dos colores de raylib */

static int coloresIguales(
    Color primero,
    Color segundo
)
{
    return primero.r == segundo.r &&
           primero.g == segundo.g &&
           primero.b == segundo.b &&
           primero.a == segundo.a;
}

/* Mostrar una prueba superada */

static void registrarPrueba(
    int numero,
    const char *descripcion
)
{
    printf(
        "[OK] %02d - %s\n",
        numero,
        descripcion
    );
}

int main(void)
{
    ControlCombateGrafico control;

    printf(
        "\n=== PRUEBAS DE ATAQUES ENEMIGOS ===\n\n"
    );

    /* 01. Ataque propio del jugador 1 */

    control = crearResultado(
        0, 0, RESULTADO_AGUA
    );

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(1, "Ataque propio J1");

    /* 02. Ataque recibido por el jugador 1 */

    control = crearResultado(
        0, 1, RESULTADO_AGUA
    );

    assert(resultadoRecibidoGrafico(&control));

    registrarPrueba(2, "Ataque recibido J1");

    /* 03. Ataque propio del jugador 2 */

    control = crearResultado(
        1, 1, RESULTADO_IMPACTO
    );

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(3, "Ataque propio J2");

    /* 04. Ataque recibido por el jugador 2 */

    control = crearResultado(
        1, 0, RESULTADO_IMPACTO
    );

    assert(resultadoRecibidoGrafico(&control));

    registrarPrueba(4, "Ataque recibido J2");

    /* 05. Descripcion de agua recibida */

    assert(strcmp(
        obtenerDescripcionResultadoRecibidoGrafico(
            RESULTADO_AGUA
        ),
        "ATAQUE FALLIDO"
    ) == 0);

    registrarPrueba(5, "Descripcion de agua");

    /* 06. Descripcion de impacto recibido */

    assert(strcmp(
        obtenerDescripcionResultadoRecibidoGrafico(
            RESULTADO_IMPACTO
        ),
        "NUESTRA FLOTA DANADA"
    ) == 0);

    registrarPrueba(6, "Descripcion de impacto");

    /* 07. Descripcion de hundimiento recibido */

    assert(strcmp(
        obtenerDescripcionResultadoRecibidoGrafico(
            RESULTADO_HUNDIMIENTO
        ),
        "BARCO PROPIO PERDIDO"
    ) == 0);

    registrarPrueba(7, "Descripcion de hundimiento");

    /* 08. Descripcion de resultado invalido */

    assert(strcmp(
        obtenerDescripcionResultadoRecibidoGrafico(
            DISPARO_INVALIDO
        ),
        "SIN INFORMACION"
    ) == 0);

    registrarPrueba(8, "Descripcion invalida");

    /* 09. Marco de un ataque propio */

    control = crearResultado(
        0, 0, RESULTADO_IMPACTO
    );

    assert(coloresIguales(
        obtenerColorMarcoResultadoGrafico(&control),
        UI_PRINCIPAL
    ));

    registrarPrueba(9, "Marco de ataque propio");

    /* 10. Marco de un ataque recibido */

    control = crearResultado(
        0, 1, RESULTADO_IMPACTO
    );

    assert(coloresIguales(
        obtenerColorMarcoResultadoGrafico(&control),
        UI_PELIGRO
    ));

    registrarPrueba(10, "Marco de ataque recibido");

    /* 11. Marco sin resultado */

    control.hayResultado = 0;

    assert(coloresIguales(
        obtenerColorMarcoResultadoGrafico(&control),
        UI_SECUNDARIO
    ));

    registrarPrueba(11, "Marco sin resultado");

    /* 12. Controlador nulo */

    assert(!resultadoRecibidoGrafico(NULL));

    assert(coloresIguales(
        obtenerColorMarcoResultadoGrafico(NULL),
        UI_SECUNDARIO
    ));

    registrarPrueba(12, "Controlador nulo");

    /* 13. Privacidad */

    control = crearResultado(
        0, 1, RESULTADO_IMPACTO
    );

    control.estado =
        COMBATE_GRAFICO_PRIVACIDAD;

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(13, "Privacidad protegida");

    /* 14. Turno de la IA */

    control.estado =
        COMBATE_GRAFICO_TURNO_IA;

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(14, "Turno enemigo sin resultado");

    /* 15. Combate cancelado */

    control.estado =
        COMBATE_GRAFICO_CANCELADO;

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(15, "Combate cancelado");

    /* 16. Combate finalizado */

    control.estado =
        COMBATE_GRAFICO_FINALIZADO;

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(16, "Combate finalizado");

    /* 17. Coordenadas invalidas */

    control = crearResultado(
        0, 1, RESULTADO_IMPACTO
    );

    control.ultimaFila = -1;

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(17, "Coordenadas invalidas");

    /* 18. Atacante invalido */

    control = crearResultado(
        0, NUM_JUGADORES, RESULTADO_AGUA
    );

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(18, "Atacante invalido");

    /* 19. Perspectiva invalida */

    control = crearResultado(
        -1, 1, RESULTADO_AGUA
    );

    assert(!resultadoRecibidoGrafico(&control));

    registrarPrueba(19, "Perspectiva invalida");

    /* 20. Todas las combinaciones validas */

    ResultadoDisparo resultados[] =
    {
        RESULTADO_AGUA,
        RESULTADO_IMPACTO,
        RESULTADO_HUNDIMIENTO
    };

    int combinaciones = 0;

    for (
        int visible = 0;
        visible < NUM_JUGADORES;
        visible++
    )
    {
        for (
            int atacante = 0;
            atacante < NUM_JUGADORES;
            atacante++
        )
        {
            for (int r = 0; r < 3; r++)
            {
                for (
                    int fila = 0;
                    fila < TAM_TABLERO;
                    fila++
                )
                {
                    for (
                        int columna = 0;
                        columna < TAM_TABLERO;
                        columna++
                    )
                    {
                        control = crearResultado(
                            visible,
                            atacante,
                            resultados[r]
                        );

                        control.ultimaFila = fila;

                        control.ultimaColumna = columna;

                        int recibido =
                            visible != atacante;

                        assert(
                            resultadoGraficoVisible(
                                &control
                            )
                        );

                        assert(
                            resultadoRecibidoGrafico(
                                &control
                            ) == recibido
                        );

                        Color esperado =
                            recibido
                                ? UI_PELIGRO
                                : UI_PRINCIPAL;

                        assert(coloresIguales(
                            obtenerColorMarcoResultadoGrafico(
                                &control
                            ),
                            esperado
                        ));

                        combinaciones++;
                    }
                }
            }
        }
    }

    assert(combinaciones == 1728);

    registrarPrueba(
        20,
        "Todas las combinaciones validas"
    );

    printf(
        "\nCOMBINACIONES VERIFICADAS: %d/1728\n",
        combinaciones
    );

    printf(
        "PRUEBAS SUPERADAS: 20/20\n"
    );

    return 0;
}