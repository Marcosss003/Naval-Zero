#ifndef PRIVACIDAD_GRAFICA_H
#define PRIVACIDAD_GRAFICA_H

typedef enum
{
    PRIVACIDAD_NINGUNA,
    PRIVACIDAD_CONFIRMAR,
    PRIVACIDAD_CANCELAR

} AccionPrivacidad;

AccionPrivacidad dibujarPrivacidadGrafica(
    int jugador,
    const char *mensaje
);

#endif