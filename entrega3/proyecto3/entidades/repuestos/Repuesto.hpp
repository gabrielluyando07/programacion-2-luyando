#ifndef REPUESTO_HPP
#define REPUESTO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>

// Un repuesto del inventario. Se guarda byte a byte en repuestos.bin.
class Repuesto {
private:
    int    id;
    char   codigo[20];
    char   nombre[100];
    char   marca[50];
    float  precio;
    int    stock;
    int    stockMinimo;

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Repuesto();
    Repuesto(const char* codigo, const char* nombre);   // el codigo y el nombre identifican al repuesto

    int         getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float       getPrecio() const;
    int         getStock() const;
    int         getStockMinimo() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    // Setters con validacion: devuelven false y NO cambian nada si el valor no tiene sentido
    bool setMarca(const char* valor);
    bool setPrecio(float valor);          // debe ser mayor que 0
    bool setStock(int valor);             // debe ser mayor o igual a 0
    bool setStockMinimo(int valor);       // debe ser mayor o igual a 0

    // Movimientos de inventario (false si la cantidad no tiene sentido)
    bool agregarStock(int cantidad);      // cantidad > 0
    bool descontarStock(int cantidad);    // cantidad > 0 y no mayor que el stock actual

    bool estaBajoStock() const;
    bool estaCompleto() const;

    // Interfaz minima que exige GestorArchivos
    void inicializarRegistro(int nuevoId);
    void actualizarFechaModificacion();
    void marcarEliminado();
    static size_t tamano();
};

static_assert(sizeof(Repuesto) == 208, "Repuesto debe medir 208 bytes (igual que el struct del Proyecto 2)");
static_assert(std::is_trivially_copyable<Repuesto>::value, "Repuesto debe poder escribirse byte a byte");

#endif
