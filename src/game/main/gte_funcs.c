/* MAIN.EXE: functions the translator could not draft (GTE code, code addresses Ghidra mistook for
 * symbols), ported by hand from the MIPS asm.
 *
 *   func_8001BD08  rotate a vector by a matrix built from two column pointers, add a scaled offset
 *   func_8002A40C  per-frame AI/movement update of an actor (sets the state bits it passes on)
 *   func_8002F0E0  small AI state helper
 *   func_8002F21C  (see below)
 *   func_8003104C  per-frame camera/projection set-up
 *   func_80055CF4.. the game's own polygon renderers (rtpt / nclip / avsz / dpcs into GPU packets)
 *
 * GTE work goes through PsyCross's software GTE (MTC2/CTC2/MFC2/CFC2 + doCOP2 with the original command
 * words), so flags, saturation and depth cue match the console. */
#include "common.h"
#include "gen/main_globals.h"
#include "port/drawdist.h"
#include <psx/inline_c.h>

void VectorNormalSS(SVECTOR* v0, SVECTOR* v1);   /* src/psyq/libgte_extra.c */

/* GTE command words (low 25 bits of the cop2 instruction) */
#define GTE_RTPS   0x0180001
#define GTE_RTPT   0x0280030
#define GTE_NCLIP  0x1400006
#define GTE_AVSZ3  0x158002D
#define GTE_AVSZ4  0x168002E
#define GTE_DPCS   0x0780010

/* a field of a game structure, Ghidra-style: i counts u16 from the start */
#define F16(o, i)  (((u16*)(o))[i])
#define FS16(o, i) (((s16*)(o))[i])
#define F32(o, i)  (*(s32*)((u16*)(o) + (i)))
#define FP(o, i)   P(F32(o, i))

/* ------------------------------------------------------------------ 0x8001BD08 */

/* out = M * v + (v.pad * add) >> 12, M = rows (a[0] b[0] m[4]) (a[1] b[1] m[5]) (a[2] b[2] m[6]) with a, b
 * the vectors m[0], m[1] point to; m (u16) 4,5,6 at byte 8, 0xA, 0xC; add = shorts at byte 0x10. */
void func_8001BD08(short *out, u32 *m, SVECTOR *v)
{
    u16 *a = (u16*)P(m[0]), *b = (u16*)P(m[1]);
    u8 *mb = (u8*)m;
    MTC2(((u32*)v)[0], 0);
    MTC2(((u32*)v)[1], 1);
    CTC2(((u32)b[0] << 16) | a[0], 0);
    CTC2(((u32)a[1] << 16) | *(u16*)(mb + 8), 1);
    CTC2(((u32)*(u16*)(mb + 0xA) << 16) | b[1], 2);
    CTC2(((u32)b[2] << 16) | a[2], 3);
    CTC2(*(u32*)(mb + 0xC), 4);
    s32 pad = v->pad;
    doCOP2(0x0486012);                 /* mvmva sf=1, RT * V0, no translation */
    u32 t3 = (u32)(pad * *(s16*)(mb + 0x10)) >> 12;
    u32 t4 = (u32)(pad * *(s16*)(mb + 0x12)) >> 12;
    u32 t5 = (u32)(pad * *(s16*)(mb + 0x14)) >> 12;
    out[0] = (short)(MFC2(25) + t3);
    out[1] = (short)(MFC2(26) + t4);
    out[2] = (short)(MFC2(27) + t5);
}

/* ------------------------------------------------------------------ AI globals (0x80095668-0x8009568C) */
#define G_AI_MODE   (*(s16*)0x80095668u)
#define G_AI_70     (*(s32*)0x80095670u)
#define G_AI_74     (*(s32*)0x80095674u)
#define G_AI_78     (*(s16*)0x80095678u)
#define G_AI_OBJ    (*(u32*)0x8009567Cu)     /* the actor being updated */
#define G_AI_80     (*(s32*)0x80095680u)
#define G_AI_84     (*(s16*)0x80095684u)
#define G_AI_86     (*(s16*)0x80095686u)
#define G_AI_88     (*(u32*)0x80095688u)
#define G_AI_FLAGS  (*(u16*)0x8009568Cu)
#define G_PLAYER    (*(u32*)0x8009590Cu)
#define G_9591A     (*(u16*)0x8009591Au)
#define G_B1C       (*(u16*)0x80095B1Cu)
#define G_B68       (*(s32*)0x80095B68u)
#define G_B6C       (*(s32*)0x80095B6Cu)
#define G_B70       (*(u16*)0x80095B70u)
#define G_B72       (*(u16*)0x80095B72u)
#define G_B74       (*(s32*)0x80095B74u)
#define G_9538C     (*(u32*)0x8009538Cu)
#define G_95358     (*(s32*)0x80095358u)
#define OBJ         ((u16*)P(G_AI_OBJ))
#define PLAYER      ((u16*)P(G_PLAYER))

