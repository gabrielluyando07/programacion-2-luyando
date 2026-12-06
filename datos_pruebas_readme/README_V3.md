# Proyecto 3: Taller Mecánico con Clases y Persistencia Genérica

Programación 2 · 2026-C · Evolución del Proyecto 2.

Es el mismo sistema del Proyecto 2 (vehículos, mecánicos, repuestos, órdenes de servicio, reportes, integridad y backup), pero con el código reorganizado: `struct` pasa a `class` con atributos privados, las reglas de negocio quedan en módulos de operaciones, la lectura y escritura de archivos se hace una sola vez con templates (`GestorArchivos`) y los menús viven en la clase `Interfaz`. **Los archivos `.bin` son los mismos del Proyecto 2** y se abren sin cambios.

---

## 1. Estructura de carpetas

```
TallerMecanico_v3/
├── taller/          Taller (entidad) + OperacionesTaller
├── vehiculos/       Vehiculo + OperacionesVehiculos
├── mecanicos/       Mecanico + OperacionesMecanicos
├── repuestos/       Repuesto + OperacionesRepuestos
├── ordenes/         OrdenServicio + LineaDetalle + OperacionesOrdenes
├── reportes/        Reportes (los 3 reportes)                      <- carpeta agregada
├── mantenimiento/   Mantenimiento (integridad y backup)            <- carpeta agregada
├── persistencia/    GestorArchivos, ArchivoHeader, Rutas
├── interfaz/        Interfaz (menús y pantallas)
├── utilidades/      Validaciones, Formatos, Resultado, Constantes
├── main.cpp
├── Makefile
├── README_V3.md
├── datos/           los .bin del Proyecto 2
└── pruebas/         entradas, salidas y scripts de los casos de uso
```

Agregamos `reportes/` y `mantenimiento/` (el enunciado dice que la estructura es una guía) porque en el Proyecto 2 los reportes, la verificación de integridad y el backup eran funciones aparte y no pertenecían a ninguna entidad. Cada uno tiene su `.hpp` y su `.cpp` como los demás módulos.

### Responsabilidad de cada módulo

| Módulo | Para qué existe | Lo que NO hace |
|---|---|---|
| Clases de entidad (`Vehiculo`, `Mecanico`, `Repuesto`, `Taller`, `OrdenServicio`, `LineaDetalle`) | Guardan y protegen los datos de **un** registro | Abrir archivos, `cin`/`cout`, mirar otros registros |
| `Operaciones*` | Reglas que involucran varios registros o archivos (placa única, límites, operaciones compuestas) | `cin`/`cout`, calcular posiciones en archivos |
| `GestorArchivos` | Leer y escribir registros y headers | Reglas de negocio, `cin`/`cout` |
| `Interfaz` | Menús, leer lo que escribe el usuario, mostrar resultados | Abrir archivos o modificar registros directamente |
| `Validaciones` | Revisar el **formato** de un dato (fecha, cédula, placa) | Conocer entidades o archivos |
| `Formatos` | Presentación (fechas legibles, alineación de tablas, comparar sin mayúsculas) | Conocer entidades o archivos |
| `main.cpp` | Preparar los archivos y llamar a `Interfaz` | Menús, `switch`, lógica de negocio |

`Validaciones` y `Formatos` (y también `Mantenimiento`, `Reportes` y las `Operaciones*`) solo tienen métodos `static` y tienen el constructor `= delete`, así que no se pueden instanciar (Caso de Uso 6).

---

## 2. Compilación y ejecución

```bash
make              # compila cada .cpp a su .o y enlaza el programa taller_mecanico
make clean        # borra los .o, los .d y el ejecutable
./taller_mecanico          # uso normal
./taller_mecanico --eco    # repite en pantalla lo que lee (para guardar las pruebas)
```

* Se compila con `-std=c++17 -Wall -Wextra` y **sin advertencias**.
* El ejecutable se llama `taller_mecanico` (y no `taller`) porque ya existe una carpeta `taller/` y `make` se confundiría.
* El `Makefile` genera un archivo `.d` por cada `.cpp` (opciones `-MMD -MP`) con los `.hpp` que usa, así que si se cambia un `.hpp` se recompilan solo los `.cpp` que lo incluyen (Caso de Uso 5).
* El programa trabaja con la carpeta `datos/` que está junto a donde se ejecuta. Si no existe, la crea; si `taller.bin` no existe, pide los datos del taller (primer arranque).
* Solo usa caracteres ASCII en pantalla (igual que el Proyecto 2).

