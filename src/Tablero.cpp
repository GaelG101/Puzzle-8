#include "Tablero.h"
#include <cstdlib>
#include <cmath>
#include <utility>

// Constructor por defecto.
// Inicializa el tablero con las piezas ordenadas.
Tablero::Tablero()
    : casillas{1, 2, 3, 4, 5, 6, 7, 8, 0} {}

// Constructor personalizado.
// Copia los nueve valores recibidos.
Tablero::Tablero(const std::array<int, 9>& valores)
    : casillas(valores) {}

// Devuelve la meta estandar del juego.
Tablero Tablero::metaPorDefecto() {
    return Tablero();
}

// Obtiene el valor de una casilla mediante su fila y columna.
int Tablero::obtenerValor(int fila, int columna) const {
    return casillas[fila * TAMANO + columna];
}

// Modifica el valor almacenado en una casilla.
void Tablero::asignarValor(int fila, int columna, int valor) {
    casillas[fila * TAMANO + columna] = valor;
}

// Intercambia una casilla con la que contiene el valor indicado.
void Tablero::intercambiarConValor(
    int fila, int columna, int valor
) {

    int destino = fila * TAMANO + columna;

    for (int i = 0; i < 9; i++) {

        if (casillas[i] == valor) {
            std::swap(casillas[i], casillas[destino]);
            return;
        }
    }
}

// Busca el espacio vacio y devuelve sus coordenadas.
void Tablero::obtenerPosicionVacio(
    int& fila, int& columna
) const {

    for (int i = 0; i < 9; i++) {

        if (casillas[i] == 0) {
            fila = i / TAMANO;
            columna = i % TAMANO;
            return;
        }
    }

    // Indica que no se encontro el espacio vacio.
    fila = columna = -1;
}

// Comprueba que una pieza este dentro del tablero
// y sea adyacente al espacio vacio.
bool Tablero::esMovible(int fila, int columna) const {

    if (fila < 0 || fila >= TAMANO ||
        columna < 0 || columna >= TAMANO)
        return false;

    int fv, cv;

    obtenerPosicionVacio(fv, cv);

    return std::abs(fila - fv) +
           std::abs(columna - cv) == 1;
}

// Intercambia una pieza con el espacio vacio.
bool Tablero::moverPieza(int fila, int columna) {

    // Rechaza movimientos que no cumplen las reglas.
    if (!esMovible(fila, columna))
        return false;

    int fv, cv;

    obtenerPosicionVacio(fv, cv);

    casillas[fv * TAMANO + cv] =
        casillas[fila * TAMANO + columna];

    casillas[fila * TAMANO + columna] = 0;

    return true;
}

// Genera un tablero nuevo por cada movimiento legal.
std::vector<Tablero> Tablero::generarSucesores() const {

    std::vector<Tablero> sucesores;

    int fv, cv;

    obtenerPosicionVacio(fv, cv);

    // Direcciones: arriba, abajo, izquierda y derecha.
    const int df[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    for (int d = 0; d < 4; d++) {

        int f = fv + df[d];
        int c = cv + dc[d];

        if (esMovible(f, c)) {

            // Crea una copia para no modificar el tablero original.
            Tablero copia(*this);

            copia.moverPieza(f, c);

            sucesores.push_back(copia);
        }
    }

    return sucesores;
}

// Calcula la suma de las distancias horizontales
// y verticales de cada ficha respecto a su posicion objetivo.
int Tablero::calcularManhattan(const Tablero& meta) const {

    int total = 0;

    for (int i = 0; i < 9; i++) {

        int valor = casillas[i];

        // El espacio vacio no participa en la heuristica.
        if (valor == 0)
            continue;

        int fa = i / TAMANO;
        int ca = i % TAMANO;

        // Busca la posicion de la ficha en la meta.
        for (int j = 0; j < 9; j++) {

            if (meta.casillas[j] == valor) {

                total += std::abs(fa - j / TAMANO) +
                         std::abs(ca - j % TAMANO);

                break;
            }
        }
    }

    return total;
}

// Compara los arreglos de dos tableros.
bool Tablero::esIgual(const Tablero& otro) const {
    return casillas == otro.casillas;
}

// Sobrecarga el operador == para comparar tableros.
bool Tablero::operator==(const Tablero& otro) const {
    return esIgual(otro);
}

// Verifica que el tablero contenga los numeros
// del 0 al 8 exactamente una vez.
bool Tablero::esValido() const {

    bool visto[9] = {false};

    for (int v : casillas) {

        if (v < 0 || v > 8 || visto[v])
            return false;

        visto[v] = true;
    }

    return true;
}

// Cuenta las inversiones presentes en el tablero.
// Una inversion ocurre cuando una ficha mayor
// aparece antes que una menor.
int Tablero::contarInversiones() const {

    int inversiones = 0;

    for (int i = 0; i < 9; i++) {

        for (int j = i + 1; j < 9; j++) {

            if (casillas[i] != 0 &&
                casillas[j] != 0 &&
                casillas[i] > casillas[j]) {

                inversiones++;
            }
        }
    }

    return inversiones;
}

// Determina si dos tableros validos son alcanzables entre si.
// En un tablero 3x3 deben tener la misma paridad de inversiones.
bool Tablero::esResoluble(const Tablero& meta) const {

    if (!esValido() || !meta.esValido())
        return false;

    return contarInversiones() % 2 ==
           meta.contarInversiones() % 2;
}

// Mezcla el tablero mediante movimientos legales aleatorios.
// Evita deshacer inmediatamente el movimiento anterior.
void Tablero::mezclar(int cantidadMovimientos) {

    int filaAnterior = -1;
    int colAnterior = -1;

    for (int k = 0; k < cantidadMovimientos; k++) {

        int fv, cv;

        obtenerPosicionVacio(fv, cv);

        // Almacena las coordenadas de los movimientos disponibles.
        std::vector<std::pair<int, int>> opciones;

        const int df[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        // Busca los movimientos legales.
        for (int d = 0; d < 4; d++) {

            int f = fv + df[d];
            int c = cv + dc[d];

            if (esMovible(f, c) &&
                !(f == filaAnterior && c == colAnterior)) {

                opciones.push_back({f, c});
            }
        }

        // Selecciona un movimiento al azar.
        auto elegida =
            opciones[std::rand() % opciones.size()];

        filaAnterior = fv;
        colAnterior = cv;

        moverPieza(elegida.first, elegida.second);
    }
}

// Convierte las nueve casillas en una cadena de texto.
// Se utiliza para identificar estados durante la busqueda A*.
std::string Tablero::aClave() const {

    std::string clave;

    for (int v : casillas)
        clave += char('0' + v);

    return clave;
}