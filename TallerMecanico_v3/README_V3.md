# Proyecto 3 - Taller mecánico

## Estructura y responsabilidades

```text
TallerMecanico_v3/
├── taller/        Taller y operaciones de configuración, respaldo, integridad y reportes
├── vehiculos/     Clase Vehiculo y reglas del dominio de vehículos
├── mecanicos/     Clase Mecanico y reglas del dominio de mecánicos
├── repuestos/     Clase Repuesto y reglas del inventario
├── ordenes/       OrdenServicio, DetalleOrden y operaciones compuestas de órdenes
├── persistencia/  ArchivoHeader y GestorArchivos genérico
├── interfaz/      Menús, lectura de consola y presentación
├── utilidades/    Validaciones de formato y formatos de presentación
├── datos/         Archivos .bin del Proyecto 2
├── pruebas/       Entradas/salidas P2, resultados V3 y diff_regresion.txt
├── main.cpp
└── Makefile
```

Las clases de entidad encapsulan registros y no leen/escriben archivos ni usan
consola. Los módulos de operaciones aplican reglas entre registros; no reciben
entrada del usuario ni calculan offsets. `GestorArchivos` contiene la persistencia
binaria común. `Interfaz` coordina los menús. `main.cpp` inicializa los archivos y
entrega el control a esa interfaz.

`OrdenServicio` contiene sus 15 `DetalleOrden` embebidos. Por eso las reglas de
acumular cantidades, quitar líneas, conservar el precio histórico y calcular el
total residen en la clase de orden: no existe un archivo independiente para el
detalle en el formato P2.

## Compilación y ejecución

Se necesita GNU Make y un compilador compatible con C++17 (`g++`).

```sh
make
make clean
make
./main
```

En Windows el ejecutable se llama `main.exe`; desde PowerShell se puede ejecutar
con `.\main.exe`. La compilación genera un `.o` y un `.d` por cada `.cpp`, y solo
vuelve a compilar los archivos afectados por cambios en fuentes o cabeceras.
`make clean` elimina los objetos, dependencias generadas y ejecutable, pero no
borra datos ni respaldos.

## Compatibilidad binaria con P2

Los cinco archivos originales de `V2.0/datos/` se copiaron sin conversión a
`datos/`. Se conserva el orden, tipo y tamaño de los campos persistidos. Los
`static_assert` de las clases guardadas protegen tanto el tamaño como la copia
trivial:

| Tipo | Bytes P2/V3 |
|---|---:|
| `ArchivoHeader` | 16 |
| `Taller` | 360 |
| `Vehiculo` | 288 |
| `Mecanico` | 176 |
| `Repuesto` | 208 |
| `DetalleOrden` | 12 |
| `OrdenServicio` | 464 |

Cada entidad persistida verifica su tamaño en su `.hpp` con `static_assert` y
verifica `is_trivially_copyable`. Las líneas de orden siguen dentro del
registro fijo `OrdenServicio`.

## Interfaz mínima requerida por `GestorArchivos<T>`

Los templates de registro usan una interfaz común:

```cpp
int getId() const;
void setId(int);
bool estaEliminado() const;
void setEliminado(bool);
void marcarComoEliminado();
void setFechaCreacion(time_t);
void setFechaUltimaModificacion(time_t);
static size_t tamano();
```

Además, `T` debe ser trivialmente copiable. `getId` permite comprobar ID y
calcular la posición; `setId` asigna el ID siguiente al guardar. Los métodos de
eliminación y fechas mantienen el estado lógico y las marcas de modificación.
`tamano` hace posible calcular el offset sin conocer el tipo concreto. La
propiedad de copia trivial garantiza que `read`/`write` de sus bytes no copien
punteros, recursos ni estado que necesite reconstrucción.

Los métodos template completos están en `persistencia/GestorArchivos.hpp`:
cada unidad de traducción que los instancia necesita ver su definición para que
el compilador pueda generar el código concreto para `T`. Si una definición se
mueve solo a un `.cpp`, otras unidades no pueden instanciarla y el enlace puede
terminar con una referencia indefinida.

El gestor expone `inicializarArchivo`, `leerHeader`, `actualizarHeader`,
`headerValido`, `inspeccionarArchivoEntidad`, `calcularOffset`, las operaciones
de `Taller` sin header (`cargarTaller`, `guardarTaller`) y los templates:
`guardar`, `leerPorID`, `sobrescribir`, `marcarEliminado`, `contarActivos` y
`recorrer`. `recorrer` recibe un callback para búsquedas secuenciales por campos
que no son el ID. No conoce reglas como placas únicas, stock o estado de órdenes.

