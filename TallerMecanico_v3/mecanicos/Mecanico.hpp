#ifndef MECANICO_HPP
#define MECANICO_HPP

#include <ctime>
#include <type_traits>
using namespace std;

// ============================================================
// ENTIDAD: MECANICO
// ============================================================
class Mecanico {
private:
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    // --- Constructores ---
    Mecanico();
    Mecanico(const char* nombre, const char* cedula,
             const char* especialidad, const char* fechaIngreso);

    // --- Getters ---
    int getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // --- Setters con validacion ---
    // Cedula y fechaIngreso son inmutables tras la creacion.
    bool setNombre(const char* n);
    bool setEspecialidad(const char* e);  // Solo valores permitidos

    // --- Interfaz requerida por GestorArchivos ---
    void setId(int nuevoId);
    void setEliminado(bool e);
    void marcarComoEliminado();
    void setFechaCreacion(time_t t);
    void setFechaUltimaModificacion(time_t t);

    // --- Verificacion ---
    bool esCompleto() const;
    bool cadenasTerminadas() const;

    // --- Tamano ---
    static size_t tamano();
};

static_assert(sizeof(Mecanico) == 176,
    "Mecanico debe mantener el mismo tamano que el struct del Proyecto 2 (176 bytes)");
static_assert(is_trivially_copyable<Mecanico>::value,
    "Mecanico debe ser trivialmente copiable para read/write byte a byte");

#endif // MECANICO_HPP
