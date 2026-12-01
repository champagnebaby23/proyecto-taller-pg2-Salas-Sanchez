#include "OperacionesOrdenes.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include <cmath>
#include <cstring>
#include <ctime>
#include <limits>
#include <vector>
using namespace std;

bool OperacionesOrdenes::abrir(int idVehiculo, int idMecanico,
                               const char* fechaApertura,
                               const char* descripcionFalla,
                               int kilometrajeIngreso,
                               OrdenServicio& resultado,
                               string& motivoFallo) {
    if (!Validaciones::fechaValidaISO(fechaApertura)) {
        motivoFallo = "La fecha de apertura debe ser una fecha real con formato YYYY-MM-DD.";
        return false;
    }
    if (!Validaciones::textoValido(descripcionFalla, 200)) {
        motivoFallo = "La descripcion de la falla esta vacia o excede el limite permitido.";
        return false;
    }

    Vehiculo v;
    bool elimV = false;
    long posV = 0;
    if (!OperacionesVehiculos::buscarPorID(idVehiculo, v, elimV, posV)) {
        motivoFallo = elimV
            ? "El vehiculo ingresado esta eliminado."
            : "El vehiculo con ID #" + to_string(idVehiculo) + " no existe.";
        return false;
    }

    Mecanico m;
    bool elimM = false;
    if (!OperacionesMecanicos::buscarPorID(idMecanico, m, elimM)) {
        motivoFallo = elimM
            ? "El mecanico esta dado de baja y no puede recibir nuevas ordenes."
            : "El mecanico con ID #" + to_string(idMecanico) + " no existe.";
        return false;
    }

    if (kilometrajeIngreso < v.getKilometraje()) {
        motivoFallo = "El kilometraje de ingreso (" +
                      to_string(kilometrajeIngreso) +
                      " km) no puede ser menor al kilometraje actual del vehiculo (" +
                      to_string(v.getKilometraje()) + " km).";
        return false;
    }

    int abiertasMecanico = 0;
    int idx = 1;
    bool conflicto = false;
    string motivoLectura;
    if (!GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (!validarOrden(o)) {
            motivoFallo = "La orden ID #" + to_string(idx) +
                          " contiene datos invalidos; no se pudo validar la apertura.";
            conflicto = true;
            return false;
        }
        if (!o.estaEliminado() && strcmp(o.getEstado(), "ABIERTA") == 0) {
            if (o.getIdVehiculo() == idVehiculo) {
                motivoFallo = "El vehiculo ya tiene la orden #" +
                              to_string(o.getId()) + " en estado ABIERTA.";
                conflicto = true;
                return false;
            }
            if (o.getIdMecanico() == idMecanico) {
                abiertasMecanico++;
            }
        }
        idx++;
        return true;
    }, motivoLectura)) {
        motivoFallo = "Error al leer el archivo de ordenes.";
        return false;
    }
    if (conflicto) return false;

    if (abiertasMecanico >= 3) {
        motivoFallo = "El mecanico " + string(m.getNombre()) +
                      " ya tiene 3 ordenes ABIERTAS asignadas (limite maximo alcanzado).";
        return false;
    }

    OrdenServicio nueva(idVehiculo, idMecanico, fechaApertura,
                        descripcionFalla, kilometrajeIngreso);
    if (!nueva.esCompleto()) {
        motivoFallo = "Los datos de la orden son invalidos.";
        return false;
    }

    Vehiculo vehiculoOriginal = v;
    v.setKilometraje(kilometrajeIngreso);
    if (!GestorArchivos::sobrescribir(RUTA_VEHICULOS, v)) {
        if (!GestorArchivos::sobrescribir(RUTA_VEHICULOS, vehiculoOriginal)) {
            motivoFallo = "Fallo al actualizar y restaurar el kilometraje. No se creo la orden; verifique la integridad.";
        } else {
            motivoFallo = "No se pudo actualizar el kilometraje; no se creo la orden.";
        }
        return false;
    }

    resultado = nueva;
    string motivoPersistencia;
    if (!GestorArchivos::guardar(RUTA_ORDENES, resultado, motivoPersistencia)) {
        if (!GestorArchivos::sobrescribir(RUTA_VEHICULOS, vehiculoOriginal)) {
            motivoFallo = "Fallo al crear la orden (" + motivoPersistencia +
                          ") y al restaurar el kilometraje. Verifique la integridad del sistema.";
        } else {
            motivoFallo = "Fallo al crear la orden (" + motivoPersistencia +
                          "); el kilometraje fue restaurado.";
        }
        return false;
    }
    return true;
}

