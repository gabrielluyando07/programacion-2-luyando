#include "mecanicos/Mecanico.hpp"

#include <cstring>
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

bool Mecanico::especialidadValida(const char* valor) {
    for (int i = 0; i < CANTIDAD_ESPECIALIDADES; i++) {
        if (strcmp(valor, ESPECIALIDADES[i]) == 0) return true;
    }
    return false;
}

Mecanico::Mecanico() {
    memset(static_cast<void*>(this), 0, sizeof(Mecanico));
}

Mecanico::Mecanico(const char* nuevoNombre, const char* nuevaCedula) {
    memset(static_cast<void*>(this), 0, sizeof(Mecanico));
    Formatos::copiarTexto(nombre, 100, nuevoNombre);
    Formatos::copiarTexto(cedula, 20, nuevaCedula);
}

int         Mecanico::getId() const            { return id; }
const char* Mecanico::getNombre() const        { return nombre; }
const char* Mecanico::getCedula() const        { return cedula; }
const char* Mecanico::getEspecialidad() const  { return especialidad; }
const char* Mecanico::getFechaIngreso() const  { return fechaIngreso; }
bool        Mecanico::estaEliminado() const    { return eliminado; }
time_t      Mecanico::getFechaCreacion() const { return fechaCreacion; }
time_t      Mecanico::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Mecanico::setEspecialidad(const char* valor) {
    if (!especialidadValida(valor)) return false;
    Formatos::copiarTexto(especialidad, 20, valor);
    return true;
}

bool Mecanico::setFechaIngreso(const char* valor) {
    if (!Validaciones::esFechaValida(valor)) return false;
    Formatos::copiarTexto(fechaIngreso, 11, valor);
    return true;
}

bool Mecanico::estaCompleto() const {
    return !Validaciones::textoVacio(nombre)
        && Validaciones::esCedulaValida(cedula)
        && especialidadValida(especialidad)
        && Validaciones::esFechaValida(fechaIngreso);
}

void Mecanico::inicializarRegistro(int nuevoId) {
    id = nuevoId;
    eliminado = false;
    fechaCreacion = time(nullptr);
    fechaUltimaModificacion = fechaCreacion;
}

void Mecanico::actualizarFechaModificacion() {
    fechaUltimaModificacion = time(nullptr);
}

void Mecanico::marcarEliminado() {
    eliminado = true;
}

size_t Mecanico::tamano() {
    return sizeof(Mecanico);
}
