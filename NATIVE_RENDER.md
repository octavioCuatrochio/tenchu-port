# Native OpenGL / OpenGL ES 3D renderer

Goal: the game's 3D (the stage, models, characters) drawn straight with OpenGL ES 2.0 / OpenGL: float vertices,
float camera and model matrices, a real perspective projection and a depth buffer. This replaces the PS1 path,
where a software GTE gives whole-pixel screen points, sorted into an ordering table and turned back into GL
triangles by PsyCross. The 2D (HUD, menus, text, movies, screen effects) stays on the PS1 path, drawn over it.

Switch: `TENCHU_NATIVE3D=0` gives the PS1 path, byte for byte, for comparison. Work is staged:

1. Stage (map) geometry.
2. Models: objects, items, characters (limb matrices, animation).
3. In-world effects (see the checklist).

Each stage is compared with screenshots against the PS1 path on stages 0-7, 9 and 10.

## What to check (things that can change when the 3D no longer goes through the PS1 path)

Mark each item when checked on PC and on the phone.

### Ordering and depth
- [ ] **Particles**: blood, sparks, smoke, dust, snow (stage 7), rain, water splashes, fire. These are 2D sprites the
      game places from projected points and sorts into the OT by depth. They need a depth so walls still hide them.
- [ ] **Billboards / sprites in the world**: grass, distant trees, lamps' glow, flames, the "!" / "?" alert marks
      over enemies.
- [ ] **Semi-transparent geometry**: water, glass, paper screens, shadows. Blend modes (average, add, subtract,
      add-quarter) and draw order: transparent things last, back to front.
- [ ] **Character shadows** (blob or projected): on the ground, no z-fighting, not showing through floors.
- [ ] **Decals on the ground / walls**: z-fighting, as the PS1 had none (no depth buffer).
- [ ] **Things the PS1 draws in a fixed OT slot** (always in front or always behind, regardless of depth):
      the sky, the player's sword trail, first-person items, the targeting marker.
- [ ] **Near-camera clipping**: polygons that the PS1 dropped or subdivided near the camera (walls the camera
      backs into, the camera inside foliage).

### Look
- [ ] **Fog / depth cue**: same colour and distances as the GTE's DQA/DQB (the PS1 fogs per vertex, after
      lighting). With the larger draw distance, the far fog must still hide the far edge.
- [ ] **Lighting**: the GTE's light matrix, colour matrix and back colour (NCS/NCT/NCCS/NCDS), per vertex,
      including colour saturation at the PS1's limits; flat vs. smooth-shaded polygons.
