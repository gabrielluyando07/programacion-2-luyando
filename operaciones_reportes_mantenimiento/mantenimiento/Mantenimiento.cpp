#include "mantenimiento/Mantenimiento.hpp"

#include <cstdio>
#include <cstring>
#include <ctime>
#include "vehiculos/Vehiculo.hpp"
#include "mecanicos/Mecanico.hpp"
#include "repuestos/Repuesto.hpp"
#include "ordenes/OrdenServicio.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "utilidades/Formatos.hpp"

namespace {

void agregarProblema(ReporteIntegridad &rep, const char* texto) {
    rep.problemas++;
    if (rep.guardados < MAX_PROBLEMAS) {
        Formatos::copiarTexto(rep.mensajes[rep.guardados], 160, texto);
        rep.guardados++;
    }
}

// Compara el header de un archivo con lo que realmente contiene
void verificarHeader(ReporteIntegridad &rep, const char* nombreArchivo, const ArchivoHeader &h,
                     int real, long sobrante, int activosContados) {
    char msg[200];
    if (h.cantidadRegistros != real) {
        snprintf(msg, sizeof(msg), "ROTO: Header de %s indica %d registros; el archivo contiene %d",
                 nombreArchivo, h.cantidadRegistros, real);
        agregarProblema(rep, msg);
    }
    if (h.registrosActivos != activosContados) {
        snprintf(msg, sizeof(msg), "ROTO: Header de %s indica %d registros activos; se contaron %d",
                 nombreArchivo, h.registrosActivos, activosContados);
        agregarProblema(rep, msg);
    }
    if (h.proximoID != h.cantidadRegistros + 1) {
        snprintf(msg, sizeof(msg), "ROTO: Header de %s tiene proximoID %d; se esperaba %d",
                 nombreArchivo, h.proximoID, h.cantidadRegistros + 1);
        agregarProblema(rep, msg);
    }
    if (sobrante != 0) {
        snprintf(msg, sizeof(msg), "ROTO: %s tiene %ld bytes sobrantes que no forman un registro completo",
                 nombreArchivo, sobrante);
        agregarProblema(rep, msg);
    }
}

}  // fin del espacio de nombres anonimo

