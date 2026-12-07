#include "mecanicos/OperacionesMecanicos.hpp"

#include <cstring>
#include "ordenes/OperacionesOrdenes.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "utilidades/Constantes.hpp"
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

Resultado OperacionesMecanicos::cargarActivo(int id, Mecanico &m, InfoError &info) {
    Resultado r = GestorArchivos::leerPorID(RUTA_MECANICOS, id, m);
    if (r == ERR_NO_EXISTE) {
        info.idRelacionado = id;
        return ERR_MECANICO_NO_EXISTE;
    }
    if (r != OK) return r;
    if (m.estaEliminado()) {
        info.idRelacionado = id;
        Formatos::copiarTexto(info.texto, 100, m.getNombre());
        return ERR_MECANICO_ELIMINADO;
    }
    return OK;
}

Resultado OperacionesMecanicos::registrar(const char* nombre, const char* cedula, const char* especialidad,
                                          const char* fechaIngreso, Mecanico &creado, InfoError &info) {
    limpiarInfo(info);

    char cedulaMay[20];
    char especialidadMay[20];
    Formatos::copiarTexto(cedulaMay, 20, cedula);
    Formatos::copiarTexto(especialidadMay, 20, especialidad);
    Formatos::aMayusculas(cedulaMay);
    Formatos::aMayusculas(especialidadMay);

    // Formato (Validaciones)
    if (Validaciones::textoVacio(nombre)) return campoVacio("nombre", info);
    if (!Validaciones::esCedulaValida(cedulaMay)) {
        Formatos::copiarTexto(info.texto, 100, cedulaMay);
        return ERR_CEDULA_INVALIDA;
    }

    // Sentido para este registro (setters de Mecanico)
    Mecanico m(nombre, cedulaMay);
    if (!m.setEspecialidad(especialidadMay)) {
        Formatos::copiarTexto(info.texto, 100, especialidadMay);
        return ERR_ESPECIALIDAD_INVALIDA;
    }
    if (!m.setFechaIngreso(fechaIngreso)) {
        Formatos::copiarTexto(info.texto, 100, fechaIngreso);
        return ERR_FECHA_INVALIDA;
    }
    if (!m.estaCompleto()) return campoVacio("datos del mecanico", info);

    // Respecto a los demas registros: la cedula no puede repetirse entre mecanicos activos
    bool duplicada = false;
    int idDuplicado = 0;
    Resultado r = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico &otro) {
        if (!otro.estaEliminado() && strcmp(otro.getCedula(), cedulaMay) == 0) {
            duplicada = true;
            idDuplicado = otro.getId();
            return false;
        }
        return true;
    });
    if (r != OK) return r;
    if (duplicada) {
        Formatos::copiarTexto(info.texto, 100, cedulaMay);
        info.idRelacionado = idDuplicado;
        return ERR_CEDULA_DUPLICADA;
    }

    r = GestorArchivos::guardar(RUTA_MECANICOS, m);
    if (r == OK) creado = m;
    return r;
}

Resultado OperacionesMecanicos::obtenerPorID(int id, Mecanico &m, InfoError &info) {
    limpiarInfo(info);
    Resultado r = GestorArchivos::leerPorID(RUTA_MECANICOS, id, m);
    if (r == ERR_NO_EXISTE) {
        info.idRelacionado = id;
        return ERR_MECANICO_NO_EXISTE;
    }
    return r;
}

Resultado OperacionesMecanicos::listar(MecanicoVista resultados[], int &cantidad, bool &hayMas, InfoError &info) {
    limpiarInfo(info);
    cantidad = 0;
    hayMas = false;

    Resultado error = OK;
    Resultado r = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico &m) {
        if (cantidad >= MAX_RESULTADOS) {
            hayMas = true;
            return false;
        }
        int abiertas = 0;
        error = OperacionesOrdenes::contarAbiertasDeMecanico(m.getId(), abiertas);
        if (error != OK) return false;
        resultados[cantidad].mecanico = m;
        resultados[cantidad].ordenesAbiertas = abiertas;
        cantidad++;
        return true;
    });
    if (r != OK) return r;
    return error;
}

Resultado OperacionesMecanicos::darDeBaja(int id, InfoError &info) {
    limpiarInfo(info);
    Mecanico m;
    Resultado r = cargarActivo(id, m, info);
    if (r != OK) return r;

    int abiertas = 0;
    r = OperacionesOrdenes::contarAbiertasDeMecanico(id, abiertas);
    if (r != OK) return r;
    if (abiertas > 0) {
        Formatos::copiarTexto(info.texto, 100, m.getNombre());
        info.cantidad = abiertas;
        return ERR_MECANICO_CON_ABIERTAS;
    }
    return GestorArchivos::marcarEliminado<Mecanico>(RUTA_MECANICOS, id);
}
