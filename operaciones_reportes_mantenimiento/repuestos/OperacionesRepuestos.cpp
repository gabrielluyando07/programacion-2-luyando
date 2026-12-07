#include "repuestos/OperacionesRepuestos.hpp"

#include <cstdio>
#include <cstring>
#include "repuestos/Repuesto.hpp"
#include "ordenes/OperacionesOrdenes.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "utilidades/Constantes.hpp"
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

namespace {

Resultado buscarActivoPorCodigo(const char* codigo, Repuesto &salida) {
    bool encontrado = false;
    Resultado r = GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto &rep) {
        if (!rep.estaEliminado() && strcmp(rep.getCodigo(), codigo) == 0) {
            salida = rep;
            encontrado = true;
            return false;
        }
        return true;
    });
    if (r != OK) return r;
    return encontrado ? OK : ERR_REPUESTO_NO_EXISTE;
}

}  // fin del espacio de nombres anonimo

Resultado OperacionesRepuestos::cargarActivo(int id, Repuesto &rep, InfoError &info) {
    Resultado r = GestorArchivos::leerPorID(RUTA_REPUESTOS, id, rep);
    if (r == ERR_NO_EXISTE) {
        info.idRelacionado = id;
        return ERR_REPUESTO_NO_EXISTE;
    }
    if (r != OK) return r;
    if (rep.estaEliminado()) {
        info.idRelacionado = id;
        Formatos::copiarTexto(info.texto, 100, rep.getNombre());
        return ERR_REPUESTO_ELIMINADO;
    }
    return OK;
}

Resultado OperacionesRepuestos::registrar(const char* codigo, const char* nombre, const char* marca, float precio,
                                          int stock, int stockMinimo, Repuesto &creado, InfoError &info) {
    limpiarInfo(info);

    char codigoMay[20];
    Formatos::copiarTexto(codigoMay, 20, codigo);
    Formatos::aMayusculas(codigoMay);

    // Formato (Validaciones)
    if (Validaciones::textoVacio(codigoMay)) return campoVacio("codigo", info);
    if (Validaciones::textoVacio(nombre)) return campoVacio("nombre", info);

    // Sentido para este registro (setters de Repuesto)
    Repuesto rep(codigoMay, nombre);
    if (!rep.setMarca(marca)) return campoVacio("marca", info);
    if (!rep.setPrecio(precio)) {
        snprintf(info.texto, 100, "%.2f", precio);
        return ERR_PRECIO_INVALIDO;
    }
    if (!rep.setStock(stock)) {
        info.cantidad = stock;
        return ERR_STOCK_INVALIDO;
    }
    if (!rep.setStockMinimo(stockMinimo)) {
        info.cantidad = stockMinimo;
        return ERR_STOCK_MINIMO_INVALIDO;
    }
    if (!rep.estaCompleto()) return campoVacio("datos del repuesto", info);

    // Respecto a los demas registros: el codigo no puede repetirse entre repuestos activos
    Repuesto otro;
    Resultado r = buscarActivoPorCodigo(codigoMay, otro);
    if (r == OK) {
        Formatos::copiarTexto(info.texto, 100, codigoMay);
        info.idRelacionado = otro.getId();
        return ERR_CODIGO_DUPLICADO;
    }
    if (r != ERR_REPUESTO_NO_EXISTE) return r;

    r = GestorArchivos::guardar(RUTA_REPUESTOS, rep);
    if (r == OK) creado = rep;
    return r;
}

Resultado OperacionesRepuestos::obtenerPorID(int id, Repuesto &rep, InfoError &info) {
    limpiarInfo(info);
    return cargarActivo(id, rep, info);
}

Resultado OperacionesRepuestos::obtenerPorCodigo(const char* codigo, Repuesto &rep, InfoError &info) {
    limpiarInfo(info);
    char buscado[20];
    Formatos::copiarTexto(buscado, 20, codigo);
    Formatos::aMayusculas(buscado);
    Resultado r = buscarActivoPorCodigo(buscado, rep);
    if (r == ERR_REPUESTO_NO_EXISTE) Formatos::copiarTexto(info.texto, 100, buscado);
    return r;
}

Resultado OperacionesRepuestos::buscarPorNombre(const char* subcadena, Repuesto resultados[],
                                                int &cantidad, bool &hayMas, InfoError &info) {
    limpiarInfo(info);
    cantidad = 0;
    hayMas = false;
    return GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto &rep) {
        if (rep.estaEliminado()) return true;
        if (!Formatos::contieneIgnorandoMayusculas(rep.getNombre(), subcadena)) return true;
        if (cantidad < MAX_RESULTADOS) {
            resultados[cantidad] = rep;
            cantidad++;
            return true;
        }
        hayMas = true;
        return false;
    });
}

Resultado OperacionesRepuestos::listar(Repuesto resultados[], int &cantidad, bool &hayMas, InfoError &info) {
    limpiarInfo(info);
    cantidad = 0;
    hayMas = false;
    return GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto &rep) {
        if (rep.estaEliminado()) return true;
        if (cantidad < MAX_RESULTADOS) {
            resultados[cantidad] = rep;
            cantidad++;
            return true;
        }
        hayMas = true;
        return false;
    });
}

Resultado OperacionesRepuestos::registrarEntrada(int id, int cantidad, Repuesto &rep, InfoError &info) {
    limpiarInfo(info);
    Resultado r = cargarActivo(id, rep, info);
    if (r != OK) return r;
    if (!rep.agregarStock(cantidad)) {
        info.solicitado = cantidad;
        return ERR_CANTIDAD_INVALIDA;
    }
    return GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep);
}

Resultado OperacionesRepuestos::cambiarPrecio(int id, float nuevoPrecio, Repuesto &rep, InfoError &info) {
    limpiarInfo(info);
    Resultado r = cargarActivo(id, rep, info);
    if (r != OK) return r;
    if (!rep.setPrecio(nuevoPrecio)) {
        snprintf(info.texto, 100, "%.2f", nuevoPrecio);
        return ERR_PRECIO_INVALIDO;
    }
    return GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep);
}

Resultado OperacionesRepuestos::eliminar(int id, InfoError &info) {
    limpiarInfo(info);
    Repuesto rep;
    Resultado r = cargarActivo(id, rep, info);
    if (r != OK) return r;

    int idOrden = 0;
    r = OperacionesOrdenes::buscarConRepuesto(id, idOrden);
    if (r != OK) return r;
    if (idOrden != 0) {
        Formatos::copiarTexto(info.texto, 100, rep.getNombre());
        info.idRelacionado = idOrden;
        return ERR_REPUESTO_EN_USO;
    }
    return GestorArchivos::marcarEliminado<Repuesto>(RUTA_REPUESTOS, id);
}
