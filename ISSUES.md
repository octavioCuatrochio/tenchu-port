# Tenchu PC port: open issues

Found while testing. Each entry gives what is seen, what is known about the cause, and the status.
Test: `tools/shots.py 200 300,600,700,800,1000,1200 "350:cross,600:start"` (intro → Items → first mission).

## Visible in the game

1. ~~**Digits drawn as "r"**~~ **Fixed:** two libgs bugs in `GsSortSprite`: texels mapped u..u+w-1 over w
   pixels (a 4x5 digit lost its right column and bottom row, so "0" looked like a corner mark), and sprites
   were placed by their top-left instead of by their rotation centre (mx, my), which shifted every icon,
   count and HUD number. Same texel fix in `GsSortFixBg16` (seams between 16x16 cells).
2. ~~**Black sky / top of the screen**~~ **Explained / partly fixed** (2026-12-14): the sky is right: the game
   clears to (0, 0, 0) every frame (`GsSortClear` logged) and draws no sky object in this night stage. But part
   of the black area was missing scenery: libgs kept GsWSMATRIX only natively, while MAIN reads its own copy at
   0x800C4128 (`SetRotMatrix(0x800C4128)` in the stage culler `func_8003AC1C` and 8 other functions), which
   stayed zero. Every map block then passed the culling test with view z 0, all landed in the nearest depth
   bucket and went through GsSortObject4 into the small near OT window, where distant polygons fell off the
   window (and walking further overflowed the 100 model slots: "ModelSlot Overflow" then a crash in
   `func_8003B3E4`). Fixed: `GsSetWSMatrixMirror()` (libgs, set in `InitGraphics`) keeps 0x800C4128 equal to
   GsWSMATRIX; the street end and distant walls now show. *Done.*
3. ~~**Stage holes near the camera**~~ **Fixed** (2026-12-14): MAIN's near map blocks (attribute 0x400 =
   division level 2) go through GsSortObject4, and MAIN's own jump-table set-up (`func_80055E78`, now in
   tmd.c) installs libgs's GsA4div* "active division" renderers for unlit polygons (OTZ limit 0x25A, screen box
   0x200 x 0x200 at 0x8008D470..76). Our GsSortObject4 dropped every polygon with a GTE error (e.g. a vertex
   too close: divide overflow), so near walls vanished (a whole building corner beside the camera at frame
   1300 of the test). Now `sort_run_div` in libgs_tmd.c does what the GsA4div* code in MAIN.EXE does: draw as is
   when OTZ >= 0x25A and no GTE error, else split in four recursively (edge midpoints, quad centre = midpoint
   of v0-v3) up to the level, drop pieces off screen or (at the last level) with GTE flags 0x7F85E000, crack
   filler triangles along split edges, leaf OTZ = SZ of the last vertex / 4. Without `GsSetA4div` (MENU,
   ENDING: libgs default GsTMDdiv*) every polygon is split to the level. MAIN's own renderer for the other
   buckets (`TenchuSortTMD`, func_8005B3A0) has no subdivision on the PS1 either: it only rejects by its
   near/far z limits (150 / 1250) and GTE errors, which is what the port does. *Done.*
