/* SLUS_007.06 0x80014000-0x80016000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/slus_globals.h"

/* PS1 0x800140DC */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 slus_800140DC(GsCOORDINATE2 *param_1,int param_2)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  s32 lVar2;
  int iVar3;
  int iVar4;
  GsCOORDINATE2 *m;
  if ((*(short *)0x8004C29Cu) == 1) {
    return 1;
  }
  if (param_2 < 0) goto LAB_800141f4;
  GsGetLs(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  uVar1 = param_1[1].coord.m[1][0];
  if ((uVar1 & 1) == 0) {
    if ((uVar1 & 2) == 0) {
      lVar2 = RotTransPers((SVECTOR *)P(param_1[1].coord.m[1] + 1),(s32 *)P(&FRAME(short, 40)),(s32 *)P(0x0),
                           (s32 *)P(0x0));
      if (((uVar1 & 4) == 0) || (lVar2 >> 2 != 0)) {
        if ((uVar1 & 8) == 0) {
LAB_800141ac:
          if (((uVar1 & 0x10) == 0) || (lVar2 >> 2 < 0x4e3)) goto LAB_800141bc;
        }
        else {
          iVar3 = (int)FRAME(short, 40);
          if (iVar3 < 0) {
            iVar3 = -iVar3;
          }
          if (iVar3 < 0xf1) {
            iVar3 = (int)FRAME(short, 42);
            if (iVar3 < 0) {
              iVar3 = -iVar3;
            }
            if (iVar3 < 0xb5) goto LAB_800141ac;
          }
        }
      }
      goto LAB_800141e8;
    }
LAB_800141bc:
    lVar2 = RotTransPers((SVECTOR *)P(0x8004c290),(s32 *)P(0x0),(s32 *)P(0x0),(s32 *)P(0x0));
    iVar3 = (lVar2 >> 2) + param_2;
    if (0x4e2 < lVar2 >> 2) goto LAB_800141e8;
  }
  else {
LAB_800141e8:
    iVar3 = param_2 + -1;
  }
  if (iVar3 < 0) {
    return 0;
  }
LAB_800141f4:
  iVar3 = 0;
  if (0 < param_1[1].coord.m[2][2]) {
    iVar4 = 0;
    do {
      m = ((GsCOORDINATE2 *)P(*(u32 *)P((iVar4 >> 0xe) + param_1[1].coord.t[0])));
      if ((m[1].coord.m[1][0] & 1U) == 0) {
        GsGetLs(m,&FRAME(MATRIX, 0));
        GsSetLsMatrix(&FRAME(MATRIX, 0));
        GsSortObject4((GsDOBJ2 *)P(m[1].coord.m[2] + 2),((GsOT *)P(P(*(u32 *)0x8004C330u))),2,(u_long *)P(SPAD(0x1F800000u)));
      }
      iVar3 = iVar3 + 1;
      iVar4 = iVar3 * 0x10000;
    } while (iVar3 * 0x10000 >> 0x10 < (int)param_1[1].coord.m[2][2]);
  }
  return 1;
}

/* PS1 0x80014298 */
void slus_80014298(int param_1)
{
  int iVar1;
  int iVar2;
  if (param_1 != 0) {
    iVar2 = 0;
    if (0 < *(short *)P(param_1 + 100)) {
      do {
        iVar1 = *(int *)P(iVar2 * 4 + *(int *)P(param_1 + 0x68));
        if (iVar1 != 0) {
          slus_80013174(iVar1);
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < *(short *)P(param_1 + 100));
    }
    slus_80013174(*(int *)P(param_1 + 0x68));
    slus_80013174(param_1);
  }
  return;
}

/* PS1 0x80014324 */
void slus_80014324(int param_1)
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
    slus_80013598(((u8 *)0x80011080u));
  }
  base = (GsCOORDINATE2 *)P(slus_80012D48(0x6c));
  iVar6 = 0;
  uVar2 = *(u16 *)P(param_1 + 100);
  base[1].coord.m[2][2] = uVar2;
  puVar3 = slus_80012D48((int)((u32)uVar2 << 0x10) >> 0xe);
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
      base_00 = (GsCOORDINATE2 *)P(slus_80012D48(0x74));
      base_00[1].coord.t[0] = (s32)base_00;
      *(u32 *)P(base_00[1].coord.m[2] + 2) = 0;
      GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x8004C378u),base_00);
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

/* PS1 0x800144CC */
void slus_800144CC(int param_1)
{
  GsCOORDINATE2 *base;
  base = (GsCOORDINATE2 *)P(slus_80012D48(0x60));
  if (param_1 != 0) {
    GsMapModelingData((u32 *)P(param_1 + 4));
    GsLinkObject4(P(param_1 + 0xc),(GsDOBJ2 *)P(base + 1),0);
  }
  *(u32 *)P(base[1].coord.m[0]) = A(base);
  base[1].flg = 0;
  GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x8004C378u),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  RotMatrixYXZ((SVECTOR *)P(0x8004c290),&base->coord);
  base->flg = 0;
  return;
}

/* PS1 0x80014560 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 slus_80014560(GsCOORDINATE2 *param_1)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  GsGetLs(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  GsSortObject4((GsDOBJ2 *)P(param_1 + 1),((GsOT *)P(P(*(u32 *)0x8004C330u))),2,(u_long *)P(SPAD(0x1F800000u)));
  return 1;
}

/* PS1 0x800145AC */
void slus_800145AC(int param_1)
{
  if (param_1 != 0) {
    slus_80013174(param_1);
  }
  return;
}

