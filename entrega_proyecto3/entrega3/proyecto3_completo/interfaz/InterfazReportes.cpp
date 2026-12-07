#include "interfaz/Interfaz.hpp"

#include <cstdio>
#include <iostream>
#include "mantenimiento/Mantenimiento.hpp"
#include "reportes/Reportes.hpp"

using namespace std;

// ---------------------------------------------------------------------
// MENU DE REPORTES
// ---------------------------------------------------------------------

void Interfaz::menuReporteHistorialVehiculo() {
    char placa[10];
    cout << "\n--- REPORTE 1: HISTORIAL DE VEHICULO ---\n";
    if (!pedirTexto("Placa: ", placa, 10)) return;

    Vehiculo v;
    OrdenVista ordenes[MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    float totalFacturado = 0;
    InfoError info;
    Resultado r = Reportes::historialVehiculo(placa, v, ordenes, cantidad, hayMas, totalFacturado, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    cout << "\nHISTORIAL DEL VEHICULO\n";
    mostrarVehiculo(v);
    if (cantidad == 0) {
        cout << "El vehiculo no tiene ordenes.\n";
    } else {
        int anchos[5] = {6, 10, 24, 8, 10};
        const char* titulos[5] = {"Orden", "Fecha", "Mecanico", "Estado", "Total"};
        bool der[5] = {true, false, false, false, true};
        cout << "\n";
        tablaEncabezado(anchos, titulos, 5);
        for (int i = 0; i < cantidad; i++) {
            char c0[20], c2[160], c4[30];
            snprintf(c0, sizeof(c0), "#%d", ordenes[i].orden.getId());
            snprintf(c2, sizeof(c2), "%s%s", ordenes[i].nombreMecanico, ordenes[i].mecanicoDeBaja ? " (BAJA)" : "");
            snprintf(c4, sizeof(c4), "%.2f", ordenes[i].total);
            const char* fila[5] = {c0, ordenes[i].orden.getFechaApertura(), c2, ordenes[i].orden.getEstado(), c4};
            tablaFila(anchos, fila, der, 5);
        }
        tablaBorde(anchos, 5);
        if (hayMas) cout << "AVISO: Hay mas ordenes. Solo se muestran las primeras " << MAX_RESULTADOS << ".\n";
    }
    cout << "Total facturado en ordenes CERRADAS: " << totalFacturado << "\n";
}

void Interfaz::menuReporteRepuestosMasUsados() {
    cout << "\n--- REPORTE 2: REPUESTOS MAS UTILIZADOS (ordenes CERRADAS) ---\n";
    RepuestoUso top[TOP_REPUESTOS];
    int cantidad = 0;
    InfoError info;
    Resultado r = Reportes::repuestosMasUsados(top, cantidad, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    if (cantidad == 0) {
        cout << "Todavia no hay repuestos consumidos en ordenes cerradas.\n";
        return;
    }
    int anchos[4] = {3, 10, 30, 9};
    const char* titulos[4] = {"#", "Codigo", "Repuesto", "Unidades"};
    bool der[4] = {true, false, false, true};
    cout << "\n";
    tablaEncabezado(anchos, titulos, 4);
    for (int i = 0; i < cantidad; i++) {
        char c0[20], c3[20];
        snprintf(c0, sizeof(c0), "%d", i + 1);
        snprintf(c3, sizeof(c3), "%d", top[i].unidades);
        const char* fila[4] = {c0, top[i].codigo, top[i].nombre, c3};
        tablaFila(anchos, fila, der, 4);
    }
    tablaBorde(anchos, 4);
}

void Interfaz::menuReporteFacturacionMecanicos() {
    cout << "\n--- REPORTE 3: FACTURACION POR MECANICO (ordenes CERRADAS) ---\n";
    FacturacionMecanico filas[MAX_RESULTADOS];
    int cantidad = 0;
    bool hayMas = false;
    InfoError info;
    Resultado r = Reportes::facturacionMecanicos(filas, cantidad, hayMas, info);
    if (r != OK) {
        mostrarError(r, info);
        return;
    }
    int anchos[4] = {28, 7, 10, 10};
    const char* titulos[4] = {"Mecanico", "Ordenes", "M. obra", "Repuestos"};
    bool der[4] = {false, true, true, true};
    cout << "\n";
    tablaEncabezado(anchos, titulos, 4);
    for (int i = 0; i < cantidad; i++) {
        char c0[160], c1[20], c2[30], c3[30];
        snprintf(c0, sizeof(c0), "%s%s", filas[i].nombre, filas[i].dadoDeBaja ? " (BAJA)" : "");
        snprintf(c1, sizeof(c1), "%d", filas[i].ordenesCerradas);
        snprintf(c2, sizeof(c2), "%.2f", filas[i].manoObra);
        snprintf(c3, sizeof(c3), "%.2f", filas[i].repuestos);
        const char* fila[4] = {c0, c1, c2, c3};
        tablaFila(anchos, fila, der, 4);
    }
    tablaBorde(anchos, 4);
    if (hayMas) cout << "AVISO: Hay mas mecanicos. Solo se muestran los primeros " << MAX_RESULTADOS << ".\n";
}

void Interfaz::menuReportes() {
    const char* opciones[4] = {"  1. Historial de vehiculo", "  2. Repuestos mas utilizados",
                               "  3. Facturacion por mecanico", "  0. Volver al menu principal"};
    int op = -1;
    while (op != 0) {
        mostrarMenu("REPORTES", "", opciones, 4);
        op = pedirOpcion();
        switch (op) {
            case 1: menuReporteHistorialVehiculo(); break;
            case 2: menuReporteRepuestosMasUsados(); break;
            case 3: menuReporteFacturacionMecanicos(); break;
            case 0: break;
            default: cout << "ERROR: Opcion invalida.\n";
        }
    }
}

// ---------------------------------------------------------------------
// MENU DE MANTENIMIENTO
// ---------------------------------------------------------------------

void Interfaz::menuVerificarIntegridad() {
    cout << "\n--- VERIFICACION DE INTEGRIDAD ---\n";
    ReporteIntegridad rep;
    Resultado r = Mantenimiento::verificarIntegridad(rep);
    if (r != OK) {
        InfoError info;
        limpiarInfo(info);
        mostrarError(r, info);
        return;
    }
    for (int i = 0; i < rep.guardados; i++) cout << rep.mensajes[i] << "\n";
    if (rep.problemas > rep.guardados) {
        cout << "... y " << (rep.problemas - rep.guardados) << " problemas mas (solo se muestran los primeros "
             << MAX_PROBLEMAS << ").\n";
    }

    char buf[100];
    cout << "\n";
    cajaBorde(ANCHO_MENU);
    cajaCentrada(ANCHO_MENU, "REPORTE DE INTEGRIDAD DEL SISTEMA");
    cajaBorde(ANCHO_MENU);
    snprintf(buf, sizeof(buf), "Vehiculos verificados : %d", rep.vehiculos);
    cajaLinea(ANCHO_MENU, buf);
    snprintf(buf, sizeof(buf), "Mecanicos verificados : %d", rep.mecanicos);
    cajaLinea(ANCHO_MENU, buf);
    snprintf(buf, sizeof(buf), "Repuestos verificados : %d", rep.repuestos);
    cajaLinea(ANCHO_MENU, buf);
    snprintf(buf, sizeof(buf), "Ordenes verificadas   : %d", rep.ordenes);
    cajaLinea(ANCHO_MENU, buf);
    cajaLinea(ANCHO_MENU, "");
    snprintf(buf, sizeof(buf), "Problemas encontrados : %d", rep.problemas);
    cajaLinea(ANCHO_MENU, buf);
    cajaLinea(ANCHO_MENU, rep.problemas == 0 ? "Estado: SISTEMA INTEGRO" : "Estado: SE ENCONTRARON PROBLEMAS");
    cajaBorde(ANCHO_MENU);
}

void Interfaz::menuCrearBackup() {
    cout << "\n--- RESPALDO (BACKUP) ---\n";
    char ruta[100];
    Resultado r = Mantenimiento::crearBackup(ruta, sizeof(ruta));
    if (r == OK) {
        cout << "Respaldo creado correctamente en la carpeta: " << ruta << "\n";
    } else {
        InfoError info;
        limpiarInfo(info);
        mostrarError(r, info);
    }
}

void Interfaz::menuMantenimiento() {
    const char* opciones[3] = {"  1. Verificar integridad", "  2. Crear respaldo (backup)", "  0. Volver al menu principal"};
    int op = -1;
    while (op != 0) {
        mostrarMenu("MANTENIMIENTO", "", opciones, 3);
        op = pedirOpcion();
        switch (op) {
            case 1: menuVerificarIntegridad(); break;
            case 2: menuCrearBackup(); break;
            case 0: break;
            default: cout << "ERROR: Opcion invalida.\n";
        }
    }
}
