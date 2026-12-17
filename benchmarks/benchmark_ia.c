
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "ai/ia.h"
#include "core/combate.h"
#include "core/tablero.h"

#define NUM_SIMULACIONES 1000
#define NUM_DIFICULTADES 3
#define MAX_DISPAROS (TAM_TABLERO * TAM_TABLERO)
#define SEMILLA_BASE 12345

typedef struct
{
    int simulaciones;

    int totalDisparos;
    int totalAciertos;
    int totalFallos;

    int minimoDisparos;
    int maximoDisparos;

    float sumaCuadrados;

} EstadisticasBenchmark;

static void inicializarEstadisticas(
    EstadisticasBenchmark *estadisticas)
{
    estadisticas->simulaciones = 0;

    estadisticas->totalDisparos = 0;
    estadisticas->totalAciertos = 0;
    estadisticas->totalFallos = 0;

    estadisticas->minimoDisparos = MAX_DISPAROS;
    estadisticas->maximoDisparos = 0;

    estadisticas->sumaCuadrados = 0.0f;
}

static const char *obtenerNombreDificultad(
    DificultadIA dificultad)
{
    switch (dificultad)
    {
        case IA_FACIL:
            return "FACIL";

        case IA_NORMAL:
            return "NORMAL";

        case IA_DIFICIL:
            return "DIFICIL";

        default:
            return "DESCONOCIDA";
    }
}

static void registrarSimulacion(
    EstadisticasBenchmark *estadisticas,
    const InteligenciaArtificial *ia)
{
    estadisticas->simulaciones++;

    estadisticas->totalDisparos += ia->disparos;
    estadisticas->totalAciertos += ia->aciertos;
    estadisticas->totalFallos += ia->fallos;

    if (ia->disparos < estadisticas->minimoDisparos)
    {
        estadisticas->minimoDisparos = ia->disparos;
    }

    if (ia->disparos > estadisticas->maximoDisparos)
    {
        estadisticas->maximoDisparos = ia->disparos;
    }

    estadisticas->sumaCuadrados +=
        (float)ia->disparos * ia->disparos;
}

static float calcularMedia(
    const EstadisticasBenchmark *estadisticas)
{
    if (estadisticas->simulaciones == 0)
    {
        return 0.0f;
    }

    return (float)estadisticas->totalDisparos
        / estadisticas->simulaciones;
}

static float calcularFallosMedios(
    const EstadisticasBenchmark *estadisticas)
{
    if (estadisticas->simulaciones == 0)
    {
        return 0.0f;
    }

    return (float)estadisticas->totalFallos
        / estadisticas->simulaciones;
}

static float calcularPrecision(
    const EstadisticasBenchmark *estadisticas)
{
    if (estadisticas->totalDisparos == 0)
    {
        return 0.0f;
    }

    return 100.0f * estadisticas->totalAciertos
        / estadisticas->totalDisparos;
}

static float calcularDesviacion(
    const EstadisticasBenchmark *estadisticas)
{
    float media;
    float varianza;

    if (estadisticas->simulaciones == 0)
    {
        return 0.0f;
    }

    media = calcularMedia(estadisticas);

    varianza =
        estadisticas->sumaCuadrados
        / estadisticas->simulaciones
        - media * media;

    if (varianza < 0.0f)
    {
        varianza = 0.0f;
    }

    return sqrtf(varianza);
}

static float calcularMejora(
    float referencia,
    float resultado)
{
    if (referencia <= 0.0f)
    {
        return 0.0f;
    }

    return 100.0f
        * (referencia - resultado)
        / referencia;
}

static int simularCombate(
    const Tablero *tableroOriginal,
    DificultadIA dificultad,
    EstadisticasBenchmark *estadisticas)
{
    Tablero tablero;

    InteligenciaArtificial ia;

    CoordenadaIA objetivo;

    ResultadoDisparo resultado;

    InformacionHundimiento informacion;

    tablero = *tableroOriginal;

    inicializarIA(&ia, dificultad);

    while (!comprobarVictoria(&tablero)
           && ia.disparos < MAX_DISPAROS)
    {
        if (!seleccionarDisparoIA(&ia, &objetivo))
        {
            return 0;
        }

        resultado = realizarDisparo(
            &tablero,
            objetivo.fila,
            objetivo.columna);

        if (resultado == DISPARO_INVALIDO)
        {
            return 0;
        }

        registrarResultadoIA(
            &ia,
            objetivo,
            resultado);

        if (resultado == RESULTADO_HUNDIMIENTO)
        {
            if (!obtenerInformacionHundimiento(
                &tablero,
                objetivo.fila,
                objetivo.columna,
                &informacion))
            {
                return 0;
            }

            if (!registrarHundimientoIA(
                &ia, &informacion))
            {
                return 0;
            }
        }
    }

    if (!comprobarVictoria(&tablero))
    {
        return 0;
    }

    if (ia.barcosHundidos != NUM_BARCOS)
    {
        return 0;
    }

    if (ia.aciertos != 16)
    {
        return 0;
    }

    if (ia.disparos != ia.aciertos + ia.fallos)
    {
        return 0;
    }

    registrarSimulacion(estadisticas, &ia);

    return 1;
}