/* ------------------------------------------------------------------ 0x8002A40C */
void func_8002A40C(u16 *obj)
{
    s32 saved74 = G_AI_74;
    u16 fl = obj[2];
    u16 fl2 = fl & 0xffec;
    u32 s2 = 0;               /* result bits passed to func_8001A7D4 */
    u16 res;
    u16 *pv;
    s32 *pos;
    int dx, dz, r, d;
    short loc[4];             /* sp+0x18: x, (y), z */

    G_AI_OBJ = A(obj);
    G_AI_88 = A(obj + 8);
    G_AI_FLAGS = fl;
    if (obj == PLAYER) {
        G_B74 = saved74;
        G_AI_74 = 0x7fffffff;
    }
    if ((u32)(obj[1] - 0x10) < 2) {
        if (obj != PLAYER && 0 < (s16)obj[4]) G_AI_74 = 0;
        func_8001A7D4((u16*)P(G_AI_88), 0);
        return;
    }
    if (G_AI_MODE != 0) {
        s2 = 0;
        if ((u32)(obj[0] - 0x10) < 0x70) {
            dx = F32(FP(obj, 0x3a), 0xc) - ((s32*)FP(obj, 0x1c))[0];
            dz = F32(FP(obj, 0x3a), 0x10) - ((s32*)FP(obj, 0x1c))[2];
            r = func_80029060(dx, dz, *(s16*)((u8*)FP(obj, 0x1e) + 2));
            if ((s16)OBJ[3] < (s16)r) s2 = 0x2000;
            else if ((s16)r < -(s16)OBJ[3]) s2 = 0xffff8000u;
            if (SquareRoot0(dx * dx + dz * dz) < 2000) s2 |= 0x4000;
        }
        func_8001A7D4((u16*)P(G_AI_88), (u16)s2);
        return;
    }
    if ((fl & 4) == 0) {
        if (obj == PLAYER && G_AI_70 != 0) {
            G_AI_70 = G_AI_70 - 1;
            if (G_AI_70 < 0) G_AI_70 = 0;
        }
        res = (u16)PSX_CALL(int, (void), F32(obj, 0x30))();
        func_8001A7D4((u16*)P(G_AI_88), res);
        return;
    }

    G_AI_86 = (short)func_80028484((int)A(obj), (s32*)&G_AI_80, (short*)&G_AI_84);
    {
        u16 st = PLAYER[0x57];
        if (st == 0xb || st == 0x12) {
            if ((OBJ[0] & 0xf0) != 0x80 && (OBJ[0] & 0xf0) != 0xa0 &&
                (st != 0x12 || (G_AI_FLAGS & 3) != 2)) {
                if (G_AI_70 != 0) G_AI_70 = 0;
                G_AI_86 = -2;
            }
        } else if (G_AI_70 != 0) {
            if (G_AI_70 == 1) G_AI_86 = -1;
            else if ((G_AI_FLAGS & 3) == 0) G_AI_86 = 2;
            else if (G_AI_86 == 2) G_AI_86 = 1;
        }
    }
    func_80028F94((u16*)loc, *(s16*)((u8*)FP(OBJ, 0x1e) + 2), (short)((s16)OBJ[6] * 2), 0);
    pos = (s32*)FP(OBJ, 0x1c);
    G_B68 = func_80019040((short*)P(G_9538C), pos[0] + loc[0], pos[1] - 0xbea, pos[2] + loc[2], 0x1a);
    G_B70 = G_B1C;
    pos = (s32*)FP(OBJ, 0x1c);
    G_B6C = func_80019040((short*)P(G_9538C), pos[0] - loc[0], pos[1] - 0xbea, pos[2] - loc[2], 0x1a);
    G_B72 = G_B1C;

    switch (G_AI_FLAGS & 3) {
    case 1:
        if (G_AI_70 == 0 && (G_AI_FLAGS & 0x10) == 0) {
            if (0 < G_AI_74 || G_AI_74 < -G_AI_80) G_AI_74 = -G_AI_80;
            s2 = PSX_CALL(int, (void), F32(OBJ, 0x32))();
        } else {
            if (0 < G_AI_74) G_AI_74 = -0x8000;
            s2 = (G_AI_FLAGS & 0x10) == 0 ? func_8002F0B0() : func_8002C064();
        }
        if (G_AI_86 == 1 || (G_AI_FLAGS & 0x4000) != 0) {
            G_AI_FLAGS = fl2 | 2;
            if ((fl & 0x40) == 0) func_80026A3C((int)G_AI_OBJ, 0x80e, 1);
            pv = OBJ;
            pv[0x42] = 0; pv[0x43] = 0; pv[0x40] = 0; pv[0x41] = 0;
            func_8004EFE4((int)A(pv), 0xd);
            if (0 < (s16)OBJ[4]) {
                func_8002EEBC();
                if ((s16)OBJ[0] < 0x80) goto count_target;
            }
        } else if (G_AI_70 < 2 && (u16)(G_AI_86 + 2) < 2) {
            if ((OBJ[0] & 0xf0) != 0x80) func_80026A3C((int)G_AI_OBJ, 0x80f, 1);
            G_AI_FLAGS = fl2;
        }
        goto check_timer;
    case 0:
        if (G_AI_80 < G_AI_74) G_AI_74 = G_AI_80;
        s2 = PSX_CALL(int, (void), F32(OBJ, 0x30))();
        if (6 < (s16)OBJ[0]) {
            if (G_AI_86 == 1) {
                func_80026A3C((int)G_AI_OBJ, 0x80e, 1);
                if ((func_80026A3C((int)G_AI_OBJ, 0x106, 1) & 0xffff) == 0) func_8004EFE4((int)G_AI_OBJ, 0xd);
                u16 hp = OBJ[4];
                G_AI_FLAGS = fl2 | 2;
                pv = OBJ;
                pv[0x42] = 0; pv[0x43] = 0; pv[0x40] = 0; pv[0x41] = 0;
                if (0 < (s16)hp) {
                    func_8002EEBC();
                    if ((s16)OBJ[0] < 0x80) goto count_target;
                }
            } else if (G_AI_86 == 2) {
                if (G_AI_70 != 0) {
                    func_80026A3C((int)G_AI_OBJ, 0x80e, 1);
                    pv = OBJ;
                    pv[0x42] = 0; pv[0x43] = 0; pv[0x40] = 0; pv[0x41] = 0;
                }
                G_AI_FLAGS = fl2 | 1;
                func_8004EFE4((int)G_AI_OBJ, 0xc);
            }
        }
        goto check_timer;
    case 3:
        if (0 < G_AI_74) G_AI_74 = -0x8000;
        s2 = PSX_CALL(int, (void), F32(OBJ, 0x36))();
        if ((G_AI_FLAGS & 0x400) != 0 && F32(OBJ, 0x58) == 0)
            F32(OBJ, 0x58) = 0 < G_AI_84 ? 0x20000008 : (s32)0x80000008u;
        if ((G_AI_FLAGS & 3) == 2) {
            func_8004EFE4((int)G_AI_OBJ, 0xd);
            func_8002EEBC();
            if ((s16)OBJ[0] < 0x80 && (G_AI_FLAGS & 0x10) == 0) goto count_target;
        }
        goto check_timer;
    default: /* 2 */
        break;
    }

    /* state 2 */
    G_AI_74 = 0;
    if ((G_AI_FLAGS & 0x10) == 0) {
        if ((G_AI_FLAGS & 0x40) == 0) func_80026A3C((int)G_AI_OBJ, 0x80e, 1);
        s2 = func_8002D2B0();
    } else {
        s2 = PSX_CALL(int, (void), F32(OBJ, 0x34))();
    }
    pv = OBJ;
    if ((s2 & 0x80) != 0) {
        if (*(s16*)FP(PLAYER, 0x2e) != 0x1009) {
            d = F32(FP(OBJ, 0x3a), 0xe) - F32(FP(OBJ, 0x1c), 2);
            if (d < 0) d = -d;
            if (d < 2000 || ((s16)OBJ[0x47] >> 4) == 3) goto skip_mask;
        }
        s2 &= 0xf000;
    }
skip_mask:
    if (G_AI_86 == -2) {
        u8 *tgt = (u8*)FP(OBJ, 0x3a);
        G_AI_FLAGS = fl2 | 0x13;
        F32(OBJ, 0x40) = *(s32*)(tgt + 0x18);
        s32 z = *(s32*)(tgt + 0x20);
        ((u8*)pv)[0x8b] = 1;
        F32(pv, 0x42) = z;
    }
    if (F32(OBJ, 0x58) == 0) {
        if ((s2 & 0x4000) != 0 && ((G_B72 & 0x204) != 0 || 5000 < G_B6C)) {
            pv = OBJ;
            pv[0x58] = 0x1e;
            pv[0x59] = 0x1000;
        }
        if ((s2 & 0x1000) != 0 && ((G_B70 & 0x204) != 0 || 5000 < G_B68))
            s2 = func_8002B1A4(0, 0) & 0xa000;
        if (*(s16*)FP(PLAYER, 0x2e) == 0xe01) {
            int rv = rand();
            int div = G_AI_78 + 1;
            int m = div ? (div == -1 ? 0 : rv % div) : rv;
            if (m == 0 || (OBJ[0] & 0xf0) == 0x80)
                s2 = func_8001A668((int)A(OBJ + 8), (rand() & 1) ? 3 : 4);
        }
        goto check_timer;
    }
    goto timer;

count_target:
    if (F32(OBJ, 0x3a) == F32(PLAYER, 0x2c)) G_9591A = G_9591A + 1;
check_timer:
    if (F32(OBJ, 0x58) != 0) {
timer:
        {
            s32 bits = (s16)OBJ[0x59];
            u32 n = ((u8*)OBJ)[0xb0] - 1;
            s2 = bits;
            if (n == 0) {
                if ((bits & 0xa000) == 0) F32(OBJ, 0x58) = 0;
                else F32(OBJ, 0x58) = ((rand() % 3 + 1) * 0x1e) | 0x10000000;
            } else {
                F32(OBJ, 0x58) = (s32)(((u32)bits << 16) | n);
            }
        }
    }

    res = (u16)s2;
    if ((s16)OBJ[1] == 10) {
        int v = G_AI_84;
        if (v < 0) v = -v;
        res = 0x1000;
        if (499 < v) {
            if ((G_AI_FLAGS & 3) == 0) res = 0x1000;
            else {
                res = 0x4000;
                F32(OBJ, 0x58) = 0 < G_AI_84 ? 0x2000000f : (s32)0x8000000fu;
            }
        }
    } else if ((G_B70 & 0x204) != 0 && (s2 & 0x1000) != 0) {
        res &= 0xefff;
    } else if ((G_B72 & 0x204) != 0 && (s2 & 0x4000) != 0) {
        res &= 0xbfff;
    } else {
        if (*(s16*)((u8*)FP(OBJ, 0x2e) + 2) == 0) {
            int v = G_AI_84;
            if (v < 0) v = -v;
            if (v < 500 && ((u32)F32(OBJ, 0x30) == 0x8002BA34u ||
                            ((OBJ[0] & 0xf0) == 0x20 && *(u8*)0x80010058u != 0))) {
                int a, b;
                func_80028F94((u16*)loc, *(s16*)((u8*)FP(OBJ, 0x1e) + 2), (short)(OBJ[6] * 5), 0);
                pos = (s32*)FP(OBJ, 0x1c);
                a = func_80019040((short*)P(G_9538C), pos[0], pos[1] - 0xbea, pos[2], 0x19);
                pos = (s32*)FP(OBJ, 0x1c);
                b = func_80019040((short*)P(G_9538C), pos[0] + loc[0], pos[1] - 0xbea, pos[2] + loc[2], 0x1a);
                if (a == F32(OBJ, 0x10)) {
                    int ab = b < 0 ? -b : b;
                    if (499 < ab) goto far;
                } else {
far:
                    if (b < 0x17d5) goto done;
                }
                res = 0x1040;
                goto done;
            }
        }
        if (G_95358 % 0x5a == 0 &&
            ((OBJ[0x14] & 0x100) != 0 ||
             ((s2 & 0x1000) != 0 && G_B68 < 0x899 && G_B68 != (s32)0x80000000u) ||
             ((s2 & 0x4000) != 0 && G_B6C < 0x899 && G_B6C != (s32)0x80000000u)))
            res |= 0x40;
    }
done:
    if ((s16)OBJ[4] < 0) G_AI_74 = saved74;
    OBJ[2] = G_AI_FLAGS;
    func_8001A7D4((u16*)P(G_AI_88), res);
}

