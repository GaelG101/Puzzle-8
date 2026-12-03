#include "../src/Tablero.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(std::time(nullptr));
    Tablero meta;
    Tablero ejemplo({1, 3, 6, 4, 2, 5, 7, 8, 0});
    std::cout << "Manhattan del ejemplo del PDF (esperado 4): "
              << ejemplo.calcularManhattan(meta) << "\n";

    int mal = 0;
    for (int i = 0; i < 1000; i++) {
        Tablero x;
        x.mezclar(40);
        if (!x.esResoluble(meta) || !x.esValido()) mal++;
    }
    std::cout << "Mezclas invalidas de 1000 (esperado 0): " << mal << "\n";
    return 0;
}
