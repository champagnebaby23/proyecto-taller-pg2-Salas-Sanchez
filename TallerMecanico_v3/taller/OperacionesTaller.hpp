#ifndef OPERACIONES_TALLER_HPP
#define OPERACIONES_TALLER_HPP

#include "Taller.hpp"
#include <string>
#include <vector>
using namespace std;

// ============================================================
// OPERACIONES DE DOMINIO: TALLER Y MANTENIMIENTO DEL SISTEMA
// Inicializacion de archivos, configuracion del taller,
// respaldos y verificacion de integridad referencial.
// ============================================================
class OperacionesTaller {
private:
    OperacionesTaller() = delete;
    OperacionesTaller(const OperacionesTaller&) = delete;
    OperacionesTaller& operator=(const OperacionesTaller&) = delete;

public:
    static bool inicializarSistemaArchivos(string& motivoFallo);
    static bool cargarTaller(Taller& t, bool& primeraEjecucion,
                             string& motivoFallo);
    static bool guardarTaller(const Taller& t, string& motivoFallo);
    static bool crearBackup(string& rutaGenerada, string& motivoFallo);
    static void verificarIntegridadSistema(vector<string>& errores,
                                           int contadores[]);
};

#endif // OPERACIONES_TALLER_HPP
