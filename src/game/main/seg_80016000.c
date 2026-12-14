/* MAIN.EXE 0x80016000-0x80018000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x800164B0 */
int func_800164B0(int param_1)
{
  return *(int *)P(param_1 + -8) << 2;
}

/* PS1 0x800169C4 */
GsCOORDINATE2 * func_800169C4(int param_1,GsCOORDINATE2 *param_2)
{
  short sVar1;
  u16 uVar2;
  GsCOORDINATE2 *base;
  u32 *puVar3;
  int iVar4;
  GsCOORDINATE2 *pGVar5;
  GsCOORDINATE2 *super;
  int iVar6;
  int iVar7;
  int iVar8;
  if (param_1 == 0) {
    Fatal("func_800169C4");
  }
  base = (GsCOORDINATE2 *)P(Mem_Alloc(0x6c));
  uVar2 = *(u16 *)P(param_1 + 4);
  iVar6 = param_1 + 8;
  iVar8 = 0;
  base[1].coord.m[2][2] = uVar2;
  puVar3 = Mem_Alloc((int)((u32)uVar2 << 0x10) >> 0xe);
  base[1].coord.t[0] = (s32)puVar3;
  if (0 < base[1].coord.m[2][2]) {
    iVar4 = 0;
    do {
      iVar7 = iVar6 + *(int *)P((iVar4 >> 0x10) * 0x10 + iVar6 + 0xc);
      pGVar5 = (GsCOORDINATE2 *)P(Mem_Alloc(0x74));
      if (iVar7 != 0) {
        GsMapModelingData((u32 *)P(iVar7 + 4));
        GsLinkObject4(P(iVar7 + 0xc),(GsDOBJ2 *)P(pGVar5[1].coord.m[2] + 2),0);
      }
      pGVar5[1].coord.t[0] = (s32)pGVar5;
      *(u32 *)P(pGVar5[1].coord.m[2] + 2) = 0;
      GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x80095BF8u),pGVar5);
      (pGVar5->coord).t[0] = 0;
      (pGVar5->coord).t[1] = 0;
      (pGVar5->coord).t[2] = 0;
      *(u16 *)P(&pGVar5[1].flg) = 0;
      *(u16 *)P((int)&pGVar5[1].flg + 2) = 0;
      pGVar5[1].coord.m[0][0] = 0;
      pGVar5[1].coord.m[1][1] = 0;
      pGVar5[1].coord.m[1][2] = 0;
      pGVar5[1].coord.m[2][0] = 0;
      RotMatrixYXZ((SVECTOR *)P(pGVar5 + 1),&pGVar5->coord);
      iVar8 = iVar8 + 1;
      pGVar5[1].coord.m[0][2] = -1;
      pGVar5->flg = 0;
      pGVar5[1].coord.m[1][0] = 0;
      *(u32 *)P((iVar4 >> 0x10) * 4 + base[1].coord.t[0]) = A(pGVar5);
      iVar4 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < (int)base[1].coord.m[2][2]);
  }
  if (param_2 == (GsCOORDINATE2 *)P(0x0)) {
    param_2 = (GsCOORDINATE2 *)P((u8 *)0x80095BF8u);
  }
  GsInitCoordinate2(param_2,base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  *(u16 *)P(&base[1].flg) = 0;
  *(u16 *)P((int)&base[1].flg + 2) = 0;
  base[1].coord.m[0][0] = 0;
  base[1].coord.m[1][1] = 0;
  base[1].coord.m[1][2] = 0;
  base[1].coord.m[2][0] = 0;
  RotMatrixYXZ((SVECTOR *)P(base + 1),&base->coord);
  iVar8 = 0;
  uVar2 = base[1].coord.m[2][2];
  sVar1 = base[1].coord.m[2][2];
  base->flg = 0;
  base[1].coord.m[0][2] = -1;
  base[1].coord.m[1][0] = 0;
  if (0 < sVar1) {
    iVar4 = 0;
    do {
      sVar1 = *(short *)P((iVar4 >> 0x10) * 0x10 + iVar6);
      pGVar5 = ((GsCOORDINATE2 *)P(*(u32 *)P((iVar4 >> 0x10) * 4 + base[1].coord.t[0])));
      if ((-1 < sVar1) && (iVar4 = 0, 0 < (int)((u32)uVar2 << 0x10))) {
        iVar7 = 0;
        do {
          iVar4 = iVar4 + 1;
          if (sVar1 == *(short *)P((iVar7 >> 0x10) * 0x10 + iVar6 + 2)) {
            super = ((GsCOORDINATE2 *)P(*(u32 *)P((iVar7 >> 0x10) * 4 + base[1].coord.t[0])));
            goto LAB_80016c10;
          }
          iVar7 = iVar4 * 0x10000;
        } while (iVar4 * 0x10000 >> 0x10 < (int)base[1].coord.m[2][2]);
      }
      super = base;
LAB_80016c10:
      GsInitCoordinate2(super,pGVar5);
      iVar4 = ((iVar8 << 0x10) >> 0xc) + iVar6;
      (pGVar5->coord).t[0] = (int)*(short *)P(iVar4 + 4);
      (pGVar5->coord).t[1] = (int)*(short *)P(iVar4 + 6);
      (pGVar5->coord).t[2] = (int)*(short *)P(iVar4 + 8);
      RotMatrixYXZ((SVECTOR *)P(pGVar5 + 1),&pGVar5->coord);
      iVar8 = iVar8 + 1;
      pGVar5->flg = 0;
      uVar2 = base[1].coord.m[2][2];
      iVar4 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < (int)base[1].coord.m[2][2]);
  }
  base[1].coord.m[0][1] = *(short *)P(*(int *)P(base[1].coord.t[0]) + 0x1c);
  return base;
}