bool OperacionesOrdenes::agregarRepuesto(int idOrden, int idRepuesto, int cantidad,
                                         string& motivoFallo) {
    if (cantidad <= 0) {
        motivoFallo = "La cantidad debe ser mayor a 0.";
        return false;
    }

    OrdenServicio o;
    if (!GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, o)) {
        motivoFallo = "La orden #" + to_string(idOrden) + " no existe.";
        return false;
    }
    if (!validarOrden(o)) {
        motivoFallo = "La orden contiene datos invalidos; ejecute la verificacion de integridad.";
        return false;
    }
    if (strcmp(o.getEstado(), "ABIERTA") != 0) {
        motivoFallo = "La orden se encuentra " + string(o.getEstado()) +
                      ". Solo se pueden agregar repuestos a ordenes ABIERTAS.";
        return false;
    }
    if (!o.dentroDelLimite()) {
        motivoFallo = "La orden tiene un numero de lineas de detalle invalido; ejecute la verificacion de integridad.";
        return false;
    }

    Repuesto r;
    bool elimR = false;
    if (!OperacionesRepuestos::buscarPorID(idRepuesto, r, elimR)) {
        motivoFallo = elimR ? "El repuesto seleccionado esta dado de baja."
                             : "El repuesto no existe.";
        return false;
    }
    if (r.getStock() < cantidad) {
        motivoFallo = "Stock insuficiente en inventario. Stock disponible: " +
                      to_string(r.getStock()) + " unidades.";
        return false;
    }

    int idxExistente = o.buscarIndiceDe(idRepuesto);
    if (idxExistente != -1) {
        if (cantidad > numeric_limits<int>::max() -
                           o.getDetalle(idxExistente).getCantidad()) {
            motivoFallo = "La cantidad acumulada excede el limite numerico permitido.";
            return false;
        }
    } else if (o.getNumDetalles() >= OrdenServicio::MAX_LINEAS) {
        motivoFallo = "Limite de " + to_string(OrdenServicio::MAX_LINEAS) +
                      " lineas de detalle alcanzado para esta orden.";
        return false;
    }

    OrdenServicio ordenOriginal = o;
    if (!o.agregarDetalle(idRepuesto, cantidad, r.getPrecio())) {
        motivoFallo = "No se pudo agregar la linea de detalle a la orden.";
        return false;
    }

    Repuesto repuestoOriginal = r;
    r.setStock(r.getStock() - cantidad);
    if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, r)) {
        if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, repuestoOriginal)) {
            motivoFallo = "Fallo al descontar el stock y al restaurar repuestos.bin. Verifique la integridad.";
        } else {
            motivoFallo = "Error al descontar el stock en repuestos.bin; no se modifico la orden.";
        }
        return false;
    }

    if (!GestorArchivos::sobrescribir(RUTA_ORDENES, o)) {
        bool stockRestaurado = GestorArchivos::sobrescribir(RUTA_REPUESTOS, repuestoOriginal);
        bool ordenRestaurada = GestorArchivos::sobrescribir(RUTA_ORDENES, ordenOriginal);
        if (!stockRestaurado || !ordenRestaurada) {
            motivoFallo = "Fallo al guardar la orden y al compensar una o mas escrituras. Verifique la integridad.";
        } else {
            motivoFallo = "Fallo al guardar la orden; el stock fue restaurado.";
        }
        return false;
    }

    return true;
}