4. ~~**Character does not move yet in tests**~~ **Works:** walking and turning with the d-pad; camera follows,
   ki meter counts. (Fixed on the way: libgs TMD sorter wrote past the end of the game's OT window into the
   collision table, which crashed in GsGetLw; the OT index is now bounded by the OT's tag.)
12. ~~**Thin black lines between polygons**~~ **Fixed** (2026-12-14) (cracks): a floor seam (walk test frame
    1025, `pad2` script in scratchpad/gfx/report) is the shared edge of two neighbouring map blocks, one drawn
    by GsSortObject4 (near bucket) and one by TenchuSortTMD. Each block has its own coordinate matrix, so the
    same world vertex projects to (217,169) in one and (217,170) in the other while the other end of the
    edge, (127,167), matches: a wedge 0..1 PSX pixel high between the two quads. The geometry is what the GTE
    gives (no T-junction, not textures, not subdivision). At the 640x480 window size the wedge was sampled
    twice per PSX pixel and became a continuous 1-pixel line; at 320x240 it is still a staircase of dashes
    (~20-30 pixels each), so native resolution alone does not cure it. Fix, two parts in PsyCross:
    (a) `TENCHU_RES` (PsyX_render.cpp, GR_SceneSize): the scene FBO is N x the PSX display (DISPENV disp.w x
    disp.h, 320x240 in the game; `native` / `1` = default, `2`..`8`), or `window` (`0`) for the old
    window-sized FBO. GR_SwapWindow scales it to the window, nearest for whole multiples (640x480), linear
    otherwise. Everything that drew in window coordinates of the scene (viewport, scissor, dither scale,
    ES 2 screen-to-VRAM move, GR_ShowVRAMWrites, GR_ShowVRAM24) now uses the scene size (`SCENE_W/H`);
    GR_StoreFrameBuffer's read-back is now 1:1 at 1x. (b) seam expansion (PsyX_GPU.cpp, ExpandPolygon): at
    1x every opaque polygon (F/G/FT/GT 3 and 4, not semi-transparent, not sprites/tiles/lines) is grown by
    7/16 PSX pixel on every side (miter offset per corner, convex polygons only, at most 2x at sharp
    corners), passed as a 1/16-pixel vertex offset in GrVertex `_p0/_p1` (= `a_extra.zw`, added in the
    vertex shader). Under half a pixel, so an edge on whole pixel coordinates (HUD quads) covers the same
    pixels; gaps up to ~0.9 pixel close. UVs/colours stay at the moved corners. `TENCHU_SEAMFIX=0` turns it
    off; it is off for TENCHU_RES=window/N>1 (there it would add a window pixel to every quad edge).
    Verified (scratchpad/cracks): crack_compare_1025.png (window / native / native+fix: one stray pixel
    left where the gap is exactly 1 pixel); menu/items, logos and movies, pause screen read-back, stages 2,
    5, 8 look the same as before. The picture changes only in edge pixels (the later polygon owns a little
    more of a shared edge) and is now PSX-resolution sharp (no 2x sub-pixel detail).
13. ~~**Walls look washed-out/bright**~~ **Not a bug** (2026-12-14): the bright patches are lantern light
    baked into the stage's vertex colours (e.g. RGB 208,176,136 at the top vertices of the wall under a lantern; the
    lantern model is drawn right there in the walk test, frame 1250). PSX texture modulation is
    texel * colour / 128, so colour 0xD0 brightens 1.6x and saturates, as on the console. PsyCross's shader
    does the same (`color * v_color` with v_color = vertex colour / 255 * 2), splits quads into (0,1,2) and
    (1,2,3) like the GPU, and interpolates colours without perspective (PGXP is off). Depth cue is not
    involved near the camera: fog colour is (0,0,0) and IR0 stays 0 below SZ ~12900 (DQA -32500,
    DQB 0x2F28000). *Done.*

20. ~~**GsSortPoly copied 64-bit words**~~ **Fixed** (2026-12-14): `u_long` is 8 bytes on aarch64, so every
    GsSortPoly packet (particles `func_800339D0`, 5 callers) was built from the wrong words: codes 0x00/0x01
    became DR_MOVE commands with random rectangles that copied VRAM over the frame and textures (garbled walls,
    then black stage after ~1300 frames of running) and finally crashed in `GR_CopyVRAM`. Now 32-bit words.
    PsyCross `GR_CopyVRAM` also masks and wraps VRAM-to-VRAM copies like the GPU instead of reading out of
    bounds (`TENCHU_MOVELOG=1` reports wrapping copies).
21. ~~**Hand fixes in seg files**~~ **Fixed in the translator** (g2c frame overlay): a 4-byte stack array Ghidra
    also assigns whole becomes a u32 word, but where Ghidra's C lets the array decay (pointer casts, call
    arguments, pointer arithmetic) it now means the word's address (`(T *)P(&FRAME(..))`, `A(&FRAME(..))`),
    except as the value of an unaligned store. The 6 hand fixes come out of the regeneration as they were, and
    about 20 more call sites with the same bug were fixed (e.g. `memset(FRAME(u32,16),0,0x10)`, which cleared
    whatever address the stack word held; RotTransPers writing through a value). Also: globals.tsv now
    carries the type the decompiler inferred per function (6th column, ExportGlobalTypes.java); g2c uses it
    for untyped globals (the MENU character select read a short loop counter at offset 8 as an int and
    never finished: fixed).
22. **Crash after ~1500 frames of running** in `func_800290C8` (null pointer, via `func_8002703C` <-
    `func_8001EB0C`), walk test of the report. Not graphics. *Open.*
## Program flow

