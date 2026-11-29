#include "DiccionarioHash.h"

#include <cstdint>
#include <fstream>
#include <utility>

// convierte la palabra en un numero para elegir la casilla.
std::size_t DiccionarioHash::indice(const std::string& palabra,
                                    std::size_t capacidad) const {
    std::uint64_t valor = 14695981039346656037ULL;
    for (unsigned char caracter : palabra) {
        valor ^= caracter;
        valor *= 1099511628211ULL;
    }
    return static_cast<std::size_t>(valor % capacidad);
}

DiccionarioHash::DiccionarioHash(std::size_t capacidadInicial)
    : tabla_(capacidadInicial == 0 ? 101 : capacidadInicial),
      cantidad_(0),
      factorMaximo_(0.75) {}

// Revisa solo la casilla que le toca a la palabra.
DiccionarioHash::Entrada* DiccionarioHash::encontrar(const std::string& palabra) {
    if (palabra.empty()) return nullptr;
    std::vector<Entrada>& casilla = tabla_[indice(palabra, tabla_.size())];
    for (Entrada& entrada : casilla) {
        if (entrada.palabra == palabra) return &entrada;
    }
    return nullptr;
}

// La misma busqueda, para cuando la tabla no se puede modificar.
const DiccionarioHash::Entrada* DiccionarioHash::encontrar(
    const std::string& palabra) const {
    if (palabra.empty()) return nullptr;
    const std::vector<Entrada>& casilla = tabla_[indice(palabra, tabla_.size())];
    for (const Entrada& entrada : casilla) {
        if (entrada.palabra == palabra) return &entrada;
    }
    return nullptr;
}

// Agranda la tabla y vuelve a acomodar las palabras con el nuevo indice.
void DiccionarioHash::rehash(std::size_t nuevaCapacidad) {
    if (nuevaCapacidad == 0) return;
    std::vector<std::vector<Entrada> > nuevaTabla(nuevaCapacidad);
    for (std::vector<Entrada>& casilla : tabla_) {
        for (Entrada& entrada : casilla) {
            nuevaTabla[indice(entrada.palabra, nuevaCapacidad)].push_back(
                std::move(entrada));
        }
        casilla.clear();
    }
    tabla_ = std::move(nuevaTabla);
}

// Agrega la palabra o suma la frecuencia si ya estaba.
bool DiccionarioHash::insertar(const std::string& palabra,
                               std::size_t frecuencia) {
    if (palabra.empty()) return false;
    if (Entrada* existente = encontrar(palabra)) {
        existente->frecuencia += frecuencia;
        return false;
    }
    tabla_[indice(palabra, tabla_.size())].push_back({palabra, frecuencia});
    ++cantidad_;
    if (factorCarga() > factorMaximo_) rehash(tabla_.size() * 2 + 1);
    return true;
}

// Dice si la palabra esta en el diccionario.
bool DiccionarioHash::buscar(const std::string& palabra) const {
    return encontrar(palabra) != nullptr;
}

// Saca la palabra de su casilla.
bool DiccionarioHash::eliminar(const std::string& palabra) {
    if (palabra.empty()) return false;
    std::vector<Entrada>& casilla = tabla_[indice(palabra, tabla_.size())];
    for (auto it = casilla.begin(); it != casilla.end(); ++it) {
        if (it->palabra == palabra) {
            casilla.erase(it);
            --cantidad_;
            return true;
        }
    }
    return false;
}

// Copia la frecuencia guardada a la variable que recibe el llamador.
bool DiccionarioHash::obtenerFrecuencia(const std::string& palabra,
                                        std::size_t& frecuencia) const {
    const Entrada* entrada = encontrar(palabra);
    if (entrada == nullptr) return false;
    frecuencia = entrada->frecuencia;
    return true;
}

// Carga palabras desde un archivo de texto, sin repetir las que ya estan.
bool DiccionarioHash::cargarDesdeArchivo(const std::string& ruta) {
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) return false;
    std::string palabra;
    while (std::getline(archivo, palabra)) {
        if (!palabra.empty() && palabra.back() == '\r') palabra.pop_back();
        if (palabra.empty() || buscar(palabra)) continue;
        insertar(palabra, 1);
    }
    return archivo.eof() && !archivo.bad();
}

// Escribe las palabras del diccionario, una por linea.
bool DiccionarioHash::guardarEnArchivo(const std::string& ruta) const {
    std::ofstream archivo(ruta);
    if (!archivo.is_open()) return false;
    for (const std::vector<Entrada>& casilla : tabla_) {
        for (const Entrada& entrada : casilla) {
            if (!(archivo << entrada.palabra << '\n')) return false;
        }
    }
    return true;
}

// Agrega una palabra del usuario al diccionario.
bool DiccionarioHash::agregarPalabraPersonal(const std::string& palabra) {
    if (palabra.empty() || buscar(palabra)) return false;
    return insertar(palabra, 1);
}

// Agrega la palabra personal y deja el archivo actualizado.
bool DiccionarioHash::agregarYGuardarPalabraPersonal(
    const std::string& palabra, const std::string& ruta) {
    return agregarPalabraPersonal(palabra) && guardarEnArchivo(ruta);
}

// Reemplaza la frecuencia sin sumarle nada.
bool DiccionarioHash::fijarFrecuencia(const std::string& palabra,
                                      std::size_t frecuencia) {
    Entrada* entrada = encontrar(palabra);
    if (entrada == nullptr) return false;
    entrada->frecuencia = frecuencia;
    return true;
}

// Devuelve todas las claves, para recorrerlas desde fuera.
std::vector<std::string> DiccionarioHash::palabras() const {
    std::vector<std::string> resultado;
    resultado.reserve(cantidad_);
    for (const std::vector<Entrada>& casilla : tabla_) {
        for (const Entrada& entrada : casilla) {
            resultado.push_back(entrada.palabra);
        }
    }
    return resultado;
}

std::size_t DiccionarioHash::tamano() const { return cantidad_; }

// Mide cuan tan llena esta la tabla para decidir el rehash.
double DiccionarioHash::factorCarga() const {
    if (tabla_.empty()) return 0.0;
    return static_cast<double>(cantidad_) / tabla_.size();
}
