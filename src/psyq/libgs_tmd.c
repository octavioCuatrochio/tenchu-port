#include <stdlib.h>
/* libgs for the PC port: 3D objects (TMD models), written on top of PsyCross's software GTE.
 *
 *   GsSortObject4      sort every primitive of a linked TMD object into an ordering table
 *   GsTMDfastTNF3/TNG3 the per-type renderers the game calls directly (textured, no normals, flat / gouraud)
 *   TenchuSortTMD      MAIN.EXE's own hand-written renderer (func_8005B3A0 and its 16 helpers at
 *                      0x8005B448-0x8005CBA4), in C: the game draws its stage geometry with it
 *
 * TMD primitive = header word (olen, ilen, flag, mode) + data. mode = 001 IIP QUAD TME ABE TGE for polygons;
 * flag = GRD FCE LGT (bit 0 LGT: no normals / no light source calculation, bit 1 FCE: double sided,
 * bit 2 GRD: one colour per vertex). Primitives of one type may be packed in runs: the low 16 bits of the
 * header of the first then hold the run length instead of olen/ilen (a header that holds exactly the
 * standard olen/ilen is a run of 1, as the game's renderers decide).
 *
 * Projection, back-face test, depth sort, light and depth cue all go through the GTE, so results match the
 * console. Packets are written word by word in the PS1 GPU format into PS1 RAM, as libgs does. */
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <types.h>
#include <libgte.h>
#include <libgpu.h>
#include <inline_c.h>
#include "libgs.h"
#include "port/drawdist.h"

#define P(x) ((void*)(uintptr_t)(unsigned int)(x))
#define A(p) ((unsigned int)(uintptr_t)(p))

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

/* GTE FLAG bits that reject a primitive: SX2/SY2 saturated (13,14), divide overflow (17), SZ3/OTZ saturated
 * (18), IR1-3 saturated (22-24). The game's own renderers use this mask. */
#define GTE_REJECT 0x01C66000u

/* TMD object table entry (after GsMapModelingData: addresses) */
typedef struct { u32 vert_top, n_vert, normal_top, n_normal, primitive_top, n_primitive; int scale; } TmdObj;

/* ------------------------------------------------------------------ primitive layouts */

typedef struct {
    u8 nv;          /* 3 or 4 vertices */
    u8 tex, gour;   /* TME, IIP */
    u8 lit;         /* has normals */
    u8 ncol;        /* colour words in the TMD primitive */
    u8 olen;        /* GPU packet words after the tag */
    u8 code;        /* GPU command */
    u16 stride;     /* bytes per TMD primitive, header included */
    u8 uv, col, idx;/* byte offsets in the TMD primitive */
} Layout;

static const u8 gpu_olen[8] = { 4, 7, 5, 9, 6, 9, 8, 12 };   /* F3 FT3 F4 FT4 G3 GT3 G4 GT4 */

/* layout of a polygon primitive from its mode and flag; 0 = not a polygon */
static int layout(u32 mode, u32 flag, Layout* L)
{
    if ((mode & 0xE0) != 0x20) return 0;
    int t = (mode >> 2) & 7;
    L->tex = (mode >> 2) & 1;
    L->nv = (mode & 8) ? 4 : 3;
    L->gour = (mode >> 4) & 1;
    L->lit = !(flag & 1);
    L->olen = gpu_olen[t];
    L->code = 0x20 | (mode & 0x1C);
    int off = 4;
    L->uv = off;
    if (L->tex) off += L->nv * 4;
    L->col = off;
    if (L->lit) {
        L->ncol = L->tex ? 0 : ((flag & 4) ? L->nv : 1);
        off += L->ncol * 4;
        L->idx = off;
        off += L->gour ? L->nv * 4 : (L->nv == 3 ? 8 : 12);   /* (n,v) pairs, or n0 v0 v1 v2 [v3 pad] */
    } else {
        L->ncol = (L->gour || (!L->tex && (flag & 4))) ? L->nv : 1;
        off += L->ncol * 4;
        L->idx = off;
        off += 8;                                             /* v0 v1 v2 v3|pad */
    }
    L->stride = off;
    return 1;
}

/* run length of the primitive at p: the low half of its header, 1 when that is the standard olen/ilen */
static int run_length(u32 hdr, int stride, int olen)
{
    u32 low = hdr & 0xFFFF;
    if (low == ((u32)(stride / 4 - 1) << 8 | (u32)olen) || low == 0) return 1;
    return (int)low;
}

/* ------------------------------------------------------------------ generic renderer (GsSortObject4, GsTMDfast*) */

typedef struct {
    SVECTOR* vt;        /* vertex table */
    SVECTOR* nt;        /* normal table */
    GsOT_TAG* org;      /* OT */
    int otn;            /* OT entries */
    int shift;          /* OTZ >> shift = OT index */
    int fog;            /* lit primitives: light with depth cue (NCDS) */
    int lightoff;       /* lit primitives: colours as they are */
    int semi;           /* force semi-transparency */
} Ctx;

static inline int in_ram(u32 a) { return a - 0x80000000u < 0x00200000u; }
static inline u32 rd32(const u8* p) { u32 v; memcpy(&v, p, 4); return v; }
static inline u16 rd16(const u8* p) { u16 v; memcpy(&v, p, 2); return v; }

/* colour of vertex i after light / depth cue; rgb carries the code byte */
static u32 shade(const Ctx* c, const Layout* L, int ni, u32 rgb, int tge)
{
    if (!L->lit || c->lightoff || tge) return rgb;
    gte_ldv0(&c->nt[ni]);
    MTC2(rgb, 6);
    if (c->fog) { gte_ncds(); } else { gte_nccs(); }
    return MFC2(22);
}

/* sort count primitives of layout L starting at p; returns the next free packet word */
static u32* sort_run(const Ctx* c, const u8* p, int count, const Layout* L, u32 mode, u32 flag, u32* pk)
{
    const int nv = L->nv;
    const int cull = !(flag & 2);
    const int tge = mode & 1;
    const u32 code = L->code | ((c->semi || (mode & 2)) ? 2 : 0);
    DD_WIDEZ_BEGIN                                     /* port: true z past SZ 0x7FFF (draw distance) */
    for (; count > 0; count--, p += L->stride) {
        int vi[4], ni[4] = { 0, 0, 0, 0 };
        const u8* q = p + L->idx;
        if (L->lit && L->gour) {
            for (int i = 0; i < nv; i++) { ni[i] = rd16(q + i * 4); vi[i] = rd16(q + i * 4 + 2); }
        } else if (L->lit) {
            ni[0] = ni[1] = ni[2] = ni[3] = rd16(q);
            for (int i = 0; i < nv; i++) vi[i] = rd16(q + 2 + i * 2);
        } else {
            for (int i = 0; i < nv; i++) vi[i] = rd16(q + i * 2);
        }

        gte_ldv3(&c->vt[vi[0]], &c->vt[vi[1]], &c->vt[vi[2]]);
        gte_rtpt();
        if (CFC2(31) & GTE_REJECT) continue;
        if (cull) {
            gte_nclip();
            if (MFC2_S(24) <= 0) continue;
        }
        u32 xy[4];
        xy[0] = MFC2(12); xy[1] = MFC2(13); xy[2] = MFC2(14);

        /* colours now: light and depth cue use IR0 of this RTPT */
        u32 col[4];
        for (int i = 0; i < nv; i++) {
            if (i > 0 && !L->gour) { col[i] = col[0]; continue; }
            u32 rgb;
            if (L->ncol == 0) rgb = 0x808080;
            else rgb = rd32(p + L->col + (i < L->ncol ? i : 0) * 4) & 0xFFFFFF;
            rgb |= code << 24;
            col[i] = shade(c, L, ni[i], rgb, tge && L->tex);
        }

        int otz;
        if (nv == 4) {
            gte_ldv0(&c->vt[vi[3]]);
            gte_rtps();
            if (CFC2(31) & GTE_REJECT) continue;
            xy[3] = MFC2(14);
            gte_avsz4();
        } else {
            gte_avsz3();
        }
        otz = MFC2_S(7);
        if (PsyX_GTE_WideZ)   /* AVSZ3/4 of the true z (ZSF3/ZSF4 as the GTE uses them) */
            otz = nv == 4 ? (int)(((int64_t)(short)CFC2(30) * ((int64_t)DD_SZ(0) + DD_SZ(1) + DD_SZ(2) + DD_SZ(3))) >> 12)
                          : (int)(((int64_t)(short)CFC2(29) * ((int64_t)DD_SZ(1) + DD_SZ(2) + DD_SZ(3))) >> 12);
        if (otz <= 0) continue;
        int idx = otz >> c->shift;
        if (idx >= c->otn) continue;

        /* the GPU drops polygons wider than 1023 or taller than 511 pixels */
        int x0 = (short)xy[0], y0 = (short)(xy[0] >> 16), x1 = x0, y1 = y0;
        for (int i = 1; i < nv; i++) {
            int x = (short)xy[i], y = (short)(xy[i] >> 16);
            if (x < x0) x0 = x; if (x > x1) x1 = x;
            if (y < y0) y0 = y; if (y > y1) y1 = y;
        }
        if (x1 - x0 > 1023 || y1 - y0 > 511) continue;

        u32* w = pk + 1;
        for (int i = 0; i < nv; i++) {
            if (i == 0 || L->gour) *w++ = i == 0 ? ((col[0] & 0xFFFFFF) | code << 24) : (col[i] & 0xFFFFFF);
            *w++ = xy[i];
            if (L->tex) *w++ = rd32(p + L->uv + i * 4);
        }
        addPrim(c->org + idx, pk);
        setlen(pk, L->olen);
        pk = w;
    }
    DD_WIDEZ_END
    return pk;
}

