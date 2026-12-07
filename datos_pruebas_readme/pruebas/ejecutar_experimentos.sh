#!/bin/bash
# Casos de Uso 4, 5 y 6 y experimentos de las preguntas de analisis.
# Trabaja en una COPIA temporal del proyecto, asi el codigo original no se toca.
RAIZ=$(cd "$(dirname "$0")/.." && pwd)
P="$RAIZ/pruebas"
T=$(mktemp -d)
cp -r "$RAIZ"/. "$T"/ && cd "$T" && make clean > /dev/null
COMPILAR="g++ -std=c++17 -Wall -Wextra -I."

# ---- Caso de Uso 5: compilacion incremental ----
{
echo "\$ make clean ; make"
make 2>&1 | grep -c "g++" | sed 's/^/archivos compilados (.cpp -> .o) + enlace: /'
echo; echo "\$ (se modifica SOLO repuestos/Repuesto.cpp)  ; make"
echo "// cambio de prueba" >> repuestos/Repuesto.cpp
make 2>&1 | sed 's/-std=c++17 -Wall -Wextra -I. -MMD -MP//; s/main.o .*vehiculos\/Vehiculo.o/(todos los .o)/'
echo; echo "\$ make    (sin cambiar nada)"
make 2>&1
} > "$P/salida_cu5.txt"

# ---- Caso de Uso 6: Validaciones v; en main.cpp ----
cp main.cpp main.bak
sed -i 's|^int main|#include "utilidades/Validaciones.hpp"\nint main|; s|    bool eco = false;|    Validaciones v;\n    bool eco = false;|' main.cpp
{ echo "\$ make    (con 'Validaciones v;' agregado en main.cpp)"; make 2>&1 | grep -E "error|note" ; } > "$P/salida_cu6.txt"
cp main.bak main.cpp; touch main.cpp

# ---- Caso de Uso 4 y pregunta 2: cambios que rompen el static_assert ----
cp vehiculos/Vehiculo.hpp vehiculos/Vehiculo.bak
probar() {
  cp vehiculos/Vehiculo.bak vehiculos/Vehiculo.hpp
  python3 - "$2" <<'PY'
import sys
p='vehiculos/Vehiculo.hpp'; s=open(p).read()
k='    time_t fechaUltimaModificacion;\n'
s=s.replace(k,k+sys.argv[1]+'\n',1)
if '#include <string>' not in s: s=s.replace('#include','#include <string>\n#include',1)
open(p,'w').write(s)
PY
  echo "##### $1   (se agrego a Vehiculo:  $2 )"
  $COMPILAR -c vehiculos/Vehiculo.cpp -o /dev/null 2>&1 | grep -E "static assertion"
  echo
}
{
probar "Caso de Uso 4: atributo std::string" "std::string apodo;"
probar "Pregunta 2a: funcion virtual" "public: virtual void saludar() {} private:"
probar "Pregunta 2b: destructor vacio" "public: ~Vehiculo() {} private:"
probar "Pregunta 2c: constructor de copia propio" "public: Vehiculo(const Vehiculo &otro) { id = otro.id; } private:"
} > "$P/salida_cu4.txt"
cp vehiculos/Vehiculo.bak vehiculos/Vehiculo.hpp
echo "revertido: $($COMPILAR -c vehiculos/Vehiculo.cpp -o /dev/null && echo compila bien)" >> "$P/salida_cu4.txt"

# ---- Pregunta 1: un metodo template implementado en un .cpp ----
cp persistencia/GestorArchivos.hpp h.bak; cp persistencia/GestorArchivos.cpp c.bak
python3 - <<'PY'
h=open('persistencia/GestorArchivos.hpp').read()
a=h.index('    template <typename T>\n    static Resultado leerPorID')
i=h.index('{',a); n=0
for j in range(i,len(h)):
    if h[j]=='{': n+=1
    elif h[j]=='}':
        n-=1
        if n==0: break
firma=h[a:i].rstrip()
open('persistencia/GestorArchivos.hpp','w').write(h[:a]+firma+';'+h[j+1:])
f=firma.replace('static Resultado leerPorID','Resultado GestorArchivos::leerPorID').strip()
open('persistencia/GestorArchivos.cpp','a').write('\n'+f+' '+h[i:j+1]+'\n')
PY
{ echo "\$ make    (leerPorID declarado en el .hpp pero implementado en GestorArchivos.cpp)"
  make 2>&1 | grep -E "undefined reference|ld returned" | sed 's|/usr/bin/ld: ||' | head -6; } > "$P/salida_pregunta1.txt"
cd /; rm -rf "$T"
echo "experimentos listos"
