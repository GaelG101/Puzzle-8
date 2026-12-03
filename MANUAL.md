# Manual de usuario — Puzzle 8 Matrix Edition

## Instalación y ejecución

No necesitas modificar el código para instalar el juego. Necesitas conexión a Internet para descargar las herramientas, un compilador C++17, CMake 3.16 o superior y Raylib. Ejecuta los comandos en orden y espera a que cada uno termine sin errores.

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

## Modo manual
Escribe tu alias, elige nivel y pulsa JUGAR. Haz clic en una pieza adyacente al espacio vacio. H o PISTA solicita una sugerencia; R o NUEVA PARTIDA genera otra mezcla del mismo nivel. Ordena 1 a 8 con el espacio vacio al final. Al ganar se registra una sola puntuacion por partida. Facil mezcla 10 veces y parte de 500 puntos; dificil mezcla 30 veces y parte de 1000. Se descuentan 5 puntos por movimiento y 20 por pista exitosa, con minimo de 10 puntos.

## Modo inteligente
Selecciona EDITAR INICIO o EDITAR META y haz clic en las casillas para cambiar su valor. Cada tablero debe contener 0 a 8 exactamente una vez. Pulsa RESOLVER. Si las configuraciones son incompatibles, corrige los valores. Usa ANTERIOR/SIGUIENTE o las flechas para recorrer A*. No genera puntuacion.

## Ranking
En el menu elige RANKING. Se muestran alias, puntos acumulados y ultima fecha de registro, ordenados de mayor a menor. Usa los botones de paginacion. El historial se guarda en puntuaciones.txt en la carpeta desde la que se ejecuta el juego. Conserva ese archivo para mantener los resultados.

ESC o MENU permite volver al menu; SALIR cierra el juego.
