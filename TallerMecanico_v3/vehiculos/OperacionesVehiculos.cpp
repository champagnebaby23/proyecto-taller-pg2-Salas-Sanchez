#include "OperacionesVehiculos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"
#include <cstring>
using namespace std;

bool OperacionesVehiculos::agregar(Vehiculo& datos, string& motivoFallo) {
    if (!datos.cadenasTerminadas() || datos.getPlaca()[0] == '\0') {
        motivoFallo = "Los datos del vehiculo contienen una placa vacia o cadenas sin terminador.";
        return false;
    }
    if (!Validaciones::enRangoEntero(datos.getAnio(), 1950, 2027)) {
        motivoFallo = "El anio de fabricacion debe estar comprendido entre 1950 y 2027.";
        return false;
    }
    if (datos.getKilometraje() < 0) {
        motivoFallo = "El kilometraje no puede ser un valor negativo.";
        return false;
    }
    if (!datos.esCompleto()) {
        motivoFallo = "Los datos obligatorios del vehiculo estan incompletos o son invalidos.";
        return false;
    }

    // Nivel 3: placa unica entre los vehiculos activos
    Vehiculo existente;
    string motivoBusqueda;
    if (buscarPorPlaca(datos.getPlaca(), existente, motivoBusqueda)) {
        motivoFallo = "Ya existe un vehiculo activo registrado con la placa '" +
                      string(datos.getPlaca()) + "'.";
        return false;
    }
    if (!motivoBusqueda.empty()) {
        motivoFallo = motivoBusqueda;
        return false;
    }

    if (!GestorArchivos::guardar(RUTA_VEHICULOS, datos, motivoFallo)) {
        return false;
    }
    return true;
}

bool OperacionesVehiculos::buscarPorID(int id, Vehiculo& resultado,
                                       bool& fueEliminado, long& posicionBytes) {
    fueEliminado = false;
    posicionBytes = 0;

    if (!GestorArchivos::leerPorID(RUTA_VEHICULOS, id, resultado, &posicionBytes)) {
        return false;
    }

    if (resultado.estaEliminado()) {
        fueEliminado = true;
        return false;
    }
    return true;
}

bool OperacionesVehiculos::buscarPorPlaca(const char* placa, Vehiculo& resultado,
                                          string& motivoFallo) {
    motivoFallo.clear();
    if (placa == nullptr) {
        motivoFallo = "La placa de busqueda es nula.";
        return false;
    }

    bool encontrado = false;
    int idx = 1;
    if (!GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        if (!v.cadenasTerminadas()) {
            motivoFallo = "El vehiculo ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            return false;
        }
        if (!v.estaEliminado() && strcmp(v.getPlaca(), placa) == 0) {
            resultado = v;
            encontrado = true;
            return false;
        }
        idx++;
        return true;
    }, motivoFallo)) {
        return false;
    }

    if (!motivoFallo.empty()) return false;
    return encontrado;
}

bool OperacionesVehiculos::buscarPorPropietario(const char* subcadena,
                                                Vehiculo resultados[],
                                                int& cantidad, bool& hayMas,
                                                string& motivoFallo) {
    cantidad = 0;
    hayMas = false;
    motivoFallo.clear();

    int idx = 1;
    if (!GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        if (!v.cadenasTerminadas()) {
            motivoFallo = "El vehiculo ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            return false;
        }
        if (!v.estaEliminado() &&
            Formatos::contieneSubcadena(v.getNombrePropietario(), subcadena)) {
            if (cantidad < MAX_RESULTADOS) {
                resultados[cantidad++] = v;
            } else {
                hayMas = true;
                return false;
            }
        }
        idx++;
        return true;
    }, motivoFallo)) {
        return false;
    }

    if (!motivoFallo.empty()) return false;
    return cantidad > 0;
}

bool OperacionesVehiculos::listar(Vehiculo resultados[], int& cantidad,
                                  bool& hayMas, string& motivoFallo) {
    cantidad = 0;
    hayMas = false;
    motivoFallo.clear();

    int idx = 1;
    if (!GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        if (!v.cadenasTerminadas()) {
            motivoFallo = "El vehiculo ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            return false;
        }
        if (!v.estaEliminado()) {
            if (cantidad < MAX_RESULTADOS) {
                resultados[cantidad++] = v;
            } else {
                hayMas = true;
                return false;
            }
        }
        idx++;
        return true;
    }, motivoFallo)) {
        return false;
    }

    if (!motivoFallo.empty()) return false;
    return cantidad > 0;
}

bool OperacionesVehiculos::actualizar(int id, const Vehiculo& datosNuevos,
                                      string& motivoFallo) {
    if (!datosNuevos.cadenasTerminadas()) {
        motivoFallo = "Los nuevos datos del vehiculo contienen cadenas sin terminador.";
        return false;
    }

    Vehiculo vActual;
    bool elim = false;
    long pos = 0;
    if (!buscarPorID(id, vActual, elim, pos)) {
        motivoFallo = elim ? "El vehiculo fue eliminado logicamente."
                           : "El vehiculo no existe.";
        return false;
    }

    if (!Validaciones::enRangoEntero(datosNuevos.getAnio(), 1950, 2027)) {
        motivoFallo = "El ano del vehiculo debe estar entre 1950 y 2027.";
        return false;
    }

    // No cambia placa, kilometraje ni ID
    if (!vActual.setMarca(datosNuevos.getMarca()) ||
        !vActual.setModelo(datosNuevos.getModelo()) ||
        !vActual.setAnio(datosNuevos.getAnio()) ||
        !vActual.setNombrePropietario(datosNuevos.getNombrePropietario()) ||
        !vActual.setCedulaPropietario(datosNuevos.getCedulaPropietario()) ||
        !vActual.setTelefonoPropietario(datosNuevos.getTelefonoPropietario())) {
        motivoFallo = "Los nuevos datos del vehiculo contienen valores invalidos.";
        return false;
    }

    if (!GestorArchivos::sobrescribir(RUTA_VEHICULOS, vActual)) {
        motivoFallo = "Fallo al escribir la actualizacion en el archivo de vehiculos.";
        return false;
    }
    return true;
}

bool OperacionesVehiculos::eliminar(int id, string& motivoFallo) {
    Vehiculo v;
    bool elim = false;
    long pos = 0;
    if (!buscarPorID(id, v, elim, pos)) {
        motivoFallo = elim ? "El vehiculo ya se encuentra eliminado."
                           : "El vehiculo no existe.";
        return false;
    }

    // Solo una orden ABIERTA bloquea la baja logica
    string motivoLectura;
    int idx = 1;
    bool bloqueoEncontrado = false;
    if (!GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (!OperacionesOrdenes::validarOrden(o)) {
            motivoFallo = "La orden ID #" + to_string(idx) +
                          " contiene datos invalidos; no se elimino el vehiculo.";
            bloqueoEncontrado = true;
            return false;
        }
        if (!o.estaEliminado() && o.getIdVehiculo() == id &&
            strcmp(o.getEstado(), "ABIERTA") == 0) {
            motivoFallo = "No se puede eliminar el vehiculo porque tiene registrada la orden #" +
                          to_string(o.getId()) + " en estado ABIERTA.";
            bloqueoEncontrado = true;
            return false;
        }
        idx++;
        return true;
    }, motivoLectura)) {
        motivoFallo = "No se pudo verificar ordenes.bin; no se elimino el vehiculo.";
        return false;
    }

    if (bloqueoEncontrado) return false;

    if (!GestorArchivos::marcarEliminado<Vehiculo>(RUTA_VEHICULOS, id, motivoFallo)) {
        return false;
    }
    return true;
}