/* ------------------------------------------------------------------ 0x8002F0E0 */
int func_8002F0E0(void)
{
    if ((G_AI_FLAGS & 0x400) != 0 && F32(OBJ, 0x58) == 0)
        F32(OBJ, 0x58) = 0 < G_AI_84 ? 0x20000008 : (s32)0x80000008u;
    return (short)func_8002B1A4(0, 0);
}

/* ------------------------------------------------------------------ camera (0x80088034, g_view) */
void modern_view(void);         /* port: modern controls (src/port/modern.c) */
void modern_sync(void);
void modern_log_facing(void);
#define CAM_HIT     ((s32*)0x80088034u)      /* 3 words: point the view ray hit */
#define CAM_OBJ     (*(u32*)0x80088044u)
#define CAM_MODE    (*(s32*)0x80088048u)

/* PS1 0x8002F21C: cast a ray from the viewpoint towards the reference point; remember where it hits
 * (or the followed object's position when nothing is hit) */
void func_8002F21C(void)
{
    s32 org[4] = { g_view.vpx, g_view.vpy, g_view.vpz, 0 };
    SVECTOR d, n;
    memset(&d, 0, sizeof d);
    d.vx = (short)(g_view.vrx - g_view.vpx);
    d.vy = (short)(g_view.vry - g_view.vpy);
    d.vz = (short)(g_view.vrz - g_view.vpz);
    n = d;
    VectorNormalSS(&d, &n);
    n.vx = (short)(n.vx / 32);          /* sra with rounding toward zero */
    n.vy = (short)(n.vy / 32);
    n.vz = (short)(n.vz / 32);
    u32 *hit = func_800196F4((short*)P(*(u32*)0x8009538Cu), org, &n.vx, 0xffff);
    if (hit) {
        CAM_HIT[0] = hit[0]; CAM_HIT[1] = hit[1]; CAM_HIT[2] = hit[2];
    } else {
        u8 *o = (u8*)P(*(u32*)((u8*)P(CAM_OBJ) + 0x58));
        CAM_HIT[0] = *(s32*)(o + 0x18);
        CAM_HIT[1] = *(s32*)(o + 0x1c);
        CAM_HIT[2] = *(s32*)(o + 0x20);
    }
}