/* PS1 0x800145D0 */
GsCOORDINATE2 * slus_800145D0(int param_1)
{
  GsCOORDINATE2 *base;
  base = (GsCOORDINATE2 *)P(slus_80012D48(0x60));
  *(u32 *)P(base[1].coord.m[0]) = A(base);
  base[1].flg = 0;
  GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x8004C378u),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  RotMatrixYXZ((SVECTOR *)P(0x8004c290),&base->coord);
  base->flg = 0;
  if (param_1 != 0) {
    *(u32 *)P(base[1].coord.m[0] + 2) = *(u32 *)P(param_1 + 0x58);
  }
  return base;
}

/* PS1 0x80014654 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void slus_80014654(u32 *param_1,short param_2)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  puVar1 = (u8 *)P((int)&FRAME(SVECTOR, 0).vy + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x8004C290u) >> ((((3 - uVar2) * 8)) & 31);
  puVar1 = (u8 *)P((int)&FRAME(SVECTOR, 0).pad + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x8004C294u) >> ((((3 - uVar2) * 8)) & 31);
  (*(u32 *)P((u8 *)P(&FRAME(SVECTOR, 0)) + 4)) = (*(u32 *)0x8004C294u);
  FRAME(SVECTOR, 0).vx = (short)(*(u32 *)0x8004C290u);
  FRAME(SVECTOR, 0).vy = param_2;
  RotMatrixYXZ(&FRAME(SVECTOR, 0),(MATRIX *)P(param_1 + 1));
  *param_1 = 0;
  return;
}

/* PS1 0x800146B4 */
GsCOORDINATE2 * slus_800146B4(u32 *param_1,u16 *param_2)
{
  u16 uVar1;
  u16 uVar2;
  s32 lVar3;
  u_short uVar4;
  GsCOORDINATE2 *base;
  u32 uVar5;
  u32 uVar6;
  u32 uVar7;
  u32 *puVar8;
  u32 *puVar9;
  GsCOORDINATE2 *pGVar10;
  GsCOORDINATE2 *pGVar11;
  u32 tp;
  base = (GsCOORDINATE2 *)P(slus_80012D48(0x8c));
  if (param_1 == (u32 *)P(0x0)) {
    GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x8004C378u),base);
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
    puVar9 = param_1;
    pGVar11 = base;
    do {
      pGVar10 = pGVar11;
      puVar8 = puVar9;
      uVar5 = puVar8[1];
      uVar6 = puVar8[2];
      uVar7 = puVar8[3];
      pGVar10->flg = *puVar8;
      *(u32 *)P((pGVar10->coord).m[0]) = uVar5;
      *(u32 *)P((pGVar10->coord).m[0] + 2) = uVar6;
      *(u32 *)P((pGVar10->coord).m[1] + 1) = uVar7;
      puVar9 = puVar8 + 4;
      pGVar11 = (GsCOORDINATE2 *)P((pGVar10->coord).m + 2);
    } while (puVar9 != param_1 + 0x20);
    uVar5 = puVar8[5];
    uVar6 = puVar8[6];
    pGVar11->flg = *puVar9;
    *(u32 *)P((pGVar10->coord).m[2] + 2) = uVar5;
    (pGVar10->coord).t[0] = uVar6;
  }
  return base;
}

/* PS1 0x8001488C */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 slus_8001488C(GsCOORDINATE2 *param_1)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  GsOT *ot;
  short sVar2;
  s32 lVar3;
  int iVar4;
  int iVar5;
  u32 uVar6;
  GsGetLs(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  uVar1 = param_1[1].coord.m[1][0];
  if ((uVar1 & 1) == 0) {
    if ((uVar1 & 2) == 0) {
      lVar3 = RotTransPers((SVECTOR *)P(param_1[1].coord.m[1] + 1),(s32 *)P(&FRAME(short, 32)),(s32 *)P(0x0),
                           (s32 *)P(0x0));
      if (((uVar1 & 4) == 0) || (lVar3 >> 2 != 0)) {
        if ((uVar1 & 8) == 0) {
LAB_80014944:
          if (((uVar1 & 0x10) == 0) || (lVar3 >> 2 < 0x4e3)) goto LAB_80014954;
        }
        else {
          iVar4 = (int)FRAME(short, 32);
          if (iVar4 < 0) {
            iVar4 = -iVar4;
          }
          if (iVar4 < 0xf1) {
            iVar4 = (int)FRAME(short, 34);
            if (iVar4 < 0) {
              iVar4 = -iVar4;
            }
            if (iVar4 < 0xb5) goto LAB_80014944;
          }
        }
      }
    }
    else {
LAB_80014954:
      lVar3 = RotTransPers((SVECTOR *)P(0x8004c290),param_1[1].coord.t + 1,(s32 *)P(0x0),(s32 *)P(0x0));
      iVar4 = (lVar3 >> 2) + -5;
      if (lVar3 >> 2 < 0x4e3) goto LAB_80014988;
    }
  }
  iVar4 = -6;
LAB_80014988:
  ot = ((GsOT *)P(P(*(u32 *)0x8004C330u)));
  if (iVar4 < 1) {
    uVar6 = 0;
  }
  else {
    iVar5 = (*(int *)P(param_1[1].coord.m[2] + 2) >> 2) * 300;
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && (iVar5 == -0x80000000)) {
      trap(0x1800);
    }
    sVar2 = (short)(iVar5 / iVar4);
    *(short *)P((u8 *)P(&param_1[1].workm) + 0x12) = sVar2;
    param_1[1].workm.m[2][2] = sVar2;
    GsSortSprite((GsSPRITE *)P(param_1[1].coord.t),ot,(u16)iVar4);
    uVar6 = 1;
  }
  return uVar6;
}

