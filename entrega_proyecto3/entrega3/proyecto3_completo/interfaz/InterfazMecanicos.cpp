#include "interfaz/Interfaz.hpp"

#include <iostream>
#include "utilidades/Validaciones.hpp"

using namespace std;

// ---------------------------------------------------------------------
// MENU DE MECANICOS
// ---------------------------------------------------------------------

void Interfaz::menuRegistrarMecanico() {
    char nombre[100], cedula[20], fecha[11];
    cout << "\n--- REGISTRAR MECANICO (escriba CANCELAR para cancelar) ---\n";
    if (!pedirTexto("Nombre completo: ", nombre, 100) ||
        !pedirTextoValido("Cedula (ej: V-12345678): ", cedula, 20, Validaciones::esCedulaValida,
                          "La cedula debe tener solo digitos (prefijo V-, E- o J- opcional).")) {
        cout << "Registro cancelado. No se creo ningun mecanico.\n";
        return;
    }
    cout << "Especialidades: ";
    for (int i = 0; i < Mecanico::CANTIDAD_ESPECIALIDADES; i++) cout << (i + 1) << "=" << Mecanico::ESPECIALIDADES[i] << "  ";
    cout << "\n";
    int esp = 0;
    if (!pedirEnteroEnRango("Especialidad (1-5): ", esp, 1, Mecanico::CANTIDAD_ESPECIALIDADES) ||
        !pedirTextoValido("Fecha de ingreso (AAAA-MM-DD): ", fecha, 11, Validaciones::esFechaValida,
                          "La fecha debe tener formato AAAA-MM-DD y ser una fecha real.")) {
        cout << "Registro cancelado. No se creo ningun mecanico.\n";
        return;
    }

    if (!pedirSN("Guardar este mecanico? (S/N): ")) {
        cout << "Registro cancelado. No se creo ningun mecanico.\n";
        return;
    }
    Mecanico creado;
    InfoError info;
    Resultado r = OperacionesMecanicos::registrar(nombre, cedula, Mecanico::ESPECIALIDADES[esp - 1], fecha, creado, info);
    if (r == OK) cout << "Mecanico registrado: " << creado.getNombre() << " (" << creado.getEspecialidad()
                      << "), ID " << creado.getId() << ".\n";
    else mostrarError(r, info);
}

void Interfaz::menuBuscarMecanico() {
    int id = 0;
    cout << "\n--- BUSCAR MECANICO ---\n";
    if (!pedirEnteroEnRango("ID del mecanico: ", id, 1, SIN_LIMITE)) return;
    InfoError info;
    Mecanico m;
    Resultado r = OperacionesMecanicos::obtenerPorID(id, m, info);
    if (r == OK) {
        cout << "\nMecanico encontrado:\n";
        mostrarMecanico(m);
    } else {
        mostrarError(r, info);
    }
}

void Interfaz::menuListarMecanicos() {
    MecanicoVista lista[MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    InfoError info;
    Resultado r = OperacionesMecanicos::listar(lista, cantidad, hayMas, info);
    if (r != OK) mostrarError(r, info);
    else if (cantidad == 0) cout << "No hay mecanicos registrados.\n";
    else mostrarListaMecanicos(lista, cantidad, hayMas);
}

void Interfaz::menuDarDeBajaMecanico() {
    int id = 0;
    cout << "\n--- DAR DE BAJA MECANICO ---\n";
    if (!pedirEnteroEnRango("ID del mecanico: ", id, 1, SIN_LIMITE)) return;
    InfoError info;
    Mecanico m;
    Resultado r = OperacionesMecanicos::obtenerPorID(id, m, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    mostrarMecanico(m);
    if (!pedirSN("Dar de baja a este mecanico? (S/N): ")) {
        cout << "Baja cancelada.\n";
        return;
    }
    r = OperacionesMecanicos::darDeBaja(id, info);
    if (r == OK) cout << "Mecanico " << m.getNombre() << " dado de baja (sus ordenes anteriores conservan su nombre).\n";
    else mostrarError(r, info);
}

void Interfaz::menuMecanicos() {
    const char* opciones[5] = {"  1. Registrar mecanico", "  2. Buscar mecanico por ID", "  3. Listar mecanicos",
                               "  4. Dar de baja mecanico", "  0. Volver al menu principal"};
    int op = -1;
    while (op != 0) {
        mostrarMenu("GESTION DE MECANICOS", "", opciones, 5);
        op = pedirOpcion();
        switch (op) {
            case 1: menuRegistrarMecanico(); break;
            case 2: menuBuscarMecanico(); break;
            case 3: menuListarMecanicos(); break;
            case 4: menuDarDeBajaMecanico(); break;
            case 0: break;
            default: cout << "ERROR: Opcion invalida.\n";
        }
    }
}