/* PS1 0x8003104C: per-frame camera update; debug build: L1/R1... change the projection distance */
void func_8003104C(void)
{
    s32 dv[6];   /* sp+0x18: deltas for vpx vpy vpz vrx vry vrz */
    u32 pad = func_8001A774(0);
    u32 cam = CAM_OBJ;
    int follow = 0;    /* port (modern controls): the normal follow mode */
    if (cam & 1) { modern_sync(); return; }
    if (CAM_MODE == 0xd) {
        memset(dv, 0, sizeof dv);
    } else if (CAM_MODE == 1) {
        func_800312C4(cam, dv);
    } else if (CAM_MODE == 0xe) {
        u8 *o = (u8*)P(*(u32*)((u8*)P(cam) + 0x58));
        dv[0] = dv[1] = dv[2] = 0;
        dv[3] = *(s32*)(o + 0x18) - g_view.vrx;
        dv[4] = *(s32*)(o + 0x1c) - g_view.vry;
        dv[5] = *(s32*)(o + 0x20) - g_view.vrz;
    } else {
        if ((*(u16*)((u8*)P(CAM_OBJ) + 0x10) & 4) != 0) {
            modern_sync();
            func_80030D0C(1);
            return;
        }
        func_800302C8(CAM_OBJ, dv);
        follow = 1;
    }
    g_view.vrx += dv[3];
    g_view.vry += dv[4];
    g_view.vrz += dv[5];
    g_view.vpx += dv[0];
    g_view.vpy += dv[1];
    g_view.vpz += dv[2];
    if (follow) modern_view();      /* port: the orbit camera (or g_view as it is, modern controls off) */
    else { modern_sync(); GsSetRefView2(&g_view); }
    modern_log_facing();
    if ((*(u32*)0x80095AC8u & 1) == 0) return;
    if (*(s16*)0x8009535Cu == 1) return;
    if ((pad & 0x100) == 0) return;
    if (pad & 1) *(s32*)0x800956A0u = 300;
    if (pad & 0x8000) *(s32*)0x800956A0u -= 1;
    else if (pad & 0x2000) *(s32*)0x800956A0u += 1;
    {
        u8 *o = (u8*)P(*(u32*)((u8*)P(CAM_OBJ) + 0x58));
        FntPrint((char*)0x80011B3Cu, *(s32*)(o + 0x18), *(s32*)(o + 0x1c), *(s32*)(o + 0x20), (int)*(s16*)(o + 0x52));
    }
    FntPrint((char*)0x800956E8u);
    GsSetProjection(*(s32*)0x800956A0u);
    func_8002FDC0((short)pad);
}

/* ------------------------------------------------------------------ 0x80055CF4 */
/* draw one character of the game's sprite font (template sprite at 0x800C0940, 16 glyphs a row of 3x16
 * texels... 3 wide steps, 16 high) at x, y; returns nothing, links the packet into ot */
void func_80055CF4(void *ot, short x, short y, u32 ch)
{
    u8 *p = (u8*)GsGetWorkBase();
    GsSetWorkBase((PACKET*)(p + 0x34));
    u32 c = ch & 0xff;
    int g = (c == 0x92) ? 0x27 : (int)c;
    int a = g;
    if (a >= 0x20) a -= 0x20;
    if (g >= 0xc0) a -= 0x40;
    u32 spr[7];
    memcpy(spr, (void*)0x800C0940u, sizeof spr);
    u16 *s = (u16*)spr;
    s[2] = (u16)(s[2] + (a & 0xf) * 3);    /* u */
    s[4] = 3;                              /* w */
    s[5] = 0x10;                           /* h */
    s[3] = (u16)(s[3] + (a / 16) * 16);    /* v */
    int dy;
    if (c - 0xc0 < 0x20 && c != 0xc7) dy = -4;
    else if (c - 0xe0 < 0x20) dy = (c == 0xe7) ? 3 : -2;
    else dy = 0;
    func_8004DE78((u16*)spr, (int)A(p), x, (short)(y + dy));
    AddPrim(ot, p);
}