/* PS1 0x80014A18 */
GsBG * slus_80014A18(u16 *param_1,short param_2,short param_3)
{
  u8 bVar1;
  u16 uVar2;
  u_short uVar3;
  GsBG *bg;
  u32 uVar4;
  u32 *puVar5;
  GsMAP *work;
  int iVar6;
  u32 uVar7;
  u16 uVar8;
  int iVar9;
  u8 *pbVar10;
  int iVar11;
  u16 uStack_50;
  if (param_1 == (u16 *)P(0x0)) {
    slus_80013598(((u8 *)0x800110A0u));
  }
  bg = (GsBG *)P(slus_80012D48(0x48));
  bg[1].scaley = -1;
  *(u16 *)P(&bg[1].rotate) = 0;
  memset((u8 *)P(bg),'\0',0x24);
  uVar8 = *param_1;
  *(u8 *)P((int)&bg[1].attribute + 1) = 0x10;
  uVar4 = (u32)*(u8 *)P((int)&bg[1].attribute + 1);
  iVar11 = (int)param_3 / (int)uVar4;
  if (uVar4 == 0) {
    trap(0x1c00);
  }
  if ((uVar4 == 0xffffffff) && (param_3 == -0x80000000)) {
    trap(0x1800);
  }
  bg->w = param_2;
  bg->h = param_3;
  *(u8 *)P(&bg[1].attribute) = 0x10;
  bg->b = 0x80;
  bg->g = 0x80;
  bg->r = 0x80;
  bg->scaley = 0x1000;
  bg->scalex = 0x1000;
  uVar4 = uVar8 & 3;
  bg->map = (GsMAP *)P(bg + 1);
  *(short *)P((int)&bg[1].attribute + 2) = (short)((int)param_2 / 0x10);
  bg->mx = param_2 >> 1;
  bg->attribute = uVar4 << 0x18;
  bg->my = param_3 >> 1;
  bg[1].x = (short)iVar11;
  iVar9 = ((int)param_2 / 0x10) * iVar11 * 0x10000 >> 0x10;
  puVar5 = slus_80012D48(iVar9 << 1);
  iVar11 = 0;
  *(u32 *)P(&bg[1].mx) = A(puVar5);
  *(u32 *)P(&bg[1].scrollx) = A(puVar5);
  if (0 < iVar9) {
    do {
      iVar6 = iVar11 + 1;
      *(u16 *)P(((iVar11 << 0x10) >> 0xf) + *(int *)P(&bg[1].mx)) = 0xffff;
      iVar11 = iVar6;
    } while (iVar6 * 0x10000 >> 0x10 < iVar9);
  }
  uVar7 = (u32)(u8)bg[1].attribute;
  iVar11 = (u32)param_1[4] << (2 - uVar4 & 0x1f);
  if (uVar7 == 0) {
    trap(0x1c00);
  }
  if ((uVar7 == 0xffffffff) && (iVar11 == -0x80000000)) {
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
  iVar11 = (int)(short)(iVar11 / (int)uVar7);
  uStack_50 = 0;
  puVar5 = slus_80012D48(iVar11 * (short)uVar8 * 8);
  *(u32 *)P(&bg[1].r) = A(puVar5);
  *(u32 *)P(&bg[1].w) = A(puVar5);
  if (0 < (short)uVar8) {
    do {
      iVar9 = 0;
      if (0 < iVar11) {
        do {
          bVar1 = (u8)bg[1].attribute;
          uVar2 = param_1[2];
          iVar6 = (u32)param_1[3] +
                  (int)(short)uStack_50 * (u32)*(u8 *)P((int)&bg[1].attribute + 1);
          pbVar10 = (u8 *)P(*(int *)P(&bg[1].r) + ((short)uStack_50 * iVar11 + (int)(short)iVar9) * 8)
          ;
          pbVar10[1] = (u8)iVar6;
          *pbVar10 = (char)(1 << (8 - uVar4 & 0x1f)) - 1U &
                     (char)((int)(short)uVar2 << (2 - uVar4 & 0x1f)) + (char)iVar9 * bVar1;
          uVar3 = GetClut((int)(short)param_1[8],(int)(short)param_1[9]);
          *(u_short *)P(pbVar10 + 2) = uVar3;
          pbVar10[4] = 0;
          pbVar10[5] = 0;
          uVar3 = GetTPage(uVar4,0,(int)(((u32)uVar2 +
                                         (int)(short)iVar9 *
                                         ((int)(u32)bVar1 >> (2 - uVar4 & 0x1f))) * 0x10000) >>
                                   0x10,iVar6 * 0x10000 >> 0x10);
          iVar9 = iVar9 + 1;
          *(u_short *)P(pbVar10 + 6) = uVar3;
        } while (iVar9 * 0x10000 >> 0x10 < iVar11);
      }
      uStack_50 = uStack_50 + 1;
    } while ((int)((u32)uStack_50 << 0x10) < (int)((u32)uVar8 << 0x10));
  }
  work = (GsMAP *)P(slus_80012D48((int)(((*(u16 *)P((int)&bg[1].attribute + 2) + 1) *
                                      ((u16)bg[1].x + 2) * 0xc + 10) * 0x10000) >> 0xe));
  bg[1].map = work;
  GsInitFixBg16(bg,(u_long *)P(work));
  bg[1].scalex = 0;
  return bg;
}

/* PS1 0x80014E4C */
int slus_80014E4C(GsBG *param_1)
{
  int bVar1;
  bVar1 = (param_1[1].rotate & 1) == 0;
  if (bVar1) {
    GsSortFixBg16(param_1,(u_long *)P(param_1[1].map),((GsOT *)P(P(*(u32 *)0x8004C330u))),param_1[1].scalex);
  }
  return bVar1;
}

/* PS1 0x80014E90 */
void slus_80014E90(int param_1)
{
  if (param_1 != 0) {
    slus_80013174(*(int *)P(param_1 + 0x34));
    slus_80013174(*(int *)P(param_1 + 0x38));
    slus_80013174(*(int *)P(param_1 + 0x3c));
    slus_80013174(param_1);
  }
  return;
}

/* PS1 0x80014EE4 */
void slus_80014EE4(int param_1)
{
  slus_80014F44(param_1);
  slus_80013174(param_1);
  return;
}

/* PS1 0x80014F14 */
void slus_80014F14(int param_1)
{
  slus_80014FF8(param_1);
  slus_80013174(param_1);
  return;
}

/* PS1 0x80014F44 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void slus_80014F44(int param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  GsIMAGE GStack_28;
  if (param_1 == 0) {
    slus_80013598(((u8 *)0x800110BCu));
  }
  GsGetTimInfo((u32 *)P(param_1 + 4),&GStack_28);
  FRAME(RECT, 0).x = GStack_28.px;
  FRAME(RECT, 0).y = GStack_28.py;
  FRAME(RECT, 0).w = GStack_28.pw;
  FRAME(RECT, 0).h = GStack_28.ph;
  LoadImage(&FRAME(RECT, 0),GStack_28.pixel);
  if ((GStack_28.pmode >> 3 & 1) != 0) {
    FRAME(RECT, 0).x = GStack_28.cx;
    FRAME(RECT, 0).y = GStack_28.cy;
    FRAME(RECT, 0).w = GStack_28.cw;
    FRAME(RECT, 0).h = GStack_28.ch;
    LoadImage(&FRAME(RECT, 0),GStack_28.clut);
  }
  DrawSync(0);
  return;
}

/* PS1 0x80014FF8 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void slus_80014FF8(int param_1)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  int *piVar2;
  int iVar3;
  GsIMAGE GStack_38;
  if (param_1 == 0) {
    slus_80013598(((u8 *)0x800110CCu));
  }
  sVar1 = *(short *)P(param_1 + 4);
  iVar3 = 0;
  piVar2 = (int *)P(param_1 + 8);
  if (0 < sVar1) {
    do {
      GsGetTimInfo((u32 *)P(param_1 + 8 + *piVar2 + 4),&GStack_38);
      FRAME(RECT, 0).x = GStack_38.px;
      FRAME(RECT, 0).y = GStack_38.py;
      FRAME(RECT, 0).w = GStack_38.pw;
      FRAME(RECT, 0).h = GStack_38.ph;
      LoadImage(&FRAME(RECT, 0),GStack_38.pixel);
      if ((GStack_38.pmode >> 3 & 1) != 0) {
        FRAME(RECT, 0).x = GStack_38.cx;
        FRAME(RECT, 0).y = GStack_38.cy;
        FRAME(RECT, 0).w = GStack_38.cw;
        FRAME(RECT, 0).h = GStack_38.ch;
        LoadImage(&FRAME(RECT, 0),GStack_38.clut);
      }
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar3 * 0x10000 >> 0x10 < (int)sVar1);
  }
  DrawSync(0);
  return;
}

/* PS1 0x80015110 */
u32 slus_80015110(int param_1,GsIMAGE *param_2)
{
  GsGetTimInfo((u32 *)P(param_1 + 4),param_2);
  return 1;
}

/* PS1 0x80015130 */
u32 slus_80015130(int param_1,GsIMAGE *param_2,int param_3)
{
  u32 uVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  if ((param_3 < 0) || (piVar4 = (int *)P(param_1 + 8), *(int *)P(param_1 + 4) <= param_3)) {
    uVar1 = 0;
  }
  else {
    iVar2 = 0;
    piVar3 = piVar4;
    if (0 < param_3) {
      do {
        iVar2 = iVar2 + 1;
        piVar3 = piVar3 + 1;
      } while (iVar2 * 0x10000 >> 0x10 < param_3);
    }
    GsGetTimInfo((u32 *)P((int)piVar4 + *piVar3 + 4),param_2);
    uVar1 = 1;
  }
  return uVar1;
}

/* PS1 0x800151AC */
void slus_800151AC(u32 param_1)
{
  u32 uVar1;
  int iVar2;
  u32 uVar3;
  uVar3 = param_1 & 3;
  (*(u32 *)0x8004C2A8u) = 0;
  (*(u32 *)0x8004C2A4u) = param_1;
  if (uVar3 == 1) {
    PCinit();
    iVar2 = strncmp(((u32 *)0x807F0000u),((char *)0x800110E0u /* "ACQUREMEMORYDISK" */),0x10);
    if (iVar2 != 0) {
      slus_80012C60((int *)P(0x0),0);
      (*(s32 *)0x807F0000u) = (*(u32 *)0x800110E0u);
      (*(s32 *)0x807F0004u) = (*(u32 *)0x800110E4u);
      (*(s32 *)0x807F0008u) = (*(u32 *)0x800110E8u);
      (*(s32 *)0x807F000Cu) = (*(u32 *)0x800110ECu);
      (*(u32 *)0x8004C2A4u) = (*(u32 *)0x8004C2A4u) | 9;
    }
    uVar1 = (*(u32 *)0x8004C288u);
    if (((*(u32 *)0x8004C2A4u) & 9) != 0) {
      slus_80012C60((int *)P(0x80200000),0x5f0000);
      slus_80013120(0x8000,'\0');
    }
    (*(u32 *)0x8004C334u) = 0x80200008;
    (*(u32 *)0x8004C288u) = uVar1;
  }
  else if (uVar3 < 2) {
    if (uVar3 == 0) {
      PCinit();
    }
  }
  else if (uVar3 == 2) {
    CdInit();
    slus_80019554();
    slus_80018C54((int *)P((u8 *)0x80070478u),((char *)0x800110F4u /* "TENCHU\\DATA" */));
  }
  return;
}

/* PS1 0x8001530C */
void slus_8001530C(void)
{
  u16 *puVar1;
  puVar1 = (u16 *)P(slus_80015C34(0x2c));
  slus_8001601C(puVar1,-0x7ff8fb68,0xd6,0xd9);
  (*(u32 *)0x8004C2B8u) = 0;
  return;
}

/* PS1 0x80015348 */
void slus_80015348(void)
{
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  u_short uVar9;
  u_char uVar10;
  u_char uVar11;
  u_char uVar12;
  u_char uVar13;
  u_char uVar14;
  u_char uVar15;
  DRAWENV *pDVar16;
  DRAWENV *pDVar17;
  u32 uVar18;
  DRAWENV *pDVar19;
  DRAWENV *pDVar20;
  DISPENV DStack_e0;
  DRAWENV DStack_c8;
  DRAWENV DStack_68;
  (*(u8 *)0x8007049Cu) = (char)(*(char *)0x8004C2B8u) + 8;
  (*(char *)0x8004C2B8u) = (u32)(*(u8 *)0x8007049Cu);
  (*(char *)0x8007049Eu) = -1 - (*(u8 *)0x8007049Cu);
  (*(u8 *)0x8007049Du) = (*(u8 *)0x8007049Cu);
  (*(u8 *)0x800704A8u) = (*(u8 *)0x8007049Cu);
  (*(char *)0x800704A9u) = (*(char *)0x8007049Eu);
  (*(u8 *)0x800704AAu) = (*(u8 *)0x8007049Cu);
  (*(char *)0x800704B4u) = (*(char *)0x8007049Eu);
  (*(u8 *)0x800704B5u) = (*(u8 *)0x8007049Cu);
  (*(u8 *)0x800704B6u) = (*(u8 *)0x8007049Cu);
  (*(u8 *)0x800704C0u) = (*(u8 *)0x8007049Cu);
  (*(u8 *)0x800704C1u) = (*(u8 *)0x8007049Cu);
  (*(u8 *)0x800704C2u) = (*(u8 *)0x8007049Cu);
  GetDrawEnv(&DStack_c8);
  GetDispEnv(&DStack_e0);
  pDVar16 = &DStack_c8;
  pDVar17 = &DStack_68;
  do {
    pDVar20 = pDVar17;
    pDVar19 = pDVar16;
    sVar4 = (pDVar19->clip).y;
    sVar5 = (pDVar19->clip).w;
    sVar6 = (pDVar19->clip).h;
    uVar18 = *(u32 *)P(pDVar19->ofs);
    sVar7 = (pDVar19->tw).x;
    sVar8 = (pDVar19->tw).y;
    (pDVar20->clip).x = (pDVar19->clip).x;
    (pDVar20->clip).y = sVar4;
    (pDVar20->clip).w = sVar5;
    (pDVar20->clip).h = sVar6;
    *(u32 *)P(pDVar20->ofs) = uVar18;
    (pDVar20->tw).x = sVar7;
    (pDVar20->tw).y = sVar8;
    pDVar16 = (DRAWENV *)P(&(pDVar19->tw).w);
    pDVar17 = (DRAWENV *)P(&(pDVar20->tw).w);
  } while (pDVar16 != (DRAWENV *)P(DStack_c8.dr_env.code + 0xc));
  sVar4 = (pDVar19->tw).h;
  uVar9 = pDVar19->tpage;
  uVar10 = pDVar19->dtd;
  uVar11 = pDVar19->dfe;
  uVar12 = pDVar19->isbg;
  uVar13 = pDVar19->r0;
  uVar14 = pDVar19->g0;
  uVar15 = pDVar19->b0;
  (pDVar20->tw).w = (pDVar19->tw).w;
  (pDVar20->tw).h = sVar4;
  pDVar20->tpage = uVar9;
  pDVar20->dtd = uVar10;
  pDVar20->dfe = uVar11;
  pDVar20->isbg = uVar12;
  pDVar20->r0 = uVar13;
  pDVar20->g0 = uVar14;
  pDVar20->b0 = uVar15;
  puVar1 = (u8 *)P((int)&DStack_68.clip.y + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 0)) >> ((((3 - uVar2) * 8)) & 31);
  DStack_68.clip.x = DStack_e0.disp.x;
  DStack_68.clip.y = DStack_e0.disp.y;
  puVar1 = (u8 *)P((int)&DStack_68.clip.h + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 4)) >> ((((3 - uVar2) * 8)) & 31);
  DStack_68.clip.w = DStack_e0.disp.w;
  DStack_68.clip.h = DStack_e0.disp.h;
  DStack_68.ofs[0] = DStack_e0.disp.x;
  DStack_68.ofs[1] = DStack_e0.disp.y;
  PutDrawEnv(&DStack_68);
  DrawPrim((void *)P(0x80070498));
  PutDrawEnv(&DStack_c8);
  return;
}

