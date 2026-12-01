#ifndef ARCHIVO_HEADER_HPP
#define ARCHIVO_HEADER_HPP

// ============================================================
// METADATA ADMINISTRATIVA DE ARCHIVOS BINARIOS
// ============================================================
struct ArchivoHeader {
    int cantidadRegistros; // Total historico (incluye eliminados)
    int proximoID;         // Siguiente ID a asignar
    int registrosActivos;  // Registros con eliminado == false
    int version;           // Version del formato del archivo
};

#endif // ARCHIVO_HEADER_HPP