---

## 3. Tamaño de las clases (`sizeof`)

| Clase | `sizeof` (bytes) | Archivo | Igual que el `struct` del P2 |
|---|---:|---|---|
| `ArchivoHeader` | 16 | (inicio de cada archivo) | sí |
| `Taller` | 360 | `taller.bin` | sí |
| `Vehiculo` | 288 | `vehiculos.bin` | sí |
| `Mecanico` | 176 | `mecanicos.bin` | sí |
| `Repuesto` | 208 | `repuestos.bin` | sí |
| `LineaDetalle` | 12 | (dentro de la orden) | sí |
| `OrdenServicio` | 520 | `ordenes.bin` | sí |

Los atributos están en el mismo orden y con los mismos tipos que el `struct`, por eso el tamaño no cambió. Cada `.hpp` de entidad termina con dos `static_assert` (el tamaño de arriba y `std::is_trivially_copyable`), así que si alguien cambia la clase y deja de ser compatible con los `.bin`, **no compila**.

La fórmula de acceso directo sigue igual: `posición = 16 + (id - 1) * T::tamano()`. Está escrita una sola vez, en `GestorArchivos::posicionDeID<T>`.

---

## 4. Firmas públicas

### Entidades (todas: atributos privados, getters `const`, constructor por defecto y constructor con los datos principales)

| Clase | Constructores | Setters (devuelven `bool`) | Otros |
|---|---|---|---|
| `Vehiculo` | `Vehiculo()`, `explicit Vehiculo(placa)` | `setMarca`, `setModelo`, `setAnio`, `setKilometraje`, `setNombrePropietario`, `setCedulaPropietario`, `setTelefonoPropietario` | `estaCompleto()`, `static anioValido(int)`, `ANIO_MINIMO/MAXIMO` |
| `Mecanico` | `Mecanico()`, `Mecanico(nombre, cedula)` | `setEspecialidad`, `setFechaIngreso` | `estaCompleto()`, `static especialidadValida`, `ESPECIALIDADES[]` |
| `Repuesto` | `Repuesto()`, `Repuesto(codigo, nombre)` | `setMarca`, `setPrecio`, `setStock`, `setStockMinimo` | `agregarStock`, `descontarStock`, `estaBajoStock`, `estaCompleto()` |
| `Taller` | `Taller()`, `Taller(nombre, rif, direccion, telefono)` | `setNombre`, `setRif`, `setDireccion`, `setTelefono` | `registrarFechas()`, `estaCompleto()` |
| `LineaDetalle` | `LineaDetalle()`, `LineaDetalle(idRepuesto, cantidad, precioUnitario)` | `setCantidad`, `sumarCantidad` | `subtotal()`, `static cantidadValida` |
| `OrdenServicio` | `OrdenServicio()`, `OrdenServicio(idVehiculo, idMecanico, falla, km)` | `setManoObra` | ver sección 6 |

Todas tienen también `static size_t tamano()` y el trío que pide `GestorArchivos` (sección 5). Los atributos que no deben cambiar (ID, placa, fecha de creación) no tienen setter público: la placa se fija en el constructor y el ID lo asigna el gestor al guardar.

Un setter que rechaza el valor devuelve `false` y **deja el objeto como estaba**.

### Módulos de operaciones (todas devuelven `Resultado`; el detalle del error va en `InfoError`)

```cpp
// OperacionesVehiculos
agregar(placa, marca, modelo, anio, km, propietario, cedula, telefono, Vehiculo &creado, info)
obtenerPorID(id, v, info)        obtenerPorPlaca(placa, v, info)
buscarPorPropietario(texto, resultados[], cantidad, hayMas, info)     listar(resultados[], cantidad, hayMas, info)
actualizar(id, marca, modelo, anio, propietario, cedula, telefono, info)      eliminar(id, info)      cargarActivo(id, v, info)

// OperacionesMecanicos
registrar(nombre, cedula, especialidad, fechaIngreso, Mecanico &creado, info)    obtenerPorID(id, m, info)
listar(MecanicoVista[], cantidad, hayMas, info)     darDeBaja(id, info)     cargarActivo(id, m, info)

// OperacionesRepuestos
registrar(codigo, nombre, marca, precio, stock, stockMinimo, Repuesto &creado, info)
obtenerPorID   obtenerPorCodigo   buscarPorNombre   listar   registrarEntrada(id, cantidad, rep, info)
cambiarPrecio(id, precio, rep, info)   eliminar(id, info)   cargarActivo

// OperacionesOrdenes
abrir(idVehiculo, idMecanico, falla, km, OrdenServicio &creada, info)
agregarRepuesto(idOrden, idRepuesto, cantidad, info)    quitarRepuesto(idOrden, idRepuesto, info)
cerrar(idOrden, manoObra, info)     anular(idOrden, info)
obtenerDetalle(idOrden, OrdenVista &, LineaVista[], info)     listar(estado, idVehiculo, resultados[], cantidad, hayMas, info)
contarDeVehiculo   buscarAbiertaDeVehiculo   contarAbiertasDeMecanico   buscarConRepuesto   construirVista

// OperacionesTaller
iniciarSistema()   tallerRegistrado()   registrar(nombre, rif, direccion, telefono, Taller &, info)   obtener(Taller &)

// Reportes:        historialVehiculo(...)   repuestosMasUsados(...)   facturacionMecanicos(...)
// Mantenimiento:   verificarIntegridad(ReporteIntegridad &)     crearBackup(ruta, tam)
```

