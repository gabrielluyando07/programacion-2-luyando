#include "interfaz/Interfaz.hpp"

#include <iostream>
#include "persistencia/ArchivoHeader.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "utilidades/Validaciones.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"

using namespace std;

// ---------------------------------------------------------------------
// MENU DE VEHICULOS
// ---------------------------------------------------------------------

void Interfaz::menuRegistrarVehiculo() {
    char placa[10], marca[50], modelo[50], propietario[100], cedula[20], telefono[20];
    int anio = 0, km = 0;
    cout << "\n--- REGISTRAR VEHICULO (escriba CANCELAR para cancelar) ---\n";
    bool completo =
        pedirTextoValido("Placa (6 o 7 caracteres alfanumericos): ", placa, 10, Validaciones::esPlacaValida,
                         "La placa debe ser alfanumerica, de 6 a 7 caracteres.") &&
        pedirTexto("Marca: ", marca, 50) &&
        pedirTexto("Modelo: ", modelo, 50) &&
        pedirEnteroEnRango("Ano (1950-2027): ", anio, Vehiculo::ANIO_MINIMO, Vehiculo::ANIO_MAXIMO) &&
        pedirEnteroEnRango("Kilometraje: ", km, 0, SIN_LIMITE) &&
        pedirTexto("Nombre del propietario: ", propietario, 100) &&
        pedirTextoValido("Cedula del propietario (ej: V-12345678): ", cedula, 20, Validaciones::esCedulaValida,
                         "La cedula debe tener solo digitos (prefijo V-, E- o J- opcional).") &&
        pedirTexto("Telefono del propietario: ", telefono, 20);
    if (!completo) {
        cout << "Registro cancelado. No se creo ningun vehiculo.\n";
        return;
    }
    if (!pedirSN("Guardar este vehiculo? (S/N): ")) {
        cout << "Registro cancelado. No se creo ningun vehiculo.\n";
        return;
    }
    Vehiculo creado;
    InfoError info;
    Resultado r = OperacionesVehiculos::agregar(placa, marca, modelo, anio, km, propietario, cedula, telefono,
                                                creado, info);
    if (r == OK) cout << "Vehiculo registrado: " << creado.getPlaca() << " - " << creado.getMarca() << " "
                      << creado.getModelo() << " (ID " << creado.getId() << ").\n";
    else mostrarError(r, info);
}

void Interfaz::menuBuscarVehiculo() {
    cout << "\nBuscar por: 1. ID   2. Placa exacta   3. Propietario (parcial)\n";
    int tipo = 0;
    if (!pedirEnteroEnRango("Opcion: ", tipo, 1, 3)) return;

    InfoError info;
    Vehiculo v;
    Resultado r;
    if (tipo == 1) {
        int id = 0;
        if (!pedirEnteroEnRango("ID del vehiculo: ", id, 1, SIN_LIMITE)) return;
        r = OperacionesVehiculos::obtenerPorID(id, v, info);
        if (r == OK) {
            cout << "\nVehiculo encontrado:\n";
            mostrarVehiculo(v);
        } else {
            mostrarError(r, info);
        }
        if (r == OK || r == ERR_VEHICULO_ELIMINADO) {
            cout << "[DEBUG] Registro ID " << id << " leido directamente en el byte "
                 << GestorArchivos::ultimaPosicionLeida()
                 << " (= " << sizeof(ArchivoHeader) << " + " << (id - 1) << " * " << Vehiculo::tamano()
                 << "), sin recorrer el archivo.\n";
        }
    } else if (tipo == 2) {
        char placa[10];
        if (!pedirTexto("Placa: ", placa, 10)) return;
        r = OperacionesVehiculos::obtenerPorPlaca(placa, v, info);
        if (r == OK) {
            cout << "\nVehiculo encontrado:\n";
            mostrarVehiculo(v);
        } else {
            mostrarError(r, info);
        }
    } else {
        char texto[100];
        if (!pedirTexto("Nombre del propietario (parcial): ", texto, 100)) return;
        Vehiculo encontrados[MAX_RESULTADOS];
        int cantidad = 0;
        bool hayMas = false;
        r = OperacionesVehiculos::buscarPorPropietario(texto, encontrados, cantidad, hayMas, info);
        if (r != OK) {
            mostrarError(r, info);
        } else if (cantidad == 0) {
            cout << "No se encontraron vehiculos con propietario que contenga '" << texto << "'.\n";
        } else {
            mostrarListaVehiculos(encontrados, cantidad, hayMas);
        }
    }
}

