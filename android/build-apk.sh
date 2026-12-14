#!/data/data/com.termux/files/usr/bin/bash
# Builds the Android APK of the Tenchu port entirely on a phone, in Termux (aarch64).
#
#   android/build-apk.sh            full build -> android/out/tenchu-debug.apk
#   JOBS=4 android/build-apk.sh     more parallel compile jobs (default 2: the phone's memory)
#   GAME_CMAKE_ARGS="-DTENCHU_GLES2=ON" android/build-apk.sh   renderer and other options for the game
#   CLEAN=1 android/build-apk.sh    rebuild SDL2 / OpenAL / the game from scratch
#
# Nothing of Termux ends up in the APK: the native code is compiled with Termux's clang against a private
# sysroot (build-android/sysroot: the NDK headers of Termux's ndk-sysroot package, the Khronos GL/EGL
# headers, and the device's own /system/lib64 libraries to link with), every .so has its RUNPATH removed,
# and the only bundled non-system library is libc++_shared.so (from Termux's libc++ package: the NDK's
# libc++, built by NDK r30, needing libc/libm/libdl only).
#
# Downloads (once, kept in android/deps, checksums verified):
#   SDL2 2.32.10 release tarball (libsdl-org GitHub), openal-soft 1.25.2 (kcat GitHub tag),
#   Android SDK Platform 34 (dl.google.com, official SDK repository: android.jar only),
#   cpu-features.c/.h from the AOSP NDK sources (android.googlesource.com, ndk-r25-release; SDL2 needs it).
# Termux packages used: clang, cmake, ninja, openjdk (javac), d8, aapt2, aapt, apksigner, zipalign
# (in the aapt package), patchelf, ndk-sysroot, libc++, libglvnd-dev (GL/EGL headers), python.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/.." && pwd)"
DEPS="$HERE/deps"
OUT="$HERE/out"
BUILD="${BUILD:-$ROOT/build-android}"
JOBS="${JOBS:-2}"
API=24                      # minSdk (native code targets android24)
PKG=com.tenchu.port
SR="$BUILD/sysroot"
STAGE="$BUILD/stage"        # installed SDL2 / OpenAL (headers, cmake packages, .so)
GREP=/data/data/com.termux/files/usr/bin/grep

SDL_VER=2.32.10
SDL_SHA256=5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165
AL_VER=1.25.2
AL_SHA256=fb27e5839aa11f0e5b9d33756965291fad5d6909ab928ea1f796f4a1a6877894
PLAT_ZIP=platform-34-ext7_r03.zip
PLAT_SHA1=1f2e9478d6a7601425ceaa553311dc43191f103d
CPUF_SHA256_C=ab4b8f1d2ef649069867a33540928d8ab8fa0eb1873b53f146629f656d7cfe18
CPUF_SHA256_H=7867cc62277f04859e8eeb33573996f18839b577f8ec874b0818d92aeee20726

log() { printf '\n== %s\n' "$*"; }
die() { printf 'ERROR: %s\n' "$*" >&2; exit 1; }

# ---------------------------------------------------------------------------------------------- tools
log "tools"
need=()
for t in clang:clang cmake:cmake ninja:ninja javac:openjdk-21 d8:d8 aapt2:aapt2 aapt:aapt apksigner:apksigner \
         zipalign:aapt patchelf:patchelf python3:python keytool:openjdk-21 unzip:unzip curl:curl; do
    command -v "${t%%:*}" >/dev/null || need+=("${t##*:}")
