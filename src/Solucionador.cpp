#include "Solucionador.h"
#include "Nodo.h"
#include <algorithm>
#include <functional>
#include <queue>
#include <tuple>
#include <unordered_map>

// Implementacion del algoritmo A*.
// La cola de prioridad entrega el nodo con menor f(n).
// f(n) = g(n) + h(n).
std::vector<Tablero> Solucionador::buscarCamino(
    const Tablero& inicio,
    const Tablero& meta,
    int alturaMaxima
) const {

    std::vector<Tablero> camino;

    // Evita realizar busquedas en tableros imposibles.
    if (!inicio.esResoluble(meta))
        return camino;

    // Almacena todos los nodos descubiertos.
    std::vector<Nodo> nodos;

    // Cola de prioridad con tuplas (f, h, indice).
    // Los nodos con menor costo tienen mayor prioridad.
    typedef std::tuple<int, int, int> Entrada;

    std::priority_queue<
        Entrada,
        std::vector<Entrada>,
        std::greater<Entrada>
    > abierta;

    // Registra el mejor costo conocido de cada estado.
    // Evita explorar estados repetidos innecesariamente.
    std::unordered_map<std::string, int> mejorCosto;

    // Calcula la heuristica del tablero inicial.
    int h0 = inicio.calcularManhattan(meta);

    // Inserta el nodo raiz.
    nodos.push_back(Nodo(inicio, 0, h0, -1));
    abierta.push(Entrada(h0, h0, 0));

    mejorCosto[inicio.aClave()] = 0;

    // Indice del nodo mas cercano a la meta.
    int indiceMejor = 0;

    // Continua mientras existan estados por explorar.
    while (!abierta.empty()) {

        // Extrae el nodo con menor costo estimado.
        int indice = std::get<2>(abierta.top());
        abierta.pop();

        Nodo actual = nodos[indice];

        // Ignora entradas para las que ya existe un mejor camino.
        if (actual.costoG > mejorCosto[actual.estado.aClave()])
            continue;

        // Actualiza el nodo mas cercano a la meta.
        const Nodo& mejor = nodos[indiceMejor];

        if (actual.heuristicaH < mejor.heuristicaH ||
            (actual.heuristicaH == mejor.heuristicaH &&
             actual.costoG < mejor.costoG)) {

            indiceMejor = indice;
        }

        // Una heuristica igual a cero indica que se alcanzo la meta.
        if (actual.heuristicaH == 0) {
            indiceMejor = indice;
            break;
        }

        // Controla la profundidad maxima del arbol.
        if (actual.costoG >= alturaMaxima)
            continue;

        // Genera todos los movimientos legales del estado actual.
        std::vector<Tablero> sucesores =
            actual.estado.generarSucesores();

        // Analiza cada estado sucesor.
        for (size_t i = 0; i < sucesores.size(); i++) {

            int g = actual.costoG + 1;

            std::string clave = sucesores[i].aClave();

            std::unordered_map<std::string, int>::iterator it =
                mejorCosto.find(clave);

            // Registra estados nuevos o caminos con menor costo.
            if (it == mejorCosto.end() || g < it->second) {

                mejorCosto[clave] = g;

                int h = sucesores[i].calcularManhattan(meta);

                nodos.push_back(
                    Nodo(sucesores[i], g, h, indice)
                );

                abierta.push(
                    Entrada(g + h, h, (int)nodos.size() - 1)
                );
            }
        }
    }

    // Reconstruye el camino siguiendo los indices de los padres.
    for (int i = indiceMejor; i != -1; i = nodos[i].indicePadre) {
        camino.push_back(nodos[i].estado);
    }

    // Invierte el camino para mostrarlo desde el inicio.
    std::reverse(camino.begin(), camino.end());

    return camino;
}

// Obtiene la primera jugada del camino calculado por A*.
bool Solucionador::sugerirMovimiento(
    const Tablero& actual,
    const Tablero& meta,
    int alturaMaxima,
    int& fila,
    int& columna
) const {

    std::vector<Tablero> camino =
        buscarCamino(actual, meta, alturaMaxima);

    // Realiza un segundo intento con mayor profundidad.
    if (camino.size() < 2)
        camino = buscarCamino(actual, meta, 40);

    // No existe un movimiento que pueda sugerirse.
    if (camino.size() < 2)
        return false;

    // La nueva posicion del espacio vacio identifica
    // la pieza que debe moverse en el tablero actual.
    camino[1].obtenerPosicionVacio(fila, columna);

    return true;
}