# Manual de usuario — Puzzle 8 Matrix Edition

## Instalacion en macOS
Instala CMake y Raylib con Homebrew (`brew install cmake raylib`). Desde la carpeta del proyecto ejecuta `cmake -S . -B build`, `cmake --build build -j4` y `./build/puzzle8`.

## Modo manual
Escribe tu alias, elige nivel y pulsa JUGAR. Haz clic en una pieza adyacente al espacio vacio. H o PISTA solicita una sugerencia; R o NUEVA PARTIDA genera otra mezcla del mismo nivel. Ordena 1 a 8 con el espacio vacio al final. Al ganar se registra una sola puntuacion por partida. Facil mezcla 10 veces y parte de 500 puntos; dificil mezcla 30 veces y parte de 1000. Se descuentan 5 puntos por movimiento y 20 por pista exitosa, con minimo de 10 puntos.

## Modo inteligente
Selecciona EDITAR INICIO o EDITAR META y haz clic en las casillas para cambiar su valor. Cada tablero debe contener 0 a 8 exactamente una vez. Pulsa RESOLVER. Si las configuraciones son incompatibles, corrige los valores. Usa ANTERIOR/SIGUIENTE o las flechas para recorrer A*. No genera puntuacion.

## Ranking
En el menu elige RANKING. Se muestran alias, puntos acumulados y ultima fecha de registro, ordenados de mayor a menor. Usa los botones de paginacion. El historial se guarda en puntuaciones.txt en la carpeta desde la que se ejecuta el juego. Conserva ese archivo para mantener los resultados.

ESC o MENU permite volver al menu; SALIR cierra el juego.
