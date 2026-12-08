#include "OrdenServicio.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cmath>
#include <cstring>
#include <limits>
using namespace std;

namespace {
void copiarCampo(char* destino, size_t tamDestino, const char* origen) {
    memset(destino, 0, tamDestino);
    strcpy(destino, origen);
}
} // namespace

// Constructores
OrdenServicio::OrdenServicio()
    : id(0),
      idVehiculo(0),
      idMecanico(0),
      fechaApertura{},
      fechaCierre{},
      estado{},
      descripcionFalla{},
      kilometrajeIngreso(0),
      manoObra(0.0f),
      detalles{},
      numDetalles(0),
      eliminado(false),
      fechaCreacion(0),
      fechaUltimaModificacion(0) {}

OrdenServicio::OrdenServicio(int idVehiculo, int idMecanico,
                             const char* fechaApertura,
                             const char* descripcionFalla, int kmIngreso)
    : id(0),
      idVehiculo(idVehiculo >= 1 ? idVehiculo : 0),
      idMecanico(idMecanico >= 1 ? idMecanico : 0),
      fechaApertura{},
      fechaCierre{},
      estado{},
      descripcionFalla{},
      kilometrajeIngreso(kmIngreso >= 0 ? kmIngreso : -1),
      manoObra(0.0f),
      detalles{},
      numDetalles(0),
      eliminado(false),
      fechaCreacion(0),
      fechaUltimaModificacion(0) {
    if (Validaciones::fechaValidaISO(fechaApertura)) {
        copiarCampo(this->fechaApertura, sizeof(this->fechaApertura), fechaApertura);
    }
    copiarCampo(this->estado, sizeof(this->estado), "ABIERTA");
    if (Validaciones::textoValido(descripcionFalla,
                                  static_cast<int>(sizeof(this->descripcionFalla)))) {
        copiarCampo(this->descripcionFalla, sizeof(this->descripcionFalla),
                    descripcionFalla);
    }
}

