#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>

#include "graphics/preparacion_grafica.h"

/* Contar las casillas ocupadas */

static int contarCasillasOcupadas(
    const Tablero *tablero
)
{
    int ocupadas = 0;

    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            if (tablero->casillas[f][c].idBarco
                != SIN_BARCO)
            {
                ocupadas++;
            }
        }
    }

    return ocupadas;
}

/* Verificar una flota completa */

static void verificarFlota(
    const Tablero *tablero
)
{
    assert(contarCasillasOcupadas(tablero) == 16);

    for (int i = 0; i < NUM_BARCOS; i++)
    {
        const Barco *barco =
            &tablero->barcos[i];

        int cantidad = 0;

        assert(barco->impactos == 0);

        assert(
            barco->orientacion == HORIZONTAL ||
            barco->orientacion == VERTICAL
        );

        for (int f = 0; f < TAM_TABLERO; f++)
        {
            for (int c = 0; c < TAM_TABLERO; c++)
            {
                if (tablero->casillas[f][c].idBarco == i)
                {
                    cantidad++;
                }

                assert(!tablero->casillas[f][c].disparada);
            }
        }

        assert(cantidad == barco->longitud);

        for (int j = 0; j < barco->longitud; j++)
        {
            int fila = barco->fila;
            int columna = barco->columna;

            if (barco->orientacion == HORIZONTAL)
            {
                columna += j;
            }
            else
            {
                fila += j;
            }

            assert(coordenadasValidas(fila, columna));

            assert(
                tablero->casillas[fila][columna].idBarco
                == i
            );
        }
    }
}

/* Comparar dos tableros */

static void verificarTablerosIguales(
    const Tablero *a,
    const Tablero *b
)
{
    for (int f = 0; f < TAM_TABLERO; f++)
    {
        for (int c = 0; c < TAM_TABLERO; c++)
        {
            assert(
                a->casillas[f][c].idBarco ==
                b->casillas[f][c].idBarco
            );

            assert(
                a->casillas[f][c].disparada ==
                b->casillas[f][c].disparada
            );
        }
    }

    for (int i = 0; i < NUM_BARCOS; i++)
    {
        assert(a->barcos[i].id == b->barcos[i].id);
        assert(a->barcos[i].tipo == b->barcos[i].tipo);
        assert(a->barcos[i].longitud == b->barcos[i].longitud);
        assert(a->barcos[i].fila == b->barcos[i].fila);
        assert(a->barcos[i].columna == b->barcos[i].columna);
        assert(a->barcos[i].orientacion == b->barcos[i].orientacion);
        assert(a->barcos[i].impactos == b->barcos[i].impactos);
    }
}

/* Verificar el estado inicial del combate */

static void verificarEstadoCombate(
    const Partida *partida
)
{
    assert(partida->turnoActual == 0);
    assert(partida->ganador == SIN_GANADOR);
    assert(!partida->finalizada);

    for (int i = 0; i < NUM_JUGADORES; i++)
    {
        assert(partida->jugadores[i].disparos == 0);
        assert(partida->jugadores[i].aciertos == 0);
        assert(partida->jugadores[i].fallos == 0);
    }
}

/* Mostrar una prueba superada */

static void pruebaSuperada(
    int id,
    const char *nombre
)
{
    printf("[OK] %d - %s\n", id, nombre);
}

