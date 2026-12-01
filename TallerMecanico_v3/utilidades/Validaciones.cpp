#include "Validaciones.hpp"
#include <cctype>
#include <cmath>
#include <cstring>
using namespace std;

bool Validaciones::fechaValidaISO(const char* fecha) {
    if (fecha == nullptr) return false;
    const char* fin = static_cast<const char*>(memchr(fecha, '\0', 11));
    if (fin == nullptr || fin - fecha != 10) return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (fecha[i] != '-') return false;
        } else if (!isdigit(static_cast<unsigned char>(fecha[i]))) {
            return false;
        }
    }

    int anio = (fecha[0] - '0') * 1000 + (fecha[1] - '0') * 100 +
               (fecha[2] - '0') * 10 + (fecha[3] - '0');
    int mes = (fecha[5] - '0') * 10 + (fecha[6] - '0');
    int dia = (fecha[8] - '0') * 10 + (fecha[9] - '0');
    if (anio < 1 || mes < 1 || mes > 12) return false;

    const int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maximoDia = diasPorMes[mes - 1];
    bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
    if (mes == 2 && bisiesto) maximoDia = 29;
    return dia >= 1 && dia <= maximoDia;
}

bool Validaciones::especialidadValida(const char* esp) {
    if (esp == nullptr) return false;
    return strcmp(esp, "MOTOR") == 0 ||
           strcmp(esp, "FRENOS") == 0 ||
           strcmp(esp, "ELECTRICIDAD") == 0 ||
           strcmp(esp, "SUSPENSION") == 0 ||
           strcmp(esp, "GENERAL") == 0;
}

bool Validaciones::estadoOrdenValido(const char* estado) {
    if (estado == nullptr) return false;
    return strcmp(estado, "ABIERTA") == 0 ||
           strcmp(estado, "CERRADA") == 0 ||
           strcmp(estado, "ANULADA") == 0;
}

bool Validaciones::textoValido(const char* texto, int tamMax) {
    if (texto == nullptr || tamMax <= 1) return false;
    const char* fin = static_cast<const char*>(
        memchr(texto, '\0', static_cast<size_t>(tamMax)));
    return fin != nullptr && fin != texto;
}

bool Validaciones::enRangoEntero(int valor, int min, int max) {
    return valor >= min && valor <= max;
}

bool Validaciones::enRangoFlotante(float valor, float min, float max) {
    return isfinite(valor) && valor >= min && valor <= max;
}
