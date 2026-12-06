#!/bin/bash
# Caso de Uso 3 (se ejecuta desde la carpeta del proyecto, despues de hacer make)
RAIZ=$(cd "$(dirname "$0")/.." && pwd)
OBJ=$(ls $RAIZ/*/*.o | grep -v "/interfaz/")
rm -rf "$RAIZ/pruebas/trabajo3" && mkdir -p "$RAIZ/pruebas/trabajo3" && cp -r "$RAIZ/datos" "$RAIZ/pruebas/trabajo3/datos"
g++ -std=c++17 -Wall -Wextra -I"$RAIZ" -o "$RAIZ/pruebas/trabajo3/caso3" "$RAIZ/pruebas/caso3_setters.cpp" $OBJ || exit 1
( cd "$RAIZ/pruebas/trabajo3" && ./caso3 > "$RAIZ/pruebas/salida_cu3.txt" )
rm -rf "$RAIZ/pruebas/trabajo3"
echo "caso 3 listo"
