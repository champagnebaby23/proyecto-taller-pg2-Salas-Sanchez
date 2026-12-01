#include "interfaz/Interfaz.hpp"
#include "taller/OperacionesTaller.hpp"
#include <iostream>
#include <string>

using namespace std;

int main() {
    string motivoFallo;
    if (!OperacionesTaller::inicializarSistemaArchivos(motivoFallo)) {
        cerr << "ERROR al inicializar los archivos del sistema: "
             << motivoFallo << endl;
        return 1;
    }

    Interfaz interfaz;
    return interfaz.ejecutar();
}
