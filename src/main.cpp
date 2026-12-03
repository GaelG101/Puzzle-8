#include "raylib.h"
#include "Nivel.h"

#include <cstdlib>
#include <ctime>

const int ANCHO = 700;
const int ALTO = 600;

const int TAM_CASILLA = 100;
const int INICIO_X = 200;
const int INICIO_Y = 150;

void dibujarTablero(const Nivel& nivel) {
    const Tablero& tablero = nivel.obtenerTablero();

    for (int fila = 0; fila < 3; fila++) {
        for (int columna = 0; columna < 3; columna++) {
            int x = INICIO_X + columna * TAM_CASILLA;
            int y = INICIO_Y + fila * TAM_CASILLA;

            int valor = tablero.obtenerValor(fila, columna);

            Color color = LIGHTGRAY;

            if (valor == 0) {
                color = RAYWHITE;
            }

            if (nivel.tienePista() &&
                fila == nivel.obtenerPistaFila() &&
                columna == nivel.obtenerPistaColumna()) {
                color = GOLD;
            }

            DrawRectangle(x, y, TAM_CASILLA, TAM_CASILLA, color);

            DrawRectangleLines(
                x, y, TAM_CASILLA, TAM_CASILLA, DARKGRAY
            );

            if (valor != 0) {
                DrawText(
                    TextFormat("%d", valor),
                    x + 38,
                    y + 30,
                    40,
                    DARKGRAY
                );
            }
        }
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    InitWindow(ANCHO, ALTO, "8-Puzzle");
    SetTargetFPS(60);

    Nivel nivel;

    while (!WindowShouldClose()) {

        // Nueva partida.
        if (IsKeyPressed(KEY_R)) {
            nivel.nuevaPartida(30);
        }

        // Solicitar una pista.
        if (IsKeyPressed(KEY_H) && !nivel.estaResuelto()) {
            nivel.obtenerPista();
        }

        // Detectar clic sobre una casilla.
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();

            int columna = (int)(mouse.x - INICIO_X) / TAM_CASILLA;
            int fila = (int)(mouse.y - INICIO_Y) / TAM_CASILLA;

            bool dentroTablero =
                mouse.x >= INICIO_X &&
                mouse.x < INICIO_X + 3 * TAM_CASILLA &&
                mouse.y >= INICIO_Y &&
                mouse.y < INICIO_Y + 3 * TAM_CASILLA;

            if (dentroTablero) {
                nivel.moverPieza(fila, columna);
            }
        }

        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawText("8-PUZZLE", 260, 35, 40, DARKBLUE);

        DrawText(
            TextFormat("Movimientos: %d", nivel.obtenerMovimientos()),
            250, 95, 25, DARKGRAY
        );

        dibujarTablero(nivel);

        DrawText("R - Nueva partida", 200, 485, 20, DARKGRAY);
        DrawText("H - Solicitar pista", 200, 515, 20, DARKGRAY);

        if (nivel.estaResuelto()) {
            DrawText(
                "FELICIDADES! PUZZLE RESUELTO",
                120, 550, 25, GREEN
            );
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}