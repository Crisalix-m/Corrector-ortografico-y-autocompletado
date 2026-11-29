#include "Levenshtein.h"

#include <algorithm>
#include <cstdlib>

#include "Normalizador.h"

namespace {

int minimo3(int a, int b, int c) {
    return std::min(a, std::min(b, c));
}

// Calcula la distancia con dos filas y corta cuando supera el limite.
int distanciaAcotadaPuntos(const std::vector<char32_t>& x,
                           const std::vector<char32_t>& y, int limite) {
    const int m = static_cast<int>(x.size());
    const int n = static_cast<int>(y.size());
    if (std::abs(m - n) > limite) return limite + 1;

    std::vector<int> anterior(n + 1), actual(n + 1);
    for (int j = 0; j <= n; ++j) anterior[j] = j;

    for (int i = 1; i <= m; ++i) {
        actual[0] = i;
        int minimoFila = actual[0];
        for (int j = 1; j <= n; ++j) {
            int costo = (x[i - 1] == y[j - 1]) ? 0 : 1;
            actual[j] = minimo3(anterior[j] + 1,        // Borra una letra.
                                actual[j - 1] + 1,      // Agrega una letra.
                                anterior[j - 1] + costo);  // Cambia una letra.
            minimoFila = std::min(minimoFila, actual[j]);
        }
        if (minimoFila > limite) return limite + 1;
        std::swap(anterior, actual);
    }
    return anterior[n] > limite ? limite + 1 : anterior[n];
}

}

std::vector<std::vector<int>> Levenshtein::construirMatriz(const std::string& a,
                                                           const std::string& b) {
    const std::vector<char32_t> x = Normalizador::decodificarUTF8(a);
    const std::vector<char32_t> y = Normalizador::decodificarUTF8(b);
    const std::size_t m = x.size();
    const std::size_t n = y.size();

    std::vector<std::vector<int>> d(m + 1, std::vector<int>(n + 1, 0));

    // Inicializa el costo de borrar cada prefijo.
    for (std::size_t i = 0; i <= m; ++i) d[i][0] = static_cast<int>(i);
    for (std::size_t j = 0; j <= n; ++j) d[0][j] = static_cast<int>(j);

    for (std::size_t i = 1; i <= m; ++i) {
        for (std::size_t j = 1; j <= n; ++j) {
            int costo = (x[i - 1] == y[j - 1]) ? 0 : 1;
            d[i][j] = minimo3(d[i - 1][j] + 1,           // Borra una letra.
                              d[i][j - 1] + 1,           // Agrega una letra.
                              d[i - 1][j - 1] + costo);  // Cambia una letra.
        }
    }
    return d;
}

int Levenshtein::distancia(const std::string& a, const std::string& b) {
    return construirMatriz(a, b).back().back();
}

int Levenshtein::distanciaAcotada(const std::string& a, const std::string& b,
                                  int limite) {
    if (limite < 0) limite = 0;
    return distanciaAcotadaPuntos(Normalizador::decodificarUTF8(a),
                                  Normalizador::decodificarUTF8(b), limite);
}

// Compara la palabra con cada candidato y devuelve los mas parecidos.
std::vector<Sugerencia> Levenshtein::sugerirConDistancia(
    const std::string& palabra, const std::vector<std::string>& candidatos,
    int maxSugerencias, int maxDistancia) {
    std::vector<Sugerencia> resultado;
    if (maxSugerencias <= 0 || maxDistancia < 1) return resultado;

    const std::vector<char32_t> objetivo = Normalizador::decodificarUTF8(palabra);
    for (const std::string& candidato : candidatos) {
        const int d = distanciaAcotadaPuntos(
            objetivo, Normalizador::decodificarUTF8(candidato), maxDistancia);
        if (d >= 1 && d <= maxDistancia) {
            resultado.push_back(Sugerencia{candidato, d});
        }
    }

    std::stable_sort(resultado.begin(), resultado.end(),
                     [](const Sugerencia& a, const Sugerencia& b) {
                         return a.distancia < b.distancia;
                     });
    const std::size_t limite = static_cast<std::size_t>(maxSugerencias);
    if (resultado.size() > limite) resultado.resize(limite);
    return resultado;
}

// Devuelve solo las palabras de las sugerencias.
std::vector<std::string> Levenshtein::sugerir(
    const std::string& palabra, const std::vector<std::string>& candidatos,
    int maxSugerencias, int maxDistancia) {
    std::vector<std::string> palabras;
    for (const Sugerencia& s :
         sugerirConDistancia(palabra, candidatos, maxSugerencias, maxDistancia)) {
        palabras.push_back(s.palabra);
    }
    return palabras;
}
