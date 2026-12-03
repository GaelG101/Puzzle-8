#include "Tablero.h"
#include <cstdlib>
#include <cmath>
#include <utility>

// Constructor por defecto: deja el tablero en la meta estandar.
Tablero::Tablero() : casillas{1, 2, 3, 4, 5, 6, 7, 8, 0} {}

// Constructor con valores: copia los 9 valores recibidos.
Tablero::Tablero(const std::array<int, 9>& valores) : casillas(valores) {}

// Meta por defecto del juego.
Tablero Tablero::metaPorDefecto() { return Tablero(); }

// Devuelve el valor de una casilla.
int Tablero::obtenerValor(int fila, int columna) const {
    return casillas[fila * TAMANO + columna];
}

// Cambia el valor de una casilla.
void Tablero::asignarValor(int fila, int columna, int valor) {
    casillas[fila * TAMANO + columna] = valor;
}

// Pone 'valor' en la casilla indicada, intercambiandolo con donde estaba antes.
void Tablero::intercambiarConValor(int fila, int columna, int valor) {
    int destino = fila * TAMANO + columna;
    for (int i = 0; i < 9; i++) {
        if (casillas[i] == valor) {
            std::swap(casillas[i], casillas[destino]);
            return;
        }
    }
}

// Busca el 0 y devuelve su posicion por referencia.
void Tablero::obtenerPosicionVacio(int& fila, int& columna) const {
    for (int i = 0; i < 9; i++) {
        if (casillas[i] == 0) {
            fila = i / TAMANO;
            columna = i % TAMANO;
            return;
        }
    }
    fila = columna = -1;
}

// Una pieza se puede mover si esta a distancia 1 (arriba, abajo, izq. o der.) del vacio.
bool Tablero::esMovible(int fila, int columna) const {
    if (fila < 0 || fila >= TAMANO || columna < 0 || columna >= TAMANO) return false;
    int fv, cv;
    obtenerPosicionVacio(fv, cv);
    return std::abs(fila - fv) + std::abs(columna - cv) == 1;
}

// Intercambia la pieza con el vacio si el movimiento es legal.
bool Tablero::moverPieza(int fila, int columna) {
    if (!esMovible(fila, columna)) return false;
    int fv, cv;
    obtenerPosicionVacio(fv, cv);
    casillas[fv * TAMANO + cv] = casillas[fila * TAMANO + columna];
    casillas[fila * TAMANO + columna] = 0;
    return true;
}

// Genera un nuevo tablero por cada movimiento legal del vacio.
std::vector<Tablero> Tablero::generarSucesores() const {
    std::vector<Tablero> sucesores;
    int fv, cv;
    obtenerPosicionVacio(fv, cv);
    const int df[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int f = fv + df[d], c = cv + dc[d];
        if (esMovible(f, c)) {
            Tablero copia(*this);
            copia.moverPieza(f, c);
            sucesores.push_back(copia);
        }
    }
    return sucesores;
}

// Suma |fila actual - fila meta| + |col actual - col meta| de cada pieza (sin el vacio).
int Tablero::calcularManhattan(const Tablero& meta) const {
    int total = 0;
    for (int i = 0; i < 9; i++) {
        int valor = casillas[i];
        if (valor == 0) continue;
        int fa = i / TAMANO, ca = i % TAMANO;
        for (int j = 0; j < 9; j++) {
            if (meta.casillas[j] == valor) {
                total += std::abs(fa - j / TAMANO) + std::abs(ca - j % TAMANO);
                break;
            }
        }
    }
    return total;
}

// Compara este tablero con otro.
bool Tablero::esIgual(const Tablero& otro) const { return casillas == otro.casillas; }

bool Tablero::operator==(const Tablero& otro) const { return esIgual(otro); }

// Verifica que esten los numeros 0..8 exactamente una vez.
bool Tablero::esValido() const {
    bool visto[9] = {false};
    for (int v : casillas) {
        if (v < 0 || v > 8 || visto[v]) return false;
        visto[v] = true;
    }
    return true;
}

// Cuenta parejas (a antes de b) con a > b, ignorando el 0.
int Tablero::contarInversiones() const {
    int inversiones = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 9; j++) {
            if (casillas[i] != 0 && casillas[j] != 0 && casillas[i] > casillas[j]) inversiones++;
        }
    }
    return inversiones;
}

// En un tablero 3x3, dos estados son alcanzables entre si solo si la paridad
// de sus inversiones es la misma.
bool Tablero::esResoluble(const Tablero& meta) const {
    if (!esValido() || !meta.esValido()) return false;
    return contarInversiones() % 2 == meta.contarInversiones() % 2;
}

// Hace movimientos legales al azar (evitando deshacer el anterior).
void Tablero::mezclar(int cantidadMovimientos) {
    int filaAnterior = -1, colAnterior = -1;
    for (int k = 0; k < cantidadMovimientos; k++) {
        int fv, cv;
        obtenerPosicionVacio(fv, cv);
        std::vector<std::pair<int, int>> opciones;
        const int df[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int f = fv + df[d], c = cv + dc[d];
            if (esMovible(f, c) && !(f == filaAnterior && c == colAnterior))
                opciones.push_back({f, c});
        }
        auto elegida = opciones[std::rand() % opciones.size()];
        filaAnterior = fv;
        colAnterior = cv;
        moverPieza(elegida.first, elegida.second);
    }
}

// Convierte el estado en texto, por ejemplo "123456780".
std::string Tablero::aClave() const {
    std::string clave;
    for (int v : casillas) clave += char('0' + v);
    return clave;
}