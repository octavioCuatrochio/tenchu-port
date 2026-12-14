/* libgs for the PC port: Sony's high-level graphics library, written on top of PsyCross.
 * Behaviour follows the PsyQ 4.x documentation; drawing goes through PsyCross's libgpu/libgte. */
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "libgs.h"
#include "port/drawdist.h"

#define P(x) ((void*)(uintptr_t)(unsigned int)(x))
#define A(p) ((unsigned int)(uintptr_t)(p))

void port_unimplemented(const char* name, unsigned psx_addr);

/* m2 = m0 * m1 including translation: rotation in 4.12 fixed point, translation t0 + m0*t1 (64-bit, no overflow) */
static MATRIX* comp_lv(const MATRIX* m0, const MATRIX* m1, MATRIX* m2)
{
    MATRIX r;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            r.m[i][j] = (short)(((int)m0->m[i][0] * m1->m[0][j] + (int)m0->m[i][1] * m1->m[1][j] + (int)m0->m[i][2] * m1->m[2][j]) >> 12);
        r.t[i] = m0->t[i] + (int)(((long long)m0->m[i][0] * m1->t[0] + (long long)m0->m[i][1] * m1->t[1] + (long long)m0->m[i][2] * m1->t[2]) >> 12);
    }
    *m2 = r;
    return m2;
}
#define CompMatrixLV comp_lv

/* unit vector, 4096 = 1.0 */
static void normal12(const VECTOR* v, VECTOR* n)
{
    long long x = v->vx, y = v->vy, z = v->vz;
    long long len = 0, sq = x * x + y * y + z * z, b = 1LL << 62;
    while (b > sq) b >>= 2;
    while (b) { if (sq >= len + b) { sq -= len + b; len = (len >> 1) + b; } else len >>= 1; b >>= 2; }
    if (len == 0) { n->vx = n->vy = 0; n->vz = 4096; return; }
    n->vx = (int)(x * 4096 / len); n->vy = (int)(y * 4096 / len); n->vz = (int)(z * 4096 / len);
}
#define GS_TODO(name) port_unimplemented("libgs " name, 0)

MATRIX GsIDMATRIX = { { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } }, { 0, 0, 0 } };
MATRIX GsWSMATRIX, GsLIGHTWSMATRIX;

/* The program's own copy of GsWSMATRIX in PS1 RAM (libgs keeps it as a global of the EXE; MAIN reads it
 * directly, e.g. its stage culling loads it with SetRotMatrix(0x800C4128)). Set with GsSetWSMatrixMirror
 * after GsInitGraph, kept equal to GsWSMATRIX from then on. */
static MATRIX* ws_mirror;
static void ws_sync(void) { if (ws_mirror) *ws_mirror = GsWSMATRIX; }
void GsSetWSMatrixMirror(MATRIX* m) { ws_mirror = m; ws_sync(); }
GsCOORDINATE2 GsWORLD;
DRAWENV GsDRAWENV;
DISPENV GsDISPENV;
int GsLIGHT_MODE;

static struct {
    unsigned short xres, yres, intmode, dith, rgb24;
    int centre;                          /* draw offset at the screen centre (after GsInit3D) */
    unsigned short ofsx[2], ofsy[2];     /* top-left of the two buffers in VRAM */
    int idx;                             /* buffer being drawn */
    DRAWENV draw[2];
    DISPENV disp[2];
    int projection, nearclip;
    GsFOGPARAM fog;
    MATRIX light;                        /* flat-light directions, one row per light */
    MATRIX lightColor;
} gs;

/* A new program starts with libgs as its start-up code leaves it (each PS1 EXE has its own copy, in its
 * cleared BSS): called by the program loader. */
void GsResetLibrary(void)
{
    extern void libgs_tmd_reset(void);
    memset(&gs, 0, sizeof gs);
    ws_mirror = NULL;
    memset(&GsWSMATRIX, 0, sizeof GsWSMATRIX);
    memset(&GsLIGHTWSMATRIX, 0, sizeof GsLIGHTWSMATRIX);
    memset(&GsWORLD, 0, sizeof GsWORLD);
    memset(&GsDRAWENV, 0, sizeof GsDRAWENV);
    memset(&GsDISPENV, 0, sizeof GsDISPENV);
    GsLIGHT_MODE = 0;
    libgs_tmd_reset();
    dd_gte_reset();                      /* MAIN's draw-distance fog stretch is MAIN's only */
}

