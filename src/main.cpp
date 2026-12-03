
#include "raylib.h"
#include "Nivel.h"
#include <string>
#include <vector>
#include <array>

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
    MODO_INTELIGENTE,
    CONFIGURAR_INTELIGENTE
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


// Dibuja un tablero editable para configurar el inicio o la meta.
// Al hacer clic en una casilla, su valor avanza de 0 a 8.
void dibujarTableroEditable(const std::array<int, 9>& valores, int xInicio, int yInicio) {
    const int tam = 72;
    for (int i = 0; i < 9; i++) {
        int fila = i / 3;
        int columna = i % 3;
        int x = xInicio + columna * (tam + 8);
        int y = yInicio + fila * (tam + 8);
        Rectangle rect = {(float)x, (float)y, (float)tam, (float)tam};
        int valor = valores[i];
        DrawRectangleRounded(rect, 0.12f, 8, valor == 0 ? FONDO : CASILLA);
        DrawRectangleRoundedLines(rect, 0.12f, 8, VERDE);
        if (valor != 0) {
            std::string numero = std::to_string(valor);
            int ancho = MeasureText(numero.c_str(), 30);
            DrawText(numero.c_str(), x + (tam - ancho) / 2, y + 18, 30, TEXTO);
        } else {
            DrawText("_", x + 27, y + 18, 30, TEXTO);
        }
    }
}

// Comprueba que los nueve valores sean distintos y estén entre 0 y 8.
bool configuracionValida(const std::array<int, 9>& valores) {
    bool vistos[9] = {false, false, false, false, false, false, false, false, false};
    for (int valor : valores) {
        if (valor < 0 || valor > 8 || vistos[valor]) return false;
        vistos[valor] = true;
    }
    return true;
}

void dibujarConfiguracionInteligente(const std::array<int, 9>& inicio,
                                     const std::array<int, 9>& meta,
                                     bool editarInicio, const std::string& mensaje) {
    dibujarTitulo();
    DrawText("CONFIGURAR MODO INTELIGENTE", 190, 135, 25, VERDE);
    DrawText("Haz clic en las casillas para cambiar su valor (0 = espacio vacio).",
             95, 180, 17, TEXTO);
    DrawText("TABLERO INICIAL", 175, 230, 20, VERDE);
    DrawText("TABLERO META", 555, 230, 20, VERDE);
    dibujarTableroEditable(inicio, 145, 270);
    dibujarTableroEditable(meta, 525, 270);

    DrawText(editarInicio ? "Editando: INICIO" : "Editando: META",
             345, 520, 18, TEXTO);
    DrawText("Selecciona que tablero quieres editar:", 275, 550, 16, TEXTO);
    dibujarBoton("EDITAR INICIO", {120, 590, 190, 45});
    dibujarBoton("EDITAR META", {355, 590, 190, 45});
    dibujarBoton("RESOLVER", {590, 590, 170, 45});
    dibujarBoton("MENU", {765, 590, 100, 45});
    if (!mensaje.empty()) DrawText(mensaje.c_str(), 120, 655, 17, VERDE);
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
    std::array<int, 9> tableroInicio = {1, 2, 3, 4, 5, 6, 7, 8, 0};
    std::array<int, 9> tableroMeta = {1, 2, 3, 4, 5, 6, 7, 8, 0};
    bool editarInicio = true;
    std::string mensajeConfiguracion;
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

        if (pantalla == CONFIGURAR_INTELIGENTE && IsKeyPressed(KEY_ESCAPE)) {
            pantalla = MENU;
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
                tableroInicio = {1, 2, 3, 4, 5, 6, 7, 8, 0};
                tableroMeta = {1, 2, 3, 4, 5, 6, 7, 8, 0};
                // Se parte de un tablero mezclado para que el usuario pueda editarlo.
                Tablero temporal;
                temporal.mezclar(12);
                for (int i = 0; i < 9; i++)
                    tableroInicio[i] = temporal.obtenerValor(i / 3, i % 3);
                mensajeConfiguracion.clear();
                editarInicio = true;
                pantalla = CONFIGURAR_INTELIGENTE;
            }

            if (CheckCollisionPointRec(mouse, {300, 370, 300, 55})) {
                pantalla = INSTRUCCIONES;
            }

            if (CheckCollisionPointRec(mouse, {300, 445, 300, 55})) {
                CloseWindow();
                return 0;
            }
        }

        // Edicion de los tableros inicial y meta del modo inteligente.
        if (pantalla == CONFIGURAR_INTELIGENTE &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            bool cambio = false;
            int xBase = editarInicio ? 145 : 525;
            for (int i = 0; i < 9; i++) {
                int fila = i / 3, columna = i % 3;
                Rectangle celda = {(float)(xBase + columna * 80),
                                   (float)(270 + fila * 80), 72, 72};
                if (CheckCollisionPointRec(mouse, celda)) {
                    std::array<int, 9>& valores = editarInicio ? tableroInicio : tableroMeta;
                    valores[i] = (valores[i] + 1) % 9;
                    mensajeConfiguracion = "Recuerda usar los valores 0 a 8 una sola vez.";
                    cambio = true;
                }
            }
            if (CheckCollisionPointRec(mouse, {120, 590, 190, 45})) editarInicio = true;
            if (CheckCollisionPointRec(mouse, {355, 590, 190, 45})) editarInicio = false;
            if (CheckCollisionPointRec(mouse, {765, 590, 100, 45})) pantalla = MENU;
            if (CheckCollisionPointRec(mouse, {590, 590, 170, 45})) {
                if (!configuracionValida(tableroInicio) ||
                    !configuracionValida(tableroMeta)) {
                    mensajeConfiguracion = "Error: cada tablero debe contener 0,1,2,3,4,5,6,7,8 una sola vez.";
                } else {
                    Tablero inicio(tableroInicio);
                    Tablero meta(tableroMeta);
                    if (!inicio.esResoluble(meta)) {
                        mensajeConfiguracion = "Estos tableros no tienen solucion entre si.";
                    } else {
                        solucionInteligente = solucionador.buscarCamino(inicio, meta, 50000);
                        pasoInteligente = 0;
                        if (solucionInteligente.empty())
                            mensajeConfiguracion = "No se encontro una solucion.";
                        else
                            pantalla = MODO_INTELIGENTE;
                    }
                }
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
        else if (pantalla == CONFIGURAR_INTELIGENTE) {
            dibujarConfiguracionInteligente(tableroInicio, tableroMeta,
                                            editarInicio, mensajeConfiguracion);
        }
        else if (pantalla == MODO_INTELIGENTE) {
            dibujarModoInteligente(solucionInteligente, pasoInteligente);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
