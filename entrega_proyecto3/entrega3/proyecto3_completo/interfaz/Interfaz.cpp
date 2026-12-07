#include "interfaz/Interfaz.hpp"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include "persistencia/GestorArchivos.hpp"
#include "taller/Taller.hpp"
#include "taller/OperacionesTaller.hpp"
#include "utilidades/Formatos.hpp"

using namespace std;

bool Interfaz::entradaTerminada = false;
bool Interfaz::modoEco = false;

// ---------------------------------------------------------------------
// Lectura de datos (con validacion y opcion CANCELAR)
// ---------------------------------------------------------------------

bool Interfaz::leerLinea(string &linea) {
    if (!getline(cin, linea)) {
        entradaTerminada = true;
        return false;
    }
    if (!linea.empty() && linea[linea.size() - 1] == '\r') linea.erase(linea.size() - 1);
    if (modoEco) cout << linea << endl;
    return true;
}

void Interfaz::recortar(string &s) {
    size_t ini = 0;
    while (ini < s.size() && isspace((unsigned char)s[ini])) ini++;
    size_t fin = s.size();
    while (fin > ini && isspace((unsigned char)s[fin - 1])) fin--;
    s = s.substr(ini, fin - ini);
}

bool Interfaz::esCancelar(const string &s) {
    if (s.size() != 8) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (toupper((unsigned char)s[i]) != "CANCELAR"[i]) return false;
    }
    return true;
}

bool Interfaz::pedirTexto(const char* mensaje, char destino[], int tam) {
    string linea;
    while (true) {
        cout << mensaje << flush;
        if (!leerLinea(linea)) return false;
        recortar(linea);
        if (esCancelar(linea)) return false;
        if (linea.empty()) {
            cout << "ERROR: Este campo no puede estar vacio.\n";
            continue;
        }
        if ((int)linea.size() >= tam) {
            cout << "ERROR: Texto demasiado largo (maximo " << tam - 1 << " caracteres).\n";
            continue;
        }
        Formatos::copiarTexto(destino, tam, linea.c_str());
        return true;
    }
}

bool Interfaz::pedirTextoValido(const char* mensaje, char destino[], int tam,
                                bool (*valida)(const char*), const char* textoError) {
    while (true) {
        if (!pedirTexto(mensaje, destino, tam)) return false;
        if (valida(destino)) return true;
        cout << "ERROR: " << textoError << "\n";
    }
}

bool Interfaz::pedirEnteroEnRango(const char* mensaje, int &valor, int minimo, int maximo) {
    string linea;
    while (true) {
        cout << mensaje << flush;
        if (!leerLinea(linea)) return false;
        recortar(linea);
        if (esCancelar(linea)) return false;

        char* fin = nullptr;
        long n = strtol(linea.c_str(), &fin, 10);
        if (linea.empty() || *fin != '\0' || n > 2000000000L || n < -2000000000L) {
            cout << "ERROR: Debe ingresar un numero entero.\n";
            continue;
        }
        if (n < minimo || n > maximo) {
            if (maximo >= SIN_LIMITE) cout << "ERROR: El valor debe ser mayor o igual a " << minimo << ".\n";
            else cout << "ERROR: El valor debe estar entre " << minimo << " y " << maximo << ".\n";
            continue;
        }
        valor = (int)n;
        return true;
    }
}

bool Interfaz::pedirDecimal(const char* mensaje, float &valor, float minimo, bool estricto) {
    string linea;
    while (true) {
        cout << mensaje << flush;
        if (!leerLinea(linea)) return false;
        recortar(linea);
        if (esCancelar(linea)) return false;
        for (size_t i = 0; i < linea.size(); i++) {
            if (linea[i] == ',') linea[i] = '.';
        }
        char* fin = nullptr;
        double n = strtod(linea.c_str(), &fin);
        if (linea.empty() || *fin != '\0') {
            cout << "ERROR: Debe ingresar un numero (ejemplo: 25.50).\n";
            continue;
        }
        if (estricto ? (n <= minimo) : (n < minimo)) {
            cout << "ERROR: El valor debe ser " << (estricto ? "mayor que " : "mayor o igual a ") << minimo << ".\n";
            continue;
        }
        valor = (float)n;
        return true;
    }
}