/* ------------------------------------------------------------------ display / ordering tables */

void GsInitGraph(unsigned short x_res, unsigned short y_res, unsigned short intmode,
                 unsigned short dith, unsigned short varmmode)
{
    gs.xres = x_res; gs.yres = y_res; gs.intmode = intmode; gs.dith = dith;
    gs.rgb24 = varmmode == 1;            /* vrammode 1: 24-bit display (movies) */
    gs.idx = 0;
    gs.centre = 0;                       /* as libgs: GsInitGraph zeroes the offset, GsInit3D centres it */
    GsDefDispBuff(0, 0, 0, y_res);
    GsSetA4div(0, 0, 0, 0);              /* default GsSortObject4 table (a program installs its own after) */
    ws_mirror = NULL;                    /* the program says where its GsWSMATRIX is after this */
}

int gs_screen_w(void) { return gs.xres; }
int gs_screen_h(void) { return gs.yres; }

/* same as GsInitGraph, without resetting the GPU (libgs 4.x) */
void GsInitGraph2(unsigned short x_res, unsigned short y_res, unsigned short intmode,
                  unsigned short dith, unsigned short vrammode)
{
    GsInitGraph(x_res, y_res, intmode, dith, vrammode);
}

static void gs_set_offsets(void)
{
    for (int i = 0; i < 2; i++) {
        gs.draw[i].ofs[0] = gs.ofsx[i] + (gs.centre ? gs.xres / 2 : 0);
        gs.draw[i].ofs[1] = gs.ofsy[i] + (gs.centre ? gs.yres / 2 : 0);
    }
    GsDRAWENV = gs.draw[gs.idx];
}

/* Two buffers at (x0,y0) and (x1,y1). Drawing offset is the screen centre, so 2D coordinates
 * given to libgs are centre-relative (the game opens its font at -160,-104). */
void GsDefDispBuff(unsigned short x0, unsigned short y0, unsigned short x1, unsigned short y1)
{
    gs.ofsx[0] = x0; gs.ofsy[0] = y0; gs.ofsx[1] = x1; gs.ofsy[1] = y1;
    for (int i = 0; i < 2; i++) {
        SetDefDrawEnv(&gs.draw[i], gs.ofsx[i], gs.ofsy[i], gs.xres, gs.yres);
        SetDefDispEnv(&gs.disp[i], gs.ofsx[i], gs.ofsy[i], gs.xres, gs.yres);
        gs.draw[i].dtd = gs.dith ? 1 : 0;
        gs.draw[i].isbg = 0;
        gs.disp[i].isinter = (gs.intmode & GsINTER) ? 1 : 0;
        gs.disp[i].isrgb24 = gs.rgb24;
    }
    gs_set_offsets();
    GsDRAWENV = gs.draw[gs.idx];
    GsDISPENV = gs.disp[gs.idx];
}

/* Show the buffer just drawn, start drawing into the other one */
void GsSwapDispBuff(void)
{
    PutDispEnv(&gs.disp[gs.idx]);
    gs.idx ^= 1;
    GsDRAWENV = gs.draw[gs.idx];
    GsDISPENV = gs.disp[gs.idx];
    PutDrawEnv(&gs.draw[gs.idx]);
    SetDispMask(1);
}

int GsGetActiveBuff(void) { return gs.idx; }

/* org has 1<<length tags; drawing starts at the last one, so a higher index is drawn first (further back) */
void GsClearOt(unsigned short offset, unsigned short point, GsOT* ot)
{
    int n = 1 << ot->length;
    ot->offset = offset;
    ot->point = point;
    GsOT_TAG* org = P(ot->org);
    ClearOTagR((u_long*)org, n);
    ot->tag = A(org + n - 1);
}

void GsSortClear(unsigned char r, unsigned char g, unsigned char b, GsOT* ot)
{
    /* clear by background colour of the draw environment, applied when the OT is drawn */
    (void)ot;
    if (getenv("TENCHU_CLRLOG")) { static int n; if (n++ % 200 == 0) fprintf(stderr, "CLEAR %d %d %d\n", r, g, b); }
    gs.draw[gs.idx].isbg = 1;
    setRGB0(&gs.draw[gs.idx], r, g, b);
    PutDrawEnv(&gs.draw[gs.idx]);
    gs.draw[gs.idx].isbg = 0;
}