bool OperacionesOrdenes::quitarRepuesto(int idOrden, int idRepuesto,
                                        string& motivoFallo) {
    OrdenServicio o;
    if (!GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, o)) {
        motivoFallo = "La orden #" + to_string(idOrden) + " no existe.";
        return false;
    }
    if (!validarOrden(o)) {
        motivoFallo = "La orden contiene datos invalidos; ejecute la verificacion de integridad.";
        return false;
    }
    if (strcmp(o.getEstado(), "ABIERTA") != 0) {
        motivoFallo = "La orden se encuentra " + string(o.getEstado()) +
                      ". Solo se pueden modificar ordenes ABIERTAS.";
        return false;
    }
    if (!o.dentroDelLimite()) {
        motivoFallo = "La orden tiene un numero de lineas de detalle invalido; ejecute la verificacion de integridad.";
        return false;
    }

    int idx = o.buscarIndiceDe(idRepuesto);
    if (idx == -1) {
        motivoFallo = "El repuesto ID #" + to_string(idRepuesto) +
                      " no se encuentra en el detalle de esta orden.";
        return false;
    }

    Repuesto r;
    if (!GestorArchivos::leerPorID(RUTA_REPUESTOS, idRepuesto, r) ||
        r.estaEliminado()) {
        motivoFallo = "No se pudo leer un repuesto activo para devolver las unidades al inventario.";
        return false;
    }

    int cantADevolver = o.getDetalle(idx).getCantidad();
    if (r.getStock() < 0 || cantADevolver <= 0 ||
        cantADevolver > numeric_limits<int>::max() - r.getStock()) {
        motivoFallo = "La cantidad a devolver produciria un stock invalido.";
        return false;
    }

    Repuesto repuestoOriginal = r;
    r.setStock(r.getStock() + cantADevolver);
    if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, r)) {
        if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, repuestoOriginal)) {
            motivoFallo = "Fallo al devolver el stock y al restaurar repuestos.bin. Verifique la integridad.";
        } else {
            motivoFallo = "No se pudo devolver el stock; la orden no fue modificada.";
        }
        return false;
    }

    OrdenServicio ordenOriginal = o;
    o.quitarDetalle(idRepuesto);

    if (!GestorArchivos::sobrescribir(RUTA_ORDENES, o)) {
        bool stockRestaurado = GestorArchivos::sobrescribir(RUTA_REPUESTOS, repuestoOriginal);
        bool ordenRestaurada = GestorArchivos::sobrescribir(RUTA_ORDENES, ordenOriginal);
        if (!stockRestaurado || !ordenRestaurada) {
            motivoFallo = "Fallo al quitar la linea y al compensar una o mas escrituras. Verifique la integridad.";
        } else {
            motivoFallo = "Fallo al guardar la orden; el stock fue restaurado.";
        }
        return false;
    }
    return true;
}

