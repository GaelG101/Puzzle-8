# PUZZLE 8 

## Descripción del proyecto

Puzzle 8 es un videojuego desarrollado en C++ que consiste en ordenar ocho piezas numeradas dentro de un tablero de 3x3, utilizando un espacio vacío para mover las piezas.

El proyecto cuenta con una interfaz gráfica desarrollada con **Raylib**, con una temática visual inspirada en Matrix.

Además, implementa el algoritmo de búsqueda **A*** con la heurística de distancia Manhattan para encontrar soluciones y proporcionar pistas al jugador.

## Características principales

- Interfaz gráfica con temática Matrix.
- Tablero interactivo de 3x3.
- Movimiento de piezas mediante el mouse.
- Contador de movimientos.
- Mezcla aleatoria del tablero.
- Sistema de pistas automáticas.
- Detección de tableros imposibles.
- Algoritmo A* con distancia Manhattan.
- Detección de victoria.
- Pruebas automatizadas.

## Tecnologías utilizadas

- C++
- CMake
- Raylib
- Git y GitHub

## Estructura del proyecto

```text
Puzzle-8/
│
├── build/
│
├── src/
│   ├── main.cpp
│   ├── Tablero.h
│   ├── Tablero.cpp
│   ├── Nodo.h
│   ├── Solucionador.h
│   ├── Solucionador.cpp
│   ├── Nivel.h
│   └── Nivel.cpp
│
├── tests/
│   ├── prueba_tablero.cpp
│   └── prueba_solucionador.cpp
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Requisitos

- Compilador compatible con C++17.
- CMake 3.16 o superior.
- Biblioteca Raylib instalada.

## Instalación y compilación

Clonar el repositorio:

```bash
git clone https://github.com/GaelG101/Puzzle-8.git
```

Entrar a la carpeta:

```bash
cd Puzzle-8
```

Crear la configuración de compilación:

```bash
cmake -S . -B build
```

Compilar el proyecto:

```bash
cmake --build build
```

Ejecutar el juego:

```bash
./build/puzzle8
```

## Controles del juego

| Tecla / Acción | Función |
|---|---|
| Mouse | Mover piezas |
| H | Solicitar una pista |
| R | Reiniciar partida |
| ESC | Regresar al menú |
| ENTER | Iniciar partida desde el menú |

## Algoritmo A*

El proyecto utiliza el algoritmo A* para encontrar una ruta desde el tablero actual hasta el tablero objetivo.

Su función de evaluación es:

**f(n) = g(n) + h(n)**

Donde:

- g(n): cantidad de movimientos realizados.
- h(n): distancia Manhattan estimada hasta la solución.
- f(n): costo total estimado del camino.

La distancia Manhattan permite calcular qué tan lejos se encuentra cada pieza de su posición correcta.

## Pruebas automatizadas

El proyecto incluye dos programas de prueba:

**1. prueba_tablero.cpp**

Comprueba:
- Distancia Manhattan.
- Validez del tablero.
- Detección de tableros inválidos.
- Movimientos legales e ilegales.
- Generación de sucesores.
- Mezclas válidas y resolubles.

**2. prueba_solucionador.cpp**

Comprueba:
- Búsqueda del camino más corto.
- Respeto del límite de movimientos.
- Detección de tableros imposibles.
- Resolución de 200 tableros aleatorios.

### Ejecutar las pruebas

Desde la carpeta principal:

```bash
g++ -std=c++17 tests/prueba_tablero.cpp src/Tablero.cpp -o build/prueba_tablero

./build/prueba_tablero
```

Para probar el solucionador:

```bash
g++ -std=c++17 tests/prueba_solucionador.cpp src/Tablero.cpp src/Solucionador.cpp -o build/prueba_solucionador

./build/prueba_solucionador
```

## Autores

-Gael Cristopher Gomez Ramirez
-Jose Manuel Castillo Villalobos 

## Repositorio

https://github.com/GaelG101/Puzzle-8