void GsDrawOt(GsOT* ot)
{
    if (getenv("TENCHU_PKLOG")) { extern int g_tenchuFrame; fprintf(stderr, "PKEND f%d out %08X\n", g_tenchuFrame, *(unsigned int*)0x800C4180u); }
    DrawOTag((u_long*)P(ot->tag));
}

/* GsOUT_PACKET_P: kept at its PS1 address, the game's own renderers use it directly */
#define GS_OUT_PACKET_P (*(unsigned int*)0x800C4180u)
void GsSetWorkBase(PACKET* base) { GS_OUT_PACKET_P = A(base); }
PACKET* GsGetWorkBase(void) { return (PACKET*)P(GS_OUT_PACKET_P); }

/* packet memory: the area set with GsSetWorkBase, advanced by every sort call (as in PsyQ) */
static void* gs_packet(int bytes)
{
    void* p = GsGetWorkBase();
    GS_OUT_PACKET_P += bytes;
    return p;
}

/* OT entry for priority pri (0 = front, drawn last) */
static GsOT_TAG* ot_entry(GsOT* ot, unsigned int pri)
{
    /* as _make_packet: the entry is pri - offset (libgs prints an error when that is negative) */
    int i = (int)pri - (int)ot->offset;
    int n = 1 << ot->length;
    if (i < 0) i = 0;
    if (i >= n) i = n - 1;
    return (GsOT_TAG*)P(ot->org) + i;
}

/* ------------------------------------------------------------------ 3D: coordinates, camera, lights */

void GsInit3D(void)
{
    InitGeom();
    SetGeomOffset(0, 0);                 /* offset is in the draw environment (centre) */
    gs.centre = 1;
    gs_set_offsets();
    PutDrawEnv(&gs.draw[gs.idx]);
    /* the projection distance survives a re-initialisation (MENU sets 300 once at start-up and calls GsInit3D
       again after every movie); 1000 only before any GsSetProjection */
    GsSetProjection(gs.projection ? gs.projection : 1000);
    GsWSMATRIX = GsIDMATRIX;
    ws_sync();
    GsLIGHTWSMATRIX = GsIDMATRIX;
    GsInitCoordinate2(NULL, &GsWORLD);
    gs.nearclip = 0;
    GsLIGHT_MODE = 0;
}

void GsInitCoordinate2(GsCOORDINATE2* super, GsCOORDINATE2* base)
{
    base->flg = 0;
    base->coord = GsIDMATRIX;
    base->workm = GsIDMATRIX;
    base->param = 0;
    base->super = A(super);
    base->sub = 0;
}

/* local -> world: parent chain composed from the root */
void GsGetLw(GsCOORDINATE2* c, MATRIX* m)
{
    if (c == NULL) { *m = GsIDMATRIX; return; }
    if (c->super == 0) {
        *m = c->coord;
    } else {
        MATRIX parent;
        if (c->super - 0x80000000u >= 0x200000u) {
            fprintf(stderr, "GsGetLw: coordinate %08X has a bad parent %08X (flg %d, t %d %d %d)\n",
                    A(c), (unsigned)c->super, (int)c->flg, (int)c->coord.t[0], (int)c->coord.t[1], (int)c->coord.t[2]);
            if (getenv("TENCHU_ABORT_LW")) *(volatile int*)0 = 0;
            *m = c->coord; return;
        }
        { GsCOORDINATE2* up = P(c->super);
          if (up->super && up->super - 0x80000000u >= 0x200000u)
              fprintf(stderr, "GsGetLw: %08X -> parent %08X is not a coordinate system\n", A(c), (unsigned)c->super); }
        GsGetLw(P(c->super), &parent);
        CompMatrixLV(&parent, &c->coord, m);
    }
    c->workm = *m;
    c->flg = 1;
}

/* local -> screen */
void GsGetLs(GsCOORDINATE2* c, MATRIX* m)
{
    MATRIX lw;
    GsGetLw(c, &lw);
    CompMatrixLV(&GsWSMATRIX, &lw, m);
    gs_pgxp_ls(c, &lw, m);     /* PGXP: float version for the renderer (libgs_pgxp.c) */
}

