#include "trie.h"

#include <algorithm>
#include <utility>

#include "utf8.h"

Trie::Trie()
    : palabras_(0), visitados_(0), nodosAhorrados_(0), bytesAhorrados_(0) {
    nodos_.push_back({std::u32string(), 0, -1, -1});
}

// Crea un nodo nuevo y devuelve su posicion en el vector.
int Trie::nuevoNodo(std::u32string etiqueta, std::size_t frecuencia,
                    int hijo, int hermano) {
    nodos_.push_back({std::move(etiqueta), frecuencia, hijo, hermano});
    return static_cast<int>(nodos_.size()) - 1;
}

// Los hermanos estan ordenados por su primera letra.
int Trie::buscarHijo(int nodo, char32_t simbolo) const {
    int actual = nodos_[nodo].hijo;
    while (actual != -1 && nodos_[actual].etiqueta.front() < simbolo) {
        actual = nodos_[actual].hermano;
    }
    if (actual != -1 && nodos_[actual].etiqueta.front() == simbolo) return actual;
    return -1;
}

// Busca el hijo y si no existe, lo crea en su lugar alfabetico.
int Trie::obtenerHijo(int nodo, char32_t simbolo) {
    int previo = -1;
    int actual = nodos_[nodo].hijo;
    while (actual != -1 && nodos_[actual].etiqueta.front() < simbolo) {
        previo = actual;
        actual = nodos_[actual].hermano;
    }
    if (actual != -1 && nodos_[actual].etiqueta.front() == simbolo) return actual;
    int creado = nuevoNodo(std::u32string(1, simbolo), 0, -1, actual);
    if (previo == -1) nodos_[nodo].hijo = creado;
    else nodos_[previo].hermano = creado;
    return creado;
}

// Cuantos caracteres de la etiqueta coinciden desde esa posicion.
std::size_t Trie::coincidencia(const std::u32string& etiqueta,
                               const std::u32string& texto,
                               std::size_t pos) const {
    std::size_t comunes = 0;
    while (comunes < etiqueta.size() && pos + comunes < texto.size() &&
           etiqueta[comunes] == texto[pos + comunes]) {
        ++comunes;
    }
    return comunes;
}

// Agrega una palabra al trie la frecuencia queda en el nodo final.
void Trie::insertar(const std::u32string& palabra, std::size_t frecuencia) {
    if (palabra.empty()) return;
    if (frecuencia == 0) frecuencia = 1;

    int actual = 0;
    std::size_t pos = 0;
    while (pos < palabra.size()) {
        int hijo = buscarHijo(actual, palabra[pos]);
        if (hijo == -1) {
            actual = obtenerHijo(actual, palabra[pos]);
            ++pos;
            continue;
        }

        const std::u32string etiqueta = nodos_[hijo].etiqueta;
        const std::size_t comunes = coincidencia(etiqueta, palabra, pos);
        if (comunes == etiqueta.size()) {
            actual = hijo;
            pos += comunes;
            continue;
        }

        // La palabra se corta dentro de la etiqueta, parte el arco en dos.
        int mitad = nuevoNodo(etiqueta.substr(0, comunes), 0, hijo,
                              nodos_[hijo].hermano);
        nodos_[hijo].etiqueta = etiqueta.substr(comunes);
        nodos_[hijo].hermano = -1;

        int cursor = nodos_[actual].hijo;
        if (cursor == hijo) {
            nodos_[actual].hijo = mitad;
        } else {
            while (cursor != -1 && nodos_[cursor].hermano != hijo) {
                cursor = nodos_[cursor].hermano;
            }
            if (cursor != -1) nodos_[cursor].hermano = mitad;
        }
        actual = mitad;
        pos += comunes;
    }

    if (nodos_[actual].frecuencia == 0) ++palabras_;
    if (frecuencia > nodos_[actual].frecuencia) {
        nodos_[actual].frecuencia = frecuencia;
    }
}

// Baja por el trie siguiendo el texto, con estricto no acepta cortar un arco.
int Trie::descender(const std::u32string& texto, std::size_t& consumidos,
                    bool estricto) const {
    int actual = 0;
    consumidos = 0;
    while (consumidos < texto.size()) {
        int hijo = buscarHijo(actual, texto[consumidos]);
        if (hijo == -1) return -1;
        ++visitados_;

        const std::u32string& etiqueta = nodos_[hijo].etiqueta;
        const std::size_t comunes = coincidencia(etiqueta, texto, consumidos);
        if (comunes == 0) return -1;
        if (estricto && comunes < etiqueta.size() &&
            consumidos + comunes == texto.size()) {
            return -1;
        }
        consumidos += comunes;
        actual = hijo;
    }
    return actual;
}