/* PS1 0x80016EA4 */
void func_80016EA4(int param_1)
{
  short sVar1;
  u16 uVar2;
  GsCOORDINATE2 *base;
  u32 *puVar3;
  GsCOORDINATE2 *base_00;
  int iVar4;
  int iVar5;
  int iVar6;
  if (param_1 == 0) {
    Fatal("func_80016EA4");
  }
  base = (GsCOORDINATE2 *)P(Mem_Alloc(0x6c));
  iVar6 = 0;
  uVar2 = *(u16 *)P(param_1 + 100);
  base[1].coord.m[2][2] = uVar2;
  puVar3 = Mem_Alloc((int)((u32)uVar2 << 0x10) >> 0xe);
  base[1].coord.t[0] = (s32)puVar3;
  GsInitCoordinate2(((GsCOORDINATE2 *)P(*(u32 *)P(param_1 + 0x48))),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  *(u16 *)P(&base[1].flg) = 0;
  *(u16 *)P((int)&base[1].flg + 2) = 0;
  base[1].coord.m[0][0] = 0;
  base[1].coord.m[1][1] = 0;
  base[1].coord.m[1][2] = 0;
  base[1].coord.m[2][0] = 0;
  RotMatrixYXZ((SVECTOR *)P(base + 1),&base->coord);
  sVar1 = base[1].coord.m[2][2];
  base->flg = 0;
  base[1].coord.m[0][2] = -1;
  base[1].coord.m[1][0] = 0;
  if (0 < sVar1) {
    iVar4 = 0;
    do {
      iVar5 = *(int *)P((iVar4 >> 0xe) + *(int *)P(param_1 + 0x68));
      base_00 = (GsCOORDINATE2 *)P(Mem_Alloc(0x74));
      base_00[1].coord.t[0] = (s32)base_00;
      *(u32 *)P(base_00[1].coord.m[2] + 2) = 0;
      GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x80095BF8u),base_00);
      (base_00->coord).t[0] = 0;
      (base_00->coord).t[1] = 0;
      (base_00->coord).t[2] = 0;
      *(u16 *)P(&base_00[1].flg) = 0;
      *(u16 *)P((int)&base_00[1].flg + 2) = 0;
      base_00[1].coord.m[0][0] = 0;
      base_00[1].coord.m[1][1] = 0;
      base_00[1].coord.m[1][2] = 0;
      base_00[1].coord.m[2][0] = 0;
      RotMatrixYXZ((SVECTOR *)P(base_00 + 1),&base_00->coord);
      base_00->flg = 0;
      base_00[1].coord.m[0][2] = -1;
      base_00[1].coord.m[1][0] = 0;
      if (iVar5 != 0) {
        base_00[1].coord.t[1] = *(s32 *)P(iVar5 + 0x6c);
      }
      iVar6 = iVar6 + 1;
      *(u32 *)P((iVar4 >> 0xe) + base[1].coord.t[0]) = A(base_00);
      iVar4 = iVar6 * 0x10000;
    } while (iVar6 * 0x10000 >> 0x10 < (int)base[1].coord.m[2][2]);
  }
  base[1].coord.m[0][1] = *(short *)P(*(int *)P(base[1].coord.t[0]) + 0x1c);
  return;
}

