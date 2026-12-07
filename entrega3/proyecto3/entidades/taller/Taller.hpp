#ifndef TALLER_HPP
#define TALLER_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>

// Los datos del taller. Se guarda en taller.bin (un unico registro, sin header).
class Taller {
private:
    char   nombre[100];
    char   rif[20];
    char   direccion[200];
    char   telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Taller();
    Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);

    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    bool setNombre(const char* valor);
    bool setRif(const char* valor);
    bool setDireccion(const char* valor);
    bool setTelefono(const char* valor);

    bool estaCompleto() const;

    void registrarFechas();      // pone las fechas de creacion y de modificacion en este momento
    static size_t tamano();
};

static_assert(sizeof(Taller) == 360, "Taller debe medir 360 bytes (igual que el struct del Proyecto 2)");
static_assert(std::is_trivially_copyable<Taller>::value, "Taller debe poder escribirse byte a byte");

#endif
