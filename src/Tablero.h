#ifndef TABLERO_H
#define TABLERO_H

#include <array>
#include <string>
#include <vector>

// Representa un estado del Puzzle-8 mediante una cuadricula 3x3.
// El numero cero representa el espacio vacio.
class Tablero {
public:

    static const int TAMANO = 3;

    // Constructor que inicializa el tablero en la meta estandar.
    Tablero();

    // Constructor que recibe los nueve valores del tablero.
    explicit Tablero(const std::array<int, 9>& valores);

    // Crea la configuracion objetivo estandar.
    static Tablero metaPorDefecto();

    // Consulta el valor de una casilla.
    int obtenerValor(int fila, int columna) const;

    // Asigna un valor a una casilla.
    void asignarValor(int fila, int columna, int valor);

    // Intercambia una casilla con la que contiene el valor indicado.
    void intercambiarConValor(int fila, int columna, int valor);

    // Localiza el espacio vacio.
    void obtenerPosicionVacio(int& fila, int& columna) const;

    // Realiza un movimiento si cumple las reglas del juego.
    bool moverPieza(int fila, int columna);

    // Comprueba si una pieza puede desplazarse.
    bool esMovible(int fila, int columna) const;

    // Genera los tableros resultantes de cada movimiento legal.
    std::vector<Tablero> generarSucesores() const;

    // Calcula la distancia Manhattan respecto a la meta.
    int calcularManhattan(const Tablero& meta) const;

    // Comprueba si dos tableros son iguales.
    bool esIgual(const Tablero& otro) const;

    // Verifica que los numeros del 0 al 8 aparezcan una sola vez.
    bool esValido() const;

    // Determina si es posible alcanzar la meta.
    bool esResoluble(const Tablero& meta) const;

    // Mezcla el tablero mediante movimientos legales aleatorios.
    void mezclar(int cantidadMovimientos);

    // Convierte el tablero en una clave de texto.
    std::string aClave() const;

    // Sobrecarga del operador de igualdad.
    bool operator==(const Tablero& otro) const;

private:

    // Arreglo que almacena las nueve casillas fila por fila.
    std::array<int, 9> casillas;

    // Cuenta los pares de fichas fuera de orden, ignorando el cero.
    int contarInversiones() const;
};

#endif