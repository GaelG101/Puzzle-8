#pragma once

#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <ctime>

// Datos de una victoria o del acumulado de un jugador.
struct Registro {
    std::string alias, fecha;
    long long puntos = 0;
};

// Administra el almacenamiento y la consulta de puntuaciones.
class Ranking {
public:

    // Guarda una victoria por linea, conservando el historial.
    bool guardar(const std::string& alias, int puntos) const {
        std::ofstream f("puntuaciones.txt", std::ios::app);

        std::time_t ahora = std::time(nullptr);
        char fecha[32] = {};

        auto t = std::localtime(&ahora);

        if (t)
            std::strftime(fecha, sizeof fecha, "%Y-%m-%d", t);

        f << alias << ' ' << puntos << ' ' << fecha << '\n';

        f.flush();

        return bool(f);
    }

    // Acumula por alias y ordena por puntuacion descendente.
    std::vector<Registro> leer() const {
        std::ifstream f("puntuaciones.txt");

        std::map<std::string, Registro> datos;

        Registro r;

        // Lee los registros y acumula los puntos de cada jugador.
        while (f >> r.alias >> r.puntos >> r.fecha) {
            auto& d = datos[r.alias];

            d.alias = r.alias;
            d.puntos += r.puntos;
            d.fecha = r.fecha;
        }

        // Transfiere los registros acumulados a un vector.
        std::vector<Registro> v;

        for (auto& par : datos)
            v.push_back(par.second);

        // Ordena de mayor a menor puntuacion.
        // En caso de empate, ordena alfabeticamente.
        std::sort(v.begin(), v.end(),
            [](const Registro& a, const Registro& b) {
                return a.puntos != b.puntos
                    ? a.puntos > b.puntos
                    : a.alias < b.alias;
            });

        return v;
    }
};