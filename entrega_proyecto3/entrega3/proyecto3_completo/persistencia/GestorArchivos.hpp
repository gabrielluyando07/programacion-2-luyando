#ifndef GESTORARCHIVOS_HPP
#define GESTORARCHIVOS_HPP

#include <fstream>
#include <type_traits>
#include "persistencia/ArchivoHeader.hpp"
#include "utilidades/Resultado.hpp"

// Lee y escribe registros y headers en los archivos binarios.
// Cada operacion se escribe UNA sola vez, con templates, y sirve para cualquier entidad T.
// No conoce reglas de negocio (no sabe que es una placa ni una orden ABIERTA) y no usa cin/cout.
//
// Para poder usarse con GestorArchivos, la clase T debe tener (ver README_V3.md):
//     T();                                  constructor por defecto
//     int    getId() const;
//     bool   estaEliminado() const;
//     void   inicializarRegistro(int id);   asigna ID, eliminado = false y las fechas
//     void   actualizarFechaModificacion();
//     void   marcarEliminado();
//     static size_t tamano();               tamano en bytes del registro
//
// Los metodos template estan COMPLETOS en este .hpp porque el compilador necesita ver
// el codigo para generar la version de cada tipo (Vehiculo, Repuesto, ...).
class GestorArchivos {
private:
    static long ultimaPosicion;
    static char rutaError[200];
    static Resultado errorArchivo(const char* ruta);

public:
    GestorArchivos() = delete;

    // ---- Datos para mensajes de depuracion y de error (la Interfaz los muestra) ----
    static long        ultimaPosicionLeida();
    static const char* rutaConError();

    // ---- Operaciones de header (sirven para cualquier archivo de entidades) ----
    static bool inicializarArchivo(const char* ruta);          // lo crea con su header si no existe
    static bool leerHeader(const char* ruta, ArchivoHeader &h);
    static bool escribirHeader(const char* ruta, const ArchivoHeader &h);

    // ---- Archivos y carpetas ----
    static bool crearCarpeta(const char* ruta);
    static bool copiarArchivo(const char* origen, const char* destino);

    // ---- Operaciones de registro ----

    // Ubicacion por CALCULO (acceso directo): header + (id - 1) * tamano del registro
    template <typename T>
    static long posicionDeID(int id) {
        return (long)sizeof(ArchivoHeader) + (long)(id - 1) * (long)T::tamano();
    }

    // 1. GUARDAR: escribe el registro al final y actualiza el header. Al volver, x tiene su ID.
    template <typename T>
    static Resultado guardar(const char* ruta, T &x) {
        static_assert(std::is_trivially_copyable<T>::value, "Solo se guardan clases que se copian byte a byte");
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ERR_ARCHIVO;
        if (h.proximoID != h.cantidadRegistros + 1) return ERR_ARCHIVO_CORRUPTO;

        x.inicializarRegistro(h.proximoID);

        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo) return errorArchivo(ruta);
        archivo.seekp(posicionDeID<T>(x.getId()));
        archivo.write(reinterpret_cast<const char*>(&x), T::tamano());
        if (!archivo) return errorArchivo(ruta);
        archivo.close();