bool Interfaz::pedirSN(const char* mensaje) {
    string linea;
    while (true) {
        cout << mensaje << flush;
        if (!leerLinea(linea)) return false;
        recortar(linea);
        if (linea == "S" || linea == "s") return true;
        if (linea == "N" || linea == "n") return false;
        cout << "ERROR: Responda S o N.\n";
    }
}

int Interfaz::pedirOpcion() {
    int op = 0;
    if (!pedirEnteroEnRango("Seleccione una opcion: ", op, 0, SIN_LIMITE - 1)) return 0;
    return op;
}

// ---------------------------------------------------------------------
// Dibujo de cajas y tablas
// ---------------------------------------------------------------------

void Interfaz::repetir(const char* simbolo, int veces) {
    for (int i = 0; i < veces; i++) cout << simbolo;
}

void Interfaz::cajaBorde(int ancho) {
    cout << "+";
    repetir("-", ancho);
    cout << "+\n";
}

void Interfaz::cajaLinea(int ancho, const char* texto) {
    cout << "| " << Formatos::ajustar(texto, ancho - 2, false) << " |\n";
}

void Interfaz::cajaCentrada(int ancho, const char* texto) {
    int izq = (ancho - 2 - Formatos::anchoVisible(texto)) / 2;
    if (izq < 0) izq = 0;
    string s(izq, ' ');
    s += texto;
    cajaLinea(ancho, s.c_str());
}

void Interfaz::mostrarMenu(const char* titulo, const char* subtitulo, const char* const opciones[], int cantidad) {
    cout << "\n";
    cajaBorde(ANCHO_MENU);
    cajaCentrada(ANCHO_MENU, titulo);
    if (subtitulo[0] != '\0') cajaCentrada(ANCHO_MENU, subtitulo);
    cajaBorde(ANCHO_MENU);
    for (int i = 0; i < cantidad; i++) cajaLinea(ANCHO_MENU, opciones[i]);
    cajaBorde(ANCHO_MENU);
}

void Interfaz::tablaBorde(const int anchos[], int columnas) {
    cout << "+";
    for (int i = 0; i < columnas; i++) {
        repetir("-", anchos[i] + 2);
        cout << "+";
    }
    cout << "\n";
}

void Interfaz::tablaFila(const int anchos[], const char* textos[], const bool derecha[], int columnas) {
    cout << "|";
    for (int i = 0; i < columnas; i++) {
        cout << " " << Formatos::ajustar(textos[i], anchos[i], derecha[i]) << " |";
    }
    cout << "\n";
}

void Interfaz::tablaEncabezado(const int anchos[], const char* titulos[], int columnas) {
    bool izquierda[10] = {false, false, false, false, false, false, false, false, false, false};
    tablaBorde(anchos, columnas);
    tablaFila(anchos, titulos, izquierda, columnas);
    tablaBorde(anchos, columnas);
}

// ---------------------------------------------------------------------
// Mensajes de error (traducen el Resultado a un texto)
// ---------------------------------------------------------------------

