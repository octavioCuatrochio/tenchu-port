#!/data/data/com.termux/files/usr/bin/bash
# Syntax-check C files of the port with the build's flags:  tools/cc.sh file.c...
cd "$(dirname "$0")/.."
S=$(pwd)
exec clang -fsyntax-only -std=gnu11 -fwrapv -fsigned-char -fno-strict-aliasing -Wno-deprecated-non-prototype -Wint-conversion -Wno-error=int-conversion \
  -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -Wno-pointer-sign -U__ANDROID__ -ferror-limit=0 \
  -I"$S/src" -I"$S/third_party/PsyCross/include" -I"$S/third_party/PsyCross/include/psx" \
  -isystem /data/data/com.termux/files/usr/include/SDL2 "$@"
