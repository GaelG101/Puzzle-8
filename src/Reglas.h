#pragma once

// Clase abstracta que define las reglas de dificultad.
// Permite aplicar abstraccion, herencia y polimorfismo.
class Reglas {
public:

    // Permite destruir correctamente objetos derivados.
    virtual ~Reglas() = default;

    // Devuelve la cantidad de movimientos de mezcla.
    virtual int mezcla() const = 0;

    // Calcula la puntuacion segun movimientos y pistas.
    virtual int puntos(int movimientos, int pistas) const = 0;
};

// Clase derivada que implementa las reglas del nivel facil.
class Facil : public Reglas {
public:

    // Establece 10 movimientos de mezcla.
    int mezcla() const override {
        return 10;
    }

    // Parte de 500 puntos y aplica penalizaciones.
    // La puntuacion minima es de 10 puntos.
    int puntos(int m, int p) const override {
        int n = 500 - 5 * m - 20 * p;
        return n > 10 ? n : 10;
    }
};

// Clase derivada que implementa las reglas del nivel dificil.
class Dificil : public Reglas {
public:

    // Establece 30 movimientos de mezcla.
    int mezcla() const override {
        return 30;
    }

    // Parte de 1000 puntos y aplica penalizaciones.
    // La puntuacion minima es de 10 puntos.
    int puntos(int m, int p) const override {
        int n = 1000 - 5 * m - 20 * p;
        return n > 10 ? n : 10;
    }
};