5. ~~**Mission end → "EXEC RUN.EXE not ported; stopping"**~~ **Works** (tested 2026-12-14, all switches go
   through `func_8004E7BC` → `func_80018A78` → RUN.EXE target at 0x80100004 → `psx_exec_program`; no code fix
   was needed). Tested: pause + Start+Select held (`func_8005511C`) → MENU title → main menu → character
   select; mission complete (`func_80051FAC`) results screen: Cross = Next → MAIN on the next stage (items
   screen), Start = Re-try → MAIN same stage, Triangle = Quit → MENU; last stage (index 7) → ENDING (its
   results screen shows MAIN's counts from +0x4C..+0x54; Cross = Quit → MENU title); Game Over (`func_800547D4`): Cross = Re-try → MAIN,
   Start (or timeout) = Quit → MENU. Test aids: `TENCHU_FORCE_END=frame:1|-1` (main.c: forces the mission
   check's result once) and `TENCHU_STAGE=n` / `TENCHU_CHAR=n` with `TENCHU_BOOT=main` (pc_main.c).
   Start+Select (TENCHU_PAD mask `0x9`) on the stage intro and on the items screen → MENU title: tested,
   works. Training stage (TENCHU_STAGE=8, mission table byte 0 = 0 → `func_800535E0`): results screen with
   time, kills and the high-score table; Cross = Quit → MENU title. Tested, works. Every flow path is now tested.

6. ~~**Game Over screen**~~ **Ported** (`func_800547D4`): translator fixed (escaped-backslash strings, switch on
   code addresses), lands with the next regeneration. *Fixing.*

15. ~~**Pause screen**~~ **Fixed**: crash (DRAWENV copy, hand-fixed in pause.c), black screen (VSync presents a
    scene left open; DrawPrim scenes start from VRAM; queued DrawPrim primitives are drawn before presenting),
    HUD turning blue (the GLES read-back decoded RGBA as BGRA, read the wrong framebuffer and ignored the row
    stride: rewritten). "PAUSED" pulses over the frozen frame. Faint vertical stripes remain: the shader
    dithers in window pixels (being fixed with the ES2 shader work).
16. ~~**Menu 3D models not visible**~~ **Fixed**: our GsInit3D reset the projection to 1000; MENU sets 300 once
    and re-runs GsInit3D after each movie. GsInit3D now keeps the current projection. Rikimaru/Ayame show.
17. ~~**`extraout_var` / `unaff_*` locals uninitialised in MAIN drafts**~~ **Done** (zero-init on for MAIN too, regenerated). (54 + 67 uses): zero-init is on for
    MENU/ENDING only; enable for MAIN at the next regeneration. *To do.*

18. **24-bit movies** (ENDING credits, SLUS logos): **Fixed** in PsyCross PsyX_EndScene (a 16-bit scene ending
    while the display is 24-bit is dropped instead of being stored over the 24-bit VRAM picture).
19. ~~**Character select did not advance on Cross**~~ **Fixed**: the select animation's loop counter (a short at
    +4) was read as an int at +8 (Ghidra's untyped global, see 21), so the selection never finished.

## Build / correctness

14. **Debug tools added:** `TENCHU_WATCH=<addr>` (software write watchpoint with backtrace),
    `TENCHU_PKLOG`, `TENCHU_SPRLOG`, `TENCHU_ABORT_LW`: env-gated, harmless in normal runs.


7. ~~**Optimised build crashes at once**~~ **No longer crashes** (RelWithDebInfo runs the intro and Items screen; one of the UB fixes since then cured it). (RelWithDebInfo, SIGSEGV at 0x5e00000000); only the Debug (-O0) build
   runs. Points at undefined behaviour somewhere in the translated code (e.g. signed overflow, strict
   aliasing assumptions, uninitialised locals). *Open.*
8. **Ghidra stack splitting**: one PS1 stack object split into several locals. Handled by the g2c frame
   overlay (locals at their PS1 frame offsets) when a local's address escapes. Cases where the address
   doesn't escape visibly may remain. *Mostly fixed; watch for stack-smash crashes.*
9. **`VectorNormalSS`** is an integer-sqrt reimplementation; may differ from Sony's table version in the last
   bit. *Low priority.*
10. **Dev-kit functions** (PC file server loads, debug output) are retail stubs (`devkit.c`); the message
    string address used in one stub is a guess. *Low priority.*

24. **Renderer: OpenGL ES 2.0 everywhere** (2026-12-14). CMake option `TENCHU_GLES2` (default ON) defines
    `PSYX_GLES2`: PsyCross uses `RENDERER_OGLES` + `OGLES_VERSION 2` on every platform (also with
    `__ANDROID__`), asks SDL for an ES 2.0 context before creating the window and loads the ES 2.0 entry points
    with `SDL_GL_GetProcAddress` (`include/PsyX/PsyX_gles2.h`; nothing links libGLESv2, and a call outside
    ES 2.0 core does not compile). `-DTENCHU_GLES2=OFF` gives the old desktop GL 3.3 (glad) / ES 3 path,
    still compiling. ES 2.0 design (`PsyX_render.cpp`, `USE_SCENE_FBO`): the game draws into a window-sized
    RGBA8 texture FBO (+ depth24/stencil8, or depth16 + stencil8); every `glBlitFramebuffer` became a quad
    (`GR_BlitTexture`); `GR_StoreFrameBuffer` / `GR_ReadFramebufferDataToVRAM` / `GR_MoveScreenToVRAM` /
    offscreen targets read back with `glReadPixels(GL_RGBA)`; `GR_SwapWindow` draws the scene texture to the
    window; no VAOs; VRAM stays a LUMINANCE_ALPHA texture decoded in GLSL ES 1.00 (no bitwise ops).
    Differences: after the screen read-back the VRAM texture is uploaded again (it now holds the real screen;
    the GL path wrote garbage there); the 4/8-bit CLUT index is rounded in the ES 2 shader (Mesa ES gave
    holes in the menu font otherwise). Dithering now uses PSX pixels (`u_ditherScale`, all renderers): the
    vertical stripes on the paused frame are gone. On Termux Mesa (llvmpipe) hands out "OpenGL ES 3.2" for
    the 2.0 request; the shaders are `#version 100`. Not tested: a real ES 2.0-only driver, ANGLE, bilinear
    filter (F3), offscreen drawing (no Tenchu scene uses it).

## Environment (phone)

11. Android kills Termux when memory runs out or background limits trigger (signal 9). Mitigated: child
    process restrictions disabled, wake lock held, builds at -j3, one Ghidra at a time.

## Android APK

23. **Android APK** (`android/build-apk.sh` → `android/out/tenchu-debug.apk`, arm64-v8a, minSdk 24,
    ES 2.0; see `android/README.md`). Builds on the phone in Termux; libraries checked (no RUNPATH, NEEDED
    only system libs + bundled libc++_shared/libSDL2/libopenal), loaded in an ART process (dalvikvm):
    PS1 memory maps, crash handler works through ART's sigchain. **Not run as an app yet** (cannot be
    started from Termux): window/GL context, input, audio, pause/resume are untested.
    - **Scratchpad moved in the APK**: 0x1F800000 is inside ART's Java heap reservation (the region /
      moving space at 0x12C00000 of every app process), so the APK maps the scratchpad at 0x81C00000.
      Literal addresses in the game code are moved at build time (`android/scratchpad-cc.py`, a compiler
      launcher rewriting `inttoptr` constants in the LLVM IR) and run-time ones in `psx_ptr()`
      (`TENCHU_SCRATCHPAD_RELOC`). Cleaner long-term fix: g2c emits scratchpad accesses as `P(0x1F80xxxx)`
      (or a `SPAD()` macro); then the launcher can go. Desktop builds are unchanged.
    - Other address risk: ART can put large-object mappings anywhere below 4 GB; 0x80000000-0x81C04000
      is mapped from a library constructor (early), and a clash ends with a logcat "cannot map PS1 memory".
    - Back is trapped (it does not quit); the on-screen pad sends PsyCross's keyboard keys; saves and logs
      are in /sdcard/Android/data/com.tenchu.port/files (deleted with the app). *Open: first run on device.*