/* ------------------------------------------------------------------ divided polygons (GsDOBJ2 attribute GsDIV1-5) */

/* An object whose attribute bits 9-11 hold a division level n draws its unlit polygons through libgs's divide
 * renderers. Two families exist:
 *   GsA4div* ("active" division, MAIN.EXE installs them in its GsSortObject4 table, see GsSetA4div):
 *     a polygon is drawn as it is when its OTZ >= z and the GTE raised no error; otherwise it is split
 *     recursively in four (midpoints of the edges, quads through the midpoint of the v0-v3 diagonal) while
 *     the GTE flags an error or its screen box is at least w x h, at most n times. A piece at level n is
 *     dropped if the GTE flags 13-16, 18 or 23-30 (coordinates saturated, behind the eye); pieces wholly
 *     off the screen are dropped at every level. Each split also draws a flat "crack filler" triangle
 *     along every split edge (corner, corner, midpoint) so rounding leaves no gap at T-junctions.
 *   GsTMDdiv* (libgs's default table): every polygon is split n times (2^n x 2^n pieces); emulated here with
 *     the same recursion, splitting down to level n.
 * Leaf pieces sort by SZ of their last vertex / 4, crack fillers by their AVSZ3, as the library does. */

typedef struct { short x, y, z; u8 u, v; u8 r, g, b, cd; } DV;   /* starts like an SVECTOR (gte_ldv*) */

static struct { int on, z, w, h; } adiv;
void libgs_tmd_reset(void) { memset(&adiv, 0, sizeof adiv); }    /* GsA4div* parameters, on = 0: GsTMDdiv* behaviour */

void GsSetA4div(int on, int z, int w, int h) { adiv.on = on; adiv.z = z; adiv.w = w; adiv.h = h; }

typedef struct {
    const Ctx* c;
    const Layout* L;
    int level;              /* division level (attribute bits 9-11) */
    u32 code;               /* GPU code of the whole polygon */
    u32 col0;               /* flat colour (code byte stripped) */
    u32 clut, tpage;        /* high halves of the first two uv words */
    int hw, hh;             /* half screen size */
    u32* pk;
} DivCtx;

static void dv_mid(DV* d, const DV* a, const DV* b)
{
    d->x = (short)((a->x + b->x) / 2);
    d->y = (short)((a->y + b->y) / 2);
    d->z = (short)((a->z + b->z) / 2);
    d->u = (u8)((a->u + b->u) >> 1);
    d->v = (u8)((a->v + b->v) >> 1);
    d->r = (u8)((a->r + b->r) >> 1);
    d->g = (u8)((a->g + b->g) >> 1);
    d->b = (u8)((a->b + b->b) >> 1);
    d->cd = 0;
}

static inline u32 dv_rgb(const DV* v) { return (u32)v->r | (u32)v->g << 8 | (u32)v->b << 16; }

/* write a polygon of n vertices and link it at OT position otz */
static void div_emit(DivCtx* d, const DV* const* v, const u32* xy, int n, u32 code, int otz)
{
    const Ctx* c = d->c;
    int idx = otz >> c->shift;
    if (idx < 0 || idx >= c->otn) return;
    const int gour = (code & 0x10) != 0, tex = (code & 4) != 0;
    u32* pk = d->pk;
    u32* w = pk + 1;
    for (int i = 0; i < n; i++) {
        if (i == 0) *w++ = (gour ? dv_rgb(v[0]) : d->col0) | code << 24;
        else if (gour) *w++ = dv_rgb(v[i]);
        *w++ = xy[i];
        if (tex) *w++ = (u32)v[i]->u | (u32)v[i]->v << 8 | (i == 0 ? d->clut : i == 1 ? d->tpage : 0) << 16;
    }
    addPrim(c->org + idx, pk);
    setlen(pk, (int)(w - pk - 1));
    d->pk = w;
}

/* crack filler a, b, m (m = midpoint of a-b): a triangle of the polygon's kind */
static void div_crack(DivCtx* d, const DV* a, const DV* b, const DV* m)
{
    gte_ldv3((const SVECTOR*)a, (const SVECTOR*)b, (const SVECTOR*)m);
    gte_rtpt();
    if ((int)CFC2(31) < 0) return;
    gte_avsz3();
    u32 xy[3] = { MFC2(12), MFC2(13), MFC2(14) };
    const DV* v[3] = { a, b, m };
    div_emit(d, v, xy, 3, d->code & ~0x0Au, MFC2_S(7));
}

/* the screen box of n projected vertices: 0 when it misses the screen */
static int div_box(const DivCtx* d, const u32* xy, int n, int* bw, int* bh)
{
    int x0 = (short)xy[0], x1 = x0, y0 = (short)(xy[0] >> 16), y1 = y0;
    for (int i = 1; i < n; i++) {
        int x = (short)xy[i], y = (short)(xy[i] >> 16);
        if (x < x0) x0 = x; if (x > x1) x1 = x;
        if (y < y0) y0 = y; if (y > y1) y1 = y;
    }
    if (x1 < -d->hw - dd_wide() || x0 > d->hw + dd_wide() || y1 < -d->hh || y0 > d->hh) return 0;   /* port: widescreen */
    *bw = x1 - x0; *bh = y1 - y0;
    return 1;
}

/* draw (or split) the piece; returns 1 when it is to be split */
static int div_test(DivCtx* d, const DV* const* v, int n, int depth)
{
    u32 xy[4], flags;
    gte_ldv3((const SVECTOR*)v[0], (const SVECTOR*)v[1], (const SVECTOR*)v[2]);
    gte_rtpt();
    flags = CFC2(31);
    xy[0] = MFC2(12); xy[1] = MFC2(13); xy[2] = MFC2(14);
    if (n == 4) {
        gte_ldv0((const SVECTOR*)v[3]);
        gte_rtps();
        flags |= CFC2(31);
        xy[3] = MFC2(14);
    }
    int otz = MFC2_S(19) >> 2;
    int bw, bh;
    if (!div_box(d, xy, n, &bw, &bh)) return 0;
    if (depth >= d->level) {
        if (flags & 0x7F85E000u) return 0;
    } else if ((int)flags < 0 || !adiv.on || bw >= adiv.w || bh >= adiv.h) {
        return 1;
    }
    div_emit(d, v, xy, n, d->code, otz);
    return 0;
}

