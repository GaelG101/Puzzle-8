#include "Nivel.h"

// Inicializa el nivel y prepara una partida con la meta estandar.
Nivel::Nivel()
    : tablero(), meta(Tablero::metaPorDefecto()),
      movimientos(0), pistaActiva(false),
      pistaFila(-1), pistaColumna(-1) {
    nuevaPartida();
}

// Restaura la meta, mezcla las piezas y reinicia movimientos y pistas.
void Nivel::nuevaPartida(int cantidadMezcla) {
    tablero = meta;
    tablero.mezclar(cantidadMezcla);

    movimientos = 0;
    pistaActiva = false;
    pistaFila = -1;
    pistaColumna = -1;
}

// Intenta mover la pieza indicada; devuelve true si el movimiento es legal.
bool Nivel::moverPieza(int fila, int columna) {
    if (estaResuelto()) return false;

    if (tablero.moverPieza(fila, columna)) {
        movimientos++;
        pistaActiva = false;
        return true;
    }

    return false;
}

// Solicita a A* una jugada y guarda las coordenadas sugeridas.
bool Nivel::obtenerPista() {
    pistaActiva = solucionador.sugerirMovimiento(
        tablero, meta, 40, pistaFila, pistaColumna
    );

    return pistaActiva;
}

// Devuelve una referencia de solo lectura al tablero actual.
const Tablero& Nivel::obtenerTablero() const {
    return tablero;
}

// Devuelve el contador de movimientos realizados.
int Nivel::obtenerMovimientos() const {
    return movimientos;
}

// Comprueba si el tablero actual coincide con la meta.
bool Nivel::estaResuelto() const {
    return tablero.esIgual(meta);
}

// Indica si hay una pista activa.
bool Nivel::tienePista() const {
    return pistaActiva;
}

// Devuelve la fila de la pieza sugerida.
int Nivel::obtenerPistaFila() const {
    return pistaFila;
}

// Devuelve la columna de la pieza sugerida.
int Nivel::obtenerPistaColumna() const {
    return pistaColumna;
}