// Arma el texto del prefijo recorriendo las etiquetas desde la raiz.
void Trie::prefijoHasta(const std::u32string& prefijo,
                        std::u32string& salida) const {
    int actual = 0;
    std::size_t consumidos = 0;
    while (consumidos < prefijo.size()) {
        int hijo = buscarHijo(actual, prefijo[consumidos]);
        if (hijo == -1) return;
        const std::u32string& etiqueta = nodos_[hijo].etiqueta;
        salida += etiqueta;
        consumidos += std::min(etiqueta.size(), prefijo.size() - consumidos);
        actual = hijo;
    }
}

// Las palabras terminan donde la frecuencia es mayor que cero.
bool Trie::contiene(const std::u32string& palabra) const {
    std::size_t consumidos = 0;
    int nodo = descender(palabra, consumidos, true);
    return nodo != -1 && consumidos == palabra.size() &&
           nodos_[nodo].frecuencia > 0;
}

std::size_t Trie::frecuencia(const std::u32string& palabra) const {
    std::size_t consumidos = 0;
    int nodo = descender(palabra, consumidos, true);
    if (nodo == -1 || consumidos != palabra.size()) return 0;
    return nodos_[nodo].frecuencia;
}

// Borrar es dejar la frecuencia en cero, los nodos se reutilizan.
bool Trie::eliminar(const std::u32string& palabra) {
    std::size_t consumidos = 0;
    int nodo = descender(palabra, consumidos, true);
    if (nodo == -1 || consumidos != palabra.size() ||
        nodos_[nodo].frecuencia == 0) {
        return false;
    }
    nodos_[nodo].frecuencia = 0;
    --palabras_;
    return true;
}

void Trie::fijarFrecuencia(const std::u32string& palabra,
                           std::size_t frecuencia) {
    std::size_t consumidos = 0;
    int nodo = descender(palabra, consumidos, true);
    if (nodo == -1 || consumidos != palabra.size()) return;

    const std::size_t anterior = nodos_[nodo].frecuencia;
    if (anterior == 0 && frecuencia > 0) ++palabras_;
    if (anterior > 0 && frecuencia == 0 && palabras_ > 0) --palabras_;
    nodos_[nodo].frecuencia = frecuencia;
}

// Recorre el subarbol y conserva solo las K palabras mas frecuentes.
void Trie::recolectar(int nodo, std::u32string& actual, std::size_t maximo,
                      std::vector<Sugerencia>& monton) const {
    ++visitados_;
    if (nodos_[nodo].frecuencia > 0) {
        Sugerencia candidata(texto::codificar(actual), 0,
                             nodos_[nodo].frecuencia);
        if (monton.size() < maximo) {
            monton.push_back(candidata);
            std::push_heap(monton.begin(), monton.end(), masFrecuente);
        } else if (masFrecuente(candidata, monton.front())) {
            std::pop_heap(monton.begin(), monton.end(), masFrecuente);
            monton.back() = candidata;
            std::push_heap(monton.begin(), monton.end(), masFrecuente);
        }
    }

    int hijo = nodos_[nodo].hijo;
    while (hijo != -1) {
        const std::u32string& etiqueta = nodos_[hijo].etiqueta;
        actual += etiqueta;
        recolectar(hijo, actual, maximo, monton);
        actual.resize(actual.size() - etiqueta.size());
        hijo = nodos_[hijo].hermano;
    }
}

// Autocompletar: baja al prefijo y elige las palabras mas usadas debajo.
std::vector<Sugerencia> Trie::autocompletar(const std::u32string& prefijo,
                                             std::size_t maximo) const {
    std::vector<Sugerencia> salida;
    if (maximo == 0) return salida;
    visitados_ = 0;

    std::size_t consumidos = 0;
    int nodo = descender(prefijo, consumidos);
    if (nodo == -1) return salida;

    std::u32string actual;
    prefijoHasta(prefijo, actual);
    salida.reserve(maximo);
    recolectar(nodo, actual, maximo, salida);
    std::sort(salida.begin(), salida.end(), masFrecuente);
    return salida;
}

