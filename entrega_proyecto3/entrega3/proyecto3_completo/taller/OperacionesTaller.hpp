#ifndef OPERACIONESTALLER_HPP
#define OPERACIONESTALLER_HPP

#include "utilidades/Resultado.hpp"

class Taller;

// Operaciones de negocio del taller (no usa cin/cout ni calcula posiciones en archivos)
class OperacionesTaller {
public:
    OperacionesTaller() = delete;

    // Crea la carpeta datos/ y los archivos que no existan (cada uno con su header)
    static Resultado iniciarSistema();

    static bool tallerRegistrado();
    static Resultado registrar(const char* nombre, const char* rif, const char* direccion,
                               const char* telefono, Taller &registrado, InfoError &info);
    static Resultado obtener(Taller &t);
};

#endif
