#ifndef OPERACIONESMECANICOS_HPP
#define OPERACIONESMECANICOS_HPP

#include "mecanicos/Mecanico.hpp"
#include "utilidades/Resultado.hpp"

// Un mecanico junto con cuantas ordenes ABIERTAS tiene (solo para mostrar listados)
struct MecanicoVista {
    Mecanico mecanico;
    int      ordenesAbiertas;
};

// Reglas de negocio de los mecanicos (cedula unica entre activos, baja, etc.). No usa cin/cout.
class OperacionesMecanicos {
public:
    OperacionesMecanicos() = delete;

    static Resultado registrar(const char* nombre, const char* cedula, const char* especialidad,
                               const char* fechaIngreso, Mecanico &creado, InfoError &info);

    // Devuelve el mecanico aunque este dado de baja (sus ordenes viejas lo siguen mostrando)
    static Resultado obtenerPorID(int id, Mecanico &m, InfoError &info);

    // Lista todos los mecanicos (activos y de baja) con sus ordenes abiertas
    static Resultado listar(MecanicoVista resultados[], int &cantidad, bool &hayMas, InfoError &info);

    // Baja logica. Se rechaza si tiene ordenes ABIERTAS.
    static Resultado darDeBaja(int id, InfoError &info);

    // Lee un mecanico por ID y verifica que exista y este activo (lo usan otros modulos)
    static Resultado cargarActivo(int id, Mecanico &m, InfoError &info);
};

#endif
