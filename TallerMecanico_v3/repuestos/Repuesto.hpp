#ifndef REPUESTO_HPP
#define REPUESTO_HPP

#include <ctime>
#include <type_traits>
using namespace std;

// ============================================================
// ENTIDAD: REPUESTO
// ============================================================
class Repuesto {
private:
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    // --- Constructores ---
    Repuesto();
    Repuesto(const char* codigo, const char* nombre, const char* marca,
             float precio, int stock, int stockMinimo);

    // --- Getters ---
    int getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float getPrecio() const;
    int getStock() const;
    int getStockMinimo() const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // --- Setters con validacion ---
    // Codigo es inmutable tras la creacion.
    bool setNombre(const char* n);
    bool setMarca(const char* m);
    bool setPrecio(float p);       // > 0, finito
    bool setStock(int s);          // >= 0
    bool setStockMinimo(int sm);   // >= 0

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

static_assert(sizeof(Repuesto) == 208,
    "Repuesto debe mantener el mismo tamano que el struct del Proyecto 2 (208 bytes)");
static_assert(is_trivially_copyable<Repuesto>::value,
    "Repuesto debe ser trivialmente copiable para read/write byte a byte");

#endif // REPUESTO_HPP
