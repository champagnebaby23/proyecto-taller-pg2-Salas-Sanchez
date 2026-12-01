#ifndef VEHICULO_HPP
#define VEHICULO_HPP

#include <ctime>
#include <type_traits>
using namespace std;

// ============================================================
// ENTIDAD: VEHICULO
// ============================================================
class Vehiculo {
private:
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    // --- Constructores ---
    Vehiculo();
    Vehiculo(const char* placa, const char* marca, const char* modelo,
             int anio, int kilometraje, const char* nombreProp,
             const char* cedulaProp, const char* telProp);

    // --- Getters  ---
    int getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int getAnio() const;
    int getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // --- Setters con validacion ---
    // Placa no tiene setter es inmutable tras la creacion.
    bool setMarca(const char* m);
    bool setModelo(const char* m);
    bool setAnio(int a);            // [1950, 2027]
    bool setKilometraje(int km);    // >= 0
    bool setNombrePropietario(const char* nombre);
    bool setCedulaPropietario(const char* cedula);
    bool setTelefonoPropietario(const char* tel);

    // --- Interfaz requerida por GestorArchivos ---
    void setId(int nuevoId);
    void setEliminado(bool e);
    void marcarComoEliminado();
    void setFechaCreacion(time_t t);
    void setFechaUltimaModificacion(time_t t);

    // --- Verificacion ---
    bool esCompleto() const;
    bool cadenasTerminadas() const;

    // --- Tamano en bytes (compatibilidad binaria) ---
    static size_t tamano();
};

// Verificacion en tiempo de compilacion
static_assert(sizeof(Vehiculo) == 288,
    "Vehiculo debe mantener el mismo tamano que el struct del Proyecto 2 (288 bytes)");
static_assert(is_trivially_copyable<Vehiculo>::value,
    "Vehiculo debe ser trivialmente copiable para read/write byte a byte");

#endif // VEHICULO_HPP
