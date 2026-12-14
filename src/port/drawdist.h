/* Port option: 3D draw distance. TENCHU_DRAWDIST=<multiplier> (default 3, 1 = the PS1's distances exactly,
 * at most 3.25: beyond that the GTE's 16-bit SZ saturates before the far limit). See src/port/drawdist.c. */
#ifndef TENCHU_DRAWDIST_H
#define TENCHU_DRAWDIST_H
#include <stdint.h>

int dd_q12(void);                       /* the multiplier in Q12 (4096 = 1.0) */
#define dd_on() (dd_q12() != 4096)
int dd_scale(int v);                    /* v * multiplier, 64-bit intermediate (v itself when off) */
int dd_otz_far(void);                   /* OT index of the far limit: 0x4E2 * multiplier */
#define DD_OTZ_FAR  dd_otz_far()        /* replaces the game's 0x4E2 (z = SZ / 16 cut-off) */
#define DD_OTZ_LAST (DD_OTZ_FAR - 1)    /* replaces 0x4E1 (sprite / line OT index clamp) */
int dd_ot_length(void);                 /* log2 of the in-mission OT size: 11 (PS1), 12 when on */
uint32_t dd_ot_org(int buf);            /* PS1 address of the OT tags of buffer buf; 0 when off (MAIN's BSS) */
uint32_t dd_packet_base(int buf);       /* PS1 address of packet buffer buf (0/1) */
uint32_t dd_stage_budget(void);         /* stage renderer packet budget: 0x6400 * multiplier^2 */
void dd_gte_apply(void);                /* depth-cue scale for MAIN (PsyX_GTE_DQAScale) */
void dd_gte_reset(void);                /* back to the console's depth cue (other programs) */

/* Widescreen (renderer: PsyCross g_wideExtend, extra PSX pixels drawn on each side of the 320 screen; 0 = 4:3).
 * Every test that drops 3D geometry because its screen x is outside the 320 pixels uses [-E, 320 + E]
 * instead (centred: |x| <= 160 + E); view-space x windows are widened by (160 + E) / 160. */
int dd_wide(void);

/* Wide depth (PsyCross GTE, PsyX_GTE_WideZ): the port's renderers project with the true view z past the GTE's
 * 16-bit SZ / IR limits while they run, and read the true SZ FIFO from PsyX_GTE_SZW. Only in MAIN with the
 * option on; game logic never sees it (DD_WIDEZ_BEGIN / END around renderer code only). */
extern int PsyX_GTE_WideZ;
extern int PsyX_GTE_SZW[4];
int dd_widez(void);                     /* 1 while MAIN runs with the option on */
#define DD_WIDEZ_BEGIN const int dd_wz_save_ = PsyX_GTE_WideZ; PsyX_GTE_WideZ = dd_widez();
#define DD_WIDEZ_END   PsyX_GTE_WideZ = dd_wz_save_;
/* SZ0..SZ3 for a renderer: the true z under wide depth, else the GTE register (console value) */
#define DD_SZ(i) (PsyX_GTE_WideZ ? (unsigned int)PsyX_GTE_SZW[i] : (unsigned int)MFC2(16 + (i)))                      /* E, read every call (it can change at run time); 0..800 */

#endif
