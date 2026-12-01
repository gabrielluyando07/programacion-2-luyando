#ifndef FORMATOS_HPP
#define FORMATOS_HPP

#include <ctime>
#include <string>

// Presentacion consistente de textos y fechas (no sabe nada de entidades ni de archivos).
// Solo tiene metodos estaticos y no se puede instanciar.
class Formatos {
public:
    Formatos() = delete;

    // Copia 'origen' en 'destino' sin pasarse de 'tam' (siempre deja el '\0' final)
    static void copiarTexto(char* destino, int tam, const char* origen);

    static void aMayusculas(char* texto);
    static bool contieneIgnorandoMayusculas(const char* texto, const char* sub);

    // Fecha de hoy como "AAAA-MM-DD" (destino necesita 11 caracteres)
    static void fechaHoy(char destino[11]);

    // Un time_t como "AAAA-MM-DD HH:MM:SS"
    static void fechaLegible(time_t momento, char* destino, int tam);

    // Texto con exactamente 'ancho' caracteres visibles (rellena o corta), para las tablas
    static std::string ajustar(const char* texto, int ancho, bool alinearDerecha);
    static int anchoVisible(const char* texto);
};

#endif
