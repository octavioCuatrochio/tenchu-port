/* MAIN.EXE: graphics start-up and small libgs/libgte helpers */
#include "common.h"
#include "gen/main_globals.h"
#include "port/drawdist.h"

/* PS1 0x80017878: rebuild the coordinate matrix from its rotation */
void Coord_ApplyRotation(GameCoord* c)
{
    RotMatrixYXZ(&c->rot, &c->coord.coord);
    c->coord.flg = 0;
}

/* PS1 0x8005B390: GTE depth-cue (fog) coefficients */
void SetDepthCue(int dqa, int dqb)
{
    SetDQA(dqa);
    SetDQB(dqb);
}

/* PS1 0x8005DFD8: load the debug font, remembering where for the message box */
void Adt_FntLoad(int vramX, int vramY)
{
    FntLoad(vramX, vramY);
    g_adtFont[6] = vramX;
    g_adtFont[7] = vramY;
}

/* PS1 0x8005DF50 */
void Adt_FntOpen(int x, int y, int w, int h, int isbg, int n)
{
    FntOpen(x, y, w, h, isbg, n);
    g_adtFont[0] = x; g_adtFont[1] = y; g_adtFont[2] = w;
    g_adtFont[3] = h; g_adtFont[4] = isbg; g_adtFont[5] = n;
}

/* PS1 0x800164C4 */
void InitGraphics(void)
{
    ResetGraph(3);
    GsInitGraph(320, 240, GsOFSGPU | GsNONINTER, 1, 0);
    GsSetWSMatrixMirror((MATRIX*)P(0x800C4128u));   /* MAIN's GsWSMATRIX (its stage culling reads it) */
    GsDefDispBuff(0, 0, 0, 240);
    GsInit3D();
    GsInitCoordinate2(NULL, &g_worldCoord.coord);
    Coord_ApplyRotation(&g_worldCoord);

    /* depth cueing (fog) */
    g_fogFlag = 0;
    SetDepthCue(-32500, 0x2F282E0);
    g_fogDist0 = 1250;
    g_fogDist1 = 150;
    g_fogParam.dqa = -32500;
    g_fogParam.dqb = 0x2F282E0;
    g_fogParam.rfc = g_fogParam.gfc = g_fogParam.bfc = 0;
    GsSetFogParam(&g_fogParam);
    dd_gte_apply();                               /* port: fog curve stretched with the draw distance */

    GsSetLightMode(0);
    GsSetAmbient(0x800, 0x800, 0x800);
    GsSetProjection(300);

    /* camera: 1000 units behind the world origin, looking at it */
    g_view.vpx = 0; g_view.vpy = 0; g_view.vpz = -1000;
    g_view.vrx = 0; g_view.vry = 0; g_view.vrz = 0;
    g_view.rz = 0;
    g_view.super = A(&g_worldCoord.coord);
    GsSetRefView2(&g_view);
    GsSetNearClip(0);

    /* debug font at VRAM (960,256), text window at the top-left of the screen (centre-relative) */
    Adt_FntLoad(960, 256);
    Adt_FntOpen(-160, -104, 320, 208, 0, 1024);

    /* two ordering tables of 2^11 entries, one per display buffer (port: 2^12 outside PS1 RAM when the
       draw distance is raised, src/port/drawdist.c) */
    g_ot[1].length = dd_ot_length();
    g_ot[0].length = dd_ot_length();
    g_ot[0].org = dd_on() ? dd_ot_org(0) : A(g_otTags[0]);
    g_ot[1].org = dd_on() ? dd_ot_org(1) : A(g_otTags[1]);

    S32(g_psx_shared[0x46C]) += VSync(-1);   /* shared-block seed, kept across programs */
    srand(S32(g_psx_shared[0x46C]));
}

