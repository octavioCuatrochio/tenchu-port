# Tenchu port: Android APK

`android/build-apk.sh` builds `android/out/tenchu-debug.apk` (arm64-v8a, minSdk 24, targetSdk 34,
OpenGL ES 2.0) on the phone itself, in Termux. No Android Studio, Gradle or NDK download is needed.

    cd ~/tenchu/pc
    android/build-apk.sh                 # JOBS=2 by default; CLEAN=1 rebuilds everything
    GAME_CMAKE_ARGS="-DTENCHU_GLES2=ON" android/build-apk.sh   # game CMake options (default: -DTENCHU_GLES2=ON)

The first run installs the Termux packages it needs (`pkg install -y`), downloads the sources into
`android/deps/` (checksums checked) and builds into `build-android/`. Later runs only rebuild the game and
repackage.

## What the script does

1. **Tools** from the Termux repos: clang, cmake, ninja, openjdk-21 (javac, keytool), d8, aapt2, aapt
   (zipalign is part of it), apksigner, patchelf, ndk-sysroot, libc++, libglvnd-dev (Khronos headers).
2. **Downloads**: SDL2 2.32.10 (libsdl-org release tarball), openal-soft 1.25.2 (kcat's GitHub tag),
   Android SDK Platform 34 from dl.google.com (only `android.jar` is used), and `cpu-features.c/.h` from
   the AOSP NDK sources (SDL2's CMake build expects them from an NDK).
3. **Private sysroot** `build-android/sysroot`: the NDK headers of Termux's ndk-sysroot package plus the
   GLES/EGL/KHR headers, the NDK crt/libunwind archives, and symlinks to the device's `/system/lib64`
   libraries (libc, libm, libdl, liblog, libandroid, libEGL, libGLESv*, libOpenSLES, libaaudio) to link
   with. Termux's `$PREFIX/include` and `$PREFIX/lib` are not used, so nothing of Termux gets linked.
   `build-android/toolchain.cmake` points CMake at it (target `aarch64-linux-android24`).
4. **Native libraries** (CMake + Ninja): `libSDL2.so` (Android video/audio/joystick/HIDAPI backends),
   `libopenal.so` (OpenSL ES backend), the game as `libmain.so` (`-DTENCHU_ANDROID_APP=ON`), plus
   `libc++_shared.so` (Termux's libc++ package = NDK r30 libc++; it needs only libc/libm/libdl).
   The clang driver of Termux adds an RPATH to the sysroot; it is removed with patchelf, and the script
   fails if any library keeps a RUNPATH or needs a library that is neither a system one nor bundled.
5. **Java**: SDL's `org.libsdl.app` sources from the SDL2 tarball plus `java/com/tenchu/port/*`, compiled
   with javac against android.jar, dexed with d8.
6. **Package**: aapt2 compiles `res/` and links `AndroidManifest.xml`; classes.dex and
   `lib/arm64-v8a/*.so` (stored uncompressed, `extractNativeLibs=false`) are added; zipalign
   (`-P 16`: 16 KB page alignment), signed with `android/debug.keystore` (generated once; password
   `android`), checked with `apksigner verify`.

## The app

* **LauncherActivity** finds the disc image and starts the game. It looks for
  `Tenchu - Stealth Assassins (USA).bin` (or a single large `.bin`) in
  1. `/sdcard/Android/data/com.tenchu.port/files/`, the app's own folder (no permission needed;
     copy it there from a PC over USB or with `adb push`), then
  2. `/sdcard/Tenchu/` (Android 11+: needs "All files access", the app offers a button for it;
     Android 7-10: the storage permission).

  If nothing is found it says so and offers **Import disc image…**: the system file picker, then a copy
  into the app folder (~600 MB).
* **TenchuActivity** (SDLActivity) loads `libc++_shared`, `libopenal`, `libSDL2`, `libmain` and calls
  `SDL_main` with the disc path as argv[1]. Landscape, fullscreen, screen kept on. Back is trapped (it
  does not quit the game); leave with Home / recents.
* **Controls**: a game controller works through SDL (USB/Bluetooth, SDL's controller database). Without
  one, a translucent on-screen pad is drawn (d-pad, △○✕□, L1/L2/R1/R2, Select, Start); it sends the
  keyboard keys PsyCross maps to the pad. The PAD button at the top centre switches it between AUTO (hidden
  while a controller is connected, the default), ON and OFF; the choice is saved.
* **Files**: the working directory is the app folder above, so the memory card `0.MCD`, PsyCross's
  `Tenchu.log` and `tenchu-stderr.log` (everything the port prints; also in `adb logcat -s tenchu`) are
  there. Uninstalling the app deletes this folder, including the memory card (and an imported disc).

## Install

Copy `out/tenchu-debug.apk` to the phone's storage and open it with a file manager (allow "install
unknown apps" for that file manager), or `adb install out/tenchu-debug.apk`. Then put the disc image in
place as above.

## Native code notes

* `src/port/android_app.c` (compiled only with `TENCHU_ANDROID_APP`): `SDL_main`, PS1 memory mapped from a
  library constructor (before ART can claim 0x80000000), stdout/stderr to logcat + file, working
  directory, and `backtrace()` for the crash report (bionic has it only from API 33;
  `android/shim/execinfo.h`).
* **Scratchpad**: in an app process 0x1F800000 is inside ART's Java heap reservation, so the APK maps the
  PS1 scratchpad (and the I/O pages after it) at 0x81C00000 (`TENCHU_SCRATCHPAD_RELOC`).
  The scratchpad (PS1 0x1F800000, inside ART's heap reservation in an app) is mapped at 0x81C00000 on every
  platform: the translator writes scratchpad literals as SPAD(0x1F80xxxxu) and P() moves computed ones (src/common.h).
* PsyCross and the game are still built with `-U__ANDROID__` (PsyCross's desktop path, like the Termux
  build); the renderer is chosen by `-DTENCHU_GLES2=ON`.
* In an app process the crash handler (SIGSEGV) is installed through ART's sigchain, which passes faults
  that are not ART's own on to it.

## Not tested yet

The APK has not been started on a device (Termux cannot launch it). Checked: apksigner verify, zipalign,
aapt badging, readelf (NEEDED / no RUNPATH), and loading all four libraries in an ART process (dalvikvm):
the PS1 memory gets mapped and the crash handler receives SIGSEGV through ART's signal chain. Not checked:
GL ES context and rendering size, audio, controllers / touch pad, the launcher's import and storage-access
flows. Pausing and resuming is handled (SDL blocks the game thread while paused; vblanks, CD and audio are
suspended; a lost GL context is rebuilt on `SDL_RENDER_DEVICE_RESET`) and simulated on Termux with
`TENCHU_LIFECYCLE=<frame>[c]`, but not tried on a device (ISSUES.md 27).
