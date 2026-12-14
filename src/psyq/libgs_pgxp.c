/* libgs for the PC port: float shadows of the camera matrices, for PGXP (PsyCross PsyX_pgxp_cache.h).
 *
 * The world shakes as the camera turns or moves because GsSetRefView2 builds GsWSMATRIX from 12-bit angles
 * (ratan2: 4096 steps a circle, 0.088 degrees each), table sines/cosines and >>12 products, and GsGetLs adds
 * the object's matrix with another >>12 rounding and an integer translation. A camera turning smoothly
 * therefore makes the whole picture jump by up to half a PSX pixel per angle step, and every object's
 * rounding differs, so they move against each other.
 *
 * Here the same camera is computed in double from the same integer inputs (viewpoint, reference point, roll)
 * and composed with the objects' local->world matrices in double. The results are registered with the GTE
 * under the integer matrices the game loads (PsyX_PGXP_ShadowMatrix); RTPS/RTPT use them only for the
 * precise screen positions the renderer draws with. Every integer result (GsWSMATRIX, the LS matrices, the
 * GTE's registers and packets) is unchanged: game logic, culling and sorting see exactly what they did. */
#include <assert.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <types.h>
#include <libgte.h>
#include "libgs.h"
#include "PsyX/PsyX_pgxp_cache.h"

#define P(x) ((void*)(uintptr_t)(unsigned int)(x))
#define A(p) ((unsigned int)(uintptr_t)(p))

extern MATRIX GsWSMATRIX;
extern GsCOORDINATE2 GsWORLD;

static double s_ws[9], s_wst[3];     /* the camera in double: rotation (1.0 = 1.0) and translation */
static MATRIX s_wsInt;               /* GsWSMATRIX it belongs to */
static int s_wsOk;

static void reg(const MATRIX* m, const double* r, const double* t, unsigned int id, int camera)
{
    PsyX_PGXP_ShadowMatrix(&m->m[0][0], m->t, r, t, id, camera);
}

/* a = b * c (3x3) */
static void mul3(double* a, const double* b, const double* c)
{
    double r[9];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r[i * 3 + j] = b[i * 3] * c[j] + b[i * 3 + 1] * c[3 + j] + b[i * 3 + 2] * c[6 + j];
    memcpy(a, r, sizeof(r));
}

/* called at the end of GsSetRefView2 (GsWSMATRIX already set): the same camera without the integer steps */
void gs_pgxp_view(const GsRVIEW2* pv)
{
    {   /* TENCHU_PGXP_CAMLOG=1: the camera's integer inputs, one line per call (measurement) */
        static int log = -1;
        if (log < 0) { const char* e = getenv("TENCHU_PGXP_CAMLOG"); log = e && *e == '1'; }
        if (log) fprintf(stderr, "CAM vp %d %d %d vr %d %d %d rz %d\n", pv->vpx, pv->vpy, pv->vpz, pv->vrx, pv->vry, pv->vrz, pv->rz);
    }

    const double dx = (double)pv->vrx - pv->vpx, dy = (double)pv->vry - pv->vpy, dz = (double)pv->vrz - pv->vpz;
    const double h = sqrt(dx * dx + dz * dz);
    /* libgs: rot_y(-ratan2(dx, dz)), rot_x(ratan2(dy, h)), rot_z(rz); view = rz * rx * ry */
    double ay = -atan2(dx, dz), ax = atan2(dy, h), az = pv->rz * (2.0 * M_PI / 4096.0);
    if (dx == 0 && dz == 0) ay = 0;
    if (dy == 0 && h == 0) ax = 0;
    const double ry[9] = { cos(ay), 0, sin(ay), 0, 1, 0, -sin(ay), 0, cos(ay) };
    const double rx[9] = { 1, 0, 0, 0, cos(ax), -sin(ax), 0, sin(ax), cos(ax) };
    const double rz[9] = { cos(az), -sin(az), 0, sin(az), cos(az), 0, 0, 0, 1 };
    double v[9], t[3];
    mul3(v, rx, ry);
    mul3(v, rz, v);
    const double vp[3] = { pv->vpx, pv->vpy, pv->vpz };
    for (int i = 0; i < 3; i++)
        t[i] = -(v[i * 3] * vp[0] + v[i * 3 + 1] * vp[1] + v[i * 3 + 2] * vp[2]);

    GsCOORDINATE2* super = P(pv->super);
    if (super != NULL && super != &GsWORLD) {
        /* view * inverse(lw of super), lw as the game has it (integer) */
        MATRIX lw;
        GsGetLw(super, &lw);
        double ri[9], ti[3];
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) ri[i * 3 + j] = lw.m[j][i] / 4096.0;
        for (int i = 0; i < 3; i++)
            ti[i] = -(ri[i * 3] * lw.t[0] + ri[i * 3 + 1] * lw.t[1] + ri[i * 3 + 2] * lw.t[2]);
        double r2[9], t2[3];
        mul3(r2, v, ri);
        for (int i = 0; i < 3; i++)
            t2[i] = t[i] + v[i * 3] * ti[0] + v[i * 3 + 1] * ti[1] + v[i * 3 + 2] * ti[2];
        memcpy(v, r2, sizeof(v));
        memcpy(t, t2, sizeof(t));
    }

    memcpy(s_ws, v, sizeof(s_ws));
    memcpy(s_wst, t, sizeof(s_wst));
    s_wsInt = GsWSMATRIX;
    s_wsOk = 1;
    if (PsyX_PGXP_Enabled())
        reg(&GsWSMATRIX, s_ws, s_wst, 0, 1);
}

/* native 3D: the camera in double (rotation 1.0 = 1.0, translation), when the GTE's current GsWSMATRIX is the
   one GsSetRefView2 made; else the integer GsWSMATRIX as double. Returns 1 for the precise one. */
int gs_view_double(double r[9], double t[3])
{
    if (s_wsOk && memcmp(&s_wsInt, &GsWSMATRIX, sizeof(MATRIX)) == 0) {
        memcpy(r, s_ws, sizeof(s_ws));
        memcpy(t, s_wst, sizeof(s_wst));
        return 1;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) r[i * 3 + j] = GsWSMATRIX.m[i][j] / 4096.0;
        t[i] = GsWSMATRIX.t[i];
    }
    return 0;
}

/* called at the end of GsGetLs / GsGetLws: ls (integer) = GsWSMATRIX * lw; register WS(double) * lw */
void gs_pgxp_ls(GsCOORDINATE2* c, const MATRIX* lw, const MATRIX* ls)
{
    if (!PsyX_PGXP_Enabled()) return;
    if (!s_wsOk || memcmp(&s_wsInt, &GsWSMATRIX, sizeof(MATRIX)) != 0) return;

    double l[9], r[9], t[3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) l[i * 3 + j] = lw->m[i][j] / 4096.0;
    mul3(r, s_ws, l);
    for (int i = 0; i < 3; i++)
        t[i] = s_wst[i] + s_ws[i * 3] * lw->t[0] + s_ws[i * 3 + 1] * lw->t[1] + s_ws[i * 3 + 2] * lw->t[2];
    /* tag for the measurement log: the coordinate system and where it is (static map blocks keep theirs) */
    unsigned int id = A(c) * 2654435761u ^ (unsigned int)lw->t[0] * 40503u ^ (unsigned int)lw->t[1] * 9973u ^ (unsigned int)lw->t[2];
    reg(ls, r, t, id | 1, 0);
}
