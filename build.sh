#!/bin/bash
# uso: ./build.sh [linux|win|wint|asan] [opt]  (win = .exe de entrega, sem roteiro de testes; wint = .exe com roteiro, para conferir no Wine)
cd "$(dirname "$0")"; T=${1:-linux}; O=${2:--O1}; mkdir -p build/$T
case $T in win*) W=1;; *) W=;; esac
if [ $W ]; then CXX=x86_64-w64-mingw32-g++-posix; WR=x86_64-w64-mingw32-windres; else CXX=g++; fi
FL="-std=c++17 $O -Wall -Wno-misleading-indentation -Wno-unused-variable -Wno-unused-but-set-variable -Ithird_party/raylib/src"; [ $W ] && FL="$FL -DNOMINMAX -D_WIN32_WINNT=0x0601"; [ $T = win ] && FL="$FL -DSEM_TESTE"; [ $T = asan ] && FL="$FL -g1 -fsanitize=address,undefined -fno-sanitize=vptr -fno-omit-frame-pointer"
stamp=build/$T/.flags; [ "$(cat $stamp 2>/dev/null)" = "$FL" ] || { rm -f build/$T/*.o; echo "$FL" > $stamp; }
for o in build/$T/*.o; do b=$(basename "$o" .o); [ "$b" = res ] || [ -f "src/$b.cpp" ] || rm -f "$o" "build/$T/$b.d"; done # objeto de fonte que nao existe mais
rm -f build/$T/.falhou; for f in src/*.cpp; do o=build/$T/$(basename ${f%.cpp}).o; need=0; [ ! -f $o ] && need=1; if [ $need = 0 ]; then for d in $f $(sed 's/\\//g;s/^[^:]*://' ${o%.o}.d 2>/dev/null); do [ $d -nt $o ] && need=1 && break; done; fi; [ $need = 1 ] && echo "$f"; done | xargs -P 4 -I{} sh -c "b=\$(basename {} .cpp); $CXX $FL -MMD -MF build/$T/\$b.d -c {} -o build/$T/\$b.o 2> build/$T/\$b.log || { echo ERRO {}; rm -f build/$T/\$b.o; touch build/$T/.falhou; }; grep -E 'error|warning' build/$T/\$b.log | head -12"
[ -f build/$T/.falhou ] && { echo "FALHOU: $T (nada foi ligado)"; exit 1; }
if [ $W ]; then [ -f res/app.rc ] && $WR res/app.rc -O coff -o build/$T/res.o; E=ForgeAndChill; [ $T = wint ] && E=ForgeTeste; $CXX -o build/$E.exe build/$T/*.o build/libraylib-win.a -static -s -lopengl32 -lgdi32 -lwinmm -mwindows; elif [ $T = asan ]; then $CXX -fsanitize=address,undefined -o build/forge-asan build/asan/*.o build/libraylib-linux.a -lGL -lm -lpthread -ldl -lrt -lX11; else $CXX -o build/forge-and-chill build/linux/*.o build/libraylib-linux.a -lGL -lm -lpthread -ldl -lrt -lX11; fi && echo "ok: $T"
