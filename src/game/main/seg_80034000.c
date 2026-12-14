/* MAIN.EXE 0x80034000-0x80036000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80034914 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 4 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80034914(int *param_1,u32 *param_2,short param_3,int param_4,int param_5,
                 u32 param_6)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  u32 auVar4;
  u32 auVar5;
  u32 uVar6;
  u32 uVar7;
  u32 uVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  iVar14 = (int)param_3;
  iVar13 = iVar14 << 1;
  do {
    if (param_4 << 0x10 < 1) {
      return;
    }
    memset((void *)P(&FRAME(u32, 0)),'\0',0x10);
    iVar12 = *param_1;
    iVar9 = -iVar14;
    if (0 < iVar13) {
      iVar9 = rand();
      if (iVar13 == 0) {
        trap(0x1c00);
      }
      if ((iVar13 == -1) && (iVar9 == -0x80000000)) {
        trap(0x1800);
      }
      iVar9 = iVar9 % iVar13 - iVar14;
    }
    FRAME(u32, 0) = (u32)(iVar12 + iVar9);
    iVar12 = param_1[1];
    iVar9 = -iVar14;
    if (0 < iVar13) {
      iVar9 = rand();
      if (iVar13 == 0) {
        trap(0x1c00);
      }
      if ((iVar13 == -1) && (iVar9 == -0x80000000)) {
        trap(0x1800);
      }
      iVar9 = iVar9 % iVar13 - iVar14;
    }
    FRAME(u32, 4) = (u32)(iVar12 + iVar9);
    iVar12 = param_1[2];
    iVar9 = -iVar14;
    if (0 < iVar13) {
      iVar9 = rand();
      if (iVar13 == 0) {
        trap(0x1c00);
      }
      if ((iVar13 == -1) && (iVar9 == -0x80000000)) {
        trap(0x1800);
      }
      iVar9 = iVar9 % iVar13 - iVar14;
    }
    uVar7 = FRAME(u32, 12);
    auVar5 = FRAME(u32, 4);
    auVar4 = FRAME(u32, 0);
    FRAME(u32, 8) = iVar12 + iVar9;
    uVar6 = FRAME(u32, 8);
    memset((u8 *)P(&FRAME(u32, 8)),'\0',8);
    FRAME(u32, 0) = (u32)*param_2;
    FRAME(u32, 8) = (u32)FRAME(u32, 0);
    FRAME(u32, 12) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 12)) + 2)),(short)param_2[1]);
    uVar8 = FRAME(u32, 12);
    psx_usw((u8 *)P(&FRAME(u32, 0)), FRAME(u32, 0));
    psx_usw((u8 *)P(&FRAME(u32, 4)), uVar8);
    FRAME(u32, 4) = (u32)uVar8;
    iVar9 = param_5;
    if (param_5 < 0) {
      iVar9 = param_5 + 7;
    }
    iVar9 = iVar9 >> 3;
    iVar12 = param_5 - iVar9;
    if (0 < iVar12) {
      iVar10 = rand();
      if (iVar12 == 0) {
        trap(0x1c00);
      }
      if ((iVar12 == -1) && (iVar10 == -0x80000000)) {
        trap(0x1800);
      }
      iVar9 = iVar10 % iVar12 + iVar9;
    }
    iVar10 = 0;
    piVar11 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar12 = (*(int *)0x800956ECu);
    do {
      iVar12 = iVar12 + 1;
      piVar11 = piVar11 + 0x13;
      if (199 < iVar12) {
        piVar11 = ((u32 *)0x800881C4u);
        iVar12 = 0;
      }
      if (*piVar11 == 0) {
        (*(int *)0x800956ECu) = iVar12 + 1;
        if (199 < iVar12 + 1) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_80034be0;
      }
      iVar10 = iVar10 + 1;
    } while (iVar10 < 200);
    piVar11 = ((u32 *)0x800BC560u);
LAB_80034be0:
    param_4 = param_4 + -1;
    piVar11[1] = (int)auVar4;
    piVar11[2] = (int)auVar5;
    piVar11[3] = uVar6;
    piVar11[4] = uVar7;
    uVar2 = (int)piVar11 + 0x17U & 3;
    puVar3 = (u32 *)P(((int)piVar11 + 0x17U) - uVar2);
    *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)FRAME(u32, 0) >> ((((3 - uVar2) * 8)) & 31);
    piVar11[5] = (int)FRAME(u32, 0);
    uVar2 = (int)piVar11 + 0x1bU & 3;
    puVar3 = (u32 *)P(((int)piVar11 + 0x1bU) - uVar2);
    *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)FRAME(u32, 4) >> ((((3 - uVar2) * 8)) & 31);
    piVar11[6] = (int)FRAME(u32, 4);
    *(char *)P(piVar11 + 7) = (char)((u32)param_6 >> 0x10);
    *(char *)P((int)piVar11 + 0x1d) = (char)((u32)param_6 >> 8);
    *(char *)P((int)piVar11 + 0x1f) = (char)iVar9;
    *(char *)P((int)piVar11 + 0x1e) = (char)param_6;
    *(u8 *)P(piVar11 + 8) = 0;
    *piVar11 = (int)ADDR_func_800339D0;
  } while( true );
}

/* PS1 0x80035598 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80035598(GsCOORDINATE2 *param_1,SVECTOR *param_2,u32 param_3)
{
  u8 __frame[120] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  u32 in_t3;
  u32 in_t4;
  u32 uVar8;
  int *piVar9;
  GsGetLw(param_1,&FRAME(MATRIX, 16));
  GsSetLsMatrix(&FRAME(MATRIX, 16));
  RotTrans(param_2,&FRAME(VECTOR, 0),FRAME_ARR(s32, 2, 88));
  iVar7 = 0;
  piVar9 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar5 = (*(int *)0x800956ECu);
  do {
    iVar5 = iVar5 + 1;
    piVar9 = piVar9 + 0x13;
    if (199 < iVar5) {
      piVar9 = ((u32 *)0x800881C4u);
      iVar5 = 0;
    }
    if (*piVar9 == 0) {
      (*(int *)0x800956ECu) = iVar5 + 1;
      if (199 < iVar5 + 1) {
        (*(int *)0x800956ECu) = 0;
      }
      goto LAB_80035668;
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 < 200);
  piVar9 = ((u32 *)0x800BC560u);
LAB_80035668:
  iVar5 = rand();
  *(char *)P((int)piVar9 + 0x26) = (char)iVar5 + (char)(iVar5 / 2) * -2;
  piVar9[5] = 0x2000;
  iVar5 = rand();
  piVar9[6] = (iVar5 % 0x168) * 0x1000;
  piVar9[2] = FRAME(VECTOR, 0).vx;
  piVar9[3] = FRAME(VECTOR, 0).vy;
  piVar9[4] = FRAME(VECTOR, 0).vz;
  uVar6 = param_3 + 3 & 3;
  uVar8 = param_3 & 3;
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 0)) =
       (*(int *)P((param_3 + 3) - uVar6) << ((((3 - uVar6) * 8)) & 31) | in_t3 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31))
       & -1 << ((((4 - uVar8) * 8)) & 31) | *(u32 *)P(param_3 - uVar8) >> uVar8 * 8;
  uVar6 = param_3 + 7 & 3;
  uVar8 = param_3 + 4 & 3;
  uVar8 = (*(int *)P((param_3 + 7) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
          in_t4 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar8) * 8)) & 31) |
          *(u32 *)P((param_3 + 4) - uVar8) >> uVar8 * 8;
  psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 48)), (u32)(*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 0)));
  psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 4, uVar8);
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 4)) = uVar8;
  ApplyRotMatrix((SVECTOR *)P(FRAME_ARR(u8, 8, 48)),FRAME_ARR(VECTOR, 2, 56));
  *(u16 *)P((int)piVar9 + 0x1e) = (u16)FRAME_ARR(VECTOR, 2, 56)[0].vx;
  *(u16 *)P(piVar9 + 8) = (u16)FRAME_ARR(VECTOR, 2, 56)[0].vy;
  *(u16 *)P((int)piVar9 + 0x22) = (u16)FRAME_ARR(VECTOR, 2, 56)[0].vz;
  iVar5 = rand();
  *(short *)P(piVar9 + 7) = (short)iVar5 + (short)(iVar5 / 0xf) * -0xf + 10;
  piVar9[1] = 0;
  *(u16 *)P(piVar9 + 9) = 0x80;
  *(u8 *)P((int)piVar9 + 0x27) = 0;
  uVar6 = (*(u32 *)0x80095358u) & 3;
  *piVar9 = (int)ADDR_func_80034C80;
  if (uVar6 == 0) {
    sVar2 = param_2->vx;
    sVar3 = param_2->vy;
    iVar7 = 0;
    sVar4 = param_2->vz;
    piVar9 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar5 = (*(int *)0x800956ECu);
    do {
      iVar5 = iVar5 + 1;
      piVar9 = piVar9 + 0x13;
      if (199 < iVar5) {
        piVar9 = ((u32 *)0x800881C4u);
        iVar5 = 0;
      }
      if (*piVar9 == 0) {
        (*(int *)0x800956ECu) = iVar5 + 1;
        if (199 < iVar5 + 1) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_8003585c;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 200);
    piVar9 = ((u32 *)0x800BC560u);
LAB_8003585c:
    *piVar9 = (int)ADDR_func_80033564;
    piVar9[1] = (int)sVar2;
    piVar9[2] = (int)sVar3;
    *(u16 *)P((int)piVar9 + 0x22) = 0x50;
    *(u16 *)P(piVar9 + 7) = 0x2000;
    *(u16 *)P((int)piVar9 + 0x1e) = 0x2000;
    *(u8 *)P((int)piVar9 + 0x26) = 3;
    piVar9[4] = (int)param_1;
    *(u16 *)P(piVar9 + 8) = 0;
    piVar9[5] = 0x808080;
    piVar9[6] = 0x808080;
    *(u8 *)P((int)piVar9 + 0x25) = 0;
    *(u8 *)P(piVar9 + 9) = 2;
    piVar9[3] = (int)sVar4;
  }
  return;
}

/* PS1 0x800358D8 */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800358D8(u32 *param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  char cVar2;
  u32 *puVar3;
  int iVar4;
  u32 uVar5;
  func_80038478((int)&FRAME(u32, 0),1);
  FRAME(u32, 16) = 0xff88ff60;
  FRAME(u32, 20) = 0xff8800a0;
  FRAME(u32, 24) = 0x78ff60;
  FRAME(u32, 28) = 0x7800a0;
  bVar1 = *(u8 *)P(param_1 + 5);
  iVar4 = (*(u32 *)0x80095358u) - param_1[3];
  uVar5 = param_1[4] - param_1[3];
  if (bVar1 == 1) {
    FRAME(u32, 12) = CONCAT13((*(u8 *)P((u8 *)P(&FRAME(u32, 12)) + 3)),*(u32 *)P(param_1 + 1));
    if ((*(u32 *)0x80095358u) < (u32)param_1[4]) goto LAB_80035b28;
    cVar2 = *(char *)P(param_1 + 5);
    iVar4 = param_1[4] + 0x28;
  }
  else {
    if (1 < bVar1) {
      if (bVar1 == 2) {
        iVar4 = uVar5 - iVar4;
        if ((u32)param_1[4] <= (*(u32 *)0x80095358u)) {
          *param_1 = 0;
          return;
        }
        if (uVar5 == 0) {
          trap(0x1c00);
        }
        if (uVar5 == 0) {
          trap(0x1c00);
        }
        if (uVar5 == 0) {
          trap(0x1c00);
        }
        (*(u16 *)P((u8 *)P(&FRAME(u32, 12)) + 0)) =
             CONCAT11((char)((iVar4 * (u32)*(u8 *)P((int)param_1 + 5)) / uVar5),
                      (char)((iVar4 * (u32)*(u8 *)P(param_1 + 1)) / uVar5));
        (*(u8 *)P((u8 *)P(&FRAME(u32, 12)) + 0)) =
             CONCAT12((char)((iVar4 * (u32)*(u8 *)P((int)param_1 + 6)) / uVar5),
                      (u16)FRAME(u32, 12));
      }
      goto LAB_80035b28;
    }
    if (bVar1 != 0) goto LAB_80035b28;
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    (*(u16 *)P((u8 *)P(&FRAME(u32, 12)) + 0)) =
         CONCAT11((char)((iVar4 * (u32)*(u8 *)P((int)param_1 + 5)) / uVar5),
                  (char)((iVar4 * (u32)*(u8 *)P(param_1 + 1)) / uVar5));
    (*(u8 *)P((u8 *)P(&FRAME(u32, 12)) + 0)) =
         CONCAT12((char)((iVar4 * (u32)*(u8 *)P((int)param_1 + 6)) / uVar5),(u16)FRAME(u32, 12))
    ;
    if ((*(u32 *)0x80095358u) < (u32)param_1[4]) goto LAB_80035b28;
    cVar2 = *(char *)P(param_1 + 5);
    iVar4 = param_1[4] + 3;
  }
  *(char *)P(param_1 + 5) = cVar2 + '\x01';
  param_1[4] = iVar4;
LAB_80035b28:
  puVar3 = (u32 *)P(GsGetWorkBase());
  GsSetWorkBase(puVar3 + 8);
  iVar4 = (*(int *)0x80095B08u);
  *puVar3 = FRAME(u32, 0);
  puVar3[1] = FRAME(u32, 4);
  puVar3[2] = FRAME(u32, 8);
  puVar3[3] = FRAME(u32, 12);
  puVar3[4] = FRAME(u32, 16);
  puVar3[5] = FRAME(u32, 20);
  puVar3[6] = FRAME(u32, 24);
  puVar3[7] = FRAME(u32, 28);
  func_80038438((void *)P(*(int *)P(iVar4 + 4) + param_1[2] * 4),puVar3);
  return;
}