/* PS1 0x8001545C */
void slus_8001545C(void)
{
  u32 f;   /* code address */
  if ((*(int *)0x8004C2B8u) < 0) {
    f = NULL;
  }
  else {
    (*(int *)0x8004C2B8u) = 0;
    f = ADDR_slus_80015348;
  }
  VSyncCallback(PSX_CB(f));
  return;
}

/* PS1 0x80015498 */
void slus_80015498(void)
{
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  u_short uVar9;
  u_char uVar10;
  u_char uVar11;
  u_char uVar12;
  u_char uVar13;
  u_char uVar14;
  u_char uVar15;
  DRAWENV *pDVar16;
  DRAWENV *pDVar17;
  u32 uVar18;
  DRAWENV *pDVar19;
  DRAWENV *pDVar20;
  DISPENV DStack_e0;
  DRAWENV DStack_c8;
  DRAWENV DStack_68;
  VSyncCallback(NULL);
  if (-1 < (*(int *)0x8004C2B8u)) {
    (*(u8 *)0x8007049Cu) = 0;
    (*(u8 *)0x8007049Du) = 0;
    (*(u8 *)0x8007049Eu) = 0;
    (*(u8 *)0x800704A8u) = 0;
    (*(u8 *)0x800704A9u) = 0;
    (*(u8 *)0x800704AAu) = 0;
    (*(u8 *)0x800704B4u) = 0;
    (*(u8 *)0x800704B5u) = 0;
    (*(u8 *)0x800704B6u) = 0;
    (*(u8 *)0x800704C0u) = 0;
    (*(u8 *)0x800704C1u) = 0;
    (*(u8 *)0x800704C2u) = 0;
    GetDrawEnv(&DStack_c8);
    GetDispEnv(&DStack_e0);
    pDVar16 = &DStack_c8;
    pDVar17 = &DStack_68;
    do {
      pDVar20 = pDVar17;
      pDVar19 = pDVar16;
      sVar4 = (pDVar19->clip).y;
      sVar5 = (pDVar19->clip).w;
      sVar6 = (pDVar19->clip).h;
      uVar18 = *(u32 *)P(pDVar19->ofs);
      sVar7 = (pDVar19->tw).x;
      sVar8 = (pDVar19->tw).y;
      (pDVar20->clip).x = (pDVar19->clip).x;
      (pDVar20->clip).y = sVar4;
      (pDVar20->clip).w = sVar5;
      (pDVar20->clip).h = sVar6;
      *(u32 *)P(pDVar20->ofs) = uVar18;
      (pDVar20->tw).x = sVar7;
      (pDVar20->tw).y = sVar8;
      pDVar16 = (DRAWENV *)P(&(pDVar19->tw).w);
      pDVar17 = (DRAWENV *)P(&(pDVar20->tw).w);
    } while (pDVar16 != (DRAWENV *)P(DStack_c8.dr_env.code + 0xc));
    sVar4 = (pDVar19->tw).h;
    uVar9 = pDVar19->tpage;
    uVar10 = pDVar19->dtd;
    uVar11 = pDVar19->dfe;
    uVar12 = pDVar19->isbg;
    uVar13 = pDVar19->r0;
    uVar14 = pDVar19->g0;
    uVar15 = pDVar19->b0;
    (pDVar20->tw).w = (pDVar19->tw).w;
    (pDVar20->tw).h = sVar4;
    pDVar20->tpage = uVar9;
    pDVar20->dtd = uVar10;
    pDVar20->dfe = uVar11;
    pDVar20->isbg = uVar12;
    pDVar20->r0 = uVar13;
    pDVar20->g0 = uVar14;
    pDVar20->b0 = uVar15;
    puVar1 = (u8 *)P((int)&DStack_68.clip.y + 1);
    uVar2 = (u32)puVar1 & 3;
    puVar3 = (u32 *)P(puVar1 + -uVar2);
    *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 0)) >> ((((3 - uVar2) * 8)) & 31);
    DStack_68.clip.x = DStack_e0.disp.x;
    DStack_68.clip.y = DStack_e0.disp.y;
    puVar1 = (u8 *)P((int)&DStack_68.clip.h + 1);
    uVar2 = (u32)puVar1 & 3;
    puVar3 = (u32 *)P(puVar1 + -uVar2);
    *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 4)) >> ((((3 - uVar2) * 8)) & 31);
    DStack_68.clip.w = DStack_e0.disp.w;
    DStack_68.clip.h = DStack_e0.disp.h;
    DStack_68.ofs[0] = DStack_e0.disp.x;
    DStack_68.ofs[1] = DStack_e0.disp.y;
    PutDrawEnv(&DStack_68);
    DrawPrim((void *)P(0x80070498));
    PutDrawEnv(&DStack_c8);
  }
  return;
}

