#ifndef RUTAS_HPP
#define RUTAS_HPP

// Rutas de los archivos del sistema (las mismas del Proyecto 2)

const char* const CARPETA_DATOS  = "datos";
const char* const RUTA_TALLER    = "datos/taller.bin";
const char* const RUTA_VEHICULOS = "datos/vehiculos.bin";
const char* const RUTA_MECANICOS = "datos/mecanicos.bin";
const char* const RUTA_REPUESTOS = "datos/repuestos.bin";
const char* const RUTA_ORDENES   = "datos/ordenes.bin";

const int CANTIDAD_ARCHIVOS = 5;
const char* const TODOS_LOS_ARCHIVOS[CANTIDAD_ARCHIVOS] = {
    RUTA_TALLER, RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES
};

#endif
