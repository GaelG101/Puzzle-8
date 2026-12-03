#ifndef SOLUCIONADOR_H
#define SOLUCIONADOR_H

#include "Tablero.h"
#include <vector>

// Implementa el algoritmo A* con la distancia Manhattan.
class Solucionador {
public:

    // Busca un camino desde el inicio hasta la meta.
    // Limita la profundidad mediante alturaMaxima.
    // Si no alcanza la meta, devuelve el camino al nodo mas cercano.
    // Devuelve un vector vacio si la meta no es alcanzable.
    std::vector<Tablero> buscarCamino(
        const Tablero& inicio,
        const Tablero& meta,
        int alturaMaxima
    ) const;

    // Sugiere la siguiente jugada mediante A*.
    // Devuelve por referencia la fila y columna de la pieza.
    // Devuelve false si no existe una jugada que sugerir.
    bool sugerirMovimiento(
        const Tablero& actual,
        const Tablero& meta,
        int alturaMaxima,
        int& fila,
        int& columna
    ) const;
};

#endif