/* PS1 0x80018530: when the screen fade is active (0x80095380 >= 0), draw the black full-screen primitive at
 * 0x800B9D18 over the displayed area. Ghidra shows the DRAWENV copy as a word loop that depends on the PS1
 * layout of DRAWENV; written here as a struct copy. */
void func_80018530(void)
{
    DISPENV disp;
    DRAWENV saved, env;

    VSyncCallback(NULL);
    if (S32(D_80095380) < 0) return;
    /* RGB of the four vertices of the primitive: black */
    for (int i = 0; i < 4; i++) {
        U8(*(u8 (*)[1])(0x800B9D1Cu + i * 12)) = 0;
        U8(*(u8 (*)[1])(0x800B9D1Du + i * 12)) = 0;
        U8(*(u8 (*)[1])(0x800B9D1Eu + i * 12)) = 0;
    }
    GetDrawEnv(&saved);
    GetDispEnv(&disp);
    env = saved;
    env.clip.x = disp.disp.x; env.clip.y = disp.disp.y;
    env.clip.w = disp.disp.w; env.clip.h = disp.disp.h;
    env.ofs[0] = disp.disp.x; env.ofs[1] = disp.disp.y;
    PutDrawEnv(&env);
    DrawPrim(P(0x800B9D18u));
    PutDrawEnv(&saved);
}

/* PS1 0x800380C0: draws a full-screen semi-transparent box count times, one per frame (fades).
 * abr: semi-transparency rate. The PS1 code builds a POLY_F4 and a DR_TPAGE on its stack. */
void func_800380C0(short count, u32 abr, u8 r, u8 g, u8 b)
{
    DRAWENV old, env;
    DISPENV disp;
    POLY_F4 poly;
    DR_TPAGE tpage;

    GetDrawEnv(&old);
    GetDispEnv(&disp);
    env = old;
    env.clip = disp.disp;
    env.ofs[0] = disp.disp.x;
    env.ofs[1] = disp.disp.y;
    PutDrawEnv(&env);

    setPolyF4(&poly);
    setSemiTrans(&poly, 1);
    setRGB0(&poly, r, g, b);
    setXY4(&poly, 0, 0, disp.disp.w, 0, 0, disp.disp.h, disp.disp.w, disp.disp.h);
    setlen(&tpage, 1);
    tpage.code[0] = ((abr & 3) << 5) | 0xE1000200u;     /* draw mode: dither, semi-transparency rate */

    for (; count != 0; count--) {
        DrawPrim(&poly);
        DrawPrim(&tpage);
        DrawSync(0);
        VSync(0);
    }
    PutDrawEnv(&old);
}

/* PS1 0x8003AC1C: is a sphere of radius r at world (x, y, z) in view? Used by the stage renderer
 * (func_8003B3E4) for every map block and model. The scratch pad holds the eye position at 0x38..0x40 and the
 * view vector is computed into 0x00..0x08. Kept if within 30000 on each axis, its view z + r >= 0x97 and
 * z - r <= 17000, and its projection (distance 300) is within the 320x240 screen widened by r.
 * The divisions are signed (MIPS div): Ghidra typed the scratch-pad x as u32, which made the x test an
 * unsigned division that culled every block left of the view axis.
 * Port (draw distance, src/port/drawdist.c): 30000 and 17000 are multiplied; the offsets then no longer fit
 * the SVECTOR the PS1 rotates through the GTE, so they are rotated in 64-bit by the same matrix (the
 * GsWSMATRIX func_8003B3E4 loads with SetRotMatrix). Widescreen: the screen half-width 0xA0 gets dd_wide(). */
