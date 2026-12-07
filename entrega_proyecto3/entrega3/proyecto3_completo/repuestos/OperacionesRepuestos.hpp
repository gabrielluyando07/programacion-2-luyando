#ifndef OPERACIONESREPUESTOS_HPP
#define OPERACIONESREPUESTOS_HPP

#include "utilidades/Resultado.hpp"

class Repuesto;

// Reglas de negocio de los repuestos (codigo unico entre activos, no eliminar si esta en una orden...).
// No usa cin/cout.
class OperacionesRepuestos {
public:
    OperacionesRepuestos() = delete;

    static Resultado registrar(const char* codigo, const char* nombre, const char* marca, float precio,
                               int stock, int stockMinimo, Repuesto &creado, InfoError &info);

    static Resultado obtenerPorID(int id, Repuesto &rep, InfoError &info);
    static Resultado obtenerPorCodigo(const char* codigo, Repuesto &rep, InfoError &info);
    static Resultado buscarPorNombre(const char* subcadena, Repuesto resultados[],
                                     int &cantidad, bool &hayMas, InfoError &info);
    static Resultado listar(Repuesto resultados[], int &cantidad, bool &hayMas, InfoError &info);

    static Resultado registrarEntrada(int id, int cantidad, Repuesto &rep, InfoError &info);
    static Resultado cambiarPrecio(int id, float nuevoPrecio, Repuesto &rep, InfoError &info);

    // Borrado logico. Se rechaza si el repuesto aparece en el detalle de alguna orden.
    static Resultado eliminar(int id, InfoError &info);

    // Lee un repuesto por ID y verifica que exista y este activo (lo usan otros modulos)
    static Resultado cargarActivo(int id, Repuesto &rep, InfoError &info);
};

#endif
