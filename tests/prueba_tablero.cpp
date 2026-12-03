#include "../src/Tablero.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    int fallos = 0;
    Tablero meta;

    // Prueba 1: distancia Manhattan
    Tablero ejemplo({1, 3, 6, 4, 2, 5, 7, 8, 0});

    if (ejemplo.calcularManhattan(meta) == 4) {
        std::cout << "[OK] Distancia Manhattan\n";
    } else {
        std::cout << "[ERROR] Distancia Manhattan\n";
        fallos++;
    }

    // Prueba 2: validez del tablero
    if (meta.esValido()) {
        std::cout << "[OK] Tablero valido\n";
    } else {
        std::cout << "[ERROR] Tablero valido\n";
        fallos++;
    }

    // Prueba 3: detectar un tablero invalido
    Tablero invalido({1, 1, 2, 3, 4, 5, 6, 7, 0});

    if (!invalido.esValido()) {
        std::cout << "[OK] Deteccion de tablero invalido\n";
    } else {
        std::cout << "[ERROR] Deteccion de tablero invalido\n";
        fallos++;
    }

    // Prueba 4: movimiento legal
    Tablero movimiento;
    if (movimiento.moverPieza(2, 1)) {
        std::cout << "[OK] Movimiento legal\n";
    } else {
        std::cout << "[ERROR] Movimiento legal\n";
        fallos++;
    }

    // Prueba 5: movimiento ilegal
    if (!meta.moverPieza(0, 0)) {
        std::cout << "[OK] Rechazo de movimiento ilegal\n";
    } else {
        std::cout << "[ERROR] Rechazo de movimiento ilegal\n";
        fallos++;
    }

    // Prueba 6: generar sucesores
    if (meta.generarSucesores().size() == 2) {
        std::cout << "[OK] Generacion de sucesores\n";
    } else {
        std::cout << "[ERROR] Generacion de sucesores\n";
        fallos++;
    }

    // Prueba 7: 1000 mezclas validas y resolubles
    int mezclasInvalidas = 0;

    for (int i = 0; i < 1000; i++) {
        Tablero tablero;
        tablero.mezclar(40);

        if (!tablero.esValido() || !tablero.esResoluble(meta)) {
            mezclasInvalidas++;
        }
    }

    if (mezclasInvalidas == 0) {
        std::cout << "[OK] 1000 mezclas validas y resolubles\n";
    } else {
        std::cout << "[ERROR] Se encontraron "
                  << mezclasInvalidas << " mezclas invalidas\n";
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