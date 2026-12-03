#include "Solucionador.h"
#include "Nodo.h"
#include <algorithm>
#include <functional>
#include <queue>
#include <tuple>
#include <unordered_map>

// A*: la cola de prioridad siempre entrega el nodo con menor f(n) = g(n) + h(n).
std::vector<Tablero> Solucionador::buscarCamino(const Tablero& inicio, const Tablero& meta,
                                                int alturaMaxima) const {
    std::vector<Tablero> camino;
    if (!inicio.esResoluble(meta)) return camino; // evita buscar en tableros imposibles

    // Todos los nodos descubiertos (el arbol de busqueda).
    std::vector<Nodo> nodos;
    // Cola de prioridad con tuplas (f, h, indice); la de menor f sale primero.
    typedef std::tuple<int, int, int> Entrada;
    std::priority_queue<Entrada, std::vector<Entrada>, std::greater<Entrada>> abierta;
    // Mejor g conocido por estado (evita explorar estados repetidos).
    std::unordered_map<std::string, int> mejorCosto;

    int h0 = inicio.calcularManhattan(meta);
    nodos.push_back(Nodo(inicio, 0, h0, -1));
    abierta.push(Entrada(h0, h0, 0));
    mejorCosto[inicio.aClave()] = 0;
    int indiceMejor = 0; // nodo mas cercano a la meta visto hasta ahora

    while (!abierta.empty()) {
        int indice = std::get<2>(abierta.top());
        abierta.pop();
        Nodo actual = nodos[indice]; // copia: el vector puede crecer despues

        // Ignora entradas viejas (ya se encontro un camino mejor a ese estado).
        if (actual.costoG > mejorCosto[actual.estado.aClave()]) continue;

        // Actualiza el nodo mas cercano a la meta.
        const Nodo& mejor = nodos[indiceMejor];
        if (actual.heuristicaH < mejor.heuristicaH ||
            (actual.heuristicaH == mejor.heuristicaH && actual.costoG < mejor.costoG)) {
            indiceMejor = indice;
        }

        // h = 0 significa que el tablero es igual a la meta.
        if (actual.heuristicaH == 0) {
            indiceMejor = indice;
            break;
        }

        // Control de la altura del arbol.
        if (actual.costoG >= alturaMaxima) continue;

        // Expansion: genera los sucesores (movimientos legales).
        std::vector<Tablero> sucesores = actual.estado.generarSucesores();
        for (size_t i = 0; i < sucesores.size(); i++) {
            int g = actual.costoG + 1;
            std::string clave = sucesores[i].aClave();
            std::unordered_map<std::string, int>::iterator it = mejorCosto.find(clave);
            if (it == mejorCosto.end() || g < it->second) {
                mejorCosto[clave] = g;
                int h = sucesores[i].calcularManhattan(meta);
                nodos.push_back(Nodo(sucesores[i], g, h, indice));
                abierta.push(Entrada(g + h, h, (int)nodos.size() - 1));
            }
        }
    }

    // Reconstruye el camino siguiendo los padres desde el mejor nodo.
    for (int i = indiceMejor; i != -1; i = nodos[i].indicePadre) {
        camino.push_back(nodos[i].estado);
    }
    std::reverse(camino.begin(), camino.end());
    return camino;
}

// La pieza a mover es la que ocupa, en el tablero actual, el lugar donde queda el
// espacio vacio despues del primer paso del camino.
bool Solucionador::sugerirMovimiento(const Tablero& actual, const Tablero& meta,
                                     int alturaMaxima, int& fila, int& columna) const {
    std::vector<Tablero> camino = buscarCamino(actual, meta, alturaMaxima);
    if (camino.size() < 2) camino = buscarCamino(actual, meta, 40); // segundo intento
    if (camino.size() < 2) return false;
    camino[1].obtenerPosicionVacio(fila, columna);
    return true;
}