/* PS1 0x80035BB0 */
void func_80035BB0(u32 *param_1)
{
  u8 bVar1;
  s32 lVar2;
  u8 uVar3;
  GsCOORDINATE2 *unaff_s0;
  bVar1 = *(u8 *)P((int)param_1 + 0x25);
  uVar3 = 0x80;
  if (bVar1 == 1) {
    if (*(char *)P(param_1 + 9) == '\0') {
      *(u8 *)P(param_1 + 9) = 5;
      *(char *)P((int)param_1 + 0x25) = *(char *)P((int)param_1 + 0x25) + '\x01';
    }
    param_1[8] = param_1[8] + 0x2000;
    param_1[7] = param_1[7] + 0x64000;
    uVar3 = 0x80;
  }
  else {
    if (bVar1 < 2) {
      if (bVar1 == 0) {
        if (*(char *)P(param_1 + 9) == '\0') {
          *(u8 *)P(param_1 + 9) = 3;
          *(char *)P((int)param_1 + 0x25) = *(char *)P((int)param_1 + 0x25) + '\x01';
        }
        else {
          param_1[8] = param_1[8] + 0x2000;
          param_1[7] = param_1[7] + 0x64000;
        }
        unaff_s0 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800BC7C0u)));
      }
      goto LAB_80035ce8;
    }
    if (bVar1 != 2) goto LAB_80035ce8;
    param_1[8] = param_1[8] + -0x333;
    param_1[7] = param_1[7] + 0x5a000;
    uVar3 = (u8)
            ((u64)((s64)(int)((u32)*(u8 *)P(param_1 + 9) << 7) * 0x66666667) >> 0x21);
    if (*(char *)P(param_1 + 9) == '\0') {
      *param_1 = 0;
    }
  }
  unaff_s0 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800BC7C4u)));