        h.cantidadRegistros++;
        h.registrosActivos++;
        h.proximoID++;
        if (!escribirHeader(ruta, h)) return ERR_ARCHIVO;
        return OK;
    }

    // 2. LEER POR ID: calcula la posicion y lee SOLO ese registro (activo o eliminado)
    template <typename T>
    static Resultado leerPorID(const char* ruta, int id, T &x) {
        static_assert(std::is_trivially_copyable<T>::value, "Solo se leen clases que se copian byte a byte");
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo) return errorArchivo(ruta);
        ArchivoHeader h;
        archivo.read(reinterpret_cast<char*>(&h), sizeof(h));
        if (!archivo) return errorArchivo(ruta);
        if (id < 1 || id > h.cantidadRegistros) return ERR_NO_EXISTE;

        ultimaPosicion = posicionDeID<T>(id);
        archivo.seekg(ultimaPosicion);
        archivo.read(reinterpret_cast<char*>(&x), T::tamano());
        if (!archivo) return errorArchivo(ruta);
        return OK;
    }

    // 3. SOBRESCRIBIR: escribe el registro en su posicion original
    template <typename T>
    static Resultado sobrescribir(const char* ruta, T &x) {
        static_assert(std::is_trivially_copyable<T>::value, "Solo se guardan clases que se copian byte a byte");
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ERR_ARCHIVO;
        if (x.getId() < 1 || x.getId() > h.cantidadRegistros) return ERR_NO_EXISTE;

        x.actualizarFechaModificacion();
        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo) return errorArchivo(ruta);
        archivo.seekp(posicionDeID<T>(x.getId()));
        archivo.write(reinterpret_cast<const char*>(&x), T::tamano());
        if (!archivo) return errorArchivo(ruta);
        return OK;
    }

    // 4. MARCAR COMO ELIMINADO (borrado logico): el registro NO se mueve ni se borra
    template <typename T>
    static Resultado marcarEliminado(const char* ruta, int id) {
        T x;
        Resultado r = leerPorID(ruta, id, x);
        if (r != OK) return r;
        if (x.estaEliminado()) return ERR_ELIMINADO;

        x.marcarEliminado();
        r = sobrescribir(ruta, x);
        if (r != OK) return r;

        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ERR_ARCHIVO;
        h.registrosActivos--;
        if (!escribirHeader(ruta, h)) return ERR_ARCHIVO;
        return OK;
    }

    // 5. CONTAR ACTIVOS: se lee del header, sin recorrer el archivo
    static Resultado contarActivos(const char* ruta, int &cantidad);

    // ---- Recorrido generico ----
    // Lee los registros uno por uno (solo uno en memoria a la vez) y llama a 'visitar' con cada uno.
    // 'visitar' devuelve true para seguir con el siguiente o false para parar.
    // Asi las busquedas por otros campos (placa, codigo, nombre...) no repiten la lectura secuencial.
    template <typename T, typename Visitante>
    static Resultado recorrer(const char* ruta, Visitante visitar) {
        static_assert(std::is_trivially_copyable<T>::value, "Solo se leen clases que se copian byte a byte");
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ERR_ARCHIVO;
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo) return errorArchivo(ruta);
        archivo.seekg(sizeof(ArchivoHeader));
        for (int i = 1; i <= h.cantidadRegistros; i++) {
            T x;
            archivo.read(reinterpret_cast<char*>(&x), T::tamano());
            if (!archivo) return errorArchivo(ruta);
            if (!visitar(x)) break;
        }
        return OK;
    }

    // Cuantos registros completos hay REALMENTE segun el tamano del archivo (no mira el header).
    // 'sobrante' = bytes que no alcanzan a formar un registro.
    template <typename T>
    static bool contarRegistrosReales(const char* ruta, int &cantidad, long &sobrante) {
        std::ifstream archivo(ruta, std::ios::binary | std::ios::ate);
        if (!archivo) {
            errorArchivo(ruta);
            return false;
        }
        long tamano = (long)archivo.tellg();
        long util = tamano - (long)sizeof(ArchivoHeader);
        if (util < 0) util = 0;
        cantidad = (int)(util / (long)T::tamano());
        sobrante = util % (long)T::tamano();
        return true;
    }

    // ---- Archivo de un unico registro, SIN header (taller.bin) ----
    template <typename T>
    static bool existeUnico(const char* ruta) {
        std::ifstream archivo(ruta, std::ios::binary | std::ios::ate);
        if (!archivo) return false;
        return (long)archivo.tellg() >= (long)T::tamano();
    }

    template <typename T>
    static Resultado guardarUnico(const char* ruta, const T &x) {
        static_assert(std::is_trivially_copyable<T>::value, "Solo se guardan clases que se copian byte a byte");
        std::ofstream archivo(ruta, std::ios::binary);
        if (!archivo) return errorArchivo(ruta);
        archivo.write(reinterpret_cast<const char*>(&x), T::tamano());
        if (!archivo) return errorArchivo(ruta);
        return OK;
    }

    template <typename T>
    static Resultado leerUnico(const char* ruta, T &x) {
        static_assert(std::is_trivially_copyable<T>::value, "Solo se leen clases que se copian byte a byte");
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo) return errorArchivo(ruta);
        archivo.read(reinterpret_cast<char*>(&x), T::tamano());
        if (!archivo) return errorArchivo(ruta);
        return OK;
    }
};

#endif