Las firmas template públicas son:

```cpp
template <typename T>
static bool guardar(const char*, T&, string&);
template <typename T>
static bool guardar(const char*, T&);
template <typename T>
static bool leerPorID(const char*, int, T&, long* = nullptr);
template <typename T>
static bool sobrescribir(const char*, const T&);
template <typename T>
static bool marcarEliminado(const char*, int, string&);
template <typename T>
static int contarActivos(const char*);
template <typename T, typename Func>
static bool recorrer(const char*, Func, string&);
```

## Firmas públicas principales

Las entidades ofrecen constructores por defecto y con datos, getters `const`,
setters que devuelven `bool` y preservan el valor anterior si rechazan el dato,
`esCompleto()`, `cadenasTerminadas()` y `static size_t tamano()`.
Sus firmas comunes son `bool esCompleto() const`, `bool cadenasTerminadas() const`
y `static size_t tamano()`. `Vehiculo`, `Mecanico`, `Repuesto` y
`OrdenServicio` también declaran `bool estaEliminado() const`,
`time_t getFechaCreacion() const` y `time_t getFechaUltimaModificacion() const`.

```cpp
// Taller
Taller();
Taller(const char*, const char*, const char*, const char*);
const char* getNombre() const; const char* getRif() const;
const char* getDireccion() const; const char* getTelefono() const;
time_t getFechaCreacion() const; time_t getFechaUltimaModificacion() const;
bool setNombre(const char*); bool setRif(const char*);
bool setDireccion(const char*); bool setTelefono(const char*);
void setFechaCreacion(time_t); void setFechaUltimaModificacion(time_t);

// Vehiculo: la placa no cambia después de crear el registro.
Vehiculo();
Vehiculo(const char*, const char*, const char*, int, int,
         const char*, const char*, const char*);
int getId() const; const char* getPlaca() const; const char* getMarca() const;
const char* getModelo() const; int getAnio() const; int getKilometraje() const;
const char* getNombrePropietario() const; const char* getCedulaPropietario() const;
const char* getTelefonoPropietario() const;
bool setMarca(const char*); bool setModelo(const char*); bool setAnio(int);
bool setKilometraje(int); bool setNombrePropietario(const char*);
bool setCedulaPropietario(const char*); bool setTelefonoPropietario(const char*);

// Mecanico: cédula y fecha de ingreso son inmutables.
Mecanico();
Mecanico(const char*, const char*, const char*, const char*);
int getId() const; const char* getNombre() const; const char* getCedula() const;
const char* getEspecialidad() const; const char* getFechaIngreso() const;
bool setNombre(const char*); bool setEspecialidad(const char*);

// Repuesto: código inmutable.
Repuesto();
Repuesto(const char*, const char*, const char*, float, int, int);
int getId() const; const char* getCodigo() const; const char* getNombre() const;
const char* getMarca() const; float getPrecio() const; int getStock() const;
int getStockMinimo() const;
bool setNombre(const char*); bool setMarca(const char*); bool setPrecio(float);
bool setStock(int); bool setStockMinimo(int);

// DetalleOrden
DetalleOrden(); DetalleOrden(int, int, float);
int getIdRepuesto() const; int getCantidad() const; float getPrecioUnitario() const;
bool setCantidad(int); float subtotal() const; bool esValido() const;
static size_t tamano();

// OrdenServicio
OrdenServicio(); OrdenServicio(int, int, const char*, const char*, int);
int getId() const; int getIdVehiculo() const; int getIdMecanico() const;
const char* getFechaApertura() const; const char* getFechaCierre() const;
const char* getEstado() const; const char* getDescripcionFalla() const;
int getKilometrajeIngreso() const; float getManoObra() const;
int getNumDetalles() const; const DetalleOrden& getDetalle(int) const;
bool setManoObra(float); bool setEstado(const char*); bool setFechaCierre(const char*);
bool agregarDetalle(int, int, float); bool quitarDetalle(int);
int buscarIndiceDe(int) const; bool acumularDetalle(int, int);
float calcularTotal() const; bool detallesValidos() const; bool dentroDelLimite() const;
```

