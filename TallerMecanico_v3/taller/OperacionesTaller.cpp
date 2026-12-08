#include "OperacionesTaller.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include <cmath>
#include <cstring>
using namespace std;

// Garantiza que exista la carpeta de datos y que los archivos binarios de entidades existan y sean consistentes
bool OperacionesTaller::inicializarSistemaArchivos(string& motivoFallo) {
    if (!GestorArchivos::asegurarDirectorioDatos(motivoFallo)) return false;

    const struct {
        const char* ruta;
        size_t tamanoRegistro;
    } archivos[] = {
        {RUTA_VEHICULOS, Vehiculo::tamano()},
        {RUTA_MECANICOS, Mecanico::tamano()},
        {RUTA_REPUESTOS, Repuesto::tamano()},
        {RUTA_ORDENES,   OrdenServicio::tamano()}
    };
    // Garantiza que cada archivo exista y tenga un header consistente
    for (size_t i = 0; i < sizeof(archivos) / sizeof(archivos[0]); i++) {
        if (!GestorArchivos::inicializarArchivo(archivos[i].ruta,
                                                 archivos[i].tamanoRegistro)) {
            motivoFallo = "No se pudo inicializar " + string(archivos[i].ruta) +
                          " (archivo inexistente, ilegible o con metadata/contenido inconsistente).";
            return false;
        }
    }
    return true;
}

// Carga el registro Taller desde datos/taller.bin, si no existe, devuelve primeraEjecucion = true y un Taller vacio
bool OperacionesTaller::cargarTaller(Taller& t, bool& primeraEjecucion,
                                     string& motivoFallo) {
    bool noExiste = false;
    primeraEjecucion = false;
    if (GestorArchivos::cargarTaller(t, noExiste)) {
        if (!t.cadenasTerminadas()) {
            motivoFallo = "datos/taller.bin contiene una cadena sin terminador.";
            return false;
        }
        return true;
    }
    if (noExiste) {
        primeraEjecucion = true;
        t = Taller();
        return true;
    }
    motivoFallo = "taller.bin existe, pero no se pudo leer un registro Taller completo.";
    return false;
}

// Guarda el registro Taller en datos/taller.bin, validando que sea completo y consistente
bool OperacionesTaller::guardarTaller(const Taller& t, string& motivoFallo) {
    if (!t.cadenasTerminadas()) {
        motivoFallo = "Los datos del taller contienen cadenas sin terminador.";
        return false;
    }
    if (!t.esCompleto()) {
        motivoFallo = "Los datos obligatorios del taller estan incompletos.";
        return false;
    }
    if (!GestorArchivos::guardarTaller(t)) {
        motivoFallo = "No se pudo escribir datos/taller.bin.";
        return false;
    }
    return true;
}

// Crea un backup de todos los archivos binarios del sistema, generando un nombre unico para la carpeta de respaldo
bool OperacionesTaller::crearBackup(string& rutaGenerada,
                                    string& motivoFallo) {
    return GestorArchivos::crearBackupArchivos(rutaGenerada, motivoFallo);
}