/* PS1 0x800155A8 */
u32 * slus_800155A8(char *param_1)
{
  u32 uVar1;
  u32 f;   /* code address */
  u32 *puVar2;
  slus_80016C4C();
  if ((*(int *)0x8004C2B8u) < 0) {
    f = NULL;
  }
  else {
    (*(int *)0x8004C2B8u) = 0;
    f = ADDR_slus_80015348;
  }
  VSyncCallback(PSX_CB(f));
  if ((*(u32 *)0x8004C2A4u) == 0xffffffff) {
    (*(u32 *)0x8004C2A8u) = 0;
    (*(u32 *)0x8004C2A4u) = 0;
    PCinit();
  }
  uVar1 = (*(u32 *)0x8004C2A4u) & 3;
  if (uVar1 == 1) {
    puVar2 = (u32 *)P(slus_8001584C());
  }
  else if (uVar1 < 2) {
    if (uVar1 == 0) {
      puVar2 = slus_80015748(param_1);
    }
    else {
      puVar2 = (u32 *)P(0x0);
    }
  }
  else if (uVar1 == 2) {
    puVar2 = slus_80015870(param_1);
  }
  else {
    puVar2 = (u32 *)P(0x0);
  }
  slus_80015498();
  return puVar2;
}

/* PS1 0x80015690 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void slus_80015690(u32 param_1,u32 param_2)
{
  u8 __frame[264] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  sprintf(FRAME_ARR(char, 256, 0),(char *)P(0x8004c2bc),param_1,param_2);
  slus_800155A8(FRAME_ARR(char, 256, 0));
  return;
}

/* PS1 0x8001584C */
u32 slus_8001584C(void)
{
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  slus_80019DC8(((char *)0x8001112Cu /* "*** memory load is disabled now ***" */),in_a1,in_a2,in_a3);
  return 0;
}