int main(void)
{
    srand(12345);

    Partida partida;

    PreparacionGrafica preparacion;

    /* Prueba 171 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVE,
        IA_NORMAL
    );

    assert(preparacion.estado == PREPARACION_EN_CURSO);
    assert(preparacion.jugadorActual == 0);
    assert(partida.modo == MODO_PVE);

    pruebaSuperada(171, "Inicializacion PvE");

    /* Prueba 172 */

    assert(partida.jugadores[0].tipo == JUGADOR_HUMANO);
    assert(partida.jugadores[1].tipo == JUGADOR_IA);

    pruebaSuperada(172, "Tipos de jugadores correctos");

    /* Prueba 173 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVE,
        IA_FACIL
    );

    assert(partida.ia.dificultad == IA_FACIL);

    pruebaSuperada(173, "Dificultad facil");

    /* Prueba 174 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVE,
        IA_NORMAL
    );

    assert(partida.ia.dificultad == IA_NORMAL);

    pruebaSuperada(174, "Dificultad normal");

    /* Prueba 175 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVE,
        IA_DIFICIL
    );

    assert(partida.ia.dificultad == IA_DIFICIL);

    pruebaSuperada(175, "Dificultad dificil");

    /* Prueba 176 */

    assert(contarCasillasOcupadas(
        &partida.jugadores[0].tablero
    ) == 0);

    assert(contarCasillasOcupadas(
        &partida.jugadores[1].tablero
    ) == 0);

    pruebaSuperada(176, "Tableros inicialmente vacios");

    /* Prueba 177 */

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_CONTINUAR
    );

    assert(preparacion.estado == PREPARACION_EN_CURSO);

    assert(contarCasillasOcupadas(
        &partida.jugadores[1].tablero
    ) == 0);

    pruebaSuperada(177, "Continuacion prematura rechazada");

    /* Prueba 178 */

    preparacion.colocacion.filaSeleccionada = 0;
    preparacion.colocacion.columnaSeleccionada = 0;

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_COLOCAR
    );

    assert(contarCasillasOcupadas(
        &partida.jugadores[0].tablero
    ) == 4);

    pruebaSuperada(178, "Colocacion sobre partida real");

    /* Prueba 179 */

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_ALEATORIA
    );

    assert(colocacionCompleta(
        &preparacion.colocacion.control
    ));

    verificarFlota(
        &partida.jugadores[0].tablero
    );

    pruebaSuperada(179, "Flota humana completa");

    /* Prueba 180 */

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_CONTINUAR
    );

    assert(preparacion.estado == PREPARACION_COMPLETADA);
    assert(partida.ia.dificultad == IA_DIFICIL);

    pruebaSuperada(180, "Preparacion PvE completada");

    /* Prueba 181 */

    verificarFlota(
        &partida.jugadores[1].tablero
    );

    pruebaSuperada(181, "Flota enemiga valida");

    /* Prueba 182 */

    verificarEstadoCombate(&partida);

    pruebaSuperada(182, "Estado inicial del combate");

    /* Prueba 183 */

    Tablero copiaHumana =
        partida.jugadores[0].tablero;

    Tablero copiaEnemiga =
        partida.jugadores[1].tablero;

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_REINICIAR
    );

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_CONTINUAR
    );

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_VOLVER
    );

    assert(preparacion.estado == PREPARACION_COMPLETADA);

    verificarTablerosIguales(
        &copiaHumana,
        &partida.jugadores[0].tablero
    );

    verificarTablerosIguales(
        &copiaEnemiga,
        &partida.jugadores[1].tablero
    );

    pruebaSuperada(183, "Acciones posteriores bloqueadas");

    /* Prueba 184 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVE,
        IA_NORMAL
    );

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_VOLVER
    );

    assert(preparacion.estado == PREPARACION_CANCELADA);

    pruebaSuperada(184, "Cancelacion PvE");

    /* Prueba 185 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVE,
        IA_FACIL
    );

    assert(preparacion.estado == PREPARACION_EN_CURSO);

    assert(contarCasillasOcupadas(
        &partida.jugadores[0].tablero
    ) == 0);

    assert(contarCasillasOcupadas(
        &partida.jugadores[1].tablero
    ) == 0);

    pruebaSuperada(185, "Nueva partida limpia");

    /* Prueba 186 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVP,
        IA_NORMAL
    );

    assert(partida.modo == MODO_PVP);
    assert(preparacion.jugadorActual == 0);
    assert(preparacion.estado == PREPARACION_EN_CURSO);
    assert(partida.jugadores[0].tipo == JUGADOR_HUMANO);
    assert(partida.jugadores[1].tipo == JUGADOR_HUMANO);

    pruebaSuperada(186, "Inicializacion PvP");

    /* Prueba 187 */

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_ALEATORIA
    );

    verificarFlota(
        &partida.jugadores[0].tablero
    );

    copiaHumana =
        partida.jugadores[0].tablero;

    pruebaSuperada(187, "Primera flota preparada");

    /* Prueba 188 */

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_CONTINUAR
    );

    assert(preparacion.estado == PREPARACION_PRIVACIDAD);
    assert(preparacion.jugadorActual == 1);

    pruebaSuperada(188, "Privacidad activada");

    /* Prueba 189 */

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_ALEATORIA
    );

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_CONTINUAR
    );

    assert(preparacion.estado == PREPARACION_PRIVACIDAD);

    assert(contarCasillasOcupadas(
        &partida.jugadores[1].tablero
    ) == 0);

    pruebaSuperada(189, "Acciones bloqueadas durante privacidad");

    /* Prueba 190 */

    procesarPrivacidadPreparacion(
        &preparacion,
        &partida,
        PRIVACIDAD_CONFIRMAR
    );

    assert(preparacion.estado == PREPARACION_EN_CURSO);
    assert(preparacion.jugadorActual == 1);

    assert(
        preparacion.colocacion.control.barcosColocados
        == 0
    );

    assert(contarCasillasOcupadas(
        &partida.jugadores[1].tablero
    ) == 0);

    pruebaSuperada(190, "Segundo jugador autorizado");

    /* Prueba 191 */

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_ALEATORIA
    );

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_REINICIAR
    );

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_ALEATORIA
    );

    verificarTablerosIguales(
        &copiaHumana,
        &partida.jugadores[0].tablero
    );

    pruebaSuperada(191, "Primera flota conservada");

    /* Prueba 192 */

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_CONTINUAR
    );

    assert(preparacion.estado == PREPARACION_COMPLETADA);

    verificarFlota(
        &partida.jugadores[0].tablero
    );

    verificarFlota(
        &partida.jugadores[1].tablero
    );

    verificarEstadoCombate(&partida);

    pruebaSuperada(192, "Preparacion PvP completada");

    /* Prueba 193 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVP,
        IA_NORMAL
    );

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_ALEATORIA
    );

    procesarPreparacionGrafica(
        &preparacion,
        &partida,
        ACCION_COLOCACION_CONTINUAR
    );

    procesarPrivacidadPreparacion(
        &preparacion,
        &partida,
        PRIVACIDAD_CANCELAR
    );

    assert(preparacion.estado == PREPARACION_CANCELADA);

    procesarPrivacidadPreparacion(
        &preparacion,
        &partida,
        PRIVACIDAD_CONFIRMAR
    );

    assert(preparacion.estado == PREPARACION_CANCELADA);

    pruebaSuperada(193, "Cancelacion durante privacidad");

    /* Prueba 194 */

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        (ModoJuego)99,
        IA_NORMAL
    );

    assert(preparacion.estado == PREPARACION_CANCELADA);

    iniciarPreparacionGrafica(
        &preparacion,
        &partida,
        MODO_PVE,
        (DificultadIA)99
    );

    assert(preparacion.estado == PREPARACION_CANCELADA);

    pruebaSuperada(194, "Configuraciones invalidas rechazadas");

    /* Prueba 195 */

    iniciarPreparacionGrafica(
        NULL,
        &partida,
        MODO_PVE,
        IA_NORMAL
    );

    iniciarPreparacionGrafica(
        &preparacion,
        NULL,
        MODO_PVE,
        IA_NORMAL
    );

    procesarPreparacionGrafica(
        NULL,
        &partida,
        ACCION_COLOCACION_ALEATORIA
    );

    procesarPreparacionGrafica(
        &preparacion,
        NULL,
        ACCION_COLOCACION_REINICIAR
    );

    procesarPrivacidadPreparacion(
        NULL,
        &partida,
        PRIVACIDAD_CONFIRMAR
    );

    procesarPrivacidadPreparacion(
        &preparacion,
        NULL,
        PRIVACIDAD_CONFIRMAR
    );

    pruebaSuperada(195, "Seguridad ante punteros nulos");

    printf("\n====================================\n");
    printf("RESULTADO: 25/25 PRUEBAS SUPERADAS\n");
    printf("====================================\n");

    return 0;
}