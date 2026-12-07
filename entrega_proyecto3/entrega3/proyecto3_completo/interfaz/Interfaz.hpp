#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

#include <string>
#include "utilidades/Constantes.hpp"
#include "utilidades/Resultado.hpp"
#include "vehiculos/Vehiculo.hpp"
#include "mecanicos/Mecanico.hpp"
#include "repuestos/Repuesto.hpp"
#include "ordenes/OperacionesOrdenes.hpp"
#include "mecanicos/OperacionesMecanicos.hpp"

// Unica clase que usa cin y cout. Pide los datos, llama a las Operaciones y muestra el resultado.
// No valida reglas de negocio: eso lo hacen las Operaciones y las entidades.
// Todo es estatico y no se puede instanciar.
class Interfaz {
public:
    Interfaz() = delete;

    // Primer arranque del taller (si hace falta) y menu principal. Devuelve el codigo de salida.
    static int ejecutar(bool eco);

private:
    static constexpr int ANCHO_MENU    = 44;
    static constexpr int ANCHO_DETALLE = 70;
    static constexpr int SIN_LIMITE    = 2000000000;

    static bool entradaTerminada;
    static bool modoEco;

    // ---- Lectura de datos (Interfaz.cpp) ----
    static bool leerLinea(std::string &linea);
    static void recortar(std::string &s);
    static bool esCancelar(const std::string &s);
    static bool pedirTexto(const char* mensaje, char destino[], int tam);
    static bool pedirTextoValido(const char* mensaje, char destino[], int tam,
                                 bool (*valida)(const char*), const char* textoError);
    static bool pedirEnteroEnRango(const char* mensaje, int &valor, int minimo, int maximo);
    static bool pedirDecimal(const char* mensaje, float &valor, float minimo, bool estricto);
    static bool pedirSN(const char* mensaje);
    static int  pedirOpcion();

    // ---- Dibujo (Interfaz.cpp) ----
    static void repetir(const char* simbolo, int veces);
    static void cajaBorde(int ancho);
    static void cajaLinea(int ancho, const char* texto);
    static void cajaCentrada(int ancho, const char* texto);
    static void mostrarMenu(const char* titulo, const char* subtitulo, const char* const opciones[], int cantidad);
    static void tablaBorde(const int anchos[], int columnas);
    static void tablaFila(const int anchos[], const char* textos[], const bool derecha[], int columnas);
    static void tablaEncabezado(const int anchos[], const char* titulos[], int columnas);
    static void mostrarError(Resultado r, const InfoError &info);

    // ---- Pantallas para mostrar datos (InterfazPantallas.cpp) ----
    static void mostrarVehiculo(const Vehiculo &v);
    static void mostrarListaVehiculos(const Vehiculo vehiculos[], int cantidad, bool hayMas);
    static void mostrarMecanico(const Mecanico &m);
    static void mostrarListaMecanicos(const MecanicoVista mecanicos[], int cantidad, bool hayMas);
    static void mostrarRepuesto(const Repuesto &r);
    static void mostrarListaRepuestos(const Repuesto repuestos[], int cantidad, bool hayMas);
    static void mostrarListaOrdenes(const OrdenVista ordenes[], int cantidad, bool hayMas);
    static void mostrarDetalleOrden(const OrdenVista &v, const LineaVista lineas[]);
    static bool pedirYMostrarOrden(const char* mensaje, int &idOrden);

    // ---- Vehiculos (InterfazVehiculos.cpp) ----
    static void menuVehiculos();
    static void menuRegistrarVehiculo();
    static void menuBuscarVehiculo();
    static void menuActualizarVehiculo();
    static void menuEliminarVehiculo();
    static void menuListarVehiculos();

    // ---- Mecanicos (InterfazMecanicos.cpp) ----
    static void menuMecanicos();
    static void menuRegistrarMecanico();
    static void menuBuscarMecanico();
    static void menuListarMecanicos();
    static void menuDarDeBajaMecanico();

    // ---- Repuestos (InterfazRepuestos.cpp) ----
    static void menuRepuestos();
    static void menuRegistrarRepuesto();
    static void menuBuscarRepuesto();
    static void menuEntradaMercancia();
    static void menuListarRepuestos();
    static void menuCambiarPrecio();
    static void menuEliminarRepuesto();

    // ---- Ordenes (InterfazOrdenes.cpp) ----
    static void menuOrdenes();
    static void menuAbrirOrden();
    static void menuAgregarRepuestoAOrden();
    static void menuQuitarRepuestoDeOrden();
    static void menuCerrarOrden();
    static void menuAnularOrden();
    static void menuVerDetalleOrden();
    static void menuListarOrdenes();

    // ---- Reportes y mantenimiento (InterfazReportes.cpp) ----
    static void menuReportes();
    static void menuReporteHistorialVehiculo();
    static void menuReporteRepuestosMasUsados();
    static void menuReporteFacturacionMecanicos();
    static void menuMantenimiento();
    static void menuVerificarIntegridad();
    static void menuCrearBackup();

    // ---- Programa principal (Interfaz.cpp) ----
    static bool registrarTallerPrimeraVez();
};

#endif
