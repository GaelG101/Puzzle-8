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
- Dos niveles de dificultad.
- Modo inteligente con inicio y meta personalizados y solución paso a paso.
- Ranking con puntuaciones acumulables y efectos de sonido.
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
│   ├── Nivel.cpp
│   ├── Reglas.h
│   └── Ranking.h
│
├── tests/
│   ├── prueba_tablero.cpp
│   └── prueba_solucionador.cpp
│
├── CMakeLists.txt
├── .gitignore
├── MANUAL.md
└── README.md
```

## Descarga e instalación rápida

No necesitas instalar C++, Raylib, CMake ni Visual Studio Code para jugar con los ejecutables preparados.

1. Entra a [GitHub Releases — Puzzle-8](https://github.com/GaelG101/Puzzle-8/releases/latest).
2. En **Assets**, descarga el ZIP correspondiente a tu computadora (no el archivo Source code).
3. Descomprime el ZIP completo en una carpeta de tu equipo.
4. Abre el archivo indicado a continuación.

| Sistema | ZIP | Archivo para jugar |
|---|---|---|
| Windows 10/11 de 64 bits (x64) | `Puzzle8-Windows.zip` | `puzzle8.exe` |
| macOS Apple Silicon (M1, M2 y posteriores) | `Puzzle8-macOS-AppleSilicon.zip` | `Jugar.command` |

Si macOS bloquea la apertura por tratarse de un desarrollador no identificado, intenta abrir el archivo y revisa Ajustes del Sistema > Privacidad y seguridad > Abrir igualmente, si aparece esa opción y confías en el origen. No desactives las protecciones del sistema.

Conserva la carpeta extraída y el archivo `puntuaciones.txt` que genera el juego para mantener tu ranking local. No ejecutes el juego desde dentro del ZIP.

Si el repositorio es privado, inicia sesión en GitHub con una cuenta que tenga acceso.

La versión v1.0.2 se compiló y publicó correctamente mediante GitHub Actions. La ejecución de los ZIP en equipos de destino aún está pendiente de confirmación. No hay un ZIP para Mac Intel.

## Requisitos para compilar desde el código fuente

- Compilador compatible con C++17.
- CMake 3.16 o superior.
- Biblioteca Raylib instalada.

## Compilación desde el código fuente (desarrolladores)

Para compilar desde el código fuente necesitas conexión a Internet para descargar las herramientas, un compilador C++17, CMake 3.16 o superior y Raylib. Ejecuta los comandos en orden y espera a que cada uno termine sin errores.

### Opción A: macOS (Intel o Apple Silicon)

1. Abre Terminal (Aplicaciones > Utilidades > Terminal).
2. Instala las herramientas de desarrollo de Apple si aún no las tienes:

   ```bash
   xcode-select --install
   ```

   Si ya están instaladas, continúa. Si no tienes Homebrew, instálalo siguiendo las instrucciones de https://brew.sh/ y agrega Homebrew al PATH según las indicaciones del instalador.
3. Instala las dependencias:

   ```bash
   brew install cmake raylib git
   ```

4. Descarga el proyecto y entra en su carpeta:

   ```bash
   cd ~/Desktop
   git clone https://github.com/GaelG101/Puzzle-8.git
   cd Puzzle-8
   ```

   Si ya tienes el proyecto, no lo clones otra vez: entra en su carpeta existente con `cd`.
5. Configura, compila y abre el juego:

   ```bash
   cmake -S . -B build-mac -DCMAKE_PREFIX_PATH="$(brew --prefix raylib)"
   cmake --build build-mac -j4 && ./build-mac/puzzle8
   ```

   Debe aparecer el menú principal. Para volver a jugar posteriormente, abre Terminal, entra en la carpeta del proyecto y ejecuta `./build-mac/puzzle8`.

### Opción B: Windows 10/11 de 64 bits (MSYS2 UCRT64)

1. Descarga e instala MSYS2 desde https://www.msys2.org/ (ruta predeterminada: `C:\msys64`).
2. En el menú Inicio de Windows abre **MSYS2 UCRT64**. No uses la terminal MSYS, CMD ni PowerShell para los comandos de esta sección.
3. Actualiza MSYS2:

   ```bash
   pacman -Syu
   ```

   Si solicita cerrar la terminal, vuelve a abrir MSYS2 UCRT64 y ejecuta `pacman -Syu` otra vez. Acepta las confirmaciones con Y cuando corresponda.
4. Instala el compilador, CMake, Ninja, Raylib y Git:

   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-raylib git
   ```

