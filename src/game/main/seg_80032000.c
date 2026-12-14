/* MAIN.EXE 0x80032000-0x80034000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80032814 */
void func_80032814(int *param_1,u16 param_2,int param_3)
{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  short sVar5;
  int iVar6;
  iVar6 = 0;
  func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*param_1,param_1[1],param_1[2],0);
  iVar1 = (*(int *)0x80095B2Cu);
  do {
    iVar4 = 0;
    if ((int)((u32)param_2 << 0x10) <= iVar6 << 0x10) {
      return;
    }
    piVar3 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar2 = (*(int *)0x800956ECu);
    do {
      iVar2 = iVar2 + 1;
      piVar3 = piVar3 + 0x13;
      if (199 < iVar2) {
        piVar3 = ((u32 *)0x800881C4u);
        iVar2 = 0;
      }
      iVar4 = iVar4 + 1;
      if (*piVar3 == 0) {
        (*(int *)0x800956ECu) = iVar2 + 1;
        if (199 < (*(int *)0x800956ECu)) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_80032910;
      }
    } while (iVar4 < 200);
    piVar3 = ((u32 *)0x800BC560u);
LAB_80032910:
    iVar4 = rand();
    *(char *)P((int)piVar3 + 0x26) = (char)iVar4 + (char)(iVar4 / 2) * -2;
    iVar2 = rand();
    iVar4 = iVar2;
    if (iVar2 < 0) {
      iVar4 = iVar2 + 0xfff;
    }
    piVar3[5] = iVar2 + (iVar4 >> 0xc) * -0x1000 + 0x2000;
    iVar4 = rand();
    piVar3[6] = (iVar4 % 0x168) * 0x1000;
    piVar3[2] = *param_1;
    piVar3[3] = param_1[1];
    piVar3[4] = param_1[2];
    iVar4 = rand();
    *(short *)P((int)piVar3 + 0x1e) = (short)iVar4 + (short)(iVar4 / 0x78) * -0x78 + -0x3c;
    iVar4 = rand();
    *(short *)P(piVar3 + 8) = (short)iVar4 + (short)(iVar4 / 0x3c) * -0x3c + -0x78;
    iVar4 = rand();
    *(short *)P((int)piVar3 + 0x22) = (short)iVar4 + (short)(iVar4 / 0x78) * -0x78 + -0x3c;
    iVar4 = (param_3 << 0x10) >> 0x10;
    iVar2 = iVar4 - ((param_3 << 0x10) >> 0x1f) >> 1;
    iVar4 = iVar4 - iVar2;
    sVar5 = (short)iVar2;
    if (iVar4 < 1) {
      *(short *)P(piVar3 + 7) = sVar5;
    }
    else {
      iVar2 = rand();
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar2 == -0x80000000)) {
        trap(0x1800);
      }
      *(short *)P(piVar3 + 7) = (short)(iVar2 % iVar4) + sVar5;
    }
    iVar6 = iVar6 + 1;
    *(u16 *)P(piVar3 + 9) = 0x80;
    piVar3[1] = iVar1;
    *(u8 *)P((int)piVar3 + 0x27) = 0;
    *piVar3 = (int)ADDR_func_80031FA4;
  } while( true );
}