static void div_quad(DivCtx* d, const DV* v0, const DV* v1, const DV* v2, const DV* v3, int depth)
{
    const DV* v[4] = { v0, v1, v2, v3 };
    if (!div_test(d, v, 4, depth)) return;
    DV m01, m02, m03, m13, m32;
    depth++;
    dv_mid(&m01, v0, v1); dv_mid(&m02, v0, v2); dv_mid(&m03, v0, v3);
    div_quad(d, v0, &m01, &m02, &m03, depth);
    div_crack(d, v0, v1, &m01);
    dv_mid(&m13, v1, v3);
    div_quad(d, v1, &m01, &m13, &m03, depth);
    div_crack(d, v1, v3, &m13);
    dv_mid(&m32, v3, v2);
    div_quad(d, v3, &m32, &m13, &m03, depth);
    div_crack(d, v3, v2, &m32);
    div_quad(d, v2, &m32, &m02, &m03, depth);
    div_crack(d, v2, v0, &m02);
}

static void div_tri(DivCtx* d, const DV* p0, const DV* p1, const DV* p2, int depth)
{
    const DV* v[3] = { p0, p1, p2 };
    if (!div_test(d, v, 3, depth)) return;
    DV m01, m02, m12;
    depth++;
    dv_mid(&m01, p0, p1); dv_mid(&m02, p0, p2);
    div_tri(d, p0, &m01, &m02, depth);
    div_crack(d, p0, p1, &m01);
    dv_mid(&m12, p1, p2);
    div_tri(d, &m12, &m01, &m02, depth);
    div_tri(d, &m12, &m01, p1, depth);
    div_crack(d, p1, p2, &m12);
    div_tri(d, &m12, p2, &m02, depth);
    div_crack(d, p2, p0, &m02);
}

/* unlit polygons of a divided object (GsA4divNF3 ... GsA4divTNG4 / GsTMDdiv*) */
static u32* sort_run_div(const Ctx* c, const u8* p, int count, const Layout* L, u32 mode, u32 flag, u32* pk, int level)
{
    const int nv = L->nv;
    const int cull = !(flag & 2);
    DivCtx d;
    d.c = c; d.L = L; d.level = level;
    d.code = L->code | (mode & 2);
    d.hw = gs_screen_w() / 2; d.hh = gs_screen_h() / 2;
    for (; count > 0; count--, p += L->stride) {
        const u8* q = p + L->idx;
        DV dv[4];
        for (int i = 0; i < nv; i++) {
            const SVECTOR* s = &c->vt[rd16(q + i * 2)];
            dv[i].x = s->vx; dv[i].y = s->vy; dv[i].z = s->vz;
            u32 uv = L->tex ? rd32(p + L->uv + i * 4) : 0;
            dv[i].u = (u8)uv; dv[i].v = (u8)(uv >> 8);
            u32 rgb = rd32(p + L->col + (i < L->ncol ? i : 0) * 4);
            dv[i].r = (u8)rgb; dv[i].g = (u8)(rgb >> 8); dv[i].b = (u8)(rgb >> 16); dv[i].cd = 0;
        }
        d.col0 = rd32(p + L->col) & 0xFFFFFF;
        d.clut = L->tex ? rd32(p + L->uv) >> 16 : 0;
        d.tpage = L->tex ? rd32(p + L->uv + 4) >> 16 : 0;

        gte_ldv3((SVECTOR*)&dv[0], (SVECTOR*)&dv[1], (SVECTOR*)&dv[2]);
        gte_rtpt();
        u32 f0 = CFC2(31), f1 = 0;
        if (cull) {
            gte_nclip();
            if (MFC2_S(24) <= 0) continue;
        }
        u32 xy[4] = { MFC2(12), MFC2(13), MFC2(14), 0 };
        int otz;
        if (nv == 4) {
            gte_ldv0((SVECTOR*)&dv[3]);
            gte_rtps();
            f1 = CFC2(31);
            if (f0 & f1 & 0x40000u) continue;   /* behind the eye on both sides */
            xy[3] = MFC2(14);
            gte_avsz4();
        } else {
            if (f0 & 0x40000u) continue;
            gte_avsz3();
        }
        otz = MFC2_S(7);
        d.pk = pk;
        if (adiv.on && otz >= adiv.z && (int)(f0 | f1) >= 0) {
            const DV* v[4] = { &dv[0], &dv[1], &dv[2], &dv[3] };
            div_emit(&d, v, xy, nv, d.code, otz);
        } else if (nv == 4) {
            div_quad(&d, &dv[0], &dv[1], &dv[2], &dv[3], 0);
        } else {
            div_tri(&d, &dv[0], &dv[1], &dv[2], 0);
        }
        pk = d.pk;
    }
    return pk;
}

/* attribute bits (GsDOBJ2.attribute) */
#define ATTR_LMODE(a)   (((a) >> 3) & 3)    /* light mode: 0 = GsSetLightMode's, 1 = with fog, 2 = without */
#define ATTR_LOFF(a)    (((a) >> 6) & 1)    /* light source calculation off */
#define ATTR_DIV(a)    (((a) >> 9) & 7)    /* division level: 2^n x 2^n pieces (GsDIV1-5) */
#define ATTR_SEMI(a)    (((a) >> 30) & 1)   /* semi-transparency on */
#define ATTR_HIDE(a)    (((a) >> 31) & 1)   /* not displayed */

void GsSortObject4(GsDOBJ2* o, GsOT* ot, int shift, u_int* scratch)
{
    (void)scratch;
    if (o == NULL || ATTR_HIDE(o->attribute) || !in_ram(o->tmd)) return;
    const TmdObj* t = P(o->tmd);
    if (!in_ram(t->vert_top) || !in_ram(t->primitive_top)) return;   /* garbage would crash here, not on the PS1 */
    Ctx c;
    c.vt = P(t->vert_top);
    c.nt = P(t->normal_top);
    c.org = P(ot->org);
    c.otn = 1 << ot->length;
    /* the OT ends at its tag (GsClearOt links org[0..] up to tag); a window into a bigger table
     * (org moved forward, as func_8003B3E4 does) has fewer entries than 1 << length */
    if (ot->tag > ot->org && (int)((ot->tag - ot->org) / 4) < c.otn) c.otn = (int)((ot->tag - ot->org) / 4);
    c.shift = shift;
    int lm = ATTR_LMODE(o->attribute);
    c.fog = lm == 1 || (lm == 0 && GsLIGHT_MODE == 1);
    c.lightoff = ATTR_LOFF(o->attribute);
    c.semi = ATTR_SEMI(o->attribute);
    const int div = ATTR_DIV(o->attribute);

    u32* pk = (u32*)GsGetWorkBase();
    const u8* p = P(t->primitive_top);
    int n = (int)t->n_primitive;
    while (n > 0) {
        u32 hdr = rd32(p), mode = hdr >> 24, flag = (hdr >> 16) & 0xFF;
        Layout L;
        if (!layout(mode, flag, &L)) {
            /* lines and sprites are not drawn; skip one primitive by its ilen */
            u32 ilen = (hdr >> 8) & 0xFF;
            if (ilen == 0) break;
            p += 4 + ilen * 4;
            n--;
            continue;
        }
        int cnt = run_length(hdr, L.stride, L.olen);
        if (cnt > n) cnt = n;
        if (div && !L.lit) pk = sort_run_div(&c, p, cnt, &L, mode, flag, pk, div);
        else pk = sort_run(&c, p, cnt, &L, mode, flag, pk);
        p += cnt * L.stride;
        n -= cnt;
    }
    if (getenv("TENCHU_PKLOG4")) { extern int g_tenchuFrame; u32 st = A(GsGetWorkBase()), en = A(pk);
        fprintf(stderr, "PK obj4 f%d tmd %08X prims %d %08X -> %08X shift %d\n", g_tenchuFrame, (unsigned)o->tmd, (int)t->n_primitive, st, en, shift); }
    GsSetWorkBase((PACKET*)pk);
}

/* The game calls these with n primitives of one type at primtop (the run length from the header) and its
 * packet pointer; they return the next free packet byte. Unlit primitives: colours are used as they are. */
static PACKET* tmd_fast(u32 mode, void* primtop, SVECTOR* vertop, PACKET* pk, int n, int shift, GsOT* ot)
{
    if (primtop == NULL || n <= 0) return pk;
    const u8* p = primtop;
    u32 hdr = rd32(p);
    Layout L;
    layout(mode, ((hdr >> 16) & 0xFE) | 1, &L);                /* no normals, whatever the flag says */
    if (n == (int)((u32)(L.stride / 4 - 1) << 8 | L.olen)) n = 1;
    Ctx c;
    c.vt = vertop;
    c.nt = NULL;
    c.org = P(ot->org);
    c.otn = 1 << ot->length;
    if (ot->tag > ot->org && (int)((ot->tag - ot->org) / 4) < c.otn) c.otn = (int)((ot->tag - ot->org) / 4);
    c.shift = shift;
    c.fog = 0;
    c.lightoff = 1;
    c.semi = 0;
    return (PACKET*)sort_run(&c, p, n, &L, mode, (hdr >> 16) & 0xFF, (u32*)pk);
}