5. Descarga el proyecto:

   ```bash
   cd ~
   git clone https://github.com/GaelG101/Puzzle-8.git
   cd Puzzle-8
   ```

   Si ya descargaste el ZIP, extráelo y entra en la carpeta que contiene `CMakeLists.txt` (por ejemplo, `cd "/c/Users/TU_USUARIO/Downloads/Puzzle-8"`, sustituyendo TU_USUARIO y la ruta por los reales).
6. Configura y compila:

   ```bash
   cmake -S . -B build-windows -G Ninja -DCMAKE_PREFIX_PATH=/ucrt64
   cmake --build build-windows
   ```

7. Abre el juego desde la misma terminal:

   ```bash
   ./build-windows/puzzle8.exe
   ```

   Para volver a jugar, abre MSYS2 UCRT64, entra en la carpeta del proyecto y ejecuta el mismo comando. Usa esta terminal para que Windows encuentre las bibliotecas DLL necesarias.

### Problemas frecuentes

| Problema | Solución |
|---|---|
| `cmake: command not found` | Instala CMake y abre la terminal indicada para tu sistema. |
| CMake no encuentra Raylib | Instala Raylib con el gestor de paquetes indicado y repite la configuración. |
| No encuentra `CMakeLists.txt` | Entra en la carpeta principal del proyecto antes de compilar. |
| No encuentra `src/main.cpp` | Verifica que el archivo se llame exactamente `main.cpp`, no `main (1).cpp`. |
| Error de DLL en Windows | Ejecuta desde MSYS2 UCRT64 y verifica que instalaste las dependencias UCRT64. |
| Error de caché de CMake | Usa una carpeta de compilación nueva; no reutilices la de otro sistema operativo. |

La carpeta `build-mac` o `build-windows` contiene los archivos generados; no es necesario subirla a GitHub. El archivo `puntuaciones.txt` se guarda en el directorio desde el que se inicia el juego. Ejecuta siempre desde la carpeta principal para conservar el mismo ranking.

> Nota: el procedimiento de Windows está preparado para el CMakeLists.txt del proyecto, pero no ha sido probado en un equipo Windows.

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
mkdir -p build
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

## Modos y puntuaciones

En modo manual escribe un alias (hasta 16 letras ASCII, numeros o guion bajo), elige FACIL (10 movimientos de mezcla) o DIFICIL (30) y pulsa JUGAR. Las mezclas no garantizan una distancia optima igual al numero de movimientos de mezcla. Cada victoria otorga un minimo de 10 puntos: base 500 o 1000 respectivamente, menos 5 por movimiento y 20 por pista exitosa. R reinicia sin guardar una derrota. El ranking acumula victorias por alias exacto y muestra la fecha del ultimo registro. El archivo puntuaciones.txt se crea en el directorio de ejecucion. El modo inteligente no otorga puntos: edita inicio y meta, pulsa RESOLVER y recorre la ruta con las flechas o botones. El programa valida numeros y paridad. ESC vuelve al menu. Los movimientos manuales tienen un efecto sonoro generado en memoria.

Reglas es una interfaz abstracta; Facil y Dificil implementan sus metodos virtuales. Ranking encapsula persistencia, utiliza map para acumular y vector para ordenar. A* utiliza priority_queue, vector de nodos y unordered_map de costos.
