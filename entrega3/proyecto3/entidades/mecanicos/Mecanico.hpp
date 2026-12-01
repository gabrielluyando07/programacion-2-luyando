#ifndef MECANICO_HPP
#define MECANICO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>

// Un mecanico del taller. Se guarda byte a byte en mecanicos.bin.
class Mecanico {
private:
    int    id;
    char   nombre[100];
    char   cedula[20];
    char   especialidad[20];
    char   fechaIngreso[11];

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    static constexpr int CANTIDAD_ESPECIALIDADES = 5;
    static constexpr const char* ESPECIALIDADES[CANTIDAD_ESPECIALIDADES] = {
        "MOTOR", "FRENOS", "ELECTRICIDAD", "SUSPENSION", "GENERAL"
    };
    static bool especialidadValida(const char* valor);

    Mecanico();
    Mecanico(const char* nombre, const char* cedula);   // el nombre y la cedula identifican al mecanico

    int         getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    bool setEspecialidad(const char* valor);
    bool setFechaIngreso(const char* valor);

    bool estaCompleto() const;

    // Interfaz minima que exige GestorArchivos
    void inicializarRegistro(int nuevoId);
    void actualizarFechaModificacion();
    void marcarEliminado();
    static size_t tamano();
};

static_assert(sizeof(Mecanico) == 176, "Mecanico debe medir 176 bytes (igual que el struct del Proyecto 2)");
static_assert(std::is_trivially_copyable<Mecanico>::value, "Mecanico debe poder escribirse byte a byte");

#endif
