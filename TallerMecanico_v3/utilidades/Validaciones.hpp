#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

// ============================================================
// VALIDACIONES DE FORMATO
// Solo metodos estaticos, no se puede instanciar
// ============================================================
class Validaciones {
private:
    Validaciones() = delete;
    Validaciones(const Validaciones&) = delete;
    Validaciones& operator=(const Validaciones&) = delete;

public:
    // Verifica formato YYYY-MM-DD con fecha real (bisiesto incluido)
    static bool fechaValidaISO(const char* fecha);

    // Verifica que la especialidad sea una de las permitidas
    static bool especialidadValida(const char* esp);

    // Verifica que el estado de orden sea ABIERTA, CERRADA o ANULADA
    static bool estadoOrdenValido(const char* estado);

    // Verifica que un texto no este vacio y quepa en tamMax
    static bool textoValido(const char* texto, int tamMax);

    // Verifica que un valor entero este en [min, max]
    static bool enRangoEntero(int valor, int min, int max);

    // Verifica que un valor flotante sea finito y este en [min, max]
    static bool enRangoFlotante(float valor, float min, float max);
};

#endif // VALIDACIONES_HPP