/* PS1 0x80032B18 */
void func_80032B18(u32 *param_1)
{
  int iVar1;
  s32 lVar2;
  GsCOORDINATE2 *pGVar3;
  char cVar4;
  pGVar3 = (GsCOORDINATE2 *)P((((u32 *)0x80095718u))[*(u8 *)P((int)param_1 + 0x26)]);
  cVar4 = -0x80;
  if (*(char *)P(param_1 + 9) == *(char *)P((int)param_1 + 0x25)) {
    if (*(short *)P((int)param_1 + 6) < -0x14) {
      *(short *)P(param_1 + 1) = (short)((*(short *)P(param_1 + 1) * 0x50) / 100);
      iVar1 = (u32)*(u16 *)P((int)param_1 + 6) << 0x10;
      *(short *)P((int)param_1 + 6) = (short)((iVar1 >> 0x10) - (iVar1 >> 0x1f) >> 1);
      *(short *)P(param_1 + 2) = (short)((*(short *)P(param_1 + 2) * 0x50) / 100);
    }
    param_1[8] = param_1[8] + 0x400;
    iVar1 = rand();
    *(char *)P((int)param_1 + 0x25) =
         (*(char *)P(param_1 + 9) + -1) - ((char)iVar1 + (char)(iVar1 / 5) * -5);
  }
  if (*(u8 *)P(param_1 + 9) < 0x1a) {
    cVar4 = *(char *)P(param_1 + 9) * '\x05';
  }
  param_1[4] = param_1[4] + (int)*(short *)P((int)param_1 + 6);
  param_1[3] = param_1[3] + (int)*(short *)P(param_1 + 1);
  param_1[5] = param_1[5] + (int)*(short *)P(param_1 + 2);
  (pGVar3->coord).t[0] = param_1[3];
  (pGVar3->coord).t[1] = param_1[4];
  (pGVar3->coord).t[2] = param_1[5];
  *(u32 *)P(pGVar3[1].coord.m[2] + 2) = param_1[8];
  lVar2 = param_1[7];
  *(char *)P(pGVar3[1].workm.m[1] + 1) = cVar4;
  *(char *)P((int)pGVar3[1].workm.m[1] + 3) = cVar4;
  *(char *)P(pGVar3[1].workm.m[1] + 2) = cVar4;
  pGVar3[1].workm.t[0] = lVar2;
  Coord_ApplyRotation((u32 *)P(pGVar3));
  func_80017218(pGVar3);
  cVar4 = *(char *)P(param_1 + 9);
  *(char *)P(param_1 + 9) = cVar4 + -1;
  if (cVar4 == '\0') {
    *param_1 = 0;
  }
  return;
}

/* PS1 0x80032D10 */
void func_80032D10(int *param_1,short *param_2,int param_3,int param_4)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  iVar4 = 0;
  do {
    iVar3 = 0;
    if (param_3 << 0x10 <= iVar4 << 0x10) {
      return;
    }
    piVar2 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar1 = (*(int *)0x800956ECu);
    do {
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 0x13;
      if (199 < iVar1) {
        piVar2 = ((u32 *)0x800881C4u);
        iVar1 = 0;
      }
      iVar3 = iVar3 + 1;
      if (*piVar2 == 0) {
        (*(int *)0x800956ECu) = iVar1 + 1;
        if (199 < (*(int *)0x800956ECu)) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_80032df0;
      }
    } while (iVar3 < 200);
    piVar2 = ((u32 *)0x800BC560u);
LAB_80032df0:
    iVar1 = rand();
    iVar3 = iVar1;
    if (iVar1 < 0) {
      iVar3 = iVar1 + 0x1fff;
    }
    piVar2[8] = iVar1 + (iVar3 >> 0xd) * -0x2000 + 0x1000;
    iVar3 = rand();
    piVar2[7] = (iVar3 % 0x168) * 0x1000;
    piVar2[3] = *param_1;
    piVar2[4] = param_1[1];
    piVar2[5] = param_1[2];
    iVar3 = rand();
    *(short *)P(piVar2 + 1) = *param_2 + -0x32 + (short)iVar3 + (short)(iVar3 / 100) * -100;
    iVar3 = rand();
    *(short *)P((int)piVar2 + 6) = param_2[1] + -0x32 + (short)iVar3 + (short)(iVar3 / 100) * -100;
    iVar3 = rand();
    *(short *)P(piVar2 + 2) = param_2[2] + -0x32 + (short)iVar3 + (short)(iVar3 / 100) * -100;
    iVar3 = rand();
    *(char *)P(piVar2 + 9) = (char)param_4 + (char)iVar3 + (char)(iVar3 / 0xa0) * '`';
    iVar3 = rand();
    iVar1 = (param_4 << 0x10) >> 0x10;
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    iVar4 = iVar4 + 1;
    *(u8 *)P((int)piVar2 + 0x26) = 0;
    *(char *)P((int)piVar2 + 0x25) =
         ((char)piVar2[9] + -1) -
         ((char)(iVar1 - ((param_4 << 0x10) >> 0x1f) >> 1) + (char)(iVar3 % iVar1));
    *piVar2 = (int)ADDR_func_80032B18;
  } while( true );
}