La interfaz de persistencia también incluye en `Vehiculo`, `Mecanico`,
`Repuesto` y `OrdenServicio`: `setId(int)`, `setEliminado(bool)`,
`marcarComoEliminado()`, `setFechaCreacion(time_t)` y
`setFechaUltimaModificacion(time_t)`. `Taller` solo necesita los setters de
fechas y se persiste mediante las dos funciones dedicadas del gestor.

Operaciones de dominio públicas:

```cpp
OperacionesVehiculos::agregar, buscarPorID, buscarPorPlaca,
    buscarPorPropietario, listar, actualizar, eliminar
OperacionesMecanicos::registrar, buscarPorID, obtenerHistorico,
    buscarPorCedula, contarOrdenesAbiertas, listar, eliminar
OperacionesRepuestos::registrar, buscarPorID, obtenerHistorico,
    buscarPorCodigo, buscarPorNombreParcial, registrarEntradaMercancia,
    listar, cambiarPrecio, eliminar
OperacionesOrdenes::abrir, agregarRepuesto, quitarRepuesto, cerrar,
    anular, validarOrden, validarDetalle, calcularTotal, buscarPorID,
    listarPorEstado
OperacionesReportes::historialVehiculo, topRepuestos, facturacionMecanicos
OperacionesTaller::inicializarSistemaArchivos, cargarTaller, guardarTaller,
    crearBackup, verificarIntegridadSistema
```

Firmas completas de los módulos de operaciones:

```cpp
class OperacionesVehiculos {
public:
    static bool agregar(Vehiculo&, string&);
    static bool buscarPorID(int, Vehiculo&, bool&, long&);
    static bool buscarPorPlaca(const char*, Vehiculo&, string&);
    static bool buscarPorPropietario(const char*, Vehiculo[], int&, bool&, string&);
    static bool listar(Vehiculo[], int&, bool&, string&);
    static bool actualizar(int, const Vehiculo&, string&);
    static bool eliminar(int, string&);
};

class OperacionesMecanicos {
public:
    static bool registrar(Mecanico&, string&);
    static bool buscarPorID(int, Mecanico&, bool&, long* = nullptr);
    static bool obtenerHistorico(int, Mecanico&);
    static bool buscarPorCedula(const char*, Mecanico&, string&);
    static bool contarOrdenesAbiertas(int, int&, string&);
    static bool listar(Mecanico[], int&, bool&, string&);
    static bool eliminar(int, string&);
};

class OperacionesRepuestos {
public:
    static bool registrar(Repuesto&, string&);
    static bool buscarPorID(int, Repuesto&, bool&, long* = nullptr);
    static bool obtenerHistorico(int, Repuesto&);
    static bool buscarPorCodigo(const char*, Repuesto&, string&);
    static bool buscarPorNombreParcial(const char*, Repuesto[], int&, bool&, string&);
    static bool registrarEntradaMercancia(int, int, string&);
    static bool listar(Repuesto[], int&, bool&, string&);
    static bool cambiarPrecio(int, float, string&);
    static bool eliminar(int, string&);
};

class OperacionesOrdenes {
public:
    static bool abrir(int, int, const char*, const char*, int, OrdenServicio&, string&);
    static bool agregarRepuesto(int, int, int, string&);
    static bool quitarRepuesto(int, int, string&);
    static bool cerrar(int, float, string&);
    static bool anular(int, string&);
    static bool validarOrden(const OrdenServicio&);
    static bool validarDetalle(const OrdenServicio&);
    static bool calcularTotal(const OrdenServicio&, float&);
    static bool buscarPorID(int, OrdenServicio&, long* = nullptr);
    static bool listarPorEstado(const char*, OrdenServicio[], int&, bool&, string&);
};

class OperacionesReportes {
public:
    static bool historialVehiculo(const char*, Vehiculo&, int, OrdenServicio[], int&,
                                  bool&, float&, string&);
    static bool topRepuestos(TopRepuesto[], int&, string&);
    static bool facturacionMecanicos(FilaFacturacionMecanico[], int&, bool&, string&);
};

class OperacionesTaller {
public:
    static bool inicializarSistemaArchivos(string&);
    static bool cargarTaller(Taller&, bool&, string&);
    static bool guardarTaller(const Taller&, string&);
    static bool crearBackup(string&, string&);
    static void verificarIntegridadSistema(vector<string>&, int[]);
};

class Interfaz {
public:
    Interfaz() = default;
    int ejecutar();
};
```

