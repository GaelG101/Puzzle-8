# Manual de usuario — Puzzle 8 Matrix Edition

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

Para compilar o modificar el código, consulta el [README](README.md).

## Modo manual
Escribe tu alias, elige nivel y pulsa JUGAR. Haz clic en una pieza adyacente al espacio vacio. H o PISTA solicita una sugerencia; R o NUEVA PARTIDA genera otra mezcla del mismo nivel. Ordena 1 a 8 con el espacio vacio al final. Al ganar se registra una sola puntuacion por partida. Facil mezcla 10 veces y parte de 500 puntos; dificil mezcla 30 veces y parte de 1000. Se descuentan 5 puntos por movimiento y 20 por pista exitosa, con minimo de 10 puntos.

## Modo inteligente
Selecciona EDITAR INICIO o EDITAR META y haz clic en las casillas para cambiar su valor. Cada tablero debe contener 0 a 8 exactamente una vez. Pulsa RESOLVER. Si las configuraciones son incompatibles, corrige los valores. Usa ANTERIOR/SIGUIENTE o las flechas para recorrer A*. No genera puntuacion.

## Ranking
En el menu elige RANKING. Se muestran alias, puntos acumulados y ultima fecha de registro, ordenados de mayor a menor. Usa los botones de paginacion. El historial se guarda en puntuaciones.txt en la carpeta desde la que se ejecuta el juego. Conserva ese archivo para mantener los resultados.

ESC o MENU permite volver al menu; SALIR cierra el juego.
