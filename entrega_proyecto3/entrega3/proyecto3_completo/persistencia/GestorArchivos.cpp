#include "persistencia/GestorArchivos.hpp"

#include <filesystem>
#include "utilidades/Formatos.hpp"

long GestorArchivos::ultimaPosicion = -1;
char GestorArchivos::rutaError[200] = "";

Resultado GestorArchivos::errorArchivo(const char* ruta) {
    Formatos::copiarTexto(rutaError, 200, ruta);
    return ERR_ARCHIVO;
}

long GestorArchivos::ultimaPosicionLeida() {
    return ultimaPosicion;
}

const char* GestorArchivos::rutaConError() {
    return rutaError;
}

bool GestorArchivos::inicializarArchivo(const char* ruta) {
    {
        std::ifstream existente(ruta, std::ios::binary);
        if (existente) return true;   // ya existe: no se toca
    }
    std::ofstream nuevo(ruta, std::ios::binary);
    if (!nuevo) {
        errorArchivo(ruta);
        return false;
    }
    ArchivoHeader h;
    h.cantidadRegistros = 0;
    h.proximoID = 1;
    h.registrosActivos = 0;
    h.version = 1;
    nuevo.write(reinterpret_cast<const char*>(&h), sizeof(h));
    if (!nuevo) {
        errorArchivo(ruta);
        return false;
    }
    return true;
}

bool GestorArchivos::leerHeader(const char* ruta, ArchivoHeader &h) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo) {
        errorArchivo(ruta);
        return false;
    }
    archivo.read(reinterpret_cast<char*>(&h), sizeof(h));
    if (!archivo) {
        errorArchivo(ruta);
        return false;
    }
    return true;
}

bool GestorArchivos::escribirHeader(const char* ruta, const ArchivoHeader &h) {
    std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivo) {
        errorArchivo(ruta);
        return false;
    }
    archivo.seekp(0);
    archivo.write(reinterpret_cast<const char*>(&h), sizeof(h));
    if (!archivo) {
        errorArchivo(ruta);
        return false;
    }
    return true;
}

Resultado GestorArchivos::contarActivos(const char* ruta, int &cantidad) {
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) return ERR_ARCHIVO;
    cantidad = h.registrosActivos;
    return OK;
}

bool GestorArchivos::crearCarpeta(const char* ruta) {
    std::error_code ec;
    std::filesystem::create_directories(ruta, ec);
    if (ec) {
        errorArchivo(ruta);
        return false;
    }
    return true;
}

// Copia byte a byte, en bloques de 4096 bytes
bool GestorArchivos::copiarArchivo(const char* origen, const char* destino) {
    std::ifstream entrada(origen, std::ios::binary);
    if (!entrada) {
        errorArchivo(origen);
        return false;
    }
    std::ofstream salida(destino, std::ios::binary);
    if (!salida) {
        errorArchivo(destino);
        return false;
    }
    char bloque[4096];
    while (entrada.read(bloque, sizeof(bloque)) || entrada.gcount() > 0) {
        salida.write(bloque, entrada.gcount());
        if (!salida) {
            errorArchivo(destino);
            return false;
        }
    }
    return true;
}
