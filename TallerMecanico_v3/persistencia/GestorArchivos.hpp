#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

#include "ArchivoHeader.hpp"
#include <climits>
#include <cstddef>
#include <ctime>
#include <fstream>
#include <string>
#include <type_traits>
using namespace std;

class Taller;

// ============================================================
// RUTAS DE ARCHIVOS BINARIOS DEL SISTEMA
// ============================================================
inline constexpr const char* RUTA_TALLER    = "datos/taller.bin";
inline constexpr const char* RUTA_VEHICULOS = "datos/vehiculos.bin";
inline constexpr const char* RUTA_MECANICOS = "datos/mecanicos.bin";
inline constexpr const char* RUTA_REPUESTOS = "datos/repuestos.bin";
inline constexpr const char* RUTA_ORDENES   = "datos/ordenes.bin";

// ============================================================
// CAPA DE PERSISTENCIA GENERICA CON TEMPLATES
//
// Interfaz minima requerida por GestorArchivos para todo T:
//   - int getId() const
//   - void setId(int)
//   - bool estaEliminado() const
//   - void setEliminado(bool)
//   - void marcarComoEliminado()
//   - void setFechaCreacion(time_t)
//   - void setFechaUltimaModificacion(time_t)
//   - static size_t tamano()
//   - is_trivially_copyable<T>::value == true
// ============================================================
class GestorArchivos {
private:
    GestorArchivos() = delete;
    GestorArchivos(const GestorArchivos&) = delete;
    GestorArchivos& operator=(const GestorArchivos&) = delete;

    static bool archivoExiste(const char* ruta);
    static bool reemplazarPorPrefijo(const char* ruta, streamoff tamanoOriginal,
                                     const ArchivoHeader& headerOriginal);
    static bool restaurarAppend(const char* ruta, streamoff tamanoOriginal,
                                const ArchivoHeader& headerOriginal);

    template <typename T>
    static bool escribirEnPosicion(const char* ruta, int id, const T& registro);

public:
    // --- Operaciones de control, header y respaldo ---
    static bool asegurarDirectorioDatos(string& motivoFallo);
    static bool inicializarArchivo(const char* ruta, size_t tamanoRegistro = 0);
    static bool leerHeader(const char* ruta, ArchivoHeader& header);
    static bool actualizarHeader(const char* ruta, const ArchivoHeader& header);
    static bool headerValido(const ArchivoHeader& header);
    static bool inspeccionarArchivoEntidad(const char* ruta, size_t tamanoRegistro,
                                           int& registrosFisicos,
                                           bool& registroIncompleto,
                                           string& motivoFallo);
    static long calcularOffset(int id, size_t tamanoRegistro);
    static bool crearBackupArchivos(string& rutaGenerada, string& motivoFallo);

    // --- Persistencia dedicada de Taller (registro unico sin header) ---
    static bool cargarTaller(Taller& t, bool& noExiste);
    static bool guardarTaller(const Taller& t);

    // --- Cinco operaciones genericas de registro ---
    template <typename T>
    static bool guardar(const char* ruta, T& registro, string& motivoFallo);

    template <typename T>
    static bool guardar(const char* ruta, T& registro);

    template <typename T>
    static bool leerPorID(const char* ruta, int id, T& registro,
                          long* offsetSalida = nullptr);

    template <typename T>
    static bool sobrescribir(const char* ruta, const T& registro);

    template <typename T>
    static bool marcarEliminado(const char* ruta, int id, string& motivoFallo);

    template <typename T>
    static int contarActivos(const char* ruta);

    // --- Recorrido secuencial generico ---
    // Invoca callback(const T& registro) por cada registro fisico (1..cantidadRegistros).
    // Si callback retorna false, detiene el recorrido anticipadamente.
    template <typename T, typename Func>
    static bool recorrer(const char* ruta, Func callback, string& motivoFallo);
};

// ============================================================
// IMPLEMENTACION DE METODOS TEMPLATE
// ============================================================