/* ------------------------------------------------------------------ TMD renderers (0x80057B84...) */
/* Context the renderers share (u32 words; func_80057908 fills it):
 *   [0..]   the packet being built (copied to the packet area when the polygon is kept)
 *   [0x17..0x1a] SZ0..SZ3   [0x1d] GTE FLAG   [0x1e] OTZ   [0x20] OPZ (nclip)
 *   [0x21] far Z limit   [0x22] OTZ shift   [0x23] Z where depth cue starts   [0x24] GsOT* (org at +4)
 *   [0x25] [0x26] screen x min/max   [0x27] [0x28] screen y min/max */
#define VTX(base, i) ((u8*)P((base)) + (u32)(i) * 8)
#define LDV0(p)  { MTC2(((u32*)(p))[0], 0); MTC2(((u32*)(p))[1], 1); }
#define LDV1(p)  { MTC2(((u32*)(p))[0], 2); MTC2(((u32*)(p))[1], 3); }
#define LDV2(p)  { MTC2(((u32*)(p))[0], 4); MTC2(((u32*)(p))[1], 5); }

static inline void mm_upd(int v, int* lo, int* hi)
{
    if (v < *lo) *lo = v;
    else if (*hi < v) *hi = v;
}
static inline void mm_init(int a, int b, int* lo, int* hi)
{
    if (b < a) { *lo = b; *hi = a; } else { *lo = a; *hi = b; }
}

/* screen bounds test of n vertices whose SXY words sit every `step` words from pk[first] */
static int on_screen(s32* c, u32* pk, int first, int step, int n)
{
    int lo, hi, i;
    mm_init((s16)pk[first], (s16)pk[first + step], &lo, &hi);
    for (i = 2; i < n; i++) mm_upd((s16)pk[first + i * step], &lo, &hi);
    if (hi < c[0x25] - dd_wide() || c[0x26] + dd_wide() < lo) return 0;   /* port: widescreen */
    mm_init((s16)(pk[first] >> 16), (s16)(pk[first + step] >> 16), &lo, &hi);
    for (i = 2; i < n; i++) mm_upd((s16)(pk[first + i * step] >> 16), &lo, &hi);
    if (hi < c[0x27] || c[0x28] < lo) return 0;
    return 1;
}

/* port: the far limit and the fog start of the context, multiplied by the draw distance (src/port/drawdist.c;
 * func_80057908 sets 0x4A98 and 15000), and IR0 = (z - fog start) / multiplier so the fog ramp keeps its
 * shape: full fog at the (scaled) far limit as on the PS1 */
#define CTX_FAR(c)   dd_scale((c)[0x21])
#define CTX_FOG0(c)  dd_scale((c)[0x23])

/* depth-cue the colour word at pk[w] with SZ z (only stored past the fog start, as the game does) */
static inline void fog_col(s32* c, u32* pk, int w, s32 z)
{
    const s32 z0 = CTX_FOG0(c);
    MTC2(pk[w], 6);
    if (dd_on()) MTC2((u32)(s32)(((int64_t)(z - z0) * 4096) / dd_q12()), 8);
    else MTC2((u32)(z - c[0x23]), 8);
    doCOP2(GTE_DPCS);
    if (z0 < z) pk[w] = MFC2(22);
}

/* link pk (len words after the tag) into the ordering table at c[0x1e] and copy it to out */
static u32* emit(s32* c, u32* pk, int len, u32* out)
{
    u32* ot = (u32*)P(*(u32*)((u8*)P(c[0x24]) + 4)) + (c[0x1e] >> (c[0x22] & 0x1f));
    pk[0] = *ot;
    ((u8*)pk)[3] = (u8)len;
    memcpy(out, pk, (len + 1) * 4);
    *ot = A(out) & 0xffffff;
    return out + len + 1;
}

/* textured quads: TMD primitive words relative to the vertex-index words t (indices: u16 at t+4..t+10);
 * uv0..3 = t[uv..uv+3], colours t[col[0..3]]; packet POLY_GT4 (code 0x3c) in ctx[0..12] */
static u32 *quad_tex(int prim, int vtx, u32 *out, int n, s32 *c, int base, int uv, const int *col, int stride)
{
    u32 *pk = (u32*)c;
    u32 *t = (u32*)P(prim) + base;
    DD_WIDEZ_BEGIN                                 /* port: true z past SZ 0x7FFF (draw distance) */
    for (; n != 0; n--, t += stride) {
        u16 *ix = (u16*)t;
        LDV0(VTX(vtx, ix[2])); LDV1(VTX(vtx, ix[3])); LDV2(VTX(vtx, ix[4]));
        doCOP2(GTE_RTPT);
        pk[3] = t[uv]; pk[6] = t[uv + 1]; pk[9] = t[uv + 2];
        c[0x1d] = CFC2(31);
        if (c[0x1d] < 0) continue;
        doCOP2(GTE_NCLIP);
        pk[1] = t[col[0]];
        ((u8*)pk)[7] = 0x3c;
        c[0x20] = MFC2(24);
        if (c[0x20] <= 0) continue;
        pk[2] = MFC2(12); pk[5] = MFC2(13); pk[8] = MFC2(14);
        LDV0(VTX(vtx, ix[5]));
        doCOP2(GTE_RTPS);
        pk[0xc] = t[uv + 3]; pk[4] = t[col[1]]; pk[7] = t[col[2]]; pk[10] = t[col[3]];
        c[0x1d] = CFC2(31);
        if (c[0x1d] < 0) continue;
        pk[0xb] = MFC2(14);
        if (!on_screen(c, pk, 2, 3, 4)) continue;
        c[0x17] = DD_SZ(0); c[0x18] = DD_SZ(1); c[0x19] = DD_SZ(2); c[0x1a] = DD_SZ(3);
        int lo, hi;
        mm_init(c[0x17], c[0x18], &lo, &hi);
        mm_upd(c[0x19], &lo, &hi);
        mm_upd(c[0x1a], &lo, &hi);
        if (CTX_FAR(c) < lo) continue;
        c[0x1e] = hi / 4;
        if (CTX_FOG0(c) < hi) {
            fog_col(c, pk, 1, c[0x17]);
            fog_col(c, pk, 4, c[0x18]);
            fog_col(c, pk, 7, c[0x19]);
            fog_col(c, pk, 10, c[0x1a]);
        }
        out = emit(c, pk, 12, out);
    }
    DD_WIDEZ_END
    return out;
}

