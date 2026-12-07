#ifndef MANTENIMIENTO_HPP
#define MANTENIMIENTO_HPP

#include "utilidades/Constantes.hpp"
#include "utilidades/Resultado.hpp"

// Resultado de la verificacion de integridad
struct ReporteIntegridad {
    int  vehiculos, mecanicos, repuestos, ordenes;   // registros encontrados en cada archivo
    int  problemas;                                  // cuantos problemas se detectaron
    int  guardados;                                  // cuantos mensajes se guardaron (maximo MAX_PROBLEMAS)
    char mensajes[MAX_PROBLEMAS][160];
};

// Verificacion de integridad y respaldo. No usa cin/cout.
class Mantenimiento {
public:
    Mantenimiento() = delete;

    // Revisa que las referencias entre archivos y los headers sean coherentes
    static Resultado verificarIntegridad(ReporteIntegridad &reporte);

    // Copia los 5 archivos a una carpeta backup_AAAA-MM-DD_HH-MM-SS (el nombre queda en rutaBackup)
    static Resultado crearBackup(char rutaBackup[], int tam);
};

#endif