/* PS1 0x80017048 */
GsCOORDINATE2 * func_80017048(u32 *param_1,u16 *param_2)
{
  u16 uVar1;
  u16 uVar2;
  s32 lVar3;
  u_short uVar4;
  GsCOORDINATE2 *base;
  GsCOORDINATE2 *pGVar5;
  GsCOORDINATE2 *pGVar6;
  u32 *puVar7;
  u32 *puVar8;
  u32 uVar9;
  u32 uVar10;
  u32 uVar11;
  u32 tp;
  base = (GsCOORDINATE2 *)P(Mem_Alloc(0x8c));
  if (param_1 == (u32 *)P(0x0)) {
    GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x80095BF8u),base);
    (base->coord).t[0] = 0;
    (base->coord).t[1] = 0;
    (base->coord).t[2] = 0;
    *(u16 *)P(&base[1].flg) = 0;
    *(u16 *)P((int)&base[1].flg + 2) = 0;
    base[1].coord.m[0][0] = 0;
    base[1].coord.m[1][1] = 0;
    base[1].coord.m[1][2] = 0;
    base[1].coord.m[2][0] = 0;
    RotMatrixYXZ((SVECTOR *)P(base + 1),&base->coord);
    base->flg = 0;
    base[1].coord.m[0][2] = -1;
    base[1].coord.m[1][0] = 0;
    *(u32 *)P(base[1].coord.m[2] + 2) = 0x1000;
    memset((u8 *)P(base[1].coord.t),'\0',0x24);
    base[1].coord.t[0] = 0;
    *(u8 *)P(base[1].workm.m[1] + 2) = 0x80;
    *(u8 *)P((int)base[1].workm.m[1] + 3) = 0x80;
    *(u8 *)P(base[1].workm.m[1] + 1) = 0x80;
    *(u16 *)P((u8 *)P(&base[1].workm) + 0x12) = 0x1000;
    base[1].workm.m[2][2] = 0x1000;
    if (param_2 != (u16 *)P(0x0)) {
      tp = *param_2 & 3;
      base[1].coord.t[0] = base[1].coord.t[0] | tp << 0x18;
      *(u16 *)P(base[1].coord.t + 2) = param_2[4] << (2 - tp & 0x1f);
      *(u16 *)P((int)base[1].coord.t + 10) = param_2[5];
      uVar4 = GetTPage(tp,0,(int)(short)param_2[2],(int)(short)param_2[3]);
      base[1].workm.m[0][0] = uVar4;
      uVar1 = *(u16 *)P((int)base[1].coord.t + 10);
      *(u8 *)P(base[1].workm.m[0] + 1) =
           (u8)((int)(short)param_2[2] << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
      *(char *)P((int)base[1].workm.m[0] + 3) = (char)param_2[3];
      base[1].workm.m[0][2] = param_2[8];
      uVar2 = param_2[9];
      lVar3 = base[1].coord.t[2];
      base[1].workm.m[2][1] = uVar1 >> 1;
      base[1].workm.m[2][0] = (u16)lVar3 >> 1;
      base[1].workm.m[1][0] = uVar2;
    }
  }
  else {
    pGVar6 = base;
    puVar8 = param_1;
    do {
      puVar7 = puVar8;
      pGVar5 = pGVar6;
      uVar9 = puVar7[1];
      uVar10 = puVar7[2];
      uVar11 = puVar7[3];
      pGVar5->flg = *puVar7;
      *(u32 *)P((pGVar5->coord).m[0]) = uVar9;
      *(u32 *)P((pGVar5->coord).m[0] + 2) = uVar10;
      *(u32 *)P((pGVar5->coord).m[1] + 1) = uVar11;
      puVar8 = puVar7 + 4;
      pGVar6 = (GsCOORDINATE2 *)P((pGVar5->coord).m + 2);
    } while (puVar8 != param_1 + 0x20);
    uVar9 = puVar7[5];
    uVar10 = puVar7[6];
    pGVar6->flg = *puVar8;
    *(u32 *)P((pGVar5->coord).m[2] + 2) = uVar9;
    (pGVar5->coord).t[0] = uVar10;
  }
  return base;
}