/* textured triangles: as quad_tex, indices u16 at t+4..t+8; packet POLY_GT3 (code 0x34) in ctx[13..22] */
static u32 *tri_tex(int prim, int vtx, u32 *out, int n, s32 *c, int base, int uv, const int *col, int stride)
{
    u32 *pk = (u32*)c + 13;
    u32 *t = (u32*)P(prim) + base;
    DD_WIDEZ_BEGIN                                 /* port: true z past SZ 0x7FFF (draw distance) */
    for (; n != 0; n--, t += stride) {
        u16 *ix = (u16*)t;
        LDV0(VTX(vtx, ix[2])); LDV1(VTX(vtx, ix[3])); LDV2(VTX(vtx, ix[4]));
        doCOP2(GTE_RTPT);
        pk[3] = t[uv]; pk[6] = t[uv + 1]; pk[9] = t[uv + 2];
        pk[1] = t[col[0]];
        ((u8*)pk)[7] = 0x34;
        c[0x1d] = CFC2(31);
        if (c[0x1d] < 0) continue;
        doCOP2(GTE_NCLIP);
        pk[4] = t[col[1]]; pk[7] = t[col[2]];
        c[0x20] = MFC2(24);
        if (c[0x20] <= 0) continue;
        pk[2] = MFC2(12); pk[5] = MFC2(13); pk[8] = MFC2(14);
        if (!on_screen(c, pk, 2, 3, 3)) continue;
        c[0x17] = DD_SZ(1); c[0x18] = DD_SZ(2); c[0x19] = DD_SZ(3);
        int lo, hi;
        mm_init(c[0x17], c[0x18], &lo, &hi);
        mm_upd(c[0x19], &lo, &hi);
        c[0x1e] = hi / 4;
        if (CTX_FAR(c) < lo) continue;
        if (CTX_FOG0(c) < hi) {
            fog_col(c, pk, 1, c[0x17]);
            fog_col(c, pk, 4, c[0x18]);
            fog_col(c, pk, 7, c[0x19]);
        }
        out = emit(c, pk, 9, out);
    }
    DD_WIDEZ_END
    return out;
}

/* PS1 0x80057B84: TMD GT4 (gouraud textured quads, 11 words) */
u32 *func_80057B84(int prim, int vtx, u32 *out, int n, u32 *ctx)
{
    static const int col[4] = { -3, -2, -1, 0 };
    return quad_tex(prim, vtx, out, n, (s32*)ctx, 8, -7, col, 11);
}

/* PS1 0x80058070: TMD FT4 (flat textured quads, 8 words), depth-cued per vertex */
u32 *func_80058070(int prim, int vtx, u32 *out, int n, u32 *ctx)
{
    static const int col[4] = { 0, 0, 0, 0 };
    return quad_tex(prim, vtx, out, n, (s32*)ctx, 5, -4, col, 8);
}

/* PS1 0x8005855C: TMD FT3 (flat textured triangles, 7 words) */
u32 *func_8005855C(int prim, int vtx, u32 *out, int n, int ctx)
{
    static const int col[3] = { 0, 0, 0 };
    return tri_tex(prim, vtx, out, n, (s32*)P(ctx), 4, -3, col, 7);
}

/* PS1 0x80058934: TMD GT3 (gouraud textured triangles, 9 words) */
u32 *func_80058934(int prim, int vtx, u32 *out, int n, int ctx)
{
    static const int col[3] = { -2, -1, 0 };
    return tri_tex(prim, vtx, out, n, (s32*)P(ctx), 6, -5, col, 9);
}

/* ------------------------------------------------------------------ subdivided quads (near the camera) */
/* vertex record of the subdivider (0x18 bytes) and one recursion level (0x88 bytes, the next level follows) */
typedef struct { s16 x, y, z, pad; u32 col; u32 sxy; s32 sz; u32 uv; } SubV;
typedef struct { u32 v[4]; SubV m[5]; } SubNode;
/* context: words [0] max depth [3] OT shift [4] OT org [5] packet pointer [6] OTZ [7] min SZ [8] near OTZ,
 * s16 +0x2C xmin +0x2E ymin +0x30 xmax +0x32 ymax +0x34 half screen (used for x and y), [0xe] OT entry,
 * +0x4C a POLY_GT4 template (+0x5A clut, +0x66 tpage), +0x80 four vertex records, +0xE0 the first level */
#define SC32(c, o) (*(s32*)((u8*)(c) + (o)))
#define SC16(c, o) (*(s16*)((u8*)(c) + (o)))
#define SV(a) ((SubV*)P(a))