void GsGetLws(GsCOORDINATE2* c, MATRIX* lw, MATRIX* ls)
{
    GsGetLw(c, lw);
    CompMatrixLV(&GsWSMATRIX, lw, ls);
    gs_pgxp_ls(c, lw, ls);     /* PGXP: float version for the renderer (libgs_pgxp.c) */
}

void GsSetLsMatrix(MATRIX* m)
{
    SetRotMatrix(m);
    SetTransMatrix(m);
}

/* light directions are fixed in the world: rotate them by the object's local->world matrix */
void GsSetLightMatrix(MATRIX* lw)
{
    MATRIX m;
    MulMatrix0(&gs.light, lw, &m);
    SetLightMatrix(&m);
}

static void rot_x(int a, MATRIX* m)
{
    int c = rcos(a), s = rsin(a);
    MATRIX r = { { { 4096, 0, 0 }, { 0, (short)c, (short)-s }, { 0, (short)s, (short)c } }, { 0, 0, 0 } };
    *m = r;
}
static void rot_y(int a, MATRIX* m)
{
    int c = rcos(a), s = rsin(a);
    MATRIX r = { { { (short)c, 0, (short)s }, { 0, 4096, 0 }, { (short)-s, 0, (short)c } }, { 0, 0, 0 } };
    *m = r;
}
static void rot_z(int a, MATRIX* m)
{
    int c = rcos(a), s = rsin(a);
    MATRIX r = { { { (short)c, (short)-s, 0 }, { (short)s, (short)c, 0 }, { 0, 0, 4096 } }, { 0, 0, 0 } };
    *m = r;
}

/* inverse of a rigid transform: transpose the rotation, rotate and negate the translation */
static void invert_rigid(const MATRIX* m, MATRIX* out)
{
    VECTOR t = { m->t[0], m->t[1], m->t[2] }, r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) out->m[i][j] = m->m[j][i];
    out->t[0] = out->t[1] = out->t[2] = 0;
    ApplyMatrixLV(out, &t, &r);
    out->t[0] = -r.vx; out->t[1] = -r.vy; out->t[2] = -r.vz;
}

/* Camera from a viewpoint, a reference point and a roll (4096 = 360 degrees), in pv->super's space. */
int GsSetRefView2(GsRVIEW2* pv)
{
    int dx = pv->vrx - pv->vpx, dy = pv->vry - pv->vpy, dz = pv->vrz - pv->vpz;
    int h = SquareRoot0(dx * dx + dz * dz);
    MATRIX ry, rx, rz, tmp, view;
    VECTOR vp = { pv->vpx, pv->vpy, pv->vpz }, t;

    rot_y(-ratan2(dx, dz), &ry);       /* turn the view direction into the y-z plane */
    rot_x(ratan2(dy, h), &rx);         /* then onto +z */
    rot_z(pv->rz, &rz);                /* roll around the view axis */
    MulMatrix0(&rx, &ry, &tmp);
    MulMatrix0(&rz, &tmp, &view);
    view.t[0] = view.t[1] = view.t[2] = 0;
    ApplyMatrixLV(&view, &vp, &t);
    view.t[0] = -t.vx; view.t[1] = -t.vy; view.t[2] = -t.vz;

    GsCOORDINATE2* super = P(pv->super);
    if (super != NULL && super != &GsWORLD) {
        MATRIX lw, inv;
        GsGetLw(super, &lw);
        invert_rigid(&lw, &inv);
        CompMatrixLV(&view, &inv, &GsWSMATRIX);
    } else {
        GsWSMATRIX = view;
    }
    GsLIGHTWSMATRIX = GsWSMATRIX;
    ws_sync();
    if (getenv("TENCHU_VIEWLOG")) { static int n; if (n++ % 100 == 0) fprintf(stderr, "VIEW vp %d %d %d vr %d %d %d rz %d super %08X -> m %d %d %d / %d %d %d / %d %d %d t %d %d %d proj %d\n", pv->vpx, pv->vpy, pv->vpz, pv->vrx, pv->vry, pv->vrz, pv->rz, (unsigned)pv->super, GsWSMATRIX.m[0][0], GsWSMATRIX.m[0][1], GsWSMATRIX.m[0][2], GsWSMATRIX.m[1][0], GsWSMATRIX.m[1][1], GsWSMATRIX.m[1][2], GsWSMATRIX.m[2][0], GsWSMATRIX.m[2][1], GsWSMATRIX.m[2][2], GsWSMATRIX.t[0], GsWSMATRIX.t[1], GsWSMATRIX.t[2], gs.projection); }
    gs_pgxp_view(pv);          /* PGXP: the same camera in double (libgs_pgxp.c) */
    return 0;
}

