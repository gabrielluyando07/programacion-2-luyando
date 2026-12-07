#include "interfaz/Interfaz.hpp"

#include <cstdio>
#include <iostream>

using namespace std;

// ---------------------------------------------------------------------
// Pantallas para mostrar datos
// ---------------------------------------------------------------------

void Interfaz::mostrarVehiculo(const Vehiculo &v) {
    cout << "  Vehiculo    : " << v.getPlaca() << " - " << v.getMarca() << " " << v.getModelo() << " "
         << v.getAnio() << "\n";
    cout << "  Kilometraje : " << v.getKilometraje() << " km\n";
    cout << "  Propietario : " << v.getNombrePropietario() << " (" << v.getCedulaPropietario() << ")\n";
    cout << "  Telefono    : " << v.getTelefonoPropietario() << "\n";
}

void Interfaz::mostrarListaVehiculos(const Vehiculo vehiculos[], int cantidad, bool hayMas) {
    int anchos[6] = {4, 9, 24, 5, 8, 24};
    const char* titulos[6] = {"ID", "Placa", "Vehiculo", "Ano", "Km", "Propietario"};
    bool der[6] = {true, false, false, true, true, false};
    cout << "\n";
    tablaEncabezado(anchos, titulos, 6);
    for (int i = 0; i < cantidad; i++) {
        const Vehiculo &v = vehiculos[i];
        char c0[20], c2[120], c3[20], c4[20];
        snprintf(c0, sizeof(c0), "%d", v.getId());
        snprintf(c2, sizeof(c2), "%s %s", v.getMarca(), v.getModelo());
        snprintf(c3, sizeof(c3), "%d", v.getAnio());
        snprintf(c4, sizeof(c4), "%d", v.getKilometraje());
        const char* fila[6] = {c0, v.getPlaca(), c2, c3, c4, v.getNombrePropietario()};
        tablaFila(anchos, fila, der, 6);
    }
    tablaBorde(anchos, 6);
    cout << "Total de vehiculos: " << cantidad << "\n";
    if (hayMas) cout << "AVISO: Hay mas resultados. Solo se muestran los primeros " << MAX_RESULTADOS << ".\n";
}

void Interfaz::mostrarMecanico(const Mecanico &m) {
    cout << "  Mecanico      : " << m.getNombre() << (m.estaEliminado() ? "  [DADO DE BAJA]" : "") << "\n";
    cout << "  Cedula        : " << m.getCedula() << "\n";
    cout << "  Especialidad  : " << m.getEspecialidad() << "\n";
    cout << "  Fecha ingreso : " << m.getFechaIngreso() << "\n";
}

void Interfaz::mostrarListaMecanicos(const MecanicoVista mecanicos[], int cantidad, bool hayMas) {
    int anchos[7] = {4, 24, 12, 13, 10, 8, 8};
    const char* titulos[7] = {"ID", "Nombre", "Cedula", "Especialidad", "Ingreso", "Abiertas", "Estado"};
    bool der[7] = {true, false, false, false, false, true, false};
    cout << "\n";
    tablaEncabezado(anchos, titulos, 7);
    for (int i = 0; i < cantidad; i++) {
        const Mecanico &m = mecanicos[i].mecanico;
        char c0[20], c5[20];
        snprintf(c0, sizeof(c0), "%d", m.getId());
        snprintf(c5, sizeof(c5), "%d", mecanicos[i].ordenesAbiertas);
        const char* fila[7] = {c0, m.getNombre(), m.getCedula(), m.getEspecialidad(), m.getFechaIngreso(), c5,
                               m.estaEliminado() ? "BAJA" : "Activo"};
        tablaFila(anchos, fila, der, 7);
    }
    tablaBorde(anchos, 7);
    cout << "Total de mecanicos: " << cantidad << "\n";
    if (hayMas) cout << "AVISO: Hay mas resultados. Solo se muestran los primeros " << MAX_RESULTADOS << ".\n";
}

void Interfaz::mostrarRepuesto(const Repuesto &r) {
    cout << "  Repuesto    : " << r.getCodigo() << " - " << r.getNombre() << " (" << r.getMarca() << ")\n";
    cout << "  Precio      : " << r.getPrecio() << "\n";
    cout << "  Stock       : " << r.getStock() << " (minimo " << r.getStockMinimo() << ")"
         << (r.estaBajoStock() ? "  *** BAJO STOCK ***" : "") << "\n";
}

void Interfaz::mostrarListaRepuestos(const Repuesto repuestos[], int cantidad, bool hayMas) {
    int anchos[8] = {4, 10, 26, 14, 9, 6, 5, 10};
    const char* titulos[8] = {"ID", "Codigo", "Nombre", "Marca", "Precio", "Stock", "Min", "Alerta"};
    bool der[8] = {true, false, false, false, true, true, true, false};
    cout << "\n";
    tablaEncabezado(anchos, titulos, 8);
    for (int i = 0; i < cantidad; i++) {
        const Repuesto &r = repuestos[i];
        char c0[20], c4[20], c5[20], c6[20];
        snprintf(c0, sizeof(c0), "%d", r.getId());
        snprintf(c4, sizeof(c4), "%.2f", r.getPrecio());
        snprintf(c5, sizeof(c5), "%d", r.getStock());
        snprintf(c6, sizeof(c6), "%d", r.getStockMinimo());
        const char* fila[8] = {c0, r.getCodigo(), r.getNombre(), r.getMarca(), c4, c5, c6,
                               r.estaBajoStock() ? "BAJO STOCK" : ""};
        tablaFila(anchos, fila, der, 8);
    }
    tablaBorde(anchos, 8);
    cout << "Total de repuestos: " << cantidad << "\n";
    if (hayMas) cout << "AVISO: Hay mas resultados. Solo se muestran los primeros " << MAX_RESULTADOS << ".\n";
}

