
# ⚓ NAVAL ZERO

![Version](https://img.shields.io/badge/version-0.1.0-blue)
![Language](https://img.shields.io/badge/language-C17-orange)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![Status](https://img.shields.io/badge/status-In%20Development-yellow)

## 📖 Descripción

**NAVAL ZERO** es un videojuego de estrategia naval inspirado en el
clásico juego de hundir la flota, desarrollado íntegramente en lenguaje C.

El proyecto nace como una actividad académica de la asignatura
Fundamentos de Programación de la Universidad Internacional de La Rioja
(UNIR), con el objetivo de evolucionar progresivamente hacia un
videojuego independiente con identidad propia.

La versión 0.1.0 establece las bases de su arquitectura modular,
su interfaz de consola y su sistema de representación de tableros.

## 👨‍💻 Autor

- **Desarrollador:** Marcos Saenz Garcia
- **Proyecto:** NAVAL ZERO
- **Versión:** 0.1.0
- **Fecha:** 06/12/2026
- **GitHub:** [Marcosss003](https://github.com/Marcosss003)

## 🎮 Características actuales

- Menú principal interactivo.
- Validación de entradas del usuario.
- Dos tableros independientes de 12 × 12 casillas.
- Colocación de seis barcos por jugador.
- Representación visual mediante caracteres.
- Distribución fija de las flotas.
- Navegación entre las opciones del menú.
- Arquitectura modular.
- Diseño algorítmico del sistema de combate.

El combate y el sistema de puntuaciones todavía no están implementados
en esta versión.

## 🚢 Composición de la flota

| Embarcación | Cantidad por jugador | Longitud | Símbolo |
|-------------|----------------------|----------|---------|
| Portaviones | 1 | 4 casillas | P |
| Crucero | 2 | 3 casillas | C |
| Patrullero | 3 | 2 casillas | T |
| Agua | — | — | ~ |

Cada jugador dispone de 144 casillas, de las cuales 16 están
ocupadas por embarcaciones y 128 corresponden a agua.

## 🛠️ Tecnologías utilizadas

- Lenguaje C (estándar C17).
- GCC.
- GDB.
- Visual Studio Code.
- MSYS2 UCRT64.
- Git y GitHub.
- Draw.io.

## 📂 Estructura del proyecto

```text
Naval-Zero/
│
├── main.c
├── menu.c
├── menu.h
├── tablero.c
├── tablero.h
│
├── capturas/
├── diagramas/
├── documentacion/
│
├── .gitignore
└── README.md
```

## 🧩 Arquitectura modular

| Módulo | Responsabilidad |
|--------|-----------------|
| main | Control del flujo principal del programa |
| menu | Interfaz, navegación y validación de entradas |
| tablero | Inicialización, colocación y visualización de las flotas |

La separación de responsabilidades facilita el mantenimiento,
la reutilización del código y la incorporación de nuevas funcionalidades.

## ⚙️ Compilación y ejecución

### Requisitos

- Compilador GCC.
- Terminal compatible con Windows.
- Git, si se desea clonar el repositorio.

### Clonar el repositorio

```bash
git clone https://github.com/Marcosss003/Naval-Zero.git
cd Naval-Zero
```

El acceso al repositorio requiere autorización mientras sea privado.

### Compilar

```bash
gcc -Wall -Wextra -std=c17 main.c menu.c tablero.c -o NavalZero.exe
```

### Ejecutar desde PowerShell

```powershell
.\NavalZero.exe
```

## 📸 Capturas de pantalla

### Menú principal

![Menu principal](capturas/01_menu_principal.png)

### Inicialización de partida

![Tableros](capturas/02_tableros.png)

### Mejores puntuaciones

![Puntuaciones](capturas/03_puntuaciones.png)

### Validación de entradas

![Validacion](capturas/04_validacion.png)

### Finalización del programa

![Salida](capturas/05_salida.png)

## 📐 Diseño algorítmico

El funcionamiento del programa se ha diseñado mediante seis
diagramas de flujo.

| Diagrama | Visualización |
|----------|---------------|
| Programa principal | [Ver diagrama](diagramas/01_programa_principal.svg) |
| Menú principal | [Ver diagrama](diagramas/02_menu_principal.svg) |
| Inicialización de partida | [Ver diagrama](diagramas/03_inicializacion_partida.svg) |
| Colocación de barcos | [Ver diagrama](diagramas/04_colocacion_barcos.svg) |
| Turnos y disparos | [Ver diagrama](diagramas/05_turnos_disparos.svg) |
| Comprobación de victoria | [Ver diagrama](diagramas/06_comprobacion_victoria.svg) |

Los archivos originales editables en formato Draw.io se encuentran
en la carpeta `diagramas`.

Los diagramas de turnos, disparos y victoria representan funcionalidades
previstas para futuras versiones.

## 📄 Documentación académica

La memoria recoge los objetivos, el diseño modular, las decisiones
técnicas, la implementación, las dificultades encontradas,
las pruebas y las conclusiones del proyecto.

[Consultar memoria académica v0.1.0](documentacion/Naval%20Zero%20v0.1.0%20Memoria.pdf)

## 🧪 Pruebas de funcionamiento

- [x] Compilación del programa.
- [x] Visualización del menú principal.
- [x] Inicialización de ambos tableros.
- [x] Colocación de las flotas.
- [x] Validación de opciones incorrectas.
- [x] Navegación entre las opciones.
- [x] Finalización del programa.

## 🗺️ Roadmap

| Versión | Objetivo | Estado |
|---------|----------|--------|
| 0.1.0 | Versión académica inicial | Completada |
| 0.2.0 | Sistema de combate en consola | Pendiente |
| 0.3.0 | Inteligencia artificial | Pendiente |
| 0.4.0 | Interfaz gráfica 2D con raylib | Pendiente |
| 0.5.0 | Sonido y efectos | Pendiente |
| 0.6.0 | Estadísticas y dificultades | Pendiente |
| 0.9.0 | Versión beta | Pendiente |
| 1.0.0 | Lanzamiento oficial | Pendiente |

La planificación podrá modificarse según las necesidades del desarrollo.

## 🎯 Visión del proyecto

NAVAL ZERO pretende evolucionar hacia un videojuego de estrategia
naval con una estética retro inspirada en los radares y terminales
militares, manteniendo el lenguaje C como base tecnológica.

El objetivo es construir una experiencia accesible, entretenida
y técnicamente sólida mediante un desarrollo progresivo.

## 🔒 Derechos y distribución

Copyright © 2026 Marcos Saenz Garcia.

Todos los derechos reservados. No se concede una licencia pública
de uso, modificación o distribución del proyecto.

---

**NAVAL ZERO — The battle begins.**