LAB_80035ce8:
  *(char *)P(param_1 + 9) = *(char *)P(param_1 + 9) + -1;
  param_1[4] = param_1[4] + (int)*(short *)P((int)param_1 + 6);
  param_1[3] = param_1[3] + (int)*(short *)P(param_1 + 1);
  param_1[5] = param_1[5] + (int)*(short *)P(param_1 + 2);
  (unaff_s0->coord).t[0] = param_1[3];
  (unaff_s0->coord).t[1] = param_1[4];
  (unaff_s0->coord).t[2] = param_1[5];
  *(u32 *)P(unaff_s0[1].coord.m[2] + 2) = param_1[8];
  lVar2 = param_1[7];
  *(u8 *)P(unaff_s0[1].workm.m[1] + 1) = uVar3;
  *(u8 *)P((int)unaff_s0[1].workm.m[1] + 3) = uVar3;
  *(u8 *)P(unaff_s0[1].workm.m[1] + 2) = uVar3;
  unaff_s0[1].workm.t[0] = lVar2;
  Coord_ApplyRotation(&unaff_s0->flg);
  func_80017218(unaff_s0);
  return;
}

/* PS1 0x80035D84 */
void func_80035D84(int *param_1,u16 *param_2)
{
  u16 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  iVar3 = 0;
  piVar4 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar2 = (*(int *)0x800956ECu);
  while( true ) {
    iVar2 = iVar2 + 1;
    piVar4 = piVar4 + 0x13;
    if (199 < iVar2) {
      piVar4 = ((u32 *)0x800881C4u);
      iVar2 = 0;
    }
    iVar3 = iVar3 + 1;
    if (*piVar4 == 0) break;
    if (199 < iVar3) {
      piVar4 = ((u32 *)0x800BC560u);
LAB_80035e2c:
      piVar4[8] = 0x1000;
      iVar2 = rand();
      piVar4[7] = (iVar2 % 0x168) * 0x1000;
      piVar4[3] = *param_1;
      piVar4[4] = param_1[1];
      piVar4[5] = param_1[2];
      *(u16 *)P(piVar4 + 1) = *param_2;
      *(u16 *)P((int)piVar4 + 6) = param_2[1];
      uVar1 = param_2[2];
      *(u8 *)P(piVar4 + 9) = 5;
      *(u8 *)P((int)piVar4 + 0x25) = 0;
      *(u16 *)P(piVar4 + 2) = uVar1;
      *piVar4 = (int)ADDR_func_80035BB0;
      func_80033BE4(param_1,200,0x96,0x14,0x1e,0xffff00);
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar2 + 1;
  if (199 < (*(int *)0x800956ECu)) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_80035e2c;
}

/* PS1 0x80035F04 */
void func_80035F04(u32 *param_1)
{
  GsCOORDINATE2 *pGVar1;
  s32 lVar2;
  u8 uVar3;
  pGVar1 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800BC7C8u)));
  uVar3 = 0x80;
  if (*(char *)P((int)param_1 + 0x25) == '\0') {
    if (*(char *)P(param_1 + 9) == '\0') {
      *(u8 *)P((int)param_1 + 0x25) = 1;
      *(u8 *)P(param_1 + 9) = 0x1e;
    }
  }
  else if ((*(char *)P((int)param_1 + 0x25) == '\x01') &&
          (uVar3 = (u8)
                   ((u64)((s64)(int)((u32)*(u8 *)P(param_1 + 9) * 0x80) * 0x88888889)
                   >> 0x24), *(u8 *)P(param_1 + 9) == 0)) {
    *param_1 = 0;
  }
  *(char *)P(param_1 + 9) = *(char *)P(param_1 + 9) + -1;
  param_1[8] = param_1[8] + 0xc00;
  *(short *)P((int)param_1 + 6) = *(short *)P((int)param_1 + 6) + 5;
  param_1[5] = param_1[5] + (int)*(short *)P(param_1 + 2);
  param_1[3] = param_1[3] + (int)*(short *)P(param_1 + 1);
  param_1[4] = param_1[4] + (int)*(short *)P((int)param_1 + 6);
  (pGVar1->coord).t[0] = param_1[3];
  (pGVar1->coord).t[1] = param_1[4];
  (pGVar1->coord).t[2] = param_1[5];
  *(u32 *)P(pGVar1[1].coord.m[2] + 2) = param_1[8];
  lVar2 = param_1[7];
  *(u8 *)P(pGVar1[1].workm.m[1] + 1) = uVar3;
  *(u8 *)P((int)pGVar1[1].workm.m[1] + 3) = uVar3;
  *(u8 *)P(pGVar1[1].workm.m[1] + 2) = uVar3;
  pGVar1[1].workm.t[0] = lVar2;
  Coord_ApplyRotation(&pGVar1->flg);
  func_80017218(pGVar1);
  return;
}

