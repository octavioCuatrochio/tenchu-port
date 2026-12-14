/* Port option: modern controls (TENCHU_MODERN=1; default off = the PS1's tank controls and camera).
 *
 *  - Camera: in the game's normal follow mode the view orbits the game's own reference point (g_view.vr) at the
 *    game's distance and height; the right stick (a controller's, or the Android overlay's) turns it. The game's
 *    own camera state (g_view) is never changed, so its other modes (cut-scenes, scripted shots, first person)
 *    and everything that reads g_view work as before; while they run, the orbit angle follows the game's so
 *    there is no jump when they end. The eye is pulled in front of walls with the game's own ray cast.
 *  - Movement: the direction (left stick, d-pad, arrow keys) is taken relative to the camera: the player turns
 *    towards it (rot.vy, fast) and the game is given "up" (walk / run forward) once he faces it closely enough.
 *    Only in the normal follow mode with the game running (not paused).
 */
#include "common.h"
#include "game_types.h"
#include <math.h>

/* the facing convention: heading atan2(x, z) = vy * 2pi/4096 * SIGN + OFS (measured with TENCHU_MODERNLOG) */
#ifndef MODERN_VY_SIGN
#define MODERN_VY_SIGN 1.0f
#endif
#ifndef MODERN_VY_OFS
#define MODERN_VY_OFS ((float)M_PI)   /* the camera sits behind him: eye angle = vy, heading = vy + pi */
#endif

void PsyX_Pad_GetSticks(float out[4]);
u32 *func_800196F4(short *grid, s32 *org, short *dir, int len);

#define VIEW        ((GsRVIEW2 *)0x800B5CD8u)
#define PLAYER      (*(u32 *)0x80088044u)
#define PAUSED      (*(short *)0x8009535Cu)
#define PAD0        ((u16 *)0x800BC328u)        /* buttons, x axis, y axis (func_8001A1F4) */

#define BTN_UP    0x1000
#define BTN_RIGHT 0x2000
#define BTN_DOWN  0x4000
#define BTN_LEFT  0x8000

static int s_on = -1;
static int s_follow;            /* the game's normal follow camera ran this frame */
static float s_yaw;             /* orbit angle: direction of eye - reference point, atan2(x, z) */
static int s_log = -1;

int modern_on(void)
{
    if (s_on < 0) {
        const char *e = getenv("TENCHU_MODERN");
        s_on = e && *e == '1';                  /* off by default: TENCHU_MODERN=1 turns it on */
        s_log = getenv("TENCHU_MODERNLOG") != NULL;
        fprintf(stderr, "modern controls: %s (TENCHU_MODERN)\n", s_on ? "on" : "off");
    }
    return s_on;
}

static float game_yaw(void)
{
    const GsRVIEW2 *v = VIEW;
    return atan2f((float)(v->vpx - v->vrx), (float)(v->vpz - v->vrz));
}

/* other camera modes: follow the game's angle */
void modern_sync(void)
{
    s_follow = 0;
    if (modern_on()) s_yaw = game_yaw();
}

/* the normal follow mode: g_view is the game's; draw from the orbit instead */
void modern_view(void)
{
    if (!modern_on()) { GsSetRefView2(VIEW); return; }
    if (!s_follow) s_yaw = game_yaw();          /* first frame back: start where the game is */
    s_follow = 1;

    float st[4];
    PsyX_Pad_GetSticks(st);
    float rx = st[2];
    {   /* testing: TENCHU_MODERN_RX="from,to,value" holds the right stick (TENCHU_PAD's clock) */
        extern int PsyX_TestClock(void);
        static int f0 = -2, f1; static float val;
        if (f0 == -2) { const char *e = getenv("TENCHU_MODERN_RX"); f0 = -1; if (e) sscanf(e, "%d,%d,%f", &f0, &f1, &val); }
        if (f0 >= 0) { const int t = PsyX_TestClock(); if (t >= f0 && t < f1) rx = val; }
    }
    if (fabsf(rx) < 0.2f) rx = 0.0f;
    else rx = (rx - (rx > 0 ? 0.2f : -0.2f)) / 0.8f;
    if (PAUSED == 0) s_yaw += rx * 0.075f;      /* per game frame: about 130 degrees a second at 30 fps */
    if (s_yaw > (float)M_PI) s_yaw -= 2.0f * (float)M_PI;
    if (s_yaw < -(float)M_PI) s_yaw += 2.0f * (float)M_PI;

    GsRVIEW2 v = *VIEW;
    const float ox = (float)(v.vpx - v.vrx), oz = (float)(v.vpz - v.vrz);
    const float dh = sqrtf(ox * ox + oz * oz);
    float ex = sinf(s_yaw) * dh, ez = cosf(s_yaw) * dh, ey = (float)(v.vpy - v.vry);

    /* keep the eye in front of walls: the game's ray cast from the reference point towards it */
    const float len = sqrtf(ex * ex + ey * ey + ez * ez);
    if (len > 1.0f && *(u32 *)0x8009538Cu) {
        s32 org[4] = { v.vrx, v.vry, v.vrz, 0 };
        short dir[4] = { (short)(ex / len * 128.0f), (short)(ey / len * 128.0f), (short)(ez / len * 128.0f), 0 };
        u32 *hit = func_800196F4((short *)P(*(u32 *)0x8009538Cu), org, dir, 0xffff);
        if (hit) {
            const float hx = (float)(s32)hit[0] - v.vrx, hy = (float)(s32)hit[1] - v.vry, hz = (float)(s32)hit[2] - v.vrz;
            const float hl = sqrtf(hx * hx + hy * hy + hz * hz);
            /* hits right at the reference point (the ray starts at, or inside, nearby geometry) are not walls
               between it and the eye */
            if (hl >= 400.0f && hl < len) {
                const float k = (hl - 150.0f) / len;
                ex *= k; ey *= k; ez *= k;
            }
        }
    }
    if (s_log) {
        static int n;
        if ((n++ % 15) == 0) {
            const u32 pl = PLAYER;
            const u8 *o = pl ? (const u8 *)P(*(u32 *)P(pl + 0x58)) : NULL;
            fprintf(stderr, "MCAM yaw %.2f ref %d %d %d gameeye %+d %+d %+d eye %+.0f %+.0f %+.0f player %d %d %d\n", s_yaw,
                    v.vrx, v.vry, v.vrz, v.vpx - v.vrx, v.vpy - v.vry, v.vpz - v.vrz, ex, ey, ez,
                    o ? *(s32 *)(o + 0x18) : 0, o ? *(s32 *)(o + 0x1c) : 0, o ? *(s32 *)(o + 0x20) : 0);
        }
    }
    v.vpx = v.vrx + (s32)lroundf(ex);
    v.vpy = v.vry + (s32)lroundf(ey);
    v.vpz = v.vrz + (s32)lroundf(ez);
    GsSetRefView2(&v);
}