void GsSetProjection(int h) { gs.projection = h; SetGeomScreen(h); }
void GsSetNearClip(int near) { gs.nearclip = near; }

void GsSetFogParam(GsFOGPARAM* f)
{
    gs.fog = *f;
    SetDQA(f->dqa);
    SetDQB(f->dqb);
    SetFarColor(f->rfc, f->gfc, f->bfc);
}

void GsSetLightMode(int mode) { GsLIGHT_MODE = mode; }

/* 4096 = full brightness */
void GsSetAmbient(int r, int g, int b) { SetBackColor(r >> 4, g >> 4, b >> 4); }

int GsSetFlatLight(int id, GsF_LIGHT* lt)
{
    if (id < 0 || id > 2) return -1;
    VECTOR v = { lt->vx, lt->vy, lt->vz }, n;
    normal12(&v, &n);
    gs.light.m[id][0] = (short)-n.vx; gs.light.m[id][1] = (short)-n.vy; gs.light.m[id][2] = (short)-n.vz;
    gs.lightColor.m[0][id] = (short)(lt->r << 4);
    gs.lightColor.m[1][id] = (short)(lt->g << 4);
    gs.lightColor.m[2][id] = (short)(lt->b << 4);
    SetColorMatrix(&gs.lightColor);
    return 0;
}

/* ------------------------------------------------------------------ images */

/* im points just after the TIM id word */
void GsGetTimInfo(u_int* im, GsIMAGE* tim)
{
    tim->pmode = im[0];
    im++;
    if (tim->pmode & 8) {                /* CLUT block */
        tim->cx = (short)(im[1] & 0xFFFF); tim->cy = (short)(im[1] >> 16);
        tim->cw = (unsigned short)(im[2] & 0xFFFF); tim->ch = (unsigned short)(im[2] >> 16);
        tim->clut = A(im + 3);
        im += im[0] / 4;
    } else {
        tim->clut = 0;
    }
    tim->px = (short)(im[1] & 0xFFFF); tim->py = (short)(im[1] >> 16);
    tim->pw = (unsigned short)(im[2] & 0xFFFF); tim->ph = (unsigned short)(im[2] >> 16);
    tim->pixel = A(im + 3);
}

/* ------------------------------------------------------------------ not reached yet */

/* TMD: id 0x41, flags, object count, then 7 words per object: vert_top, n_vert, normal_top, n_normal,
 * primitive_top, n_primitive, scale. p points at flags. Unless flags bit 0 (FIXP) is set, the three *_top
 * fields are offsets from the object table: make them addresses (PS1 addresses, as on the console). */
void GsMapModelingData(u_int* p)
{
    if (p[0] & 1) return;
    u_int n = p[1];
    u_int* obj = p + 2;
    u_int base = A(obj);
    for (u_int i = 0; i < n; i++) {
        obj[i * 7 + 0] += base;
        obj[i * 7 + 2] += base;
        obj[i * 7 + 4] += base;
    }
    p[0] |= 1;
}

/* Link the handler obj to object number n of the TMD object table at tmd_base. */
void GsLinkObject4(void* tmd_base, GsDOBJ2* obj, int n)
{
    obj->tmd = A(tmd_base) + (unsigned int)n * 0x1C;
    obj->attribute = 0;
}
/* attribute bits shared by the 2D primitives: 31 = not displayed, 30 = semi-transparent,
 * 28-29 = semi-transparency rate, 24-25 = texture colour mode (sprites) */
#define ATTR_HIDE(a)   (((a) >> 31) & 1)
#define ATTR_SEMI(a)   (((a) >> 30) & 1)
#define ATTR_ABR(a)    (((a) >> 28) & 3)