u32 func_8003AC1C(int x, int y, int z, int r)
{
    if (dd_on()) {
        const int axis = dd_scale(30000), far = dd_scale(17000);
        int64_t d[3] = { (int64_t)x - *(int*)SPAD(0x1F800038u), (int64_t)y - *(int*)SPAD(0x1F80003Cu),
                         (int64_t)z - *(int*)SPAD(0x1F800040u) };
        for (int i = 0; i < 3; i++) if (d[i] > axis || d[i] < -axis) return 0;
        const MATRIX* m = (const MATRIX*)P(0x800C4128u);
        int v[3];
        for (int i = 0; i < 3; i++)
            v[i] = (int)((m->m[i][0] * d[0] + m->m[i][1] * d[1] + m->m[i][2] * d[2]) >> 12);
        *(int*)SPAD(0x1F800000u) = v[0];
        *(int*)SPAD(0x1F800004u) = v[1];
        *(int*)SPAD(0x1F800008u) = v[2];
        int zr = v[2] + r;
        if (zr < 0x97) return 0;
        if (v[2] - r > far) return 0;
        int rs = (int)(((int64_t)r * 300) / zr);
        if (rs + 0xa0 + dd_wide() < llabs(((int64_t)v[0] * 300) / zr)) return 0;
        if (rs + 0x78 < llabs(((int64_t)v[1] * 300) / zr)) return 0;
        return 1;
    }
    int dx = x - *(int*)SPAD(0x1F800038u), dy, dz;
    if (abs(dx) > 30000) return 0;
    dy = y - *(int*)SPAD(0x1F80003Cu);
    if (abs(dy) >= 0x7531) return 0;
    dz = z - *(int*)SPAD(0x1F800040u);
    if (abs(dz) >= 0x7531) return 0;
    *(u16*)SPAD(0x1F800010u) = (u16)dx;
    *(u16*)SPAD(0x1F800012u) = (u16)dy;
    *(u16*)SPAD(0x1F800014u) = (u16)dz;
    ApplyRotMatrix((SVECTOR*)P(SPAD(0x1F800010u)), (VECTOR*)P(SPAD(0x1F800000u)));
    int vz = *(int*)SPAD(0x1F800008u);
    int zr = vz + r;
    if (zr < 0x97) return 0;
    if (vz - r > 17000) return 0;
    int rs = (r * 300) / zr;
    int sx = abs((*(int*)SPAD(0x1F800000u) * 300) / zr);
    if (rs + 0xa0 + dd_wide() < sx) return 0;   /* port: + widescreen extension (0 = PS1) */
    int sy = abs((*(int*)SPAD(0x1F800004u) * 300) / zr);
    if (rs + 0x78 < sy) return 0;
    return 1;
}

/* PS1 0x800389AC: start an effect particle (handler func_800339D0) in the next free slot of the 200-slot table
 * at 0x800881C4 (0x4C bytes each; searched from the last slot used, 0x800BC560 when all are busy).
 * pos: 4 words (copied to +4), vel: 8 bytes at any alignment (to +0x14), colour 0xRRGGBB to +0x1C..+0x1E,
 * life to +0x1F. Callers pass the addresses of stack buffers (the drafts passed their values). */
void func_800389AC(u32 *pos, u32 vel, u8 life, u32 rgb)
{
    s32 i = *(s32*)0x800956ECu, n;
    u32 *slot = NULL;
    for (n = 0; n < 200; n++) {
        if (++i > 199) i = 0;
        u32 *s = (u32*)0x800881C4u + i * 0x13;
        if (*s == 0) { slot = s; break; }
    }
    if (slot) {
        *(s32*)0x800956ECu = i + 1 > 199 ? 0 : i + 1;
    } else {
        slot = (u32*)0x800BC560u;
    }
    slot[1] = pos[0]; slot[2] = pos[1]; slot[3] = pos[2]; slot[4] = pos[3];
    memcpy((u8*)slot + 0x14, P(vel), 8);
    ((u8*)slot)[0x1C] = (u8)(rgb >> 16);
    ((u8*)slot)[0x1D] = (u8)(rgb >> 8);
    ((u8*)slot)[0x1E] = (u8)rgb;
    ((u8*)slot)[0x1F] = life;
    ((u8*)slot)[0x20] = 0;
    slot[0] = ADDR_func_800339D0;
}
