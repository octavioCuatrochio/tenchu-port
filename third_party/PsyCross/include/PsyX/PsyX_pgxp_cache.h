#ifndef PSYX_PGXP_CACHE_H
#define PSYX_PGXP_CACHE_H

/* Tenchu port: precise GTE output for the renderer (PGXP-style, without changing the primitive layout).

   The GTE (PsyX_GTE.cpp, RTPS/RTPT) writes integer screen x/y (SXY) into the packets the game builds. Next to
   that it stores the exact (sub-pixel) x/y and the view depth of the vertex in a cache keyed by the packed SXY
   word. When the GPU code (PsyX_GPU.cpp) turns a polygon into vertices, it looks every corner's xy up in the
   cache; if all corners are found (and come from one burst of GTE work, see src/gte/PsyX_PGXPCache.inl), the polygon
   gets sub-pixel positions and a W for perspective-correct texture and colour interpolation. Anything without
   a GTE source (2D, HUD, sprites, lines, polygons whose corners the game moved) is drawn as before.

   TENCHU_PGXP=0 turns it off (the old picture, byte for byte). Game logic never sees any of it: the GTE
   registers and packets keep their integer values. */

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
extern "C" {
#endif

/* 1 when the precise path is on (TENCHU_PGXP, read once) */
extern int PsyX_PGXP_Enabled(void);

/* GTE: vertex projected to the integer screen word sxy (SX low 16 bits, SY high), exact position (sx, sy)
   in the same screen space and view depth z (> 0) */
extern void PsyX_PGXP_Store(unsigned int sxy, float sx, float sy, float z);

/* GPU: resolve the n (3 or 4) packet corners xy[i] (pointers to the packet's x, y shorts). Returns 1 and
   fills dx/dy (sub-pixel offset to add to the integer position) and w (> 0) when every corner is found */
extern int PsyX_PGXP_Resolve(const short* const* xy, int n, float* dx, float* dy, float* w);

/* libgs (src/psyq/libgs_pgxp.c): a double-precision version of a GTE matrix whose integer form is m (rotation,
   4096 = 1.0, row-major 3x3) and t (translation). r: rotation (1.0 = 1.0), tr: translation in GTE units. When the
   GTE projects with exactly this integer matrix, the precise position is computed with r/tr. camera: also use r
   for any matrix with this rotation (the game's own translations, e.g. camera-relative particles). id: a tag
   (measurement log) */
extern void PsyX_PGXP_ShadowMatrix(const short* m, const int* t, const double* r, const double* tr, unsigned int id, int camera);

/* GPU: an ordering table has been drawn (entries older than two of these are not used any more) */
extern void PsyX_PGXP_NextList(void);

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
}
#endif

#endif
