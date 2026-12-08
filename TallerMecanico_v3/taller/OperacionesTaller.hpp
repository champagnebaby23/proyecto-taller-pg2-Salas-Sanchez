#ifndef OPERACIONES_TALLER_HPP
#define OPERACIONES_TALLER_HPP

#include "Taller.hpp"
#include <string>
#include <vector>
using namespace std;

// ============================================================
// OPERACIONES DE DOMINIO: TALLER Y MANTENIMIENTO DEL SISTEMA
// ============================================================

// Clase de operaciones de dominio relacionadas con el taller y la integridad del sistema
class OperacionesTaller {
private:
    // Evita instanciacion y copia de la clase
    OperacionesTaller() = delete;
    OperacionesTaller(const OperacionesTaller&) = delete;
    OperacionesTaller& operator=(const OperacionesTaller&) = delete;

public:
    // Se nombran las funciones
    static bool inicializarSistemaArchivos(string& motivoFallo);
    static bool cargarTaller(Taller& t, bool& primeraEjecucion,
                             string& motivoFallo);
    static bool guardarTaller(const Taller& t, string& motivoFallo);
    static bool crearBackup(string& rutaGenerada, string& motivoFallo);
    static void verificarIntegridadSistema(vector<string>& errores,
                                           int contadores[]);
};

#endif // OPERACIONES_TALLER_HPP
