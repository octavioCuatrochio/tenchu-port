#ifndef PSYX_N3D_H
#define PSYX_N3D_H

/* Tenchu port: native 3D (NATIVE_RENDER.md). The game's stage geometry is transformed in float by the port
   (src/psyq/libgs_tmd.c TenchuNativeTMD) and handed over here as GPU packets plus, per vertex, the exact
   screen position and view depth. It is drawn first, with a depth buffer, before the ordering table it
   belongs to; that OT is then drawn with depth too: polygons the GTE projected (PGXP cache) at their true
   depth, everything else at the depth of its OT entry (entry * zPerOt), so the sky, characters, particles
   and HUD still sit where the OT order put them. Without a submission the GPU draws exactly as before. */

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
extern "C" {
#endif

typedef struct
{
	float sx, sy;	/* screen position, GTE space (OFX/OFY included, the drawing offset not) */
	float z;		/* view depth (GTE units); may be <= 0 (behind the camera: GL clips) */
} PsyX_N3DVert;

/* the near plane in view units (polygons are clipped there): H/2 (H = 300 in Tenchu), where the GTE's divide
   overflows and the game's renderers drop the polygon. Tenchu relies on it: walls right next to the camera
   (between the camera and the player) are not drawn. */
#define PSYX_N3D_NEAR 150.0f

/* packets: words, each primitive a tag word (length in the top byte) and its GPU packet (polygons only, every
   corner in verts in packet order). otOrg / otCount: the ordering table (PS1 addresses of its entries) the
   geometry belongs to: drawn before it, at the next DrawOTag into that table. */
void PsyX_N3D_Submit(unsigned int otOrg, unsigned int otCount, float zPerOt,
	const unsigned int* packets, int nwords, const PsyX_N3DVert* verts, int nverts);

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
}
#endif

#endif
