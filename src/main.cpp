
#include "raylib.h"
#include "Nivel.h"
#include <string>
#include <vector>
#include <array>
#include "Reglas.h"
#include "Ranking.h"
#include <cstdlib>
#include <ctime>
#include <cmath>

// Constantes globales de presentacion: dimensiones fijas compartidas por las funciones de dibujo.
const int ANCHO = 900;
const int ALTO = 720;

const int TAM_CASILLA = 115;
const int INICIO_X = 165;
const int INICIO_Y = 175;

// Paleta constante de colores de la interfaz; no almacena estado mutable.
const Color FONDO = {5, 10, 5, 255};
const Color PANEL = {0, 25, 8, 255};
const Color VERDE = {0, 255, 65, 255};
const Color VERDE_OSCURO = {0, 143, 17, 255};
const Color TEXTO = {180, 255, 190, 255};
const Color CASILLA = {0, 45, 12, 255};

// Estados de navegacion de la interfaz.
enum Pantalla {
    MENU,
    INSTRUCCIONES,
    JUEGO,
    MODO_INTELIGENTE,
    CONFIGURAR_INTELIGENTE,
    CONFIGURAR_MANUAL, RANKING
};

// Dibuja un boton, resalta el cursor y detecta el clic izquierdo.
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

// Dibuja el titulo y subtitulo del juego.
void dibujarTitulo() {
    DrawText("PUZZLE 8", 165, 45, 48, VERDE);
    DrawText("MATRIX EDITION", 170, 100, 20, TEXTO);
}

// Presenta las opciones de navegacion del menu principal.
void dibujarMenu() {
    dibujarTitulo();

    DrawText("SYSTEM READY", 350, 175, 20, VERDE_OSCURO);

    dibujarBoton("MODO MANUAL", {300, 220, 300, 55});
    dibujarBoton("MODO INTELIGENTE", {300, 295, 300, 55});
    dibujarBoton("INSTRUCCIONES", {300, 370, 300, 55});
    dibujarBoton("RANKING", {300, 445, 300, 55});
    dibujarBoton("SALIR", {300, 510, 300, 50});

    DrawText("WELCOME TO THE MATRIX", 300, 570, 20, VERDE);
    DrawText("PUZZLE 8 - PROYECTO C++", 330, 665, 14, TEXTO);
}

// Muestra las reglas y controles basicos al jugador.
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

// Dibuja el tablero manual y resalta la pista cuando esta activa.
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

// Representa un estado del tablero durante el recorrido de A*.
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

// Presenta los tableros inicial y meta, los controles de edicion y los avisos.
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

// Muestra el estado correspondiente al paso seleccionado y los controles del recorrido.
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

// Dibuja la partida manual, los controles y el aviso de victoria.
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