bool OperacionesOrdenes::cerrar(int idOrden, float manoObra,
                                string& motivoFallo) {
    OrdenServicio o;
    if (!GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, o)) {
        motivoFallo = "La orden #" + to_string(idOrden) + " no existe.";
        return false;
    }
    if (!validarOrden(o)) {
        motivoFallo = "La orden contiene datos invalidos; ejecute la verificacion de integridad.";
        return false;
    }
    if (strcmp(o.getEstado(), "ABIERTA") != 0) {
        motivoFallo = "La orden ya se encuentra " + string(o.getEstado()) +
                      ". Solo se pueden cerrar ordenes ABIERTAS.";
        return false;
    }
    if (!isfinite(manoObra) || manoObra < 0.0f) {
        motivoFallo = "El costo de mano de obra debe ser finito y mayor o igual a cero.";
        return false;
    }
    if (!o.dentroDelLimite()) {
        motivoFallo = "La orden tiene un numero de lineas de detalle invalido; ejecute la verificacion de integridad.";
        return false;
    }
    if (o.getNumDetalles() == 0 && manoObra <= 0.0f) {
        motivoFallo = "Una orden no puede cerrarse vacia: debe incluir al menos un repuesto o mano de obra > 0.";
        return false;
    }

    time_t ahora = time(nullptr);
    tm* fechaLocal = localtime(&ahora);
    char fechaCierre[11] = {};
    if (fechaLocal == nullptr ||
        strftime(fechaCierre, sizeof(fechaCierre), "%Y-%m-%d", fechaLocal) == 0 ||
        !o.setFechaCierre(fechaCierre)) {
        motivoFallo = "No se pudo obtener la fecha actual para cerrar la orden.";
        return false;
    }

    o.setManoObra(manoObra);
    o.setEstado("CERRADA");

    if (!GestorArchivos::sobrescribir(RUTA_ORDENES, o)) {
        motivoFallo = "Error al actualizar la orden en disco.";
        return false;
    }
    return true;
}

bool OperacionesOrdenes::anular(int idOrden, string& motivoFallo) {
    OrdenServicio o;
    if (!GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, o)) {
        motivoFallo = "La orden #" + to_string(idOrden) + " no existe.";
        return false;
    }
    if (!validarOrden(o)) {
        motivoFallo = "La orden contiene datos invalidos; ejecute la verificacion de integridad.";
        return false;
    }
    if (strcmp(o.getEstado(), "ANULADA") == 0) {
        motivoFallo = "La orden ya se encuentra ANULADA.";
        return false;
    }
    if (strcmp(o.getEstado(), "ABIERTA") != 0 &&
        strcmp(o.getEstado(), "CERRADA") != 0) {
        motivoFallo = "Estado de orden invalido para anulacion.";
        return false;
    }
    if (!o.dentroDelLimite()) {
        motivoFallo = "La orden tiene un numero de lineas de detalle invalido; ejecute la verificacion de integridad.";
        return false;
    }

    vector<int> idsRepuestos;
    vector<int> cantidades;
    for (int i = 0; i < o.getNumDetalles(); i++) {
        const DetalleOrden& detalle = o.getDetalle(i);
        if (detalle.getIdRepuesto() < 1 || detalle.getCantidad() <= 0) {
            motivoFallo = "La orden contiene una linea de detalle invalida; no se modifico el inventario.";
            return false;
        }
        size_t indice = 0;
        while (indice < idsRepuestos.size() &&
               idsRepuestos[indice] != detalle.getIdRepuesto()) {
            indice++;
        }
        if (indice == idsRepuestos.size()) {
            idsRepuestos.push_back(detalle.getIdRepuesto());
            cantidades.push_back(detalle.getCantidad());
        } else {
            if (detalle.getCantidad() >
                numeric_limits<int>::max() - cantidades[indice]) {
                motivoFallo = "La cantidad total a devolver excede el limite numerico permitido.";
                return false;
            }
            cantidades[indice] += detalle.getCantidad();
        }
    }

    vector<Repuesto> originales;
    vector<Repuesto> actualizados;
    for (size_t i = 0; i < idsRepuestos.size(); i++) {
        Repuesto r;
        bool eliminado = false;
        if (!OperacionesRepuestos::buscarPorID(idsRepuestos[i], r, eliminado)) {
            motivoFallo = eliminado
                ? "Un repuesto de la orden esta dado de baja; no se modifico el inventario."
                : "No se pudo leer un repuesto de la orden; no se modifico el inventario.";
            return false;
        }
        if (r.getStock() < 0 ||
            cantidades[i] > numeric_limits<int>::max() - r.getStock()) {
            motivoFallo = "La devolucion produciria un stock fuera de rango.";
            return false;
        }
        originales.push_back(r);
        r.setStock(r.getStock() + cantidades[i]);
        actualizados.push_back(r);
    }

    size_t repuestosEscritos = 0;
    for (size_t i = 0; i < actualizados.size(); i++) {
        if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, actualizados[i])) {
            repuestosEscritos = i + 1;
            bool compensacionCorrecta = true;
            for (size_t j = 0; j < repuestosEscritos; j++) {
                if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, originales[j])) {
                    compensacionCorrecta = false;
                }
            }
            motivoFallo = compensacionCorrecta
                ? "No se pudo actualizar un repuesto; los cambios anteriores fueron revertidos."
                : "Fallo al actualizar y revertir el inventario. Verifique la integridad del sistema.";
            return false;
        }
        repuestosEscritos = i + 1;
    }

    OrdenServicio ordenOriginal = o;
    o.setEstado("ANULADA");
    if (!GestorArchivos::sobrescribir(RUTA_ORDENES, o)) {
        bool compensacionCorrecta = true;
        for (size_t i = 0; i < repuestosEscritos; i++) {
            if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, originales[i])) {
                compensacionCorrecta = false;
            }
        }
        if (!GestorArchivos::sobrescribir(RUTA_ORDENES, ordenOriginal)) {
            compensacionCorrecta = false;
        }
        motivoFallo = compensacionCorrecta
            ? "No se pudo anular la orden; las devoluciones de stock fueron revertidas."
            : "Fallo al anular y compensar las escrituras. Verifique la integridad del sistema.";
        return false;
    }
    return true;
}

