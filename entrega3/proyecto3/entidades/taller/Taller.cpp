#include "taller/Taller.hpp"

#include <cstring>
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

Taller::Taller() {
    memset(static_cast<void*>(this), 0, sizeof(Taller));
}

Taller::Taller(const char* nuevoNombre, const char* nuevoRif, const char* nuevaDireccion, const char* nuevoTelefono) {
    memset(static_cast<void*>(this), 0, sizeof(Taller));
    Formatos::copiarTexto(nombre, 100, nuevoNombre);
    Formatos::copiarTexto(rif, 20, nuevoRif);
    Formatos::copiarTexto(direccion, 200, nuevaDireccion);
    Formatos::copiarTexto(telefono, 20, nuevoTelefono);
}

const char* Taller::getNombre() const    { return nombre; }
const char* Taller::getRif() const       { return rif; }
const char* Taller::getDireccion() const { return direccion; }
const char* Taller::getTelefono() const  { return telefono; }
time_t Taller::getFechaCreacion() const  { return fechaCreacion; }
time_t Taller::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Taller::setNombre(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(nombre, 100, valor);
    return true;
}

bool Taller::setRif(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(rif, 20, valor);
    return true;
}

bool Taller::setDireccion(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(direccion, 200, valor);
    return true;
}

bool Taller::setTelefono(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(telefono, 20, valor);
    return true;
}

bool Taller::estaCompleto() const {
    return !Validaciones::textoVacio(nombre)
        && !Validaciones::textoVacio(rif)
        && !Validaciones::textoVacio(direccion)
        && !Validaciones::textoVacio(telefono);
}

void Taller::registrarFechas() {
    fechaCreacion = time(nullptr);
    fechaUltimaModificacion = fechaCreacion;
}

size_t Taller::tamano() {
    return sizeof(Taller);
}