PACKET* GsTMDfastTNF3(void* primtop, SVECTOR* vertop, PACKET* pk, int n, int shift, GsOT* ot)
{
    return tmd_fast(0x24, primtop, vertop, pk, n, shift, ot);
}

PACKET* GsTMDfastTNG3(void* primtop, SVECTOR* vertop, PACKET* pk, int n, int shift, GsOT* ot)
{
    return tmd_fast(0x34, primtop, vertop, pk, n, shift, ot);
}

/* ------------------------------------------------------------------ MAIN.EXE's renderer (func_8005B3A0) */

/* MAIN.EXE draws the stage and most models with its own routine instead of GsSortObject4: func_8005B3A0
 * walks the object's primitives while they are unlit (flag LGT) and calls one of 16 hand-written GTE
 * routines (table 0x80013E44, index (mode & 0x1C) + g_fogFlag) for each run. Those take their arguments in
 * registers, so they are written here as one C function with the same results:
 *
 *   table 0 (g_fogFlag 0):    z = (s/4 + s/16) / 16 with s = SZ1+SZ2+SZ3 of vertices 0-2, kept if 0 < z < zfar;
 *                             quads: vertex 3 is projected only for the packet
 *   table 1 (g_fogFlag 0x20): view-space x of vertex 2 in [-xlim, xlim) (0x2000), z = max(SZ) / 16 over all
 *                             vertices, kept if znear < z < zfar
 *   both: rejected on GTE_REJECT, kept only front facing (NCLIP > 0, no double-sided test), colours depth
 *         cued (DPCS/DPCT with IR0 of the vertex 0-2 RTPT), packet linked into org[otofs + z],
 *         GPU code 0x20 | (mode & 0x1C) (no semi-transparency, texture modulated).
 *
 * obj: the GsDOBJ2 (its tmd field = TMD object table entry); ot: its org is used; pk: packet pointer (the game
 * keeps it in GsOUT_PACKET_P, 0x800C4180); returns the new packet pointer.
 * table = g_fogFlag (0x8005B38C), znear = g_fogDist1 (0x8005B388), zfar = g_fogDist0 (0x8005B384).
 * xlim: the view-space x window of table 1, 0x2000 in the game (the port's draw distance option widens it). */
PACKET* TenchuSortTMD(GsDOBJ2* obj, GsOT* ot, int otofs, PACKET* pk, int table, int znear, int zfar, int xlim)
{
    if (!in_ram(obj->tmd)) return pk;
    const TmdObj* t = P(obj->tmd);
    if (!in_ram(t->vert_top) || !in_ram(t->primitive_top)) return pk;
    const SVECTOR* vt = P(t->vert_top);
    const u8* p = P(t->primitive_top);
    int n = (int)t->n_primitive;
    GsOT_TAG* org = (GsOT_TAG*)P(ot->org) + otofs;
    u32* out = (u32*)pk;
    const int fogset = table != 0;
    DD_WIDEZ_BEGIN                                     /* port: true z past SZ 0x7FFF (draw distance) */

    while (n > 0) {
        u32 hdr = rd32(p);
        if (!((hdr >> 16) & 1)) break;                 /* lit primitive: the routine stops */
        u32 mode = hdr >> 24;
        Layout L;
        layout((mode & 0x1C) | 0x20, 1, &L);           /* the table is indexed by IIP/QUAD/TME only */
        int cnt = (int)(hdr & 0xFFFF);
        if (cnt == (int)((u32)(L.stride / 4 - 1) << 8 | L.olen)) cnt = 1;
        n -= cnt;
        const int nv = L.nv;
        for (; cnt > 0; cnt--, p += L.stride) {
            const u8* q = p + L.idx;
            const SVECTOR* v0 = &vt[rd16(q)];
            const SVECTOR* v1 = &vt[rd16(q + 2)];
            const SVECTOR* v2 = &vt[rd16(q + 4)];
            u32 xy3 = 0;
            if (nv == 4 && fogset) {
                gte_ldv0(&vt[rd16(q + 6)]);
                gte_rtps();
                xy3 = MFC2(14);
            }
            gte_ldv3(v0, v1, v2);
            gte_rtpt();
            if (CFC2(31) & GTE_REJECT) continue;
            int z;
            if (fogset) {
                if (xlim == 0x2000) { if ((u32)(MFC2_S(25) + 0x2000) >> 14) continue; }
                else if (MFC2_S(25) < -xlim || MFC2_S(25) >= xlim) continue;
                gte_nclip();
                if (MFC2_S(24) <= 0) continue;
                u32 s1 = DD_SZ(1), s2 = DD_SZ(2), s3 = DD_SZ(3), m = s1 > s2 ? s1 : s2;
                if (s3 > m) m = s3;
                if (nv == 4) { u32 s0 = DD_SZ(0); if (s0 > m) m = s0; }
                z = (int)(m >> 4);
                if (z <= znear || z >= zfar) continue;
            } else {
                gte_nclip();
                u32 s = DD_SZ(1) + DD_SZ(2) + DD_SZ(3);
                z = (int)(((s >> 4) + (s >> 2)) >> 4);
                if (MFC2_S(24) <= 0 || z <= 0 || z >= zfar) continue;
            }
            u32 xy[3] = { MFC2(12), MFC2(13), MFC2(14) };

            /* depth cue with IR0 of the RTPT */
            u32 col[4];
            if (!L.gour) {
                MTC2(rd32(p + L.col), 6);
                gte_dpcs();
                col[0] = col[1] = col[2] = col[3] = MFC2(22);
            } else {
                if (nv == 4) {
                    MTC2(rd32(p + L.col + 12), 6);
                    gte_dpcs();
                    col[3] = MFC2(22);
                }
                MTC2(rd32(p + L.col), 20);
                MTC2(rd32(p + L.col + 4), 21);
                MTC2(rd32(p + L.col + 8), 22);
                MTC2(rd32(p + L.col + 8), 6);
                gte_dpct();
                col[0] = MFC2(20); col[1] = MFC2(21); col[2] = MFC2(22);
            }
            if (nv == 4 && !fogset) {
                gte_ldv0(&vt[rd16(q + 6)]);
                gte_rtps();
                xy3 = MFC2(14);
            }

            u32* w = out + 1;
            for (int i = 0; i < nv; i++) {
                if (i == 0) *w++ = (col[0] & 0xFFFFFF) | (u32)L.code << 24;
                else if (L.gour) *w++ = col[i];
                *w++ = i < 3 ? xy[i] : xy3;
                if (L.tex) *w++ = rd32(p + L.uv + i * 4);
            }
            addPrim(org + z, out);
            setlen(out, L.olen);
            out = w;
        }
    }
    DD_WIDEZ_END
    return (PACKET*)out;
}

/* ------------------------------------------------------------------ native 3D (NATIVE_RENDER.md)
 *
 * The stage's TMD models as TenchuSortTMD draws them (unlit primitives, the routine stops at the first lit
 * one; front faces only; depth cue to the far colour), but in float from the model data: the camera is
 * GsSetRefView2's in double (gs_view_double), the model's local->world matrix is composed in double, and every
 * corner keeps its exact screen position and view depth. No GTE, no ordering table: PsyCross draws the list
 * first with a depth buffer (PsyX_n3d.h), so nothing snaps to whole pixels, textures are perspective-correct,
 * and there is no 16-bit depth limit. Fog is per corner (the PS1: one IR0 per polygon). */
#include <stdlib.h>
#include "PsyX/PsyX_n3d.h"

extern int PsyX_GTE_DQAScale;