static void sub_mid(SubV *d, const SubV *a, const SubV *b)
{
    const u8 *pa = (const u8*)a, *pb = (const u8*)b;
    u8 *pd = (u8*)d;
    d->x = (s16)((a->x + b->x) / 2);
    d->y = (s16)((a->y + b->y) / 2);
    d->z = (s16)((a->z + b->z) / 2);
    pd[8] = (u8)((pa[8] + pb[8]) >> 1);
    pd[9] = (u8)((pa[9] + pb[9]) >> 1);
    pd[10] = (u8)((pa[10] + pb[10]) >> 1);
    pd[11] = pa[11];
    pd[0x14] = (u8)((pa[0x14] + pb[0x14]) >> 1);
    pd[0x15] = (u8)((pa[0x15] + pb[0x15]) >> 1);
}

/* link the packet at ctx[5] into the OT at ctx[6], len words */
static void sub_link(int *c, u32 *pk, u32 len)
{
    u32 *ot = (u32*)P(c[4] + (c[6] >> (c[3] & 0x1f)) * 4);
    c[0xe] = (int)A(ot);
    pk[0] = (*ot & 0xffffff) | (len << 24);
    *ot = A(pk) & 0xffffff;
}

/* crack filler: a POLY_GT3 a, b, m (m on the edge a-b) */
static void sub_tri(int *c, const SubV *a, const SubV *b, const SubV *m)
{
    u32 *pk = (u32*)P(c[5]);
    pk[2] = a->sxy; pk[5] = b->sxy; pk[8] = m->sxy;
    c[6] = a->sz / 4;
    pk[3] = (u16)a->uv; pk[6] = (u16)b->uv; pk[9] = (u16)m->uv;
    pk[1] = a->col; pk[4] = b->col; pk[7] = m->col;
    *(u16*)((u8*)pk + 0xe) = (u16)SC16(c, 0x5a);
    ((u8*)pk)[7] = 0x34;
    *(u16*)((u8*)pk + 0x1a) = (u16)SC16(c, 0x66);
    sub_link(c, pk, 9);
    c[5] += 0x28;
}

/* PS1 0x800560E8: draw the quad node->v[0..3] (POLY_GT4), split in four while it is big on screen */
void func_800560E8(int *node_, int *c, int depth)
{
    SubNode *nd = (SubNode*)node_;
    SubNode *ch = nd + 1;
    SubV *v0 = SV(nd->v[0]), *v1 = SV(nd->v[1]), *v2 = SV(nd->v[2]), *v3 = SV(nd->v[3]);
    int lo, hi, i;
    SubV *vv[4] = { v0, v1, v2, v3 };

    mm_init(v0->sz, v1->sz, &lo, &hi);
    mm_upd(v2->sz, &lo, &hi);
    mm_upd(v3->sz, &lo, &hi);
    c[7] = lo;
    c[6] = hi / 4;
    if (c[6] < c[8]) return;
    mm_init((s16)v0->sxy, (s16)v1->sxy, &lo, &hi);
    for (i = 2; i < 4; i++) mm_upd((s16)vv[i]->sxy, &lo, &hi);
    SC16(c, 0x2c) = (s16)lo; SC16(c, 0x30) = (s16)hi;
    if (hi < -SC16(c, 0x34) - dd_wide() || SC16(c, 0x34) + dd_wide() < lo) return;   /* port: widescreen (x only) */
    mm_init((s16)(v0->sxy >> 16), (s16)(v1->sxy >> 16), &lo, &hi);
    for (i = 2; i < 4; i++) mm_upd((s16)(vv[i]->sxy >> 16), &lo, &hi);
    SC16(c, 0x2e) = (s16)lo; SC16(c, 0x32) = (s16)hi;
    if (hi < -SC16(c, 0x34) || SC16(c, 0x34) < lo) return;

    if (c[0] == depth || (SC16(c, 0x30) - SC16(c, 0x2c) < 0xff && hi - lo < 0x7f)) {
        u32 *pk = (u32*)P(c[5]);
        for (i = 0; i < 4; i++) {
            pk[2 + i * 3] = vv[i]->sxy;
            pk[3 + i * 3] = vv[i]->uv;
            pk[1 + i * 3] = vv[i]->col;
        }
        *(u16*)((u8*)pk + 0xe) = (u16)SC16(c, 0x5a);
        *(u16*)((u8*)pk + 0x1a) = (u16)SC16(c, 0x66);
        sub_link(c, pk, 12);
        c[5] += 0x34;
        return;
    }

    SubV *m01 = &nd->m[0], *m02 = &nd->m[1], *m23 = &nd->m[2], *m31 = &nd->m[3], *m03 = &nd->m[4];
    sub_mid(m01, v0, v1);
    sub_mid(m02, v0, v2);
    sub_mid(m23, v2, v3);
    LDV0(m01); LDV1(m02); LDV2(m23);
    doCOP2(GTE_RTPT);
    sub_mid(m31, v3, v1);
    sub_mid(m03, v0, v3);
    m01->sxy = MFC2(12); m02->sxy = MFC2(13); m23->sxy = MFC2(14);
    m01->sz = MFC2(17); m02->sz = MFC2(18); m23->sz = MFC2(19);
    LDV0(m23); LDV1(m31); LDV2(m03);
    doCOP2(GTE_RTPT);
    m23->sxy = MFC2(12); m31->sxy = MFC2(13); m03->sxy = MFC2(14);
    m23->sz = MFC2(17); m31->sz = MFC2(18); m03->sz = MFC2(19);
    depth++;

    ch->v[0] = A(v0); ch->v[1] = A(m01); ch->v[2] = A(m02); ch->v[3] = A(m03);
    func_800560E8((int*)ch, c, depth);
    sub_tri(c, v0, v1, m01);
    ch->v[0] = A(m01); ch->v[1] = A(v1); ch->v[2] = A(m03); ch->v[3] = A(m31);
    func_800560E8((int*)ch, c, depth);
    sub_tri(c, v2, v0, m02);
    ch->v[0] = A(m02); ch->v[1] = A(m03); ch->v[2] = A(v2); ch->v[3] = A(m23);
    func_800560E8((int*)ch, c, depth);
    sub_tri(c, v3, v2, m23);
    ch->v[0] = A(m03); ch->v[1] = A(m31); ch->v[2] = A(m23); ch->v[3] = A(v3);
    func_800560E8((int*)ch, c, depth);
    sub_tri(c, v1, v3, m31);
}

