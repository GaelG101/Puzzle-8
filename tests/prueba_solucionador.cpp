
#include "../src/Solucionador.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(std::time(nullptr));

    Solucionador solucionador;
    Tablero meta;
    int fallos = 0;
    int maximoMovimientos = 0;

    // 200 tableros mezclados al azar: A* debe llegar a la meta en cada uno
    for (int i = 0; i < 200; i++) {
        Tablero t;
        t.mezclar(40);
        std::vector<Tablero> camino = solucionador.buscarCamino(t, meta, 40);

        // El camino debe empezar en t y terminar en la meta
        if (camino.empty() || !camino.front().esIgual(t) || !camino.back().esIgual(meta)) {
            fallos++;
            continue;
        }

        // Cada paso debe ser un movimiento legal del anterior
        for (size_t k = 1; k < camino.size(); k++) {
            bool legal = false;
            std::vector<Tablero> sucesores = camino[k - 1].generarSucesores();

            for (size_t s = 0; s < sucesores.size(); s++) {
                if (sucesores[s].esIgual(camino[k])) {
                    legal = true;
                }
            }

            if (!legal) {
                fallos++;
            }
        }

        if ((int)camino.size() - 1 > maximoMovimientos) {
            maximoMovimientos = (int)camino.size() - 1;
        }
    }

    // Un tablero imposible debe devolver un camino vacío
    Tablero imposible({2, 1, 3, 4, 5, 6, 7, 8, 0});
    bool imposibleBien = solucionador.buscarCamino(imposible, meta, 40).empty();

    std::cout << "A* fallos (esperado 0): " << fallos << "\n";
    std::cout << "Maximo de movimientos usados: " << maximoMovimientos << "\n";
    std::cout << "Tablero imposible detectado (esperado 1): " << imposibleBien << "\n";

    return 0;
}
