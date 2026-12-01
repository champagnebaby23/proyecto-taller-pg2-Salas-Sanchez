#ifndef DETALLE_ORDEN_HPP
#define DETALLE_ORDEN_HPP

#include <cstddef>
#include <type_traits>
using namespace std;

// ============================================================
// LINEA DE DETALLE DE ORDEN
// ============================================================
class DetalleOrden {
private:
    int idRepuesto;       // ID del repuesto consumido
    int cantidad;         // Unidades usadas
    float precioUnitario; // Precio historico vigente al momento de agregar

public:
    // --- Constructores ---
    DetalleOrden();
    DetalleOrden(int idRepuesto, int cantidad, float precioUnitario);

    // --- Getters ---
    int getIdRepuesto() const;
    int getCantidad() const;
    float getPrecioUnitario() const;

    // --- Setters ---
    // idRepuesto y precioUnitario son inmutables (precio historico).
    bool setCantidad(int c);  // > 0

    // --- Utilidades ---
    float subtotal() const;
    bool esValido() const;
    static size_t tamano();
};

static_assert(sizeof(DetalleOrden) == 12,
    "DetalleOrden debe mantener el mismo tamano que el struct del Proyecto 2 (12 bytes)");
static_assert(is_trivially_copyable<DetalleOrden>::value,
    "DetalleOrden debe ser trivialmente copiable");

#endif // DETALLE_ORDEN_HPP