/* PS1 0x80015870 */
u32 * slus_80015870(char *param_1)
{
  u32 uVar1;
  int *piVar2;
  u32 uVar3;
  u32 *puVar4;
  u32 in_a3 = 0;  /*CHECK register input*/
  (*(int *)0x8004C2A8u) = (*(int *)0x8004C2A8u) + 1;
  uVar1 = slus_80019AE8(0);
  piVar2 = P(slus_80019088(-0x7ff8fb88,param_1));
  if (piVar2 == (int *)P(0x0)) {
    slus_80019AE8(uVar1);
    slus_80019DC8(((char *)0x80011164u /* "LOAD(CD) ERROR\n%d[%s]" */),(*(int *)0x8004C2A8u),param_1,in_a3);
    puVar4 = (u32 *)P(0x0);
  }
  else {
    if (((*(u32 *)0x8004C2A4u) & 4) != 0) {
      slus_80019DC8(((char *)0x80011150u /* "%$LOAD(CD)\n%d[%s]" */),(*(int *)0x8004C2A8u),param_1,in_a3);
    }
    uVar3 = slus_80019160(((u8 *)0x80070478u),(int)piVar2);
    puVar4 = ((u32 *)P(P(*(u32 *)0x8004C2ACu)));
    if (((u32 *)P(P(*(u32 *)0x8004C2ACu))) == (u32 *)P(0x0)) {
      puVar4 = slus_80012D48(uVar3);
    }
    else {
      *(u32 *)0x8004C2ACu /*=A()*/ = (u32 *)P(0x0);
    }
    slus_800191A0((u32 *)P((u8 *)0x80070478u),(int)piVar2,(u8 *)P(puVar4),uVar3);
    slus_80019128(piVar2);
    slus_80019AE8(uVar1);
  }
  return puVar4;
}