static int s_n3dOn = -1;
int n3d_on(void)
{
    if (s_n3dOn < 0) {
        const char* e = getenv("TENCHU_NATIVE3D");
        s_n3dOn = !(e != NULL && *e == '0');      /* on by default; TENCHU_NATIVE3D=0: the console path */
        fprintf(stderr, "native 3D stage renderer: %s (TENCHU_NATIVE3D)\n", s_n3dOn ? "on" : "off");
    }
    return s_n3dOn;
}

static u32* s_npk;              /* packets: tag word + GPU packet */
static int s_npkN, s_npkCap;
static PsyX_N3DVert* s_nvx;     /* their corners */
static int s_nvxN, s_nvxCap;
static float* s_ntv;            /* a model's vertices in view space */
static int s_ntvCap;
static double s_nvr[9], s_nvt[3];
static float s_nh, s_nofx, s_nofy, s_ndqa, s_ndqb, s_nfc[3];
static int s_nst[8];
typedef struct { int pk, vx; float z; } N3DSemi;
static u32* s_spk;              /* semi-transparent polygons, and where each starts */
static int s_spkN, s_spkCap;
static PsyX_N3DVert* s_svx;
static int s_svxN, s_svxCap;
static N3DSemi* s_sidx;
static int s_sidxN, s_sidxCap;            /* TENCHU_N3DSTATS: objects, drawn, lit stop (prims left), near/far, side, back, bad */

static void* n3d_grow(void* p, int* cap, int need, size_t el)
{
    if (need <= *cap) return p;
    int c = *cap ? *cap : 4096;
    while (c < need) c *= 2;
    p = realloc(p, (size_t)c * el);
    if (!p) { fprintf(stderr, "native 3D: out of memory\n"); abort(); }
    *cap = c;
    return p;
}

void n3d_begin(void)
{
    s_npkN = s_nvxN = 0;
    s_spkN = s_svxN = s_sidxN = 0;
    gs_view_double(s_nvr, s_nvt);
    memset(s_nst, 0, sizeof s_nst);
    s_nofx = (float)(int)CFC2(24) / 65536.0f;
    s_nofy = (float)(int)CFC2(25) / 65536.0f;
    s_nh = (float)(u16)CFC2(26);
    s_ndqa = (float)(short)CFC2(27) * (float)PsyX_GTE_DQAScale / 4096.0f;
    s_ndqb = (float)(int)CFC2(28);
    for (int i = 0; i < 3; i++) s_nfc[i] = (float)(int)CFC2(21 + i) / 16.0f;
}

/* the GTE's depth cue (RTPS IR0, then DPCS) for one corner, in float */
static u32 n3d_fog(u32 c, float z)
{
    float q = z > 0.0f ? s_nh * 65536.0f / z : 131071.0f;
    if (q > 131071.0f) q = 131071.0f;
    float ir0 = (s_ndqb + s_ndqa * q) / 4096.0f;
    if (ir0 < 0.0f) ir0 = 0.0f;
    if (ir0 > 4096.0f) ir0 = 4096.0f;
    const float f = ir0 / 4096.0f;
    u32 out = 0;
    for (int i = 0; i < 3; i++) {
        const float v = (float)((c >> (i * 8)) & 0xFF);
        float r = v + f * (s_nfc[i] - v);
        if (r < 0.0f) r = 0.0f;
        if (r > 255.0f) r = 255.0f;
        out |= (u32)(r + 0.5f) << (i * 8);
    }
    return out;
}

static inline u32 n3d_xy(float x, float y)
{
    if (x < -1024.0f) x = -1024.0f;
    if (x > 1023.0f) x = 1023.0f;
    if (y < -1024.0f) y = -1024.0f;
    if (y > 1023.0f) y = 1023.0f;
    return (u32)(u16)(short)lrintf(x) | (u32)(u16)(short)lrintf(y) << 16;
}

/* the GTE's integer screen position of a view-space point (RTPS: IR saturation, SZ clamp, the divide's
   overflow at SZ <= H/2, SX/SY saturation): the face test uses it, so faces are kept or dropped exactly as on
   the console, even for corners near or behind the camera, where the console's projection is meaningless */
static void n3d_gte_xy(const float* c, long long* sx, long long* sy)
{
    const long long h = (long long)s_nh;
    long long sz = (long long)c[2];
    if (sz < 0) sz = 0;
    if (sz > 0xFFFF) sz = 0xFFFF;
    long long q;
    if (h < sz * 2) {
        q = ((h * 0x20000) / sz + 1) / 2;
        if (q > 0x1FFFF) q = 0x1FFFF;
    } else
        q = 0x1FFFF;
    long long ir1 = (long long)c[0], ir2 = (long long)c[1];
    if (ir1 < -0x8000) ir1 = -0x8000;
    if (ir1 > 0x7FFF) ir1 = 0x7FFF;
    if (ir2 < -0x8000) ir2 = -0x8000;
    if (ir2 > 0x7FFF) ir2 = 0x7FFF;
    long long x = ((long long)(s_nofx * 65536.0f) + ir1 * q) >> 16, y = ((long long)(s_nofy * 65536.0f) + ir2 * q) >> 16;
    if (x < -0x400) x = -0x400;
    if (x > 0x3FF) x = 0x3FF;
    if (y < -0x400) y = -0x400;
    if (y > 0x3FF) y = 0x3FF;
    *sx = x;
    *sy = y;
}

/* ---- divided polygons of the nearest models (GsSortObject4 with GsDIVn, GsA4div): the same recursion as
   sort_run_div / div_test, deciding every piece with the console's integer projection and flags, but drawing
   the surviving pieces in float. No crack fillers: float pieces share their edges exactly. */

typedef struct { float x, y, z; float u, v, r, g, b; } N3DC;    /* a corner in view space */

/* the GTE flags of projecting one corner (RTPS, 16-bit limits: the console's divide path has no wide depth),
   and its integer SX, SY, SZ */
static u32 n3d_gte_flags(const N3DC* c, long long* sx, long long* sy, long long* sz)
{
    u32 f = 0;
    long long ir1 = (long long)c->x, ir2 = (long long)c->y, z = (long long)c->z;
    if (ir1 > 0x7FFF) { ir1 = 0x7FFF; f |= 1u << 24; }
    if (ir1 < -0x8000) { ir1 = -0x8000; f |= 1u << 24; }
    if (ir2 > 0x7FFF) { ir2 = 0x7FFF; f |= 1u << 23; }
    if (ir2 < -0x8000) { ir2 = -0x8000; f |= 1u << 23; }
    if (z < 0) { z = 0; f |= 1u << 18; }
    if (z > 0xFFFF) { z = 0xFFFF; f |= 1u << 18; }
    const long long h = (long long)s_nh;
    long long q;
    if (h < z * 2) {
        q = ((h * 0x20000) / z + 1) / 2;
        if (q > 0x1FFFF) q = 0x1FFFF;
    } else {
        q = 0x1FFFF;
        f |= 1u << 17;
    }
    long long x = ((long long)(s_nofx * 65536.0f) + ir1 * q) >> 16, y = ((long long)(s_nofy * 65536.0f) + ir2 * q) >> 16;
    if (x < -0x400) { x = -0x400; f |= 1u << 14; }
    if (x > 0x3FF) { x = 0x3FF; f |= 1u << 14; }
    if (y < -0x400) { y = -0x400; f |= 1u << 13; }
    if (y > 0x3FF) { y = 0x3FF; f |= 1u << 13; }
    *sx = x;
    *sy = y;
    *sz = z;
    if (f & 0x7F87E000u) f |= 0x80000000u;
    return f;
}

/* the GPU drops polygons wider than 1023 or taller than 511 pixels (in 320x240 screen pixels) */
static int n3d_gpu_too_big(const float* sx, const float* sy, int n)
{
    float x0 = sx[0], x1 = sx[0], y0 = sy[0], y1 = sy[0];
    for (int i = 1; i < n; i++) {
        if (sx[i] < x0) x0 = sx[i]; if (sx[i] > x1) x1 = sx[i];
        if (sy[i] < y0) y0 = sy[i]; if (sy[i] > y1) y1 = sy[i];
    }
    return (int)x1 - (int)x0 > 1023 || (int)y1 - (int)y0 > 511;
}

