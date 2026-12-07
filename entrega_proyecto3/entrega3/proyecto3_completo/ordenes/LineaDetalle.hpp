#ifndef LINEADETALLE_HPP
#define LINEADETALLE_HPP

#include <cstddef>
#include <type_traits>

// Una linea del detalle de una orden: un repuesto, su cantidad y el precio que tenia al agregarlo.
// No se guarda en un archivo propio: viaja dentro del registro de OrdenServicio.
class LineaDetalle {
private:
    int   idRepuesto;
    int   cantidad;
    float precioUnitario;   // precio historico: no cambia aunque el repuesto cambie de precio

public:
    LineaDetalle();
    LineaDetalle(int idRepuesto, int cantidad, float precioUnitario);

    static bool cantidadValida(int valor);   // debe ser mayor que 0

    int   getIdRepuesto() const;
    int   getCantidad() const;
    float getPrecioUnitario() const;
    float subtotal() const;                  // cantidad * precio historico

    bool setCantidad(int valor);             // false (y no cambia nada) si no es mayor que 0
    bool sumarCantidad(int valor);           // igual que setCantidad pero acumulando

    static size_t tamano();
};

static_assert(sizeof(LineaDetalle) == 12, "LineaDetalle debe medir 12 bytes (igual que el struct del Proyecto 2)");
static_assert(std::is_trivially_copyable<LineaDetalle>::value, "LineaDetalle debe poder escribirse byte a byte");

#endif