Las operaciones reciben los datos "crudos" (textos y números), arman la entidad y dejan que **sus setters** decidan si son válidos. Así la regla (por ejemplo "el año está entre 1950 y 2027") existe en un solo lugar.

---

## 5. La interfaz mínima que `GestorArchivos` le exige a `T`

`GestorArchivos` funciona con cualquier clase `T` que tenga exactamente esto:

| Lo que se le exige a `T` | Para qué lo necesita el gestor |
|---|---|
| `T()` | Crear un objeto vacío donde `read` deja los bytes leídos |
| `int getId() const` | Saber en qué posición del archivo va el registro (`16 + (id-1) * tamaño`) |
| `bool estaEliminado() const` | Contar activos y saltar los eliminados al recorrer |
| `void inicializarRegistro(int id)` | Al guardar: asignar el ID que viene del header, poner `eliminado = false` y las fechas |
| `void actualizarFechaModificacion()` | Al sobrescribir un registro |
| `void marcarEliminado()` | Borrado lógico (sin que el gestor conozca el atributo `eliminado`, que es privado) |
| `static size_t tamano()` | Cuántos bytes leer/escribir y cómo calcular la posición |
| ser *trivialmente copiable* | Para poder usar `write`/`read` byte a byte (el gestor lo verifica con `static_assert`) |

Son los métodos mínimos: el gestor no usa placas, nombres, precios ni nada que sea de una sola entidad. Las funciones que sirven a cualquier archivo (`leerHeader`, `escribirHeader`, `crearCarpeta`, `copiarArchivo`) no son template.

Operaciones del gestor: `guardar<T>`, `leerPorID<T>`, `sobrescribir<T>`, `marcarEliminado<T>`, `contarActivos<T>`, `recorrer<T>(ruta, lambda)` (lee registro por registro y le pasa cada uno a una función), `contarRegistrosReales<T>`, y `guardarUnico/leerUnico` para `taller.bin` (que no tiene header). En el Proyecto 2 eran cinco operaciones repetidas por cada entidad; ahora cada una está escrita **una vez**.

---

## 6. Dónde viven las reglas de las líneas de la orden (sección 3.3)

En el Proyecto 2 las líneas **forman parte del registro de la orden** (`LineaDetalle lineas[20]` dentro de `OrdenServicio`, por eso la orden mide 520 bytes). Como la clase de la orden ya contiene las líneas, **las reglas de las líneas viven en `OrdenServicio`**, en un solo lugar:

* `buscarLinea(idRepuesto)`: posición de la línea de ese repuesto (o -1).
* `agregarLinea(idRepuesto, cantidad, precioActual)`: si el repuesto ya está en la orden, **suma las unidades** a la línea existente y conserva su precio histórico; si no está, crea una línea nueva con el precio actual. Rechaza cantidades menores que 1 y respeta el límite `MAX_LINEAS = 20`.
* `quitarLinea(idRepuesto)`: elimina la línea y compacta las siguientes.
* `totalRepuestos()` y `total()`: se calculan con `cantidad * precio histórico` de cada línea. El total **no se guarda** en el archivo.
* `cerrar(manoObra)` y `anular()`: cambian el estado (revisan que la orden esté en el estado correcto).

Lo que **no** puede decidir `OrdenServicio` (porque involucra otros registros) está en `OperacionesOrdenes`: que el repuesto exista y esté activo, que haya stock suficiente, y descontar o devolver el stock en `repuestos.bin`. Esas operaciones compuestas primero **validan todo** y después escriben, en el mismo orden que en el Proyecto 2 (por ejemplo, al agregar un repuesto se guarda primero la orden y luego el stock).