27. **Android lifecycle + strict ES 2.0** (2026-12-14), checked without a device:
    - **Pause / resume**: SDL's blocking event pump is kept (`SDL_HINT_ANDROID_BLOCK_ON_PAUSE=1`, set in
      `PsyX_Initialise`): after `SDL_APP_DIDENTERBACKGROUND` the game thread sleeps inside `SDL_PollEvent` until
      the activity is back, and SDL keeps / restores the EGL context there. New in PsyCross (`PsyX_main.cpp`):
      `SDL_APP_WILLENTERBACKGROUND` → `PsyX_Sys_Suspend(1)`: the vblank interrupt thread (game VSync callbacks),
      the CD drive thread (XA, data sectors) and the audio output (`PsyX_SPUAL_Pause`: `alcDevicePauseSOFT`,
      else pausing the playing sources) stand still; `SDL_APP_DIDENTERFOREGROUND` resumes them. A game thread
      waiting for a vblank meanwhile (`PsyX_WaitForTimestep`, `VSync(-1)` polling) pumps the events instead of
      spinning, so it reaches SDL's block. The event pump only runs on the game thread now. The vblank wait
      sleeps 1 ms per poll instead of spinning a core (battery).
    - **Lost GL context**: `SDL_RENDER_DEVICE_RESET` (SDL made a new context on resume) → `GR_RestoreDevice`
      (`PsyX_render.cpp`): every GL object is made again (`GR_CreateDeviceObjects`, split out of
      `GR_InitialisePSX`: textures, shaders, FBOs, vertex buffers, scene target), the state caches are reset,
      VRAM is uploaded from its CPU copy; objects created on first use compare `g_glGeneration`.
    - **ES 2.0 audit** of the GLES2 path: textures NPOT only with CLAMP_TO_EDGE and no mipmaps (the blits set
      it), RGBA/UNSIGNED_BYTE textures and read-backs only, no index buffers, 5 attributes, no loops / dynamic
      indexing in the shaders, `GL_FRAGMENT_PRECISION_HIGH` checked. Fixed: the scene target is kept within
      `GL_MAX_TEXTURE_SIZE` / `GL_MAX_RENDERBUFFER_SIZE` / `GL_MAX_VIEWPORT_DIMS`; its depth/stencil falls back
      packed 24/8 (only with `OES_packed_depth_stencil`) → depth16 + stencil8 → stencil only → depth only.
      Logged: whether fragment shaders have highp (`glGetShaderPrecisionFormat`).
    - **Tested** (Termux, offscreen): `TENCHU_LIFECYCLE=<frame>[c]` sends the background events at that frame,
      holds 2 s as SDL's block would (0 vblanks counted meanwhile), with `c` deletes the GL context and makes a
      new one + `SDL_RENDER_DEVICE_RESET`; the game goes on with identical pictures (MAIN pause screen, SLUS
      movies). Mesa forced to a strict ES 2.0 context (`MESA_GLES_VERSION_OVERRIDE=2.0`, packed depth/stencil,
      depth24, rgb8_rgba8, NPOT, uint index, VAO extensions removed with `MESA_EXTENSION_OVERRIDE`): renders the
      same; Mesa takes no separate depth16 + stencil8, so the stencil-only fallback is used (no depth needed
      without PGXP).
    - **Open (needs a device)**: whether a real driver keeps the context over pause (most do; the recreate path
      is only tested on Mesa); mediump-only fragment shaders (Mali-400/450: warned in the log, texture
      addressing in the right half of VRAM would be wrong; no fallback); OpenSL ES output after
      `alcDeviceResumeSOFT`; the surface size after rotation / split screen; multi-window (SDL pauses only on
      onStop there).