void Interfaz::menuActualizarVehiculo() {
    int id = 0;
    cout << "\n--- ACTUALIZAR VEHICULO (escriba CANCELAR para cancelar) ---\n";
    if (!pedirEnteroEnRango("ID del vehiculo: ", id, 1, SIN_LIMITE)) return;

    InfoError info;
    Vehiculo actual;
    Resultado r = OperacionesVehiculos::obtenerPorID(id, actual, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    cout << "Datos actuales:\n";
    mostrarVehiculo(actual);
    cout << "(La placa y el kilometraje no se pueden cambiar.)\n";

    char marca[50], modelo[50], propietario[100], cedula[20], telefono[20];
    int anio = 0;
    bool completo =
        pedirTexto("Nueva marca: ", marca, 50) &&
        pedirTexto("Nuevo modelo: ", modelo, 50) &&
        pedirEnteroEnRango("Nuevo ano (1950-2027): ", anio, Vehiculo::ANIO_MINIMO, Vehiculo::ANIO_MAXIMO) &&
        pedirTexto("Nuevo nombre del propietario: ", propietario, 100) &&
        pedirTextoValido("Nueva cedula del propietario: ", cedula, 20, Validaciones::esCedulaValida,
                         "La cedula debe tener solo digitos (prefijo V-, E- o J- opcional).") &&
        pedirTexto("Nuevo telefono del propietario: ", telefono, 20);
    if (!completo || !pedirSN("Guardar los cambios? (S/N): ")) {
        cout << "Actualizacion cancelada. No se modifico nada.\n";
        return;
    }
    r = OperacionesVehiculos::actualizar(id, marca, modelo, anio, propietario, cedula, telefono, info);
    if (r == OK) cout << "Vehiculo " << actual.getPlaca() << " actualizado.\n";
    else mostrarError(r, info);
}

void Interfaz::menuEliminarVehiculo() {
    int id = 0;
    cout << "\n--- ELIMINAR VEHICULO ---\n";
    if (!pedirEnteroEnRango("ID del vehiculo: ", id, 1, SIN_LIMITE)) return;

    InfoError info;
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorID(id, v, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    mostrarVehiculo(v);
    if (!pedirSN("Eliminar este vehiculo? (S/N): ")) {
        cout << "Eliminacion cancelada.\n";
        return;
    }
    r = OperacionesVehiculos::eliminar(id, info);
    if (r == OK) cout << "Vehiculo " << v.getPlaca() << " eliminado (borrado logico).\n";
    else mostrarError(r, info);
}

void Interfaz::menuListarVehiculos() {
    Vehiculo lista[MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    InfoError info;
    Resultado r = OperacionesVehiculos::listar(lista, cantidad, hayMas, info);
    if (r != OK) mostrarError(r, info);
    else if (cantidad == 0) cout << "No hay vehiculos registrados.\n";
    else mostrarListaVehiculos(lista, cantidad, hayMas);
}

void Interfaz::menuVehiculos() {
    const char* opciones[6] = {"  1. Registrar vehiculo", "  2. Buscar vehiculo", "  3. Actualizar vehiculo",
                               "  4. Eliminar vehiculo", "  5. Listar vehiculos", "  0. Volver al menu principal"};
    int op = -1;
    while (op != 0) {
        mostrarMenu("GESTION DE VEHICULOS", "", opciones, 6);
        op = pedirOpcion();
        switch (op) {
            case 1: menuRegistrarVehiculo(); break;
            case 2: menuBuscarVehiculo(); break;
            case 3: menuActualizarVehiculo(); break;
            case 4: menuEliminarVehiculo(); break;
            case 5: menuListarVehiculos(); break;
            case 0: break;
            default: cout << "ERROR: Opcion invalida.\n";
        }
    }
}
