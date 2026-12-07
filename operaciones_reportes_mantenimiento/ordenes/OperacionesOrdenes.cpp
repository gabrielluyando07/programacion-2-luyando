#include "ordenes/OperacionesOrdenes.hpp"

#include <cstdio>
#include <cstring>
#include "vehiculos/Vehiculo.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"
#include "mecanicos/Mecanico.hpp"
#include "mecanicos/OperacionesMecanicos.hpp"
#include "repuestos/Repuesto.hpp"
#include "repuestos/OperacionesRepuestos.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "utilidades/Constantes.hpp"
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

namespace {

Resultado cargarOrden(int id, OrdenServicio &o, InfoError &info) {
    Resultado r = GestorArchivos::leerPorID(RUTA_ORDENES, id, o);
    if (r == ERR_NO_EXISTE) {
        info.idRelacionado = id;
        return ERR_ORDEN_NO_EXISTE;
    }
    return r;
}

Resultado estadoIncorrecto(const OrdenServicio &o, InfoError &info) {
    info.idRelacionado = o.getId();
    Formatos::copiarTexto(info.texto, 100, o.getEstado());
    return ERR_ESTADO_INCORRECTO;
}

}  // fin del espacio de nombres anonimo

// ---------------------------------------------------------------------
// Consultas que recorren ordenes.bin (un registro en memoria a la vez)
// ---------------------------------------------------------------------

Resultado OperacionesOrdenes::contarDeVehiculo(int idVehiculo, int &cantidad) {
    cantidad = 0;
    return GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio &o) {
        if (o.getIdVehiculo() == idVehiculo) cantidad++;
        return true;
    });
}

Resultado OperacionesOrdenes::buscarAbiertaDeVehiculo(int idVehiculo, int &idOrden) {
    idOrden = 0;
    return GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio &o) {
        if (o.getIdVehiculo() == idVehiculo && o.estaAbierta()) {
            idOrden = o.getId();
            return false;
        }
        return true;
    });
}

Resultado OperacionesOrdenes::contarAbiertasDeMecanico(int idMecanico, int &cantidad) {
    cantidad = 0;
    return GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio &o) {
        if (o.getIdMecanico() == idMecanico && o.estaAbierta()) cantidad++;
        return true;
    });
}

Resultado OperacionesOrdenes::buscarConRepuesto(int idRepuesto, int &idOrden) {
    idOrden = 0;
    return GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio &o) {
        if (o.buscarLinea(idRepuesto) >= 0) {
            idOrden = o.getId();
            return false;
        }
        return true;
    });
}

// ---------------------------------------------------------------------
// Operaciones
// ---------------------------------------------------------------------

Resultado OperacionesOrdenes::abrir(int idVehiculo, int idMecanico, const char* descripcion, int kilometraje,
                                    OrdenServicio &creada, InfoError &info) {
    limpiarInfo(info);

    // ---- 1. VALIDAR TODO (todavia no se escribe nada) ----
    Vehiculo v;
    Resultado r = OperacionesVehiculos::cargarActivo(idVehiculo, v, info);
    if (r != OK) return r;
    Mecanico m;
    r = OperacionesMecanicos::cargarActivo(idMecanico, m, info);
    if (r != OK) return r;

    if (Validaciones::textoVacio(descripcion)) return campoVacio("descripcion de la falla", info);
    if (kilometraje < v.getKilometraje()) {
        Formatos::copiarTexto(info.texto, 100, v.getPlaca());
        info.cantidad = v.getKilometraje();
        info.solicitado = kilometraje;
        return ERR_KM_MENOR;
    }

    int idAbierta = 0;
    r = buscarAbiertaDeVehiculo(idVehiculo, idAbierta);
    if (r != OK) return r;
    if (idAbierta != 0) {
        Formatos::copiarTexto(info.texto, 100, v.getPlaca());
        info.idRelacionado = idAbierta;
        return ERR_VEHICULO_YA_TIENE_ABIERTA;
    }

    int abiertas = 0;
    r = contarAbiertasDeMecanico(idMecanico, abiertas);
    if (r != OK) return r;
    if (abiertas >= MAX_ABIERTAS_POR_MECANICO) {
        Formatos::copiarTexto(info.texto, 100, m.getNombre());
        info.cantidad = abiertas;
        return ERR_MECANICO_LLENO;
    }

    // ---- 2. ESCRIBIR (primero la orden, despues el kilometraje del vehiculo) ----
    OrdenServicio nueva(idVehiculo, idMecanico, descripcion, kilometraje);
    r = GestorArchivos::guardar(RUTA_ORDENES, nueva);
    if (r != OK) return r;
    creada = nueva;

    v.setKilometraje(kilometraje);
    return GestorArchivos::sobrescribir(RUTA_VEHICULOS, v);
}

