#include "Repuesto.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cmath>
#include <cstring>
using namespace std;

namespace {
void copiarCampo(char* destino, size_t tamDestino, const char* origen) {
    memset(destino, 0, tamDestino);
    strcpy(destino, origen);
}
} // namespace

Repuesto::Repuesto() {
    memset(this, 0, sizeof(Repuesto));
}

// Constructor
Repuesto::Repuesto(const char* codigo, const char* nombre, const char* marca,
                   float precio, int stock, int stockMinimo) {
    memset(this, 0, sizeof(Repuesto));
    if (Validaciones::textoValido(codigo, static_cast<int>(sizeof(this->codigo)))) {
        copiarCampo(this->codigo, sizeof(this->codigo), codigo);
    }
    setNombre(nombre);
    setMarca(marca);
    setPrecio(precio);
    if (!setStock(stock)) {
        this->stock = -1;
    }
    if (!setStockMinimo(stockMinimo)) {
        this->stockMinimo = -1;
    }
}

// Getters
int Repuesto::getId() const { return id; }
const char* Repuesto::getCodigo() const { return codigo; }
const char* Repuesto::getNombre() const { return nombre; }
const char* Repuesto::getMarca() const { return marca; }
float Repuesto::getPrecio() const { return precio; }
int Repuesto::getStock() const { return stock; }
int Repuesto::getStockMinimo() const { return stockMinimo; }
bool Repuesto::estaEliminado() const { return eliminado; }
time_t Repuesto::getFechaCreacion() const { return fechaCreacion; }
time_t Repuesto::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// Setters
bool Repuesto::setNombre(const char* n) {
    if (!Validaciones::textoValido(n, static_cast<int>(sizeof(nombre)))) {
        return false;
    }
    copiarCampo(nombre, sizeof(nombre), n);
    return true;
}

bool Repuesto::setMarca(const char* m) {
    if (!Validaciones::textoValido(m, static_cast<int>(sizeof(marca)))) {
        return false;
    }
    copiarCampo(marca, sizeof(marca), m);
    return true;
}

bool Repuesto::setPrecio(float p) {
    if (!isfinite(p) || p <= 0.0f) {
        return false;
    }
    precio = p;
    return true;
}

bool Repuesto::setStock(int s) {
    if (s < 0) {
        return false;
    }
    stock = s;
    return true;
}

bool Repuesto::setStockMinimo(int sm) {
    if (sm < 0) {
        return false;
    }
    stockMinimo = sm;
    return true;
}

void Repuesto::setId(int nuevoId) { id = nuevoId; }
void Repuesto::setEliminado(bool e) { eliminado = e; }
void Repuesto::marcarComoEliminado() { eliminado = true; }
void Repuesto::setFechaCreacion(time_t t) { fechaCreacion = t; }
void Repuesto::setFechaUltimaModificacion(time_t t) { fechaUltimaModificacion = t; }

bool Repuesto::cadenasTerminadas() const {
    return Formatos::cadenaTerminada(codigo, sizeof(codigo)) &&
           Formatos::cadenaTerminada(nombre, sizeof(nombre)) &&
           Formatos::cadenaTerminada(marca, sizeof(marca));
}

bool Repuesto::esCompleto() const {
    return cadenasTerminadas() &&
           codigo[0] != '\0' &&
           nombre[0] != '\0' &&
           marca[0] != '\0' &&
           isfinite(precio) &&
           precio > 0.0f &&
           stock >= 0 &&
           stockMinimo >= 0;
}

size_t Repuesto::tamano() {
    return sizeof(Repuesto);
}