/* PS1 0x800173D4 */
GsBG * func_800173D4(u16 *param_1,short param_2,short param_3)
{
  u8 bVar1;
  u16 uVar2;
  u_short uVar3;
  GsBG *bg;
  u32 *puVar4;
  GsMAP *work;
  int iVar5;
  u32 uVar6;
  u32 tp;
  int iVar7;
  u16 uVar8;
  int iVar9;
  u8 *pbVar10;
  u16 local_50;
  if (param_1 == (u16 *)P(0x0)) {
    Fatal("func_800173D4");
  }
  bg = (GsBG *)P(Mem_Alloc(0x48));
  bg[1].scaley = -1;
  *(u16 *)P(&bg[1].rotate) = 0;
  memset((u8 *)P(bg),'\0',0x24);
  uVar8 = *param_1;
  *(u8 *)P((int)&bg[1].attribute + 1) = 0x10;
  bg->b = 0x80;
  bg->g = 0x80;
  bg->r = 0x80;
  bg->scaley = 0x1000;
  bg->scalex = 0x1000;
  bg->w = param_2;
  bg->h = param_3;
  bg->map = (GsMAP *)P(bg + 1);
  *(u8 *)P(&bg[1].attribute) = 0x10;
  tp = uVar8 & 3;
  *(short *)P((int)&bg[1].attribute + 2) = (short)((int)param_2 / 0x10);
  bg->attribute = tp << 0x18;
  bg->mx = param_2 >> 1;
  bg->my = param_3 >> 1;
  bg[1].x = (short)((int)param_3 / 0x10);
  iVar9 = ((int)param_2 / 0x10) * ((int)param_3 / 0x10) * 0x10000 >> 0x10;
  puVar4 = Mem_Alloc(iVar9 << 1);
  iVar7 = 0;
  *(u32 *)P(&bg[1].mx) = A(puVar4);
  *(u32 *)P(&bg[1].scrollx) = A(puVar4);
  if (0 < iVar9) {
    do {
      iVar5 = iVar7 + 1;
      *(u16 *)P(((iVar7 << 0x10) >> 0xf) + *(int *)P(&bg[1].mx)) = 0xffff;
      iVar7 = iVar5;
    } while (iVar5 * 0x10000 >> 0x10 < iVar9);
  }
  uVar6 = (u32)(u8)bg[1].attribute;
  iVar7 = (u32)param_1[4] << (2 - tp & 0x1f);
  if (uVar6 == 0) {
    trap(0x1c00);
  }
  if ((uVar6 == 0xffffffff) && (iVar7 == -0x80000000)) {
    trap(0x1800);
  }
  bVar1 = *(u8 *)P((int)&bg[1].attribute + 1);
  uVar8 = param_1[5] / (u16)bVar1;
  if (bVar1 == 0) {
    trap(0x1c00);
  }
  if ((bVar1 == 0xffffffff) && (param_1[5] == 0x80000000)) {
    trap(0x1800);
  }
  iVar7 = (int)(short)(iVar7 / (int)uVar6);
  local_50 = 0;
  puVar4 = Mem_Alloc(iVar7 * (short)uVar8 * 8);
  *(u32 *)P(&bg[1].r) = A(puVar4);
  *(u32 *)P(&bg[1].w) = A(puVar4);
  if (0 < (short)uVar8) {
    do {
      iVar9 = 0;
      if (0 < iVar7) {
        do {
          bVar1 = (u8)bg[1].attribute;
          uVar2 = param_1[2];
          iVar5 = (u32)param_1[3] +
                  (int)(short)local_50 * (u32)*(u8 *)P((int)&bg[1].attribute + 1);
          pbVar10 = (u8 *)P(*(int *)P(&bg[1].r) + ((short)local_50 * iVar7 + (int)(short)iVar9) * 8);
          pbVar10[1] = (u8)iVar5;
          *pbVar10 = (char)(1 << (8 - tp & 0x1f)) - 1U &
                     (char)((int)(short)uVar2 << (2 - tp & 0x1f)) + (char)iVar9 * bVar1;
          uVar3 = GetClut((int)(short)param_1[8],(int)(short)param_1[9]);
          *(u_short *)P(pbVar10 + 2) = uVar3;
          pbVar10[4] = 0;
          pbVar10[5] = 0;
          uVar3 = GetTPage(tp,0,(int)(((u32)uVar2 +
                                      (int)(short)iVar9 * ((int)(u32)bVar1 >> (2 - tp & 0x1f))) *
                                     0x10000) >> 0x10,iVar5 * 0x10000 >> 0x10);
          iVar9 = iVar9 + 1;
          *(u_short *)P(pbVar10 + 6) = uVar3;
        } while (iVar9 * 0x10000 >> 0x10 < iVar7);
      }
      local_50 = local_50 + 1;
    } while ((int)((u32)local_50 << 0x10) < (int)((u32)uVar8 << 0x10));
  }
  work = (GsMAP *)P(Mem_Alloc((int)(((*(u16 *)P((int)&bg[1].attribute + 2) + 1) *
                                      ((u16)bg[1].x + 2) * 0xc + 10) * 0x10000) >> 0xe));
  bg[1].map = work;
  GsInitFixBg16(bg,(u_long *)P(work));
  bg[1].scalex = 0;
  return bg;
}

