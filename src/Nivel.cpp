#include "Nivel.h"

Nivel::Nivel()
    : tablero(), meta(Tablero::metaPorDefecto()),
      movimientos(0), pistaActiva(false),
      pistaFila(-1), pistaColumna(-1) {
    nuevaPartida();
}

void Nivel::nuevaPartida(int cantidadMezcla) {
    tablero = meta;
    tablero.mezclar(cantidadMezcla);

    movimientos = 0;
    pistaActiva = false;
    pistaFila = -1;
    pistaColumna = -1;
}

bool Nivel::moverPieza(int fila, int columna) {
    if (estaResuelto()) return false;

    if (tablero.moverPieza(fila, columna)) {
        movimientos++;
        pistaActiva = false;
        return true;
    }

    return false;
}

bool Nivel::obtenerPista() {
    pistaActiva = solucionador.sugerirMovimiento(
        tablero, meta, 40, pistaFila, pistaColumna
    );

    return pistaActiva;
}

const Tablero& Nivel::obtenerTablero() const {
    return tablero;
}

int Nivel::obtenerMovimientos() const {
    return movimientos;
}

bool Nivel::estaResuelto() const {
    return tablero.esIgual(meta);
}

bool Nivel::tienePista() const {
    return pistaActiva;
}

int Nivel::obtenerPistaFila() const {
    return pistaFila;
}

int Nivel::obtenerPistaColumna() const {
    return pistaColumna;
}