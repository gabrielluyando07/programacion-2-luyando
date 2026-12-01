#ifndef RESULTADO_HPP
#define RESULTADO_HPP

#include <cstring>
#include "utilidades/Formatos.hpp"

// Todas las operaciones del sistema devuelven un Resultado:
// OK si salio bien, o el motivo exacto por el que fallo.
enum Resultado {
    OK = 0,

    // --- Errores de archivo ---
    ERR_ARCHIVO,
    ERR_ARCHIVO_CORRUPTO,
    ERR_NO_EXISTE,
    ERR_ELIMINADO,

    // --- Errores de validacion de datos ---
    ERR_CAMPO_VACIO,
    ERR_PLACA_INVALIDA,
    ERR_PLACA_DUPLICADA,
    ERR_ANIO_INVALIDO,
    ERR_KM_INVALIDO,
    ERR_CEDULA_INVALIDA,
    ERR_CEDULA_DUPLICADA,
    ERR_ESPECIALIDAD_INVALIDA,
    ERR_FECHA_INVALIDA,
    ERR_CODIGO_DUPLICADO,
    ERR_PRECIO_INVALIDO,
    ERR_STOCK_INVALIDO,
    ERR_STOCK_MINIMO_INVALIDO,
    ERR_CANTIDAD_INVALIDA,
    ERR_MANO_OBRA_INVALIDA,

    // --- La entidad pedida no existe / esta eliminada ---
    ERR_VEHICULO_NO_EXISTE,
    ERR_VEHICULO_ELIMINADO,
    ERR_MECANICO_NO_EXISTE,
    ERR_MECANICO_ELIMINADO,
    ERR_REPUESTO_NO_EXISTE,
    ERR_REPUESTO_ELIMINADO,
    ERR_ORDEN_NO_EXISTE,

    // --- Reglas de negocio ---
    ERR_VEHICULO_CON_ORDENES,
    ERR_MECANICO_CON_ABIERTAS,
    ERR_REPUESTO_EN_USO,
    ERR_VEHICULO_YA_TIENE_ABIERTA,
    ERR_MECANICO_LLENO,
    ERR_KM_MENOR,
    ERR_ESTADO_INCORRECTO,
    ERR_STOCK_INSUFICIENTE,
    ERR_LIMITE_LINEAS,
    ERR_LINEA_NO_EXISTE,
    ERR_ORDEN_VACIA
};

// Datos extra para armar el mensaje de error (los usa la Interfaz)
struct InfoError {
    int  idRelacionado;
    int  cantidad;
    int  solicitado;
    char texto[100];
};

inline void limpiarInfo(InfoError &info) {
    memset(&info, 0, sizeof(info));
}

// Error comun: un campo obligatorio llego vacio
inline Resultado campoVacio(const char* campo, InfoError &info) {
    Formatos::copiarTexto(info.texto, 100, campo);
    return ERR_CAMPO_VACIO;
}

#endif
