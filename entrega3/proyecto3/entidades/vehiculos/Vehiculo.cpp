#include "vehiculos/Vehiculo.hpp"

#include <cstring>
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

bool Vehiculo::anioValido(int valor) {
    return Validaciones::enRango(valor, ANIO_MINIMO, ANIO_MAXIMO);
}

Vehiculo::Vehiculo() {
    // Todos los bytes en cero (incluido el relleno) para no guardar basura en el archivo
    memset(static_cast<void*>(this), 0, sizeof(Vehiculo));
}

Vehiculo::Vehiculo(const char* nuevaPlaca) {
    memset(static_cast<void*>(this), 0, sizeof(Vehiculo));
    Formatos::copiarTexto(placa, 10, nuevaPlaca);
}

int         Vehiculo::getId() const                  { return id; }
const char* Vehiculo::getPlaca() const               { return placa; }
const char* Vehiculo::getMarca() const               { return marca; }
const char* Vehiculo::getModelo() const              { return modelo; }
int         Vehiculo::getAnio() const                { return anio; }
int         Vehiculo::getKilometraje() const         { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const   { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const   { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
bool        Vehiculo::estaEliminado() const          { return eliminado; }
time_t      Vehiculo::getFechaCreacion() const       { return fechaCreacion; }
time_t      Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Vehiculo::setMarca(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(marca, 50, valor);
    return true;
}

bool Vehiculo::setModelo(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(modelo, 50, valor);
    return true;
}

bool Vehiculo::setAnio(int valor) {
    if (!anioValido(valor)) return false;
    anio = valor;
    return true;
}

bool Vehiculo::setKilometraje(int valor) {
    if (valor < 0) return false;
    kilometraje = valor;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(nombrePropietario, 100, valor);
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* valor) {
    if (!Validaciones::esCedulaValida(valor)) return false;
    Formatos::copiarTexto(cedulaPropietario, 20, valor);
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* valor) {
    if (Validaciones::textoVacio(valor)) return false;
    Formatos::copiarTexto(telefonoPropietario, 20, valor);
    return true;
}

bool Vehiculo::estaCompleto() const {
    return Validaciones::esPlacaValida(placa)
        && !Validaciones::textoVacio(marca)
        && !Validaciones::textoVacio(modelo)
        && anioValido(anio)
        && kilometraje >= 0
        && !Validaciones::textoVacio(nombrePropietario)
        && Validaciones::esCedulaValida(cedulaPropietario)
        && !Validaciones::textoVacio(telefonoPropietario);
}

// ---- Interfaz minima para GestorArchivos ----

void Vehiculo::inicializarRegistro(int nuevoId) {
    id = nuevoId;
    eliminado = false;
    fechaCreacion = time(nullptr);
    fechaUltimaModificacion = fechaCreacion;
}

void Vehiculo::actualizarFechaModificacion() {
    fechaUltimaModificacion = time(nullptr);
}

void Vehiculo::marcarEliminado() {
    eliminado = true;
}

size_t Vehiculo::tamano() {
    return sizeof(Vehiculo);
}
