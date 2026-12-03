#ifndef REPORTES_HPP
#define REPORTES_HPP

#include "ordenes/OperacionesOrdenes.hpp"
#include "utilidades/Resultado.hpp"

class Vehiculo;

struct RepuestoUso {
    char codigo[20];
    char nombre[100];
    int  unidades;
};

struct FacturacionMecanico {
    char  nombre[100];
    bool  dadoDeBaja;
    int   ordenesCerradas;
    float manoObra;
    float repuestos;
};

// Los tres reportes. Leen los archivos registro por registro (nunca los cargan completos).
// Solo cuentan las ordenes CERRADAS; no usa cin/cout.
class Reportes {
public:
    Reportes() = delete;

    // Reporte 1: todas las ordenes de un vehiculo (por placa) y el total facturado (solo CERRADAS)
    static Resultado historialVehiculo(const char* placa, Vehiculo &vehiculo, OrdenVista ordenes[],
                                       int &cantidad, bool &hayMas, float &totalFacturado, InfoError &info);

    // Reporte 2: los 10 repuestos mas usados en ordenes CERRADAS
    static Resultado repuestosMasUsados(RepuestoUso top[], int &cantidad, InfoError &info);

    // Reporte 3: por mecanico, cuantas ordenes cerro y cuanto facturo
    static Resultado facturacionMecanicos(FacturacionMecanico filas[], int &cantidad, bool &hayMas, InfoError &info);
};

#endif