extern int g_tenchuFrame;
void GsSortSprite(GsSPRITE* sp, GsOT* ot, unsigned short pri)
{
    if (getenv("TENCHU_SPRLOG") && g_tenchuFrame > atoi(getenv("TENCHU_SPRLOG"))) { static int n; if (n++ < 60) fprintf(stderr, "SPR %08X xy %d %d wh %d %d uv %d %d m %d %d s %d %d rot %d tp %04X\n", (unsigned)sp->attribute, sp->x, sp->y, sp->w, sp->h, sp->u, sp->v, sp->mx, sp->my, sp->scalex, sp->scaley, (int)sp->rotate, sp->tpage); }
    if (ATTR_HIDE(sp->attribute)) return;
    POLY_FT4* p = gs_packet(sizeof(POLY_FT4));
    DR_TPAGE* tp = gs_packet(sizeof(DR_TPAGE));
    GsOT_TAG* tag = ot_entry(ot, pri);
    int tpage = sp->tpage;
    if (ATTR_SEMI(sp->attribute)) tpage = (tpage & ~0x60) | (ATTR_ABR(sp->attribute) << 5);

    setPolyFT4(p);
    setRGB0(p, sp->r, sp->g, sp->b);
    if (sp->r == 128 && sp->g == 128 && sp->b == 128) setShadeTex(p, 1);
    if (ATTR_SEMI(sp->attribute)) setSemiTrans(p, 1);
    p->tpage = (unsigned short)tpage;
    p->clut = getClut(sp->cx, sp->cy);
    /* the GPU leaves out a polygon's right and bottom edge: u..u+w covers exactly w texels */
    {
        int u1 = sp->u + sp->w, v1 = sp->v + sp->h;
        if (u1 > 255) u1 = 255;
        if (v1 > 255) v1 = 255;
        setUV4(p, sp->u, sp->v, u1, sp->v, sp->u, v1, u1, v1);
    }

    /* corners around the rotation centre (mx, my), scaled (4096 = 1) and rotated (4096 = 1 degree) */
    int sx = sp->scalex ? sp->scalex : 4096, sy = sp->scaley ? sp->scaley : 4096;
    int ang = (int)((long long)sp->rotate * 4096 / (360 * 4096));      /* to 4096 = 360 degrees */
    int c = rcos(ang), sn = rsin(ang);
    int cxs[4] = { -sp->mx, sp->w - sp->mx, -sp->mx, sp->w - sp->mx };
    int cys[4] = { -sp->my, -sp->my, sp->h - sp->my, sp->h - sp->my };
    short* xy[4][2] = { { &p->x0, &p->y0 }, { &p->x1, &p->y1 }, { &p->x2, &p->y2 }, { &p->x3, &p->y3 } };
    for (int i = 0; i < 4; i++) {
        int x = cxs[i] * sx / 4096, y = cys[i] * sy / 4096;
        /* (x, y) is where the rotation centre (mx, my) appears */
        *xy[i][0] = (short)(sp->x + ((x * c - y * sn) >> 12));
        *xy[i][1] = (short)(sp->y + ((x * sn + y * c) >> 12));
    }
    addPrim(tag, p);
    (void)tp;
}

void GsSortBoxFill(GsBOXF* bp, GsOT* ot, unsigned short pri)
{
    if (ATTR_HIDE(bp->attribute)) return;
    TILE* t = gs_packet(sizeof(TILE));
    setTile(t);
    setRGB0(t, bp->r, bp->g, bp->b);
    setXY0(t, bp->x, bp->y);
    setWH(t, bp->w, bp->h);
    if (ATTR_SEMI(bp->attribute)) {
        DR_MODE* m = gs_packet(sizeof(DR_MODE));
        setSemiTrans(t, 1);
        addPrim(ot_entry(ot, pri), t);
        SetDrawMode(m, 0, 0, getTPage(0, ATTR_ABR(bp->attribute), 0, 0), NULL);
        addPrim(ot_entry(ot, pri), m);       /* the mode packet is drawn first */
        return;
    }
    addPrim(ot_entry(ot, pri), t);
}

