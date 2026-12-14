/* libgs: Sony's high-level graphics library (PsyQ 4.x API), reimplemented for the PC port on top of
 * PsyCross's libgpu/libgte. Structures have the PS1 layout because the game keeps them in PS1 RAM:
 * pointer fields are 32-bit PS1 addresses (see P()/A() in common.h). */
typedef unsigned int GsPTR;
#pragma once
#include <types.h>
#include <libgte.h>
#include <libgpu.h>

typedef struct { VECTOR scale; SVECTOR rotate; VECTOR trans; } GsCOORD2PARAM;

typedef struct _GsCOORDINATE2 {
    unsigned int flg;               /* 0 = workm must be recomputed */
    MATRIX coord;                    /* local matrix */
    MATRIX workm;                    /* cached local->world */
    GsPTR param;                     /* GsCOORD2PARAM* */
    GsPTR super;                     /* GsCOORDINATE2*: parent (0 = world) */
    GsPTR sub;
} GsCOORDINATE2;

typedef struct { int vpx, vpy, vpz; int vrx, vry, vrz; int rz; GsPTR super; } GsRVIEW2;   /* super: GsCOORDINATE2* */
typedef struct { short dqa; int dqb; unsigned char rfc, gfc, bfc; } GsFOGPARAM;
typedef struct { int vx, vy, vz; unsigned char r, g, b; } GsF_LIGHT;

typedef OT_TAG GsOT_TAG;             /* PsyCross tag: holds a native pointer */
typedef struct { unsigned int length; GsPTR org; unsigned int offset; unsigned int point; GsPTR tag; } GsOT;   /* org, tag: GsOT_TAG* */

typedef struct { unsigned int attribute; GsPTR coord2; GsPTR tmd; unsigned int id; } GsDOBJ2;

typedef struct {
    unsigned int attribute; short x, y; unsigned short w, h; unsigned short tpage; unsigned char u, v;
    short cx, cy; unsigned char r, g, b; short mx, my; short scalex, scaley; int rotate;
} GsSPRITE;
typedef struct { unsigned int attribute; short x0, y0, x1, y1; unsigned char r, g, b; } GsLINE;
typedef struct { unsigned int attribute; short x0, y0, x1, y1; unsigned char r0, g0, b0, r1, g1, b1; } GsGLINE;
typedef struct { unsigned int attribute; short x, y; unsigned short w, h; unsigned char r, g, b; } GsBOXF;
typedef struct { unsigned char u, v; unsigned short cba; unsigned short flag; unsigned short tpage; } GsCELL;
typedef struct { unsigned char cellw, cellh; unsigned short ncellw, ncellh; GsPTR base; GsPTR index; } GsMAP;
typedef struct {
    unsigned int attribute; short x, y; short w, h; short scrollx, scrolly; unsigned char r, g, b;
    GsPTR map; short mx, my; short scalex, scaley; int rotate;
} GsBG;
typedef struct {
    unsigned int pmode; short px, py; unsigned short pw, ph; GsPTR pixel;
    short cx, cy; unsigned short cw, ch; GsPTR clut;
} GsIMAGE;
typedef unsigned char PACKET;

/* display-mode flags for GsInitGraph */
#define GsNONINTER 0
#define GsINTER    1
#define GsOFSGTE   0
#define GsOFSGPU   4
#define GsRESET0   0
#define GsRESET3   (3 << 4)

extern MATRIX GsIDMATRIX, GsWSMATRIX, GsLIGHTWSMATRIX;
extern GsCOORDINATE2 GsWORLD;
extern DRAWENV GsDRAWENV;
extern DISPENV GsDISPENV;
extern int GsLIGHT_MODE;

void GsInitGraph(unsigned short x_res, unsigned short y_res, unsigned short intmode, unsigned short dith, unsigned short varmmode);
void GsInitGraph2(unsigned short x_res, unsigned short y_res, unsigned short intmode, unsigned short dith, unsigned short vrammode);
void GsDefDispBuff(unsigned short x0, unsigned short y0, unsigned short x1, unsigned short y1);
void GsSwapDispBuff(void);
int  GsGetActiveBuff(void);
void GsClearOt(unsigned short offset, unsigned short point, GsOT* ot);
void GsSortClear(unsigned char r, unsigned char g, unsigned char b, GsOT* ot);
void GsDrawOt(GsOT* ot);
void GsSetWorkBase(PACKET* base);
PACKET* GsGetWorkBase(void);

