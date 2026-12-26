#!/bin/sh
# Compila los shims x86_64 de Kero Blaster v2.2 final.
# Uso: ./build-shims.sh [directorio_salida]   (defecto: ./salida)
set -eu
OUT="${1:-./salida}"
mkdir -p "$OUT/fake" "$OUT/real"
CC="${CC:-gcc}"
$CC -shared -fPIC -O2 -o "$OUT/libkero-shim.so" kero-shim.c -ldl
$CC -shared -fPIC -O2 -Wl,-soname,libpulse.so.0 -o "$OUT/libpulse.so.0" fake-libpulse.c
$CC -shared -fPIC -O2 -o "$OUT/fake/libasound.so.2" fake-libasound.c
$CC -shared -fPIC -O2 -o "$OUT/real/libasound.so.2" real-libasound.c -ldl
echo "Shims en $OUT: libkero-shim.so libpulse.so.0 fake/libasound.so.2 real/libasound.so.2"
