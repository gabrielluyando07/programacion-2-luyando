#include "ordenes/OrdenServicio.hpp"

#include <cstring>
#include "utilidades/Formatos.hpp"

OrdenServicio::OrdenServicio() {
    memset(static_cast<void*>(this), 0, sizeof(OrdenServicio));
}

OrdenServicio::OrdenServicio(int nuevoIdVehiculo, int nuevoIdMecanico, const char* falla, int km) {
    memset(static_cast<void*>(this), 0, sizeof(OrdenServicio));
    idVehiculo = nuevoIdVehiculo;
    idMecanico = nuevoIdMecanico;
    Formatos::fechaHoy(fechaApertura);
    Formatos::copiarTexto(estado, 12, ESTADO_ABIERTA);
    Formatos::copiarTexto(descripcionFalla, 200, falla);
    kilometrajeIngreso = km;
    manoObra = 0;
    numLineas = 0;
}

int         OrdenServicio::getId() const                 { return id; }
int         OrdenServicio::getIdVehiculo() const         { return idVehiculo; }
int         OrdenServicio::getIdMecanico() const         { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const      { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const        { return fechaCierre; }
const char* OrdenServicio::getEstado() const             { return estado; }
const char* OrdenServicio::getDescripcionFalla() const   { return descripcionFalla; }
int         OrdenServicio::getKilometrajeIngreso() const { return kilometrajeIngreso; }
float       OrdenServicio::getManoObra() const           { return manoObra; }
int         OrdenServicio::getNumLineas() const          { return numLineas; }
bool        OrdenServicio::estaEliminado() const         { return eliminado; }
time_t      OrdenServicio::getFechaCreacion() const      { return fechaCreacion; }
time_t      OrdenServicio::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

const LineaDetalle& OrdenServicio::getLinea(int posicion) const {
    return lineas[posicion];
}

bool OrdenServicio::estaAbierta() const {
    return strcmp(estado, ESTADO_ABIERTA) == 0;
}

bool OrdenServicio::estaCerrada() const {
    return strcmp(estado, ESTADO_CERRADA) == 0;
}

bool OrdenServicio::setManoObra(float valor) {
    if (valor < 0) return false;
    manoObra = valor;
    return true;
}

// ---- Reglas de las lineas del detalle ----

int OrdenServicio::buscarLinea(int idRepuesto) const {
    for (int i = 0; i < numLineas && i < MAX_LINEAS; i++) {
        if (lineas[i].getIdRepuesto() == idRepuesto) return i;
    }
    return -1;
}

Resultado OrdenServicio::agregarLinea(int idRepuesto, int cantidad, float precioActual) {
    if (!LineaDetalle::cantidadValida(cantidad)) return ERR_CANTIDAD_INVALIDA;

    int pos = buscarLinea(idRepuesto);
    if (pos >= 0) {
        lineas[pos].sumarCantidad(cantidad);   // ya estaba: se acumula y queda su precio historico
        return OK;
    }
    if (numLineas >= MAX_LINEAS) return ERR_LIMITE_LINEAS;
    lineas[numLineas] = LineaDetalle(idRepuesto, cantidad, precioActual);
    numLineas++;
    return OK;
}

Resultado OrdenServicio::quitarLinea(int idRepuesto) {
    int pos = buscarLinea(idRepuesto);
    if (pos == -1) return ERR_LINEA_NO_EXISTE;

    for (int i = pos; i < numLineas - 1; i++) {
        lineas[i] = lineas[i + 1];
    }
    lineas[numLineas - 1] = LineaDetalle();
    numLineas--;
    return OK;
}

float OrdenServicio::totalRepuestos() const {
    float total = 0;
    for (int i = 0; i < numLineas && i < MAX_LINEAS; i++) {
        total += lineas[i].subtotal();
    }
    return total;
}

float OrdenServicio::total() const {
    return manoObra + totalRepuestos();
}

// ---- Cambios de estado ----

Resultado OrdenServicio::cerrar(float nuevaManoObra) {
    if (!estaAbierta()) return ERR_ESTADO_INCORRECTO;
    if (nuevaManoObra < 0) return ERR_MANO_OBRA_INVALIDA;
    if (numLineas == 0 && nuevaManoObra <= 0) return ERR_ORDEN_VACIA;

    setManoObra(nuevaManoObra);
    Formatos::copiarTexto(estado, 12, ESTADO_CERRADA);
    Formatos::fechaHoy(fechaCierre);
    return OK;
}

Resultado OrdenServicio::anular() {
    if (!estaAbierta() && !estaCerrada()) return ERR_ESTADO_INCORRECTO;
    Formatos::copiarTexto(estado, 12, ESTADO_ANULADA);
    return OK;
}

// ---- Interfaz minima para GestorArchivos ----

void OrdenServicio::inicializarRegistro(int nuevoId) {
    id = nuevoId;
    eliminado = false;
    fechaCreacion = time(nullptr);
    fechaUltimaModificacion = fechaCreacion;
}

void OrdenServicio::actualizarFechaModificacion() {
    fechaUltimaModificacion = time(nullptr);
}

void OrdenServicio::marcarEliminado() {
    eliminado = true;
}

size_t OrdenServicio::tamano() {
    return sizeof(OrdenServicio);
}