/* PS1 0x800178A8 */
void func_800178A8(u32 *param_1)
{
  RotMatrix((SVECTOR *)P(param_1 + 0x14),(MATRIX *)P(param_1 + 1));
  *param_1 = 0;
  return;
}

/* PS1 0x800178D8 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
u8 * func_800178D8(GsCOORDINATE2 *param_1,short param_2,short param_3,short param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  GsGetLw(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  FRAME(SVECTOR, 32).vx = param_2;
  FRAME(SVECTOR, 32).vy = param_3;
  FRAME(SVECTOR, 32).vz = param_4;
  RotTrans(&FRAME(SVECTOR, 32),(VECTOR *)P((u8 *)0x80095BE8u),(s32 *)P(0x0));
  return ((u8 *)0x80095BE8u);
}

/* PS1 0x80017A78 */
GsCOORDINATE2 * func_80017A78(int param_1)
{
  GsCOORDINATE2 *base;
  base = (GsCOORDINATE2 *)P(Mem_Alloc(0x74));
  if (param_1 != 0) {
    GsMapModelingData((u32 *)P(param_1 + 4));
    GsLinkObject4(P(param_1 + 0xc),(GsDOBJ2 *)P(base[1].coord.m[2] + 2),0);
  }
  base[1].coord.t[0] = (s32)base;
  *(u32 *)P(base[1].coord.m[2] + 2) = 0;
  GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x80095BF8u),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  *(u16 *)P(&base[1].flg) = 0;
  *(u16 *)P((int)&base[1].flg + 2) = 0;
  base[1].coord.m[0][0] = 0;
  base[1].coord.m[1][1] = 0;
  base[1].coord.m[1][2] = 0;
  base[1].coord.m[2][0] = 0;
  RotMatrixYXZ((SVECTOR *)P(base + 1),&base->coord);
  base->flg = 0;
  base[1].coord.m[0][2] = -1;
  base[1].coord.m[1][0] = 0;
  return base;
}

