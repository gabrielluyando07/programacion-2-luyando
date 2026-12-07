#ifndef OPERACIONESORDENES_HPP
#define OPERACIONESORDENES_HPP

#include "ordenes/OrdenServicio.hpp"
#include "utilidades/Resultado.hpp"

// Una orden junto con los nombres de su vehiculo y su mecanico (solo para mostrar)
struct OrdenVista {
    OrdenServicio orden;
    char  placa[10];
    char  marca[50];
    char  modelo[50];
    int   anio;
    char  nombrePropietario[100];
    char  nombreMecanico[100];
    char  especialidad[20];
    bool  mecanicoDeBaja;
    float totalRepuestos;
    float total;
};

// Una linea del detalle con el codigo y el nombre del repuesto (solo para mostrar)
struct LineaVista {
    char  codigo[20];
    char  nombre[100];
    int   cantidad;
    float precioUnitario;
    float subtotal;
};

class Vehiculo;

// Operaciones de negocio de las ordenes. Las operaciones compuestas (abrir, agregar o quitar
// repuesto, anular) tocan varios archivos: primero VALIDAN TODO y solo despues ESCRIBEN.
// No usa cin/cout.
class OperacionesOrdenes {
public:
    OperacionesOrdenes() = delete;

    static constexpr int MAX_ABIERTAS_POR_MECANICO = 3;

    // ---- Operaciones ----
    // Escribe: orden nueva y luego el kilometraje del vehiculo
    static Resultado abrir(int idVehiculo, int idMecanico, const char* descripcion, int kilometraje,
                           OrdenServicio &creada, InfoError &info);
    // Escribe: la orden con la linea y luego el stock del repuesto
    static Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad, InfoError &info);
    // Escribe: el stock del repuesto y luego la orden sin la linea
    static Resultado quitarRepuesto(int idOrden, int idRepuesto, InfoError &info);
    static Resultado cerrar(int idOrden, float manoObra, InfoError &info);
    // Escribe: la orden ANULADA y luego el stock de cada linea
    static Resultado anular(int idOrden, InfoError &info);

    // ---- Consultas ----
    static Resultado obtenerDetalle(int idOrden, OrdenVista &vista, LineaVista lineas[], InfoError &info);
    // estado "" = todos; idVehiculo 0 = todos
    static Resultado listar(const char* estado, int idVehiculo, OrdenVista resultados[],
                            int &cantidad, bool &hayMas, InfoError &info);

    // ---- Consultas que usan los otros modulos ----
    static Resultado contarDeVehiculo(int idVehiculo, int &cantidad);
    static Resultado buscarAbiertaDeVehiculo(int idVehiculo, int &idOrden);       // idOrden = 0 si no hay
    static Resultado contarAbiertasDeMecanico(int idMecanico, int &cantidad);
    static Resultado buscarConRepuesto(int idRepuesto, int &idOrden);              // idOrden = 0 si ninguna

    // Arma la vista de una orden (lee vehiculo y mecanico, aunque esten eliminados)
    static void construirVista(const OrdenServicio &o, OrdenVista &vista);
};

#endif