/* textured quads near the camera: set up the subdivider context and hand every front-facing quad to it.
 * t = prim + 0xA: uv0..3 u16 at t-6, t-2, t+2, t+6, clut t-4, tpage t+0, vertex indices u16 at t+ix..,
 * colours u32 at t+col[i] */
static int quad_sub(int prim, int vtx, int out, int n, int shift, int ot, int *c, int ix, const int *col, int stride)
{
    u8 *cb = (u8*)c;
    SubV *vr = (SubV*)(cb + 0x80);
    SubNode *top = (SubNode*)(cb + 0xe0);
    c[0] = 4;
    SC16(c, 0x34) = (s16)(*(s32*)0x800C4090u / 2);
    SC16(c, 0x36) = (s16)(*(s32*)0x800C4094u / 2);
    c[8] = 0x96;
    cb[0x4f] = 0xc;
    c[3] = shift;
    c[5] = out;
    cb[0x53] = 0x3c;
    c[4] = *(s32*)P(ot + 4);
    u8 *t = (u8*)P(prim + 0xa);
    for (; n != 0; n--, t += stride) {
        int i;
        for (i = 0; i < 4; i++) {
            s16 *s = (s16*)VTX(vtx, *(u16*)(t + ix + i * 2));
            vr[i].x = s[0]; vr[i].y = s[1]; vr[i].z = s[2];
        }
        for (i = 0; i < 4; i++) top->v[i] = A(&vr[i]);
        LDV0(&vr[0]); LDV1(&vr[1]); LDV2(&vr[2]);
        doCOP2(GTE_RTPT);
        *(u16*)&vr[0].uv = *(u16*)(t - 6);
        *(u16*)&vr[1].uv = *(u16*)(t - 2);
        vr[0].sxy = MFC2(12); vr[1].sxy = MFC2(13); vr[2].sxy = MFC2(14);
        doCOP2(GTE_NCLIP);
        *(u16*)&vr[2].uv = *(u16*)(t + 2);
        *(u16*)&vr[3].uv = *(u16*)(t + 6);
        c[6] = MFC2(24);
        if (c[6] <= 0) continue;
        LDV0(&vr[3]);
        doCOP2(GTE_RTPS);
        for (i = 0; i < 4; i++) {
            vr[i].col = psx_ulw(t + col[i]);
            ((u8*)&vr[i].col)[3] = 0x3c;
        }
        vr[3].sxy = MFC2(14);
        vr[0].sz = MFC2(16); vr[1].sz = MFC2(17); vr[2].sz = MFC2(18); vr[3].sz = MFC2(19);
        SC16(c, 0x5a) = *(s16*)(t - 4);
        SC16(c, 0x66) = *(s16*)(t + 0);
        func_800560E8((int*)top, c, 0);
    }
    return c[5];
}

/* PS1 0x800571D8: TMD GT4 through the subdivider (11 words a primitive) */
int func_800571D8(int prim, int vtx, int out, int n, int shift, int ot, int *ctx)
{
    static const int col[4] = { 0xa, 0xe, 0x12, 0x16 };
    return quad_sub(prim, vtx, out, n, shift, ot, ctx, 0x1a, col, 0x2c);
}

/* PS1 0x80057570: TMD FT4 through the subdivider (8 words a primitive) */
int func_80057570(int prim, int vtx, int out, int n, int shift, int ot, int *ctx)
{
    static const int col[4] = { 0xa, 0xa, 0xa, 0xa };
    return quad_sub(prim, vtx, out, n, shift, ot, ctx, 0xe, col, 0x20);
}

/* PS1 0x80056FBC: sort a TMD object near the camera: triangles with libgs, quads through the subdivider */
void func_80056FBC(u32 *obj, int ot, u32 shift, int *ctx)
{
    u32 *o = (u32*)P(obj[2]);
    u8 *p = (u8*)P(o[4]);
    s32 left = o[5];
    int vtx = o[0];
    *(u32*)0x800C4170u = obj[0] >> 3 & 3;
    *(u32*)0x800C4174u = obj[0] >> 5 & 1;
    *(u32*)0x800C416Cu = obj[0] >> 6 & 1;
    *(u32*)0x800C4190u = obj[0] >> 9 & 7;
    *(u32*)0x800C418Cu = obj[0] >> 30 & 1;
    while (left != 0) {
        u32 n = *(u16*)p;
        u32 words;
        switch (p[3] & 0xfd) {
        case 0x35:
            *(u32*)0x800C4180u = A(GsTMDfastTNG3(p, (SVECTOR*)P(vtx), (PACKET*)P(*(u32*)0x800C4180u), n, shift, (GsOT*)P(ot)));
            words = 9; break;
        case 0x3d:
            *(u32*)0x800C4180u = func_800571D8((int)A(p), vtx, *(s32*)0x800C4180u, n, shift, ot, ctx);
            words = 11; break;
        case 0x25:
            *(u32*)0x800C4180u = A(GsTMDfastTNF3(p, (SVECTOR*)P(vtx), (PACKET*)P(*(u32*)0x800C4180u), n, shift, (GsOT*)P(ot)));
            words = 7; break;
        case 0x2d:
            *(u32*)0x800C4180u = func_80057570((int)A(p), vtx, *(s32*)0x800C4180u, n, shift, ot, ctx);
            words = 8; break;
        default:
            return;
        }
        n = *(u16*)p;
        left -= n;
        p += n * words * 4;
    }
}
