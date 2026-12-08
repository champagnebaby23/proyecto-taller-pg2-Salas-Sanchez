#include "Taller.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>
using namespace std;

namespace {
// Copia un campo de cadena a otro, asegurando que el destino quede terminado y sin basura
void copiarCampo(char* destino, size_t tamDestino, const char* origen) {
    memset(destino, 0, tamDestino);
    strcpy(destino, origen);
}
} // namespace

// Funciones de la clase Taller
Taller::Taller() {
    memset(this, 0, sizeof(Taller));
}

// Constructor 
Taller::Taller(const char* nombre, const char* rif,
               const char* direccion, const char* telefono) {
    memset(this, 0, sizeof(Taller));
    setNombre(nombre);
    setRif(rif);
    setDireccion(direccion);
    setTelefono(telefono);
}

// Getters
const char* Taller::getNombre() const { return nombre; }
const char* Taller::getRif() const { return rif; }
const char* Taller::getDireccion() const { return direccion; }
const char* Taller::getTelefono() const { return telefono; }
time_t Taller::getFechaCreacion() const { return fechaCreacion; }
time_t Taller::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// Setters con validacion
bool Taller::setNombre(const char* n) {
    if (!Validaciones::textoValido(n, static_cast<int>(sizeof(nombre)))) {
        return false;
    }
    copiarCampo(nombre, sizeof(nombre), n);
    return true;
}

bool Taller::setRif(const char* r) {
    if (!Validaciones::textoValido(r, static_cast<int>(sizeof(rif)))) {
        return false;
    }
    copiarCampo(rif, sizeof(rif), r);
    return true;
}

bool Taller::setDireccion(const char* d) {
    if (!Validaciones::textoValido(d, static_cast<int>(sizeof(direccion)))) {
        return false;
    }
    copiarCampo(direccion, sizeof(direccion), d);
    return true;
}

bool Taller::setTelefono(const char* t) {
    if (!Validaciones::textoValido(t, static_cast<int>(sizeof(telefono)))) {
        return false;
    }
    copiarCampo(telefono, sizeof(telefono), t);
    return true;
}

void Taller::setFechaCreacion(time_t t) { fechaCreacion = t; }
void Taller::setFechaUltimaModificacion(time_t t) { fechaUltimaModificacion = t; }

bool Taller::cadenasTerminadas() const {
    return Formatos::cadenaTerminada(nombre, sizeof(nombre)) &&
           Formatos::cadenaTerminada(rif, sizeof(rif)) &&
           Formatos::cadenaTerminada(direccion, sizeof(direccion)) &&
           Formatos::cadenaTerminada(telefono, sizeof(telefono));
}

bool Taller::esCompleto() const {
    return cadenasTerminadas() &&
           nombre[0] != '\0' &&
           rif[0] != '\0' &&
           direccion[0] != '\0' &&
           telefono[0] != '\0';
}

size_t Taller::tamano() {
    return sizeof(Taller);
}