/* PS1 0x8001598C */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void slus_8001598C(void)
{
  u8 __frame[304] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  u_short uVar8;
  u_char uVar9;
  u_char uVar10;
  u_char uVar11;
  u_char uVar12;
  u_char uVar13;
  u_char uVar14;
  DRAWENV *pDVar15;
  u32 *puVar16;
  u32 uVar17;
  DRAWENV *pDVar18;
  DRAWENV *pDVar19;
  DRAWENV *pDVar20;
  GsIMAGE GStack_150;
  DISPENV DStack_e0;
  DRAWENV DStack_c8;
  DRAWENV DStack_68;
  puVar16 = slus_800155A8(((char *)0x8001117Cu /* "K:\\WORK\\CDIMAGE\\DEMO\\loading.tim" */));
  slus_80015110((int)puVar16,&GStack_150);
  slus_80014EE4((int)puVar16);
  slus_80015EF8((u16 *)P(&GStack_150),(int)FRAME_ARR(u8, 40, 0),0xd4,0xde);
  puVar16 = slus_800155A8(((char *)0x800111A0u /* "K:\\WORK\\CDIMAGE\\DEMO\\load_ten.tim" */));
  slus_80015110((int)puVar16,&GStack_150);
  slus_80014EE4((int)puVar16);
  slus_80015EF8((u16 *)P(&GStack_150),(int)FRAME_ARR(u8, 40, 40),0xd4,0xc0);
  GetDrawEnv(&DStack_c8);
  GetDispEnv(&DStack_e0);
  pDVar15 = &DStack_68;
  pDVar20 = &DStack_c8;
  do {
    pDVar19 = pDVar20;
    pDVar18 = pDVar15;
    sVar3 = (pDVar19->clip).y;
    sVar4 = (pDVar19->clip).w;
    sVar5 = (pDVar19->clip).h;
    uVar17 = *(u32 *)P(pDVar19->ofs);
    sVar6 = (pDVar19->tw).x;
    sVar7 = (pDVar19->tw).y;
    (pDVar18->clip).x = (pDVar19->clip).x;
    (pDVar18->clip).y = sVar3;
    (pDVar18->clip).w = sVar4;
    (pDVar18->clip).h = sVar5;
    *(u32 *)P(pDVar18->ofs) = uVar17;
    (pDVar18->tw).x = sVar6;
    (pDVar18->tw).y = sVar7;
    pDVar20 = (DRAWENV *)P(&(pDVar19->tw).w);
    pDVar15 = (DRAWENV *)P(&(pDVar18->tw).w);
  } while (pDVar20 != (DRAWENV *)P(DStack_c8.dr_env.code + 0xc));
  sVar3 = (pDVar19->tw).h;
  uVar8 = pDVar19->tpage;
  uVar9 = pDVar19->dtd;
  uVar10 = pDVar19->dfe;
  uVar11 = pDVar19->isbg;
  uVar12 = pDVar19->r0;
  uVar13 = pDVar19->g0;
  uVar14 = pDVar19->b0;
  (pDVar18->tw).w = (pDVar19->tw).w;
  (pDVar18->tw).h = sVar3;
  pDVar18->tpage = uVar8;
  pDVar18->dtd = uVar9;
  pDVar18->dfe = uVar10;
  pDVar18->isbg = uVar11;
  pDVar18->r0 = uVar12;
  pDVar18->g0 = uVar13;
  pDVar18->b0 = uVar14;
  puVar1 = (u8 *)P((int)&DStack_68.clip.y + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar16 = (u32 *)P(puVar1 + -uVar2);
  *puVar16 = *puVar16 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 0)) >> ((((3 - uVar2) * 8)) & 31);
  DStack_68.clip.x = DStack_e0.disp.x;
  DStack_68.clip.y = DStack_e0.disp.y;
  puVar1 = (u8 *)P((int)&DStack_68.clip.h + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar16 = (u32 *)P(puVar1 + -uVar2);
  *puVar16 = *puVar16 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 4)) >> ((((3 - uVar2) * 8)) & 31);
  DStack_68.clip.w = DStack_e0.disp.w;
  DStack_68.clip.h = DStack_e0.disp.h;
  DStack_68.ofs[0] = DStack_e0.disp.x;
  DStack_68.ofs[1] = DStack_e0.disp.y;
  PutDrawEnv(&DStack_68);
  DrawPrim(FRAME_ARR(u8, 40, 0));
  DrawPrim(FRAME_ARR(u8, 40, 40));
  DrawSync(0);
  PutDrawEnv(&DStack_c8);
  return;
}