Elegimos la clase de la orden porque `LineaDetalle` no tiene archivo propio y porque así, si cambia el límite o la forma de calcular el total, solo se toca un archivo.

---

## 7. Tres niveles de validación

| Nivel | Pregunta | Ejemplos en este proyecto |
|---|---|---|
| `Validaciones` | ¿Tiene la forma correcta? | `esPlacaValida` (6 o 7 alfanuméricos), `esCedulaValida`, `esFechaValida` |
| Setters de la entidad | ¿Tiene sentido para **este** registro? | `Vehiculo::setAnio` (1950-2027), `Repuesto::setPrecio` (> 0), `Repuesto::descontarStock` (no pasar del stock) |
| `Operaciones*` | ¿Es válido respecto a **los demás** registros? | placa única entre vehículos activos, cédula única de mecánicos, no eliminar un vehículo con órdenes, máximo 3 órdenes abiertas por mecánico |

La `Interfaz` repite el rango del año y el precio al pedir el dato **solo para volver a preguntar** (como hacía el Proyecto 2 y para que la salida sea idéntica); el rechazo "de verdad" lo hace el setter (Caso de Uso 3).

---

## 8. Casos de uso: resultados

Todo se ejecuta con `bash pruebas/ejecutar_pruebas.sh` (casos 1, 2 y los extras), `bash pruebas/ejecutar_caso3.sh` y `bash pruebas/ejecutar_experimentos.sh` (casos 4, 5 y 6). Cada caso trabaja en una copia de `datos/`, así que la carpeta `datos/` original no se modifica.

| Caso | Qué se hizo | Evidencia | Resultado |
|---|---|---|---|
| 1. Compatibilidad | Con los `.bin` del P2 sin tocar: listar vehículos, mecánicos, repuestos y órdenes y ver la orden #3 (5 líneas) | `entrada_cu1.txt`, `salida_cu1.txt` | Las líneas, precios y total (total 166.85 = 106.85 de repuestos + 60.00 de mano de obra) salen intactos |
| 2. Regresión | Las entradas del P2 pasadas por el P3 y comparadas con `diff` | `diff_caso_uso_2.txt` (salidas del P2 en `salidas_proyecto2/`) | 9 de 16 salidas idénticas; las otras 7 difieren **solo en fechas** (ver abajo) |
| 3. Setters | Año 1900 en un vehículo; repuesto con precio 0 | `caso3_setters.cpp`, `salida_cu3.txt` | Rechazado, el vehículo conserva 2015 y `repuestos.bin` sigue en 2512 bytes |
| 4. `std::string` | Se agregó `std::string apodo;` a `Vehiculo` | `salida_cu4.txt` | No compila (mensajes abajo); se revirtió |
| 5. Incremental | `make clean`, `make`, se tocó solo `repuestos/Repuesto.cpp`, `make` | `salida_cu5.txt` | Solo se compiló `Repuesto.cpp` y se volvió a enlazar |
| 6. Utilidades | `Validaciones v;` en `main.cpp` | `salida_cu6.txt` | Error de compilación; se revirtió |

### Diferencias del Caso de Uso 2 (todas justificadas)

El `diff` completo está en `pruebas/diff_caso_uso_2.txt`. Los 16 archivos de salida son comparables línea por línea y **no hay ninguna diferencia de formato, de textos de error ni de cálculos**. Lo único distinto:

| Archivos | Diferencia | Por qué |
|---|---|---|
| `3b, 3c, 4a, 4b, 6a, 10a` | `Apertura`/`Cierre : 2026-11-18` pasa a `2026-11-30` | La fecha de apertura y cierre de una orden es **la fecha del día en que se ejecuta la prueba** (`Formatos::fechaHoy`). Las salidas del P2 se generaron el 18 de noviembre y estas el 30 |
| `7a` | `backup_2026-11-18_15-35-07` pasa a `backup_2026-11-30_19-36-45` | El nombre de la carpeta del respaldo lleva la fecha y hora de la ejecución |

No se cambió nada del formato a propósito. (Las pruebas con `diff` también confirman que los mensajes de error son los mismos: las `Operaciones` revisan en el mismo orden que el P2.)

### Mensajes de error reales de los experimentos

**Caso de Uso 4** (agregar `std::string apodo;` a `Vehiculo`):