En las clases de operaciones, los constructores son privados/eliminados; todas
las funciones listadas son `static`. `Validaciones` publica `fechaValidaISO(const
char*)`, `especialidadValida(const char*)`, `estadoOrdenValido(const char*)`,
`textoValido(const char*, int)`, `enRangoEntero(int, int, int)` y
`enRangoFlotante(float, float, float)`. `Formatos` publica
`aMinusculas(const char*, char*, size_t)`,
`contieneSubcadena(const char*, const char*)`,
`contieneNumeros(const char*)` y `cadenaTerminada(const char*, size_t)`.
Ambas clases tienen constructor privado eliminado, de modo que no se pueden
instanciar.

`GestorArchivos` también es una clase estática. Además de los templates ya
listados, su interfaz pública no-template es:

```cpp
static bool asegurarDirectorioDatos(string&);
static bool inicializarArchivo(const char*, size_t = 0);
static bool leerHeader(const char*, ArchivoHeader&);
static bool actualizarHeader(const char*, const ArchivoHeader&);
static bool headerValido(const ArchivoHeader&);
static bool inspeccionarArchivoEntidad(const char*, size_t, int&, bool&, string&);
static long calcularOffset(int, size_t);
static bool crearBackupArchivos(string&, string&);
static bool cargarTaller(Taller&, bool&);
static bool guardarTaller(const Taller&);
```

La interfaz pública de consola es `Interfaz()` y `int ejecutar()`. Las restantes
funciones de `Interfaz` son privadas porque solo implementan menús, lectura y
presentación.

## Regresión y casos de prueba

`pruebas/` conserva las entradas y salidas originales de P2. Las salidas reales
obtenidas con V3 están en `pruebas/salidas_v3/`; el resumen del diff está en
`pruebas/diff_regresion.txt`. Se ejecutaron las 17 sesiones de las pruebas 1 a
8. Tras normalizar solo las fechas y timestamps variables, las 17 salidas son
idénticas a P2, sin errores de ejecución ni mensajes en `stderr`.

1. La fecha de cierre y el nombre del backup incluyen la fecha/hora de ejecución;
   se normalizaron esos valores variables antes de comparar.
2. Para la prueba 7, entre las sesiones `7a` y `7b` se restauró
   `vehiculos.bin` desde el backup creado por `7a`, simulando la restauración
   parcial descrita por el caso. El test no altera esa secuencia por sí solo.

Los cinco `.bin` copiados desde P2 conservan exactamente los mismos SHA-256 que
sus originales.

Las comprobaciones adicionales de setters y validación de registros están en
`pruebas/verificacion_setters.txt`: se rechazó el año 1900 conservando el año
anterior y se rechazó un precio de cero sin escribir el repuesto. Las pruebas
de compilación de los casos 4 y 6 están registradas en
`pruebas/validaciones_compilacion.txt`.
Al añadir temporalmente `string` a `Mecanico`, la compilación falló con
`static assertion failed: Mecanico debe mantener el mismo tamano que el struct
del Proyecto 2 (176 bytes)` y
`static assertion failed: Mecanico debe ser trivialmente copiable para
read/write byte a byte`; el tamaño observado fue 208 bytes. Al intentar
instanciar `Validaciones`, se obtuvo
`use of deleted function 'Validaciones::Validaciones()'`.

## Preguntas de análisis

1. **¿Por qué los templates se implementan en el `.hpp`?** La definición debe
   estar visible donde el compilador instancia `GestorArchivos<T>`. Si solo se
   declara en el header y se define en un `.cpp`, otras unidades pueden compilar
   una llamada pero no generar la especialización; el enlace reporta una
   referencia indefinida.
2. **¿Qué otros cambios pueden invalidar la copia trivial?** Un destructor
   definido por el usuario y una función virtual (que añade comportamiento y
   normalmente un puntero a tabla virtual) hacen fallar la propiedad. Un
   constructor de copia personalizado también puede hacerlo. Si se aceptaran,
   `read`/`write` copiarían bytes que podrían ser punteros, vtables o recursos
   cuya representación no se puede reconstruir de forma portable.
3. **¿Por qué la placa única no pertenece al setter de `Vehiculo`?** El setter
   solo conoce ese objeto; la unicidad depende de consultar otros vehículos
   activos. La regla vive en `OperacionesVehiculos::agregar`, que recorre los
   registros mediante `GestorArchivos`.