void GsSortLine(GsLINE* lp, GsOT* ot, unsigned short pri)
{
    if (ATTR_HIDE(lp->attribute)) return;
    LINE_F2* l = gs_packet(sizeof(LINE_F2));
    setLineF2(l);
    setRGB0(l, lp->r, lp->g, lp->b);
    setXY2(l, lp->x0, lp->y0, lp->x1, lp->y1);
    if (ATTR_SEMI(lp->attribute)) setSemiTrans(l, 1);
    addPrim(ot_entry(ot, pri), l);
}
/* Copies a ready GPU polygon (any of POLY_F3..POLY_GT4: the code byte says which words it has) into the
 * packet area and sorts it. The PS1 version also adds the libgs offset to each XY; here the offset is in
 * the drawing environment, as for the other 2D sorts. */
void GsSortPoly(void* pp, GsOT* ot, unsigned short pri)
{
    /* PS1 packet words are 32-bit (u_long is 64-bit here) */
    const unsigned int* src = pp;
    int code = ((const unsigned char*)pp)[7];
    int textured = (code & 0x04) != 0, quad = (code & 0x08) != 0, gouraud = (code & 0x10) != 0;
    int nv = quad ? 4 : 3;
    int len = 1 + nv * (1 + textured) + (gouraud ? nv - 1 : 0);     /* words after the tag */
    unsigned int* dst = gs_packet(4 * (len + 1));
    for (int i = 1; i <= len; i++) dst[i] = src[i];
    setlen(dst, len);
    addPrim(ot_entry(ot, pri), dst);
}
/* Fixed-size background of 16x16 cells. The PS1 version prepares SPRT_16 + DR_TPAGE packets in `work`;
 * here the packets are built each frame in the same buffer (PsyCross draws an OT synchronously, so one
 * buffer is enough). */
void GsInitFixBg16(GsBG* bg, u_int* work) { (void)bg; (void)work; }

void GsSortFixBg16(GsBG* bg, u_int* work, GsOT* ot, unsigned short pri)
{
    GsMAP* map = P(bg->map);
    GsCELL* cells = P(map->base);
    unsigned short* index = P(map->index);
    GsOT_TAG* tag = ot_entry(ot, pri);
    POLY_FT4* pk = (POLY_FT4*)work;
    int sx = bg->scrollx, sy = bg->scrolly;
    int cx0 = sx >> 4, cy0 = sy >> 4;
    int ncx = bg->w / 16 + 2, ncy = bg->h / 16 + 2;
    int mapw = map->ncellw * 16, maph = map->ncellh * 16;

    for (int cy = 0; cy < ncy; cy++) {
        for (int cx = 0; cx < ncx; cx++) {
            int mx = cx0 + cx, my = cy0 + cy;
            if (mapw == 0 || maph == 0) return;
            mx %= map->ncellw; if (mx < 0) mx += map->ncellw;   /* the map repeats */
            my %= map->ncellh; if (my < 0) my += map->ncellh;
            unsigned short ci = index[my * map->ncellw + mx];
            if (ci == 0xFFFF) continue;                          /* empty cell */
            GsCELL* c = &cells[ci];
            /* bg->x, bg->y are from the top-left of the display; drawing may be centre-relative (after GsInit3D) */
            int ox = bg->x - (gs.centre ? gs.xres / 2 : 0), oy = bg->y - (gs.centre ? gs.yres / 2 : 0);
            int x = ox + (cx0 + cx) * 16 - sx;
            int y = oy + (cy0 + cy) * 16 - sy;
            if (x + 16 <= ox || y + 16 <= oy || x >= ox + bg->w || y >= oy + bg->h) continue;
            setPolyFT4(pk);
            setRGB0(pk, bg->r, bg->g, bg->b);
            setXYWH(pk, x, y, 16, 16);
            {   /* 16 texels over 16 pixels (the GPU leaves out the right/bottom edge) */
                int u1 = c->u + 16 > 255 ? 255 : c->u + 16, v1 = c->v + 16 > 255 ? 255 : c->v + 16;
                setUV4(pk, c->u, c->v, u1, c->v, c->u, v1, u1, v1);
            }
            pk->tpage = c->tpage;
            pk->clut = c->cba;
            if ((bg->attribute >> 30) & 1) setSemiTrans(pk, 1);
            addPrim(tag, pk);
            pk++;
        }
    }
}
