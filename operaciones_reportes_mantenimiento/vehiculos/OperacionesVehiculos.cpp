#include "vehiculos/OperacionesVehiculos.hpp"

#include <cstring>
#include "vehiculos/Vehiculo.hpp"
#include "ordenes/OperacionesOrdenes.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "utilidades/Constantes.hpp"
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

namespace {

// Pasa los datos al vehiculo con sus setters. Cada setter dice si el dato tiene sentido;
// aqui solo se traduce el rechazo al error correspondiente.
Resultado aplicarDatos(Vehiculo &v, const char* marca, const char* modelo, int anio,
                       const char* nombre, const char* cedula, const char* telefono, InfoError &info) {
    if (!v.setMarca(marca)) return campoVacio("marca", info);
    if (!v.setModelo(modelo)) return campoVacio("modelo", info);
    if (!v.setAnio(anio)) {
        info.cantidad = anio;
        return ERR_ANIO_INVALIDO;
    }
    if (!v.setNombrePropietario(nombre)) return campoVacio("nombre del propietario", info);
    if (!v.setCedulaPropietario(cedula)) {
        Formatos::copiarTexto(info.texto, 100, cedula);
        return ERR_CEDULA_INVALIDA;
    }
    if (!v.setTelefonoPropietario(telefono)) return campoVacio("telefono del propietario", info);
    return OK;
}

// Busca un vehiculo ACTIVO por placa exacta (recorre el archivo con el recorrido generico)
Resultado buscarActivoPorPlaca(const char* placa, Vehiculo &salida) {
    bool encontrado = false;
    Resultado r = GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo &v) {
        if (!v.estaEliminado() && strcmp(v.getPlaca(), placa) == 0) {
            salida = v;
            encontrado = true;
            return false;
        }
        return true;
    });
    if (r != OK) return r;
    return encontrado ? OK : ERR_VEHICULO_NO_EXISTE;
}

}  // fin del espacio de nombres anonimo

Resultado OperacionesVehiculos::cargarActivo(int id, Vehiculo &v, InfoError &info) {
    Resultado r = GestorArchivos::leerPorID(RUTA_VEHICULOS, id, v);
    if (r == ERR_NO_EXISTE) {
        info.idRelacionado = id;
        return ERR_VEHICULO_NO_EXISTE;
    }
    if (r != OK) return r;
    if (v.estaEliminado()) {
        info.idRelacionado = id;
        Formatos::copiarTexto(info.texto, 100, v.getPlaca());
        return ERR_VEHICULO_ELIMINADO;
    }
    return OK;
}

Resultado OperacionesVehiculos::agregar(const char* placa, const char* marca, const char* modelo, int anio,
                                        int kilometraje, const char* nombrePropietario,
                                        const char* cedulaPropietario, const char* telefonoPropietario,
                                        Vehiculo &creado, InfoError &info) {
    limpiarInfo(info);

    // La placa y la cedula se guardan siempre en mayusculas
    char placaMay[10];
    char cedulaMay[20];
    Formatos::copiarTexto(placaMay, 10, placa);
    Formatos::copiarTexto(cedulaMay, 20, cedulaPropietario);
    Formatos::aMayusculas(placaMay);
    Formatos::aMayusculas(cedulaMay);

    // Nivel 1 (formato): lo verifica Validaciones
    if (!Validaciones::esPlacaValida(placaMay)) {
        Formatos::copiarTexto(info.texto, 100, placaMay);
        return ERR_PLACA_INVALIDA;
    }

    // Nivel 2 (sentido para este registro): lo verifican los setters de Vehiculo
    Vehiculo v(placaMay);
    Resultado r = aplicarDatos(v, marca, modelo, anio, nombrePropietario, cedulaMay, telefonoPropietario, info);
    if (r != OK) return r;
    if (!v.setKilometraje(kilometraje)) {
        info.cantidad = kilometraje;
        return ERR_KM_INVALIDO;
    }
    if (!v.estaCompleto()) return campoVacio("datos del vehiculo", info);

    // Nivel 3 (respecto a los demas registros): solo se puede comprobar aqui
    Vehiculo otro;
    r = buscarActivoPorPlaca(placaMay, otro);
    if (r == OK) {
        info.idRelacionado = otro.getId();
        Formatos::copiarTexto(info.texto, 100, placaMay);
        return ERR_PLACA_DUPLICADA;
    }
    if (r != ERR_VEHICULO_NO_EXISTE) return r;

    r = GestorArchivos::guardar(RUTA_VEHICULOS, v);
    if (r == OK) creado = v;
    return r;
}