done
for p in ndk-sysroot libc++ libglvnd-dev; do dpkg -s "$p" >/dev/null 2>&1 || need+=("$p"); done
if ((${#need[@]})); then pkg install -y "${need[@]}"; fi

# ---------------------------------------------------------------------------------------------- downloads
log "downloads"
mkdir -p "$DEPS"
fetch() {   # url file sha-tool sum
    local url=$1 f="$DEPS/$2" tool=$3 sum=$4
    if [ ! -f "$f" ] || [ "$($tool "$f" | cut -d' ' -f1)" != "$sum" ]; then
        echo "fetching $url"
        curl -fL --retry 3 -o "$f.part" "$url"
        mv "$f.part" "$f"
    fi
    [ "$($tool "$f" | cut -d' ' -f1)" = "$sum" ] || die "checksum mismatch: $f"
}
fetch "https://github.com/libsdl-org/SDL/releases/download/release-$SDL_VER/SDL2-$SDL_VER.tar.gz" \
      "SDL2-$SDL_VER.tar.gz" sha256sum $SDL_SHA256
fetch "https://github.com/kcat/openal-soft/archive/refs/tags/$AL_VER.tar.gz" \
      "openal-soft-$AL_VER.tar.gz" sha256sum $AL_SHA256
fetch "https://dl.google.com/android/repository/$PLAT_ZIP" platform-34.zip sha1sum $PLAT_SHA1
for f in c h; do
    sumvar=CPUF_SHA256_${f^^}
    if [ ! -f "$DEPS/cpu-features.$f" ] || [ "$(sha256sum "$DEPS/cpu-features.$f" | cut -d' ' -f1)" != "${!sumvar}" ]; then
        curl -fsL "https://android.googlesource.com/platform/ndk/+/refs/heads/ndk-r25-release/sources/android/cpufeatures/cpu-features.$f?format=TEXT" \
            | base64 -d > "$DEPS/cpu-features.$f"
    fi
    [ "$(sha256sum "$DEPS/cpu-features.$f" | cut -d' ' -f1)" = "${!sumvar}" ] || die "checksum mismatch: cpu-features.$f"
done
ANDROID_JAR="$DEPS/android-34.jar"
if [ ! -f "$ANDROID_JAR" ]; then
    unzip -p "$DEPS/platform-34.zip" android-34/android.jar > "$ANDROID_JAR.part" && mv "$ANDROID_JAR.part" "$ANDROID_JAR"
fi

if [ "${CLEAN:-0}" = 1 ]; then
    python3 -c 'import shutil,sys; [shutil.rmtree(p, ignore_errors=True) for p in sys.argv[1:]]' \
        "$BUILD/src" "$BUILD/sdl2" "$BUILD/openal" "$BUILD/game" "$STAGE" "$SR" "$BUILD/apk"
fi
mkdir -p "$BUILD/src"
[ -d "$BUILD/src/SDL2-$SDL_VER" ] || tar -C "$BUILD/src" -xzf "$DEPS/SDL2-$SDL_VER.tar.gz"
[ -d "$BUILD/src/openal-soft-$AL_VER" ] || tar -C "$BUILD/src" -xzf "$DEPS/openal-soft-$AL_VER.tar.gz"
# SDL2's CMake takes cpu-features from ${ANDROID_NDK}/sources/android/cpufeatures
NDKSHIM="$BUILD/ndk-shim"
mkdir -p "$NDKSHIM/sources/android/cpufeatures"
cp -f "$DEPS/cpu-features.c" "$DEPS/cpu-features.h" "$NDKSHIM/sources/android/cpufeatures/"

# ---------------------------------------------------------------------------------------------- sysroot
log "sysroot"
python3 -I - "$SR" <<'EOF'
import os, shutil, subprocess, sys
sr = sys.argv[1]
prefix = os.environ.get("PREFIX", "/data/data/com.termux/files/usr")
inc = os.path.join(prefix, "include")
def files_of(pkg):
    out = subprocess.run(["dpkg", "-L", pkg], capture_output=True, text=True, check=True).stdout.split("\n")
    return [f for f in out if os.path.isfile(f)]
want = [f for f in files_of("ndk-sysroot")]
want += [f for f in files_of("libglvnd-dev") if f.startswith(inc + "/") and
         f[len(inc) + 1:].split("/")[0] in ("GLES", "GLES2", "GLES3", "EGL", "KHR")]
n = 0
for f in want:
    if f.startswith(inc + "/"):
        dst = os.path.join(sr, "usr/include", f[len(inc) + 1:])
    elif f.startswith(prefix + "/lib/") and f.endswith((".a", ".o")):
        dst = os.path.join(sr, "usr/lib", os.path.basename(f))
    else:
        continue
    if not os.path.exists(dst) or os.path.getmtime(dst) < os.path.getmtime(f):
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copy2(f, dst)
        n += 1
lib = os.path.join(sr, "usr/lib")
os.makedirs(lib, exist_ok=True)
# the device's system libraries, to link against (only their sonames end up in the .so files)
for name in ("libc", "libm", "libdl", "liblog", "libandroid", "libEGL", "libGLESv1_CM", "libGLESv2",
             "libGLESv3", "libOpenSLES", "libaaudio", "libz", "libjnigraphics"):
    link = os.path.join(lib, name + ".so")
    if not os.path.lexists(link):
        os.symlink("/system/lib64/" + name + ".so", link)
shutil.copy2(os.path.join(prefix, "lib/libc++_shared.so"), os.path.join(lib, "libc++_shared.so"))
print("sysroot:", sr, "(%d files updated)" % n)
EOF

TOOLCHAIN="$BUILD/toolchain.cmake"
cat > "$TOOLCHAIN" <<EOF
# generated by android/build-apk.sh: Termux clang -> Android API $API app libraries (no Termux paths)
set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_SYSROOT "$SR")
set(CMAKE_C_COMPILER_TARGET aarch64-linux-android$API)
set(CMAKE_CXX_COMPILER_TARGET aarch64-linux-android$API)
set(CMAKE_FIND_ROOT_PATH "$SR" "$STAGE")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
set(CMAKE_PREFIX_PATH "$STAGE")
set(ANDROID TRUE)
set(ANDROID_NDK "$NDKSHIM")
set(ANDROID_PLATFORM android-$API)
set(ANDROID_ABI arm64-v8a)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_C_FLAGS_INIT "-fPIC")
set(CMAKE_CXX_FLAGS_INIT "-fPIC")
# 16 KB page alignment (Android 15+ devices with 16 KB pages); no undefined symbols in libraries
set(CMAKE_SHARED_LINKER_FLAGS_INIT "-Wl,-z,max-page-size=16384 -Wl,--no-undefined -Wl,--build-id=sha1")
EOF

cm() {  # cmake configure + build + (optional) install
    local src=$1 bld=$2; shift 2
    cmake -S "$src" -B "$bld" -G Ninja -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN" -DCMAKE_BUILD_TYPE=Release \
          -DCMAKE_INSTALL_PREFIX="$STAGE" "$@"
    cmake --build "$bld" -j "$JOBS"
}

# ---------------------------------------------------------------------------------------------- SDL2
log "SDL2 $SDL_VER"
if [ ! -f "$STAGE/lib/libSDL2.so" ] || [ ! -f "$BUILD/sdl2/.installed" ]; then
    cm "$BUILD/src/SDL2-$SDL_VER" "$BUILD/sdl2" -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TEST=OFF \
       -DSDL2_DISABLE_SDL2MAIN=ON -DSDL_HIDAPI=ON -DSDL_VULKAN=OFF
    cmake --install "$BUILD/sdl2" >/dev/null
    touch "$BUILD/sdl2/.installed"
fi

# ---------------------------------------------------------------------------------------------- OpenAL
log "openal-soft $AL_VER"
if [ ! -f "$STAGE/lib/libopenal.so" ] || [ ! -f "$BUILD/openal/.installed" ]; then
    cm "$BUILD/src/openal-soft-$AL_VER" "$BUILD/openal" -DALSOFT_UTILS=OFF -DALSOFT_EXAMPLES=OFF \
       -DALSOFT_TESTS=OFF -DALSOFT_INSTALL_CONFIG=OFF -DALSOFT_INSTALL_HRTF_DATA=OFF \
       -DALSOFT_INSTALL_AMBDEC_PRESETS=OFF -DALSOFT_INSTALL_UTILS=OFF -DALSOFT_INSTALL_EXAMPLES=OFF \
       -DALSOFT_REQUIRE_OPENSL=ON -DALSOFT_BACKEND_OBOE=OFF -DALSOFT_BACKEND_SDL2=OFF -DALSOFT_BACKEND_SDL3=OFF \
       -DALSOFT_BACKEND_PIPEWIRE=OFF -DALSOFT_BACKEND_PULSEAUDIO=OFF -DALSOFT_BACKEND_ALSA=OFF \
       -DALSOFT_BACKEND_JACK=OFF -DALSOFT_BACKEND_OSS=OFF -DALSOFT_BACKEND_SNDIO=OFF \
       -DALSOFT_BACKEND_PORTAUDIO=OFF -DALSOFT_BACKEND_WAVE=OFF -DALSOFT_NO_CONFIG_UTIL=ON
    cmake --install "$BUILD/openal" >/dev/null
    touch "$BUILD/openal/.installed"
fi

# APK libraries are loaded by file name (lib/arm64-v8a/libX.so): make the sonames, and so the NEEDED
# entries of libmain.so, plain libSDL2.so / libopenal.so instead of the versioned libSDL2.so.10 / libopenal.so.1
for l in libSDL2.so libopenal.so; do
    patchelf --set-soname "$l" "$(readlink -f "$STAGE/lib/$l")"
done

# ---------------------------------------------------------------------------------------------- game
log "game (libmain.so)"
GAME_ARGS=(${GAME_CMAKE_ARGS:-})
if [ -z "${GAME_CMAKE_ARGS+x}" ] && $GREP -q TENCHU_GLES2 "$ROOT/CMakeLists.txt"; then
    GAME_ARGS=(-DTENCHU_GLES2=ON)       # the renderer for Android: OpenGL ES 2.0
fi
echo "game options: ${GAME_ARGS[*]:-(none)}"
cm "$ROOT" "$BUILD/game" -DTENCHU_ANDROID_APP=ON -DCMAKE_BUILD_TYPE=RelWithDebInfo "${GAME_ARGS[@]}" \
   -DSDL2_DIR="$STAGE/lib/cmake/SDL2" -DOpenAL_DIR="$STAGE/lib/cmake/OpenAL"

# ---------------------------------------------------------------------------------------------- native libs
log "native libraries"
APKDIR="$BUILD/apk"
LIBDIR="$APKDIR/root/lib/arm64-v8a"
python3 -c 'import shutil,sys; shutil.rmtree(sys.argv[1], ignore_errors=True)' "$APKDIR/root"
mkdir -p "$LIBDIR"
cp "$BUILD/game/libmain.so" "$LIBDIR/"
cp -L "$STAGE/lib/libSDL2.so" "$LIBDIR/libSDL2.so"
cp -L "$STAGE/lib/libopenal.so" "$LIBDIR/libopenal.so"
cp "$SR/usr/lib/libc++_shared.so" "$LIBDIR/"
ok_needed='^(libc|libm|libdl|liblog|libandroid|libEGL|libGLESv1_CM|libGLESv2|libGLESv3|libOpenSLES|libaaudio|libz|libjnigraphics|libc\+\+_shared|libSDL2|libopenal)\.so$'
for so in "$LIBDIR"/*.so; do
    patchelf --remove-rpath "$so"
    llvm-strip --strip-debug "$so" 2>/dev/null || true
    dyn=$(readelf -d "$so")
    $GREP -q -E 'RPATH|RUNPATH' <<<"$dyn" && die "$so still has a RUNPATH"
    for n in $(readelf -d "$so" | sed -n 's/.*NEEDED.*\[\(.*\)\]/\1/p'); do
        [[ "$n" =~ $ok_needed ]] || die "$(basename "$so") needs $n, which is neither a system library nor bundled"
    done
    printf '  %-20s %8d KB  NEEDED: %s\n' "$(basename "$so")" $(( $(stat -c %s "$so") / 1024 )) \
        "$(readelf -d "$so" | sed -n 's/.*NEEDED.*\[\(.*\)\]/\1/p' | tr '\n' ' ')"
done
# SDL_main must be exported for SDLActivity
syms=$(readelf --dyn-syms -W "$LIBDIR/libmain.so")      # (not piped into grep -q: pipefail + SIGPIPE)
$GREP -q ' SDL_main$' <<<"$syms" || die "libmain.so does not export SDL_main"

# ---------------------------------------------------------------------------------------------- Java
log "java"
JBUILD="$APKDIR/java"
python3 -c 'import shutil,sys; shutil.rmtree(sys.argv[1], ignore_errors=True)' "$JBUILD"
mkdir -p "$JBUILD/src" "$JBUILD/classes" "$JBUILD/dex"
cp -r "$BUILD/src/SDL2-$SDL_VER/android-project/app/src/main/java/org" "$JBUILD/src/"
cp -r "$HERE/java/com" "$JBUILD/src/"
# resources: compile, link with the manifest (also writes R.java)
aapt2 compile --dir "$HERE/res" -o "$JBUILD/res.zip"
aapt2 link -o "$JBUILD/base.apk" -I "$ANDROID_JAR" --manifest "$HERE/AndroidManifest.xml" \
      --min-sdk-version $API --target-sdk-version 34 --version-code 1 --version-name 0.1 \
      --java "$JBUILD/src" "$JBUILD/res.zip"
python3 -c '
import os, sys
for d, _, fs in os.walk(sys.argv[1]):
    for f in fs:
        if f.endswith(".java"): print(os.path.join(d, f))' "$JBUILD/src" > "$JBUILD/sources.txt"
# java.* from the JDK's Java 8 API (--release 8: android.jar's LambdaMetafactory stub cannot back lambdas),
# android.* from android.jar; d8 desugars the lambdas
javac -nowarn -Xlint:none --release 8 -cp "$ANDROID_JAR" -encoding UTF-8 \
      -d "$JBUILD/classes" @"$JBUILD/sources.txt" || die "javac failed"
python3 -c '
import os, sys
for d, _, fs in os.walk(sys.argv[1]):
    for f in fs:
        if f.endswith(".class"): print(os.path.join(d, f))' "$JBUILD/classes" > "$JBUILD/classes.txt"
[ -s "$JBUILD/classes.txt" ] || die "javac produced no classes"
d8 --release --min-api $API --lib "$ANDROID_JAR" --output "$JBUILD/dex" @"$JBUILD/classes.txt"

# ---------------------------------------------------------------------------------------------- package
log "package"
mkdir -p "$OUT"
UNSIGNED="$APKDIR/unsigned.apk"
cp "$JBUILD/base.apk" "$UNSIGNED"
cp "$JBUILD/dex/classes.dex" "$APKDIR/root/"
# native libraries stored uncompressed (extractNativeLibs=false: loaded straight from the APK, page aligned)
python3 -I - "$UNSIGNED" "$APKDIR/root" <<'EOF'
import os, sys, zipfile
apk, root = sys.argv[1], sys.argv[2]
with zipfile.ZipFile(apk, "a") as z:
    z.write(os.path.join(root, "classes.dex"), "classes.dex", zipfile.ZIP_DEFLATED)
    libs = os.path.join(root, "lib/arm64-v8a")
    for f in sorted(os.listdir(libs)):
        z.write(os.path.join(libs, f), "lib/arm64-v8a/" + f, zipfile.ZIP_STORED)
EOF
ALIGNED="$APKDIR/aligned.apk"
zipalign -f -P 16 4 "$UNSIGNED" "$ALIGNED"     # -P 16: .so files on 16 KB page boundaries
KS="$HERE/debug.keystore"
if [ ! -f "$KS" ]; then
    keytool -genkeypair -keystore "$KS" -storepass android -keypass android -alias androiddebugkey \
            -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Android Debug,O=Android,C=US" >/dev/null
fi
apksigner sign --ks "$KS" --ks-pass pass:android --key-pass pass:android --ks-key-alias androiddebugkey \
          --out "$OUT/tenchu-debug.apk" "$ALIGNED"
apksigner verify "$OUT/tenchu-debug.apk"
zipalign -c -P 16 4 "$OUT/tenchu-debug.apk"
ls -la "$OUT/tenchu-debug.apk"
aapt dump badging "$OUT/tenchu-debug.apk" | $GREP -E "^(package|sdkVersion|targetSdkVersion|native-code|launchable)"
log "done: $OUT/tenchu-debug.apk"
