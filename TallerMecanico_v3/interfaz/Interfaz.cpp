#include "Interfaz.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../taller/OperacionesReportes.hpp"
#include "../taller/OperacionesTaller.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// =======================================
// FUNCIONES AUXILIARES DE ENTRADA SEGURA
// =======================================

bool Interfaz::leerLineaCompleta(string& entrada) {
    cin >> ws;
    if (getline(cin, entrada)) return true;
    if (cin.eof()) {
        cout << "\nFin de entrada. Saliendo del sistema." << endl;
        exit(EXIT_SUCCESS);
    }
    cin.clear();
    cin.ignore(10000, '\n');
    return false;
}

void Interfaz::leerTextoNoVacio(const string& mensaje, char destino[], int tamMax) {
    string entrada;
    do {
        cout << mensaje;
        if (!leerLineaCompleta(entrada)) continue;

        if (entrada.empty()) {
            cout << "[!] Este campo no puede estar vacio. Intente nuevamente."
                      << endl;
        } else if (entrada.length() >= static_cast<size_t>(tamMax)) {
            cout << "[!] El texto es demasiado largo (maximo " << tamMax - 1
                      << " caracteres). Intente nuevamente." << endl;
            entrada = "";
        }
    } while (entrada.empty());

    strcpy(destino, entrada.c_str());
}

int Interfaz::leerEnteroSeguro(const string& mensaje, int min, int max) {
    int valor;
    while (true) {
        cout << mensaje;
        string entrada;
        if (!leerLineaCompleta(entrada)) continue;
        istringstream lectura(entrada);

        char sobrante;
        if (!(lectura >> valor) || (lectura >> sobrante)) {
            cout << "[!] Entrada invalida. Ingrese un valor numerico entero."
                      << endl;
        } else if (valor < min || valor > max) {
            cout << "[!] Error: El valor debe estar entre " << min << " y "
                      << max << "." << endl;
        } else {
            return valor;
        }
    }
}

void Interfaz::leerTextoSoloLetras(const string& mensaje, char destino[], int tamMax) {
    while (true) {
        string entrada;
        cout << mensaje;
        if (!leerLineaCompleta(entrada)) continue;

        if (entrada.empty()) {
            cout << "[!] El campo no puede estar vacio. Intente de nuevo."
                      << endl;
        } else if (entrada.length() >= static_cast<size_t>(tamMax)) {
            cout << "[!] El texto es demasiado largo (maximo " << tamMax - 1
                      << " caracteres). Intente nuevamente." << endl;
        } else if (Formatos::contieneNumeros(entrada.c_str())) {
            cout << "[!] Entrada invalida. No se permiten numeros en este campo."
                      << endl;
        } else {
            strcpy(destino, entrada.c_str());
            return;
        }
    }
}

void Interfaz::leerFormatoFijo(const string& mensaje, char destino[],
                               int longitudEsperada) {
    string entrada;
    while (true) {
        cout << mensaje;
        if (!leerLineaCompleta(entrada)) continue;
        bool formatoValido = longitudEsperada == 10 &&
                             entrada.length() == 10 &&
                             Validaciones::fechaValidaISO(entrada.c_str());

        if (formatoValido) {
            strcpy(destino, entrada.c_str());
            return;
        }

        cout << "[!] Formato invalido. Debe tener exactamente " << longitudEsperada
                  << " caracteres en formato YYYY-MM-DD (Ej: 2026-11-03).\n";
    }
}

void Interfaz::leerTelefonoSeguro(const string& mensaje, char destino[], int tamMax) {
    while (true) {
        string entrada;
        cout << mensaje;
        if (!leerLineaCompleta(entrada)) continue;

        if (entrada.empty()) {
            cout << "[!] Este campo no puede estar vacio. Intente nuevamente.\n";
        } else if (entrada.length() >= static_cast<size_t>(tamMax)) {
            cout << "[!] El texto es demasiado largo. Intente nuevamente.\n";
        } else {
            bool valido = true;
            for (char c : entrada) {
                if (!isdigit(static_cast<unsigned char>(c)) && c != '-') {
                    cout << "[!] Error: El telefono solo debe contener numeros o guiones (-).\n";
                    valido = false;
                    break;
                }
            }
            if (valido) {
                strcpy(destino, entrada.c_str());
                return;
            }
        }
    }
}

float Interfaz::leerFlotanteSeguro(const string& mensaje, float min, float max) {
    while (true) {
        cout << mensaje;
        string entrada;
        if (!leerLineaCompleta(entrada)) continue;
        istringstream lectura(entrada);
        float valor;
        char sobrante;

        if (!(lectura >> valor) || (lectura >> sobrante) ||
            !isfinite(valor) || valor < min || valor > max) {
            cout << "[!] Entrada invalida. Ingrese un valor numerico valido ("
                      << min << " a " << max << ")." << endl;
        } else {
            return valor;
        }
    }
}

char Interfaz::leerConfirmacionSiNo(const string& mensaje) {
    while (true) {
        cout << mensaje;
        string entrada;
        if (!leerLineaCompleta(entrada)) continue;
        if (entrada.length() == 1) {
            char respuesta = static_cast<char>(
                toupper(static_cast<unsigned char>(entrada[0])));
            if (respuesta == 'S' || respuesta == 'N') return respuesta;
        }
        cout << "[!] Entrada invalida. Ingrese S o N." << endl;
    }
}

// ======================
// MODULO DE VEHICULOS
// ======================

void Interfaz::mostrarVehiculo(const Vehiculo& v) {
    if (!v.cadenasTerminadas()) {
        cout << "ERROR: El vehiculo contiene una cadena sin terminador." << endl;
        return;
    }
    cout << "----------------------------------------" << endl;
    cout << "ID          : " << v.getId() << endl;
    cout << "Placa       : " << v.getPlaca() << endl;
    cout << "Vehiculo    : " << v.getMarca() << " " << v.getModelo()
              << " (" << v.getAnio() << ")" << endl;
    cout << "Kilometraje : " << v.getKilometraje() << " km" << endl;
    cout << "Propietario : " << v.getNombrePropietario()
              << " (Cedula: " << v.getCedulaPropietario() << ")" << endl;
    cout << "Telefono    : " << v.getTelefonoPropietario() << endl;
    cout << "----------------------------------------" << endl;
}