## Test sweep (2026-12-14)

25. **Every stage x both characters** (TENCHU_BOOT=main, TENCHU_STAGE=0..10, TENCHU_CHAR=0/1, 100 s of scripted
    walking, attacking, items and pause; script `scratchpad/sweep/run.sh`): no crash on any stage after the fixes
    above (before them stages 0 and 3 crashed: `memset` of a stack blob through its value, translator fix 21).
    Stage index 11 is past the game's stage table (entries 0..10): not reachable from the menu. Index 8 is the
    training stage (no title card, so its title-table slot is empty); it runs and completes.
26. **Null pointer + offset accesses** (the PS1 has RAM at 0): MAIN's func_8002703C passes a null "angle out"
    pointer that func_800290C8 writes through (seen in the asm). Such loads/stores fault on the PC (page 0
    can't be mapped) and are now done on PS1 RAM at 0x80000000 + address by the crash handler
    (`psx_lowmem_fault`, src/port/psxmem.c), as on the console.

28. ~~**"did not output valid primitive (diff=-8 / -32)" warnings**~~ **Gone**: they came from 64-bit `u_long`
    packet words (GsSortPoly fix, entry 20); MAIN mission, pause, MAIN → ENDING → MENU now log none. The
    warning (PsyX_GPU.cpp) now prints the tag, code and first words once per kind if it ever comes back.
29. ~~**Stage intro shows vertical Japanese calligraphy**~~ **Authentic**: the overlay is `MOJO<n>.TIM` from the
    US disc's DATA.VOL (decoded directly: a 336x188 4-bit image of vertical Japanese story text over the
    `ST00<n>.TIM` background). The port draws the disc's own data. Not a bug.
