/* Port option: 3D draw distance multiplier (TENCHU_DRAWDIST, default 8, at most 8; 1 = the PS1's distances exactly).
 *
 * MAIN draws its stage, models and characters out to SZ ~20000 (OT index z = SZ/16 < 0x4E2) and hides the
 * cut-off with depth cueing that reaches full fog at SZ ~19300. With multiplier M every limit that decides
 * what is DRAWN is multiplied by M; nothing the game logic reads changes (enemy activation radius, sight,
 * sound, AI): see ISSUES.md 31. What is scaled:
 *   - far limits: TMD renderer zfar (g_fogDist0), the stage block culling (func_8003AC1C 30000 / 17000),
 *     the stage grid walk (func_8003B3E4: cells, model slots, depth buckets, packet budget), the game's TMD
 *     renderers (func_80057908 context: far 0x4A98, fog start 15000), every 0x4E1/0x4E2/0x4E3 z clamp and
 *     cull of models, sprites and lines (src/game/main/render_dist.c), the view-x window of TenchuSortTMD
 *   - depth range: the GTE's SZ is 16 bit and its IR3 flag rejects z > 0x7FFF; while the port's renderers run,
 *     PsyX_GTE_WideZ makes PsyCross's GTE project with the true z and keep it in PsyX_GTE_SZW (DD_SZ())
 *   - fog: the GTE depth-cue curve is stretched by M (PsyX_GTE_DQAScale: DQA * M, DQA itself is 16-bit)
 *   - ordering table: 2^11 -> the smallest 2^n past 0x4E2 * M + 2 (x8: 16384), tags moved out of PS1 RAM to
 *     the low PC buffer area (0x80400000, 24-bit link reachable); the skip link moves to entry 2^n - 2
 *   - packet buffers: 2 x 64 KB in MAIN's BSS -> 2 x (stage budget + 128 KB) in the low PC buffer area
 * With M = 1 every one of these takes the original value and code path. */
#include "common.h"
#include "drawdist.h"
#include <math.h>

void* psx_lowmem_alloc(size_t n);
extern int PsyX_GTE_DQAScale;

#define DD_MAX_Q12 (8 * 4096)  /* 8: far SZ 160000 (wide depth, PsyX_GTE_WideZ), OT z 10000 < 16382 */
#define DD_DEFAULT 8.0

static int g_q12 = -1;

int dd_q12(void)
{
    if (g_q12 < 0) {
        double m = DD_DEFAULT;
        const char* e = getenv("TENCHU_DRAWDIST");
        if (e && *e) m = atof(e);
        if (!(m >= 1.0)) m = 1.0;
        int q = (int)lround(m * 4096.0);
        if (q > DD_MAX_Q12) {
            fprintf(stderr, "TENCHU_DRAWDIST=%s: limited to 8\n", e);
            q = DD_MAX_Q12;
        }
        g_q12 = q;
        if (q != 4096) fprintf(stderr, "draw distance x%.2f (TENCHU_DRAWDIST)\n", q / 4096.0);
    }
    return g_q12;
}

int dd_scale(int v)
{
    int q = dd_q12();
    if (q == 4096) return v;
    return (int)(((int64_t)v * q) / 4096);
}

int dd_otz_far(void) { return dd_scale(0x4E2); }

/* 2^11 on the PS1; else the smallest table whose skip tag (last but one) lies past the far limit */
int dd_ot_length(void)
{
    if (!dd_on()) return 11;
    int len = 12;
    while ((1 << len) - 2 <= dd_otz_far()) len++;
    return len;
}

uint32_t dd_stage_budget(void)
{
    int64_t q = dd_q12();
    if (q == 4096) return 0x6400;
    int64_t b = (0x6400 * q * q) >> 24;
    return (uint32_t)(b > 0x100000 ? 0x100000 : b);   /* 1 MB at most (x6.4); x8 peaks are far below */
}

/* sizes of the relocated buffers (only when on): stage budget + 128 KB for the rest of the frame and the
 * model that crosses the budget */
static uint32_t packet_size(void) { return (dd_stage_budget() + 0x20000 + 0xFFF) & ~0xFFFu; }

static uint32_t g_ot[2], g_pk[2];
static void alloc_buffers(void)
{
    if (g_ot[0]) return;
    for (int i = 0; i < 2; i++) {
        g_ot[i] = A(psx_lowmem_alloc(4u << dd_ot_length()));
        g_pk[i] = A(psx_lowmem_alloc(packet_size()));
    }
}

uint32_t dd_ot_org(int buf)
{
    if (!dd_on()) return 0;
    alloc_buffers();
    return g_ot[buf & 1];
}

uint32_t dd_packet_base(int buf)
{
    if (!dd_on()) return 0x80095C98u + (uint32_t)(buf & 1) * 0x10000u;   /* MAIN's two 64 KB areas (BSS) */
    alloc_buffers();
    return g_pk[buf & 1];
}

static int g_main;
void dd_gte_apply(void) { PsyX_GTE_DQAScale = dd_q12(); g_main = 1; }
void dd_gte_reset(void) { PsyX_GTE_DQAScale = 4096; g_main = 0; PsyX_GTE_WideZ = 0; }
int dd_widez(void) { return g_main && dd_on(); }

/* ------------------------------------------------------------------ widescreen culling */
/* g_wideExtend is the renderer's (PsyX_render.cpp); this weak copy keeps builds without it linking (0 = off).
 * TENCHU_WIDE_TEST=<E> forces a value (culling tests before / without the renderer side). */
__attribute__((weak)) int g_wideExtend = 0;

int dd_wide(void)
{
    static int forced = -2;
    if (forced == -2) {
        const char* e = getenv("TENCHU_WIDE_TEST");
        forced = (e && *e) ? atoi(e) : -1;
    }
    int w = forced >= 0 ? forced : g_wideExtend;
    if (w < 0) w = 0;
    if (w > 800) w = 800;      /* |x| <= 960: inside the PS1's -1024..1023 */
    return w;
}
