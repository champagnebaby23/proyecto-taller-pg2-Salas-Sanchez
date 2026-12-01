#include "OperacionesRepuestos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Formatos.hpp"
#include <cmath>
#include <cstring>
#include <limits>
using namespace std;

bool OperacionesRepuestos::registrar(Repuesto& datos, string& motivoFallo) {
    if (!datos.cadenasTerminadas() || datos.getCodigo()[0] == '\0' ||
        datos.getNombre()[0] == '\0' || datos.getMarca()[0] == '\0') {
        motivoFallo = "Los datos del repuesto contienen cadenas vacias o sin terminador.";
        return false;
    }
    if (!isfinite(datos.getPrecio()) || datos.getPrecio() <= 0.0f) {
        motivoFallo = "El precio unitario debe ser mayor a 0.";
        return false;
    }
    if (datos.getStock() < 0) {
        motivoFallo = "El stock inicial no puede ser negativo.";
        return false;
    }
    if (datos.getStockMinimo() < 0) {
        motivoFallo = "El stock minimo de alerta no puede ser negativo.";
        return false;
    }

    // Nivel 3: codigo unico entre repuestos activos
    Repuesto existente;
    string motivoBusqueda;
    if (buscarPorCodigo(datos.getCodigo(), existente, motivoBusqueda)) {
        motivoFallo = "Ya existe un repuesto activo registrado con el codigo '" +
                      string(datos.getCodigo()) + "'.";
        return false;
    }
    if (!motivoBusqueda.empty()) {
        motivoFallo = motivoBusqueda;
        return false;
    }

    if (!GestorArchivos::guardar(RUTA_REPUESTOS, datos, motivoFallo)) {
        return false;
    }
    return true;
}

bool OperacionesRepuestos::buscarPorID(int id, Repuesto& resultado,
                                       bool& fueEliminado, long* posicionBytes) {
    fueEliminado = false;
    if (!GestorArchivos::leerPorID(RUTA_REPUESTOS, id, resultado, posicionBytes)) {
        return false;
    }
    if (resultado.estaEliminado()) {
        fueEliminado = true;
        return false;
    }
    return true;
}

bool OperacionesRepuestos::obtenerHistorico(int id, Repuesto& resultado) {
    return GestorArchivos::leerPorID(RUTA_REPUESTOS, id, resultado, nullptr);
}

bool OperacionesRepuestos::buscarPorCodigo(const char* codigo, Repuesto& resultado,
                                           string& motivoFallo) {
    motivoFallo.clear();
    if (codigo == nullptr) {
        motivoFallo = "El codigo de busqueda es nulo.";
        return false;
    }

    bool encontrado = false;
    int idx = 1;
    if (!GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& r) {
        if (!r.cadenasTerminadas()) {
            motivoFallo = "El repuesto ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            return false;
        }
        if (!r.estaEliminado() && strcmp(r.getCodigo(), codigo) == 0) {
            resultado = r;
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

bool OperacionesRepuestos::buscarPorNombreParcial(const char* subcadena,
                                                  Repuesto resultados[],
                                                  int& cantidad, bool& hayMas,
                                                  string& motivoFallo) {
    cantidad = 0;
    hayMas = false;
    motivoFallo.clear();

    int idx = 1;
    if (!GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& r) {
        if (!r.cadenasTerminadas()) {
            motivoFallo = "El repuesto ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            return false;
        }
        if (!r.estaEliminado() &&
            Formatos::contieneSubcadena(r.getNombre(), subcadena)) {
            if (cantidad < MAX_RESULTADOS) {
                resultados[cantidad++] = r;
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

bool OperacionesRepuestos::registrarEntradaMercancia(int idRepuesto,
                                                     int cantidadAdicional,
                                                     string& motivoFallo) {
    if (cantidadAdicional <= 0) {
        motivoFallo = "La cantidad a ingresar debe ser mayor a 0.";
        return false;
    }

    Repuesto r;
    bool elim = false;
    if (!buscarPorID(idRepuesto, r, elim)) {
        motivoFallo = elim ? "El repuesto se encuentra dado de baja."
                           : "El repuesto no existe.";
        return false;
    }
    if (r.getStock() < 0 ||
        cantidadAdicional > numeric_limits<int>::max() - r.getStock()) {
        motivoFallo = "La entrada excede el stock maximo permitido.";
        return false;
    }
    r.setStock(r.getStock() + cantidadAdicional);
    if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, r)) {
        motivoFallo = "Error al actualizar el stock en el archivo de repuestos.";
        return false;
    }
    return true;
}

bool OperacionesRepuestos::listar(Repuesto resultados[], int& cantidad,
                                  bool& hayMas, string& motivoFallo) {
    cantidad = 0;
    hayMas = false;
    motivoFallo.clear();

    int idx = 1;
    if (!GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& r) {
        if (!r.cadenasTerminadas()) {
            motivoFallo = "El repuesto ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            return false;
        }
        if (!r.estaEliminado()) {
            if (cantidad < MAX_RESULTADOS) {
                resultados[cantidad++] = r;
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

bool OperacionesRepuestos::cambiarPrecio(int idRepuesto, float nuevoPrecio,
                                         string& motivoFallo) {
    if (!isfinite(nuevoPrecio) || nuevoPrecio <= 0.0f) {
        motivoFallo = "El precio debe ser estrictamente mayor a 0.";
        return false;
    }

    Repuesto r;
    bool elim = false;
    if (!buscarPorID(idRepuesto, r, elim)) {
        motivoFallo = elim ? "El repuesto fue dado de baja."
                           : "El repuesto no existe.";
        return false;
    }

    if (!r.setPrecio(nuevoPrecio)) {
        motivoFallo = "El precio debe ser estrictamente mayor a 0.";
        return false;
    }
    if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, r)) {
        motivoFallo = "Error al actualizar el precio en repuestos.bin.";
        return false;
    }
    return true;
}

bool OperacionesRepuestos::eliminar(int id, string& motivoFallo) {
    Repuesto r;
    bool elim = false;
    if (!buscarPorID(id, r, elim)) {
        motivoFallo = elim ? "El repuesto ya fue eliminado previamente."
                           : "El repuesto no existe.";
        return false;
    }

    bool bloqueo = false;
    string motivoLectura;
    if (!GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (!OperacionesOrdenes::validarOrden(o)) {
            motivoFallo = "La orden #" + to_string(o.getId()) +
                          " contiene datos invalidos; ejecute la verificacion de integridad.";
            bloqueo = true;
            return false;
        }
        if (o.buscarIndiceDe(id) != -1) {
            motivoFallo = "No se puede eliminar: el repuesto figura en el detalle de la Orden #" +
                          to_string(o.getId()) + " (Estado: " + o.getEstado() + ").";
            bloqueo = true;
            return false;
        }
        return true;
    }, motivoLectura)) {
        motivoFallo = "No se pudo verificar ordenes.bin; no se elimino el repuesto.";
        return false;
    }

    if (bloqueo) return false;

    if (!GestorArchivos::marcarEliminado<Repuesto>(RUTA_REPUESTOS, id, motivoFallo)) {
        return false;
    }
    return true;
}
