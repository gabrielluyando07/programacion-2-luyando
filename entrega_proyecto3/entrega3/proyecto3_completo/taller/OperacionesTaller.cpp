#include "taller/OperacionesTaller.hpp"

#include "taller/Taller.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"

Resultado OperacionesTaller::iniciarSistema() {
    if (!GestorArchivos::crearCarpeta(CARPETA_DATOS)) return ERR_ARCHIVO;
    if (!GestorArchivos::inicializarArchivo(RUTA_VEHICULOS)) return ERR_ARCHIVO;
    if (!GestorArchivos::inicializarArchivo(RUTA_MECANICOS)) return ERR_ARCHIVO;
    if (!GestorArchivos::inicializarArchivo(RUTA_REPUESTOS)) return ERR_ARCHIVO;
    if (!GestorArchivos::inicializarArchivo(RUTA_ORDENES)) return ERR_ARCHIVO;
    return OK;
}

bool OperacionesTaller::tallerRegistrado() {
    return GestorArchivos::existeUnico<Taller>(RUTA_TALLER);
}

Resultado OperacionesTaller::registrar(const char* nombre, const char* rif, const char* direccion,
                                       const char* telefono, Taller &registrado, InfoError &info) {
    limpiarInfo(info);
    Taller t;
    if (!t.setNombre(nombre)) return campoVacio("nombre del taller", info);
    if (!t.setRif(rif)) return campoVacio("RIF", info);
    if (!t.setDireccion(direccion)) return campoVacio("direccion", info);
    if (!t.setTelefono(telefono)) return campoVacio("telefono", info);

    t.registrarFechas();
    Resultado r = GestorArchivos::guardarUnico(RUTA_TALLER, t);
    if (r == OK) registrado = t;
    return r;
}

Resultado OperacionesTaller::obtener(Taller &t) {
    return GestorArchivos::leerUnico(RUTA_TALLER, t);
}