/* PS1 0x80017B28 */
void func_80017B28(int param_1)
{
  if (param_1 != 0) {
    Mem_Free(P(param_1));
  }
  return;
}

/* PS1 0x80017B4C */
GsCOORDINATE2 * func_80017B4C(int param_1)
{
  GsCOORDINATE2 *base;
  base = (GsCOORDINATE2 *)P(Mem_Alloc(0x74));
  base[1].coord.t[0] = (s32)base;
  *(u32 *)P(base[1].coord.m[2] + 2) = 0;
  GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x80095BF8u),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  *(u16 *)P(&base[1].flg) = 0;
  *(u16 *)P((int)&base[1].flg + 2) = 0;
  base[1].coord.m[0][0] = 0;
  base[1].coord.m[1][1] = 0;
  base[1].coord.m[1][2] = 0;
  base[1].coord.m[2][0] = 0;
  RotMatrixYXZ((SVECTOR *)P(base + 1),&base->coord);
  base->flg = 0;
  base[1].coord.m[0][2] = -1;
  base[1].coord.m[1][0] = 0;
  if (param_1 != 0) {
    base[1].coord.t[1] = *(s32 *)P(param_1 + 0x6c);
  }
  return base;
}

/* PS1 0x80017BEC */
void func_80017BEC(int param_1)
{
  int iVar1;
  int iVar2;
  if (param_1 != 0) {
    iVar2 = 0;
    if (0 < *(short *)P(param_1 + 100)) {
      do {
        iVar1 = *(int *)P(iVar2 * 4 + *(int *)P(param_1 + 0x68));
        if (iVar1 != 0) {
          Mem_Free(P(iVar1));
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < *(short *)P(param_1 + 100));
    }
    Mem_Free(P(*(int *)P(param_1 + 0x68)));
    Mem_Free(P(param_1));
  }
  return;
}

/* PS1 0x80017C74 */
GsCOORDINATE2 * func_80017C74(int param_1)
{
  GsCOORDINATE2 *base;
  base = (GsCOORDINATE2 *)P(Mem_Alloc(0x60));
  if (param_1 != 0) {
    GsMapModelingData((u32 *)P(param_1 + 4));
    GsLinkObject4(P(param_1 + 0xc),(GsDOBJ2 *)P(base + 1),0);
  }
  *(u32 *)P(base[1].coord.m[0]) = A(base);
  base[1].flg = 0;
  GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x80095BF8u),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  RotMatrixYXZ((SVECTOR *)P((u32 *)0x80095350u),&base->coord);
  base->flg = 0;
  return base;
}

/* PS1 0x80017D04 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_80017D04(GsCOORDINATE2 *param_1)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  GsGetLs(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  func_8005B3A0((int)(param_1 + 1),(*(int *)0x80095B08u),0);
  return 1;
}

/* PS1 0x80017D48 */
void func_80017D48(int param_1)
{
  if (param_1 != 0) {
    Mem_Free(P(param_1));
  }
  return;
}

/* PS1 0x80017D6C */
GsCOORDINATE2 * func_80017D6C(int param_1)
{
  GsCOORDINATE2 *base;
  base = (GsCOORDINATE2 *)P(Mem_Alloc(0x60));
  *(u32 *)P(base[1].coord.m[0]) = A(base);
  base[1].flg = 0;
  GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x80095BF8u),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  RotMatrixYXZ((SVECTOR *)P((u32 *)0x80095350u),&base->coord);
  base->flg = 0;
  if (param_1 != 0) {
    *(u32 *)P(base[1].coord.m[0] + 2) = *(u32 *)P(param_1 + 0x58);
  }
  return base;
}