// Getters
int OrdenServicio::getId() const { return id; }
int OrdenServicio::getIdVehiculo() const { return idVehiculo; }
int OrdenServicio::getIdMecanico() const { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const { return fechaCierre; }
const char* OrdenServicio::getEstado() const { return estado; }
const char* OrdenServicio::getDescripcionFalla() const { return descripcionFalla; }
int OrdenServicio::getKilometrajeIngreso() const { return kilometrajeIngreso; }
float OrdenServicio::getManoObra() const { return manoObra; }
int OrdenServicio::getNumDetalles() const { return numDetalles; }

const DetalleOrden& OrdenServicio::getDetalle(int indice) const {
    static const DetalleOrden detalleVacio;
    if (indice < 0 || indice >= numDetalles || indice >= MAX_LINEAS) {
        return detalleVacio;
    }
    return detalles[indice];
}

bool OrdenServicio::estaEliminado() const { return eliminado; }
time_t OrdenServicio::getFechaCreacion() const { return fechaCreacion; }
time_t OrdenServicio::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool OrdenServicio::setManoObra(float mo) {
    if (!isfinite(mo) || mo < 0.0f) {
        return false;
    }
    manoObra = mo;
    return true;
}

bool OrdenServicio::setEstado(const char* est) {
    if (!Validaciones::textoValido(est, static_cast<int>(sizeof(estado))) ||
        !Validaciones::estadoOrdenValido(est)) {
        return false;
    }
    copiarCampo(estado, sizeof(estado), est);
    return true;
}

bool OrdenServicio::setFechaCierre(const char* f) {
    if (!Validaciones::fechaValidaISO(f)) {
        return false;
    }
    copiarCampo(fechaCierre, sizeof(fechaCierre), f);
    return true;
}

int OrdenServicio::buscarIndiceDe(int idRepuesto) const {
    if (!dentroDelLimite()) return -1;
    for (int i = 0; i < numDetalles; i++) {
        if (detalles[i].getIdRepuesto() == idRepuesto) {
            return i;
        }
    }
    return -1;
}

bool OrdenServicio::acumularDetalle(int idRepuesto, int cantidadAdicional) {
    if (cantidadAdicional <= 0 || !dentroDelLimite()) {
        return false;
    }
    int idx = buscarIndiceDe(idRepuesto);
    if (idx == -1) {
        return false;
    }
    int actual = detalles[idx].getCantidad();
    if (actual <= 0 || cantidadAdicional > numeric_limits<int>::max() - actual) {
        return false;
    }
    return detalles[idx].setCantidad(actual + cantidadAdicional);
}

bool OrdenServicio::agregarDetalle(int idRepuesto, int cantidad, float precioUnitario) {
    if (idRepuesto < 1 || cantidad <= 0 ||
        !isfinite(precioUnitario) || precioUnitario <= 0.0f ||
        !dentroDelLimite()) {
        return false;
    }

    int idx = buscarIndiceDe(idRepuesto);
    if (idx != -1) {
        // Conserva el precio historico de la primera vez que se agrego
        return acumularDetalle(idRepuesto, cantidad);
    }

    if (numDetalles >= MAX_LINEAS) {
        return false;
    }

    detalles[numDetalles] = DetalleOrden(idRepuesto, cantidad, precioUnitario);
    numDetalles++;
    return true;
}

bool OrdenServicio::quitarDetalle(int idRepuesto) {
    if (!dentroDelLimite()) {
        return false;
    }
    int idx = buscarIndiceDe(idRepuesto);
    if (idx == -1) {
        return false;
    }

    for (int i = idx; i < numDetalles - 1; i++) {
        detalles[i] = detalles[i + 1];
    }
    detalles[numDetalles - 1] = DetalleOrden();
    numDetalles--;
    return true;
}


float OrdenServicio::calcularTotal() const {
    if (!detallesValidos() || !isfinite(manoObra) || manoObra < 0.0f) {
        return -1.0f;
    }
    double suma = manoObra;
    for (int i = 0; i < numDetalles; i++) {
        suma += static_cast<double>(detalles[i].getCantidad()) *
                static_cast<double>(detalles[i].getPrecioUnitario());
        if (!isfinite(suma) || suma > numeric_limits<float>::max()) {
            return -1.0f;
        }
    }
    return static_cast<float>(suma);
}

bool OrdenServicio::detallesValidos() const {
    if (!dentroDelLimite()) return false;
    for (int i = 0; i < numDetalles; i++) {
        if (!detalles[i].esValido()) {
            return false;
        }
    }
    return true;
}

bool OrdenServicio::dentroDelLimite() const {
    return numDetalles >= 0 && numDetalles <= MAX_LINEAS;
}

void OrdenServicio::setId(int nuevoId) { id = nuevoId; }
void OrdenServicio::setEliminado(bool e) { eliminado = e; }
void OrdenServicio::marcarComoEliminado() { eliminado = true; }
void OrdenServicio::setFechaCreacion(time_t t) { fechaCreacion = t; }
void OrdenServicio::setFechaUltimaModificacion(time_t t) { fechaUltimaModificacion = t; }

bool OrdenServicio::cadenasTerminadas() const {
    return Formatos::cadenaTerminada(fechaApertura, sizeof(fechaApertura)) &&
           Formatos::cadenaTerminada(fechaCierre, sizeof(fechaCierre)) &&
           Formatos::cadenaTerminada(estado, sizeof(estado)) &&
           Formatos::cadenaTerminada(descripcionFalla, sizeof(descripcionFalla));
}

bool OrdenServicio::esCompleto() const {
    return cadenasTerminadas() &&
           idVehiculo >= 1 &&
           idMecanico >= 1 &&
           kilometrajeIngreso >= 0 &&
           Validaciones::fechaValidaISO(fechaApertura) &&
           (fechaCierre[0] == '\0' || Validaciones::fechaValidaISO(fechaCierre)) &&
           Validaciones::estadoOrdenValido(estado) &&
           descripcionFalla[0] != '\0' &&
           isfinite(manoObra) &&
           manoObra >= 0.0f &&
           detallesValidos();
}

size_t OrdenServicio::tamano() {
    return sizeof(OrdenServicio);
}
