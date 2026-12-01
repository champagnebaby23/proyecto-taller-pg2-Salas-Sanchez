#include "Formatos.hpp"
#include <cctype>
#include <cstring>
using namespace std;

void Formatos::aMinusculas(const char* origen, char* destino, size_t tamDestino) {
    if (destino == nullptr || tamDestino == 0) return;
    if (origen == nullptr) {
        destino[0] = '\0';
        return;
    }
    size_t i = 0;
    while (origen[i] != '\0' && i + 1 < tamDestino) {
        destino[i] = static_cast<char>(
            tolower(static_cast<unsigned char>(origen[i])));
        i++;
    }
    destino[i] = '\0';
}

bool Formatos::contieneSubcadena(const char* texto, const char* subcadena) {
    if (texto == nullptr || subcadena == nullptr) return false;
    char t[256], sub[256];
    aMinusculas(texto, t, sizeof(t));
    aMinusculas(subcadena, sub, sizeof(sub));
    return strstr(t, sub) != nullptr;
}

bool Formatos::contieneNumeros(const char* str) {
    if (str == nullptr) return false;
    for (int i = 0; str[i] != '\0'; i++) {
        if (isdigit(static_cast<unsigned char>(str[i]))) {
            return true;
        }
    }
    return false;
}

bool Formatos::cadenaTerminada(const char* campo, size_t tamCampo) {
    if (campo == nullptr || tamCampo == 0) return false;
    return memchr(campo, '\0', tamCampo) != nullptr;
}
