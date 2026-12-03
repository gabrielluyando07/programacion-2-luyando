#include "utilidades/Formatos.hpp"

#include <cctype>
#include <cstdio>
#include <cstring>

void Formatos::copiarTexto(char* destino, int tam, const char* origen) {
    int i = 0;
    while (i < tam - 1 && origen[i] != '\0') {
        destino[i] = origen[i];
        i++;
    }
    destino[i] = '\0';
}

void Formatos::aMayusculas(char* texto) {
    for (; *texto != '\0'; texto++) *texto = (char)toupper((unsigned char)*texto);
}

bool Formatos::contieneIgnorandoMayusculas(const char* texto, const char* sub) {
    int n = (int)strlen(texto);
    int m = (int)strlen(sub);
    if (m == 0) return true;
    for (int i = 0; i + m <= n; i++) {
        bool igual = true;
        for (int j = 0; j < m; j++) {
            if (tolower((unsigned char)texto[i + j]) != tolower((unsigned char)sub[j])) {
                igual = false;
                break;
            }
        }
        if (igual) return true;
    }
    return false;
}

void Formatos::fechaHoy(char destino[11]) {
    time_t ahora = time(nullptr);
    tm* f = localtime(&ahora);
    char temporal[40];
    snprintf(temporal, sizeof(temporal), "%04d-%02d-%02d", (f->tm_year + 1900) % 10000, f->tm_mon + 1, f->tm_mday);
    copiarTexto(destino, 11, temporal);
}

void Formatos::fechaLegible(time_t momento, char* destino, int tam) {
    tm* f = localtime(&momento);
    snprintf(destino, tam, "%04d-%02d-%02d %02d:%02d:%02d",
             (f->tm_year + 1900) % 10000, f->tm_mon + 1, f->tm_mday, f->tm_hour, f->tm_min, f->tm_sec);
}

// Las letras con tilde ocupan 2 bytes pero 1 lugar en pantalla: solo se cuentan
// los bytes que NO son de continuacion UTF-8
int Formatos::anchoVisible(const char* s) {
    int n = 0;
    for (; *s != '\0'; s++) {
        if (((unsigned char)*s & 0xC0) != 0x80) n++;
    }
    return n;
}

std::string Formatos::ajustar(const char* texto, int ancho, bool alinearDerecha) {
    int visible = anchoVisible(texto);
    if (visible > ancho) {
        std::string corto;
        int contados = 0;
        for (const char* p = texto; *p != '\0'; p++) {
            if (((unsigned char)*p & 0xC0) != 0x80) {
                if (contados == ancho) break;
                contados++;
            }
            corto += *p;
        }
        return corto;
    }
    std::string relleno(ancho - visible, ' ');
    if (alinearDerecha) return relleno + texto;
    return std::string(texto) + relleno;
}