static void n3d_emit_piece(const N3DC* const* v, int n, u32 code, int semi, u32 clut, u32 tpage, int tex)
{
    u32** bpk = semi ? &s_spk : &s_npk;
    int* bn = semi ? &s_spkN : &s_npkN;
    int* bcap = semi ? &s_spkCap : &s_npkCap;
    PsyX_N3DVert** bvx = semi ? &s_svx : &s_nvx;
    int* bvn = semi ? &s_svxN : &s_nvxN;
    int* bvcap = semi ? &s_svxCap : &s_nvxCap;
    {
        float px[4], py[4];
        for (int i = 0; i < n; i++) {
            const float z = v[i]->z > 0.5f ? v[i]->z : 0.5f;
            px[i] = s_nofx + s_nh * v[i]->x / z;
            py[i] = s_nofy + s_nh * v[i]->y / z;
        }
        if (n3d_gpu_too_big(px, py, n)) { s_nst[4]++; return; }
    }
    *bpk = n3d_grow(*bpk, bcap, *bn + 16, sizeof(u32));
    *bvx = n3d_grow(*bvx, bvcap, *bvn + 4, sizeof(PsyX_N3DVert));
    float zmx = v[0]->z;
    for (int i = 1; i < n; i++) if (v[i]->z > zmx) zmx = v[i]->z;
    if (semi) {
        s_sidx = n3d_grow(s_sidx, &s_sidxCap, s_sidxN + 1, sizeof(N3DSemi));
        N3DSemi* e = &s_sidx[s_sidxN++];
        e->pk = *bn;
        e->vx = *bvn;
        e->z = zmx;
    }
    const int olen = gpu_olen[(tex ? 1 : 0) | (n == 4 ? 2 : 0) | 4];
    code = (code & ~0x08u) | (n == 4 ? 0x08u : 0) | 0x10 | (semi ? 2 : 0);
    u32* w = *bpk + *bn;
    *w++ = (u32)olen << 24;
    for (int i = 0; i < n; i++) {
        float z = v[i]->z;
        if (z > -1e-3f && z < 1e-3f) z = z < 0.0f ? -1e-3f : 1e-3f;
        const float sx = s_nofx + s_nh * v[i]->x / z, sy = s_nofy + s_nh * v[i]->y / z;
        const u32 col = (u32)(v[i]->r + 0.5f) | (u32)(v[i]->g + 0.5f) << 8 | (u32)(v[i]->b + 0.5f) << 16;
        *w++ = col | (i == 0 ? code << 24 : 0);
        *w++ = n3d_xy(sx, sy);
        if (tex) *w++ = (u32)(v[i]->u + 0.5f) | (u32)(v[i]->v + 0.5f) << 8 | (i == 0 ? clut : i == 1 ? tpage : 0) << 16;
        PsyX_N3DVert* pv = &(*bvx)[(*bvn)++];
        pv->sx = sx;
        pv->sy = sy;
        pv->z = v[i]->z;
    }
    *bn = (int)(w - *bpk);
}

typedef struct { int level, semi, tex, hw, hh; u32 code, clut, tpage; } N3DDiv;

static void n3d_mid(N3DC* d, const N3DC* a, const N3DC* b)
{
    d->x = (a->x + b->x) * 0.5f; d->y = (a->y + b->y) * 0.5f; d->z = (a->z + b->z) * 0.5f;
    d->u = (a->u + b->u) * 0.5f; d->v = (a->v + b->v) * 0.5f;
    d->r = (a->r + b->r) * 0.5f; d->g = (a->g + b->g) * 0.5f; d->b = (a->b + b->b) * 0.5f;
}

/* div_test: 1 = split it */
static int n3d_div_test(const N3DDiv* d, const N3DC* const* v, int n, int depth)
{
    u32 flags = 0;
    long long sx[4], sy[4], sz[4];
    for (int i = 0; i < n; i++) flags |= n3d_gte_flags(v[i], &sx[i], &sy[i], &sz[i]);
    long long x0 = sx[0], x1 = sx[0], y0 = sy[0], y1 = sy[0];
    for (int i = 1; i < n; i++) {
        if (sx[i] < x0) x0 = sx[i]; if (sx[i] > x1) x1 = sx[i];
        if (sy[i] < y0) y0 = sy[i]; if (sy[i] > y1) y1 = sy[i];
    }
    if (x1 < -d->hw - dd_wide() || x0 > d->hw + dd_wide() || y1 < -d->hh || y0 > d->hh) return 0;
    if (depth >= d->level) {
        if (flags & 0x7F85E000u) return 0;
    } else if ((int)flags < 0 || !adiv.on || x1 - x0 >= adiv.w || y1 - y0 >= adiv.h) {
        return 1;
    }
    n3d_emit_piece(v, n, d->code, d->semi, d->clut, d->tpage, d->tex);
    return 0;
}

static void n3d_div_quad(const N3DDiv* d, const N3DC* v0, const N3DC* v1, const N3DC* v2, const N3DC* v3, int depth)
{
    const N3DC* v[4] = { v0, v1, v2, v3 };
    if (!n3d_div_test(d, v, 4, depth)) return;
    N3DC m01, m02, m03, m13, m32;
    depth++;
    n3d_mid(&m01, v0, v1); n3d_mid(&m02, v0, v2); n3d_mid(&m03, v0, v3);
    n3d_mid(&m13, v1, v3); n3d_mid(&m32, v3, v2);
    n3d_div_quad(d, v0, &m01, &m02, &m03, depth);
    n3d_div_quad(d, v1, &m01, &m13, &m03, depth);
    n3d_div_quad(d, v3, &m32, &m13, &m03, depth);
    n3d_div_quad(d, v2, &m32, &m02, &m03, depth);
}

static void n3d_div_tri(const N3DDiv* d, const N3DC* p0, const N3DC* p1, const N3DC* p2, int depth)
{
    const N3DC* v[3] = { p0, p1, p2 };
    if (!n3d_div_test(d, v, 3, depth)) return;
    N3DC m01, m02, m12;
    depth++;
    n3d_mid(&m01, p0, p1); n3d_mid(&m02, p0, p2); n3d_mid(&m12, p1, p2);
    n3d_div_tri(d, p0, &m01, &m02, depth);
    n3d_div_tri(d, &m12, &m01, &m02, depth);
    n3d_div_tri(d, &m12, &m01, p1, depth);
    n3d_div_tri(d, &m12, p2, &m02, depth);
}

/* sort_run_div's per-polygon part */
static void n3d_div_prim(const u8* p, const Layout* L, const float* const* c, u32 mode, u32 flag, int semi, int level)
{
    const int nv = L->nv;
    N3DC v[4];
    for (int i = 0; i < nv; i++) {
        v[i].x = c[i][0]; v[i].y = c[i][1]; v[i].z = c[i][2];
        const u32 uv = L->tex ? rd32(p + L->uv + i * 4) : 0;
        v[i].u = (float)(uv & 0xFF); v[i].v = (float)((uv >> 8) & 0xFF);
        const u32 rgb = rd32(p + L->col + (i < L->ncol ? i : 0) * 4);
        v[i].r = (float)(rgb & 0xFF); v[i].g = (float)((rgb >> 8) & 0xFF); v[i].b = (float)((rgb >> 16) & 0xFF);
    }
    N3DDiv d;
    d.level = level;
    d.semi = semi;
    d.tex = L->tex;
    d.code = L->code | (mode & 2);
    d.clut = L->tex ? rd32(p + L->uv) >> 16 : 0;
    d.tpage = L->tex ? rd32(p + L->uv + 4) >> 16 : 0;
    d.hw = gs_screen_w() / 2;
    d.hh = gs_screen_h() / 2;

    long long sx[4], sy[4], sz[4];
    u32 f0 = 0, f1 = 0;
    for (int i = 0; i < 3; i++) f0 |= n3d_gte_flags(&v[i], &sx[i], &sy[i], &sz[i]);
    if (!(flag & 2)) {
        const long long nclip = sx[0] * sy[1] + sx[1] * sy[2] + sx[2] * sy[0] - sx[0] * sy[2] - sx[1] * sy[0] - sx[2] * sy[1];
        if (nclip <= 0) { s_nst[5]++; return; }
    }
    long long otz;
    if (nv == 4) {
        f1 = n3d_gte_flags(&v[3], &sx[3], &sy[3], &sz[3]);
        if (f0 & f1 & 0x40000u) return;
        otz = ((long long)(short)CFC2(30) * (sz[0] + sz[1] + sz[2] + sz[3])) >> 12;
    } else {
        if (f0 & 0x40000u) return;
        otz = ((long long)(short)CFC2(29) * (sz[0] + sz[1] + sz[2])) >> 12;
    }
    s_nst[1]++;
    if (adiv.on && otz >= adiv.z && (int)(f0 | f1) >= 0) {
        const N3DC* pv[4] = { &v[0], &v[1], &v[2], &v[3] };
        n3d_emit_piece(pv, nv, d.code, semi, d.clut, d.tpage, d.tex);
    } else if (nv == 4) {
        n3d_div_quad(&d, &v[0], &v[1], &v[2], &v[3], 0);
    } else {
        n3d_div_tri(&d, &v[0], &v[1], &v[2], 0);
    }
}

