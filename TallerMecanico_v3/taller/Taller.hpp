#ifndef TALLER_HPP
#define TALLER_HPP

#include <ctime>
#include <type_traits>
using namespace std;

// ============================================================
// ENTIDAD: TALLER
// ============================================================
class Taller {
private:
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    // --- Constructores ---
    Taller();
    Taller(const char* nombre, const char* rif,
           const char* direccion, const char* telefono);

    // --- Getters ---
    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // --- Setters con validacion ---
    bool setNombre(const char* n);
    bool setRif(const char* r);
    bool setDireccion(const char* d);
    bool setTelefono(const char* t);

    // --- Timestamps (usados por persistencia del taller) ---
    void setFechaCreacion(time_t t);
    void setFechaUltimaModificacion(time_t t);

    // --- Verificacion ---
    bool esCompleto() const;
    bool cadenasTerminadas() const;

    // --- Tamanio ---
    static size_t tamano();
};

// static_asserts para garantizar compatibilidad con la fase 2
static_assert(sizeof(Taller) == 360,
    "Taller debe mantener el mismo tamano que el struct del Proyecto 2 (360 bytes)");
static_assert(is_trivially_copyable<Taller>::value,
    "Taller debe ser trivialmente copiable para read/write byte a byte");

#endif // TALLER_HPP