void GsInit3D(void);
void GsInitCoordinate2(GsCOORDINATE2* super, GsCOORDINATE2* base);
void GsGetLw(GsCOORDINATE2* coord, MATRIX* m);
void GsGetLs(GsCOORDINATE2* coord, MATRIX* m);
void GsGetLws(GsCOORDINATE2* coord, MATRIX* lw, MATRIX* ls);
void GsSetLsMatrix(MATRIX* m);
void GsSetLightMatrix(MATRIX* m);
int  GsSetRefView2(GsRVIEW2* pv);
/* PGXP (libgs_pgxp.c): float shadows of the camera / LS matrices for the renderer; integer results unchanged */
void gs_pgxp_view(const GsRVIEW2* pv);
void gs_pgxp_ls(GsCOORDINATE2* c, const MATRIX* lw, const MATRIX* ls);
int gs_view_double(double r[9], double t[3]);      /* the camera in double (1: precise; 0: from GsWSMATRIX) */
/* native 3D (NATIVE_RENDER.md, libgs_tmd.c): the stage geometry in float, drawn by PsyCross with depth */
int n3d_on(void);
void n3d_begin(void);
void n3d_object(GsCOORDINATE2* coord, GsDOBJ2* obj, int zfar, int znear);
void n3d_end(unsigned int otOrg, unsigned int otCount);
int n3d_last_drawn(int* st);
void n3d_discard(void);
void GsSetProjection(int h);
void GsSetNearClip(int near);
void GsSetFogParam(GsFOGPARAM* fogparm);
void GsSetLightMode(int mode);
void GsSetAmbient(int r, int g, int b);
int  GsSetFlatLight(int id, GsF_LIGHT* lt);

void GsGetTimInfo(u_int* im, GsIMAGE* tim);
void GsMapModelingData(u_int* p);
void GsLinkObject4(void* tmd_base, GsDOBJ2* obj_base, int n);
void GsSortObject4(GsDOBJ2* objp, GsOT* ot, int shift, u_int* scratch);
void GsSortSprite(GsSPRITE* sp, GsOT* ot, unsigned short pri);
void GsSortLine(GsLINE* lp, GsOT* ot, unsigned short pri);
void GsSortBoxFill(GsBOXF* bp, GsOT* ot, unsigned short pri);
void GsSortPoly(void* pp, GsOT* ot, unsigned short pri);
void GsInitFixBg16(GsBG* bg, u_int* work);
void GsSortFixBg16(GsBG* bg, u_int* work, GsOT* otp, unsigned short pri);
PACKET* GsTMDfastTNF3(void* primtop, SVECTOR* vertop, PACKET* pk, int n, int shift, GsOT* ot);
PACKET* GsTMDfastTNG3(void* primtop, SVECTOR* vertop, PACKET* pk, int n, int shift, GsOT* ot);
/* GsSortObject4's divided (GsDIVn) unlit polygons: on = 1 GsA4div* behaviour (split only polygons with
 * OTZ < z, a GTE error or a screen box >= w x h), on = 0 libgs's default GsTMDdiv* (split every polygon).
 * GsInitGraph resets it to 0. */
void GsSetA4div(int on, int z, int w, int h);
int gs_screen_w(void);
/* where the running program keeps its own GsWSMATRIX in PS1 RAM (NULL: nowhere); reset by GsInitGraph */
void GsSetWSMatrixMirror(MATRIX* m);
int gs_screen_h(void);
/* MAIN.EXE's own TMD renderer (func_8005B3A0 + helpers), see libgs_tmd.c */
PACKET* TenchuSortTMD(GsDOBJ2* obj, GsOT* ot, int otofs, PACKET* pk, int table, int znear, int zfar, int xlim);