/* znear: TenchuSortTMD's near limit (the polygon is dropped when its farthest corner's z >> 4 is <= znear, and
   when a corner of the first three is nearer than H/2: the GTE's divide overflow), which hides walls between
   the camera and the player; < 0: the nearest models (GsSortObject4, divided), only the near plane */
static void n3d_object_in(GsCOORDINATE2* coord, GsDOBJ2* obj, int zfar, int znear)
{
    if (obj == NULL || ATTR_HIDE(obj->attribute) || !in_ram(obj->tmd)) return;   /* hidden: not drawn (GsSortObject4) */
    const TmdObj* t = P(obj->tmd);
    if (!in_ram(t->vert_top) || !in_ram(t->primitive_top) || t->n_vert > 65536) return;
    const SVECTOR* vt = P(t->vert_top);
    const int nvert = (int)t->n_vert;

    /* local -> view in double: camera * local->world */
    MATRIX lw;
    GsGetLw(coord, &lw);
    double l[9], r[9], tr[3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) l[i * 3 + j] = lw.m[i][j] / 4096.0;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r[i * 3 + j] = s_nvr[i * 3] * l[j] + s_nvr[i * 3 + 1] * l[3 + j] + s_nvr[i * 3 + 2] * l[6 + j];
    for (int i = 0; i < 3; i++)
        tr[i] = s_nvt[i] + s_nvr[i * 3] * lw.t[0] + s_nvr[i * 3 + 1] * lw.t[1] + s_nvr[i * 3 + 2] * lw.t[2];

    s_ntv = n3d_grow(s_ntv, &s_ntvCap, nvert * 3, sizeof(float));
    for (int i = 0; i < nvert; i++) {
        const double x = vt[i].vx, y = vt[i].vy, z = vt[i].vz;
        for (int k = 0; k < 3; k++)
            s_ntv[i * 3 + k] = (float)(r[k * 3] * x + r[k * 3 + 1] * y + r[k * 3 + 2] * z + tr[k]);
    }

    const float zmax = (float)zfar * 16.0f;                     /* TenchuSortTMD: max SZ >> 4 >= zfar */
    const float kx = (160.0f + (float)dd_wide() + 64.0f) / s_nh, ky = (120.0f + 64.0f) / s_nh;
    const u8* p = P(t->primitive_top);
    int n = (int)t->n_primitive;

    /* the nearest models: GsSortObject4's rules (every polygon type, the object's semi-transparency and
       division attribute); the rest: TenchuSortTMD's (stops at the first lit primitive, all opaque) */
    const int gs4 = znear < 0;
    const int div = gs4 ? ATTR_DIV(obj->attribute) : 0;
    const int osemi = gs4 && ATTR_SEMI(obj->attribute);
    s_nst[0]++;
    while (n > 0) {
        const u32 hdr = rd32(p);
        const u32 mode = hdr >> 24, flag = (hdr >> 16) & 0xFF;
        Layout L;
        int cnt;
        if (gs4) {
            if (!layout(mode, flag, &L)) {                      /* lines, sprites: not drawn */
                const u32 ilen = (hdr >> 8) & 0xFF;
                if (ilen == 0) break;
                p += 4 + ilen * 4;
                n--;
                continue;
            }
            cnt = run_length(hdr, L.stride, L.olen);
            if (cnt > n) cnt = n;
            if (L.lit) {                                        /* lit: not drawn natively yet */
                s_nst[2] += cnt;
                p += cnt * L.stride;
                n -= cnt;
                continue;
            }
        } else {
            if (!(flag & 1)) { s_nst[2] += n; break; }          /* lit primitive: the routine stops */
            layout((mode & 0x1C) | 0x20, 1, &L);
            cnt = (int)(hdr & 0xFFFF);
            if (cnt == (int)((u32)(L.stride / 4 - 1) << 8 | L.olen)) cnt = 1;
        }
        const int semi = osemi || (gs4 && (mode & 2));
        n -= cnt;
        const int nv = L.nv;
        const int olen = gpu_olen[((mode >> 2) & 3) | 4];      /* as gouraud: a colour per corner */
        for (; cnt > 0; cnt--, p += L.stride) {
            const u8* q = p + L.idx;
            const float* c[4];
            int bad = 0;
            for (int i = 0; i < nv; i++) {
                const int vi = rd16(q + i * 2);
                if (vi >= nvert) { bad = 1; break; }
                c[i] = &s_ntv[vi * 3];
            }
            if (bad) { s_nst[6]++; continue; }
            if (gs4 && div) {
                n3d_div_prim(p, &L, c, mode, flag, semi, div);
                continue;
            }

            float zmn = c[0][2], zmx = c[0][2];
            for (int i = 1; i < nv; i++) {
                if (c[i][2] < zmn) zmn = c[i][2];
                if (c[i][2] > zmx) zmx = c[i][2];
            }
            /* the nearest models (GsSortObject4) have no far limit on the console; the rest TenchuSortTMD's */
            if (zmx < PSYX_N3D_NEAR || (znear >= 0 && zmx >= zmax)) { s_nst[3]++; continue; }
            if (gs4 && !div) {                                  /* GTE_REJECT on any corner: no piece drawn */
                int rej = 0;
                for (int i = 0; i < nv && !rej; i++) {
                    const float z = c[i][2];
                    if (z <= s_nh * 0.5f) { rej = 1; break; }
                    if (c[i][0] > 32767.0f || c[i][0] < -32768.0f || c[i][1] > 32767.0f || c[i][1] < -32768.0f ||
                        (!PsyX_GTE_WideZ && z > 32767.0f)) { rej = 1; break; }
                    const float sx = s_nofx + s_nh * c[i][0] / z, sy = s_nofy + s_nh * c[i][1] / z;
                    rej = sx < -1024.0f || sx > 1023.0f || sy < -1024.0f || sy > 1023.0f;
                }
                if (rej) { s_nst[3]++; continue; }
            }
            if (znear >= 0 && (zmx < (float)(znear + 1) * 16.0f ||
                               c[0][2] <= s_nh * 0.5f || c[1][2] <= s_nh * 0.5f || c[2][2] <= s_nh * 0.5f)) {
                s_nst[3]++;
                continue;
            }
            if (zmn > 0.0f) {                                   /* outside one side of the view */
                int l0 = 1, r0 = 1, t0 = 1, b0 = 1;
                for (int i = 0; i < nv; i++) {
                    const float x = c[i][0], y = c[i][1], z = c[i][2];
                    l0 &= x < -z * kx; r0 &= x > z * kx; t0 &= y < -z * ky; b0 &= y > z * ky;
                }
                if (l0 | r0 | t0 | b0) { s_nst[4]++; continue; }
            }
            /* front faces only. Where the console's projection is exact enough (corners beyond H/2, not
               saturated) its NCLIP > 0 is the view-space determinant > 0, which also keeps the far, nearly
               edge-on polygons that round to no area at 320x240 but cover pixels at higher resolutions; near
               the camera the GTE's own integer NCLIP decides (see n3d_gte_xy) */
            const float lim = s_nh * 0.5f;
            /* (past the 16-bit range the draw-distance option's wide depth projects exactly too) */
            int exact = c[0][2] > lim && c[1][2] > lim && c[2][2] > lim;
            /* the nearest models (GsSortObject4) keep both sides of double-sided (FCE) polygons */
            const int cull = !(znear < 0 && ((hdr >> 16) & 2));
            static int gtecull = -1;
            if (gtecull < 0) { const char* e = getenv("TENCHU_N3DGTECULL"); gtecull = e && *e == '1'; }
            if (gtecull) exact = 0;
            if (!cull) {
            } else if (exact) {
                const double det =
                    (double)c[0][0] * ((double)c[1][1] * c[2][2] - (double)c[1][2] * c[2][1]) -
                    (double)c[0][1] * ((double)c[1][0] * c[2][2] - (double)c[1][2] * c[2][0]) +
                    (double)c[0][2] * ((double)c[1][0] * c[2][1] - (double)c[1][1] * c[2][0]);
                if (det <= 0.0) { s_nst[5]++; continue; }
            } else {
                long long gx[3], gy[3];
                for (int i = 0; i < 3; i++) n3d_gte_xy(c[i], &gx[i], &gy[i]);
                const long long nclip = gx[0] * gy[1] + gx[1] * gy[2] + gx[2] * gy[0] - gx[0] * gy[2] - gx[1] * gy[0] - gx[2] * gy[1];
                if (nclip <= 0) { s_nst[5]++; continue; }
            }
            {
                float px[4], py[4];
                for (int i = 0; i < nv; i++) {
                    const float z = c[i][2] > 0.5f ? c[i][2] : 0.5f;
                    px[i] = s_nofx + s_nh * c[i][0] / z;
                    py[i] = s_nofy + s_nh * c[i][1] / z;
                }
                if (n3d_gpu_too_big(px, py, nv)) { s_nst[4]++; continue; }
            }
            s_nst[1]++;

            /* semi-transparent polygons go to their own list, drawn after the opaque ones, back to front */
            u32** bpk = semi ? &s_spk : &s_npk;
            int* bn = semi ? &s_spkN : &s_npkN;
            int* bcap = semi ? &s_spkCap : &s_npkCap;
            PsyX_N3DVert** bvx = semi ? &s_svx : &s_nvx;
            int* bvn = semi ? &s_svxN : &s_nvxN;
            int* bvcap = semi ? &s_svxCap : &s_nvxCap;
            *bpk = n3d_grow(*bpk, bcap, *bn + 16, sizeof(u32));
            *bvx = n3d_grow(*bvx, bvcap, *bvn + 4, sizeof(PsyX_N3DVert));
            if (semi) {
                s_sidx = n3d_grow(s_sidx, &s_sidxCap, s_sidxN + 1, sizeof(N3DSemi));
                N3DSemi* e = &s_sidx[s_sidxN++];
                e->pk = *bn;
                e->vx = *bvn;
                e->z = zmx;
            }
            u32* w = *bpk + *bn;
            *w++ = (u32)olen << 24;
            const u32 code = L.code | 0x10 | (semi ? 2 : 0);
            for (int i = 0; i < nv; i++) {
                float z = c[i][2];
                if (z > -1e-3f && z < 1e-3f) z = z < 0.0f ? -1e-3f : 1e-3f;
                const float sx = s_nofx + s_nh * c[i][0] / z, sy = s_nofy + s_nh * c[i][1] / z;
                const u32 col = L.ncol == 0 ? 0x808080 : rd32(p + L.col + (i < L.ncol ? i : 0) * 4) & 0xFFFFFF;
                *w++ = n3d_fog(col, c[i][2]) | (i == 0 ? code << 24 : 0);
                *w++ = n3d_xy(sx, sy);
                if (L.tex) *w++ = rd32(p + L.uv + i * 4);
                PsyX_N3DVert* v = &(*bvx)[(*bvn)++];
                v->sx = sx;
                v->sy = sy;
                v->z = c[i][2];
            }
            *bn = (int)(w - *bpk);
        }
    }
}

