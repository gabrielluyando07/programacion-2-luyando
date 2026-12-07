#include "repuestos/Repuesto.hpp"

#include <cstring>
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

Repuesto::Repuesto() {
    memset(static_cast<void*>(this), 0, sizeof(Repuesto));
}

Repuesto::Repuesto(const char* nuevoCodigo, const char* nuevoNombre) {
    memset(static_cast<void*>(this), 0, sizeof(Repuesto));
    Formatos::copiarTexto(codigo, 20, nuevoCodigo);
    Formatos::copiarTexto(nombre, 100, nuevoNombre);
}

int         Repuesto::getId() const            { return id; }
const char* Repuesto::getCodigo() const        { return codigo; }
const char* Repuesto::getNombre() const        { return nombre; }
const char* Repuesto::getMarca() const         { return marca; }
float       Repuesto::getPrecio() const        { return precio; }
int         Repuesto::getStock() const         { return stock; }
int         Repuesto::getStockMinimo() const   { return stockMinimo; }
bool        Repuesto::estaEliminado() const    { return eliminado; }
time_t      Repuesto::getFechaCreacion() const { return fechaCreacion; }
time_t      Repuesto::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Repuesto::setMarca(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(marca, 50, valor);
    return true;
}

bool Repuesto::setPrecio(float valor) {
    if (valor <= 0) return false;
    precio = valor;
    return true;
}

bool Repuesto::setStock(int valor) {
    if (valor < 0) return false;
    stock = valor;
    return true;
}

bool Repuesto::setStockMinimo(int valor) {
    if (valor < 0) return false;
    stockMinimo = valor;
    return true;
}

bool Repuesto::agregarStock(int cantidad) {
    if (cantidad <= 0) return false;
    stock += cantidad;
    return true;
}

bool Repuesto::descontarStock(int cantidad) {
    if (cantidad <= 0 || cantidad > stock) return false;
    stock -= cantidad;
    return true;
}

bool Repuesto::estaBajoStock() const {
    return stock <= stockMinimo;
}

bool Repuesto::estaCompleto() const {
    return !Validaciones::textoVacio(codigo)
        && !Validaciones::textoVacio(nombre)
        && !Validaciones::textoVacio(marca)
        && precio > 0
        && stock >= 0
        && stockMinimo >= 0;
}

void Repuesto::inicializarRegistro(int nuevoId) {
    id = nuevoId;
    eliminado = false;
    fechaCreacion = time(nullptr);
    fechaUltimaModificacion = fechaCreacion;
}

void Repuesto::actualizarFechaModificacion() {
    fechaUltimaModificacion = time(nullptr);
}

void Repuesto::marcarEliminado() {
    eliminado = true;
}

size_t Repuesto::tamano() {
    return sizeof(Repuesto);
}
