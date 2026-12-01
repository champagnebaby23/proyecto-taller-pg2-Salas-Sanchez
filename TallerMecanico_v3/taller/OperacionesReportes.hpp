#ifndef OPERACIONES_REPORTES_HPP
#define OPERACIONES_REPORTES_HPP

#include <string>
using namespace std;

class Vehiculo;
class OrdenServicio;

// ============================================================
// ESTRUCTURAS AUXILIARES PARA REPORTES
// ============================================================
struct TopRepuesto {
    char codigo[20];
    char nombre[100];
    int unidades;
};

struct FilaFacturacionMecanico {
    char nombre[100];
    bool dadoDeBaja;
    int ordenesCerradas;
    float totalManoObra;
    float totalRepuestos;
};

// ============================================================
// OPERACIONES DE REPORTES ANALITICOS
// ============================================================
class OperacionesReportes {
private:
    OperacionesReportes() = delete;
    OperacionesReportes(const OperacionesReportes&) = delete;
    OperacionesReportes& operator=(const OperacionesReportes&) = delete;

public:
    static constexpr int MAX_RESULTADOS = 20;

    static bool historialVehiculo(const char* placa, Vehiculo& vEncontrado,
                                  int desdeOrden, OrdenServicio ordenesVehiculo[],
                                  int& cantOrdenes, bool& hayMas,
                                  float& totalFacturado, string& motivoFallo);
    static bool topRepuestos(TopRepuesto top10[], int& cantEncontrados,
                             string& motivoFallo);
    static bool facturacionMecanicos(FilaFacturacionMecanico filas[], int& cantFilas,
                                     bool& hayMas, string& motivoFallo);
};

#endif // OPERACIONES_REPORTES_HPP