/* after the pad is read (func_8001A3D4): camera-relative movement for the player */
void modern_pad(void)
{
    if (!modern_on() || !s_follow || PAUSED != 0 || PLAYER == 0) return;
    u16 *pad = PAD0;
    const u16 b = pad[0];

    float st[4];
    PsyX_Pad_GetSticks(st);
    float ix = st[0], iy = st[1];
    if (ix * ix + iy * iy < 0.3f * 0.3f) {
        ix = (b & BTN_RIGHT ? 1.0f : 0.0f) - (b & BTN_LEFT ? 1.0f : 0.0f);
        iy = (b & BTN_DOWN ? 1.0f : 0.0f) - (b & BTN_UP ? 1.0f : 0.0f);
    }
    if (ix == 0.0f && iy == 0.0f) return;

    /* world direction: camera forward f = -(eye - ref) = (-sin yaw, -cos yaw), right r = (f.z, -f.x) */
    const float fx = -sinf(s_yaw), fz = -cosf(s_yaw);
    const float mx = fz * ix + fx * -iy, mz = -fx * ix + fz * -iy;
    const float want = atan2f(mx, mz);           /* heading as atan2(x, z) */

    /* the player's facing: rot.vy of his GameCoord (forward = (sin, cos) of -vy, see TENCHU_MODERNLOG) */
    GameCoord *gc = (GameCoord *)P(*(u32 *)P(PLAYER + 0x58));
    const int vy = gc->rot.vy;
    const float have = (float)vy * (2.0f * (float)M_PI / 4096.0f) * MODERN_VY_SIGN + MODERN_VY_OFS;
    float diff = want - have;
    while (diff > (float)M_PI) diff -= 2.0f * (float)M_PI;
    while (diff < -(float)M_PI) diff += 2.0f * (float)M_PI;
    float step = diff;
    const float maxStep = 2.0f * (float)M_PI / 10.0f;   /* a full turn in 10 game frames */
    if (step > maxStep) step = maxStep;
    if (step < -maxStep) step = -maxStep;
    const int dvy = (int)lroundf(step / (2.0f * (float)M_PI / 4096.0f) * MODERN_VY_SIGN);
    gc->rot.vy = (short)((vy + dvy) & 0xFFF);

    u16 nb = b & ~(BTN_UP | BTN_RIGHT | BTN_DOWN | BTN_LEFT);
    if (fabsf(diff) < (float)M_PI / 4.0f) {
        nb |= BTN_UP;
        pad[2] = 0xffd3;
    } else {
        pad[2] = 0;
    }
    pad[1] = 0;
    pad[0] = nb;

    if (s_log) {
        static int n;
        if ((n++ % 30) == 0)
            fprintf(stderr, "MODERN vy %d have %.2f want %.2f camyaw %.2f gameyaw %.2f\n", vy, have, want, s_yaw, game_yaw());
    }
}

/* TENCHU_MODERNLOG: the player's rot.vy against the game camera's angle (to check the facing convention) */
void modern_log_facing(void)
{
    modern_on();
    if (!s_log || PLAYER == 0) return;
    static int n;
    if ((n++ % 30) != 0) return;
    GameCoord *gc = (GameCoord *)P(*(u32 *)P(PLAYER + 0x58));
    fprintf(stderr, "FACING vy %d gameyaw %.3f\n", gc->rot.vy, game_yaw());
}