Resultado OperacionesVehiculos::obtenerPorID(int id, Vehiculo &v, InfoError &info) {
    limpiarInfo(info);
    return cargarActivo(id, v, info);
}

Resultado OperacionesVehiculos::obtenerPorPlaca(const char* placa, Vehiculo &v, InfoError &info) {
    limpiarInfo(info);
    char buscada[10];
    Formatos::copiarTexto(buscada, 10, placa);
    Formatos::aMayusculas(buscada);
    Resultado r = buscarActivoPorPlaca(buscada, v);
    if (r == ERR_VEHICULO_NO_EXISTE) Formatos::copiarTexto(info.texto, 100, buscada);
    return r;
}

Resultado OperacionesVehiculos::buscarPorPropietario(const char* subcadena, Vehiculo resultados[],
                                                     int &cantidad, bool &hayMas, InfoError &info) {
    limpiarInfo(info);
    cantidad = 0;
    hayMas = false;
    return GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo &v) {
        if (v.estaEliminado()) return true;
        if (!Formatos::contieneIgnorandoMayusculas(v.getNombrePropietario(), subcadena)) return true;
        if (cantidad < MAX_RESULTADOS) {
            resultados[cantidad] = v;
            cantidad++;
            return true;
        }
        hayMas = true;
        return false;
    });
}

Resultado OperacionesVehiculos::listar(Vehiculo resultados[], int &cantidad, bool &hayMas, InfoError &info) {
    limpiarInfo(info);
    cantidad = 0;
    hayMas = false;
    return GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo &v) {
        if (v.estaEliminado()) return true;
        if (cantidad < MAX_RESULTADOS) {
            resultados[cantidad] = v;
            cantidad++;
            return true;
        }
        hayMas = true;
        return false;
    });
}

Resultado OperacionesVehiculos::actualizar(int id, const char* marca, const char* modelo, int anio,
                                           const char* nombrePropietario, const char* cedulaPropietario,
                                           const char* telefonoPropietario, InfoError &info) {
    limpiarInfo(info);
    Vehiculo v;
    Resultado r = cargarActivo(id, v, info);
    if (r != OK) return r;

    char cedulaMay[20];
    Formatos::copiarTexto(cedulaMay, 20, cedulaPropietario);
    Formatos::aMayusculas(cedulaMay);

    // Si algun setter rechaza el dato, no se escribe nada en el archivo
    r = aplicarDatos(v, marca, modelo, anio, nombrePropietario, cedulaMay, telefonoPropietario, info);
    if (r != OK) return r;
    return GestorArchivos::sobrescribir(RUTA_VEHICULOS, v);
}

Resultado OperacionesVehiculos::eliminar(int id, InfoError &info) {
    limpiarInfo(info);
    Vehiculo v;
    Resultado r = cargarActivo(id, v, info);
    if (r != OK) return r;

    int ordenes = 0;
    r = OperacionesOrdenes::contarDeVehiculo(id, ordenes);
    if (r != OK) return r;
    if (ordenes > 0) {
        Formatos::copiarTexto(info.texto, 100, v.getPlaca());
        info.cantidad = ordenes;
        return ERR_VEHICULO_CON_ORDENES;
    }
    return GestorArchivos::marcarEliminado<Vehiculo>(RUTA_VEHICULOS, id);
}
