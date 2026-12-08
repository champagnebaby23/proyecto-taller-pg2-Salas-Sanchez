#include "Mecanico.hpp"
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

Mecanico::Mecanico() {
    memset(this, 0, sizeof(Mecanico));
}

// Constructor
Mecanico::Mecanico(const char* nombre, const char* cedula,
                   const char* especialidad, const char* fechaIngreso) {
    memset(this, 0, sizeof(Mecanico));
    setNombre(nombre);
    if (Validaciones::textoValido(cedula, static_cast<int>(sizeof(this->cedula)))) {
        copiarCampo(this->cedula, sizeof(this->cedula), cedula);
    }
    setEspecialidad(especialidad);
    if (Validaciones::fechaValidaISO(fechaIngreso)) {
        copiarCampo(this->fechaIngreso, sizeof(this->fechaIngreso), fechaIngreso);
    }
}

// Getters
int Mecanico::getId() const { return id; }
const char* Mecanico::getNombre() const { return nombre; }
const char* Mecanico::getCedula() const { return cedula; }
const char* Mecanico::getEspecialidad() const { return especialidad; }
const char* Mecanico::getFechaIngreso() const { return fechaIngreso; }
bool Mecanico::estaEliminado() const { return eliminado; }
time_t Mecanico::getFechaCreacion() const { return fechaCreacion; }
time_t Mecanico::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// Setters
bool Mecanico::setNombre(const char* n) {
    if (!Validaciones::textoValido(n, static_cast<int>(sizeof(nombre)))) {
        return false;
    }
    copiarCampo(nombre, sizeof(nombre), n);
    return true;
}

bool Mecanico::setEspecialidad(const char* e) {
    if (!Validaciones::textoValido(e, static_cast<int>(sizeof(especialidad))) ||
        !Validaciones::especialidadValida(e)) {
        return false;
    }
    copiarCampo(especialidad, sizeof(especialidad), e);
    return true;
}

void Mecanico::setId(int nuevoId) { id = nuevoId; }
void Mecanico::setEliminado(bool e) { eliminado = e; }
void Mecanico::marcarComoEliminado() { eliminado = true; }
void Mecanico::setFechaCreacion(time_t t) { fechaCreacion = t; }
void Mecanico::setFechaUltimaModificacion(time_t t) { fechaUltimaModificacion = t; }

bool Mecanico::cadenasTerminadas() const {
    return Formatos::cadenaTerminada(nombre, sizeof(nombre)) &&
           Formatos::cadenaTerminada(cedula, sizeof(cedula)) &&
           Formatos::cadenaTerminada(especialidad, sizeof(especialidad)) &&
           Formatos::cadenaTerminada(fechaIngreso, sizeof(fechaIngreso));
}

bool Mecanico::esCompleto() const {
    return cadenasTerminadas() &&
           nombre[0] != '\0' &&
           cedula[0] != '\0' &&
           Validaciones::especialidadValida(especialidad) &&
           Validaciones::fechaValidaISO(fechaIngreso);
}

size_t Mecanico::tamano() {
    return sizeof(Mecanico);
}