void Interfaz::mostrarListaOrdenes(const OrdenVista ordenes[], int cantidad, bool hayMas) {
    int anchos[6] = {6, 8, 10, 26, 24, 10};
    const char* titulos[6] = {"Orden", "Estado", "Apertura", "Vehiculo", "Mecanico", "Total"};
    bool der[6] = {true, false, false, false, false, true};
    cout << "\n";
    tablaEncabezado(anchos, titulos, 6);
    for (int i = 0; i < cantidad; i++) {
        const OrdenVista &v = ordenes[i];
        char c0[20], c3[160], c4[160], c5[30];
        snprintf(c0, sizeof(c0), "#%d", v.orden.getId());
        snprintf(c3, sizeof(c3), "%s - %s %s", v.placa, v.marca, v.modelo);
        snprintf(c4, sizeof(c4), "%s%s", v.nombreMecanico, v.mecanicoDeBaja ? " (BAJA)" : "");
        snprintf(c5, sizeof(c5), "%.2f", v.total);
        const char* fila[6] = {c0, v.orden.getEstado(), v.orden.getFechaApertura(), c3, c4, c5};
        tablaFila(anchos, fila, der, 6);
    }
    tablaBorde(anchos, 6);
    cout << "Total de ordenes: " << cantidad << "\n";
    if (hayMas) cout << "AVISO: Hay mas resultados. Solo se muestran los primeros " << MAX_RESULTADOS << ".\n";
}

void Interfaz::mostrarDetalleOrden(const OrdenVista &v, const LineaVista lineas[]) {
    const OrdenServicio &o = v.orden;
    char buf[400];

    cout << "\n";
    cajaBorde(ANCHO_DETALLE);
    snprintf(buf, sizeof(buf), "ORDEN DE SERVICIO #%d", o.getId());
    cajaCentrada(ANCHO_DETALLE, buf);
    cajaBorde(ANCHO_DETALLE);
    snprintf(buf, sizeof(buf), "Estado    : %s", o.getEstado());
    cajaLinea(ANCHO_DETALLE, buf);
    snprintf(buf, sizeof(buf), "Apertura  : %s", o.getFechaApertura());
    cajaLinea(ANCHO_DETALLE, buf);
    if (o.getFechaCierre()[0] != '\0') {
        snprintf(buf, sizeof(buf), "Cierre    : %s", o.getFechaCierre());
        cajaLinea(ANCHO_DETALLE, buf);
    }
    snprintf(buf, sizeof(buf), "Vehiculo  : %s - %s %s %d (%d km)", v.placa, v.marca, v.modelo, v.anio,
             o.getKilometrajeIngreso());
    cajaLinea(ANCHO_DETALLE, buf);
    snprintf(buf, sizeof(buf), "Dueno     : %s", v.nombrePropietario);
    cajaLinea(ANCHO_DETALLE, buf);
    snprintf(buf, sizeof(buf), "Mecanico  : %s (%s)%s", v.nombreMecanico, v.especialidad,
             v.mecanicoDeBaja ? " - DADO DE BAJA" : "");
    cajaLinea(ANCHO_DETALLE, buf);
    snprintf(buf, sizeof(buf), "Falla     : %s", o.getDescripcionFalla());
    cajaLinea(ANCHO_DETALLE, buf);
    cajaBorde(ANCHO_DETALLE);

    int anchos[5] = {9, 28, 4, 9, 10};
    const char* titulos[5] = {"Codigo", "Repuesto", "Cant", "P.Unit", "Total"};
    bool der[5] = {false, false, true, true, true};
    tablaEncabezado(anchos, titulos, 5);
    if (o.getNumLineas() == 0) {
        const char* vacia[5] = {"", "(sin repuestos)", "", "", ""};
        tablaFila(anchos, vacia, der, 5);
    }
    for (int i = 0; i < o.getNumLineas() && i < OrdenServicio::MAX_LINEAS; i++) {
        char c2[20], c3[20], c4[20];
        snprintf(c2, sizeof(c2), "%d", lineas[i].cantidad);
        snprintf(c3, sizeof(c3), "%.2f", lineas[i].precioUnitario);
        snprintf(c4, sizeof(c4), "%.2f", lineas[i].subtotal);
        const char* fila[5] = {lineas[i].codigo, lineas[i].nombre, c2, c3, c4};
        tablaFila(anchos, fila, der, 5);
    }
    tablaBorde(anchos, 5);

    cajaBorde(ANCHO_DETALLE);
    snprintf(buf, sizeof(buf), "%48s %12.2f", "Repuestos:", v.totalRepuestos);
    cajaLinea(ANCHO_DETALLE, buf);
    snprintf(buf, sizeof(buf), "%48s %12.2f", "Mano de obra:", o.getManoObra());
    cajaLinea(ANCHO_DETALLE, buf);
    snprintf(buf, sizeof(buf), "%48s %12.2f", "TOTAL:", v.total);
    cajaLinea(ANCHO_DETALLE, buf);
    cajaBorde(ANCHO_DETALLE);
}

bool Interfaz::pedirYMostrarOrden(const char* mensaje, int &idOrden) {
    if (!pedirEnteroEnRango(mensaje, idOrden, 1, SIN_LIMITE)) return false;
    OrdenVista vista;
    LineaVista lineas[OrdenServicio::MAX_LINEAS];
    InfoError info;
    Resultado r = OperacionesOrdenes::obtenerDetalle(idOrden, vista, lineas, info);
    if (r != OK) {
        mostrarError(r, info);
        return false;
    }
    mostrarDetalleOrden(vista, lineas);
    return true;
}
