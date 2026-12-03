#ifndef NIVEL_H
#define NIVEL_H

#include "Tablero.h"
#include "Solucionador.h"

// Administra el estado y las acciones de una partida manual.
class Nivel {
private:
    Tablero tablero;
    Tablero meta;
    Solucionador solucionador;
    int movimientos;
    bool pistaActiva;
    int pistaFila;
    int pistaColumna;

public:
    // Inicializa el nivel y prepara una partida con la meta estandar.
    Nivel();

    // Restaura la meta, mezcla las piezas y reinicia movimientos y pistas.
    void nuevaPartida(int cantidadMezcla = 30);

    // Intenta mover la pieza indicada; devuelve true si el movimiento es legal.
    bool moverPieza(int fila, int columna);

    // Solicita a A* una jugada y guarda las coordenadas sugeridas.
    bool obtenerPista();

    // Devuelve una referencia de solo lectura al tablero actual.
    const Tablero& obtenerTablero() const;

    // Devuelve el contador de movimientos realizados.
    int obtenerMovimientos() const;

    // Comprueba si el tablero actual coincide con la meta.
    bool estaResuelto() const;

    // Indica si hay una pista activa.
    bool tienePista() const;

    // Devuelve la fila de la pieza sugerida.
    int obtenerPistaFila() const;

    // Devuelve la columna de la pieza sugerida.
    int obtenerPistaColumna() const;
};

#endif