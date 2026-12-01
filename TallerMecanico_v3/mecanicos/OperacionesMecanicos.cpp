#include "OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Validaciones.hpp"
#include <cstring>
using namespace std;

bool OperacionesMecanicos::registrar(Mecanico& datos, string& motivoFallo) {
    if (!datos.cadenasTerminadas() || datos.getNombre()[0] == '\0' ||
        datos.getCedula()[0] == '\0') {
        motivoFallo = "Los datos del mecanico contienen cadenas vacias o sin terminador.";
        return false;
    }
    if (!Validaciones::especialidadValida(datos.getEspecialidad())) {
        motivoFallo = "Especialidad invalida. Debe ser MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION o GENERAL.";
        return false;
    }
    if (!Validaciones::fechaValidaISO(datos.getFechaIngreso())) {
        motivoFallo = "La fecha de ingreso debe ser una fecha real con formato YYYY-MM-DD.";
        return false;
    }

    // Cedula unica historica (incluye dados de baja)
    int idx = 1;
    bool conflicto = false;
    if (!GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& existente) {
        if (!existente.cadenasTerminadas()) {
            motivoFallo = "El mecanico ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            conflicto = true;
            return false;
        }
        if (strcmp(existente.getCedula(), datos.getCedula()) == 0) {
            motivoFallo = "La cedula '" + string(datos.getCedula()) +
                          "' ya fue registrada, incluso si el mecanico esta dado de baja.";
            conflicto = true;
            return false;
        }
        idx++;
        return true;
    }, motivoFallo)) {
        return false;
    }

    if (conflicto) return false;

    if (!GestorArchivos::guardar(RUTA_MECANICOS, datos, motivoFallo)) {
        return false;
    }
    return true;
}

bool OperacionesMecanicos::buscarPorID(int id, Mecanico& resultado,
                                       bool& fueEliminado, long* posicionBytes) {
    fueEliminado = false;
    if (!GestorArchivos::leerPorID(RUTA_MECANICOS, id, resultado, posicionBytes)) {
        return false;
    }
    if (resultado.estaEliminado()) {
        fueEliminado = true;
        return false;
    }
    return true;
}

bool OperacionesMecanicos::obtenerHistorico(int id, Mecanico& resultado) {
    return GestorArchivos::leerPorID(RUTA_MECANICOS, id, resultado, nullptr);
}

bool OperacionesMecanicos::buscarPorCedula(const char* cedula, Mecanico& resultado,
                                           string& motivoFallo) {
    motivoFallo.clear();
    if (cedula == nullptr) {
        motivoFallo = "La cedula de busqueda es nula.";
        return false;
    }

    bool encontrado = false;
    int idx = 1;
    if (!GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& m) {
        if (!m.cadenasTerminadas()) {
            motivoFallo = "El mecanico ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            return false;
        }
        if (!m.estaEliminado() && strcmp(m.getCedula(), cedula) == 0) {
            resultado = m;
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

bool OperacionesMecanicos::contarOrdenesAbiertas(int idMecanico, int& total,
                                                 string& motivoFallo) {
    total = 0;
    motivoFallo.clear();

    int idx = 1;
    if (!GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (!OperacionesOrdenes::validarOrden(o)) {
            motivoFallo = "La orden ID #" + to_string(idx) +
                          " contiene datos invalidos.";
            return false;
        }
        if (!o.estaEliminado() && o.getIdMecanico() == idMecanico &&
            strcmp(o.getEstado(), "ABIERTA") == 0) {
            total++;
        }
        idx++;
        return true;
    }, motivoFallo)) {
        return false;
    }

    return motivoFallo.empty();
}

bool OperacionesMecanicos::listar(Mecanico resultados[], int& cantidad,
                                  bool& hayMas, string& motivoFallo) {
    cantidad = 0;
    hayMas = false;
    motivoFallo.clear();

    int idx = 1;
    if (!GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& m) {
        if (!m.cadenasTerminadas()) {
            motivoFallo = "El mecanico ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            return false;
        }
        if (cantidad < MAX_RESULTADOS) {
            resultados[cantidad++] = m;
        } else {
            hayMas = true;
            return false;
        }
        idx++;
        return true;
    }, motivoFallo)) {
        return false;
    }

    if (!motivoFallo.empty()) return false;
    return cantidad > 0;
}

bool OperacionesMecanicos::eliminar(int id, string& motivoFallo) {
    Mecanico m;
    bool fueEliminado = false;
    if (!buscarPorID(id, m, fueEliminado)) {
        motivoFallo = fueEliminado ? "El mecanico ya fue dado de baja previamente."
                                   : "El mecanico no existe.";
        return false;
    }

    int abiertas = 0;
    if (!contarOrdenesAbiertas(id, abiertas, motivoFallo)) {
        return false;
    }
    if (abiertas > 0) {
        motivoFallo = "No se puede dar de baja: el mecanico tiene " +
                      to_string(abiertas) + " orden(es) ABIERTA(S).";
        return false;
    }

    if (!GestorArchivos::marcarEliminado<Mecanico>(RUTA_MECANICOS, id, motivoFallo)) {
        return false;
    }
    return true;
}
