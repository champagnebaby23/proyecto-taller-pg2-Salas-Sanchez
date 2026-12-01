#include "GestorArchivos.hpp"
#include "../taller/Taller.hpp"
#include <cerrno>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <limits>
#include <string>

#ifdef _WIN32
    #include <io.h>
    #include <direct.h>
    #ifndef F_OK
        #define F_OK 0
    #endif
#else
    #include <unistd.h>
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

using namespace std;

bool GestorArchivos::archivoExiste(const char* ruta) {
    #ifdef _WIN32
        return _access(ruta, F_OK) == 0;
    #else
        return access(ruta, F_OK) == 0;
    #endif
}

bool GestorArchivos::headerValido(const ArchivoHeader& h) {
    return h.cantidadRegistros >= 0 &&
           static_cast<long long>(h.proximoID) ==
               static_cast<long long>(h.cantidadRegistros) + 1 &&
           h.registrosActivos >= 0 &&
           h.registrosActivos <= h.cantidadRegistros &&
           h.version == 1;
}

bool GestorArchivos::reemplazarPorPrefijo(const char* ruta,
                                          streamoff tamanoOriginal,
                                          const ArchivoHeader& headerOriginal) {
    if (tamanoOriginal < static_cast<streamoff>(sizeof(ArchivoHeader))) {
        return false;
    }

    const string temporal = string(ruta) + ".rollback.tmp";
    const string respaldo = string(ruta) + ".rollback.bak";
    if (archivoExiste(temporal.c_str()) || archivoExiste(respaldo.c_str())) {
        return false;
    }

    ifstream origen(ruta, ios::binary);
    ofstream destino(temporal.c_str(), ios::binary | ios::trunc);
    if (!origen.is_open() || !destino.is_open()) {
        destino.close();
        remove(temporal.c_str());
        return false;
    }

    destino.write(reinterpret_cast<const char*>(&headerOriginal),
                  sizeof(ArchivoHeader));
    origen.seekg(static_cast<streamoff>(sizeof(ArchivoHeader)), ios::beg);
    streamoff restantes =
        tamanoOriginal - static_cast<streamoff>(sizeof(ArchivoHeader));
    char buffer[8192];
    bool copiaCorrecta = origen.good() && destino.good();
    while (copiaCorrecta && restantes > 0) {
        streamsize cantidad = static_cast<streamsize>(
            restantes < static_cast<streamoff>(sizeof(buffer))
                ? restantes
                : static_cast<streamoff>(sizeof(buffer)));
        origen.read(buffer, cantidad);
        if (origen.gcount() != cantidad) {
            copiaCorrecta = false;
            break;
        }
        destino.write(buffer, cantidad);
        copiaCorrecta = destino.good();
        restantes -= cantidad;
    }

    origen.close();
    destino.flush();
    copiaCorrecta = copiaCorrecta && !origen.bad() && destino.good();
    destino.close();
    copiaCorrecta = copiaCorrecta && !destino.fail();
    if (!copiaCorrecta) {
        remove(temporal.c_str());
        return false;
    }

    #ifdef _WIN32
        if (rename(ruta, respaldo.c_str()) != 0) {
            remove(temporal.c_str());
            return false;
        }
        if (rename(temporal.c_str(), ruta) != 0) {
            rename(respaldo.c_str(), ruta);
            remove(temporal.c_str());
            return false;
        }
        return remove(respaldo.c_str()) == 0;
    #else
        if (rename(temporal.c_str(), ruta) != 0) {
            remove(temporal.c_str());
            return false;
        }
        return true;
    #endif
}

bool GestorArchivos::restaurarAppend(const char* ruta,
                                     streamoff tamanoOriginal,
                                     const ArchivoHeader& headerOriginal) {
    return reemplazarPorPrefijo(ruta, tamanoOriginal, headerOriginal);
}

bool GestorArchivos::asegurarDirectorioDatos(string& motivoFallo) {
    #ifdef _WIN32
        if (_mkdir("datos") != 0 && errno != EEXIST) {
            motivoFallo = "No se pudo crear la carpeta datos/.";
            return false;
        }
    #else
        if (mkdir("datos", 0777) != 0 && errno != EEXIST) {
            motivoFallo = "No se pudo crear la carpeta datos/.";
            return false;
        }
    #endif
    return true;
}

bool GestorArchivos::inicializarArchivo(const char* ruta, size_t tamanoRegistro) {
    ifstream archivo(ruta, ios::in | ios::binary);
    if (!archivo.is_open()) {
        archivo.clear();
        if (archivoExiste(ruta)) {
            return false;
        }
        ofstream nuevo(ruta, ios::out | ios::binary);
        if (!nuevo.is_open()) {
            return false;
        }
        ArchivoHeader h = {};
        h.cantidadRegistros = 0;
        h.proximoID = 1;
        h.registrosActivos = 0;
        h.version = 1;
        nuevo.write(reinterpret_cast<const char*>(&h), sizeof(ArchivoHeader));
        bool exito = nuevo.good();
        nuevo.close();
        return exito && !nuevo.fail();
    }

    ArchivoHeader h = {};
    archivo.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
    bool valido = archivo.good() && headerValido(h);
    archivo.close();
    if (!valido) return false;
    if (tamanoRegistro == 0) return true;

    int registrosFisicos = 0;
    bool registroIncompleto = false;
    string motivoFallo;
    return inspeccionarArchivoEntidad(ruta, tamanoRegistro, registrosFisicos,
                                      registroIncompleto, motivoFallo) &&
           !registroIncompleto &&
           registrosFisicos == h.cantidadRegistros;
}

