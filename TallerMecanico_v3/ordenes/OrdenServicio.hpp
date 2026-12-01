#ifndef ORDEN_SERVICIO_HPP
#define ORDEN_SERVICIO_HPP

#include "DetalleOrden.hpp"
#include <ctime>
#include <type_traits>
using namespace std;

// ============================================================
// ENTIDAD: ORDEN DE SERVICIO

// ============================================================
class OrdenServicio {
public:
    static const int MAX_LINEAS = 15; // Maximo de lineas por orden

private:
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12]; // "ABIERTA", "CERRADA" o "ANULADA"
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;

    DetalleOrden detalles[MAX_LINEAS];
    int numDetalles;

    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    // --- Constructores ---
    OrdenServicio();
    OrdenServicio(int idVehiculo, int idMecanico, const char* fechaApertura,
                  const char* descripcionFalla, int kmIngreso);

    // --- Getters ---
    int getId() const;
    int getIdVehiculo() const;
    int getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const;
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int getKilometrajeIngreso() const;
    float getManoObra() const;
    int getNumDetalles() const;
    const DetalleOrden& getDetalle(int indice) const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // --- Setters con validacion ---
    bool setManoObra(float mo);         // >= 0, finito
    bool setEstado(const char* est);    // Solo valores validos
    bool setFechaCierre(const char* f); // Formato YYYY-MM-DD valido

    // --- Gestion de detalles ---
    bool agregarDetalle(int idRepuesto, int cantidad, float precioUnitario);
    bool quitarDetalle(int idRepuesto);
    int buscarIndiceDe(int idRepuesto) const;    // -1 si no existe
    bool acumularDetalle(int idRepuesto, int cantidadAdicional);
    float calcularTotal() const;
    bool detallesValidos() const;
    bool dentroDelLimite() const;

    // --- Interfaz requerida por GestorArchivos ---
    void setId(int nuevoId);
    void setEliminado(bool e);
    void marcarComoEliminado();
    void setFechaCreacion(time_t t);
    void setFechaUltimaModificacion(time_t t);

    // --- Verificacion ---
    bool esCompleto() const;
    bool cadenasTerminadas() const;

    // --- Tamano ---
    static size_t tamano();
};

static_assert(sizeof(OrdenServicio) == 464,
    "OrdenServicio debe mantener el mismo tamano que el struct del Proyecto 2 (464 bytes)");
static_assert(is_trivially_copyable<OrdenServicio>::value,
    "OrdenServicio debe ser trivialmente copiable para read/write byte a byte");

#endif // ORDEN_SERVICIO_HPP