30. **GPUs without fragment highp (Mali-400/450)**: VRAM texture coordinates lose precision in the right half
    of VRAM. These GPUs predate Android 7 (the APK's minimum, API 24) in practice; logged, not supported.
31. **Draw distance option** (2026-12-14, `TENCHU_DRAWDIST=<multiplier>`, default 3, 1 = the PS1 exactly,
    clamped to 1..3.25). `src/port/drawdist.c` holds the option; every limit that decides what is *drawn* in MAIN
    is multiplied, nothing the game logic reads:
    - far limits: TMD renderer zfar `g_fogDist0` (OT z 0x4E2 = SZ 20000, tmd.c), stage culling
      `func_8003AC1C` (30000 per axis, view z - r <= 17000; graphics.c, offsets rotated in 64-bit since they no
      longer fit the SVECTOR), the TMD view-x window 0x2000 (`TenchuSortTMD` xlim), the game's TMD renderer
      context (`func_80057908`: far SZ 0x4A98, fog start 15000; gte_funcs.c), and every 0x4E1/0x4E2/0x4E3 OT
      clamp / cull of models, characters, sprites and lines (22 functions moved from their seg files to
      `src/game/main/render_dist.c`).
    - stage renderer `func_8003B3E4` (rewritten in render_dist.c): cell window x/z +-2, y +-1 -> enough
      cells for the far limit, but at most 8 per axis (the 8x8x8 cell hash would repeat cells and draw models
      twice) centred on the eye (>= 56000 units each side); 100 model slots -> 2048 (the PS1 wrote past its
      100 after "ModelSlot Overflow"); 153 depth buckets -> 256; packet budget 0x6400 -> 0x6400 x M^2.
    - fog: the GTE depth-cue curve is stretched by M (`PsyX_GTE_DQAScale` in PsyCross's GTE multiplies the
      DQA term: DQA is 16 bit and -32500 x 3 does not fit). x3: fog from SZ 38500 to full at 58000, cut at 60000.
    - ordering table: 2048 -> 4096 entries (z reaches 0x4E2 x M = 3750), tags moved to the low PC buffer
      area (0x80400000, reachable by 24-bit links); the per-frame skip link 0x7FE <- 0x4E2 becomes 0xFFE <- 3750.
    - packet buffers: 2 x 64 KB in MAIN's BSS (0x80095C98) -> 2 x 328 KB in the low PC buffer area.
    Limits: the GTE's SZ is 16 bit, so the far limit cannot pass SZ 65535 (M <= 3.27). **Not changed (game
    logic):** enemies are only active within 17000 units (`func_8003AE24`: 0x4269 activation radius) and
    "misc" objects within a 15000 box of the camera (`func_8004C6DC`); beyond those
    they are not drawn, so with x3 an enemy appears at its activation radius inside the now clear view instead
    of inside the fog. Characters that become visible farther away get their full animation pose
    (`func_800275C8` -> `func_8001BB5C`) where the PS1 only advanced their frame counter: animation timing is
    the same. TENCHU_DDLOG=1 prints the packet peak. *Done.*
    **Widescreen culling** (with PsyCross's `g_wideExtend` = E extra PSX pixels per side, 0 = 4:3 = the PS1):
    the screen half-width 0xA0 of `func_8003AC1C`, the 0xF0 "on screen" tests of models in
    `func_80016878/80016CBC/80017218/80017950`, the screen box of the game's TMD renderers (`on_screen`, the
    near-quad subdivider `func_800560E8`, x only) and libgs's divided-polygon off-screen test get +E; the
    TMD view-x window is widened by (160 + E) / 160. `TENCHU_WIDE_TEST=<E>` forces E (culling tests).
    Not widened (2D): `func_80055330` tiles a sprite over x -160..160 (screen overlay effect) and
    `func_800506A8` fades its scrolling sprites outside |x| > 0xA0.

## Timing