- [ ] **Vertex colours / prelit stage colours** and the "brightness" texture modulation (x2 at 128).
- [ ] **Texture pages, CLUTs, 4/8/15-bit textures, texture windows, dithering**: the existing VRAM shader path.
- [ ] **Semi-transparency bit in textures (STP)** and black (0x0000) being transparent.
- [ ] **Seams / cracks** between map blocks (ISSUES #12) at every resolution.
- [ ] **Widescreen**: the projection's horizontal field of view instead of the 2D ortho extension.
- [ ] **Screen flashes, fades, the red damage tint, the pause screen's frozen frame** (screen copied to VRAM).

### Behaviour
- [ ] **Culling the game does for itself** (what is drawn at all): map cells, model distance limits, the
      on-screen tests. Not gameplay, but all must widen together.
- [ ] **Anything the game reads back** from the rendering: OT depth used for gameplay (unlikely), screen
      coordinates used for the targeting marker or the HUD (they must still come from the GTE).
- [ ] **Cut-scenes / the camera in scripted scenes**, the stage's start and end, the death camera.
- [ ] **Item effects**: smoke bomb, colored rice, mines, fire, poison, the grappling hook rope (lines).
- [ ] **Water reflections or other render-to-texture tricks**, if any.
- [ ] **The MENU program's 3D** (character select models, stage-select emblem), the ENDING.
- [ ] **Performance on the phone**: frame time, at 8x draw distance, with ANGLE (Vulkan) on the S24.
- [ ] **Old GPUs**: GLES2 only, no fragment highp (ISSUES #30).

## Status

### Stage 1: stage geometry (2026-12-14, in progress, `TENCHU_NATIVE3D=1`, off by default until checked)
- `func_8003B3E4` (render_dist.c) hands every listed model to `n3d_object` (src/psyq/libgs_tmd.c) instead of
  `GsSortObject4` / `func_8005B3A0`. The camera is GsSetRefView2's in double (`gs_view_double`,
  libgs_pgxp.c), composed with the model's local->world matrix in double; corners keep exact screen x/y and
  view z. The packets (gouraud, so fog can be per corner) go to PsyCross (`PsyX_N3D_Submit`,
  PsyX_n3d.h), which draws them before that frame's OT with a depth buffer.
- The OT is then drawn with depth too (PsyX_GPU.cpp `ParsePrimitive`): polygons the PGXP cache resolves at
  their true depth, everything else at its OT entry's depth (entry x 16 = SZ / 16 x 16); opaque polygons write
  depth, the rest only test. So characters are hidden by walls, the HUD (entry 0) stays in front.
- Rules copied from the console so the same things are visible:
  - near plane at H/2 = 150 (the GTE's divide overflow; walls next to the camera are not drawn);
  - models past the nearest bucket: a polygon whose farthest corner has z >> 4 <= g_fogDist1 (150) is dropped,
    and one with a corner (of the first three) at or nearer than H/2 (TenchuSortTMD), which hides walls
    between the camera and the player;
  - far limit (zfar) only for those models; the nearest models (GsSortObject4) have none;
  - face test: the view-space determinant where all corners are beyond H/2; nearer, the GTE's own integer
    NCLIP (`n3d_gte_xy`: its saturations decide which near faces the console keeps). Double-sided (FCE)
    polygons of the nearest models are kept both ways;
  - lit primitives stop the model, as TenchuSortTMD (none seen in stage 0);
  - the nearest models follow GsSortObject4 instead: every polygon type, lit ones skipped (not drawn natively
    yet), a polygon dropped when any corner raises a GTE rejection flag (view x/y/z past 16 bits, z <= H/2, screen
    past +-1024); the object's semi-transparency bit and semi-transparent polygons go to a separate list drawn
    after the opaque geometry, far to near;
  - GsDIVn objects (attribute bits 9-11, most stage 5/7 models): the same split recursion as the console
    (GsA4div limits, integer GTE flags decide each piece), pieces drawn in float, no crack fillers needed;
  - the GPU's size limit: a polygon wider than 1023 or taller than 511 (320x240) pixels is dropped. Stage 5's
    tree canopy next to the camera depends on it.
- Fixed on the way: the per-frame depth clear (GR_BeginScene) honoured a scissor left from the last frame, so
  stale depth hid everything right of it (stage 7).
- Differences from the console (intended): per-corner fog (the console: one IR0 per polygon); polygons that
  round to no area at 320x240 are drawn (no thin gaps at high resolution); geometry past the console's 16-bit
  range is drawn exactly.
- Test aids: `TENCHU_N3DSTATS=1` (reject counters), `TENCHU_N3DCMP=1` (with native off: models the console
  path draws that native would not, and the reverse), `TENCHU_N3DSKIPSTAGE=1`, `TENCHU_N3DOTDEPTH=0`,
  `TENCHU_N3DZPEROT=<z>`, `TENCHU_N3DGTECULL=1`. `TENCHU_CLOCK=vblank` makes TENCHU_SHOT / TENCHU_PAD count
  real time (60 a second), so runs line up frame for frame.
- Open: the stopped 8x draw-distance work (drawdist.c default 8, wide depth in the GTE) is unverified; at 8x
  native draws some far models the console path rejects (e.g. a light grey quad near the stage 0 street's end).
