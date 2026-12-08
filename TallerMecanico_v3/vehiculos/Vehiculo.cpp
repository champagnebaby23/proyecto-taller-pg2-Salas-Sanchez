#include "Vehiculo.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>
using namespace std;

namespace {
void copiarCampo(char* destino, size_t tamDestino, const char* origen) {
    memset(destino, 0, tamDestino);
    strcpy(destino, origen);
}
} // namespace

Vehiculo::Vehiculo() {
    memset(this, 0, sizeof(Vehiculo));
}

// Constructor
Vehiculo::Vehiculo(const char* placa, const char* marca, const char* modelo,
                   int anio, int kilometraje, const char* nombreProp,
                   const char* cedulaProp, const char* telProp) {
    memset(this, 0, sizeof(Vehiculo));
    if (Validaciones::textoValido(placa, static_cast<int>(sizeof(this->placa)))) {
        copiarCampo(this->placa, sizeof(this->placa), placa);
    }
    setMarca(marca);
    setModelo(modelo);
    setAnio(anio);
    if (!setKilometraje(kilometraje)) {
        this->kilometraje = -1;
    }
    setNombrePropietario(nombreProp);
    setCedulaPropietario(cedulaProp);
    setTelefonoPropietario(telProp);
}

// Getters
int Vehiculo::getId() const { return id; }
const char* Vehiculo::getPlaca() const { return placa; }
const char* Vehiculo::getMarca() const { return marca; }
const char* Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }
int Vehiculo::getKilometraje() const { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
bool Vehiculo::estaEliminado() const { return eliminado; }
time_t Vehiculo::getFechaCreacion() const { return fechaCreacion; }
time_t Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// Setters
bool Vehiculo::setMarca(const char* m) {
    if (!Validaciones::textoValido(m, static_cast<int>(sizeof(marca)))) {
        return false;
    }
    copiarCampo(marca, sizeof(marca), m);
    return true;
}

bool Vehiculo::setModelo(const char* m) {
    if (!Validaciones::textoValido(m, static_cast<int>(sizeof(modelo)))) {
        return false;
    }
    copiarCampo(modelo, sizeof(modelo), m);
    return true;
}

bool Vehiculo::setAnio(int a) {
    if (!Validaciones::enRangoEntero(a, 1950, 2027)) {
        return false;
    }
    anio = a;
    return true;
}

bool Vehiculo::setKilometraje(int km) {
    if (km < 0) {
        return false;
    }
    kilometraje = km;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* nombre) {
    if (!Validaciones::textoValido(nombre, static_cast<int>(sizeof(nombrePropietario)))) {
        return false;
    }
    copiarCampo(nombrePropietario, sizeof(nombrePropietario), nombre);
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* cedula) {
    if (!Validaciones::textoValido(cedula, static_cast<int>(sizeof(cedulaPropietario)))) {
        return false;
    }
    copiarCampo(cedulaPropietario, sizeof(cedulaPropietario), cedula);
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* tel) {
    if (!Validaciones::textoValido(tel, static_cast<int>(sizeof(telefonoPropietario)))) {
        return false;
    }
    copiarCampo(telefonoPropietario, sizeof(telefonoPropietario), tel);
    return true;
}

void Vehiculo::setId(int nuevoId) { id = nuevoId; }
void Vehiculo::setEliminado(bool e) { eliminado = e; }
void Vehiculo::marcarComoEliminado() { eliminado = true; }
void Vehiculo::setFechaCreacion(time_t t) { fechaCreacion = t; }
void Vehiculo::setFechaUltimaModificacion(time_t t) { fechaUltimaModificacion = t; }

bool Vehiculo::cadenasTerminadas() const {
    return Formatos::cadenaTerminada(placa, sizeof(placa)) &&
           Formatos::cadenaTerminada(marca, sizeof(marca)) &&
           Formatos::cadenaTerminada(modelo, sizeof(modelo)) &&
           Formatos::cadenaTerminada(nombrePropietario, sizeof(nombrePropietario)) &&
           Formatos::cadenaTerminada(cedulaPropietario, sizeof(cedulaPropietario)) &&
           Formatos::cadenaTerminada(telefonoPropietario, sizeof(telefonoPropietario));
}

bool Vehiculo::esCompleto() const {
    return cadenasTerminadas() &&
           placa[0] != '\0' &&
           marca[0] != '\0' &&
           modelo[0] != '\0' &&
           nombrePropietario[0] != '\0' &&
           cedulaPropietario[0] != '\0' &&
           telefonoPropietario[0] != '\0' &&
           Validaciones::enRangoEntero(anio, 1950, 2027) &&
           kilometraje >= 0;
}

size_t Vehiculo::tamano() {
    return sizeof(Vehiculo);
}