template <typename T>
bool GestorArchivos::escribirEnPosicion(const char* ruta, int id, const T& registro) {
    static_assert(is_trivially_copyable<T>::value,
        "El tipo T debe ser trivialmente copiable para persistencia binaria");

    fstream archivo(ruta, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return false;

    archivo.seekp(calcularOffset(id, T::tamano()), ios::beg);
    archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
    archivo.flush();
    bool exito = archivo.good();
    archivo.close();
    return exito && !archivo.fail();
}

template <typename T>
bool GestorArchivos::guardar(const char* ruta, T& registro, string& motivoFallo) {
    static_assert(is_trivially_copyable<T>::value,
        "El tipo T debe ser trivialmente copiable para persistencia binaria");

    motivoFallo.clear();
    ArchivoHeader headerOriginal = {};
    if (!leerHeader(ruta, headerOriginal) || !headerValido(headerOriginal) ||
        headerOriginal.cantidadRegistros == INT_MAX) {
        motivoFallo = "Header invalido o limite de registros alcanzado en " +
                      string(ruta) + ".";
        return false;
    }

    int registrosFisicos = 0;
    bool registroIncompleto = false;
    string motivoInspeccion;
    if (!inspeccionarArchivoEntidad(ruta, T::tamano(), registrosFisicos,
                                    registroIncompleto, motivoInspeccion) ||
        registroIncompleto ||
        registrosFisicos != headerOriginal.cantidadRegistros) {
        motivoFallo = "El contenido fisico de " + string(ruta) +
                      " no coincide con su header.";
        return false;
    }

    streamoff tamanoOriginal =
        static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(registrosFisicos) *
            static_cast<streamoff>(T::tamano());

    time_t ahora = time(nullptr);
    registro.setId(headerOriginal.proximoID);
    registro.setEliminado(false);
    registro.setFechaCreacion(ahora);
    registro.setFechaUltimaModificacion(ahora);

    ofstream archivo(ruta, ios::out | ios::binary | ios::app);
    if (!archivo.is_open()) {
        motivoFallo = "No se pudo abrir " + string(ruta) +
                      " para agregar un registro.";
        return false;
    }
    archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
    archivo.flush();
    bool registroEscrito = archivo.good();
    archivo.close();
    registroEscrito = registroEscrito && !archivo.fail();

    if (!registroEscrito) {
        bool restaurado = restaurarAppend(ruta, tamanoOriginal, headerOriginal);
        motivoFallo = restaurado
            ? "Fallo al escribir el registro; se revirtio el append."
            : "Fallo al escribir el registro y no se pudo revertir completamente el archivo.";
        return false;
    }

    ArchivoHeader headerNuevo = headerOriginal;
    headerNuevo.cantidadRegistros++;
    headerNuevo.registrosActivos++;
    headerNuevo.proximoID++;
    if (!actualizarHeader(ruta, headerNuevo)) {
        bool restaurado = restaurarAppend(ruta, tamanoOriginal, headerOriginal);
        motivoFallo = restaurado
            ? "Fallo al actualizar el header; se revirtio el append."
            : "Fallo al actualizar el header y no se pudo revertir completamente el archivo.";
        return false;
    }
    return true;
}

template <typename T>
bool GestorArchivos::guardar(const char* ruta, T& registro) {
    string motivoIgnorado;
    return guardar<T>(ruta, registro, motivoIgnorado);
}

template <typename T>
bool GestorArchivos::leerPorID(const char* ruta, int id, T& registro, long* offsetSalida) {
    static_assert(is_trivially_copyable<T>::value,
        "El tipo T debe ser trivialmente copiable para persistencia binaria");

    ifstream archivo(ruta, ios::binary);
    if (!archivo.is_open()) return false;

    ArchivoHeader h = {};
    archivo.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
    if (!archivo.good() || id < 1 || id > h.cantidadRegistros) {
        archivo.close();
        return false;
    }

    long pos = calcularOffset(id, T::tamano());
    if (offsetSalida != nullptr) *offsetSalida = pos;

    archivo.seekg(pos, ios::beg);
    archivo.read(reinterpret_cast<char*>(&registro), sizeof(T));
    bool exito = archivo.good();
    archivo.close();
    return exito;
}

template <typename T>
bool GestorArchivos::sobrescribir(const char* ruta, const T& registro) {
    static_assert(is_trivially_copyable<T>::value,
        "El tipo T debe ser trivialmente copiable para persistencia binaria");

    fstream archivo(ruta, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return false;

    ArchivoHeader h = {};
    archivo.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
    if (!archivo.good() || registro.getId() < 1 ||
        registro.getId() > h.cantidadRegistros) {
        archivo.close();
        return false;
    }

    T copia = registro;
    copia.setFechaUltimaModificacion(time(nullptr));

    long pos = calcularOffset(copia.getId(), T::tamano());
    archivo.seekp(pos, ios::beg);
    archivo.write(reinterpret_cast<const char*>(&copia), sizeof(T));
    bool exito = archivo.good();
    archivo.close();
    return exito && !archivo.fail();
}

template <typename T>
bool GestorArchivos::marcarEliminado(const char* ruta, int id, string& motivoFallo) {
    static_assert(is_trivially_copyable<T>::value,
        "El tipo T debe ser trivialmente copiable para persistencia binaria");

    motivoFallo.clear();
    ArchivoHeader headerOriginal = {};

    if (!leerHeader(ruta, headerOriginal) || !headerValido(headerOriginal) ||
        id < 1 || id > headerOriginal.cantidadRegistros ||
        headerOriginal.registrosActivos < 1) {
        motivoFallo = "Header invalido o ID fuera de rango en " +
                      string(ruta) + ".";
        return false;
    }

    int registrosFisicos = 0;
    bool registroIncompleto = false;
    string motivoInspeccion;
    if (!inspeccionarArchivoEntidad(ruta, T::tamano(), registrosFisicos,
                                    registroIncompleto, motivoInspeccion) ||
        registroIncompleto ||
        registrosFisicos != headerOriginal.cantidadRegistros) {
        motivoFallo = "El contenido fisico de " + string(ruta) +
                      " no coincide con su header.";
        return false;
    }

    ifstream entrada(ruta, ios::binary);
    T original;
    if (!entrada.is_open()) {
        motivoFallo = "No se pudo abrir " + string(ruta) +
                      " para leer el registro.";
        return false;
    }
    entrada.seekg(calcularOffset(id, T::tamano()), ios::beg);
    entrada.read(reinterpret_cast<char*>(&original), sizeof(T));
    bool lecturaCorrecta = entrada.good();
    entrada.close();
    if (!lecturaCorrecta || original.getId() != id) {
        motivoFallo = "No se pudo validar el registro ID #" + to_string(id) + ".";
        return false;
    }

    if (original.estaEliminado()) {
        motivoFallo = "El registro ya estaba eliminado.";
        return false;
    }

    T actualizado = original;
    actualizado.marcarComoEliminado();
    actualizado.setFechaUltimaModificacion(time(nullptr));
    if (!escribirEnPosicion(ruta, id, actualizado)) {
        bool restaurado = escribirEnPosicion(ruta, id, original);
        motivoFallo = restaurado
            ? "Fallo al marcar el registro; se restauro el original."
            : "Fallo al marcar y no se pudo restaurar el registro original.";
        return false;
    }

    ArchivoHeader headerNuevo = headerOriginal;
    headerNuevo.registrosActivos--;
    if (!actualizarHeader(ruta, headerNuevo)) {
        bool headerRestaurado = actualizarHeader(ruta, headerOriginal);
        bool registroRestaurado = escribirEnPosicion(ruta, id, original);
        motivoFallo = (headerRestaurado && registroRestaurado)
            ? "Fallo al actualizar el header; se revirtio la baja."
            : "Fallo al actualizar el header y no se pudo revertir completamente la baja.";
        return false;
    }
    return true;
}

template <typename T>
int GestorArchivos::contarActivos(const char* ruta) {
    static_assert(is_trivially_copyable<T>::value,
        "El tipo T debe ser trivialmente copiable para persistencia binaria");

    ArchivoHeader h = {};
    if (!leerHeader(ruta, h)) return 0;
    return h.registrosActivos;
}

template <typename T, typename Func>
bool GestorArchivos::recorrer(const char* ruta, Func callback, string& motivoFallo) {
    static_assert(is_trivially_copyable<T>::value,
        "El tipo T debe ser trivialmente copiable para persistencia binaria");

    motivoFallo.clear();
    ifstream archivo(ruta, ios::binary);
    if (!archivo.is_open()) {
        motivoFallo = "No se pudo leer el header de " + string(ruta) + ".";
        return false;
    }

    ArchivoHeader h = {};
    archivo.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
    if (!archivo.good()) {
        motivoFallo = "No se pudo leer el header de " + string(ruta) + ".";
        return false;
    }

    for (int i = 1; i <= h.cantidadRegistros; i++) {
        T registro;
        archivo.read(reinterpret_cast<char*>(&registro), sizeof(T));
        if (!archivo.good()) {
            motivoFallo = "No se pudo leer el registro ID #" + to_string(i) + ".";
            return false;
        }
        if (!callback(registro)) {
            break;
        }
    }
    return true;
}

#endif // GESTOR_ARCHIVOS_HPP
