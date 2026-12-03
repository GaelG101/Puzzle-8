#pragma once
// Interfaz de reglas: cada dificultad define sus propios parametros.
class Reglas {
public:
    virtual ~Reglas() = default;
    virtual int mezcla() const = 0;
    virtual int puntos(int movimientos, int pistas) const = 0;
};
class Facil : public Reglas {
public:
    int mezcla() const override { return 10; }
    int puntos(int m, int p) const override { int n=500-5*m-20*p; return n>10?n:10; }
};
class Dificil : public Reglas {
public:
    int mezcla() const override { return 30; }
    int puntos(int m, int p) const override { int n=1000-5*m-20*p; return n>10?n:10; }
};
