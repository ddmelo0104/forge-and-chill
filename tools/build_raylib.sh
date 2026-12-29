#!/bin/bash
# Compila a raylib estática para Linux (testes) e Windows (jogo final)
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/third_party/raylib/src"
DEFS="-DPLATFORM_DESKTOP -DGRAPHICS_API_OPENGL_33 -D_GLFW_X11 -DSUPPORT_CUSTOM_FRAME_CONTROL=0"
# o jogo tem a propria foto (F12): desliga a captura e o gravador de GIF embutidos
sed -i -E 's|^#define (SUPPORT_SCREEN_CAPTURE\|SUPPORT_GIF_RECORDING)|//#define \1|' "$SRC/config.h"
mkdir -p "$ROOT/build/rl-linux" "$ROOT/build/rl-win"
for f in rcore rglfw rmodels rshapes rtext rtextures raudio utils; do
  gcc -O2 -w -std=gnu99 $DEFS -D_GNU_SOURCE -I"$SRC" -I"$SRC/external/glfw/include" -c "$SRC/$f.c" -o "$ROOT/build/rl-linux/$f.o" &
  x86_64-w64-mingw32-gcc-posix -O2 -w -std=gnu99 -DPLATFORM_DESKTOP -DGRAPHICS_API_OPENGL_33 -I"$SRC" -I"$SRC/external/glfw/include" -c "$SRC/$f.c" -o "$ROOT/build/rl-win/$f.o" &
done; wait
rm -f "$ROOT/build/libraylib-linux.a" "$ROOT/build/libraylib-win.a"
ar rcs "$ROOT/build/libraylib-linux.a" "$ROOT"/build/rl-linux/*.o
x86_64-w64-mingw32-ar rcs "$ROOT/build/libraylib-win.a" "$ROOT"/build/rl-win/*.o
ls -la "$ROOT"/build/*.a
