#include "interfaz/Interfaz.hpp"

#include <iostream>
#include "mecanicos/OperacionesMecanicos.hpp"
#include "repuestos/OperacionesRepuestos.hpp"
#include "utilidades/Formatos.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"

using namespace std;

// ---------------------------------------------------------------------
// MENU DE ORDENES DE SERVICIO
// ---------------------------------------------------------------------

void Interfaz::menuAbrirOrden() {
    int idVeh = 0, idMec = 0, km = 0;
    char falla[200];
    InfoError info;
    cout << "\n--- ABRIR ORDEN (escriba CANCELAR para cancelar) ---\n";
    if (!pedirEnteroEnRango("ID del vehiculo: ", idVeh, 1, SIN_LIMITE)) {
        cout << "Apertura cancelada.\n";
        return;
    }
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorID(idVeh, v, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    cout << "Vehiculo: " << v.getPlaca() << " - " << v.getMarca() << " " << v.getModelo() << " ("
         << v.getKilometraje() << " km), propietario " << v.getNombrePropietario() << "\n";

    if (!pedirEnteroEnRango("ID del mecanico: ", idMec, 1, SIN_LIMITE)) {
        cout << "Apertura cancelada.\n";
        return;
    }
    Mecanico m;
    r = OperacionesMecanicos::obtenerPorID(idMec, m, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    cout << "Mecanico: " << m.getNombre() << " (" << m.getEspecialidad() << ")"
         << (m.estaEliminado() ? " - DADO DE BAJA" : "") << "\n";

    if (!pedirEnteroEnRango("Kilometraje de ingreso: ", km, 0, SIN_LIMITE) ||
        !pedirTexto("Descripcion de la falla: ", falla, 200)) {
        cout << "Apertura cancelada.\n";
        return;
    }
    if (!pedirSN("Abrir la orden? (S/N): ")) {
        cout << "Apertura cancelada. No se creo ninguna orden.\n";
        return;
    }
    OrdenServicio nueva;
    r = OperacionesOrdenes::abrir(idVeh, idMec, falla, km, nueva, info);
    if (r == OK) cout << "Orden #" << nueva.getId() << " abierta para el vehiculo " << v.getPlaca()
                      << " con el mecanico " << m.getNombre() << ".\n";
    else mostrarError(r, info);
}

void Interfaz::menuAgregarRepuestoAOrden() {
    int idOrden = 0, idRep = 0, cantidad = 0;
    InfoError info;
    cout << "\n--- AGREGAR REPUESTO A UNA ORDEN ---\n";
    if (!pedirEnteroEnRango("ID de la orden: ", idOrden, 1, SIN_LIMITE)) return;
    if (!pedirEnteroEnRango("ID del repuesto: ", idRep, 1, SIN_LIMITE)) return;
    Repuesto rep;
    Resultado r = OperacionesRepuestos::obtenerPorID(idRep, rep, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    cout << "Repuesto: " << rep.getCodigo() << " - " << rep.getNombre() << " (stock " << rep.getStock()
         << ", precio " << rep.getPrecio() << ")\n";
    if (!pedirEnteroEnRango("Cantidad: ", cantidad, 1, SIN_LIMITE)) return;
    r = OperacionesOrdenes::agregarRepuesto(idOrden, idRep, cantidad, info);
    if (r == OK) cout << "Se agregaron " << cantidad << " unidad(es) de '" << rep.getNombre()
                      << "' a la orden #" << idOrden << ".\n";
    else mostrarError(r, info);
}

void Interfaz::menuQuitarRepuestoDeOrden() {
    int idOrden = 0, idRep = 0;
    InfoError info;
    cout << "\n--- QUITAR REPUESTO DE UNA ORDEN ---\n";
    if (!pedirYMostrarOrden("ID de la orden: ", idOrden)) return;
    if (!pedirEnteroEnRango("ID del repuesto a quitar: ", idRep, 1, SIN_LIMITE)) return;
    Repuesto rep;
    Resultado r = OperacionesRepuestos::obtenerPorID(idRep, rep, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    r = OperacionesOrdenes::quitarRepuesto(idOrden, idRep, info);
    if (r == OK) cout << "Se quito '" << rep.getNombre() << "' de la orden #" << idOrden
                      << "; sus unidades volvieron al inventario.\n";
    else mostrarError(r, info);
}

void Interfaz::menuCerrarOrden() {
    int idOrden = 0;
    float manoObra = 0;
    InfoError info;
    cout << "\n--- CERRAR ORDEN (escriba CANCELAR para cancelar) ---\n";
    if (!pedirYMostrarOrden("ID de la orden: ", idOrden)) return;
    if (!pedirDecimal("Monto de mano de obra: ", manoObra, 0, false)) {
        cout << "Cierre cancelado.\n";
        return;
    }
    if (!pedirSN("Cerrar la orden? (S/N): ")) {
        cout << "Cierre cancelado. La orden sigue como estaba.\n";
        return;
    }
    Resultado r = OperacionesOrdenes::cerrar(idOrden, manoObra, info);
    if (r == OK) cout << "Orden #" << idOrden << " cerrada.\n";
    else mostrarError(r, info);
}

void Interfaz::menuAnularOrden() {
    int idOrden = 0;
    InfoError info;
    cout << "\n--- ANULAR ORDEN ---\n";
    if (!pedirYMostrarOrden("ID de la orden: ", idOrden)) return;
    if (!pedirSN("Anular la orden y devolver sus repuestos al inventario? (S/N): ")) {
        cout << "Anulacion cancelada.\n";
        return;
    }
    Resultado r = OperacionesOrdenes::anular(idOrden, info);
    if (r == OK) cout << "Orden #" << idOrden << " anulada. Los repuestos volvieron al inventario.\n";
    else mostrarError(r, info);
}

void Interfaz::menuVerDetalleOrden() {
    int idOrden = 0;
    cout << "\n--- DETALLE DE ORDEN ---\n";
    pedirYMostrarOrden("ID de la orden: ", idOrden);
}

void Interfaz::menuListarOrdenes() {
    cout << "\nListar: 1. Todas   2. Por estado   3. Historial de un vehiculo\n";
    int tipo = 0;
    if (!pedirEnteroEnRango("Opcion: ", tipo, 1, 3)) return;

    char estado[12] = "";
    int idVehiculo = 0;
    if (tipo == 2) {
        int e = 0;
        cout << "Estados: 1=ABIERTA  2=CERRADA  3=ANULADA\n";
        if (!pedirEnteroEnRango("Estado (1-3): ", e, 1, 3)) return;
        const char* nombres[3] = {OrdenServicio::ESTADO_ABIERTA, OrdenServicio::ESTADO_CERRADA,
                                  OrdenServicio::ESTADO_ANULADA};
        Formatos::copiarTexto(estado, 12, nombres[e - 1]);
    } else if (tipo == 3) {
        if (!pedirEnteroEnRango("ID del vehiculo: ", idVehiculo, 1, SIN_LIMITE)) return;
        InfoError info;
        Vehiculo v;
        Resultado r = OperacionesVehiculos::obtenerPorID(idVehiculo, v, info);
        if (r != OK && r != ERR_VEHICULO_ELIMINADO) {
            mostrarError(r, info);
            return;
        }
        cout << "Historial del vehiculo " << v.getPlaca() << " - " << v.getMarca() << " " << v.getModelo() << "\n";
    }

    OrdenVista lista[MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    InfoError info;
    Resultado r = OperacionesOrdenes::listar(estado, idVehiculo, lista, cantidad, hayMas, info);
    if (r != OK) mostrarError(r, info);
    else if (cantidad == 0) cout << "No hay ordenes que coincidan.\n";
    else mostrarListaOrdenes(lista, cantidad, hayMas);
}

void Interfaz::menuOrdenes() {
    const char* opciones[8] = {"  1. Abrir orden", "  2. Agregar repuesto a orden", "  3. Quitar repuesto de orden",
                               "  4. Cerrar orden", "  5. Anular orden", "  6. Ver detalle de orden",
                               "  7. Listar ordenes", "  0. Volver al menu principal"};
    int op = -1;
    while (op != 0) {
        mostrarMenu("ORDENES DE SERVICIO", "", opciones, 8);
        op = pedirOpcion();
        switch (op) {
            case 1: menuAbrirOrden(); break;
            case 2: menuAgregarRepuestoAOrden(); break;
            case 3: menuQuitarRepuestoDeOrden(); break;
            case 4: menuCerrarOrden(); break;
            case 5: menuAnularOrden(); break;
            case 6: menuVerDetalleOrden(); break;
            case 7: menuListarOrdenes(); break;
            case 0: break;
            default: cout << "ERROR: Opcion invalida.\n";
        }
    }
}
