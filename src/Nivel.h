#ifndef NIVEL_H
#define NIVEL_H

#include "Tablero.h"
#include "Solucionador.h"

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
    Nivel();

    void nuevaPartida(int cantidadMezcla = 30);
    bool moverPieza(int fila, int columna);
    bool obtenerPista();

    const Tablero& obtenerTablero() const;
    int obtenerMovimientos() const;
    bool estaResuelto() const;

    bool tienePista() const;
    int obtenerPistaFila() const;
    int obtenerPistaColumna() const;
};

#endif