31. ~~**Game too fast on the phone (120 Hz), wrong speed everywhere**~~ **Fixed** (2026-12-14). Causes:
    - `VSync(n)` for n >= 2 did not wait (PsyCross `LIBETC.C`: only `VSync(0)` waited; the `mode > 0`
      branch was dead code). MAIN's frame routine (`func_80016660(-2)`) ends with `VSync(2)` / `VSync(4)`,
      so a game frame lasted as long as its present: the display's refresh under vsync (120 frames a second
      on the S24), or as fast as the GPU went with vsync off.
    - `VSync(1)` returned the vblank count instead of the horizontal lines since the last VSync, so
      MAIN always took its "late frame" path (skip a draw, run 2 logic ticks per present).
    - Nothing calls `SetVideoMode`, so `g_vmode` stayed -1 and the vblank thread used the PAL period:
      50 vblanks a second instead of 59.94.
    - The vblank thread spun a whole core (no sleep).
    Before (headless, `TENCHU_TIMING=1`): 50 vblanks/s; in a mission 40-70 presents/s with 2 game ticks
    each, i.e. 80-140 game ticks/s instead of 30.
    Fix (`PsyX_main.cpp` "game time", `LIBETC.C` `VSync`): game time is only the vblank count of a clock
    thread (CLOCK_MONOTONIC schedule, sleeps between vblanks, NTSC unless PAL is set). `VSync(0)` waits for
    the next vblank, `VSync(n)` until n vblanks after the last waiting VSync (at least the next one), as
    libetc does; `VSync(1)` returns lines since then. Presents never advance game time. Vsync is on by
    default (`TENCHU_VSYNC=0`: off). When the display refresh is a whole multiple of 60 Hz (60/120/240),
    or 90 Hz (3 refreshes per 30 fps frame), the vblank period is taken from the display (60.000 instead of
    59.94 Hz, 0.1 % faster) so every frame covers the same number of refreshes:
    Android sets each frame's presentation time (`EGL_ANDROID_presentation_time`) to the vblank after the
    one it was drawn on; elsewhere a blocking swap's return (= a refresh) phase-locks the vblanks to ~2.5 ms
    before the refreshes. 144 Hz / 75 Hz keep 59.94 Hz: a 30 fps frame then spans 5,5,5,5,4 refreshes of
    144 Hz (unavoidable without a 120 Hz mode). A gap of more than a vblank (app paused, a stall) restarts
    the schedule: no catch-up burst; vblanks stop in the background as before.
    After (headless, `TENCHU_RES=1` so llvmpipe keeps up): 60 vblanks/s with vsync on and off; mission at
    30 presents = 30 game ticks/s; simulated displays (`TENCHU_FAKE_REFRESH=<hz>`, plus
    `TENCHU_FAKE_PRESENT_TIME=1` for the Android path): 120 Hz 4 refreshes per frame every frame, 90 Hz 3,
    60 Hz 2. `TENCHU_TIMING_TICKS=0x80095358` adds MAIN's own tick counter to the report.
    Headless runs are no longer faster than real time: frame numbers in `TENCHU_PAD` / `TENCHU_SHOT` scripts
    (counted in presents) now come at <= 30 a second in missions (60 in menus), and slower when the offscreen
    renderer cannot keep up (the game then frame-skips as on a PS1); scripts need longer timeouts.
    *Open: check on the device (presentation time on Samsung's compositor; adaptive refresh).*

## Picture (resolution, widescreen)

33. **Native resolution + 4:3** (2026-12-14). The scene is now drawn at the screen's own resolution by default
    (the largest 4:3 area of the window, ~1440x1080 on a 2340x1080 phone), not 320x240 scaled up; the picture
    keeps its shape with black bars instead of being stretched to the full width (it was, on the phone).
    `TENCHU_RES=psx` (or 1) gives the original 320x240 look, 2..8 N x that. Seam expansion (#12) is now on at
    every size: it is in PSX pixels, so it closes the map-block gaps at any resolution. PC test option
    `TENCHU_WINDOW=<w>x<h>`. *Open: crack check at high resolution on the device.*

34. **Widescreen in gameplay** (2026-12-14). In MAIN (missions) the 3D view is extended to the screen's
    width (up to 21.6:9): E = disp.w/2 * (aspect/(4/3) - 1) more PSX pixels each side (100 on a 19.5:9 phone),
    ortho -E..320+E (PsyX_render.cpp `GR_UpdateWide`); the HUD and text stay where the game puts them, in the
    middle 4:3. The game's culling uses `g_wideExtend` (see the draw-distance entry). Full-width flat 2D
    rectangles (fades, cut-scene bars) are widened to the edges (`WideStretch`, PsyX_GPU.cpp); a drawing area
    as wide as the display scissors the whole scene. Menus, movies, the ending, the ITEMS screen keep 4:3.
    `TENCHU_WIDE=0` turns it off. Limits:
    - the pause screen shows the frozen frame (copied to VRAM as 320x240) in the middle 4:3 with black sides;
    - full-screen textured 2D (e.g. `func_80055330`'s overlay tiled over x -160..160) is not widened;
    - enemies still activate at their PS1 radius (gameplay, not changed).

35. **PC: crash message when stopped by a signal** (2026-12-14). Killing the PC build with SIGTERM
    (`timeout`) logs `CRASH: signal 11` while it shuts down; not seen during play. Low priority.

36. **PS1 wobble removed: sub-pixel vertices + perspective-correct textures** (2026-12-14, PGXP-style,
    `TENCHU_PGXP=0` = the old picture byte for byte; default on). The GTE gives whole-pixel SX/SY (polygons snap and
    shimmer as the camera moves) and the GPU interpolates UVs/colours affinely (textures bend on big/near
    polygons). PsyCross's own PGXP needs `USE_EXTENDED_PRIM_POINTERS` (a pgxp index in every primitive), which the
    PS1 tag layout here cannot carry, so it stays off; instead:
    - GTE (`PsyX_GTE.cpp` `GTE_StorePrecise`, called from `GTE_RotTransPers` for every RTPS/RTPT vertex — the game's
      `gte_funcs.c` renderers, libgs, MAIN's sorters all go through it): the exact screen x/y (OFX + H*MAC1/MAC3,
      no IR truncation / reciprocal table / floor) and view depth go into a cache keyed by the packed SXY word
      (`src/gte/PsyX_PGXPCache.inl`, included by PsyX_GTE.cpp; API `include/PsyX/PsyX_pgxp_cache.h`). Not stored
      when the integer result is saturated (SZ < H/2 or > 0xFFFF, IR1/IR2 or SX/SY clamped), so it can't mismatch.
      Registers and packets keep their integer values: game logic is unchanged.
    - GPU (`PsyX_GPU.cpp` `ApplyPreciseGTE` in MakeVertexTriangle/Quad: F/G/FT/GT 3 and 4 only): every corner's xy
      is looked up; only if all corners are found the polygon gets the sub-pixel offset + W (`GrVertex.pgx/pgy/pgw`).
      Stale/coincidental matches: entries older than the OT before the last one are ignored (`PsyX_PGXP_NextList`
      after each DrawOTag list); with several candidates per corner the set with the smallest spread of GTE
      sequence numbers wins, and a polygon whose corners were projected > 4096 vertices apart is drawn the old way.
      Sprites, tiles, lines, HUD/2D polygons (no GTE source) and polygons whose corners the game moved are untouched.
    - Shader (`PsyX_render.cpp` GTE_PERSPECTIVE_CORRECTION, non-PGXP branch; attribute `a_zw` = 3 floats):
      `pos += a_zw.xy; if (W > 0) gl_Position *= W` — same screen position, GL interpolates texcoords and colours
      perspective-correctly (GLES2 core, vertex shader only; fragment shaders unchanged, no highp needed).
      Seam expansion (#12, 1/16-px offset in screen space) still applies before the W scale.
    Tested (scratchpad/pgxp): TENCHU_PGXP=0 vs a build without the change: identical PPMs (stage 1, frames 700-862);
    on: warped wall planks/floor tiles straight (t/cmp860.png); 85-98 % of polygons in a mission get precise
    vertices (TENCHU_PGXP_STATS=1 logs hit / miss / spread every 300 lists; misses ~7 per list = HUD/particles);
    stages 0-7, 9, 10 at TENCHU_RES=psx: crack counter (cracks/crackcount.py) same as before (no new seams; small
    ups and downs from snow particles); widescreen (TENCHU_WINDOW=854x480) and the MENU emblems fine; 2 long walks
    (pad2, 2400 frames) without crash (one earlier run crashed in AI code `func_8002E91C` → psx_func abort at ~1600
    frames; the walk is timing dependent, see #22, PGXP-on runs since then went through). Cost: ~4000 GTE vertices
    and ~400 polygons per list here, cache ~1 ms per list in the Debug build (with the stats timer), vertex 20 → 32
    bytes. Remaining wobble: billboards/particles/sprites positioned from projected points (2D prims, integer),
    polygons with a corner too near the camera (SZ < H/2; drawn affine and on whole pixels, the game subdivides
    most of these), lines.