bool GestorArchivos::leerHeader(const char* ruta, ArchivoHeader& header) {
    ifstream archivo(ruta, ios::binary);
    if (!archivo.is_open()) {
        return false;
    }
    archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    bool exito = archivo.good();
    archivo.close();
    return exito;
}

bool GestorArchivos::inspeccionarArchivoEntidad(const char* ruta, size_t tamanoRegistro,
                                                int& registrosFisicos,
                                                bool& registroIncompleto,
                                                string& motivoFallo) {
    registrosFisicos = 0;
    registroIncompleto = false;
    if (tamanoRegistro == 0) {
        motivoFallo = "El tamano de registro no puede ser cero.";
        return false;
    }

    ifstream archivo(ruta, ios::binary);
    if (!archivo.is_open()) {
        motivoFallo = "No se pudo abrir " + string(ruta) + ".";
        return false;
    }

    archivo.seekg(0, ios::end);
    streamoff tamArchivo = archivo.tellg();
    if (!archivo.good() ||
        tamArchivo < static_cast<streamoff>(sizeof(ArchivoHeader))) {
        motivoFallo = string(ruta) + " no contiene un header completo.";
        return false;
    }

    streamoff bytesRegistros =
        tamArchivo - static_cast<streamoff>(sizeof(ArchivoHeader));
    streamoff cantidad = bytesRegistros / static_cast<streamoff>(tamanoRegistro);
    if (cantidad > numeric_limits<int>::max()) {
        motivoFallo = string(ruta) + " excede la cantidad de registros soportada.";
        return false;
    }
    registrosFisicos = static_cast<int>(cantidad);
    registroIncompleto = (bytesRegistros % static_cast<streamoff>(tamanoRegistro)) != 0;
    return true;
}

bool GestorArchivos::actualizarHeader(const char* ruta, const ArchivoHeader& header) {
    fstream archivo(ruta, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) {
        return false;
    }
    archivo.seekp(0, ios::beg);
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    bool exito = archivo.good();
    archivo.close();
    return exito && !archivo.fail();
}

long GestorArchivos::calcularOffset(int id, size_t tamanoRegistro) {
    return static_cast<long>(sizeof(ArchivoHeader)) +
           static_cast<long>(id - 1) * static_cast<long>(tamanoRegistro);
}

bool GestorArchivos::cargarTaller(Taller& t, bool& noExiste) {
    noExiste = false;
    ifstream archivo(RUTA_TALLER, ios::binary);
    if (!archivo.is_open()) {
        noExiste = !archivoExiste(RUTA_TALLER) && errno == ENOENT;
        return false;
    }
    archivo.read(reinterpret_cast<char*>(&t), sizeof(Taller));
    bool exito = archivo.good();
    if (exito) {
        archivo.seekg(0, ios::end);
        exito = archivo.good() &&
                archivo.tellg() == static_cast<streamoff>(sizeof(Taller));
    }
    archivo.close();
    return exito;
}

bool GestorArchivos::guardarTaller(const Taller& t) {
    Taller copia = t;
    time_t ahora = time(nullptr);
    if (copia.getFechaCreacion() == 0) {
        copia.setFechaCreacion(ahora);
    }
    copia.setFechaUltimaModificacion(ahora);

    ofstream archivo(RUTA_TALLER, ios::binary | ios::trunc);
    if (!archivo.is_open()) {
        return false;
    }
    archivo.write(reinterpret_cast<const char*>(&copia), sizeof(Taller));
    bool exito = archivo.good();
    archivo.close();
    return exito && !archivo.fail();
}

bool GestorArchivos::crearBackupArchivos(string& rutaGenerada,
                                         string& motivoFallo) {
    time_t ahora = time(nullptr);
    tm* t = localtime(&ahora);
    if (t == nullptr) {
        motivoFallo = "No se pudo obtener la fecha y hora para nombrar el respaldo.";
        return false;
    }
    char marcaTiempo[32];
    if (strftime(marcaTiempo, sizeof(marcaTiempo), "%Y-%m-%d_%H-%M-%S", t) == 0) {
        motivoFallo = "No se pudo formatear la fecha y hora del respaldo.";
        return false;
    }
    rutaGenerada = string("datos/backup_") + marcaTiempo;

    #ifdef _WIN32
        if (_mkdir(rutaGenerada.c_str()) != 0) {
            motivoFallo = "No se pudo crear " + rutaGenerada + ".";
            return false;
        }
    #else
        if (mkdir(rutaGenerada.c_str(), 0777) != 0) {
            motivoFallo = "No se pudo crear " + rutaGenerada + ".";
            return false;
        }
    #endif

    const char* archivos[] = {
        "taller.bin", "vehiculos.bin", "mecanicos.bin", "repuestos.bin",
        "ordenes.bin"
    };
    for (size_t i = 0; i < sizeof(archivos) / sizeof(archivos[0]); i++) {
        string origen = "datos/" + string(archivos[i]);
        string destino = rutaGenerada + "/" + string(archivos[i]);
        ifstream src(origen, ios::binary);
        if (!src.is_open()) {
            motivoFallo = "No se pudo abrir el archivo de origen " + origen + ".";
            return false;
        }
        ofstream dst(destino, ios::binary | ios::trunc);
        if (!dst.is_open()) {
            motivoFallo = "No se pudo crear el archivo de respaldo " + destino + ".";
            return false;
        }
        dst << src.rdbuf();
        bool copiaCorrecta = !src.bad() && dst.good();
        dst.close();
        if (!copiaCorrecta || dst.fail()) {
            motivoFallo = "Fallo al copiar " + origen + " a " + destino + ".";
            return false;
        }
    }
    return true;
}
