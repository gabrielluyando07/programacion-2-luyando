#include "utilidades/Validaciones.hpp"

#include <cctype>
#include <cstdio>
#include <cstring>

bool Validaciones::textoVacio(const char* texto) {
    while (*texto != '\0') {
        if (!isspace((unsigned char)*texto)) return false;
        texto++;
    }
    return true;
}

bool Validaciones::esFechaValida(const char* f) {
    if (strlen(f) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (f[i] != '-') return false;
        } else if (!isdigit((unsigned char)f[i])) {
            return false;
        }
    }
    int anio = 0, mes = 0, dia = 0;
    sscanf(f, "%d-%d-%d", &anio, &mes, &dia);
    if (anio < 1900 || anio > 2100) return false;
    if (mes < 1 || mes > 12) return false;
    int diasDelMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
    int maximo = diasDelMes[mes - 1];
    if (mes == 2 && bisiesto) maximo = 29;
    return dia >= 1 && dia <= maximo;
}

bool Validaciones::esCedulaValida(const char* c) {
    int inicio = 0;
    if (strlen(c) >= 2 && c[1] == '-') {
        char p = (char)toupper((unsigned char)c[0]);
        if (p == 'V' || p == 'E' || p == 'J') inicio = 2;
    }
    if (c[inicio] == '\0') return false;
    for (int i = inicio; c[i] != '\0'; i++) {
        if (!isdigit((unsigned char)c[i])) return false;
    }
    return true;
}

bool Validaciones::esPlacaValida(const char* p) {
    int n = (int)strlen(p);
    if (n < 6 || n > 7) return false;
    for (int i = 0; i < n; i++) {
        if (!isalnum((unsigned char)p[i])) return false;
    }
    return true;
}

bool Validaciones::enRango(int valor, int minimo, int maximo) {
    return valor >= minimo && valor <= maximo;
}
