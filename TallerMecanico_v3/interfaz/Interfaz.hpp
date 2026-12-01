#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

#include "../taller/Taller.hpp"
#include <string>
using namespace std;

class Vehiculo;
class Mecanico;
class Repuesto;
class OrdenServicio;

// ============================================================
// CAPA DE INTERFAZ DE USUARIO (CONSOLA)
// ============================================================
class Interfaz {
private:
    Taller tallerActual;

    // --- Auxiliares de entrada segura ---
    static bool leerLineaCompleta(string& entrada);
    static void leerTextoNoVacio(const string& mensaje, char destino[], int tamMax);
    static int leerEnteroSeguro(const string& mensaje, int min, int max);
    static void leerTextoSoloLetras(const string& mensaje, char destino[], int tamMax);
    static void leerFormatoFijo(const string& mensaje, char destino[],
                                int longitudEsperada);
    static void leerTelefonoSeguro(const string& mensaje, char destino[], int tamMax);
    static float leerFlotanteSeguro(const string& mensaje, float min, float max);
    static char leerConfirmacionSiNo(const string& mensaje);

    // --- Presentacion de entidades ---
    static void mostrarVehiculo(const Vehiculo& v);
    static void mostrarMecanico(const Mecanico& m);
    static void mostrarRepuesto(const Repuesto& r);
    static void mostrarDetalleOrden(const OrdenServicio& o);

    // --- Submenus: Vehiculos ---
    static void menuVehiculos();
    static void menuRegistrarVehiculo();
    static void menuBuscarVehiculo();
    static void menuListarVehiculos();
    static void menuActualizarVehiculo();
    static void menuEliminarVehiculo();

    // --- Submenus: Mecanicos ---
    static void menuMecanicos();
    static void menuRegistrarMecanico();
    static void menuBuscarMecanicoPorID();
    static void menuBuscarMecanicoPorCedula();
    static void menuListarMecanicos();
    static void menuEliminarMecanico();

    // --- Submenus: Repuestos ---
    static void menuRepuestos();
    static void menuRegistrarRepuesto();
    static void menuEntradaMercancia();
    static void menuBuscarRepuesto();
    static void menuCambiarPrecio();
    static void menuListarRepuestos();
    static void menuEliminarRepuesto();

    // --- Submenus: Ordenes de servicio ---
    static void menuOrdenes();
    static void menuAbrirOrden();
    static void menuAgregarRepuestoOrden();
    static void menuQuitarRepuestoOrden();
    static void menuCerrarOrden();
    static void menuAnularOrden();
    static void menuVerDetalleOrden();
    static void menuListarOrdenesPorEstado();

    // --- Submenus: Reportes y Mantenimiento ---
    static void menuReportes();
    static void menuMantenimiento();

public:
    Interfaz() = default;
    int ejecutar();
};

#endif // INTERFAZ_HPP