Resultado OperacionesOrdenes::agregarRepuesto(int idOrden, int idRepuesto, int cantidad, InfoError &info) {
    limpiarInfo(info);

    // ---- 1. VALIDAR TODO ----
    OrdenServicio o;
    Resultado r = cargarOrden(idOrden, o, info);
    if (r != OK) return r;
    if (!o.estaAbierta()) return estadoIncorrecto(o, info);
    if (!LineaDetalle::cantidadValida(cantidad)) {
        info.solicitado = cantidad;
        return ERR_CANTIDAD_INVALIDA;
    }

    Repuesto rep;
    r = OperacionesRepuestos::cargarActivo(idRepuesto, rep, info);
    if (r != OK) return r;
    if (!rep.descontarStock(cantidad)) {
        Formatos::copiarTexto(info.texto, 100, rep.getNombre());
        info.cantidad = rep.getStock();
        info.solicitado = cantidad;
        return ERR_STOCK_INSUFICIENTE;
    }

    // Las reglas de las lineas (acumular, limite) las aplica la propia orden (solo en memoria)
    r = o.agregarLinea(idRepuesto, cantidad, rep.getPrecio());
    if (r == ERR_LIMITE_LINEAS) {
        info.idRelacionado = idOrden;
        info.cantidad = OrdenServicio::MAX_LINEAS;
    }
    if (r != OK) return r;

    // ---- 2. ESCRIBIR (primero la orden con la linea, despues el stock) ----
    r = GestorArchivos::sobrescribir(RUTA_ORDENES, o);
    if (r != OK) return r;
    return GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep);
}

Resultado OperacionesOrdenes::quitarRepuesto(int idOrden, int idRepuesto, InfoError &info) {
    limpiarInfo(info);

    // ---- 1. VALIDAR TODO ----
    OrdenServicio o;
    Resultado r = cargarOrden(idOrden, o, info);
    if (r != OK) return r;
    if (!o.estaAbierta()) return estadoIncorrecto(o, info);

    // El repuesto se lee aunque este eliminado: la linea puede ser de antes
    Repuesto rep;
    r = GestorArchivos::leerPorID(RUTA_REPUESTOS, idRepuesto, rep);
    if (r == ERR_NO_EXISTE) {
        info.idRelacionado = idRepuesto;
        return ERR_REPUESTO_NO_EXISTE;
    }
    if (r != OK) return r;

    int pos = o.buscarLinea(idRepuesto);
    if (pos == -1) {
        Formatos::copiarTexto(info.texto, 100, rep.getNombre());
        info.idRelacionado = idOrden;
        return ERR_LINEA_NO_EXISTE;
    }
    rep.agregarStock(o.getLinea(pos).getCantidad());
    o.quitarLinea(idRepuesto);

    // ---- 2. ESCRIBIR (primero el stock, despues la orden sin la linea) ----
    r = GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep);
    if (r != OK) return r;
    return GestorArchivos::sobrescribir(RUTA_ORDENES, o);
}

Resultado OperacionesOrdenes::cerrar(int idOrden, float manoObra, InfoError &info) {
    limpiarInfo(info);
    OrdenServicio o;
    Resultado r = cargarOrden(idOrden, o, info);
    if (r != OK) return r;

    // La orden decide si puede cerrarse (estado, mano de obra, no estar vacia)
    r = o.cerrar(manoObra);
    if (r == ERR_ESTADO_INCORRECTO) return estadoIncorrecto(o, info);
    if (r == ERR_MANO_OBRA_INVALIDA) {
        snprintf(info.texto, 100, "%.2f", manoObra);
        return r;
    }
    if (r == ERR_ORDEN_VACIA) {
        info.idRelacionado = idOrden;
        return r;
    }
    if (r != OK) return r;
    return GestorArchivos::sobrescribir(RUTA_ORDENES, o);
}