bool OperacionesOrdenes::validarDetalle(const OrdenServicio& o) {
    return o.detallesValidos();
}

bool OperacionesOrdenes::validarOrden(const OrdenServicio& o) {
    return o.cadenasTerminadas() &&
           Validaciones::fechaValidaISO(o.getFechaApertura()) &&
           (o.getFechaCierre()[0] == '\0' ||
            Validaciones::fechaValidaISO(o.getFechaCierre())) &&
           Validaciones::estadoOrdenValido(o.getEstado()) &&
           isfinite(o.getManoObra()) && o.getManoObra() >= 0.0f &&
           o.detallesValidos();
}

bool OperacionesOrdenes::calcularTotal(const OrdenServicio& o, float& total) {
    if (!validarOrden(o)) return false;
    float calculado = o.calcularTotal();
    if (calculado < 0.0f || !isfinite(calculado)) return false;
    total = calculado;
    return true;
}

bool OperacionesOrdenes::buscarPorID(int id, OrdenServicio& resultado,
                                     long* posicionBytes) {
    if (!GestorArchivos::leerPorID(RUTA_ORDENES, id, resultado, posicionBytes)) {
        return false;
    }
    return !resultado.estaEliminado();
}

bool OperacionesOrdenes::listarPorEstado(const char* estado,
                                         OrdenServicio resultados[],
                                         int& cantidad, bool& hayMas,
                                         string& motivoFallo) {
    cantidad = 0;
    hayMas = false;
    motivoFallo.clear();

    if (!Validaciones::estadoOrdenValido(estado)) {
        motivoFallo = "El estado solicitado no es valido.";
        return false;
    }

    bool errorValidacion = false;
    if (!GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (!validarOrden(o)) {
            motivoFallo = "La orden #" + to_string(o.getId()) +
                          " contiene datos invalidos.";
            errorValidacion = true;
            return false;
        }
        if (!o.estaEliminado() && strcmp(o.getEstado(), estado) == 0) {
            if (cantidad < MAX_RESULTADOS) {
                resultados[cantidad++] = o;
            } else {
                hayMas = true;
                return false;
            }
        }
        return true;
    }, motivoFallo)) {
        return false;
    }

    if (errorValidacion || !motivoFallo.empty()) return false;
    return cantidad > 0;
}
