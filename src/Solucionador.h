#ifndef SOLUCIONADOR_H
#define SOLUCIONADOR_H

#include "Tablero.h"
#include <vector>

// Implementa el algoritmo A* con la heuristica de distancia Manhattan.
class Solucionador {
public:
    // Busca un camino desde 'inicio' hasta 'meta' sin pasar de 'alturaMaxima' movimientos.
    // Devuelve la lista de tableros (incluye inicio). Si no llega a la meta dentro de la
    // altura permitida, devuelve el camino al nodo mas cercano a la meta.
    // Devuelve un vector vacio si la meta no es alcanzable.
    std::vector<Tablero> buscarCamino(const Tablero& inicio, const Tablero& meta,
                                      int alturaMaxima) const;

    // Sugiere la siguiente jugada: devuelve en (fila, columna) la pieza que conviene mover.
    // Devuelve false si no hay jugada que sugerir.
    bool sugerirMovimiento(const Tablero& actual, const Tablero& meta,
                           int alturaMaxima, int& fila, int& columna) const;
};

#endif