Resultado OperacionesOrdenes::anular(int idOrden, InfoError &info) {
    limpiarInfo(info);

    // ---- 1. VALIDAR TODO ----
    OrdenServicio o;
    Resultado r = cargarOrden(idOrden, o, info);
    if (r != OK) return r;
    if (!o.estaAbierta() && !o.estaCerrada()) return estadoIncorrecto(o, info);

    for (int i = 0; i < o.getNumLineas(); i++) {
        Repuesto rep;
        r = GestorArchivos::leerPorID(RUTA_REPUESTOS, o.getLinea(i).getIdRepuesto(), rep);
        if (r == ERR_NO_EXISTE) {
            info.idRelacionado = o.getLinea(i).getIdRepuesto();
            return ERR_REPUESTO_NO_EXISTE;
        }
        if (r != OK) return r;
    }

    // ---- 2. ESCRIBIR (primero la orden ANULADA, despues el stock de cada linea) ----
    o.anular();
    r = GestorArchivos::sobrescribir(RUTA_ORDENES, o);
    if (r != OK) return r;
    for (int i = 0; i < o.getNumLineas(); i++) {
        Repuesto rep;
        r = GestorArchivos::leerPorID(RUTA_REPUESTOS, o.getLinea(i).getIdRepuesto(), rep);
        if (r != OK) return r;
        rep.agregarStock(o.getLinea(i).getCantidad());
        r = GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep);
        if (r != OK) return r;
    }
    return OK;
}

// ---------------------------------------------------------------------
// Consultas para mostrar
// ---------------------------------------------------------------------

void OperacionesOrdenes::construirVista(const OrdenServicio &o, OrdenVista &vista) {
    vista.orden = o;
    vista.placa[0] = '\0';
    vista.marca[0] = '\0';
    vista.modelo[0] = '\0';
    vista.anio = 0;
    vista.nombrePropietario[0] = '\0';
    vista.nombreMecanico[0] = '\0';
    vista.especialidad[0] = '\0';
    vista.mecanicoDeBaja = false;

    // Se leen aunque esten eliminados: el historial debe seguir mostrando sus datos
    Vehiculo v;
    if (GestorArchivos::leerPorID(RUTA_VEHICULOS, o.getIdVehiculo(), v) == OK) {
        Formatos::copiarTexto(vista.placa, 10, v.getPlaca());
        Formatos::copiarTexto(vista.marca, 50, v.getMarca());
        Formatos::copiarTexto(vista.modelo, 50, v.getModelo());
        vista.anio = v.getAnio();
        Formatos::copiarTexto(vista.nombrePropietario, 100, v.getNombrePropietario());
    } else {
        Formatos::copiarTexto(vista.placa, 10, "???");
        Formatos::copiarTexto(vista.nombrePropietario, 100, "(vehiculo no encontrado)");
    }

    Mecanico m;
    if (GestorArchivos::leerPorID(RUTA_MECANICOS, o.getIdMecanico(), m) == OK) {
        Formatos::copiarTexto(vista.nombreMecanico, 100, m.getNombre());
        Formatos::copiarTexto(vista.especialidad, 20, m.getEspecialidad());
        vista.mecanicoDeBaja = m.estaEliminado();
    } else {
        Formatos::copiarTexto(vista.nombreMecanico, 100, "(mecanico no encontrado)");
    }

    vista.totalRepuestos = o.totalRepuestos();
    vista.total = vista.totalRepuestos + o.getManoObra();
}

Resultado OperacionesOrdenes::obtenerDetalle(int idOrden, OrdenVista &vista, LineaVista lineas[], InfoError &info) {
    limpiarInfo(info);
    OrdenServicio o;
    Resultado r = cargarOrden(idOrden, o, info);
    if (r != OK) return r;

    construirVista(o, vista);
    for (int i = 0; i < o.getNumLineas(); i++) {
        const LineaDetalle &linea = o.getLinea(i);
        Repuesto rep;
        if (GestorArchivos::leerPorID(RUTA_REPUESTOS, linea.getIdRepuesto(), rep) == OK) {
            Formatos::copiarTexto(lineas[i].codigo, 20, rep.getCodigo());
            Formatos::copiarTexto(lineas[i].nombre, 100, rep.getNombre());
        } else {
            Formatos::copiarTexto(lineas[i].codigo, 20, "???");
            Formatos::copiarTexto(lineas[i].nombre, 100, "(repuesto no encontrado)");
        }
        lineas[i].cantidad = linea.getCantidad();
        lineas[i].precioUnitario = linea.getPrecioUnitario();
        lineas[i].subtotal = linea.subtotal();
    }
    return OK;
}

Resultado OperacionesOrdenes::listar(const char* estado, int idVehiculo, OrdenVista resultados[],
                                     int &cantidad, bool &hayMas, InfoError &info) {
    limpiarInfo(info);
    cantidad = 0;
    hayMas = false;
    return GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio &o) {
        if (estado[0] != '\0' && strcmp(o.getEstado(), estado) != 0) return true;
        if (idVehiculo != 0 && o.getIdVehiculo() != idVehiculo) return true;
        if (cantidad < MAX_RESULTADOS) {
            construirVista(o, resultados[cantidad]);
            cantidad++;
            return true;
        }
        hayMas = true;
        return false;
    });
}