void Interfaz::mostrarError(Resultado r, const InfoError &info) {
    switch (r) {
        case OK:
            return;
        case ERR_ARCHIVO:
            cout << "ERROR: No se pudo abrir o leer el archivo '" << GestorArchivos::rutaConError()
                 << "'. La operacion no continua.\n";
            break;
        case ERR_ARCHIVO_CORRUPTO:
            cout << "ERROR: El header de un archivo no coincide con su contenido. "
                 << "Ejecute la verificacion de integridad (menu Mantenimiento).\n";
            break;
        case ERR_NO_EXISTE:
            cout << "ERROR: El ID indicado no existe.\n";
            break;
        case ERR_ELIMINADO:
            cout << "ERROR: El registro ya estaba eliminado.\n";
            break;
        case ERR_CAMPO_VACIO:
            cout << "ERROR: El campo '" << info.texto << "' no puede estar vacio.\n";
            break;
        case ERR_PLACA_INVALIDA:
            cout << "ERROR: La placa '" << info.texto << "' no es valida (6 o 7 caracteres alfanumericos).\n";
            break;
        case ERR_PLACA_DUPLICADA:
            cout << "ERROR: La placa '" << info.texto << "' ya esta registrada.\n";
            break;
        case ERR_ANIO_INVALIDO:
            cout << "ERROR: El ano " << info.cantidad << " no es valido (debe estar entre "
                 << Vehiculo::ANIO_MINIMO << " y " << Vehiculo::ANIO_MAXIMO << ").\n";
            break;
        case ERR_KM_INVALIDO:
            cout << "ERROR: El kilometraje " << info.cantidad << " no es valido (debe ser mayor o igual a 0).\n";
            break;
        case ERR_CEDULA_INVALIDA:
            cout << "ERROR: La cedula '" << info.texto
                 << "' no es valida (solo digitos; se admite prefijo V-, E- o J-).\n";
            break;
        case ERR_CEDULA_DUPLICADA:
            cout << "ERROR: La cedula '" << info.texto << "' ya esta registrada para otro mecanico.\n";
            break;
        case ERR_ESPECIALIDAD_INVALIDA:
            cout << "ERROR: La especialidad '" << info.texto << "' no es valida.\n";
            break;
        case ERR_FECHA_INVALIDA:
            cout << "ERROR: La fecha '" << info.texto << "' no es valida (formato AAAA-MM-DD).\n";
            break;
        case ERR_CODIGO_DUPLICADO:
            cout << "ERROR: El codigo '" << info.texto << "' ya esta registrado.\n";
            break;
        case ERR_PRECIO_INVALIDO:
            cout << "ERROR: El precio " << info.texto << " no es valido (debe ser mayor que 0).\n";
            break;
        case ERR_STOCK_INVALIDO:
            cout << "ERROR: El stock " << info.cantidad << " no es valido (debe ser mayor o igual a 0).\n";
            break;
        case ERR_STOCK_MINIMO_INVALIDO:
            cout << "ERROR: El stock minimo " << info.cantidad << " no es valido (debe ser mayor o igual a 0).\n";
            break;
        case ERR_CANTIDAD_INVALIDA:
            cout << "ERROR: La cantidad " << info.solicitado << " no es valida (debe ser mayor que 0).\n";
            break;
        case ERR_MANO_OBRA_INVALIDA:
            cout << "ERROR: La mano de obra " << info.texto << " no es valida (debe ser mayor o igual a 0).\n";
            break;
        case ERR_VEHICULO_NO_EXISTE:
            cout << "ERROR: No existe un vehiculo con ID " << info.idRelacionado;
            if (info.texto[0] != '\0') cout << " (placa '" << info.texto << "')";
            cout << ".\n";
            break;
        case ERR_VEHICULO_ELIMINADO:
            cout << "ERROR: El vehiculo '" << info.texto << "' (ID " << info.idRelacionado
                 << ") fue eliminado.\n";
            break;
        case ERR_MECANICO_NO_EXISTE:
            cout << "ERROR: No existe un mecanico con ID " << info.idRelacionado << ".\n";
            break;
        case ERR_MECANICO_ELIMINADO:
            cout << "ERROR: El mecanico '" << info.texto << "' (ID " << info.idRelacionado
                 << ") esta dado de baja.\n";
            break;
        case ERR_REPUESTO_NO_EXISTE:
            if (info.idRelacionado != 0) cout << "ERROR: No existe un repuesto con ID " << info.idRelacionado << ".\n";
            else cout << "ERROR: No existe un repuesto con el codigo '" << info.texto << "'.\n";
            break;
        case ERR_REPUESTO_ELIMINADO:
            cout << "ERROR: El repuesto '" << info.texto << "' (ID " << info.idRelacionado
                 << ") fue eliminado.\n";
            break;
        case ERR_ORDEN_NO_EXISTE:
            cout << "ERROR: No existe la orden #" << info.idRelacionado << ".\n";
            break;
        case ERR_VEHICULO_CON_ORDENES:
            cout << "ERROR: El vehiculo '" << info.texto << "' tiene " << info.cantidad
                 << " ordenes registradas y no puede eliminarse.\n";
            break;
        case ERR_MECANICO_CON_ABIERTAS:
            cout << "ERROR: El mecanico '" << info.texto << "' tiene " << info.cantidad
                 << " ordenes ABIERTAS y no puede darse de baja.\n";
            break;
        case ERR_REPUESTO_EN_USO:
            cout << "ERROR: El repuesto '" << info.texto << "' aparece en el detalle de la orden #"
                 << info.idRelacionado << " y no puede eliminarse.\n";
            break;
        case ERR_VEHICULO_YA_TIENE_ABIERTA:
            cout << "ERROR: El vehiculo '" << info.texto << "' ya tiene la orden #"
                 << info.idRelacionado << " ABIERTA.\n";
            break;
        case ERR_MECANICO_LLENO:
            cout << "ERROR: El mecanico '" << info.texto << "' ya tiene " << info.cantidad
                 << " ordenes abiertas.\n";
            break;
        case ERR_KM_MENOR:
            cout << "ERROR: El kilometraje " << info.solicitado << " es menor al ultimo registrado del vehiculo '"
                 << info.texto << "' (" << info.cantidad << " km).\n";
            break;
        case ERR_ESTADO_INCORRECTO:
            cout << "ERROR: La orden #" << info.idRelacionado << " esta " << info.texto
                 << " y no admite esta operacion.\n";
            break;
        case ERR_STOCK_INSUFICIENTE:
            cout << "ERROR: Stock insuficiente de '" << info.texto << "'. Disponible: " << info.cantidad
                 << ", solicitado: " << info.solicitado << ".\n";
            break;
        case ERR_LIMITE_LINEAS:
            cout << "ERROR: La orden #" << info.idRelacionado << " ya tiene el maximo de " << info.cantidad
                 << " lineas de detalle. El repuesto no se agrego.\n";
            break;
        case ERR_LINEA_NO_EXISTE:
            cout << "ERROR: El repuesto '" << info.texto << "' no esta en la orden #" << info.idRelacionado << ".\n";
            break;
        case ERR_ORDEN_VACIA:
            cout << "ERROR: La orden #" << info.idRelacionado
                 << " no puede cerrarse sin repuestos y sin mano de obra.\n";
            break;
    }
}

