#ifndef TRIE_H
#define TRIE_H

#include <cstddef>
#include <string>
#include <vector>

#include "tipos.h"

// Trie multivía: cada nodo guarda la etiqueta del arco que lo une a su padre.
class Trie {
public:
    Trie();

    void insertar(const std::u32string& palabra, std::size_t frecuencia);
    bool contiene(const std::u32string& palabra) const;
    std::size_t frecuencia(const std::u32string& palabra) const;
    bool eliminar(const std::u32string& palabra);
    void fijarFrecuencia(const std::u32string& palabra, std::size_t frecuencia);

    std::vector<Sugerencia> autocompletar(const std::u32string& prefijo,
                                          std::size_t maximo) const;
    std::size_t contarConPrefijo(const std::u32string& prefijo) const;

    std::size_t palabras() const { return palabras_; }
    std::size_t nodos() const { return nodos_.size(); }
    std::size_t nodosActivos() const;
    std::size_t aristas() const;
    std::size_t profundidadMaxima() const;
    double ramificacionPromedio() const;
    std::size_t nodosVisitados() const { return visitados_; }
    std::size_t memoriaAproximada() const;
    std::size_t nodosAhorrados() const { return nodosAhorrados_; }
    std::size_t bytesAhorrados() const { return bytesAhorrados_; }

    void compactar();

private:
    struct Nodo {
        std::u32string etiqueta;
        std::size_t frecuencia;
        int hijo;
        int hermano;
    };

    std::vector<Nodo> nodos_;
    std::size_t palabras_;
    mutable std::size_t visitados_;
    std::size_t nodosAhorrados_;
    std::size_t bytesAhorrados_;

    int nuevoNodo(std::u32string etiqueta, std::size_t frecuencia,
                  int hijo, int hermano);
    int buscarHijo(int nodo, char32_t simbolo) const;
    int obtenerHijo(int nodo, char32_t simbolo);
    std::size_t coincidencia(const std::u32string& etiqueta,
                             const std::u32string& texto,
                             std::size_t pos) const;
    int descender(const std::u32string& texto, std::size_t& consumidos,
                  bool estricto = false) const;
    void prefijoHasta(const std::u32string& prefijo, std::u32string& salida) const;
    void recolectar(int nodo, std::u32string& actual, std::size_t maximo,
                    std::vector<Sugerencia>& monton) const;
};

#endif
