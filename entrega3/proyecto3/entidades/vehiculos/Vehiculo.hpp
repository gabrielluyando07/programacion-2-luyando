#ifndef VEHICULO_HPP
#define VEHICULO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>

// Un vehiculo del taller. Se guarda byte a byte en vehiculos.bin.
// IMPORTANTE: los atributos tienen el MISMO orden y tipos que el struct del Proyecto 2,
// y la clase no tiene funciones virtuales ni destructor propio (si no, no se puede escribir con write()).
class Vehiculo {
private:
    int    id;
    char   placa[10];
    char   marca[50];
    char   modelo[50];
    int    anio;
    int    kilometraje;
    char   nombrePropietario[100];
    char   cedulaPropietario[20];
    char   telefonoPropietario[20];

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    static constexpr int ANIO_MINIMO = 1950;
    static constexpr int ANIO_MAXIMO = 2027;
    static bool anioValido(int valor);

    // Constructores
    Vehiculo();                          // objeto vacio: textos vacios, numeros en cero, eliminado = false
    explicit Vehiculo(const char* placa); // la placa identifica al vehiculo y no se puede cambiar despues

    // Getters
    int         getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int         getAnio() const;
    int         getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    // Setters con validacion: devuelven false y NO cambian nada si el valor no tiene sentido
    bool setMarca(const char* valor);
    bool setModelo(const char* valor);
    bool setAnio(int valor);
    bool setKilometraje(int valor);
    bool setNombrePropietario(const char* valor);
    bool setCedulaPropietario(const char* valor);
    bool setTelefonoPropietario(const char* valor);

    // Indica si tiene todos sus datos obligatorios y validos
    bool estaCompleto() const;

    // Interfaz minima que exige GestorArchivos (ver README_V3.md)
    void inicializarRegistro(int nuevoId);
    void actualizarFechaModificacion();
    void marcarEliminado();
    static size_t tamano();
};

static_assert(sizeof(Vehiculo) == 288, "Vehiculo debe medir 288 bytes (igual que el struct del Proyecto 2)");
static_assert(std::is_trivially_copyable<Vehiculo>::value, "Vehiculo debe poder escribirse byte a byte");

#endif
