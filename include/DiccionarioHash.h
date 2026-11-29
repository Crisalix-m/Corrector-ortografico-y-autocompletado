#pragma once

#include <cstddef>
#include <string>
#include <vector>

// Guarda el diccionario en casillas; las palabras que chocan quedan juntas.
class DiccionarioHash {
private:
    struct Entrada {
        std::string palabra;
        std::size_t frecuencia;
    };

    std::vector<std::vector<Entrada> > tabla_;
    std::size_t cantidad_;
    double factorMaximo_;

    std::size_t indice(const std::string& palabra, std::size_t capacidad) const;
    Entrada* encontrar(const std::string& palabra);
    const Entrada* encontrar(const std::string& palabra) const;
    void rehash(std::size_t nuevaCapacidad);

public:
    explicit DiccionarioHash(std::size_t capacidadInicial = 101);

    bool insertar(const std::string& palabra, std::size_t frecuencia = 1);
    bool buscar(const std::string& palabra) const;
    bool eliminar(const std::string& palabra);
    bool obtenerFrecuencia(const std::string& palabra,
                           std::size_t& frecuencia) const;
    bool cargarDesdeArchivo(const std::string& ruta);
    bool guardarEnArchivo(const std::string& ruta) const;
    bool agregarPalabraPersonal(const std::string& palabra);
    bool agregarYGuardarPalabraPersonal(const std::string& palabra,
                                        const std::string& ruta);
    bool fijarFrecuencia(const std::string& palabra, std::size_t frecuencia);
    std::vector<std::string> palabras() const;
    std::size_t tamano() const;
    double factorCarga() const;
};
