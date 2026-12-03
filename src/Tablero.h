#ifndef TABLERO_H
#define TABLERO_H

#include <array>
#include <string>
#include <vector>

// Representa un estado del 8-puzzle: una cuadricula de 3x3.
// El valor 0 representa el espacio vacio.
class Tablero {
public:
    static const int TAMANO = 3;

    Tablero();                                        // meta por defecto
    explicit Tablero(const std::array<int, 9>& valores);
    static Tablero metaPorDefecto();

    int obtenerValor(int fila, int columna) const;
    void asignarValor(int fila, int columna, int valor);
    void intercambiarConValor(int fila, int columna, int valor);
    void obtenerPosicionVacio(int& fila, int& columna) const;

    bool moverPieza(int fila, int columna);
    bool esMovible(int fila, int columna) const;
    std::vector<Tablero> generarSucesores() const;

    int calcularManhattan(const Tablero& meta) const;
    bool esIgual(const Tablero& otro) const;
    bool esValido() const;
    bool esResoluble(const Tablero& meta) const;
    void mezclar(int cantidadMovimientos);
    std::string aClave() const;

    bool operator==(const Tablero& otro) const;

private:
    std::array<int, 9> casillas; // guardadas fila por fila
    int contarInversiones() const;
};

#endif