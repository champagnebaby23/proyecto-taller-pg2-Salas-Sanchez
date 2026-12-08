#include "OperacionesReportes.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include <climits>
#include <cmath>
#include <cstring>
using namespace std;

// Garantiza que exista la carpeta de datos y que los archivos binarios de entidades existan y sean consistentes
bool OperacionesReportes::historialVehiculo(const char* placa,
                                            Vehiculo& vEncontrado,
                                            int desdeOrden,
                                            OrdenServicio ordenesVehiculo[],
                                            int& cantOrdenes, bool& hayMas,
                                            float& totalFacturado,
                                            string& motivoFallo) {
    motivoFallo.clear();
    if (!OperacionesVehiculos::buscarPorPlaca(placa, vEncontrado, motivoFallo)) {
        return false;
    }
    if (desdeOrden < 0) {
        motivoFallo = "El indice inicial del historial no puede ser negativo.";
        return false;
    }

    cantOrdenes = 0;
    hayMas = false;
    totalFacturado = 0.0f;

    int coincidencias = 0;
    bool error = false;
    if (!GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (!o.estaEliminado() && o.getIdVehiculo() == vEncontrado.getId()) {
            if (!OperacionesOrdenes::validarOrden(o)) {
                motivoFallo = "La orden #" + to_string(o.getId()) +
                              " contiene datos invalidos.";
                error = true;
                return false;
            }
            if (coincidencias >= desdeOrden && cantOrdenes < 100) {
                ordenesVehiculo[cantOrdenes++] = o;
            } else if (coincidencias - desdeOrden >= 100) {
                hayMas = true;
            }
            coincidencias++;
            if (strcmp(o.getEstado(), "CERRADA") == 0) {
                float totalOrden = 0.0f;
                if (!OperacionesOrdenes::calcularTotal(o, totalOrden) ||
                    !isfinite(totalFacturado + totalOrden)) {
                    motivoFallo = "El total facturado contiene un valor invalido o excede el limite numerico.";
                    error = true;
                    return false;
                }
                totalFacturado += totalOrden;
            }
        }
        return true;
    }, motivoFallo)) {
        return false;
    }

    return !error && motivoFallo.empty();
}

// Funcion que devuelve los 10 repuestos mas consumidos en orden descendente, con su codigo, nombre y cantidad de unidades consumidas
bool OperacionesReportes::topRepuestos(TopRepuesto top10[], int& cantEncontrados,
                                       string& motivoFallo) {
    cantEncontrados = 0;
    motivoFallo.clear();
    for (int i = 0; i < 10; i++) {
        top10[i].unidades = 0;
        top10[i].codigo[0] = '\0';
        top10[i].nombre[0] = '\0';
    }

    ArchivoHeader hOrd = {};
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, hOrd)) {
        motivoFallo = "No se pudo leer el header de ordenes.bin.";
        return false;
    }

    bool error = false;
    if (!GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& r) {
        int consumos = 0;
        string motivoInterno;
        bool errorInterno = false;

        if (!GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
            if (!OperacionesOrdenes::validarOrden(o)) {
                motivoInterno = "La orden #" + to_string(o.getId()) +
                                " contiene datos invalidos.";
                errorInterno = true;
                return false;
            }
            if (!o.estaEliminado() && strcmp(o.getEstado(), "CERRADA") == 0) {
                for (int k = 0; k < o.getNumDetalles(); k++) {
                    const DetalleOrden& det = o.getDetalle(k);
                    if (det.getIdRepuesto() == r.getId()) {
                        if (det.getCantidad() > INT_MAX - consumos) {
                            motivoInterno = "El total de unidades consumidas excede el limite numerico.";
                            errorInterno = true;
                            return false;
                        }
                        consumos += det.getCantidad();
                    }
                }
            }
            return true;
        }, motivoInterno)) {
            motivoFallo = motivoInterno;
            error = true;
            return false;
        }

        if (errorInterno || !motivoInterno.empty()) {
            motivoFallo = motivoInterno;
            error = true;
            return false;
        }

        if (consumos > 0) {
            TopRepuesto nuevo = {};
            strcpy(nuevo.codigo, r.getCodigo());
            strcpy(nuevo.nombre, r.getNombre());
            nuevo.unidades = consumos;

            for (int k = 0; k < 10; k++) {
                if (nuevo.unidades > top10[k].unidades) {
                    for (int m = 9; m > k; m--) {
                        top10[m] = top10[m - 1];
                    }
                    top10[k] = nuevo;
                    if (cantEncontrados < 10) cantEncontrados++;
                    break;
                }
            }
        }
        return true;
    }, motivoFallo)) {
        return false;
    }

    if (error || !motivoFallo.empty()) return false;
    return cantEncontrados > 0;
}

bool OperacionesReportes::facturacionMecanicos(FilaFacturacionMecanico filas[],
                                               int& cantFilas, bool& hayMas,
                                               string& motivoFallo) {
    cantFilas = 0;
    hayMas = false;
    motivoFallo.clear();

    ArchivoHeader hOrd = {};
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, hOrd)) {
        motivoFallo = "No se pudo leer el header de ordenes.bin.";
        return false;
    }

    int idx = 1;
    bool error = false;
    if (!GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& m) {
        if (!m.cadenasTerminadas()) {
            motivoFallo = "El mecanico ID #" + to_string(idx) +
                          " contiene una cadena sin terminador.";
            error = true;
            return false;
        }

        FilaFacturacionMecanico fila = {};
        strcpy(fila.nombre, m.getNombre());
        fila.dadoDeBaja = m.estaEliminado();
        fila.ordenesCerradas = 0;
        fila.totalManoObra = 0.0f;
        fila.totalRepuestos = 0.0f;

        string motivoInterno;
        bool errorInterno = false;
        if (!GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
            if (!OperacionesOrdenes::validarOrden(o)) {
                motivoInterno = "La orden #" + to_string(o.getId()) +
                                " contiene datos invalidos.";
                errorInterno = true;
                return false;
            }
            if (!o.estaEliminado() && o.getIdMecanico() == m.getId() &&
                strcmp(o.getEstado(), "CERRADA") == 0) {
                float totalOrden = 0.0f;
                if (!OperacionesOrdenes::calcularTotal(o, totalOrden)) {
                    motivoInterno = "La orden #" + to_string(o.getId()) +
                                    " contiene importes invalidos.";
                    errorInterno = true;
                    return false;
                }
                fila.ordenesCerradas++;
                fila.totalManoObra += o.getManoObra();
                for (int d = 0; d < o.getNumDetalles(); d++) {
                    fila.totalRepuestos += o.getDetalle(d).subtotal();
                }
                if (!isfinite(fila.totalManoObra) ||
                    !isfinite(fila.totalRepuestos)) {
                    motivoInterno = "La facturacion del mecanico excede el limite numerico.";
                    errorInterno = true;
                    return false;
                }
            }
            return true;
        }, motivoInterno)) {
            motivoFallo = motivoInterno;
            error = true;
            return false;
        }

        if (errorInterno || !motivoInterno.empty()) {
            motivoFallo = motivoInterno;
            error = true;
            return false;
        }

        if (cantFilas < MAX_RESULTADOS) {
            filas[cantFilas++] = fila;
        } else {
            hayMas = true;
            return false;
        }
        idx++;
        return true;
    }, motivoFallo)) {
        return false;
    }

    if (error || !motivoFallo.empty()) return false;
    return cantFilas > 0;
}