/* PS1 0x80033024 */
void func_80033024(int *param_1,u16 param_2,u16 param_3,u16 param_4,
                 u16 param_5)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  iVar3 = 0;
  piVar2 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar1 = (*(int *)0x800956ECu);
  while( true ) {
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 0x13;
    if (199 < iVar1) {
      piVar2 = ((u32 *)0x800881C4u);
      iVar1 = 0;
    }
    iVar3 = iVar3 + 1;
    if (*piVar2 == 0) break;
    if (199 < iVar3) {
      piVar2 = ((u32 *)0x800BC560u);
LAB_800330e0:
      iVar3 = rand();
      iVar1 = iVar3;
      if (iVar3 < 0) {
        iVar1 = iVar3 + 0x1fff;
      }
      piVar2[8] = iVar3 + (iVar1 >> 0xd) * -0x2000 + 0x1000;
      iVar1 = rand();
      piVar2[7] = (iVar1 % 0x168) * 0x1000;
      piVar2[3] = *param_1;
      piVar2[4] = param_1[1];
      piVar2[5] = param_1[2];
      *(u16 *)P(piVar2 + 1) = param_2;
      *(u16 *)P((int)piVar2 + 6) = param_3;
      *(u16 *)P(piVar2 + 2) = param_4;
      *(char *)P(piVar2 + 9) = (char)param_5;
      iVar1 = rand();
      iVar3 = (int)((u32)param_5 << 0x10) >> 0x10;
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
        trap(0x1800);
      }
      *(u8 *)P((int)piVar2 + 0x26) = 0;
      *(char *)P((int)piVar2 + 0x25) =
           ((char)piVar2[9] + -1) -
           ((char)(iVar3 - ((int)((u32)param_5 << 0x10) >> 0x1f) >> 1) + (char)(iVar1 % iVar3));
      *piVar2 = (int)ADDR_func_80032B18;
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar1 + 1;
  if (199 < (*(int *)0x800956ECu)) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_800330e0;
}

/* PS1 0x80033214 */
void func_80033214(int *param_1,u16 param_2,short param_3,short param_4)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  iVar5 = 0;
  do {
    iVar3 = 0;
    if (param_4 <= iVar5) {
      return;
    }
    piVar2 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar1 = (*(int *)0x800956ECu);
    do {
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 0x13;
      if (199 < iVar1) {
        piVar2 = ((u32 *)0x800881C4u);
        iVar1 = 0;
      }
      if (*piVar2 == 0) {
        (*(int *)0x800956ECu) = iVar1 + 1;
        if (199 < iVar1 + 1) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_800332f4;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 200);
    piVar2 = ((u32 *)0x800BC560u);
LAB_800332f4:
    iVar3 = (int)((u32)param_2 << 0x10) >> 0xf;
    piVar4 = piVar2 + 1;
    if (iVar3 < 1) {
      *(u16 *)P(piVar2 + 1) = -param_2;
    }
    else {
      iVar1 = rand();
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
        trap(0x1800);
      }
      *(u16 *)P(piVar2 + 1) = (short)(iVar1 % iVar3) - param_2;
    }
    *(u16 *)P((int)piVar2 + 6) = 0xfffb;
    iVar3 = (int)((u32)param_2 << 0x10) >> 0xf;
    if (iVar3 < 1) {
      *(u16 *)P(piVar2 + 2) = -param_2;
    }
    else {
      iVar1 = rand();
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
        trap(0x1800);
      }
      *(u16 *)P(piVar2 + 2) = (short)(iVar1 % iVar3) - param_2;
    }
    if (param_3 == 0) {
      trap(0x1c00);
    }
    if ((param_3 == -1) && ((short)*piVar4 == -0x80000000)) {
      trap(0x1800);
    }
    if (param_3 == 0) {
      trap(0x1c00);
    }
    if ((param_3 == -1) && (*(short *)P((int)piVar2 + 6) == -0x80000000)) {
      trap(0x1800);
    }
    if (param_3 == 0) {
      trap(0x1c00);
    }
    if ((param_3 == -1) && ((short)piVar2[2] == -0x80000000)) {
      trap(0x1800);
    }
    piVar2[3] = *param_1;
    piVar2[4] = param_1[1];
    piVar2[5] = param_1[2];
    piVar2[3] = piVar2[3] + (int)(short)*piVar4;
    piVar2[4] = piVar2[4] + (int)*(short *)P((int)piVar2 + 6);
    piVar2[5] = piVar2[5] + (int)(short)piVar2[2];
    *(short *)P(piVar4) = (short)*piVar4 / param_3;
    *(short *)P((int)piVar2 + 6) = *(short *)P((int)piVar2 + 6) / param_3;
    *(short *)P(piVar2 + 2) = (short)piVar2[2] / param_3;
    iVar1 = rand();
    iVar3 = iVar1;
    if (iVar1 < 0) {
      iVar3 = iVar1 + 0x1fff;
    }
    piVar2[8] = iVar1 + (iVar3 >> 0xd) * -0x2000 + 0x1000;
    piVar2[7] = 0;
    *(u8 *)P(piVar2 + 9) = 0xf;
    iVar3 = rand();
    iVar5 = iVar5 + 1;
    *(u8 *)P((int)piVar2 + 0x26) = 1;
    *(char *)P((int)piVar2 + 0x25) =
         ((char)piVar2[9] + -8) - ((char)iVar3 + (char)(iVar3 / 0xf) * -0xf);
    *piVar2 = (int)ADDR_func_80032B18;
  } while( true );
}

