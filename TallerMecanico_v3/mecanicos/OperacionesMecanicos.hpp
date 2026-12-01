#ifndef OPERACIONES_MECANICOS_HPP
#define OPERACIONES_MECANICOS_HPP

#include "Mecanico.hpp"
#include <string>
using namespace std;

// ============================================================
// OPERACIONES DE DOMINIO: MECANICOS
// ============================================================
class OperacionesMecanicos {
private:
    OperacionesMecanicos() = delete;
    OperacionesMecanicos(const OperacionesMecanicos&) = delete;
    OperacionesMecanicos& operator=(const OperacionesMecanicos&) = delete;

public:
    static constexpr int MAX_RESULTADOS = 20;

    static bool registrar(Mecanico& datos, string& motivoFallo);
    static bool buscarPorID(int id, Mecanico& resultado, bool& fueEliminado,
                            long* posicionBytes = nullptr);
    static bool obtenerHistorico(int id, Mecanico& resultado);
    static bool buscarPorCedula(const char* cedula, Mecanico& resultado,
                                string& motivoFallo);
    static bool contarOrdenesAbiertas(int idMecanico, int& total,
                                      string& motivoFallo);
    static bool listar(Mecanico resultados[], int& cantidad, bool& hayMas,
                       string& motivoFallo);
    static bool eliminar(int id, string& motivoFallo);
};

#endif // OPERACIONES_MECANICOS_HPP
