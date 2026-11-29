#ifndef TIPOS_H
#define TIPOS_H

#include <cstddef>
#include <string>
#include <utility>

// Una palabra que propone el corrector, con su distancia y su frecuencia.
struct Sugerencia {
    std::string palabra;
    int distancia;
    std::size_t frecuencia;

    Sugerencia() : palabra(), distancia(0), frecuencia(0) {}

    Sugerencia(std::string p, int d = 0, std::size_t f = 0)
        : palabra(std::move(p)), distancia(d), frecuencia(f) {}
};

// Autocompletado: primero la palabra más usada.
inline bool masFrecuente(const Sugerencia& a, const Sugerencia& b) {
    if (a.frecuencia != b.frecuencia) return a.frecuencia > b.frecuencia;
    return a.palabra < b.palabra;
}

// Correcciones: primero la más parecida, luego la más usada.
inline bool mejorCorreccion(const Sugerencia& a, const Sugerencia& b) {
    if (a.distancia != b.distancia) return a.distancia < b.distancia;
    if (a.frecuencia != b.frecuencia) return a.frecuencia > b.frecuencia;
    return a.palabra < b.palabra;
}

#endif
