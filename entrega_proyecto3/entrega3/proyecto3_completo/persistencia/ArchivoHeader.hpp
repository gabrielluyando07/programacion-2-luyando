#ifndef ARCHIVOHEADER_HPP
#define ARCHIVOHEADER_HPP

// Los primeros 16 bytes de cada archivo de entidades (igual que en el Proyecto 2)
struct ArchivoHeader {
    int cantidadRegistros;   // cuantos registros hay en el archivo (activos y eliminados)
    int proximoID;           // el ID que recibira el proximo registro
    int registrosActivos;    // cuantos no estan eliminados
    int version;
};

static_assert(sizeof(ArchivoHeader) == 16, "El header debe medir 16 bytes (igual que en el Proyecto 2)");

#endif