/* PS1 0x80033868 */
void func_80033868(int *param_1,u16 param_2,u8 param_3)
{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  iVar1 = rand();
  iVar4 = 0;
  piVar3 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar2 = (*(int *)0x800956ECu);
  while( true ) {
    iVar2 = iVar2 + 1;
    piVar3 = piVar3 + 0x13;
    if (199 < iVar2) {
      piVar3 = ((u32 *)0x800881C4u);
      iVar2 = 0;
    }
    if (*piVar3 == 0) break;
    iVar4 = iVar4 + 1;
    if (199 < iVar4) {
      piVar3 = ((u32 *)0x800BC560u);
LAB_80033964:
      *piVar3 = (int)ADDR_func_80033564;
      piVar3[1] = *param_1;
      piVar3[2] = param_1[1];
      iVar2 = param_1[2];
      piVar3[4] = 0;
      *(u16 *)P(piVar3 + 8) = 0;
      *(short *)P((int)piVar3 + 0x22) = (short)iVar1 + (short)(iVar1 / 0x5a) * -0x5a + 0x5a;
      piVar3[5] = 0x808080;
      piVar3[6] = 0x808080;
      *(u16 *)P(piVar3 + 7) = param_2;
      *(u16 *)P((int)piVar3 + 0x1e) = 0;
      *(u8 *)P((int)piVar3 + 0x26) = 0xf;
      *(u8 *)P((int)piVar3 + 0x25) = 0;
      *(u8 *)P(piVar3 + 9) = param_3;
      piVar3[3] = iVar2;
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar2 + 1;
  if (199 < iVar2 + 1) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_80033964;
}

/* PS1 0x80033BE4 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 4 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80033BE4(int *param_1,short param_2,u16 param_3,int param_4,int param_5,
                 u32 param_6)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 uVar3;
  u32 *puVar4;
  u32 auVar5;
  u32 auVar6;
  u32 uVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  iVar15 = (int)param_2;
  iVar14 = iVar15 << 1;
  iVar13 = (int)((u32)param_3 << 0x10) >> 0xf;
  do {
    if (param_4 << 0x10 < 1) {
      return;
    }
    memset((void *)P(&FRAME(u32, 0)),'\0',0x10);
    iVar11 = *param_1;
    iVar8 = -iVar15;
    if (0 < iVar14) {
      iVar8 = rand();
      if (iVar14 == 0) {
        trap(0x1c00);
      }
      if ((iVar14 == -1) && (iVar8 == -0x80000000)) {
        trap(0x1800);
      }
      iVar8 = iVar8 % iVar14 - iVar15;
    }
    FRAME(u32, 0) = (u32)(iVar11 + iVar8);
    iVar11 = param_1[1];
    iVar8 = -iVar15;
    if (0 < iVar14) {
      iVar8 = rand();
      if (iVar14 == 0) {
        trap(0x1c00);
      }
      if ((iVar14 == -1) && (iVar8 == -0x80000000)) {
        trap(0x1800);
      }
      iVar8 = iVar8 % iVar14 - iVar15;
    }
    FRAME(u32, 4) = (u32)(iVar11 + iVar8);
    iVar11 = param_1[2];
    iVar8 = -iVar15;
    if (0 < iVar14) {
      iVar8 = rand();
      if (iVar14 == 0) {
        trap(0x1c00);
      }
      if ((iVar14 == -1) && (iVar8 == -0x80000000)) {
        trap(0x1800);
      }
      iVar8 = iVar8 % iVar14 - iVar15;
    }
    uVar3 = FRAME(u32, 12);
    auVar6 = FRAME(u32, 4);
    auVar5 = FRAME(u32, 0);
    FRAME(u32, 8) = iVar11 + iVar8;
    iVar8 = FRAME(u32, 8);
    memset((u8 *)P(&FRAME(u32, 8)),'\0',8);
    if (iVar13 < 1) {
      FRAME(u32, 8) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 8)) + 2)),-param_3);
    }
    else {
      iVar11 = rand();
      if (iVar13 == 0) {
        trap(0x1c00);
      }
      if ((iVar13 == -1) && (iVar11 == -0x80000000)) {
        trap(0x1800);
      }
      FRAME(u32, 8) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 8)) + 2)),(short)(iVar11 % iVar13) - param_3);
    }
    if (iVar13 < 1) {
      FRAME(u32, 8) = CONCAT22(-param_3,(u16)FRAME(u32, 8));
    }
    else {
      iVar11 = rand();
      if (iVar13 == 0) {
        trap(0x1c00);
      }
      if ((iVar13 == -1) && (iVar11 == -0x80000000)) {
        trap(0x1800);
      }
      FRAME(u32, 8) = CONCAT22((short)(iVar11 % iVar13) - param_3,(u16)FRAME(u32, 8));
    }
    if (iVar13 < 1) {
      FRAME(u32, 12) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 12)) + 2)),-param_3);
    }
    else {
      iVar11 = rand();
      if (iVar13 == 0) {
        trap(0x1c00);
      }
      if ((iVar13 == -1) && (iVar11 == -0x80000000)) {
        trap(0x1800);
      }
      FRAME(u32, 12) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 12)) + 2)),(short)(iVar11 % iVar13) - param_3);
    }
    uVar7 = FRAME(u32, 12);
    FRAME(u32, 0) = (u32)FRAME(u32, 8);
    psx_usw((u8 *)P(&FRAME(u32, 0)), FRAME(u32, 8));
    psx_usw((u8 *)P(&FRAME(u32, 4)), uVar7);
    FRAME(u32, 4) = (u32)uVar7;
    iVar11 = param_5 / 2;
    iVar12 = param_5 - iVar11;
    if (0 < iVar12) {
      iVar9 = rand();
      if (iVar12 == 0) {
        trap(0x1c00);
      }
      if ((iVar12 == -1) && (iVar9 == -0x80000000)) {
        trap(0x1800);
      }
      iVar11 = iVar9 % iVar12 + iVar11;
    }
    iVar9 = 0;
    piVar10 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar12 = (*(int *)0x800956ECu);
    do {
      iVar12 = iVar12 + 1;
      piVar10 = piVar10 + 0x13;
      if (199 < iVar12) {
        piVar10 = ((u32 *)0x800881C4u);
        iVar12 = 0;
      }
      if (*piVar10 == 0) {
        (*(int *)0x800956ECu) = iVar12 + 1;
        if (199 < iVar12 + 1) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_80033f98;
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < 200);
    piVar10 = ((u32 *)0x800BC560u);
LAB_80033f98:
    param_4 = param_4 + -1;
    piVar10[1] = (int)auVar5;
    piVar10[2] = (int)auVar6;
    piVar10[3] = iVar8;
    piVar10[4] = uVar3;
    uVar3 = (int)piVar10 + 0x17U & 3;
    puVar4 = (u32 *)P(((int)piVar10 + 0x17U) - uVar3);
    *puVar4 = *puVar4 & -1 << ((((uVar3 + 1) * 8)) & 31) | (u32)FRAME(u32, 0) >> ((((3 - uVar3) * 8)) & 31);
    piVar10[5] = (int)FRAME(u32, 0);
    uVar3 = (int)piVar10 + 0x1bU & 3;
    puVar4 = (u32 *)P(((int)piVar10 + 0x1bU) - uVar3);
    *puVar4 = *puVar4 & -1 << ((((uVar3 + 1) * 8)) & 31) | (u32)FRAME(u32, 4) >> ((((3 - uVar3) * 8)) & 31);
    piVar10[6] = (int)FRAME(u32, 4);
    *(char *)P(piVar10 + 7) = (char)((u32)param_6 >> 0x10);
    *(char *)P((int)piVar10 + 0x1d) = (char)((u32)param_6 >> 8);
    *(char *)P((int)piVar10 + 0x1f) = (char)iVar11;
    *(char *)P((int)piVar10 + 0x1e) = (char)param_6;
    *(u8 *)P(piVar10 + 8) = 0;
    *piVar10 = (int)ADDR_func_800339D0;
  } while( true );
}