/* PS1 0x80017DEC */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80017DEC(u32 *param_1,short param_2)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  puVar1 = (u8 *)P((int)&FRAME(SVECTOR, 0).vy + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x80095350u) >> ((((3 - uVar2) * 8)) & 31);
  puVar1 = (u8 *)P((int)&FRAME(SVECTOR, 0).pad + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x80095354u) >> ((((3 - uVar2) * 8)) & 31);
  (*(u32 *)P((u8 *)P(&FRAME(SVECTOR, 0)) + 4)) = (*(u32 *)0x80095354u);
  FRAME(SVECTOR, 0).vx = (short)(*(u32 *)0x80095350u);
  FRAME(SVECTOR, 0).vy = param_2;
  RotMatrixYXZ(&FRAME(SVECTOR, 0),(MATRIX *)P(param_1 + 1));
  *param_1 = 0;
  return;
}

/* PS1 0x80017E48 */
int func_80017E48(GsBG *param_1)
{
  int bVar1;
  bVar1 = (param_1[1].rotate & 1) == 0;
  if (bVar1) {
    GsSortFixBg16(param_1,(u_long *)P(param_1[1].map),((GsOT *)P(P(*(u32 *)0x80095B08u))),param_1[1].scalex);
  }
  return bVar1;
}

/* PS1 0x80017E8C */
void func_80017E8C(int param_1)
{
  if (param_1 != 0) {
    Mem_Free(P(*(int *)P(param_1 + 0x34)));
    Mem_Free(P(*(int *)P(param_1 + 0x38)));
    Mem_Free(P(*(int *)P(param_1 + 0x3c)));
    Mem_Free(P(param_1));
  }
  return;
}

/* PS1 0x80017EDC */
void func_80017EDC(int param_1)
{
  func_80017F34(param_1);
  Mem_Free(P(param_1));
  return;
}

/* PS1 0x80017F08 */
void func_80017F08(int param_1)
{
  func_80017FE4(param_1);
  Mem_Free(P(param_1));
  return;
}

/* PS1 0x80017F34 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80017F34(int param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  GsIMAGE local_28;
  if (param_1 == 0) {
    Fatal("func_80017F34");
  }
  GsGetTimInfo((u32 *)P(param_1 + 4),&local_28);
  FRAME(RECT, 0).x = local_28.px;
  FRAME(RECT, 0).y = local_28.py;
  FRAME(RECT, 0).w = local_28.pw;
  FRAME(RECT, 0).h = local_28.ph;
  LoadImage(&FRAME(RECT, 0),local_28.pixel);
  if ((local_28.pmode >> 3 & 1) != 0) {
    FRAME(RECT, 0).x = local_28.cx;
    FRAME(RECT, 0).y = local_28.cy;
    FRAME(RECT, 0).w = local_28.cw;
    FRAME(RECT, 0).h = local_28.ch;
    LoadImage(&FRAME(RECT, 0),local_28.clut);
  }
  DrawSync(0);
  return;
}

/* PS1 0x80017FE4 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80017FE4(int param_1)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  int *piVar2;
  int iVar3;
  GsIMAGE local_38;
  if (param_1 == 0) {
    Fatal("func_80017FE4");
  }
  sVar1 = *(short *)P(param_1 + 4);
  iVar3 = 0;
  piVar2 = (int *)P(param_1 + 8);
  if (0 < sVar1) {
    do {
      GsGetTimInfo((u32 *)P(param_1 + 8 + *piVar2 + 4),&local_38);
      FRAME(RECT, 0).x = local_38.px;
      FRAME(RECT, 0).y = local_38.py;
      FRAME(RECT, 0).w = local_38.pw;
      FRAME(RECT, 0).h = local_38.ph;
      LoadImage(&FRAME(RECT, 0),local_38.pixel);
      if ((local_38.pmode >> 3 & 1) != 0) {
        FRAME(RECT, 0).x = local_38.cx;
        FRAME(RECT, 0).y = local_38.cy;
        FRAME(RECT, 0).w = local_38.cw;
        FRAME(RECT, 0).h = local_38.ch;
        LoadImage(&FRAME(RECT, 0),local_38.clut);
      }
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar3 * 0x10000 >> 0x10 < (int)sVar1);
  }
  DrawSync(0);
  return;
}

