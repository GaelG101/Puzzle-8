
#include "raylib.h"
#include "Nivel.h"
#include <string>
#include <vector>

const int ANCHO = 900;
const int ALTO = 720;

const int TAM_CASILLA = 115;
const int INICIO_X = 165;
const int INICIO_Y = 175;

const Color FONDO = {5, 10, 5, 255};
const Color PANEL = {0, 25, 8, 255};
const Color VERDE = {0, 255, 65, 255};
const Color VERDE_OSCURO = {0, 143, 17, 255};
const Color TEXTO = {180, 255, 190, 255};
const Color CASILLA = {0, 45, 12, 255};

enum Pantalla {
    MENU,
    INSTRUCCIONES,
    JUEGO,
    MODO_INTELIGENTE
};

bool dibujarBoton(const char* texto, Rectangle rectangulo) {
    Vector2 mouse = GetMousePosition();

    bool encima = CheckCollisionPointRec(mouse, rectangulo);

    DrawRectangleRounded(
        rectangulo,
        0.2f,
        12,
        encima ? VERDE_OSCURO : PANEL
    );

    DrawRectangleRoundedLines(
        rectangulo,
        0.2f,
        12,
        VERDE
    );

    int anchoTexto = MeasureText(texto, 22);

    DrawText(
        texto,
        rectangulo.x + (rectangulo.width - anchoTexto) / 2,
        rectangulo.y + 16,
        22,
        TEXTO
    );

    return encima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void dibujarTitulo() {
    DrawText("PUZZLE 8", 165, 45, 48, VERDE);
    DrawText("MATRIX EDITION", 170, 100, 20, TEXTO);
}

void dibujarMenu() {
    dibujarTitulo();

    DrawText("SYSTEM READY", 350, 175, 20, VERDE_OSCURO);

    dibujarBoton("MODO MANUAL", {300, 220, 300, 55});
    dibujarBoton("MODO INTELIGENTE", {300, 295, 300, 55});
    dibujarBoton("INSTRUCCIONES", {300, 370, 300, 55});
    dibujarBoton("SALIR", {300, 445, 300, 55});

    DrawText("WELCOME TO THE MATRIX", 300, 570, 20, VERDE);
    DrawText("PUZZLE 8 - PROYECTO C++", 330, 665, 14, TEXTO);
}

void dibujarInstrucciones() {
    dibujarTitulo();

    DrawRectangleRounded(
        {150, 175, 600, 350},
        0.05f,
        10,
        PANEL
    );

    DrawRectangleRoundedLines(
        {150, 175, 600, 350},
        0.05f,
        10,
        VERDE
    );

    DrawText("INSTRUCCIONES", 320, 205, 28, VERDE);

    DrawText("1. Ordena los numeros del 1 al 8.", 200, 275, 20, TEXTO);
    DrawText("2. Usa el mouse para mover las piezas.", 200, 325, 20, TEXTO);
    DrawText("3. Presiona H para obtener una pista.", 200, 375, 20, TEXTO);
    DrawText("4. Presiona R para reiniciar la partida.", 200, 425, 20, TEXTO);
    DrawText("5. Completa el tablero para ganar.", 200, 475, 20, TEXTO);

    dibujarBoton("VOLVER AL MENU", {300, 555, 300, 55});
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

            Color color = valor == 0 ? FONDO : CASILLA;
            Color borde = valor == 0 ? PANEL : VERDE;

            if (nivel.tienePista() &&
                fila == nivel.obtenerPistaFila() &&
                columna == nivel.obtenerPistaColumna()) {
                borde = VERDE_OSCURO;
                color = {0, 75, 20, 255};
            }

            if (encima && valor != 0) {
                color = VERDE_OSCURO;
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

void dibujarTableroEstado(const Tablero& tablero) {
    for (int fila = 0; fila < 3; fila++) {
        for (int columna = 0; columna < 3; columna++) {
            int x = INICIO_X + columna * TAM_CASILLA;
            int y = INICIO_Y + fila * TAM_CASILLA;
            Rectangle rect = {(float)x, (float)y,
                              (float)TAM_CASILLA - 8,
                              (float)TAM_CASILLA - 8};
            int valor = tablero.obtenerValor(fila, columna);
            DrawRectangleRounded(rect, 0.15f, 10,
                                 valor == 0 ? FONDO : CASILLA);
            DrawRectangleRoundedLines(rect, 0.15f, 10, VERDE);
            if (valor != 0) {
                std::string numero = std::to_string(valor);
                int anchoTexto = MeasureText(numero.c_str(), 42);
                DrawText(numero.c_str(),
                         x + (TAM_CASILLA - 8 - anchoTexto) / 2,
                         y + 27, 42, TEXTO);
            }
        }
    }
}

void dibujarModoInteligente(const std::vector<Tablero>& solucion,
                            size_t paso) {
    dibujarTitulo();
    DrawText("MODO INTELIGENTE - SOLUCION A*", 165, 135, 22, VERDE);

    if (solucion.empty()) {
        DrawText("No se encontro una solucion para este tablero.",
                 165, 250, 20, TEXTO);
        return;
    }

    dibujarTableroEstado(solucion[paso]);

    DrawRectangleRounded({570, 155, 270, 400}, 0.08f, 10, PANEL);
    DrawRectangleRoundedLines({570, 155, 270, 400}, 0.08f, 10, VERDE);
    DrawText("RECORRIDO A*", 610, 180, 23, VERDE);

    std::string textoPaso = "Paso: " + std::to_string(paso) +
                            " / " + std::to_string(solucion.size() - 1);
    DrawText(textoPaso.c_str(), 600, 235, 20, TEXTO);

    if (paso == solucion.size() - 1) {
        DrawText("META ALCANZADA", 600, 285, 18, VERDE);
    }

    dibujarBoton("ANTERIOR", {590, 350, 230, 48});
    dibujarBoton("SIGUIENTE", {590, 415, 230, 48});
    dibujarBoton("MENU", {590, 495, 230, 45});

    DrawText("Usa las flechas o los botones", 175, 550, 18, TEXTO);
    DrawText("para recorrer la solucion.", 175, 578, 18, TEXTO);
}

void dibujarJuego(const Nivel& nivel) {
    dibujarTitulo();
    dibujarTablero(nivel);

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
        VERDE
    );

    DrawText("CONTROLES", 610, 180, 24, VERDE);

    DrawText("Movimientos:", 600, 390, 20, TEXTO);

    std::string movimientos =
        std::to_string(nivel.obtenerMovimientos());

    DrawText(
        movimientos.c_str(),
        755,
        390,
        24,
        VERDE
    );

    DrawText("R - Reiniciar", 600, 440, 18, TEXTO);
    DrawText("H - Pedir pista", 600, 470, 18, TEXTO);

    if (dibujarBoton("NUEVA PARTIDA", {590, 230, 230, 55})) {
        // La partida se reinicia en main
    }

    if (dibujarBoton("PISTA", {590, 305, 230, 55})) {
        // La pista se solicita en main
    }

    if (dibujarBoton("MENU", {590, 495, 230, 45})) {
        // Se regresa al menú en main
    }

    if (nivel.estaResuelto()) {
        DrawRectangleRounded(
            {165, 535, 345, 55},
            0.2f,
            10,
            PANEL
        );

        DrawRectangleRoundedLines(
            {165, 535, 345, 55},
            0.2f,
            10,
            VERDE
        );

        DrawText(
            "¡FELICIDADES! GANASTE",
            185,
            553,
            20,
            VERDE
        );
    }

    DrawText(
        "ORDENA LOS NUMEROS DEL 1 AL 8",
        230,
        650,
        20,
        TEXTO
    );
}

int main() {
    InitWindow(ANCHO, ALTO, "PUZZLE 8 - MATRIX EDITION");
    SetTargetFPS(60);

    Nivel nivel;
    Solucionador solucionador;
    std::vector<Tablero> solucionInteligente;
    size_t pasoInteligente = 0;
    Pantalla pantalla = MENU;

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();

        // Controles del teclado
        if (pantalla == MENU && IsKeyPressed(KEY_ENTER)) {
            nivel.nuevaPartida(30);
            pantalla = JUEGO;
        }

        if (pantalla == MODO_INTELIGENTE) {
            if (IsKeyPressed(KEY_RIGHT) && pasoInteligente + 1 < solucionInteligente.size())
                pasoInteligente++;
            if (IsKeyPressed(KEY_LEFT) && pasoInteligente > 0)
                pasoInteligente--;
            if (IsKeyPressed(KEY_ESCAPE)) pantalla = MENU;
        }

        if (pantalla == INSTRUCCIONES && IsKeyPressed(KEY_ESCAPE)) {
            pantalla = MENU;
        }

        if (pantalla == JUEGO) {
            if (IsKeyPressed(KEY_R)) {
                nivel.nuevaPartida(30);
            }

            if (IsKeyPressed(KEY_H)) {
                nivel.obtenerPista();
            }

            if (IsKeyPressed(KEY_ESCAPE)) {
                pantalla = MENU;
            }

            // Movimiento de piezas con el mouse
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

            // Botones de la pantalla de juego
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (CheckCollisionPointRec(mouse, {590, 230, 230, 55})) {
                    nivel.nuevaPartida(30);
                }

                if (CheckCollisionPointRec(mouse, {590, 305, 230, 55})) {
                    nivel.obtenerPista();
                }

                if (CheckCollisionPointRec(mouse, {590, 495, 230, 45})) {
                    pantalla = MENU;
                }
            }
        }

        // Botones del menú
        if (pantalla == MENU &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            if (CheckCollisionPointRec(mouse, {300, 220, 300, 55})) {
                nivel.nuevaPartida(30);
                pantalla = JUEGO;
            }

            if (CheckCollisionPointRec(mouse, {300, 295, 300, 55})) {
                nivel.nuevaPartida(12);
                Tablero meta = Tablero::metaPorDefecto();
                solucionInteligente = solucionador.buscarCamino(
                    nivel.obtenerTablero(), meta, 40
                );
                pasoInteligente = 0;
                pantalla = MODO_INTELIGENTE;
            }

            if (CheckCollisionPointRec(mouse, {300, 370, 300, 55})) {
                pantalla = INSTRUCCIONES;
            }

            if (CheckCollisionPointRec(mouse, {300, 445, 300, 55})) {
                CloseWindow();
                return 0;
            }
        }

        // Controles para recorrer la solucion del modo inteligente.
        if (pantalla == MODO_INTELIGENTE &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, {590, 350, 230, 48}) && pasoInteligente > 0)
                pasoInteligente--;
            if (CheckCollisionPointRec(mouse, {590, 415, 230, 48}) &&
                pasoInteligente + 1 < solucionInteligente.size())
                pasoInteligente++;
            if (CheckCollisionPointRec(mouse, {590, 495, 230, 45}))
                pantalla = MENU;
        }

        // Boton de volver desde instrucciones
        if (pantalla == INSTRUCCIONES &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            if (CheckCollisionPointRec(mouse, {300, 555, 300, 55})) {
                pantalla = MENU;
            }
        }

        BeginDrawing();
        ClearBackground(FONDO);

        if (pantalla == MENU) {
            dibujarMenu();
        }
        else if (pantalla == INSTRUCCIONES) {
            dibujarInstrucciones();
        }
        else if (pantalla == JUEGO) {
            dibujarJuego(nivel);
        }
        else if (pantalla == MODO_INTELIGENTE) {
            dibujarModoInteligente(solucionInteligente, pasoInteligente);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
