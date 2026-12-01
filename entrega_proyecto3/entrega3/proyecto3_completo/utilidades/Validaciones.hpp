#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

// Verifica el FORMATO de un dato (no sabe nada de entidades ni de archivos).
// Solo tiene metodos estaticos y no se puede instanciar.
class Validaciones {
public:
    Validaciones() = delete;

    static bool textoVacio(const char* texto);
    static bool esFechaValida(const char* fecha);      // AAAA-MM-DD, fecha real
    static bool esCedulaValida(const char* cedula);    // solo digitos, prefijo V-, E- o J- opcional
    static bool esPlacaValida(const char* placa);      // 6 o 7 caracteres alfanumericos
    static bool enRango(int valor, int minimo, int maximo);
};

#endif
