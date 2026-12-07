#include "reportes/Reportes.hpp"

#include <cstring>
#include "vehiculos/Vehiculo.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"
#include "mecanicos/Mecanico.hpp"
#include "repuestos/Repuesto.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "utilidades/Constantes.hpp"
#include "utilidades/Formatos.hpp"

Resultado Reportes::historialVehiculo(const char* placa, Vehiculo &vehiculo, OrdenVista ordenes[],
                                      int &cantidad, bool &hayMas, float &totalFacturado, InfoError &info) {
    cantidad = 0;
    hayMas = false;
    totalFacturado = 0;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, vehiculo, info);
    if (r != OK) return r;

    int idVehiculo = vehiculo.getId();
    return GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio &o) {
        if (o.getIdVehiculo() != idVehiculo) return true;
        if (o.estaCerrada()) totalFacturado += o.total();
        if (cantidad < MAX_RESULTADOS) {
            OperacionesOrdenes::construirVista(o, ordenes[cantidad]);
            cantidad++;
        } else {
            hayMas = true;   // el total se sigue sumando aunque ya no quepan mas filas
        }
        return true;
    });
}

Resultado Reportes::repuestosMasUsados(RepuestoUso top[], int &cantidad, InfoError &info) {
    limpiarInfo(info);
    cantidad = 0;
    ArchivoHeader hr;
    if (!GestorArchivos::leerHeader(RUTA_REPUESTOS, hr)) return ERR_ARCHIVO;

    // Un contador por repuesto, indexado por su ID (no se cargan todos los repuestos)
    int* unidades = new int[hr.cantidadRegistros + 1];
    for (int i = 0; i <= hr.cantidadRegistros; i++) unidades[i] = 0;

    Resultado resultado = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio &o) {
        if (!o.estaCerrada()) return true;
        for (int j = 0; j < o.getNumLineas(); j++) {
            int idRep = o.getLinea(j).getIdRepuesto();
            if (idRep >= 1 && idRep <= hr.cantidadRegistros) unidades[idRep] += o.getLinea(j).getCantidad();
        }
        return true;
    });

    // Se elige 10 veces el mayor (en empate, el de menor ID) y solo entonces se lee ese repuesto
    for (int k = 0; k < TOP_REPUESTOS && resultado == OK; k++) {
        int mejor = 0;
        for (int id = 1; id <= hr.cantidadRegistros; id++) {
            if (unidades[id] > 0 && (mejor == 0 || unidades[id] > unidades[mejor])) mejor = id;
        }
        if (mejor == 0) break;
        Repuesto rep;
        resultado = GestorArchivos::leerPorID(RUTA_REPUESTOS, mejor, rep);
        if (resultado != OK) break;
        Formatos::copiarTexto(top[cantidad].codigo, 20, rep.getCodigo());
        Formatos::copiarTexto(top[cantidad].nombre, 100, rep.getNombre());
        top[cantidad].unidades = unidades[mejor];
        cantidad++;
        unidades[mejor] = 0;
    }
    delete[] unidades;
    return resultado;
}

Resultado Reportes::facturacionMecanicos(FacturacionMecanico filas[], int &cantidad, bool &hayMas, InfoError &info) {
    limpiarInfo(info);
    cantidad = 0;
    hayMas = false;

    Resultado error = OK;
    Resultado r = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico &m) {
        if (cantidad >= MAX_RESULTADOS) {
            hayMas = true;
            return false;
        }
        FacturacionMecanico f;
        memset(&f, 0, sizeof(f));
        Formatos::copiarTexto(f.nombre, 100, m.getNombre());
        f.dadoDeBaja = m.estaEliminado();

        int idMecanico = m.getId();
        error = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio &o) {
            if (o.getIdMecanico() != idMecanico || !o.estaCerrada()) return true;
            f.ordenesCerradas++;
            f.manoObra += o.getManoObra();
            f.repuestos += o.totalRepuestos();
            return true;
        });
        if (error != OK) return false;

        filas[cantidad] = f;
        cantidad++;
        return true;
    });
    if (r != OK) return r;
    return error;
}