// Inicializa los recursos, procesa entradas y dibuja la pantalla activa hasta salir.
int main() {
    InitWindow(ANCHO, ALTO, "PUZZLE 8 - MATRIX EDITION");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    // Genera un tono breve en memoria para los movimientos validos.
    InitAudioDevice();
    short muestras[2205];
    for(int i=0;i<2205;i++) muestras[i]=static_cast<short>(6000*std::sin(6.2831853*660*i/22050)*(1.0-i/2205.0));
    Wave onda={2205,22050,16,1,muestras};
    Sound sonido{};
    bool audio=IsAudioDeviceReady();
    if(audio) sonido=LoadSoundFromWave(onda);
    // Seleccion polimorfica de reglas y estado local de puntuaciones.
    Facil facil; Dificil dificil; const Reglas* reglas=&facil;
    Ranking ranking; std::string alias; int pistas=0; bool guardado=false;
    std::string aviso; size_t pagina=0;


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
        const Pantalla anterior = pantalla;

        // Controles del teclado
        if (anterior == MENU && IsKeyPressed(KEY_ENTER)) {
            pantalla = CONFIGURAR_MANUAL;
        }

        if (anterior == MODO_INTELIGENTE) {
            if (IsKeyPressed(KEY_RIGHT) && pasoInteligente + 1 < solucionInteligente.size())
                pasoInteligente++;
            if (IsKeyPressed(KEY_LEFT) && pasoInteligente > 0)
                pasoInteligente--;
            if (IsKeyPressed(KEY_ESCAPE)) pantalla = MENU;
        }

        if (anterior == CONFIGURAR_INTELIGENTE && IsKeyPressed(KEY_ESCAPE)) {
            pantalla = MENU;
        }

        if (anterior == INSTRUCCIONES && IsKeyPressed(KEY_ESCAPE)) {
            pantalla = MENU;
        }

        if (anterior == JUEGO) {
            if (IsKeyPressed(KEY_R)) {
                nivel.nuevaPartida(reglas->mezcla()); pistas=0; guardado=false; aviso.clear();
            }

            if (IsKeyPressed(KEY_H)) {
                if (!nivel.estaResuelto() && nivel.obtenerPista()) pistas++;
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
                            if(nivel.moverPieza(fila, columna) && audio) PlaySound(sonido);
                        }
                    }
                }
            }

            // Botones de la pantalla de juego
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (CheckCollisionPointRec(mouse, {590, 230, 230, 55})) {
                    nivel.nuevaPartida(reglas->mezcla()); pistas=0; guardado=false; aviso.clear();
                }

                if (CheckCollisionPointRec(mouse, {590, 305, 230, 55})) {
                    if (!nivel.estaResuelto() && nivel.obtenerPista()) pistas++;
                }

                if (CheckCollisionPointRec(mouse, {590, 495, 230, 45})) {
                    pantalla = MENU;
                }
            }
        }

        // Botones del menú
        if (anterior == MENU &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            if (CheckCollisionPointRec(mouse, {300, 220, 300, 55})) {
                pantalla = CONFIGURAR_MANUAL;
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
                pantalla = RANKING; pagina=0;
            }
        }

        if (anterior == MENU && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse,{300,510,300,50})) break;
        // Captura un alias valido y permite seleccionar la dificultad.
        if (anterior == CONFIGURAR_MANUAL) {
            int c; while((c=GetCharPressed())!=0) if(alias.size()<16 && ((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_')) alias+=char(c);
            if(IsKeyPressed(KEY_BACKSPACE)&&!alias.empty()) alias.pop_back();
            if(IsKeyPressed(KEY_ESCAPE)) pantalla=MENU;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if(CheckCollisionPointRec(mouse,{100,350,300,55})) reglas=&facil;
                if(CheckCollisionPointRec(mouse,{500,350,300,55})) reglas=&dificil;
                if(CheckCollisionPointRec(mouse,{300,480,300,55})&&!alias.empty()) { nivel.nuevaPartida(reglas->mezcla()); pistas=0; guardado=false; aviso.clear(); pantalla=JUEGO; }
                if(CheckCollisionPointRec(mouse,{300,570,300,55})) pantalla=MENU;
            }
        }
        // Registra una sola puntuacion por victoria.
        if(anterior==JUEGO && nivel.estaResuelto() && !guardado) {
            int puntos=reglas->puntos(nivel.obtenerMovimientos(),pistas);
            guardado=true; aviso=ranking.guardar(alias,puntos)?"Puntos ganados: "+std::to_string(puntos):"Error al guardar puntuacion";
        }
        // Controla la navegacion por paginas del ranking.
        if(anterior==RANKING) {
            if(IsKeyPressed(KEY_ESCAPE)) pantalla=MENU;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if(CheckCollisionPointRec(mouse,{300,620,300,50})) pantalla=MENU;
                if(CheckCollisionPointRec(mouse,{100,550,200,45})&&pagina>0) --pagina;
                if(CheckCollisionPointRec(mouse,{600,550,200,45})&&(pagina+1)*8<ranking.leer().size()) ++pagina;
            }
        }
        // Edicion de los tableros inicial y meta del modo inteligente.
        if (anterior == CONFIGURAR_INTELIGENTE &&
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
                        solucionInteligente = solucionador.buscarCamino(inicio, meta, 40);
                        pasoInteligente = 0;
                        if (solucionInteligente.empty() || !solucionInteligente.back().esIgual(meta))
                            mensajeConfiguracion = "No se encontro una solucion.";
                        else
                            pantalla = MODO_INTELIGENTE;
                    }
                }
            }
        }

        // Controles para recorrer la solucion del modo inteligente.
        if (anterior == MODO_INTELIGENTE &&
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
        if (anterior == INSTRUCCIONES &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            if (CheckCollisionPointRec(mouse, {300, 555, 300, 55})) {
                pantalla = MENU;
            }
        }

        // Dibuja la pantalla activa despues de procesar las entradas.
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
            DrawText((alias + (reglas==&facil?" | FACIL":" | DIFICIL")).c_str(),165,135,18,TEXTO);
            DrawText(("Pistas: "+std::to_string(pistas)).c_str(),600,415,16,TEXTO);
            DrawText(aviso.c_str(),165,605,20,VERDE);
        }
        else if (pantalla == CONFIGURAR_MANUAL) {
            dibujarTitulo(); DrawText("ALIAS (letras, numeros o _)",220,180,24,VERDE);
            DrawRectangleLines(220,230,460,55,VERDE); DrawText(alias.c_str(),235,245,25,TEXTO);
            dibujarBoton("FACIL - 10 MEZCLAS",{100,350,300,55}); dibujarBoton("DIFICIL - 30 MEZCLAS",{500,350,300,55});
            DrawText(reglas==&facil?"Nivel elegido: FACIL":"Nivel elegido: DIFICIL",300,430,20,VERDE);
            dibujarBoton("JUGAR",{300,480,300,55}); dibujarBoton("MENU",{300,570,300,55});
        }
        else if (pantalla == RANKING) {
            dibujarTitulo(); DrawText("RANKING ACUMULADO",280,145,28,VERDE);
            DrawText("POS.   ALIAS",100,205,20,VERDE); DrawText("PUNTOS",470,205,20,VERDE); DrawText("ULTIMA FECHA",650,205,20,VERDE);
            auto filas=ranking.leer();
            for(size_t i=pagina*8;i<filas.size()&&i<(pagina+1)*8;i++) { int y=245+int(i%8)*35; DrawText(std::to_string(i+1).c_str(),100,y,20,TEXTO); DrawText(filas[i].alias.c_str(),170,y,20,TEXTO); DrawText(std::to_string(filas[i].puntos).c_str(),470,y,20,TEXTO); DrawText(filas[i].fecha.c_str(),650,y,20,TEXTO); }
            if(filas.empty()) DrawText("Todavia no hay victorias registradas",200,300,22,TEXTO);
            dibujarBoton("ANTERIOR",{100,550,200,45}); dibujarBoton("SIGUIENTE",{600,550,200,45}); dibujarBoton("MENU",{300,620,300,50});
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

    // Libera los recursos de audio antes de cerrar la ventana.
    if(audio) { UnloadSound(sonido); CloseAudioDevice(); }
    CloseWindow();
    return 0;
}
