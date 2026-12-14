cmake_minimum_required(VERSION 3.16)
project(tenchu_pc C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# PsyCross: Psy-Q compatible PS1 libraries on SDL2 + OpenGL + OpenAL
add_subdirectory(third_party/PsyCross)
# Renderer: OpenGL ES 2.0 on every platform (SDL ES 2 context: Mesa on Linux, ANGLE on Windows, Android).
# OFF: PsyCross's own choice (desktop OpenGL 3.x through glad; ES 3 on Android).
option(TENCHU_GLES2 "Render with OpenGL ES 2.0 on every platform" ON)
if(TENCHU_GLES2)
  target_compile_definitions(psycross_static PUBLIC PSYX_GLES2=1)
endif()
# PsyCross globs "*.c", which misses its upper-case LIBGPU.C, LIBCD.C... on case-sensitive file systems
file(GLOB PSYCROSS_UPPER_C "${CMAKE_CURRENT_SOURCE_DIR}/third_party/PsyCross/src/*/*.C")
set_source_files_properties(${PSYCROSS_UPPER_C} PROPERTIES LANGUAGE C)
target_sources(psycross_static PRIVATE ${PSYCROSS_UPPER_C})

# Game code: generated data/stubs + ported functions + port support
file(GLOB_RECURSE TENCHU_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gen/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/port/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/psyq/*.c")
# A program being translated can be left out of a build dir: -DTENCHU_SKIP_PROGS="ending;slus"
set(TENCHU_SKIP_PROGS "" CACHE STRING "programs (src/game/<prog>, src/gen/<prog>_*) left out of this build")
foreach(prog IN LISTS TENCHU_SKIP_PROGS)
    list(FILTER TENCHU_SRC EXCLUDE REGEX "/src/game/${prog}/|/src/gen/${prog}_")
endforeach()
# Android APK (android/build-apk.sh): the game is libmain.so, started by SDL's Java activity through SDL_main
# (src/port/android_app.c); no Termux libraries (execinfo: android/shim/execinfo.h + android_app.c instead)
option(TENCHU_ANDROID_APP "Build the game as libmain.so for the Android APK (android/build-apk.sh)" OFF)
if(TENCHU_ANDROID_APP)
  add_library(tenchu SHARED ${TENCHU_SRC})
  set_target_properties(tenchu PROPERTIES OUTPUT_NAME main)
  target_compile_definitions(tenchu PRIVATE TENCHU_ANDROID_APP=1)
  target_include_directories(tenchu PRIVATE android/shim)
  target_link_libraries(tenchu PRIVATE log android)
  # the scratchpad is at 0x81C00000 on every platform (SPAD() in common.h; 0x1F800000 is ART's heap)
else()
  add_executable(tenchu ${TENCHU_SRC})
  target_link_options(tenchu PRIVATE -rdynamic)
endif()
target_include_directories(tenchu PRIVATE src)
# PS1 game code relies on wrapping signed overflow and on loose pointer/int casts
target_compile_options(tenchu PRIVATE -fno-omit-frame-pointer -fwrapv -fsigned-char -fno-strict-aliasing
    -Wno-deprecated-non-prototype -Wint-conversion -Wno-error=int-conversion -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -Wno-pointer-sign)
target_link_libraries(tenchu PRIVATE psycross_static)
if(NOT TENCHU_ANDROID_APP AND (CMAKE_SYSTEM_NAME STREQUAL "Android" OR EXISTS "/data/data/com.termux"))
  target_link_libraries(tenchu PRIVATE execinfo)   # backtrace() on Termux
endif()

# Termux reports __ANDROID__, which sends PsyCross down its (unmaintained) Android-app path.
# Termux is a desktop-style Linux with X11, the same path the PC build uses.
if(CMAKE_SYSTEM_NAME STREQUAL "Android" OR EXISTS "/data/data/com.termux")
  target_compile_options(psycross_static PRIVATE -U__ANDROID__)
  target_compile_options(tenchu PRIVATE -U__ANDROID__)
endif()
# Newer clang/gcc reject some narrowing conversions PsyCross relies on
target_compile_options(psycross_static PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wno-c++11-narrowing>)

# Movie (STR / MDEC) playback test through PsyCross, not part of the game: cmake --build <dir> --target str_test
add_executable(str_test EXCLUDE_FROM_ALL src/test/str_test.c)
target_include_directories(str_test PRIVATE src)
target_link_libraries(str_test PRIVATE psycross_static pthread)
if(EXISTS "/data/data/com.termux" AND NOT TENCHU_ANDROID_APP)
  target_link_libraries(str_test PRIVATE execinfo)
endif()
target_link_options(str_test PRIVATE -rdynamic)
if(CMAKE_SYSTEM_NAME STREQUAL "Android" OR EXISTS "/data/data/com.termux")
  target_compile_options(str_test PRIVATE -U__ANDROID__)
endif()