Resultado Mantenimiento::verificarIntegridad(ReporteIntegridad &rep) {
    memset(&rep, 0, sizeof(rep));
    char msg[200];

    ArchivoHeader hv, hm, hr, ho;
    if (!GestorArchivos::leerHeader(RUTA_VEHICULOS, hv)) return ERR_ARCHIVO;
    if (!GestorArchivos::leerHeader(RUTA_MECANICOS, hm)) return ERR_ARCHIVO;
    if (!GestorArchivos::leerHeader(RUTA_REPUESTOS, hr)) return ERR_ARCHIVO;
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, ho)) return ERR_ARCHIVO;

    // Cuantos registros completos hay de verdad (segun el tamano del archivo)
    int realV = 0, realM = 0, realR = 0, realO = 0;
    long sobraV = 0, sobraM = 0, sobraR = 0, sobraO = 0;
    if (!GestorArchivos::contarRegistrosReales<Vehiculo>(RUTA_VEHICULOS, realV, sobraV)) return ERR_ARCHIVO;
    if (!GestorArchivos::contarRegistrosReales<Mecanico>(RUTA_MECANICOS, realM, sobraM)) return ERR_ARCHIVO;
    if (!GestorArchivos::contarRegistrosReales<Repuesto>(RUTA_REPUESTOS, realR, sobraR)) return ERR_ARCHIVO;
    if (!GestorArchivos::contarRegistrosReales<OrdenServicio>(RUTA_ORDENES, realO, sobraO)) return ERR_ARCHIVO;
    rep.vehiculos = realV;
    rep.mecanicos = realM;
    rep.repuestos = realR;
    rep.ordenes = realO;

    // --- Vehiculos: solo se cuentan los activos ---
    int activosV = 0;
    for (int i = 1; i <= realV; i++) {
        Vehiculo v;
        if (GestorArchivos::leerPorID(RUTA_VEHICULOS, i, v) != OK) continue;
        if (!v.estaEliminado()) activosV++;
    }

    // --- Mecanicos ---
    int activosM = 0;
    for (int i = 1; i <= realM; i++) {
        Mecanico m;
        if (GestorArchivos::leerPorID(RUTA_MECANICOS, i, m) != OK) continue;
        if (!m.estaEliminado()) activosM++;
    }

    // --- Repuestos: d) stock negativo ---
    int activosR = 0;
    for (int i = 1; i <= realR; i++) {
        Repuesto r;
        if (GestorArchivos::leerPorID(RUTA_REPUESTOS, i, r) != OK) continue;
        if (!r.estaEliminado()) activosR++;
        if (r.getStock() < 0) {
            snprintf(msg, sizeof(msg), "ROTO: El repuesto '%s' (ID %d) tiene stock negativo (%d)",
                     r.getNombre(), r.getId(), r.getStock());
            agregarProblema(rep, msg);
        }
    }

    // --- Ordenes: a) referencias a vehiculo y mecanico, b) estados, c) lineas ---
    int activasO = 0;
    for (int i = 1; i <= realO; i++) {
        OrdenServicio o;
        if (GestorArchivos::leerPorID(RUTA_ORDENES, i, o) != OK) continue;
        if (!o.estaEliminado()) activasO++;

        Vehiculo v;
        Resultado rv = GestorArchivos::leerPorID(RUTA_VEHICULOS, o.getIdVehiculo(), v);
        if (rv == ERR_NO_EXISTE) {
            snprintf(msg, sizeof(msg), "ROTO: Orden #%d apunta al vehiculo ID %d (no existe en vehiculos.bin)",
                     o.getId(), o.getIdVehiculo());
            agregarProblema(rep, msg);
        } else if (rv == OK && v.estaEliminado()) {
            snprintf(msg, sizeof(msg), "ROTO: Orden #%d apunta al vehiculo '%s' (ID %d) que esta eliminado",
                     o.getId(), v.getPlaca(), v.getId());
            agregarProblema(rep, msg);
        }

        // Un mecanico de baja es valido en ordenes CERRADAS o ANULADAS; solo es problema en las ABIERTAS
        Mecanico m;
        Resultado rm = GestorArchivos::leerPorID(RUTA_MECANICOS, o.getIdMecanico(), m);
        if (rm == ERR_NO_EXISTE) {
            snprintf(msg, sizeof(msg), "ROTO: Orden #%d apunta al mecanico ID %d (no existe en mecanicos.bin)",
                     o.getId(), o.getIdMecanico());
            agregarProblema(rep, msg);
        } else if (rm == OK && m.estaEliminado() && o.estaAbierta()) {
            snprintf(msg, sizeof(msg), "ROTO: Orden #%d esta ABIERTA pero su mecanico '%s' (ID %d) esta dado de baja",
                     o.getId(), m.getNombre(), m.getId());
            agregarProblema(rep, msg);
        }

        if (o.getNumLineas() < 0 || o.getNumLineas() > OrdenServicio::MAX_LINEAS) {
            snprintf(msg, sizeof(msg), "ROTO: Orden #%d tiene un numero de lineas invalido (%d)",
                     o.getId(), o.getNumLineas());
            agregarProblema(rep, msg);
            continue;
        }
        for (int j = 0; j < o.getNumLineas(); j++) {
            Repuesto r;
            if (GestorArchivos::leerPorID(RUTA_REPUESTOS, o.getLinea(j).getIdRepuesto(), r) == ERR_NO_EXISTE) {
                snprintf(msg, sizeof(msg), "ROTO: Orden #%d, linea %d: el repuesto ID %d no existe en repuestos.bin",
                         o.getId(), j + 1, o.getLinea(j).getIdRepuesto());
                agregarProblema(rep, msg);
            }
        }
    }

    // --- e) Headers contra el contenido real ---
    verificarHeader(rep, "vehiculos.bin", hv, realV, sobraV, activosV);
    verificarHeader(rep, "mecanicos.bin", hm, realM, sobraM, activosM);
    verificarHeader(rep, "repuestos.bin", hr, realR, sobraR, activosR);
    verificarHeader(rep, "ordenes.bin", ho, realO, sobraO, activasO);
    return OK;
}

Resultado Mantenimiento::crearBackup(char rutaBackup[], int tam) {
    // Nombre de la carpeta: backup_AAAA-MM-DD_HH-MM-SS
    char marca[40];
    Formatos::fechaLegible(time(nullptr), marca, sizeof(marca));
    for (int i = 0; marca[i] != '\0'; i++) {
        if (marca[i] == ' ') marca[i] = '_';
        if (marca[i] == ':') marca[i] = '-';
    }
    snprintf(rutaBackup, tam, "backup_%s", marca);

    if (!GestorArchivos::crearCarpeta(rutaBackup)) return ERR_ARCHIVO;
    for (int i = 0; i < CANTIDAD_ARCHIVOS; i++) {
        const char* origen = TODOS_LOS_ARCHIVOS[i];
        const char* nombre = strrchr(origen, '/');
        nombre = (nombre == nullptr) ? origen : nombre + 1;
        char destino[300];
        snprintf(destino, sizeof(destino), "%s/%s", rutaBackup, nombre);
        if (!GestorArchivos::copiarArchivo(origen, destino)) return ERR_ARCHIVO;
    }
    return OK;
}
