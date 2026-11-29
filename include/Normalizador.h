#ifndef NORMALIZADOR_H
#define NORMALIZADOR_H

#include <cstddef>
#include <string>
#include <vector>

// Guarda una palabra tal como aparece y en su forma normalizada.
struct Token {
    std::string original;
    std::string normalizada;
    std::size_t posicion;
};

// Prepara el texto en español para la tabla hash y el trie.
class Normalizador {
public:
    // Tamaño del alfabeto de trabajo: a-z más ñ.
    static constexpr int TOTAL_LETRAS = 27;

    // Pasa el texto a minúsculas, quita tildes y conserva la ñ.
    static std::string normalizar(const std::string& texto);

    // Extrae las palabras normalizadas en el orden en que aparecen.
    static std::vector<std::string> separarPalabras(const std::string& texto);

    // Extrae cada palabra con su texto original y su posición.
    static std::vector<Token> tokenizar(const std::string& texto);

    // Comprueba que la cadena ya esté lista para hash y trie.
    static bool esPalabraValida(const std::string& palabra);

    // Convierte una letra en su índice del alfabeto (0..26).
    static int indiceLetra(char32_t c);

    // Traduce una palabra a índices para recorrer el trie.
    static std::vector<int> aIndices(const std::string& palabra);

    // Pasa entre bytes UTF-8 y puntos de código.
    static std::vector<char32_t> decodificarUTF8(const std::string& texto);
    static std::string codificarUTF8(const std::vector<char32_t>& puntos);
};

#endif
