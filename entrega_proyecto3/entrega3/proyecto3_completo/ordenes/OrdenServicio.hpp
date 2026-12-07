#ifndef ORDENSERVICIO_HPP
#define ORDENSERVICIO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>
#include "ordenes/LineaDetalle.hpp"
#include "utilidades/Resultado.hpp"

// Una orden de servicio con su detalle. Se guarda byte a byte en ordenes.bin.
// Las lineas del detalle viven DENTRO del registro (arreglo fijo), asi que todas las ordenes
// miden lo mismo. Por eso las reglas de las lineas (acumular, quitar, limite, total) estan
// en esta clase y en ningun otro lugar (seccion 3.3 del enunciado).
class OrdenServicio {
public:
    static constexpr int MAX_LINEAS = 20;
    static constexpr const char* ESTADO_ABIERTA = "ABIERTA";
    static constexpr const char* ESTADO_CERRADA = "CERRADA";
    static constexpr const char* ESTADO_ANULADA = "ANULADA";

private:
    int    id;
    int    idVehiculo;
    int    idMecanico;
    char   fechaApertura[11];
    char   fechaCierre[11];
    char   estado[12];
    char   descripcionFalla[200];
    int    kilometrajeIngreso;
    float  manoObra;

    int          numLineas;
    LineaDetalle lineas[MAX_LINEAS];

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    OrdenServicio();
    // Orden nueva: estado ABIERTA, fecha de apertura de hoy, sin lineas y sin mano de obra
    OrdenServicio(int idVehiculo, int idMecanico, const char* descripcionFalla, int kilometrajeIngreso);

    // Getters
    int         getId() const;
    int         getIdVehiculo() const;
    int         getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const;
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int         getKilometrajeIngreso() const;
    float       getManoObra() const;
    int         getNumLineas() const;
    const LineaDetalle& getLinea(int posicion) const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    bool estaAbierta() const;
    bool estaCerrada() const;

    // Setter con validacion (false y no cambia nada si es negativa)
    bool setManoObra(float valor);

    // --- Reglas de las lineas del detalle ---
    int   buscarLinea(int idRepuesto) const;      // posicion de la linea (-1 si no esta)
    // Si el repuesto ya esta, acumula la cantidad (conserva su precio historico); si no, agrega una linea.
    // Devuelve OK, ERR_CANTIDAD_INVALIDA o ERR_LIMITE_LINEAS.
    Resultado agregarLinea(int idRepuesto, int cantidad, float precioActual);
    // Quita la linea completa (las demas suben una posicion). Devuelve OK o ERR_LINEA_NO_EXISTE.
    Resultado quitarLinea(int idRepuesto);
    float totalRepuestos() const;                 // suma de cantidad * precio historico
    float total() const;                          // mano de obra + repuestos (no se guarda: se calcula)

    // --- Cambios de estado ---
    // Devuelven OK o el motivo del rechazo (ERR_ESTADO_INCORRECTO, ERR_MANO_OBRA_INVALIDA, ERR_ORDEN_VACIA)
    Resultado cerrar(float manoObra);
    Resultado anular();

    // Interfaz minima que exige GestorArchivos
    void inicializarRegistro(int nuevoId);
    void actualizarFechaModificacion();
    void marcarEliminado();
    static size_t tamano();
};

static_assert(sizeof(OrdenServicio) == 520, "OrdenServicio debe medir 520 bytes (igual que el struct del Proyecto 2)");
static_assert(std::is_trivially_copyable<OrdenServicio>::value, "OrdenServicio debe poder escribirse byte a byte");

#endif
