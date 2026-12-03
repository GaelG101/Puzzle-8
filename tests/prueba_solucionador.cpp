
#include "../src/Solucionador.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Solucionador solucionador;
    Tablero meta;
    int fallos = 0;

    // Prueba 1: resolver un tablero que necesita dos movimientos.
    Tablero sencillo({1, 2, 3, 4, 5, 6, 0, 7, 8});

    std::vector<Tablero> camino =
        solucionador.buscarCamino(sencillo, meta, 40);

    if (!camino.empty() &&
        camino.front().esIgual(sencillo) &&
        camino.back().esIgual(meta) &&
        camino.size() == 3) {
        std::cout << "[OK] Encuentra el camino mas corto\n";
    } else {
        std::cout << "[ERROR] Encuentra el camino mas corto\n";
        fallos++;
    }

    // Prueba 2: respetar el limite de movimientos.
    camino = solucionador.buscarCamino(sencillo, meta, 1);

    if (!camino.empty() && camino.size() <= 2) {
        std::cout << "[OK] Respeta el limite de movimientos\n";
    } else {
        std::cout << "[ERROR] Respeta el limite de movimientos\n";
        fallos++;
    }

    // Prueba 3: detectar un tablero imposible.
    Tablero imposible({2, 1, 3, 4, 5, 6, 7, 8, 0});

    camino = solucionador.buscarCamino(imposible, meta, 40);

    if (camino.empty()) {
        std::cout << "[OK] Detecta tableros imposibles\n";
    } else {
        std::cout << "[ERROR] Detecta tableros imposibles\n";
        fallos++;
    }

    // Prueba 4: comprobar 200 tableros mezclados.
    int fallosAleatorios = 0;

    for (int i = 0; i < 200; i++) {
        Tablero tablero;
        tablero.mezclar(40);

        camino = solucionador.buscarCamino(tablero, meta, 40);

        if (camino.empty() ||
            !camino.front().esIgual(tablero) ||
            !camino.back().esIgual(meta)) {
            fallosAleatorios++;
            continue;
        }

        // Comprobar que cada movimiento sea legal.
        for (size_t k = 1; k < camino.size(); k++) {
            std::vector<Tablero> sucesores =
                camino[k - 1].generarSucesores();

            bool movimientoLegal = false;

            for (const Tablero& sucesor : sucesores) {
                if (sucesor.esIgual(camino[k])) {
                    movimientoLegal = true;
                    break;
                }
            }

            if (!movimientoLegal) {
                fallosAleatorios++;
                break;
            }
        }
    }

    if (fallosAleatorios == 0) {
        std::cout << "[OK] Resuelve 200 tableros aleatorios\n";
    } else {
        std::cout << "[ERROR] Fallos en tableros aleatorios: "
                  << fallosAleatorios << "\n";
        fallos++;
    }

    std::cout << "\nFallos totales: " << fallos << "\n";

    if (fallos == 0) {
        std::cout << "TODAS LAS PRUEBAS PASARON\n";
        return 0;
    }

    std::cout << "HAY PRUEBAS FALLIDAS\n";
    return 1;
}