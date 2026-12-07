#ifndef OPERACIONESVEHICULOS_HPP
#define OPERACIONESVEHICULOS_HPP

#include "utilidades/Resultado.hpp"

class Vehiculo;

// Reglas de negocio de los vehiculos: las que involucran a OTROS registros
// (placa unica entre activos, no eliminar si tiene ordenes...). No usa cin/cout.
class OperacionesVehiculos {
public:
    OperacionesVehiculos() = delete;

    static Resultado agregar(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
                             const char* nombrePropietario, const char* cedulaPropietario,
                             const char* telefonoPropietario, Vehiculo &creado, InfoError &info);

    static Resultado obtenerPorID(int id, Vehiculo &v, InfoError &info);
    static Resultado obtenerPorPlaca(const char* placa, Vehiculo &v, InfoError &info);

    static Resultado buscarPorPropietario(const char* subcadena, Vehiculo resultados[],
                                          int &cantidad, bool &hayMas, InfoError &info);
    static Resultado listar(Vehiculo resultados[], int &cantidad, bool &hayMas, InfoError &info);

    // Cambia marca, modelo, anio y datos del propietario (no la placa ni el kilometraje)
    static Resultado actualizar(int id, const char* marca, const char* modelo, int anio,
                                const char* nombrePropietario, const char* cedulaPropietario,
                                const char* telefonoPropietario, InfoError &info);

    // Borrado logico. Se rechaza si el vehiculo tiene ordenes (en cualquier estado).
    static Resultado eliminar(int id, InfoError &info);

    // Lee un vehiculo por ID y verifica que exista y este activo (lo usan otros modulos)
    static Resultado cargarActivo(int id, Vehiculo &v, InfoError &info);
};

#endif
