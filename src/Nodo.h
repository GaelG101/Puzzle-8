#ifndef NODO_H
#define NODO_H

#include "Tablero.h"

// Nodo del arbol de busqueda de A*.
// Guarda un estado del tablero, su costo g, su heuristica h y el indice de su padre.
class Nodo {
public:
    Tablero estado;  // configuracion del tablero
    int costoG;      // g(n): movimientos desde el inicio
    int heuristicaH; // h(n): distancia Manhattan a la meta
    int indicePadre; // posicion del nodo padre en el vector (-1 si es la raiz)

    Nodo(const Tablero& estado, int costoG, int heuristicaH, int indicePadre)
        : estado(estado), costoG(costoG), heuristicaH(heuristicaH), indicePadre(indicePadre) {}

    // f(n) = g(n) + h(n): prioridad del nodo en la cola.
    int calcularF() const { return costoG + heuristicaH; }
};

#endif