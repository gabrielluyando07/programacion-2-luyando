// Caso de Uso 3: los setters protegen el objeto.
// No usa la Interfaz (que ya filtra algunos valores antes de llegar a la clase): llama directo a las clases.
// Compilar y correr con:  bash pruebas/ejecutar_caso3.sh
#include <iostream>
#include <fstream>
#include "vehiculos/Vehiculo.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"
#include "repuestos/Repuesto.hpp"
#include "repuestos/OperacionesRepuestos.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"

using namespace std;

long tamanoArchivo(const char* ruta) {
    ifstream f(ruta, ios::binary | ios::ate);
    return (long)f.tellg();
}

int main() {
    InfoError info;

    cout << "--- 1. Intentar actualizar el ano del vehiculo ID 1 a 1900 ---\n";
    Vehiculo antes;
    GestorArchivos::leerPorID(RUTA_VEHICULOS, 1, antes);
    cout << "Ano antes: " << antes.getAnio() << "\n";
    Resultado r = OperacionesVehiculos::actualizar(1, antes.getMarca(), antes.getModelo(), 1900,
                                                   antes.getNombrePropietario(), antes.getCedulaPropietario(),
                                                   antes.getTelefonoPropietario(), info);
    cout << "actualizar(...1900...) devolvio: " << (r == ERR_ANIO_INVALIDO ? "ERR_ANIO_INVALIDO" : "otro resultado")
         << " (ano rechazado: " << info.cantidad << ")\n";

    cout << "\n--- 2. Mostrar el vehiculo: conserva su ano anterior ---\n";
    Vehiculo despues;
    GestorArchivos::leerPorID(RUTA_VEHICULOS, 1, despues);
    cout << "Ano despues (leido del archivo): " << despues.getAnio() << "\n";

    cout << "\n--- 2b. El setter por si solo (objeto en memoria) ---\n";
    Vehiculo v = antes;
    bool ok = v.setAnio(1900);
    cout << "v.setAnio(1900) devolvio " << (ok ? "true" : "false") << "; el ano sigue siendo " << v.getAnio() << "\n";

    cout << "\n--- 3. Registrar un repuesto con precio 0 ---\n";
    long bytesAntes = tamanoArchivo(RUTA_REPUESTOS);
    Repuesto nuevo;
    r = OperacionesRepuestos::registrar("PRUEBA-01", "Repuesto de prueba", "Marca", 0, 5, 1, nuevo, info);
    long bytesDespues = tamanoArchivo(RUTA_REPUESTOS);
    cout << "registrar(precio 0) devolvio: " << (r == ERR_PRECIO_INVALIDO ? "ERR_PRECIO_INVALIDO" : "otro resultado") << "\n";
    cout << "repuestos.bin antes: " << bytesAntes << " bytes; despues: " << bytesDespues << " bytes -> "
         << (bytesAntes == bytesDespues ? "NO se escribio nada en disco" : "SE ESCRIBIO (error)") << "\n";
    return 0;
}
