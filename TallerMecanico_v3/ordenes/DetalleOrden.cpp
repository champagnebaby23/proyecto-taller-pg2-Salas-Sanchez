#include "DetalleOrden.hpp"
#include <cmath>
#include <cstring>
using namespace std;

DetalleOrden::DetalleOrden() {
    memset(this, 0, sizeof(DetalleOrden));
}

// Constructor con validaciones
DetalleOrden::DetalleOrden(int idRepuesto, int cantidad, float precioUnitario) {
    memset(this, 0, sizeof(DetalleOrden));
    if (idRepuesto >= 1) {
        this->idRepuesto = idRepuesto;
    }
    setCantidad(cantidad);
    if (isfinite(precioUnitario) && precioUnitario > 0.0f) {
        this->precioUnitario = precioUnitario;
    }
}

// Getters
int DetalleOrden::getIdRepuesto() const { return idRepuesto; }
int DetalleOrden::getCantidad() const { return cantidad; }
float DetalleOrden::getPrecioUnitario() const { return precioUnitario; }

// Setters
bool DetalleOrden::setCantidad(int c) {
    if (c <= 0) {
        return false;
    }
    cantidad = c;
    return true;
}

float DetalleOrden::subtotal() const {
    return static_cast<float>(cantidad) * precioUnitario;
}

bool DetalleOrden::esValido() const {
    return idRepuesto >= 1 &&
           cantidad > 0 &&
           isfinite(precioUnitario) &&
           precioUnitario > 0.0f;
}

size_t DetalleOrden::tamano() {
    return sizeof(DetalleOrden);
}
