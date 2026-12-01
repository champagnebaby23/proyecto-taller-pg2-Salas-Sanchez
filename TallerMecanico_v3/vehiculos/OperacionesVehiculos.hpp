#ifndef OPERACIONES_VEHICULOS_HPP
#define OPERACIONES_VEHICULOS_HPP

#include "Vehiculo.hpp"
#include <string>
using namespace std;

// ============================================================
// OPERACIONES DE DOMINIO: VEHICULOS
// Reglas de negocio (unicidad de placa, integridad con ordenes).
// No usa cin/cout ni calcula offsets.
// ============================================================
class OperacionesVehiculos {
private:
    OperacionesVehiculos() = delete;
    OperacionesVehiculos(const OperacionesVehiculos&) = delete;
    OperacionesVehiculos& operator=(const OperacionesVehiculos&) = delete;

public:
    static constexpr int MAX_RESULTADOS = 20;

    static bool agregar(Vehiculo& datos, string& motivoFallo);
    static bool buscarPorID(int id, Vehiculo& resultado, bool& fueEliminado,
                            long& posicionBytes);
    static bool buscarPorPlaca(const char* placa, Vehiculo& resultado,
                               string& motivoFallo);
    static bool buscarPorPropietario(const char* subcadena, Vehiculo resultados[],
                                     int& cantidad, bool& hayMas,
                                     string& motivoFallo);
    static bool listar(Vehiculo resultados[], int& cantidad, bool& hayMas,
                       string& motivoFallo);
    static bool actualizar(int id, const Vehiculo& datosNuevos,
                           string& motivoFallo);
    static bool eliminar(int id, string& motivoFallo);
};

#endif // OPERACIONES_VEHICULOS_HPP
