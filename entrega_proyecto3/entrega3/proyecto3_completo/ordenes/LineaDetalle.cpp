#include "ordenes/LineaDetalle.hpp"

LineaDetalle::LineaDetalle() : idRepuesto(0), cantidad(0), precioUnitario(0) {
}

LineaDetalle::LineaDetalle(int nuevoIdRepuesto, int nuevaCantidad, float nuevoPrecio)
    : idRepuesto(nuevoIdRepuesto), cantidad(nuevaCantidad), precioUnitario(nuevoPrecio) {
}

bool LineaDetalle::cantidadValida(int valor) {
    return valor > 0;
}

int   LineaDetalle::getIdRepuesto() const     { return idRepuesto; }
int   LineaDetalle::getCantidad() const       { return cantidad; }
float LineaDetalle::getPrecioUnitario() const { return precioUnitario; }

float LineaDetalle::subtotal() const {
    return cantidad * precioUnitario;
}

bool LineaDetalle::setCantidad(int valor) {
    if (!cantidadValida(valor)) return false;
    cantidad = valor;
    return true;
}

bool LineaDetalle::sumarCantidad(int valor) {
    if (!cantidadValida(valor)) return false;
    cantidad += valor;
    return true;
}

size_t LineaDetalle::tamano() {
    return sizeof(LineaDetalle);
}