// Verifica la integridad de todos los archivos binarios del sistema, reportando errores y contadores de registros fisicos
void OperacionesTaller::verificarIntegridadSistema(vector<string>& errores,
                                                   int contadores[]) {
    errores.clear();
    for (int i = 0; i < 4; i++) contadores[i] = 0;

    Taller taller;
    bool tallerNoExiste = false;
    if (!GestorArchivos::cargarTaller(taller, tallerNoExiste)) {
        errores.push_back(tallerNoExiste
            ? "ROTO: Falta datos/taller.bin."
            : "ROTO: datos/taller.bin no contiene un registro Taller completo.");
    } else if (!taller.cadenasTerminadas()) {
        errores.push_back("ROTO: datos/taller.bin contiene una cadena sin terminador.");
    }

    ArchivoHeader hVeh = {};
    ArchivoHeader hMec = {};
    ArchivoHeader hRep = {};
    ArchivoHeader hOrd = {};
    int realesVeh = 0, realesMec = 0, realesRep = 0, realesOrd = 0;

    auto inspeccionar = [&](const char* ruta, size_t tamRegistro,
                            ArchivoHeader& h, int& reales) {
        string motivoFallo;
        bool registroIncompleto = false;
        if (!GestorArchivos::leerHeader(ruta, h)) {
            errores.push_back("ROTO: No se pudo leer el header de " + string(ruta));
            return false;
        }
        if (!GestorArchivos::inspeccionarArchivoEntidad(ruta, tamRegistro, reales,
                                                        registroIncompleto, motivoFallo)) {
            errores.push_back("ROTO: " + motivoFallo);
            return false;
        }
        if (registroIncompleto) {
            errores.push_back("ROTO: " + string(ruta) +
                              " termina con un registro incompleto");
        }
        if (h.cantidadRegistros != reales) {
            errores.push_back("ROTO: Header de " + string(ruta) + " indica " +
                              to_string(h.cantidadRegistros) +
                              " registros; el archivo contiene " +
                              to_string(reales));
        }
        if (!GestorArchivos::headerValido(h)) {
            errores.push_back("ROTO: Metadata invalida en el header de " +
                              string(ruta));
        }
        return true;
    };

    bool vehiculosDisponibles = inspeccionar(RUTA_VEHICULOS, Vehiculo::tamano(),
                                             hVeh, realesVeh);
    bool mecanicosDisponibles = inspeccionar(RUTA_MECANICOS, Mecanico::tamano(),
                                             hMec, realesMec);
    bool repuestosDisponibles = inspeccionar(RUTA_REPUESTOS, Repuesto::tamano(),
                                             hRep, realesRep);
    bool ordenesDisponibles   = inspeccionar(RUTA_ORDENES,   OrdenServicio::tamano(),
                                             hOrd, realesOrd);

    contadores[0] = realesVeh;
    contadores[1] = realesMec;
    contadores[2] = realesRep;
    contadores[3] = realesOrd;

    int activosVeh = 0, activosMec = 0, activosRep = 0, activosOrd = 0;

    if (vehiculosDisponibles) {
        int limite = hVeh.cantidadRegistros < realesVeh ? hVeh.cantidadRegistros : realesVeh;
        for (int i = 1; i <= limite; i++) {
            Vehiculo v;
            if (!GestorArchivos::leerPorID(RUTA_VEHICULOS, i, v)) {
                errores.push_back("ROTO: Fallo al leer el vehiculo ID " +
                                  to_string(i));
                continue;
            }
            if (!v.estaEliminado()) activosVeh++;
            if (v.getId() != i) {
                errores.push_back("ROTO: El registro fisico de vehiculo " +
                                  to_string(i) + " declara el ID " +
                                  to_string(v.getId()));
            }
            if (!v.cadenasTerminadas()) {
                errores.push_back("ROTO: El vehiculo ID " + to_string(i) +
                                  " contiene una cadena sin terminador.");
            }
        }
        if (hVeh.registrosActivos != activosVeh) {
            errores.push_back("ROTO: Header de vehiculos.bin indica " +
                              to_string(hVeh.registrosActivos) +
                              " activos; se contaron " + to_string(activosVeh));
        }
    }

    if (mecanicosDisponibles) {
        int limite = hMec.cantidadRegistros < realesMec ? hMec.cantidadRegistros : realesMec;
        for (int i = 1; i <= limite; i++) {
            Mecanico m;
            if (!GestorArchivos::leerPorID(RUTA_MECANICOS, i, m)) {
                errores.push_back("ROTO: Fallo al leer el mecanico ID " +
                                  to_string(i));
                continue;
            }
            if (!m.estaEliminado()) activosMec++;
            if (m.getId() != i) {
                errores.push_back("ROTO: El registro fisico de mecanico " +
                                  to_string(i) + " declara el ID " +
                                  to_string(m.getId()));
            }
            if (!m.cadenasTerminadas() ||
                !Validaciones::fechaValidaISO(m.getFechaIngreso())) {
                errores.push_back("ROTO: El mecanico ID " + to_string(i) +
                                  " contiene cadenas o fecha de ingreso invalidas.");
            }
        }
        if (hMec.registrosActivos != activosMec) {
            errores.push_back("ROTO: Header de mecanicos.bin indica " +
                              to_string(hMec.registrosActivos) +
                              " activos; se contaron " + to_string(activosMec));
        }
    }

    if (repuestosDisponibles) {
        int limite = hRep.cantidadRegistros < realesRep ? hRep.cantidadRegistros : realesRep;
        for (int i = 1; i <= limite; i++) {
            Repuesto r;
            if (!GestorArchivos::leerPorID(RUTA_REPUESTOS, i, r)) {
                errores.push_back("ROTO: Fallo al leer el repuesto ID " +
                                  to_string(i));
                continue;
            }
            if (!r.estaEliminado()) activosRep++;
            if (r.getId() != i) {
                errores.push_back("ROTO: El registro fisico de repuesto " +
                                  to_string(i) + " declara el ID " +
                                  to_string(r.getId()));
            }
            if (!r.cadenasTerminadas()) {
                errores.push_back("ROTO: El repuesto ID " + to_string(i) +
                                  " contiene una cadena sin terminador.");
            }
            if (!isfinite(r.getPrecio()) || r.getPrecio() <= 0.0f ||
                r.getStockMinimo() < 0) {
                errores.push_back("ROTO: El repuesto ID " + to_string(i) +
                                  " contiene precio o stock minimo invalido.");
            }
            if (r.getStock() < 0) {
                errores.push_back("ROTO: Repuesto ID " + to_string(r.getId()) +
                                  " tiene stock negativo (" +
                                  to_string(r.getStock()) + ")");
            }
        }
        if (hRep.registrosActivos != activosRep) {
            errores.push_back("ROTO: Header de repuestos.bin indica " +
                              to_string(hRep.registrosActivos) +
                              " activos; se contaron " + to_string(activosRep));
        }
    }

    if (ordenesDisponibles) {
        int limite = hOrd.cantidadRegistros < realesOrd ? hOrd.cantidadRegistros : realesOrd;
        for (int i = 1; i <= limite; i++) {
            OrdenServicio o;
            if (!GestorArchivos::leerPorID(RUTA_ORDENES, i, o)) {
                errores.push_back("ROTO: Fallo al leer la orden ID " +
                                  to_string(i));
                continue;
            }
            if (!o.estaEliminado()) activosOrd++;
            else {
                errores.push_back("ROTO: La orden #" + to_string(o.getId()) +
                                  " esta marcada como eliminada");
            }
            if (o.getId() != i) {
                errores.push_back("ROTO: El registro fisico de orden " +
                                  to_string(i) + " declara el ID " +
                                  to_string(o.getId()));
            }
            if (!o.cadenasTerminadas() ||
                !Validaciones::fechaValidaISO(o.getFechaApertura()) ||
                (o.getFechaCierre()[0] != '\0' &&
                 !Validaciones::fechaValidaISO(o.getFechaCierre()))) {
                errores.push_back("ROTO: La orden #" + to_string(i) +
                                  " contiene cadenas o fechas invalidas.");
                continue;
            }
            if (!Validaciones::estadoOrdenValido(o.getEstado())) {
                errores.push_back("ROTO: La orden #" + to_string(i) +
                                  " tiene un estado invalido.");
                continue;
            }
            if (!isfinite(o.getManoObra()) || o.getManoObra() < 0.0f) {
                errores.push_back("ROTO: La orden #" + to_string(i) +
                                  " contiene un importe de mano de obra invalido.");
            }

            Vehiculo v;
            long offsetV = 0;
            if (!vehiculosDisponibles || o.getIdVehiculo() < 1 ||
                o.getIdVehiculo() > realesVeh ||
                !GestorArchivos::leerPorID(RUTA_VEHICULOS, o.getIdVehiculo(), v, &offsetV)) {
                errores.push_back("ROTO: Orden #" + to_string(o.getId()) +
                                  " apunta al vehiculo ID " +
                                  to_string(o.getIdVehiculo()) +
                                  " (no existe o no se pudo leer en vehiculos.bin)");
            } else if (v.estaEliminado() &&
                       strcmp(o.getEstado(), "ABIERTA") == 0) {
                errores.push_back("ROTO: Orden #" + to_string(o.getId()) +
                                  " esta ABIERTA pero su vehiculo ID " +
                                  to_string(o.getIdVehiculo()) + " no esta activo");
            }

            Mecanico m;
            if (!mecanicosDisponibles || o.getIdMecanico() < 1 ||
                o.getIdMecanico() > realesMec ||
                !GestorArchivos::leerPorID(RUTA_MECANICOS, o.getIdMecanico(), m)) {
                errores.push_back("ROTO: Orden #" + to_string(o.getId()) +
                                  " apunta al mecanico ID " +
                                  to_string(o.getIdMecanico()) +
                                  " (no existe o no se pudo leer en mecanicos.bin)");
            } else if (strcmp(o.getEstado(), "ABIERTA") == 0 && m.estaEliminado()) {
                errores.push_back("ROTO: Orden #" + to_string(o.getId()) +
                                  " esta ABIERTA pero su mecanico ID " +
                                  to_string(o.getIdMecanico()) + " no esta activo");
            }

            if (!o.detallesValidos()) {
                errores.push_back("ROTO: Orden #" + to_string(o.getId()) +
                                  " tiene un conteo o contenido de detalle invalido.");
                continue;
            }
            for (int j = 0; j < o.getNumDetalles(); j++) {
                int idR = o.getDetalle(j).getIdRepuesto();
                Repuesto r;
                if (!repuestosDisponibles || idR < 1 || idR > realesRep ||
                    !GestorArchivos::leerPorID(RUTA_REPUESTOS, idR, r)) {
                    errores.push_back("ROTO: Orden #" + to_string(o.getId()) +
                                      " contiene en su detalle el repuesto ID " +
                                      to_string(idR) +
                                      " (no existe o no se pudo leer en repuestos.bin)");
                } else if (r.estaEliminado()) {
                    errores.push_back("ROTO: Orden #" + to_string(o.getId()) +
                                      " referencia un repuesto dado de baja.");
                }
            }
        }
        if (hOrd.registrosActivos != activosOrd) {
            errores.push_back("ROTO: Header de ordenes.bin indica " +
                              to_string(hOrd.registrosActivos) +
                              " activos; se contaron " + to_string(activosOrd));
        }
    }
}