/* debugging: TENCHU_N3DDUMP=1 prints every object's screen box (PSX pixels) and what was drawn */
void n3d_object(GsCOORDINATE2* coord, GsDOBJ2* obj, int zfar, int znear)
{
    static int dump = -1;
    if (dump < 0) dump = getenv("TENCHU_N3DDUMP") != NULL;
    static unsigned skip = 1;
    if (skip == 1) { const char* e = getenv("TENCHU_N3DSKIPOBJ"); skip = e ? (unsigned)strtoul(e, NULL, 16) : 0; }
    if (skip && obj && (unsigned)A(obj) == skip) return;
    const int v0 = s_nvxN, s0 = s_svxN;
    n3d_object_in(coord, obj, zfar, znear);
    if (!dump || (s_nvxN == v0 && s_svxN == s0)) return;
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f, z0 = 1e9f;
    for (int k = 0; k < 2; k++) {
        const PsyX_N3DVert* vv = k ? s_svx + s0 : s_nvx + v0;
        const int cnt = k ? s_svxN - s0 : s_nvxN - v0;
        for (int i = 0; i < cnt; i++) {
            if (vv[i].sx < x0) x0 = vv[i].sx; if (vv[i].sx > x1) x1 = vv[i].sx;
            if (vv[i].sy < y0) y0 = vv[i].sy; if (vv[i].sy > y1) y1 = vv[i].sy;
            if (vv[i].z < z0) z0 = vv[i].z;
        }
    }
    extern int g_tenchuFrame;
    fprintf(stderr, "N3DDUMP f%d obj %08X attr %08X znear %d verts %d semi %d box %.0f,%.0f..%.0f,%.0f zmin %.0f\n",
            g_tenchuFrame, (unsigned)A(obj), (unsigned)obj->attribute, znear, s_nvxN - v0, s_svxN - s0, x0, y0, x1, y1, z0);
}

/* debugging (TENCHU_N3DCMP): the reject counters of the last n3d_object */
int n3d_last_drawn(int* st)
{
    memcpy(st, s_nst, sizeof s_nst);
    return s_nst[1];
}
void n3d_discard(void) { s_npkN = s_nvxN = 0; s_spkN = s_svxN = s_sidxN = 0; }

static int n3d_semi_cmp(const void* a, const void* b)
{
    const float za = ((const N3DSemi*)a)->z, zb = ((const N3DSemi*)b)->z;
    return za < zb ? 1 : za > zb ? -1 : 0;      /* far first */
}
void n3d_view_of(int x, int y, int z, float* o)
{
    for (int i = 0; i < 3; i++) o[i] = (float)(s_nvr[i * 3] * x + s_nvr[i * 3 + 1] * y + s_nvr[i * 3 + 2] * z + s_nvt[i]);
}

void n3d_end(unsigned int otOrg, unsigned int otCount)
{
    static int log = -1, frame;
    if (log < 0) { const char* e = getenv("TENCHU_N3DSTATS"); log = e && *e == '1'; }
    if (log && ++frame % 60 == 0)
        fprintf(stderr, "N3D objects %d drawn %d litstop %d nearfar %d side %d back %d bad %d (ofs %.1f %.1f h %.0f)\n",
                s_nst[0], s_nst[1], s_nst[2], s_nst[3], s_nst[4], s_nst[5], s_nst[6], s_nofx, s_nofy, s_nh);
    static float zper = -1.0f;
    if (zper < 0.0f) { const char* e = getenv("TENCHU_N3DZPEROT"); zper = e ? (float)atof(e) : 16.0f; }
    /* the semi-transparent polygons after the opaque ones, back to front */
    if (s_sidxN > 0) {
        qsort(s_sidx, (size_t)s_sidxN, sizeof(N3DSemi), n3d_semi_cmp);
        for (int k = 0; k < s_sidxN; k++) {
            const u32* src = s_spk + s_sidx[k].pk;
            const int words = 1 + (int)(src[0] >> 24);
            const int nv = ((src[1] >> 24) & 8) ? 4 : 3;
            s_npk = n3d_grow(s_npk, &s_npkCap, s_npkN + words, sizeof(u32));
            s_nvx = n3d_grow(s_nvx, &s_nvxCap, s_nvxN + nv, sizeof(PsyX_N3DVert));
            memcpy(s_npk + s_npkN, src, sizeof(u32) * words);
            memcpy(s_nvx + s_nvxN, s_svx + s_sidx[k].vx, sizeof(PsyX_N3DVert) * nv);
            s_npkN += words;
            s_nvxN += nv;
        }
    }
    PsyX_N3D_Submit(otOrg, otCount, zper, s_npk, s_npkN, s_nvx, s_nvxN);
}
