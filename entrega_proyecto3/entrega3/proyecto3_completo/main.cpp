#include <cstring>
#include <iostream>
#include "interfaz/Interfaz.hpp"
#include "taller/OperacionesTaller.hpp"

// main solo prepara los archivos y le entrega el control a Interfaz.
// Con --eco se repite en pantalla cada linea leida (sirve para guardar las pruebas con entrada redirigida).
int main(int argc, char* argv[]) {
    bool eco = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--eco") == 0) eco = true;
    }

    if (OperacionesTaller::iniciarSistema() != OK) {
        std::cout << "ERROR: No se pudieron preparar los archivos de la carpeta datos/.\n";
        return 1;
    }
    return Interfaz::ejecutar(eco);
}