static void mostrarEstadisticasBenchmark(
    const EstadisticasBenchmark *estadisticas,
    DificultadIA dificultad)
{
    printf("\n==========================================\n");

    printf(" DIFICULTAD: %s\n",
        obtenerNombreDificultad(dificultad));

    printf("==========================================\n");

    printf("Simulaciones completadas: %d\n",
        estadisticas->simulaciones);

    printf("Disparos totales: %d\n",
        estadisticas->totalDisparos);

    printf("Aciertos totales: %d\n",
        estadisticas->totalAciertos);

    printf("Fallos totales: %d\n",
        estadisticas->totalFallos);

    printf("Disparos medios: %.2f\n",
        calcularMedia(estadisticas));

    printf("Disparos minimos: %d\n",
        estadisticas->minimoDisparos);

    printf("Disparos maximos: %d\n",
        estadisticas->maximoDisparos);

    printf("Fallos medios: %.2f\n",
        calcularFallosMedios(estadisticas));

    printf("Precision global: %.2f%%\n",
        calcularPrecision(estadisticas));

    printf("Desviacion estandar: %.2f\n",
        calcularDesviacion(estadisticas));
}

static void mostrarComparativa(
    const EstadisticasBenchmark estadisticas[])
{
    float mediaFacil;
    float mediaNormal;
    float mediaDificil;

    mediaFacil = calcularMedia(
        &estadisticas[0]);

    mediaNormal = calcularMedia(
        &estadisticas[1]);

    mediaDificil = calcularMedia(
        &estadisticas[2]);

    printf("\n==========================================\n");
    printf("           COMPARATIVA FINAL\n");
    printf("==========================================\n");

    printf("\nDisparos medios por dificultad:\n\n");

    printf("FACIL:   %.2f\n", mediaFacil);
    printf("NORMAL:  %.2f\n", mediaNormal);
    printf("DIFICIL: %.2f\n", mediaDificil);

    printf("\nMejoras de rendimiento:\n\n");

    printf("Normal respecto a Facil: %.2f%%\n",
        calcularMejora(mediaFacil, mediaNormal));

    printf("Dificil respecto a Normal: %.2f%%\n",
        calcularMejora(mediaNormal, mediaDificil));

    printf("Dificil respecto a Facil: %.2f%%\n",
        calcularMejora(mediaFacil, mediaDificil));

    printf("\n==========================================\n");

    if (mediaDificil < mediaNormal
        && mediaNormal < mediaFacil)
    {
        printf("[OK] Orden de dificultad correcto.\n");
    }
    else
    {
        printf("[AVISO] Revisar las estrategias de IA.\n");
    }

    printf("==========================================\n");
}

int main(void)
{
    Tablero tableroOriginal;

    EstadisticasBenchmark estadisticas[NUM_DIFICULTADES];

    const DificultadIA dificultades[NUM_DIFICULTADES] =
    {
        IA_FACIL,
        IA_NORMAL,
        IA_DIFICIL
    };

    int simulacion;
    int dificultad;

    unsigned int semillaFlota;
    unsigned int semillaCombate;

    printf("\n==========================================\n");
    printf("        NAVAL ZERO - BENCHMARK IA\n");
    printf("           MAGASA INTERACTIVE\n");
    printf("==========================================\n");

    printf("\nVersion: 0.3.0\n");

    printf("Simulaciones por dificultad: %d\n",
        NUM_SIMULACIONES);

    printf("Simulaciones totales: %d\n",
        NUM_SIMULACIONES * NUM_DIFICULTADES);

    printf("Semilla base: %d\n\n", SEMILLA_BASE);

    for (dificultad = 0;
         dificultad < NUM_DIFICULTADES;
         dificultad++)
    {
        inicializarEstadisticas(
            &estadisticas[dificultad]);
    }

    for (simulacion = 0;
         simulacion < NUM_SIMULACIONES;
         simulacion++)
    {
        semillaFlota =
            SEMILLA_BASE + simulacion;

        semillaCombate =
            SEMILLA_BASE
            + NUM_SIMULACIONES
            + simulacion;

        srand(semillaFlota);

        inicializarTablero(&tableroOriginal);

        colocarBarcosAleatoriamente(
            &tableroOriginal);

        for (dificultad = 0;
             dificultad < NUM_DIFICULTADES;
             dificultad++)
        {
            srand(semillaCombate);

            if (!simularCombate(
                &tableroOriginal,
                dificultades[dificultad],
                &estadisticas[dificultad]))
            {
                fprintf(stderr,
                    "\n[ERROR] Simulacion %d - %s\n",
                    simulacion + 1,
                    obtenerNombreDificultad(
                        dificultades[dificultad]));

                return 1;
            }
        }

        if ((simulacion + 1) % 100 == 0)
        {
            printf("[OK] Flotas procesadas: %d/%d\n",
                simulacion + 1,
                NUM_SIMULACIONES);
        }
    }

    for (dificultad = 0;
         dificultad < NUM_DIFICULTADES;
         dificultad++)
    {
        mostrarEstadisticasBenchmark(
            &estadisticas[dificultad],
            dificultades[dificultad]);
    }

    mostrarComparativa(estadisticas);

    printf("\n[OK] %d simulaciones completadas.\n",
        NUM_SIMULACIONES * NUM_DIFICULTADES);

    return 0;
}
