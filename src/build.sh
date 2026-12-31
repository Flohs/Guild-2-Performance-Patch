#!/bin/bash
# Builds build/g2path.dll (32-bit) with clang and lld. No Windows SDK and no C library needed. Run it in Git Bash.
# Looks for clang.exe and lld.exe in: $LLVM_BIN, the PATH, C:\Program Files\LLVM\bin, a Unity installation with WebGL support.
cd "$(dirname "$0")" || exit 1
L=""
for d in "$LLVM_BIN" "$(dirname "$(command -v clang 2>/dev/null)" 2>/dev/null)" "/c/Program Files/LLVM/bin" \
         "/c/Program Files/Unity/Hub/Editor/"*/Editor/Data/PlaybackEngines/WebGLSupport/BuildTools/Emscripten/llvm; do
  if [ -n "$d" ] && [ -x "$d/clang.exe" ] && [ -x "$d/lld.exe" ]; then L="$d"; break; fi
done
if [ -z "$L" ]; then echo "clang.exe and lld.exe not found. Install LLVM or set LLVM_BIN to the folder that holds them."; exit 1; fi
echo "using $L"; "$L/clang.exe" --version | head -1
mkdir -p build
# x87 with 80-bit long double: the game calculates in that precision, SSE would round differently
"$L/clang.exe" -target i686-pc-windows-msvc -march=i686 -mno-sse -mlong-double-80 -O2 -ffreestanding -fno-builtin -ffp-contract=off \
  -fno-stack-protector -mno-stack-arg-probe -Wall -Wno-unused-function -DIAT_GPA=0xadf150 -DIAT_GMH=0xadf094 -c g2path.c -o build/g2path.o || exit 1
"$L/lld.exe" -flavor link -dll -entry:DllMain@12 -nodefaultlib -machine:x86 -export:S -export:TR -export:PR -export:SC -out:build/g2path.dll build/g2path.o || exit 1
rm -f build/g2path.o build/g2path.lib
sha256sum build/g2path.dll
