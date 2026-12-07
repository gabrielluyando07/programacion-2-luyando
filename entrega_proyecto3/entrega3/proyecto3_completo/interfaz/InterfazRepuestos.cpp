#include "interfaz/Interfaz.hpp"

#include <iostream>
#include "repuestos/OperacionesRepuestos.hpp"

using namespace std;

// ---------------------------------------------------------------------
// MENU DE REPUESTOS
// ---------------------------------------------------------------------

void Interfaz::menuRegistrarRepuesto() {
    char codigo[20], nombre[100], marca[50];
    float precio = 0;
    int stock = 0, stockMinimo = 0;
    cout << "\n--- REGISTRAR REPUESTO (escriba CANCELAR para cancelar) ---\n";
    bool completo =
        pedirTexto("Codigo: ", codigo, 20) &&
        pedirTexto("Nombre: ", nombre, 100) &&
        pedirTexto("Marca: ", marca, 50) &&
        pedirDecimal("Precio unitario: ", precio, 0, true) &&
        pedirEnteroEnRango("Stock inicial: ", stock, 0, SIN_LIMITE) &&
        pedirEnteroEnRango("Stock minimo: ", stockMinimo, 0, SIN_LIMITE);
    if (!completo || !pedirSN("Guardar este repuesto? (S/N): ")) {
        cout << "Registro cancelado. No se creo ningun repuesto.\n";
        return;
    }
    Repuesto creado;
    InfoError info;
    Resultado r = OperacionesRepuestos::registrar(codigo, nombre, marca, precio, stock, stockMinimo, creado, info);
    if (r == OK) cout << "Repuesto registrado: " << creado.getCodigo() << " - " << creado.getNombre()
                      << " (ID " << creado.getId() << ").\n";
    else mostrarError(r, info);
}

void Interfaz::menuBuscarRepuesto() {
    cout << "\nBuscar por: 1. ID   2. Codigo exacto   3. Nombre (parcial)\n";
    int tipo = 0;
    if (!pedirEnteroEnRango("Opcion: ", tipo, 1, 3)) return;

    InfoError info;
    Repuesto rep;
    Resultado r;
    if (tipo == 1) {
        int id = 0;
        if (!pedirEnteroEnRango("ID del repuesto: ", id, 1, SIN_LIMITE)) return;
        r = OperacionesRepuestos::obtenerPorID(id, rep, info);
        if (r == OK) mostrarRepuesto(rep);
        else mostrarError(r, info);
    } else if (tipo == 2) {
        char codigo[20];
        if (!pedirTexto("Codigo: ", codigo, 20)) return;
        r = OperacionesRepuestos::obtenerPorCodigo(codigo, rep, info);
        if (r == OK) mostrarRepuesto(rep);
        else mostrarError(r, info);
    } else {
        char texto[100];
        if (!pedirTexto("Nombre (parcial): ", texto, 100)) return;
        Repuesto encontrados[MAX_RESULTADOS];
        int cantidad = 0;
        bool hayMas = false;
        r = OperacionesRepuestos::buscarPorNombre(texto, encontrados, cantidad, hayMas, info);
        if (r != OK) mostrarError(r, info);
        else if (cantidad == 0) cout << "No se encontraron repuestos cuyo nombre contenga '" << texto << "'.\n";
        else mostrarListaRepuestos(encontrados, cantidad, hayMas);
    }
}

void Interfaz::menuEntradaMercancia() {
    int id = 0, cantidad = 0;
    cout << "\n--- REGISTRAR ENTRADA DE MERCANCIA ---\n";
    if (!pedirEnteroEnRango("ID del repuesto: ", id, 1, SIN_LIMITE)) return;
    InfoError info;
    Repuesto rep;
    Resultado r = OperacionesRepuestos::obtenerPorID(id, rep, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    cout << "Repuesto: " << rep.getCodigo() << " - " << rep.getNombre() << " (stock actual: " << rep.getStock() << ")\n";
    if (!pedirEnteroEnRango("Cantidad que ingresa: ", cantidad, 1, SIN_LIMITE)) return;
    r = OperacionesRepuestos::registrarEntrada(id, cantidad, rep, info);
    if (r == OK) cout << "Entrada registrada: " << rep.getNombre() << " ahora tiene " << rep.getStock() << " unidades.\n";
    else mostrarError(r, info);
}

void Interfaz::menuListarRepuestos() {
    Repuesto lista[MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    InfoError info;
    Resultado r = OperacionesRepuestos::listar(lista, cantidad, hayMas, info);
    if (r != OK) mostrarError(r, info);
    else if (cantidad == 0) cout << "No hay repuestos registrados.\n";
    else mostrarListaRepuestos(lista, cantidad, hayMas);
}

void Interfaz::menuCambiarPrecio() {
    int id = 0;
    float precio = 0;
    cout << "\n--- CAMBIAR PRECIO ---\n";
    if (!pedirEnteroEnRango("ID del repuesto: ", id, 1, SIN_LIMITE)) return;
    InfoError info;
    Repuesto rep;
    Resultado r = OperacionesRepuestos::obtenerPorID(id, rep, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    cout << "Repuesto: " << rep.getCodigo() << " - " << rep.getNombre() << " (precio actual: " << rep.getPrecio() << ")\n";
    if (!pedirDecimal("Nuevo precio: ", precio, 0, true)) return;
    r = OperacionesRepuestos::cambiarPrecio(id, precio, rep, info);
    if (r == OK) cout << "Precio de '" << rep.getNombre() << "' actualizado a " << rep.getPrecio()
                      << ". Las ordenes ya registradas conservan su precio historico.\n";
    else mostrarError(r, info);
}

void Interfaz::menuEliminarRepuesto() {
    int id = 0;
    cout << "\n--- ELIMINAR REPUESTO ---\n";
    if (!pedirEnteroEnRango("ID del repuesto: ", id, 1, SIN_LIMITE)) return;
    InfoError info;
    Repuesto rep;
    Resultado r = OperacionesRepuestos::obtenerPorID(id, rep, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    mostrarRepuesto(rep);
    if (!pedirSN("Eliminar este repuesto? (S/N): ")) {
        cout << "Eliminacion cancelada.\n";
        return;
    }
    r = OperacionesRepuestos::eliminar(id, info);
    if (r == OK) cout << "Repuesto " << rep.getNombre() << " eliminado (borrado logico).\n";
    else mostrarError(r, info);
}

void Interfaz::menuRepuestos() {
    const char* opciones[7] = {"  1. Registrar repuesto", "  2. Buscar repuesto", "  3. Registrar entrada de mercancia",
                               "  4. Listar repuestos", "  5. Cambiar precio", "  6. Eliminar repuesto",
                               "  0. Volver al menu principal"};
    int op = -1;
    while (op != 0) {
        mostrarMenu("INVENTARIO DE REPUESTOS", "", opciones, 7);
        op = pedirOpcion();
        switch (op) {
            case 1: menuRegistrarRepuesto(); break;
            case 2: menuBuscarRepuesto(); break;
            case 3: menuEntradaMercancia(); break;
            case 4: menuListarRepuestos(); break;
            case 5: menuCambiarPrecio(); break;
            case 6: menuEliminarRepuesto(); break;
            case 0: break;
            default: cout << "ERROR: Opcion invalida.\n";
        }
    }
}