```
./vehiculos/Vehiculo.hpp:71:32: error: static assertion failed: Vehiculo debe medir 288 bytes (igual que el struct del Proyecto 2)
./vehiculos/Vehiculo.hpp:72:53: error: static assertion failed: Vehiculo debe poder escribirse byte a byte
```

**Caso de Uso 6** (`Validaciones v;` en `main.cpp`):

```
main.cpp:10:18: error: use of deleted function 'Validaciones::Validaciones()'
utilidades/Validaciones.hpp:8:5: note: declared here
```

---

## 9. Preguntas de análisis

**1. ¿Por qué los métodos template deben implementarse en el `.hpp`? (movimos `leerPorID` a un `.cpp`)**

Un template no es una función de verdad, es una "plantilla": el compilador genera la función real (`leerPorID<Vehiculo>`, `leerPorID<Repuesto>`...) **en el momento en que ve que alguien la usa con un tipo**. Si el cuerpo está en `GestorArchivos.cpp`, cuando se compila `Mantenimiento.cpp` el compilador solo ve la declaración, no sabe cómo generar la función y deja una llamada pendiente. Y cuando compila `GestorArchivos.cpp` nadie la usa con ningún tipo, así que tampoco la genera. Resultado: el compilador no se queja, pero el **enlazador** sí (`salida_pregunta1.txt`):

```
Mantenimiento.cpp:(.text+0x501): undefined reference to `Resultado GestorArchivos::leerPorID<Vehiculo>(char const*, int, Vehiculo&)'
Mantenimiento.cpp:(.text+0x582): undefined reference to `Resultado GestorArchivos::leerPorID<Mecanico>(char const*, int, Mecanico&)'
...
```

Por eso el código de los templates está completo en `GestorArchivos.hpp`.

**2. Otros dos cambios que hacen fallar el `static_assert` de trivialmente copiable (además de `std::string`)**

Los probamos en `Vehiculo` (`salida_cu4.txt`):

* **Una función `virtual`**: falla el `static_assert` de trivialmente copiable (y también el de tamaño, porque el objeto guarda un puntero oculto).
* **Un destructor propio, aunque esté vacío (`~Vehiculo() {}`)**: falla el de trivialmente copiable. Con un **constructor de copia propio** pasa exactamente lo mismo.

*¿Qué pasaría con `read`/`write` si se permitieran?* `write` copia los bytes del objeto tal cual y `read` los pone de vuelta, y eso solo es correcto si copiar los bytes produce un objeto válido:

* Con `virtual`, los bytes incluyen un puntero a la tabla de funciones virtuales. Se guardaría una dirección de memoria en el archivo; al abrirlo en otra ejecución esa dirección ya no es válida y el programa se caería o haría cosas raras.
* Con `std::string`, el objeto solo guarda un puntero al texto (que está en otro lugar de la memoria) y el tamaño: se escribiría el puntero, no el texto. Al leerlo habría un puntero que apunta a basura. Además el tamaño del registro cambiaría y todo el archivo quedaría desalineado.
* Con destructor o constructor de copia propios, el compilador deja de garantizar que copiar bytes sea equivalente a copiar el objeto (esos métodos podrían hacer algo más, como liberar o duplicar memoria), y el estándar de C++ deja de asegurar que `read`/`write` funcionen. En la práctica con nuestro código "funcionaría", pero el `static_assert` nos obliga a no depender de suerte.

**3. La regla "placa única entre los vehículos activos" no puede estar en el setter de `Vehiculo`. ¿Por qué? ¿Dónde la ubicaron?**

Porque un setter solo conoce **un** vehículo (el suyo) y no puede ni debe abrir `vehiculos.bin` para comparar con los demás: las entidades no abren archivos ni consultan otros registros. Esa regla depende de "los demás registros", que es el tercer nivel de validación. La pusimos en `OperacionesVehiculos`: la función `agregar` recorre el archivo con `GestorArchivos::recorrer` (función interna `buscarActivoPorPlaca`) y devuelve `ERR_PLACA_DUPLICADA` **antes** de guardar nada. El formato de la placa (6 o 7 alfanuméricos) sí es una regla de `Validaciones`.

---

## 10. Cosas que quedaron igual que en el Proyecto 2

Compatibilidad de los `.bin`, IDs desde 1 y nunca reutilizados, borrado lógico, acceso directo por ID (el menú sigue mostrando la línea `[DEBUG]` con el byte leído), límite de 50 resultados por listado, 3 órdenes abiertas por mecánico y todos los mensajes del sistema.
