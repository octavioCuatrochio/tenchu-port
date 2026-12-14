# Tenchu: Stealth Assassins — PC / Android port

A native port of the PlayStation game *Tenchu: Stealth Assassins* (USA, SLUS-00706) to PC (Linux, Termux)
and Android. It is not an emulator. The game's code is decompiled to C and recompiled. The PlayStation
libraries it used (Psy-Q: libgs, libgte, libgpu, libspu, libcd…) are reimplemented on top of SDL2, OpenGL ES
2.0 and OpenAL, through [PsyCross](https://github.com/OpenDriver2/PsyCross) and this project's own
`src/psyq`.

**No game data is included.** The repository holds code only. To play, you need your own copy of the game
disc as a `.bin` image; every model, texture, sound, movie and level is read from it at run time.

## Features

- All of the game's programs run natively: the menus, every mission, the movies (MDEC/STR) and the ending.
- **Native resolution**: the 3D scene renders at the screen's resolution instead of 320×240, without the
  PS1's seams between polygons.
- **Widescreen** during gameplay. The view is widened, not stretched, and the game's culling knows about
  the extra width.
- **No PS1 wobble**:
  - the stage geometry is drawn by a native GL renderer from the models' float coordinates, with a depth
    buffer (`TENCHU_NATIVE3D`, see [NATIVE_RENDER.md](NATIVE_RENDER.md));
  - characters and effects get sub-pixel precision from a PGXP-style cache (`TENCHU_PGXP`).
- **Longer draw distance**: 8× the original by default (`TENCHU_DRAWDIST`). The fog is stretched to match,
  and switched-off enemies inside the longer range are drawn where they stand.
- **Correct speed** at any refresh rate: the game runs at the PS1's 60 Hz pace and frames are presented with
  VSync (`TENCHU_TIMING`).
- **Android app**: an APK built on the phone itself (Termux), with on-screen touch controls including a
  right stick. Physical controllers work too.
- Optional **modern controls** (`TENCHU_MODERN=1`): camera-relative movement and a right-stick orbit camera.

Known problems and their status are tracked in [ISSUES.md](ISSUES.md).

## Building

### PC (Linux, or Termux on Android)

Requirements: CMake 3.16+, a C11/C++17 compiler, SDL2 and OpenAL development files, OpenGL ES 2.0
(Mesa on Linux).

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
./build/tenchu "/path/to/Tenchu - Stealth Assassins (USA).bin"
```

Keyboard: arrows = d-pad, X □, V ○, Z △, C ✕, Shift L1/R1, Ctrl L2/R2, Space SELECT, Enter START.
SDL game controllers are supported.

### Android APK

`android/build-apk.sh` builds `android/out/tenchu-debug.apk` (arm64, Android 7+) in Termux on the phone,
with no Android Studio, Gradle or NDK. On the first run it installs the Termux packages it needs and
downloads SDL2, openal-soft and the Android platform jar into `android/deps/`. See
[android/README.md](android/README.md).

Put your disc image in `/sdcard/Tenchu/` (or the app's own folder,
`/sdcard/Android/data/com.tenchu.port/files/`) and start the app.

## Options

Settings are environment variables. On Android, put `KEY=VALUE` lines in `/sdcard/Tenchu/tenchu_env.txt`.

| Variable | Default | Meaning |
|---|---|---|
| `TENCHU_RES` | screen | 3D scene size: `native`/`psx` (320×240), a multiplier `2`..`8`, or the window size |
| `TENCHU_WIDE` | on | `0`: 4:3 gameplay as on the PS1 |
| `TENCHU_DRAWDIST` | `8` | draw distance multiplier, `1` = the PS1 exactly |
| `TENCHU_NATIVE3D` | on | `0`: stage geometry through the emulated PS1 path |
| `TENCHU_PGXP` | on | `0`: integer (wobbly) PS1 vertex positions |
| `TENCHU_SEAMFIX` | on | `0`: no polygon-edge expansion |
| `TENCHU_MODERN` | off | `1`: camera-relative movement and right-stick camera |
| `TENCHU_VSYNC`, `TENCHU_TIMING` | | frame pacing (see ISSUES.md) |
| `TENCHU_WINDOW` | | PC window size, e.g. `1280x720` |
| `TENCHU_NOMOVIES` | | `1`: skip the movies |

Testing aids: `TENCHU_BOOT`/`TENCHU_STAGE` start a program or mission directly. `TENCHU_PAD` scripts pad
presses, `TENCHU_SHOT` saves screenshots, and `TENCHU_CLOCK=vblank` makes both count real time. The
`TENCHU_N3D*` variables are debugging switches for the native renderer.

## Layout

| Path | Contents |
|---|---|
| `src/game/<program>/` | the decompiled game code, one folder per PS1 program (`main`, `menu`, `ending`, `slus`) |
| `src/gen/` | generated declarations: globals and functions at their PS1 addresses |
| `src/psyq/` | reimplemented Psy-Q libraries: libgs (TMD renderer, the native 3D renderer, PGXP camera), others |
| `src/port/` | the port layer: PS1 memory mapping, program loading, draw distance, modern controls, Android glue |
| `third_party/PsyCross/` | PsyCross (SDL2/GLES2 PS1 GPU, GTE, SPU, CD, pad), with this port's changes |
| `android/` | APK build script, Java activity and touch controls, manifest and resources |
| `tools/` | the decompiler output converter and helper scripts |
| `ISSUES.md`, `NATIVE_RENDER.md` | open issues and decisions; the native renderer's design and checklist |

### How it runs

The PS1 address space is mapped at its real addresses (`0x80000000`, 2 MB of RAM). Pointers the game
stores in its data stay valid, and the decompiled code reads and writes memory as it did on the console.
The game's own executables are loaded from the disc into that memory, but only for their data. All of their
code runs as compiled C from `src/game`.

## Legal

This project is not affiliated with or endorsed by the game's developers or publishers. *Tenchu* and all
related names are trademarks of their respective owners. The repository contains no game assets; you must
own the game to use it.

## Credits

- [PsyCross](https://github.com/OpenDriver2/PsyCross) (MIT): Psy-Q compatible PS1 library layer on SDL2/OpenGL.
- [SDL2](https://www.libsdl.org/) and [OpenAL Soft](https://openal-soft.org/), used by the builds.
- The PGXP idea of keeping sub-pixel vertex precision comes from the PCSX/Beetle PGXP work.
