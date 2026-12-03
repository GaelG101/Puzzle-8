#ifndef NODO_H
#define NODO_H

#include "Tablero.h"

// Nodo del arbol de busqueda de A*.
// Guarda un estado del tablero, su costo g,
// su heuristica h y el indice de su padre.
class Nodo {
public:
    Tablero estado;  // Configuracion del tablero.
    int costoG;      // Movimientos desde el inicio.
    int heuristicaH; // Distancia Manhattan a la meta.
    int indicePadre; // Posicion del padre en el vector.

    // Inicializa el estado, los costos y el indice del padre.
    Nodo(const Tablero& estado, int costoG,
         int heuristicaH, int indicePadre)
        : estado(estado), costoG(costoG),
          heuristicaH(heuristicaH),
          indicePadre(indicePadre) {}

    // f(n) = g(n) + h(n): prioridad del nodo en la cola.
    int calcularF() const {
        return costoG + heuristicaH;
    }
};

#endif