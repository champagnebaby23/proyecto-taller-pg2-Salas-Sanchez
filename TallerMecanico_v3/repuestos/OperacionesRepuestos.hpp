#ifndef OPERACIONES_REPUESTOS_HPP
#define OPERACIONES_REPUESTOS_HPP

#include "Repuesto.hpp"
#include <string>
using namespace std;

// ============================================================
// OPERACIONES DE DOMINIO: REPUESTOS
// ============================================================
class OperacionesRepuestos {
private:
    OperacionesRepuestos() = delete;
    OperacionesRepuestos(const OperacionesRepuestos&) = delete;
    OperacionesRepuestos& operator=(const OperacionesRepuestos&) = delete;

public:
    static constexpr int MAX_RESULTADOS = 20;

    static bool registrar(Repuesto& datos, string& motivoFallo);
    static bool buscarPorID(int id, Repuesto& resultado, bool& fueEliminado,
                            long* posicionBytes = nullptr);
    static bool obtenerHistorico(int id, Repuesto& resultado);
    static bool buscarPorCodigo(const char* codigo, Repuesto& resultado,
                                string& motivoFallo);
    static bool buscarPorNombreParcial(const char* subcadena, Repuesto resultados[],
                                       int& cantidad, bool& hayMas,
                                       string& motivoFallo);
    static bool registrarEntradaMercancia(int idRepuesto, int cantidadAdicional,
                                          string& motivoFallo);
    static bool listar(Repuesto resultados[], int& cantidad, bool& hayMas,
                       string& motivoFallo);
    static bool cambiarPrecio(int idRepuesto, float nuevoPrecio,
                              string& motivoFallo);
    static bool eliminar(int id, string& motivoFallo);
};

#endif // OPERACIONES_REPUESTOS_HPP