/* PS1 0x80015AD4 */
void Slus_ExecViaRun(int param_1,u32 param_2,u32 param_3)
{
  slus_80017144();
  slus_80016C4C();
  SsEnd();
  SsQuit();
  ResetGraph(3);
  PadStopCom();
  MemCardStop();
  MemCardEnd();
  StopCallback();
  Slus_SetRunTarget(param_1,param_2,param_3);
  CdInit();
  Slus_LoadExec(((char *)0x800111C4u /* "\\TENCHU\\RUN.EXE;1" */),((u8 *)0x801FFFF0u),0);
  return;
}

/* PS1 0x80015B84 */
void slus_80015B84(void)
{
  u32 *puVar1;
  int iVar2;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar3;
  GsIMAGE *pGVar4;
  puVar1 = slus_800155A8(((char *)0x800111D8u /* "K:\\WORK\\CDIMAGE\\IMAGE\\images.arc" */));
  if ((short)*puVar1 < 0x3e) {
    slus_80019DC8(((char *)0x800111FCu /* "bad image file" */),in_a1,in_a2,in_a3);
  }
  iVar3 = 0;
  pGVar4 = (GsIMAGE *)P(0x800704d0);
  do {
    iVar2 = slus_80016164((short *)P(puVar1),iVar3);
    slus_80015110(iVar2,pGVar4);
    slus_80014F44(iVar2);
    iVar3 = iVar3 + 1;
    pGVar4 = pGVar4 + 1;
  } while (iVar3 < 0x3e);
  slus_80013174((int)puVar1);
  return;
}

/* PS1 0x80015C34 */
int slus_80015C34(u32 param_1)
{
  u32 *puVar1;
  int iVar2;
  GsIMAGE *in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar3;
  GsIMAGE *pGVar4;
  if ((*(char *)0x8004C2C4u) == '\0') {
    puVar1 = slus_800155A8(((char *)0x800111D8u /* "K:\\WORK\\CDIMAGE\\IMAGE\\images.arc" */));
    if ((short)*puVar1 < 0x3e) {
      slus_80019DC8(((char *)0x800111FCu /* "bad image file" */),in_a1,in_a2,in_a3);
    }
    iVar3 = 0;
    pGVar4 = (GsIMAGE *)P(0x800704d0);
    do {
      iVar2 = slus_80016164((short *)P(puVar1),iVar3);
      in_a1 = pGVar4;
      slus_80015110(iVar2,pGVar4);
      slus_80014F44(iVar2);
      iVar3 = iVar3 + 1;
      pGVar4 = pGVar4 + 1;
    } while (iVar3 < 0x3e);
    slus_80013174((int)puVar1);
    (*(char *)0x8004C2C4u) = '\x01';
  }
  if (param_1 < 0x3e) {
    iVar3 = param_1 * 0x1c + -0x7ff8fb30;
  }
  else {
    slus_80019DC8(((char *)0x8001120Cu /* "bad image index" */),in_a1,in_a2,in_a3);
    iVar3 = -0x7ff8fb30;
  }
  return iVar3;
}

/* PS1 0x80015D38 */
int slus_80015D38(int param_1)
{
  int iVar1;
  int iVar2;
  GsIMAGE GStack_28;
  slus_80015110(param_1,&GStack_28);
  iVar1 = slus_80014A18((u16 *)P(&GStack_28),0x140,0xf0);
  *(u16 *)P(iVar1 + 0x40) = 100;
  slus_80014F44(param_1);
  iVar2 = 0;
  if (0 < (int)((u32)*(u16 *)P(iVar1 + 0x26) * (u32)*(u16 *)P(iVar1 + 0x28))) {
    do {
      *(short *)P(iVar2 * 2 + *(int *)P(iVar1 + 0x3c)) = (short)iVar2;
      iVar2 = iVar2 + 1;
    } while (iVar2 < (int)((u32)*(u16 *)P(iVar1 + 0x26) * (u32)*(u16 *)P(iVar1 + 0x28)));
  }
  return iVar1;
}

/* PS1 0x80015DDC */
void slus_80015DDC(u16 *param_1,u32 *param_2)
{
  u16 uVar1;
  u_short uVar2;
  u32 tp;
  memset((u8 *)P(param_2),'\0',0x24);
  *(u8 *)P((int)param_2 + 0x16) = 0x80;
  *(u8 *)P((int)param_2 + 0x15) = 0x80;
  *(u8 *)P(param_2 + 5) = 0x80;
  *param_2 = 0;
  *(u16 *)P((int)param_2 + 0x1e) = 0x1000;
  *(u16 *)P(param_2 + 7) = 0x1000;
  if (param_1 != (u16 *)P(0x0)) {
    tp = *param_1 & 3;
    *param_2 = *param_2 | tp << 0x18;
    *(u16 *)P(param_2 + 2) = param_1[4] << (2 - tp & 0x1f);
    *(u16 *)P((int)param_2 + 10) = param_1[5];
    uVar2 = GetTPage(tp,0,(int)(short)param_1[2],(int)(short)param_1[3]);
    *(u_short *)P(param_2 + 3) = uVar2;
    *(u8 *)P((int)param_2 + 0xe) =
         (u8)((int)(short)param_1[2] << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
    *(char *)P((int)param_2 + 0xf) = (char)param_1[3];
    *(u16 *)P(param_2 + 4) = param_1[8];
    uVar1 = param_1[9];
    *(u16 *)P((int)param_2 + 0x1a) = *(u16 *)P((int)param_2 + 10) >> 1;
    *(u16 *)P(param_2 + 6) = (u16)param_2[2] >> 1;
    *(u16 *)P((int)param_2 + 0x12) = uVar1;
  }
  return;
}

