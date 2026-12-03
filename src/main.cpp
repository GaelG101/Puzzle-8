#include "raylib.h"
#include "Nivel.h"
#include <string>

const int ANCHO = 900;
const int ALTO = 720;

const int TAM_CASILLA = 115;
const int INICIO_X = 165;
const int INICIO_Y = 175;

const Color FONDO = {15, 12, 35, 255};
const Color PANEL = {29, 23, 58, 255};
const Color NEON_AZUL = {0, 220, 255, 255};
const Color NEON_ROSA = {255, 50, 160, 255};
const Color NEON_VERDE = {60, 255, 150, 255};
const Color TEXTO = {240, 240, 255, 255};
const Color CASILLA = {48, 39, 85, 255};

bool dibujarBoton(const char* texto, Rectangle rectangulo, Color color) {
    Vector2 mouse = GetMousePosition();
    bool encima = CheckCollisionPointRec(mouse, rectangulo);

    DrawRectangleRounded(
        rectangulo,
        0.2f,
        12,
        encima ? color : PANEL
    );

    DrawRectangleRoundedLines(
        rectangulo,
        0.2f,
        12,
        color
    );

    int anchoTexto = MeasureText(texto, 20);

    DrawText(
        texto,
        rectangulo.x + (rectangulo.width - anchoTexto) / 2,
        rectangulo.y + 15,
        20,
        TEXTO
    );

    return encima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void dibujarTablero(const Nivel& nivel) {
    const Tablero& tablero = nivel.obtenerTablero();

    Vector2 mouse = GetMousePosition();

    for (int fila = 0; fila < 3; fila++) {
        for (int columna = 0; columna < 3; columna++) {
            int x = INICIO_X + columna * TAM_CASILLA;
            int y = INICIO_Y + fila * TAM_CASILLA;

            Rectangle rect = {
                (float)x,
                (float)y,
                (float)TAM_CASILLA - 8,
                (float)TAM_CASILLA - 8
            };

            int valor = tablero.obtenerValor(fila, columna);

            bool encima = CheckCollisionPointRec(mouse, rect);

            Color color = CASILLA;
            Color borde = NEON_AZUL;

            if (valor == 0) {
                color = FONDO;
                borde = PANEL;
            }

            if (nivel.tienePista() &&
                fila == nivel.obtenerPistaFila() &&
                columna == nivel.obtenerPistaColumna()) {
                borde = NEON_VERDE;
                color = {25, 75, 65, 255};
            }

            if (encima && valor != 0) {
                color = {75, 55, 115, 255};
                borde = NEON_ROSA;
            }

            DrawRectangleRounded(
                rect,
                0.15f,
                10,
                color
            );

            DrawRectangleRoundedLines(
                rect,
                0.15f,
                10,
                borde
            );

            if (valor != 0) {
                std::string numero = std::to_string(valor);
                int anchoTexto = MeasureText(numero.c_str(), 42);

                DrawText(
                    numero.c_str(),
                    x + (TAM_CASILLA - 8 - anchoTexto) / 2,
                    y + 27,
                    42,
                    TEXTO
                );
            }
        }
    }
}

int main() {
    InitWindow(ANCHO, ALTO, "PUZZLE 8 - ARCADE");
    SetTargetFPS(60);

    Nivel nivel;
    nivel.nuevaPartida(30);

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();

        // Reiniciar partida
        if (IsKeyPressed(KEY_R)) {
            nivel.nuevaPartida(30);
        }

        // Solicitar pista
        if (IsKeyPressed(KEY_H)) {
            nivel.obtenerPista();
        }

        // Botones
        if (dibujarBoton(
            "NUEVA PARTIDA",
            {590, 220, 230, 55},
            NEON_AZUL
        )) {
            nivel.nuevaPartida(30);
        }

        if (dibujarBoton(
            "PISTA",
            {590, 295, 230, 55},
            NEON_VERDE
        )) {
            nivel.obtenerPista();
        }

        // Movimiento con el mouse
        if (!nivel.estaResuelto() &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            for (int fila = 0; fila < 3; fila++) {
                for (int columna = 0; columna < 3; columna++) {
                    int x = INICIO_X + columna * TAM_CASILLA;
                    int y = INICIO_Y + fila * TAM_CASILLA;

                    Rectangle rect = {
                        (float)x,
                        (float)y,
                        (float)TAM_CASILLA - 8,
                        (float)TAM_CASILLA - 8
                    };

                    if (CheckCollisionPointRec(mouse, rect)) {
                        nivel.moverPieza(fila, columna);
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(FONDO);

        // Titulo
        DrawText("PUZZLE 8", 165, 45, 48, NEON_AZUL);
        DrawText("ARCADE EDITION", 170, 100, 20, NEON_ROSA);

        // Tablero
        dibujarTablero(nivel);

        // Panel lateral
        DrawRectangleRounded(
            {570, 155, 270, 400},
            0.08f,
            10,
            PANEL
        );

        DrawRectangleRoundedLines(
            {570, 155, 270, 400},
            0.08f,
            10,
            NEON_AZUL
        );

        DrawText("CONTROLES", 610, 180, 24, NEON_ROSA);

        DrawText("Movimientos:", 600, 390, 20, TEXTO);

        std::string movimientos =
            std::to_string(nivel.obtenerMovimientos());

        DrawText(
            movimientos.c_str(),
            755,
            390,
            24,
            NEON_AZUL
        );

        DrawText("R - Reiniciar", 600, 440, 18, TEXTO);
        DrawText("H - Pedir pista", 600, 470, 18, TEXTO);

        // Mensaje de victoria
        if (nivel.estaResuelto()) {
            DrawRectangleRounded(
                {165, 535, 345, 55},
                0.2f,
                10,
                {20, 75, 55, 255}
            );

            DrawRectangleRoundedLines(
                {165, 535, 345, 55},
                0.2f,
                10,
                NEON_VERDE
            );

            DrawText(
                "¡FELICIDADES! GANASTE",
                185,
                553,
                20,
                NEON_VERDE
            );
        }

        // Pie de pantalla
        DrawText(
            "ORDENA LOS NUMEROS DEL 1 AL 8",
            230,
            650,
            20,
            TEXTO
        );

        DrawText(
            "PUZZLE 8 - PROYECTO C++",
            330,
            685,
            14,
            NEON_ROSA
        );

        EndDrawing();
    }

    CloseWindow();

    return 0;
}