// ---------------------------------------------------------------------
// Programa principal
// ---------------------------------------------------------------------

bool Interfaz::registrarTallerPrimeraVez() {
    char nombre[100], rif[20], direccion[200], telefono[20];
    cout << "=== PRIMER ARRANQUE: registre los datos del taller ===\n";
    bool completo =
        pedirTexto("Nombre del taller: ", nombre, 100) &&
        pedirTexto("RIF: ", rif, 20) &&
        pedirTexto("Direccion: ", direccion, 200) &&
        pedirTexto("Telefono: ", telefono, 20);
    if (!completo) {
        cout << "No se registro el taller. El programa no puede continuar.\n";
        return false;
    }
    Taller registrado;
    InfoError info;
    Resultado r = OperacionesTaller::registrar(nombre, rif, direccion, telefono, registrado, info);
    if (r != OK) {
        mostrarError(r, info);
        return false;
    }
    cout << "Taller registrado: " << registrado.getNombre() << "\n";
    return true;
}

int Interfaz::ejecutar(bool eco) {
    modoEco = eco;
    if (!OperacionesTaller::tallerRegistrado()) {
        if (!registrarTallerPrimeraVez()) return 1;
    }

    const char* opciones[7] = {"  1. Gestion de Vehiculos", "  2. Gestion de Mecanicos", "  3. Inventario de Repuestos",
                               "  4. Ordenes de Servicio", "  5. Reportes", "  6. Mantenimiento", "  0. Salir"};
    while (true) {
        Taller taller;
        OperacionesTaller::obtener(taller);
        char subtitulo[150];
        snprintf(subtitulo, sizeof(subtitulo), "Taller: %s", taller.getNombre());

        mostrarMenu("SISTEMA DE GESTION DE TALLER", subtitulo, opciones, 7);
        int op = pedirOpcion();
        switch (op) {
            case 1: menuVehiculos(); break;
            case 2: menuMecanicos(); break;
            case 3: menuRepuestos(); break;
            case 4: menuOrdenes(); break;
            case 5: menuReportes(); break;
            case 6: menuMantenimiento(); break;
            case 0:
                if (entradaTerminada || pedirSN("Seguro que desea salir? (S/N): ")) {
                    cout << "Hasta pronto. Los datos quedaron guardados en la carpeta datos/.\n";
                    return 0;
                }
                break;
            default:
                cout << "ERROR: Opcion invalida.\n";
        }
    }
}
