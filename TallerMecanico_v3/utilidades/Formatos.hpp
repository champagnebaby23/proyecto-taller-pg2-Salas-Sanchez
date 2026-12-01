#ifndef FORMATOS_HPP
#define FORMATOS_HPP

#include <cstddef>

// ============================================================
// FORMATOS Y COMPARACION DE CADENAS
// Solo metodos estaticos. No se puede instanciar.
// Presentacion consistente: comparacion sin mayusculas, etc.
// No conoce entidades ni archivos.
// ============================================================
class Formatos {
private:
    Formatos() = delete;
    Formatos(const Formatos&) = delete;
    Formatos& operator=(const Formatos&) = delete;

public:
    // Convierte una cadena a minusculas en destino (con terminador)
    static void aMinusculas(const char* origen, char* destino, size_t tamDestino);

    // Verifica si texto contiene subcadena (sin importar mayusculas)
    static bool contieneSubcadena(const char* texto, const char* subcadena);

    // Verifica si la cadena contiene al menos un digito
    static bool contieneNumeros(const char* str);

    // Verifica que un arreglo char de tamano N tenga un terminador '\0'
    static bool cadenaTerminada(const char* campo, size_t tamCampo);
};

#endif // FORMATOS_HPP