void Interfaz::menuRegistrarVehiculo() {
    char placa[10], marca[50], modelo[50];
    char nombreProp[100], cedulaProp[20], telProp[20];
    cout << "\n--- REGISTRAR NUEVO VEHICULO ---" << endl;
    leerTextoNoVacio("Placa (alfanumerica): ", placa, 10);
    leerTextoNoVacio("Marca: ", marca, 50);
    leerTextoNoVacio("Modelo: ", modelo, 50);
    int anio = leerEnteroSeguro("Ano de Fabricacion (1950-2027): ", 1950, 2027);
    int km = leerEnteroSeguro("Kilometraje actual (>= 0): ", 0, 2000000);
    leerTextoSoloLetras("Nombre completo del propietario: ", nombreProp, 100);
    leerTextoNoVacio("Cedula o RIF del propietario: ", cedulaProp, 20);
    leerTelefonoSeguro("Telefono del propietario: ", telProp, 20);

    Vehiculo v(placa, marca, modelo, anio, km, nombreProp, cedulaProp, telProp);

    char confirmacion = leerConfirmacionSiNo("¿Desea guardar este vehiculo? (S/N): ");

    if (confirmacion == 'S') {
        string motivoFallo;
        if (OperacionesVehiculos::agregar(v, motivoFallo)) {
            cout << "¡Vehiculo registrado exitosamente con ID #" << v.getId()
                      << "!" << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Registro cancelado." << endl;
    }
}

void Interfaz::menuBuscarVehiculo() {
    cout << "\n--- BUSCAR VEHICULO ---" << endl;
    cout << "1. Buscar por ID" << endl;
    cout << "2. Buscar por Placa exacta" << endl;
    cout << "3. Buscar por Propietario (parcial)" << endl;
    int opcionBusqueda = leerEnteroSeguro("Seleccione una opcion: ", 1, 3);

    Vehiculo vEncontrado;

    if (opcionBusqueda == 1) {
        int id = leerEnteroSeguro("Ingrese el ID: ", 1, 999999);
        bool fueEliminado = false;
        long posBytes = 0;

        if (OperacionesVehiculos::buscarPorID(id, vEncontrado, fueEliminado, posBytes)) {
            cout << "Leido en offset: " << posBytes << " bytes" << endl;
            mostrarVehiculo(vEncontrado);
        } else if (fueEliminado) {
            cout << "Leido en offset: " << posBytes << " bytes" << endl;
            cout << "AVISO: El vehiculo con ID #" << id
                      << " fue ELIMINADO logicamente del sistema." << endl;
        } else {
            cout << "ERROR: No existe ningun vehiculo registrado con el ID #"
                      << id << "." << endl;
        }
    } else if (opcionBusqueda == 2) {
        char placa[10];
        leerTextoNoVacio("Ingrese la placa exacta: ", placa, 10);
        string motivoFallo;
        if (OperacionesVehiculos::buscarPorPlaca(placa, vEncontrado, motivoFallo)) {
            mostrarVehiculo(vEncontrado);
        } else if (!motivoFallo.empty()) {
            cout << "ERROR: " << motivoFallo << endl;
        } else {
            cout << "ERROR: Vehiculo con placa '" << placa
                      << "' no encontrado entre los activos." << endl;
        }
    } else if (opcionBusqueda == 3) {
        char sub[100];
        leerTextoNoVacio("Ingrese nombre o fragmento del propietario: ", sub, 100);
        Vehiculo lista[OperacionesVehiculos::MAX_RESULTADOS];
        int cant = 0;
        bool hayMas = false;
        string motivoFallo;
        if (OperacionesVehiculos::buscarPorPropietario(sub, lista, cant, hayMas,
                                                       motivoFallo)) {
            for (int i = 0; i < cant; i++) {
                mostrarVehiculo(lista[i]);
            }
            cout << "Coincidencias mostradas: " << cant << endl;
            if (hayMas) {
                cout << "AVISO: Existen mas de "
                          << OperacionesVehiculos::MAX_RESULTADOS
                          << " coincidencias en el archivo. Se muestran los primeros "
                          << OperacionesVehiculos::MAX_RESULTADOS << "." << endl;
            }
        } else if (!motivoFallo.empty()) {
            cout << "ERROR: " << motivoFallo << endl;
        } else {
            cout << "No se encontraron vehiculos activos para ese propietario."
                      << endl;
        }
    }
}

void Interfaz::menuListarVehiculos() {
    Vehiculo lista[OperacionesVehiculos::MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    string motivoFallo;

    if (OperacionesVehiculos::listar(lista, cantidad, hayMas, motivoFallo)) {
        cout << "\n--- LISTADO GENERAL DE VEHICULOS (ACTIVOS) ---" << endl;
        for (int i = 0; i < cantidad; i++) {
            mostrarVehiculo(lista[i]);
        }
        cout << "Total mostrados: " << cantidad << endl;
        if (hayMas) {
            cout << "AVISO: Existen mas registros en el archivo. Se muestran los primeros "
                      << OperacionesVehiculos::MAX_RESULTADOS << "." << endl;
        }
    } else if (!motivoFallo.empty()) {
        cout << "ERROR: " << motivoFallo << endl;
    } else {
        cout << "No hay vehiculos activos registrados." << endl;
    }
}

void Interfaz::menuActualizarVehiculo() {
    cout << "\n--- ACTUALIZAR DATOS DE VEHICULO ---" << endl;
    int id = leerEnteroSeguro("Ingrese el ID del vehiculo a actualizar: ", 1, 999999);

    Vehiculo actual;
    bool elim = false;
    long pos = 0;
    if (!OperacionesVehiculos::buscarPorID(id, actual, elim, pos)) {
        if (elim) {
            cout << "ERROR: El vehiculo con ID #" << id
                      << " fue eliminado logicamente." << endl;
        } else {
            cout << "ERROR: No se encontro ningun vehiculo activo con el ID #"
                      << id << "." << endl;
        }
        return;
    }

    cout << "\nVehiculo actual encontrado. Ingrese los nuevos datos." << endl;

    char marca[50], modelo[50], nombreProp[100], cedulaProp[20], telProp[20];
    leerTextoNoVacio("Nueva Marca: ", marca, 50);
    leerTextoNoVacio("Nuevo Modelo: ", modelo, 50);
    int anio = leerEnteroSeguro("Nuevo Ano de Fabricacion (1950-2027): ", 1950, 2027);
    leerTextoSoloLetras("Nuevo Nombre completo del propietario: ", nombreProp, 100);
    leerTextoNoVacio("Nueva Cedula o RIF del propietario: ", cedulaProp, 20);
    leerTelefonoSeguro("Nuevo Telefono del propietario: ", telProp, 20);

    Vehiculo datosNuevos = actual;
    datosNuevos.setMarca(marca);
    datosNuevos.setModelo(modelo);
    datosNuevos.setAnio(anio);
    datosNuevos.setNombrePropietario(nombreProp);
    datosNuevos.setCedulaPropietario(cedulaProp);
    datosNuevos.setTelefonoPropietario(telProp);

    char conf = leerConfirmacionSiNo(
        "¿Esta seguro de actualizar los datos de este vehiculo? (S/N): ");

    if (conf == 'S') {
        string motivoFallo;
        if (OperacionesVehiculos::actualizar(id, datosNuevos, motivoFallo)) {
            cout << "¡Vehiculo actualizado exitosamente en el archivo binario!"
                      << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Operacion cancelada." << endl;
    }
}

void Interfaz::menuEliminarVehiculo() {
    cout << "\n--- ELIMINAR VEHICULO ---" << endl;
    int id = leerEnteroSeguro("Ingrese el ID del vehiculo a eliminar: ", 1, 999999);

    char confirmacion =
        leerConfirmacionSiNo("¿Esta seguro de eliminar este vehiculo? (S/N): ");

    if (confirmacion == 'S') {
        string motivoFallo;
        if (OperacionesVehiculos::eliminar(id, motivoFallo)) {
            cout << "¡Vehiculo eliminado exitosamente!" << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Operacion cancelada." << endl;
    }
}

void Interfaz::menuVehiculos() {
    int opcion;
    do {
        cout << "\n=== GESTION DE VEHICULOS ===" << endl;
        cout << "1. Registrar vehiculo" << endl;
        cout << "2. Buscar vehiculo" << endl;
        cout << "3. Listar vehiculos" << endl;
        cout << "4. Eliminar vehiculo" << endl;
        cout << "5. Actualizar vehiculo" << endl;
        cout << "0. Volver al menu principal" << endl;
        opcion = leerEnteroSeguro("Seleccione una opcion: ", 0, 5);
        switch (opcion) {
            case 1: menuRegistrarVehiculo(); break;
            case 2: menuBuscarVehiculo(); break;
            case 3: menuListarVehiculos(); break;
            case 4: menuEliminarVehiculo(); break;
            case 5: menuActualizarVehiculo(); break;
            case 0: break;
        }
    } while (opcion != 0);
}

// =====================
// MODULO DE MECANICOS
// =====================

void Interfaz::mostrarMecanico(const Mecanico& m) {
    if (!m.cadenasTerminadas()) {
        cout << "ERROR: El mecanico contiene una cadena sin terminador." << endl;
        return;
    }
    cout << "----------------------------------------" << endl;
    cout << "ID           : " << m.getId();
    if (m.estaEliminado()) cout << " **(DADO DE BAJA)**";
    cout << endl;
    cout << "Nombre       : " << m.getNombre() << endl;
    cout << "Cedula       : " << m.getCedula() << endl;
    cout << "Especialidad : " << m.getEspecialidad() << endl;
    cout << "Fecha Ingreso: " << m.getFechaIngreso() << endl;
    cout << "----------------------------------------" << endl;
}

void Interfaz::menuRegistrarMecanico() {
    char nombre[100], cedula[20], especialidad[20], fechaIngreso[11];
    cout << "\n--- REGISTRAR MECANICO ---" << endl;

    leerTextoSoloLetras("Nombre completo: ", nombre, 100);
    leerTextoNoVacio("Cedula: ", cedula, 20);

    do {
        leerTextoNoVacio("Especialidad (MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION, GENERAL): ",
                         especialidad, static_cast<int>(sizeof(especialidad)));
        for (int i = 0; especialidad[i] != '\0'; i++) {
            especialidad[i] = static_cast<char>(
                toupper(static_cast<unsigned char>(especialidad[i])));
        }
        if (!Validaciones::especialidadValida(especialidad)) {
            cout << "[!] Especialidad invalida. Seleccione una de las permitidas.\n";
        }
    } while (!Validaciones::especialidadValida(especialidad));

    leerFormatoFijo("Fecha de ingreso (YYYY-MM-DD): ", fechaIngreso, 10);

    Mecanico m(nombre, cedula, especialidad, fechaIngreso);

    char confirmacion = leerConfirmacionSiNo("¿Guardar mecanico? (S/N): ");

    if (confirmacion == 'S') {
        string motivoFallo;
        if (OperacionesMecanicos::registrar(m, motivoFallo)) {
            cout << "¡Mecanico registrado con ID #" << m.getId() << "!" << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Registro cancelado." << endl;
    }
}

void Interfaz::menuBuscarMecanicoPorID() {
    cout << "\n--- BUSCAR MECANICO POR ID ---" << endl;
    int idBuscado = leerEnteroSeguro("Ingrese el ID del mecanico a buscar: ", 1, 999999);

    Mecanico m;
    bool fueEliminado = false;
    long posBytes = 0;
    if (OperacionesMecanicos::buscarPorID(idBuscado, m, fueEliminado, &posBytes)) {
        cout << "\n¡Mecanico activo encontrado! (Offset: " << posBytes
                  << " bytes)" << endl;
        mostrarMecanico(m);
        int abiertas = 0;
        string motivoFallo;
        if (OperacionesMecanicos::contarOrdenesAbiertas(m.getId(), abiertas, motivoFallo)) {
            cout << "Ordenes ABIERTAS actuales: " << abiertas << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else if (fueEliminado) {
        cout << "AVISO: El mecanico con ID #" << idBuscado
                  << " fue DADO DE BAJA del sistema." << endl;
    } else {
        cout << "ERROR: No se encontro ningun mecanico registrado con el ID #"
                  << idBuscado << "." << endl;
    }
}

void Interfaz::menuBuscarMecanicoPorCedula() {
    cout << "\n--- BUSCAR MECANICO POR CEDULA ---" << endl;
    char cedula[20];
    leerTextoNoVacio("Ingrese la cedula del mecanico: ", cedula, 20);

    Mecanico m;
    string motivoFallo;
    if (OperacionesMecanicos::buscarPorCedula(cedula, m, motivoFallo)) {
        cout << "\n¡Mecanico encontrado!" << endl;
        mostrarMecanico(m);
    } else if (!motivoFallo.empty()) {
        cout << "ERROR: " << motivoFallo << endl;
    } else {
        cout << "ERROR: No se encontro ningun mecanico activo con la cedula '"
                  << cedula << "'." << endl;
    }
}

void Interfaz::menuListarMecanicos() {
    Mecanico lista[OperacionesMecanicos::MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    string motivoFallo;

    if (OperacionesMecanicos::listar(lista, cantidad, hayMas, motivoFallo)) {
        cout << "\n--- LISTADO DE MECANICOS (ACTIVOS Y DADOS DE BAJA) ---"
                  << endl;
        for (int i = 0; i < cantidad; i++) {
            mostrarMecanico(lista[i]);
            int abiertas = 0;
            string motivoConteo;
            if (OperacionesMecanicos::contarOrdenesAbiertas(lista[i].getId(),
                                                            abiertas, motivoConteo)) {
                cout << "Ordenes Abiertas: " << abiertas << endl;
            } else {
                cout << "ERROR al contar ordenes abiertas: " << motivoConteo
                          << endl;
            }
        }
        cout << "Total listados: " << cantidad << endl;
        if (hayMas) {
            cout << "AVISO: Existen mas registros en el archivo. Se muestran los primeros "
                      << OperacionesMecanicos::MAX_RESULTADOS << "." << endl;
        }
    } else if (!motivoFallo.empty()) {
        cout << "ERROR: " << motivoFallo << endl;
    } else {
        cout << "No hay mecanicos registrados en el sistema." << endl;
    }
}

void Interfaz::menuEliminarMecanico() {
    cout << "\n--- DAR DE BAJA A MECANICO ---" << endl;
    int id = leerEnteroSeguro("Ingrese el ID del mecanico a dar de baja: ", 1, 999999);

    char confirmacion = leerConfirmacionSiNo(
        "¿Esta seguro de dar de baja a este mecanico? (Borrado logico) (S/N): ");

    if (confirmacion == 'S') {
        string motivoFallo;
        if (OperacionesMecanicos::eliminar(id, motivoFallo)) {
            cout << "¡Mecanico dado de baja exitosamente!" << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Operacion cancelada." << endl;
    }
}

void Interfaz::menuMecanicos() {
    int opcion;
    do {
        cout << "\n=== GESTION DE MECANICOS ===" << endl;
        cout << "1. Registrar mecanico" << endl;
        cout << "2. Buscar mecanico por ID" << endl;
        cout << "3. Buscar mecanico por cedula" << endl;
        cout << "4. Listar mecanicos" << endl;
        cout << "5. Dar de baja mecanico" << endl;
        cout << "0. Volver" << endl;

        opcion = leerEnteroSeguro("Seleccione opcion: ", 0, 5);
        switch (opcion) {
            case 1: menuRegistrarMecanico(); break;
            case 2: menuBuscarMecanicoPorID(); break;
            case 3: menuBuscarMecanicoPorCedula(); break;
            case 4: menuListarMecanicos(); break;
            case 5: menuEliminarMecanico(); break;
            case 0: break;
        }
    } while (opcion != 0);
}

// =====================
// MODULO DE REPUESTOS
// =====================

void Interfaz::mostrarRepuesto(const Repuesto& r) {
    if (!r.cadenasTerminadas()) {
        cout << "ERROR: El repuesto contiene una cadena sin terminador." << endl;
        return;
    }
    cout << "----------------------------------------" << endl;
    cout << "ID           : " << r.getId() << endl;
    cout << "Codigo       : " << r.getCodigo() << endl;
    cout << "Nombre       : " << r.getNombre() << " (" << r.getMarca() << ")"
              << endl;
    cout << "Precio       : $" << fixed << setprecision(2)
              << r.getPrecio() << endl;
    cout << "Stock        : " << r.getStock()
              << " (Minimo: " << r.getStockMinimo() << ")" << endl;
    if (r.getStock() <= r.getStockMinimo()) {
        cout << "ESTADO       : ** BAJO STOCK **" << endl;
    }
    cout << "----------------------------------------" << endl;
}

void Interfaz::menuRegistrarRepuesto() {
    char codigo[20], nombre[100], marca[50];
    cout << "\n--- REGISTRAR REPUESTO ---" << endl;

    leerTextoNoVacio("Codigo unico: ", codigo, 20);
    leerTextoNoVacio("Nombre del repuesto: ", nombre, 100);
    leerTextoNoVacio("Marca: ", marca, 50);

    float precio = leerFlotanteSeguro("Precio unitario (> 0): ", 0.01f, 1000000.0f);
    int stock = leerEnteroSeguro("Stock inicial (>= 0): ", 0, 1000000);
    int stockMin = leerEnteroSeguro("Stock minimo de alerta (>= 0): ", 0, 1000000);

    Repuesto r(codigo, nombre, marca, precio, stock, stockMin);

    char conf = leerConfirmacionSiNo("¿Guardar repuesto? (S/N): ");

    if (conf == 'S') {
        string motivoFallo;
        if (OperacionesRepuestos::registrar(r, motivoFallo)) {
            cout << "¡Repuesto registrado exitosamente con ID #" << r.getId()
                      << "!" << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Registro cancelado." << endl;
    }
}

void Interfaz::menuEntradaMercancia() {
    cout << "\n--- ENTRADA DE MERCANCIA ---" << endl;
    int id = leerEnteroSeguro("ID del repuesto: ", 1, 999999);
    int cant = leerEnteroSeguro("Cantidad a sumar al stock (> 0): ", 1, 1000000);

    string motivoFallo;
    if (OperacionesRepuestos::registrarEntradaMercancia(id, cant, motivoFallo)) {
        cout << "¡Stock actualizado con exito en el archivo de repuestos!"
                  << endl;
    } else {
        cout << "ERROR: " << motivoFallo << endl;
    }
}

void Interfaz::menuBuscarRepuesto() {
    cout << "\n--- BUSCAR REPUESTO ---" << endl;
    cout << "1. Buscar por ID" << endl;
    cout << "2. Buscar por Codigo exacto" << endl;
    cout << "3. Buscar por Nombre parcial" << endl;
    int op = leerEnteroSeguro("Seleccione una opcion: ", 1, 3);

    Repuesto r;
    if (op == 1) {
        int id = leerEnteroSeguro("Ingrese el ID del repuesto: ", 1, 999999);
        bool elim = false;
        long pos = 0;
        if (OperacionesRepuestos::buscarPorID(id, r, elim, &pos)) {
            mostrarRepuesto(r);
        } else if (elim) {
            cout << "AVISO: El repuesto con ID #" << id
                      << " fue ELIMINADO logicamente del inventario." << endl;
        } else {
            cout << "ERROR: No existe ningun repuesto con ID #" << id << "."
                      << endl;
        }
    } else if (op == 2) {
        char cod[20];
        leerTextoNoVacio("Ingrese el codigo exacto: ", cod, 20);
        string motivoFallo;
        if (OperacionesRepuestos::buscarPorCodigo(cod, r, motivoFallo)) {
            mostrarRepuesto(r);
        } else if (!motivoFallo.empty()) {
            cout << "ERROR: " << motivoFallo << endl;
        } else {
            cout << "ERROR: No se encontro ningun repuesto activo con el codigo '"
                      << cod << "'." << endl;
        }
    } else if (op == 3) {
        char sub[100];
        leerTextoNoVacio("Ingrese nombre o fragmento: ", sub, 100);
        Repuesto lista[OperacionesRepuestos::MAX_RESULTADOS];
        int cant = 0;
        bool hayMas = false;
        string motivoFallo;
        if (OperacionesRepuestos::buscarPorNombreParcial(sub, lista, cant, hayMas,
                                                         motivoFallo)) {
            for (int i = 0; i < cant; i++) {
                mostrarRepuesto(lista[i]);
            }
            cout << "Coincidencias encontradas: " << cant << endl;
            if (hayMas) {
                cout << "AVISO: Existen mas coincidencias. Se muestran las primeras "
                          << OperacionesRepuestos::MAX_RESULTADOS << "." << endl;
            }
        } else if (!motivoFallo.empty()) {
            cout << "ERROR: " << motivoFallo << endl;
        } else {
            cout << "No se encontraron repuestos activos con ese nombre."
                      << endl;
        }
    }
}

void Interfaz::menuCambiarPrecio() {
    cout << "\n--- CAMBIAR PRECIO DE REPUESTO ---" << endl;
    int id = leerEnteroSeguro("ID del repuesto: ", 1, 999999);
    float nuevoP = leerFlotanteSeguro("Nuevo precio unitario (> 0): ", 0.01f, 1000000.0f);

    string motivoFallo;
    if (OperacionesRepuestos::cambiarPrecio(id, nuevoP, motivoFallo)) {
        cout << "¡Precio actualizado con exito! Las ordenes antiguas conservaran su precio historico."
                  << endl;
    } else {
        cout << "ERROR: " << motivoFallo << endl;
    }
}

void Interfaz::menuListarRepuestos() {
    Repuesto lista[OperacionesRepuestos::MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    string motivoFallo;

    if (OperacionesRepuestos::listar(lista, cantidad, hayMas, motivoFallo)) {
        cout << "\n--- INVENTARIO DE REPUESTOS (SOLO ACTIVOS) ---" << endl;
        for (int i = 0; i < cantidad; i++) {
            mostrarRepuesto(lista[i]);
        }
        cout << "Total listados: " << cantidad << endl;
        if (hayMas) {
            cout << "AVISO: Existen mas registros en el inventario. Se muestran los primeros "
                      << OperacionesRepuestos::MAX_RESULTADOS << "." << endl;
        }
    } else if (!motivoFallo.empty()) {
        cout << "ERROR: " << motivoFallo << endl;
    } else {
        cout << "El inventario de repuestos esta vacio." << endl;
    }
}

void Interfaz::menuEliminarRepuesto() {
    cout << "\n--- ELIMINAR REPUESTO ---" << endl;
    int id = leerEnteroSeguro("Ingrese el ID del repuesto a eliminar: ", 1, 999999);

    char conf = leerConfirmacionSiNo("¿Esta seguro de eliminar este repuesto? (S/N): ");

    if (conf == 'S') {
        string motivoFallo;
        if (OperacionesRepuestos::eliminar(id, motivoFallo)) {
            cout << "¡Repuesto eliminado exitosamente!" << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Operacion cancelada." << endl;
    }
}

void Interfaz::menuRepuestos() {
    int opcion;
    do {
        cout << "\n=== INVENTARIO DE REPUESTOS ===" << endl;
        cout << "1. Registrar repuesto" << endl;
        cout << "2. Registrar entrada de mercancia" << endl;
        cout << "3. Cambiar precio" << endl;
        cout << "4. Buscar repuesto" << endl;
        cout << "5. Listar repuestos" << endl;
        cout << "6. Eliminar repuesto" << endl;
        cout << "0. Volver" << endl;

        opcion = leerEnteroSeguro("Seleccione opcion: ", 0, 6);
        switch (opcion) {
            case 1: menuRegistrarRepuesto(); break;
            case 2: menuEntradaMercancia(); break;
            case 3: menuCambiarPrecio(); break;
            case 4: menuBuscarRepuesto(); break;
            case 5: menuListarRepuestos(); break;
            case 6: menuEliminarRepuesto(); break;
            case 0: break;
        }
    } while (opcion != 0);
}

// ==============================
// MODULO DE ORDENES DE SERVICIO
// ==============================

void Interfaz::mostrarDetalleOrden(const OrdenServicio& o) {
    float totalOrden = 0.0f;
    if (!OperacionesOrdenes::calcularTotal(o, totalOrden)) {
        cout << "ERROR: La orden contiene datos de detalle o importes invalidos."
                  << endl;
        return;
    }

    Vehiculo v;
    bool elimV = false;
    long posV = 0;
    if (!OperacionesVehiculos::buscarPorID(o.getIdVehiculo(), v, elimV, posV) &&
        !elimV) {
        cout << "ERROR: No se pudo recuperar el vehiculo de la orden."
                  << endl;
        return;
    }

    Mecanico m;
    if (!OperacionesMecanicos::obtenerHistorico(o.getIdMecanico(), m)) {
        cout << "ERROR: No se pudo recuperar el mecanico de la orden."
                  << endl;
        return;
    }
    if (!v.cadenasTerminadas() || !m.cadenasTerminadas()) {
        cout << "ERROR: La orden referencia datos con cadenas sin terminador."
                  << endl;
        return;
    }

    cout << "\n========================================" << endl;
    cout << "         ORDEN DE SERVICIO #" << o.getId() << endl;
    cout << "========================================" << endl;
    cout << "Estado     : " << o.getEstado() << endl;
    cout << "Apertura   : " << o.getFechaApertura() << " | Cierre: "
              << (strlen(o.getFechaCierre()) > 0 ? o.getFechaCierre() : "N/A")
              << endl;
    cout << "Vehiculo   : " << v.getPlaca() << " - " << v.getMarca() << " "
              << v.getModelo() << " (" << o.getKilometrajeIngreso() << " km)"
              << endl;
    cout << "Mecanico   : " << m.getNombre() << " (" << m.getEspecialidad() << ")"
              << (m.estaEliminado() ? " (BAJA)" : "") << endl;
    cout << "Falla      : " << o.getDescripcionFalla() << endl;
    cout << "----------------------------------------" << endl;
    cout << left << setw(8) << "Codigo" << setw(18) << "Repuesto"
              << setw(6) << "Cant" << setw(8) << "P.Unit"
              << setw(8) << "Total" << endl;
    cout << "----------------------------------------" << endl;

    for (int i = 0; i < o.getNumDetalles(); i++) {
        const DetalleOrden& det = o.getDetalle(i);
        Repuesto r;
        bool elimR = false;
        if (!OperacionesRepuestos::buscarPorID(det.getIdRepuesto(), r, elimR)) {
            if (!OperacionesRepuestos::obtenerHistorico(det.getIdRepuesto(), r)) {
                cout << "ERROR: No se pudo recuperar el repuesto ID #"
                          << det.getIdRepuesto() << " de la orden." << endl;
                return;
            }
        }
        if (!r.cadenasTerminadas()) {
            cout << "ERROR: El repuesto de la orden contiene una cadena sin terminador."
                      << endl;
            return;
        }
        float subtotal = det.subtotal();

        cout << left << setw(8) << r.getCodigo()
                  << setw(18) << string(r.getNombre()).substr(0, 16)
                  << setw(6) << det.getCantidad()
                  << fixed << setprecision(2)
                  << setw(8) << det.getPrecioUnitario()
                  << setw(8) << subtotal << endl;
    }
    cout << "----------------------------------------" << endl;
    cout << "Mano de obra: $" << fixed << setprecision(2)
              << o.getManoObra() << endl;
    cout << "TOTAL       : $" << fixed << setprecision(2)
              << totalOrden << endl;
    cout << "========================================" << endl;
}

void Interfaz::menuAbrirOrden() {
    cout << "\n--- ABRIR ORDEN DE SERVICIO ---" << endl;
    int idV = leerEnteroSeguro("ID del vehiculo: ", 1, 999999);
    int idM = leerEnteroSeguro("ID del mecanico: ", 1, 999999);

    char fecha[11];
    leerFormatoFijo("Fecha de apertura (YYYY-MM-DD): ", fecha, 10);
    int km = leerEnteroSeguro("Kilometraje de ingreso (>= 0): ", 0, 2000000);

    char falla[200];
    leerTextoNoVacio("Descripcion de la falla: ", falla, 200);

    string motivoFallo;
    OrdenServicio nueva;
    if (OperacionesOrdenes::abrir(idV, idM, fecha, falla, km, nueva, motivoFallo)) {
        cout << "¡Orden de servicio #" << nueva.getId()
                  << " abierta exitosamente y kilometraje del vehiculo actualizado!"
                  << endl;
    } else {
        cout << "ERROR: " << motivoFallo << endl;
    }
}

void Interfaz::menuAgregarRepuestoOrden() {
    cout << "\n--- AGREGAR REPUESTO A ORDEN ---" << endl;
    int idO = leerEnteroSeguro("ID de la orden: ", 1, 999999);
    int idR = leerEnteroSeguro("ID del repuesto: ", 1, 999999);
    int cant = leerEnteroSeguro("Cantidad (> 0): ", 1, 1000000);

    string motivoFallo;
    if (OperacionesOrdenes::agregarRepuesto(idO, idR, cant, motivoFallo)) {
        cout << "¡Repuesto agregado a la orden y stock descontado del inventario exitosamente!"
                  << endl;
    } else {
        cout << "ERROR: " << motivoFallo << endl;
    }
}

void Interfaz::menuVerDetalleOrden() {
    cout << "\n--- VER DETALLE DE ORDEN ---" << endl;
    int idO = leerEnteroSeguro("Ingrese el ID de la orden: ", 1, 999999);

    OrdenServicio o;
    if (OperacionesOrdenes::buscarPorID(idO, o)) {
        mostrarDetalleOrden(o);
    } else {
        cout << "ERROR: Orden no encontrada o fue eliminada." << endl;
    }
}

void Interfaz::menuQuitarRepuestoOrden() {
    cout << "\n--- QUITAR REPUESTO DE ORDEN ---" << endl;
    int idO = leerEnteroSeguro("ID de la orden: ", 1, 999999);
    int idR = leerEnteroSeguro("ID del repuesto a quitar de la linea: ", 1, 999999);

    string motivoFallo;
    if (OperacionesOrdenes::quitarRepuesto(idO, idR, motivoFallo)) {
        cout << "¡Linea removida exitosamente! El stock ha sido devuelto al inventario de forma segura."
                  << endl;
    } else {
        cout << "ERROR: " << motivoFallo << endl;
    }
}

void Interfaz::menuCerrarOrden() {
    cout << "\n--- CERRAR ORDEN DE SERVICIO ---" << endl;
    int idO = leerEnteroSeguro("ID de la orden: ", 1, 999999);

    float mano = leerFlotanteSeguro("Costo de mano de obra (>= 0): ", 0.0f, 1000000.0f);

    char conf = leerConfirmacionSiNo(
        "¿Desea cerrar esta orden? (Ya no se podran agregar repuestos) (S/N): ");

    if (conf == 'S') {
        string motivoFallo;
        if (OperacionesOrdenes::cerrar(idO, mano, motivoFallo)) {
            cout << "¡Orden cerrada exitosamente! Ya esta lista para facturar."
                      << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Operacion cancelada." << endl;
    }
}

void Interfaz::menuAnularOrden() {
    cout << "\n--- ANULAR ORDEN DE SERVICIO ---" << endl;
    int idO = leerEnteroSeguro("ID de la orden a anular: ", 1, 999999);

    char conf = leerConfirmacionSiNo(
        "¿Confirma la anulacion? (El stock de repuestos volvera automaticamente al inventario) (S/N): ");

    if (conf == 'S') {
        string motivoFallo;
        if (OperacionesOrdenes::anular(idO, motivoFallo)) {
            cout << "¡Orden anulada exitosamente! El stock fue devuelto al inventario de repuestos."
                      << endl;
        } else {
            cout << "ERROR: " << motivoFallo << endl;
        }
    } else {
        cout << "Operacion cancelada." << endl;
    }
}

void Interfaz::menuListarOrdenesPorEstado() {
    cout << "\n--- LISTAR ORDENES POR ESTADO ---" << endl;
    cout << "1. ABIERTA" << endl;
    cout << "2. CERRADA" << endl;
    cout << "3. ANULADA" << endl;

    int opcionEstado = leerEnteroSeguro("Seleccione una opcion: ", 1, 3);
    const char* estadoFiltro;
    if (opcionEstado == 1) {
        estadoFiltro = "ABIERTA";
    } else if (opcionEstado == 2) {
        estadoFiltro = "CERRADA";
    } else {
        estadoFiltro = "ANULADA";
    }

    OrdenServicio lista[OperacionesOrdenes::MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    string motivoFallo;

    if (OperacionesOrdenes::listarPorEstado(estadoFiltro, lista, cantidad, hayMas,
                                            motivoFallo)) {
        cout << "\nSe encontraron " << cantidad << " orden(es) en estado "
                  << estadoFiltro << ":" << endl;
        for (int i = 0; i < cantidad; i++) {
            mostrarDetalleOrden(lista[i]);
        }
        if (hayMas) {
            cout << "AVISO: Existen mas ordenes en este estado. Se muestran las primeras "
                      << OperacionesOrdenes::MAX_RESULTADOS << "." << endl;
        }
    } else if (!motivoFallo.empty()) {
        cout << "ERROR: " << motivoFallo << endl;
    } else {
        cout << "No se encontraron ordenes registradas con el estado "
                  << estadoFiltro << "." << endl;
    }
}

void Interfaz::menuOrdenes() {
    int opcion;
    do {
        cout << "\n=== ORDENES DE SERVICIO ===" << endl;
        cout << "1. Abrir orden" << endl;
        cout << "2. Agregar repuesto a orden" << endl;
        cout << "3. Quitar repuesto de orden" << endl;
        cout << "4. Cerrar orden" << endl;
        cout << "5. Anular orden" << endl;
        cout << "6. Ver detalle de orden" << endl;
        cout << "7. Listar ordenes por estado" << endl;
        cout << "0. Volver" << endl;

        opcion = leerEnteroSeguro("Seleccione opcion: ", 0, 7);
        switch (opcion) {
            case 1: menuAbrirOrden(); break;
            case 2: menuAgregarRepuestoOrden(); break;
            case 3: menuQuitarRepuestoOrden(); break;
            case 4: menuCerrarOrden(); break;
            case 5: menuAnularOrden(); break;
            case 6: menuVerDetalleOrden(); break;
            case 7: menuListarOrdenesPorEstado(); break;
            case 0: break;
        }
    } while (opcion != 0);
}

// ====================
// MODULO DE REPORTES
// ====================

void Interfaz::menuReportes() {
    int opcion;
    do {
        cout << "\n=== MODULO DE REPORTES ===" << endl;
        cout << "1. Historial de vehiculo por placa" << endl;
        cout << "2. Repuestos mas utilizados (Top 10)" << endl;
        cout << "3. Facturacion por mecanico" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEnteroSeguro("Seleccione una opcion: ", 0, 3);

        if (opcion == 1) {
            char placa[10];
            leerTextoNoVacio("Ingrese la placa exacta del vehiculo: ", placa, 10);
            Vehiculo v;
            OrdenServicio ords[100];
            int inicio = 0;
            int cant = 0;
            bool hayMas = false;
            float total = 0.0f;
            string motivoFallo;

            if (OperacionesReportes::historialVehiculo(placa, v, inicio, ords, cant,
                                                       hayMas, total, motivoFallo)) {
                cout << "\n--- HISTORIAL DEL VEHICULO: " << v.getPlaca()
                          << " ---" << endl;
                cout << "Propietario: " << v.getNombrePropietario() << " | "
                          << v.getMarca() << " " << v.getModelo()
                          << " (" << v.getAnio() << ")" << endl;
                do {
                    for (int i = 0; i < cant; i++) {
                        float totalOrden = 0.0f;
                        if (!OperacionesOrdenes::calcularTotal(ords[i], totalOrden)) {
                            cout << "ERROR: La orden #" << ords[i].getId()
                                      << " contiene datos de detalle o importes invalidos."
                                      << endl;
                            break;
                        }
                        Mecanico m;
                        if (!OperacionesMecanicos::obtenerHistorico(ords[i].getIdMecanico(), m)) {
                            cout << "ERROR: No se pudo recuperar el mecanico de la orden #"
                                      << ords[i].getId() << "." << endl;
                            break;
                        }
                        cout << " - Orden #" << ords[i].getId()
                                  << " | Fecha: " << ords[i].getFechaApertura()
                                  << " | Mecanico: " << m.getNombre()
                                  << (m.estaEliminado() ? " (BAJA)" : "")
                                  << " | Estado: " << ords[i].getEstado()
                                  << " | Total: $" << fixed << setprecision(2)
                                  << totalOrden << endl;
                    }
                    inicio += cant;
                    if (hayMas) {
                        if (!OperacionesReportes::historialVehiculo(
                                placa, v, inicio, ords, cant, hayMas, total, motivoFallo)) {
                            cout << "ERROR: "
                                      << (motivoFallo.empty()
                                              ? "No se pudo continuar leyendo el historial."
                                              : motivoFallo)
                                      << endl;
                            break;
                        }
                    }
                } while (hayMas);
                cout << "Total Facturado (Ordenes CERRADAS): $" << fixed
                          << setprecision(2) << total << endl;
            } else if (!motivoFallo.empty()) {
                cout << "ERROR: " << motivoFallo << endl;
            } else {
                cout << "ERROR: Vehiculo con placa '" << placa
                          << "' no encontrado." << endl;
            }
        } else if (opcion == 2) {
            TopRepuesto top10[10];
            int cantEncontrados = 0;
            string motivoFallo;
            cout << "\n--- TOP 10: REPUESTOS MAS UTILIZADOS (ORDENES CERRADAS) ---"
                      << endl;
            if (OperacionesReportes::topRepuestos(top10, cantEncontrados, motivoFallo)) {
                cout << left << setw(12) << "Codigo"
                          << setw(25) << "Nombre" << "Unidades" << endl;
                cout << "-----------------------------------------------" << endl;
                for (int i = 0; i < cantEncontrados; i++) {
                    cout << left << setw(12) << top10[i].codigo
                              << setw(25) << string(top10[i].nombre).substr(0, 24)
                              << top10[i].unidades << endl;
                }
            } else if (!motivoFallo.empty()) {
                cout << "ERROR: " << motivoFallo << endl;
            } else {
                cout << "No hay repuestos consumidos en ordenes cerradas."
                          << endl;
            }
        } else if (opcion == 3) {
            FilaFacturacionMecanico filas[OperacionesReportes::MAX_RESULTADOS];
            int cantFilas = 0;
            bool hayMas = false;
            string motivoFallo;
            cout << "\n--- FACTURACION POR MECANICO ---" << endl;
            if (OperacionesReportes::facturacionMecanicos(filas, cantFilas, hayMas,
                                                          motivoFallo)) {
                cout << "╔══════════════════════╦═══════════╦═══════════╦═══════════╗"
                          << endl;
                cout << "║ Mecanico             ║  Ordenes  ║  M. obra  ║ Repuestos ║"
                          << endl;
                cout << "╠══════════════════════╬═══════════╬═══════════╬═══════════╣"
                          << endl;
                for (int i = 0; i < cantFilas; i++) {
                    string nom = string(filas[i].nombre) +
                                      (filas[i].dadoDeBaja ? " (BAJA)" : "");
                    cout << "║ " << left << setw(21) << nom.substr(0, 21)
                              << "║ " << right << setw(9)
                              << filas[i].ordenesCerradas
                              << " ║ " << fixed << setprecision(2)
                              << setw(9) << filas[i].totalManoObra
                              << " ║ " << setw(9) << filas[i].totalRepuestos
                              << " ║" << endl;
                }
                cout << "╚══════════════════════╩═══════════╩═══════════╩═══════════╝"
                          << endl;
                if (hayMas) {
                    cout << "AVISO: Existen mas mecanicos en el archivo. Se muestran los primeros "
                              << OperacionesReportes::MAX_RESULTADOS << "." << endl;
                }
            } else if (!motivoFallo.empty()) {
                cout << "ERROR: " << motivoFallo << endl;
            } else {
                cout << "No hay mecanicos registrados." << endl;
            }
        }
    } while (opcion != 0);
}

// =========================
// MODULO DE MANTENIMIENTO
// =========================

void Interfaz::menuMantenimiento() {
    int opcion;
    do {
        cout << "\n=== MODULO DE MANTENIMIENTO ===" << endl;
        cout << "1. Crear respaldo (Backup)" << endl;
        cout << "2. Verificar integridad del sistema" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEnteroSeguro("Seleccione una opcion: ", 0, 2);

        if (opcion == 1) {
            string rutaBackup;
            string motivoFallo;
            if (OperacionesTaller::crearBackup(rutaBackup, motivoFallo)) {
                cout << "Respaldo creado exitosamente en: " << rutaBackup
                          << endl;
            } else {
                cout << "ERROR: " << motivoFallo << endl;
            }
        } else if (opcion == 2) {
            vector<string> errores;
            int contadores[4] = {0};

            OperacionesTaller::verificarIntegridadSistema(errores, contadores);

            for (size_t i = 0; i < errores.size(); i++) {
                cout << errores[i] << endl;
            }
            if (!errores.empty()) cout << endl;

            cout << "╔═══════════════════════════════════════════════════════╗"
                      << endl;
            cout << "║          REPORTE DE INTEGRIDAD DEL SISTEMA            ║"
                      << endl;
            cout << "╠═══════════════════════════════════════════════════════╣"
                      << endl;
            cout << "║ Vehiculos verificados : " << left << setw(30)
                      << contadores[0] << "║" << endl;
            cout << "║ Mecanicos verificados : " << left << setw(30)
                      << contadores[1] << "║" << endl;
            cout << "║ Repuestos verificados : " << left << setw(30)
                      << contadores[2] << "║" << endl;
            cout << "║ Ordenes verificadas   : " << left << setw(30)
                      << contadores[3] << "║" << endl;
            cout << "║                                                       ║"
                      << endl;
            cout << "║ Problemas encontrados : " << left << setw(30)
                      << errores.size() << "║" << endl;
            cout << "║ Estado: " << left << setw(46)
                      << (errores.empty() ? "SISTEMA INTEGRO" : "REQUIERE ATENCION")
                      << "║" << endl;
            cout << "╚═══════════════════════════════════════════════════════╝"
                      << endl;
        }
    } while (opcion != 0);
}

// =========================
// CICLO PRINCIPAL DE LA UI
// =========================

int Interfaz::ejecutar() {
    string motivoFallo;
    bool primeraEjecucion = false;
    if (!OperacionesTaller::cargarTaller(tallerActual, primeraEjecucion, motivoFallo)) {
        cerr << "ERROR al cargar los datos del taller: " << motivoFallo << endl;
        return 1;
    }

    if (primeraEjecucion) {
        char nombre[100], rif[20], direccion[200], telefono[20];
        cout << "==========================================" << endl;
        cout << "   PRIMER ARRANQUE - CONFIGURAR TALLER    " << endl;
        cout << "==========================================" << endl;
        leerTextoNoVacio("Nombre del taller: ", nombre, 100);
        leerTextoNoVacio("RIF: ", rif, 20);
        leerTextoNoVacio("Direccion: ", direccion, 200);
        leerTelefonoSeguro("Telefono: ", telefono, 20);

        tallerActual = Taller(nombre, rif, direccion, telefono);

        if (!OperacionesTaller::guardarTaller(tallerActual, motivoFallo)) {
            cerr << "ERROR al guardar los datos del taller: " << motivoFallo
                      << endl;
            return 1;
        }
        cout << "\n¡Taller configurado exitosamente!\n";
    }

    int opcion;
    do {
        cout << "\n╔═══════════════════════════════════════════╗" << endl;
        cout << "║       SISTEMA DE GESTION DE TALLER        ║" << endl;
        cout << "║ Taller: " << left << setw(33)
                  << string(tallerActual.getNombre()).substr(0, 33) << " ║"
                  << endl;
        cout << "╠═══════════════════════════════════════════╣" << endl;
        cout << "║ 1. Gestion de Vehiculos                   ║" << endl;
        cout << "║ 2. Gestion de Mecanicos                   ║" << endl;
        cout << "║ 3. Inventario de Repuestos                ║" << endl;
        cout << "║ 4. Ordenes de Servicio                    ║" << endl;
        cout << "║ 5. Reportes                               ║" << endl;
        cout << "║ 6. Mantenimiento                          ║" << endl;
        cout << "║ 0. Salir                                  ║" << endl;
        cout << "╚═══════════════════════════════════════════╝" << endl;

        opcion = leerEnteroSeguro("Seleccione una opcion: ", 0, 6);

        switch (opcion) {
            case 1: menuVehiculos(); break;
            case 2: menuMecanicos(); break;
            case 3: menuRepuestos(); break;
            case 4: menuOrdenes(); break;
            case 5: menuReportes(); break;
            case 6: menuMantenimiento(); break;
            case 0: {
                char cont = leerConfirmacionSiNo(
                    "¿Esta seguro de salir del sistema? (S/N): ");

                if (cont != 'S') {
                    opcion = -1;
                } else {
                    cout << "\nSaliendo del sistema... ¡Hasta luego!" << endl;
                }
                break;
            }
        }
    } while (opcion != 0);

    return 0;
}
