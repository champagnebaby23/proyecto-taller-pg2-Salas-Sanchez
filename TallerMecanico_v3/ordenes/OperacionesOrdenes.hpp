#ifndef OPERACIONES_ORDENES_HPP
#define OPERACIONES_ORDENES_HPP

#include "OrdenServicio.hpp"
#include <string>
using namespace std;

// ============================================================
// OPERACIONES DE DOMINIO: ORDENES DE SERVICIO
// ============================================================
class OperacionesOrdenes {
private:
    OperacionesOrdenes() = delete;
    OperacionesOrdenes(const OperacionesOrdenes&) = delete;
    OperacionesOrdenes& operator=(const OperacionesOrdenes&) = delete;

public:
    static constexpr int MAX_RESULTADOS = 20;

    static bool abrir(int idVehiculo, int idMecanico, const char* fechaApertura,
                      const char* descripcionFalla, int kilometrajeIngreso,
                      OrdenServicio& resultado, string& motivoFallo);
    static bool agregarRepuesto(int idOrden, int idRepuesto, int cantidad,
                                string& motivoFallo);
    static bool quitarRepuesto(int idOrden, int idRepuesto,
                               string& motivoFallo);
    static bool cerrar(int idOrden, float manoObra, string& motivoFallo);
    static bool anular(int idOrden, string& motivoFallo);

    static bool validarOrden(const OrdenServicio& o);
    static bool validarDetalle(const OrdenServicio& o);
    static bool calcularTotal(const OrdenServicio& o, float& total);

    static bool buscarPorID(int id, OrdenServicio& resultado,
                            long* posicionBytes = nullptr);
    static bool listarPorEstado(const char* estado, OrdenServicio resultados[],
                                int& cantidad, bool& hayMas,
                                string& motivoFallo);
};

#endif // OPERACIONES_ORDENES_HPP
