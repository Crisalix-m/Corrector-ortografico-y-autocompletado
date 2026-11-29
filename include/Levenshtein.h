#ifndef LEVENSHTEIN_H
#define LEVENSHTEIN_H

#include <string>
#include <vector>

#include "tipos.h"

// Mide cuántas ediciones separan dos palabras y propone correcciones.
// d[i][j] es la distancia entre los primeros i y j caracteres.
class Levenshtein {
public:
    static constexpr int MAX_SUGERENCIAS = 5;
    static constexpr int DISTANCIA_MAXIMA = 2;

    // Matriz completa de distancias entre dos palabras.
    static std::vector<std::vector<int> > construirMatriz(const std::string& a,
                                                          const std::string& b);

    // Distancia mínima entre dos palabras.
    static int distancia(const std::string& a, const std::string& b);

    // Distancia que se corta cuando ya supera el límite.
    static int distanciaAcotada(const std::string& a, const std::string& b,
                                int limite);

    // Correcciones ordenadas por distancia; la palabra original no se propone.
    // A igual distancia se conserva el orden en que llegaron los candidatos.
    static std::vector<Sugerencia> sugerirConDistancia(
        const std::string& palabra,
        const std::vector<std::string>& candidatos,
        int maxSugerencias = MAX_SUGERENCIAS,
        int maxDistancia = DISTANCIA_MAXIMA);

    // Igual que la anterior, pero devuelve solo las palabras.
    static std::vector<std::string> sugerir(
        const std::string& palabra,
        const std::vector<std::string>& candidatos,
        int maxSugerencias = MAX_SUGERENCIAS,
        int maxDistancia = DISTANCIA_MAXIMA);
};

#endif