// Cuenta las palabras que empiezan con el prefijo.
std::size_t Trie::contarConPrefijo(const std::u32string& prefijo) const {
    std::size_t consumidos = 0;
    int nodo = descender(prefijo, consumidos);
    if (nodo == -1) return 0;

    std::size_t total = 0;
    std::vector<int> pila(1, nodo);
    while (!pila.empty()) {
        int actual = pila.back();
        pila.pop_back();
        if (nodos_[actual].frecuencia > 0) ++total;
        int hijo = nodos_[actual].hijo;
        while (hijo != -1) {
            pila.push_back(hijo);
            hijo = nodos_[hijo].hermano;
        }
    }
    return total;
}

std::size_t Trie::nodosActivos() const {
    std::size_t total = 0;
    std::vector<int> pila(1, 0);
    while (!pila.empty()) {
        int actual = pila.back();
        pila.pop_back();
        ++total;
        int hijo = nodos_[actual].hijo;
        while (hijo != -1) {
            pila.push_back(hijo);
            hijo = nodos_[hijo].hermano;
        }
    }
    return total;
}

std::size_t Trie::aristas() const {
    std::size_t activos = nodosActivos();
    return activos == 0 ? 0 : activos - 1;
}

std::size_t Trie::profundidadMaxima() const {
    std::size_t maxima = 0;
    std::vector<std::pair<int, std::size_t> > pila;
    pila.push_back(std::make_pair(0, static_cast<std::size_t>(0)));
    while (!pila.empty()) {
        int nodo = pila.back().first;
        std::size_t nivel = pila.back().second + nodos_[nodo].etiqueta.size();
        pila.pop_back();
        maxima = std::max(maxima, nivel);
        int hijo = nodos_[nodo].hijo;
        while (hijo != -1) {
            pila.push_back(std::make_pair(hijo, nivel));
            hijo = nodos_[hijo].hermano;
        }
    }
    return maxima;
}

double Trie::ramificacionPromedio() const {
    std::size_t internos = 0;
    std::vector<int> pila(1, 0);
    while (!pila.empty()) {
        int actual = pila.back();
        pila.pop_back();
        if (nodos_[actual].hijo != -1) ++internos;
        int hijo = nodos_[actual].hijo;
        while (hijo != -1) {
            pila.push_back(hijo);
            hijo = nodos_[hijo].hermano;
        }
    }
    if (internos == 0) return 0.0;
    return static_cast<double>(aristas()) / static_cast<double>(internos);
}

std::size_t Trie::memoriaAproximada() const {
    std::size_t total = 0;
    std::vector<int> pila(1, 0);
    while (!pila.empty()) {
        int actual = pila.back();
        pila.pop_back();
        total += sizeof(Nodo) +
                 nodos_[actual].etiqueta.capacity() * sizeof(char32_t);
        int hijo = nodos_[actual].hijo;
        while (hijo != -1) {
            pila.push_back(hijo);
            hijo = nodos_[hijo].hermano;
        }
    }
    return total;
}

// junta los nodos que tenian un solo hijo.
void Trie::compactar() {
    for (std::size_t p = 0; p < nodos_.size(); ++p) {
        int hijo = nodos_[p].hijo;
        while (hijo != -1) {
            int nieto = nodos_[hijo].hijo;
            const bool esUnario = nieto != -1 && nodos_[nieto].hermano == -1;
            if (nodos_[hijo].frecuencia != 0 || !esUnario) {
                hijo = nodos_[hijo].hermano;
                continue;
            }

            const std::u32string fusionada =
                nodos_[hijo].etiqueta + nodos_[nieto].etiqueta;
            const int siguiente = nodos_[hijo].hermano;
            nodos_[nieto].etiqueta = fusionada;
            nodos_[nieto].hermano = siguiente;
            nodos_[hijo].hijo = -1;
            nodos_[hijo].hermano = -1;

            int cursor = nodos_[p].hijo;
            int anterior = -1;
            while (cursor != -1 && cursor != hijo) {
                anterior = cursor;
                cursor = nodos_[cursor].hermano;
            }
            if (anterior == -1) nodos_[p].hijo = nieto;
            else nodos_[anterior].hermano = nieto;

            ++nodosAhorrados_;
            bytesAhorrados_ += sizeof(Nodo);
            hijo = nieto;
        }
    }
    nodos_.shrink_to_fit();
}
