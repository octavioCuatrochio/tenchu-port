/* MAIN.EXE 0x80028000-0x8002A000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80028484 */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_80028484(int param_1,s32 *param_2,short *param_3)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  int *piVar2;
  int iVar3;
  s32 lVar4;
  u32 uVar5;
  u32 *puVar6;
  int iVar7;
  u32 uVar8;
  short sVar9;
  int iVar10;
  u16 uVar11;
  piVar2 = ((int *)P(*(u32 *)P(param_1 + 0x38)));
  FRAME(int, 16) = *piVar2;
  FRAME(int, 20) = piVar2[1];
  FRAME(int, 24) = piVar2[2];
  FRAME(int, 28) = piVar2[3];
  uVar11 = 1;
  if (*(int *)P(param_1 + 0x74) == 0) {
    return 0;
  }
  FRAME(int, 0) = *(int *)P(*(int *)P(param_1 + 0x74) + 0x18) - FRAME(int, 16);
  iVar3 = *(int *)P(*(int *)P(param_1 + 0x74) + 0x1c) - FRAME(int, 20);
  FRAME(int, 8) = *(int *)P(*(int *)P(param_1 + 0x74) + 0x20) - FRAME(int, 24);
  lVar4 = SquareRoot0(FRAME(int, 0) * FRAME(int, 0) + FRAME(int, 8) * FRAME(int, 8));
  *param_2 = lVar4;
  uVar1 = *(u16 *)P(*(int *)P(param_1 + 0x3c) + 2);
  lVar4 = ratan2(-FRAME(int, 0),-FRAME(int, 8));
  iVar7 = lVar4 - (u32)uVar1;
  sVar9 = (short)iVar7;
  iVar7 = iVar7 * 0x10000 >> 0x10;
  if (iVar7 < 0x801) {
    if (iVar7 < -0x7ff) {
      sVar9 = sVar9 + 0x1000;
    }
  }
  else {
    sVar9 = 0x1000 - sVar9;
  }
  *param_3 = sVar9;
  if (((*(int *)0x80095358u) + *(short *)P(*((int *)P(*(u32 *)P(*(int *)P(param_1 + 0x58) + 0x68))) + 0x58) & 0x1fU) != 0)
  {
    return 0;
  }
  uVar5 = (u32)(*(u16 *)P((*(int *)0x8009590Cu) + 2) - 0xb < 2);
  if (*(u16 *)P((*(int *)0x8009590Cu) + 2) == 10) {
    if (-1 < iVar3) {
      return 0xfffffffe;
    }
    if ((iVar3 < -3000) && (*param_2 < 4000)) {
      return 0xfffffffe;
    }
  }
  iVar7 = iVar3;
  if (iVar3 < 0) {
    iVar7 = -iVar3;
  }
  if (2999 < iVar7) {
    if ((*(int *)0x80095670u) == 0) {
      return 0xfffffffe;
    }
    if (*param_2 < 4000) {
      return 0xfffffffe;
    }
  }
  if (*(int *)P(((u8 *)0x80084CC8u) + uVar5 * 0xc) <= *param_2) {
    return 0xfffffffe;
  }
  iVar7 = (int)*param_3;
  if (iVar7 < 0) {
    iVar7 = -iVar7;
  }
  if (899 < iVar7) {
    return 0xffffffff;
  }
  if ((0x1c1 < iVar7) && (uVar5 != 0)) {
    return 0xffffffff;
  }
  if (*(int *)P(((u8 *)0x80084CC0u) + uVar5 * 0xc) <= *param_2) {
    return 0xffffffff;
  }
  iVar7 = 500;
  if (uVar5 != 0) {
    iVar7 = 300;
  }
  FRAME(int, 20) = (FRAME(int, 20) + 300) - (int)*(short *)P(param_1 + 0xe);
  iVar10 = (u32)*(u16 *)P((*(int *)0x8009590Cu) + 0xe) << 0x10;
  FRAME(int, 4) = iVar10 >> 0x10;
  if (*(short *)P((*(int *)0x8009590Cu) + 2) == 0xb) {
    FRAME(int, 4) = FRAME(int, 4) - (iVar10 >> 0x1f) >> 1;
  }
  FRAME(int, 4) = (iVar3 + -300 + (int)*(short *)P(param_1 + 0xe)) - FRAME(int, 4);
  iVar3 = FRAME(int, 0);
  if (FRAME(int, 0) < 0) {
    iVar3 = -FRAME(int, 0);
  }
  if (iVar7 < iVar3) goto LAB_800287d8;
  iVar3 = FRAME(int, 4);
  if (FRAME(int, 4) < 0) {
    iVar3 = -FRAME(int, 4);
  }
  if (iVar7 < iVar3) goto LAB_800287d8;
  uVar11 = 1;
  iVar3 = FRAME(int, 8);
  if (FRAME(int, 8) < 0) {
    iVar3 = -FRAME(int, 8);
  }
  while (iVar7 < iVar3) {
LAB_800287d8:
    do {
      do {
        uVar11 = uVar11 << 1;
        FRAME(int, 0) = FRAME(int, 0) >> 1;
        FRAME(int, 4) = FRAME(int, 4) >> 1;
        FRAME(int, 8) = FRAME(int, 8) >> 1;
        iVar3 = FRAME(int, 0);
        if (FRAME(int, 0) < 0) {
          iVar3 = -FRAME(int, 0);
        }
      } while (iVar7 < iVar3);
      iVar3 = FRAME(int, 4);
      if (FRAME(int, 4) < 0) {
        iVar3 = -FRAME(int, 4);
      }
    } while (iVar7 < iVar3);
    iVar3 = FRAME(int, 8);
    if (FRAME(int, 8) < 0) {
      iVar3 = -FRAME(int, 8);
    }
  }
  FRAME(u16, 36) = (u16)FRAME(int, 8);
  FRAME(short, 32) = (short)FRAME(int, 0);
  FRAME(u16, 34) = (u16)FRAME(int, 4);
  puVar6 = func_800196F4(((short *)P(P(*(u32 *)0x8009538Cu))),&FRAME(int, 16),&FRAME(short, 32),uVar11);
  if (puVar6 != (u32 *)P(0x0)) {
    return 0xfffffffe;
  }
  uVar8 = 2;
  if (*param_2 < *(int *)P(((u8 *)0x80084CC4u) + uVar5 * 0xc)) {
    uVar8 = 1;
  }
  return uVar8;
}

/* PS1 0x800288E4 */
int func_800288E4(int param_1)
{
  u16 uVar1;
  short sVar2;
  s32 lVar3;
  s32 lVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  u16 uVar8;
  int *piVar9;
  psVar7 = ((short *)P(*(u32 *)P(param_1 + 0x70)));
  uVar8 = 0x1000;
  if (psVar7 == (short *)P(0x0)) {
    return 0;
  }
  piVar9 = (int *)P(*(int *)P(psVar7 + 2) + *psVar7 * 0xc);
  iVar6 = *piVar9 - *((int *)P(*(u32 *)P(param_1 + 0x38)));
  iVar5 = piVar9[1] - (((int *)P(*(u32 *)P(param_1 + 0x38))))[2];
  lVar3 = SquareRoot0(iVar6 * iVar6 + iVar5 * iVar5);
  if ((*(u16 *)P(param_1 + 4) & 0x400) != 0) {
    psVar7[1] = -0x1e;
  }
  uVar1 = psVar7[1];
  psVar7[1] = uVar1 + 1;
  if ((int)((u32)uVar1 << 0x10) < 1) goto LAB_80028a50;
  uVar1 = *(u16 *)P(*(int *)P(param_1 + 0x3c) + 2);
  lVar4 = ratan2(-iVar6,-iVar5);
  iVar5 = lVar4 - (u32)uVar1;
  iVar6 = iVar5 * 0x10000 >> 0x10;
  if (iVar6 < 0x801) {
    if (iVar6 < -0x7ff) goto LAB_800289f4;
  }
  else {
    iVar5 = -iVar5;
LAB_800289f4:
    iVar5 = iVar5 + 0x1000;
  }
  iVar6 = iVar5 * 0x10000 >> 0x10;
  if (iVar6 < *(short *)P(param_1 + 6)) {
    if (iVar6 <= -(int)*(short *)P(param_1 + 6)) {
      uVar8 = 0x9000;
    }
  }
  else {
    uVar8 = 0x3000;
  }
  iVar5 = (int)(short)((u32)(iVar5 * 0x10000) >> 0x10);
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  if (500 < iVar5) {
    uVar8 = uVar8 & 0xa000;
  }
LAB_80028a50:
  if (lVar3 <= (short)piVar9[2]) {
    sVar2 = *psVar7;
    *psVar7 = sVar2 + 1;
    iVar5 = (short)(sVar2 + 1) * 0xc + *(int *)P(psVar7 + 2);
    uVar8 = uVar8 | *(u16 *)P(iVar5 + 10);
    if (*(short *)P(iVar5 + 10) == -1) {
      *psVar7 = 0;
      return -0x1000;
    }
  }
  return (int)(short)uVar8;
}

/* PS1 0x80028ADC */
void func_80028ADC(int param_1)
{
  u16 uVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  if (param_1 != 0) {
    func_80019BAC(*((int *)P(*(u32 *)P(*(int *)P(param_1 + 0x58) + 0x68))));
    func_80017BEC(*(int *)P(param_1 + 0x58));
    func_8001BAB0(*(int *)P(param_1 + 0x5c));
    func_8002A2B4(param_1);
    func_80026BB0(param_1,3);
    Mem_Free(P(param_1));
    iVar4 = 0;
    if (0 < (short)(*(u16 *)0x800953CCu)) {
      iVar2 = 0;
      do {
        sVar3 = (short)iVar4;
        iVar4 = iVar4 + 1;
        if (*(int *)P((int)((u32 *)0x800BC410u) + (iVar2 >> 0xe)) == param_1) break;
        iVar2 = iVar4 * 0x10000;
        sVar3 = (short)iVar4;
      } while (iVar4 * 0x10000 >> 0x10 < (int)(short)(*(u16 *)0x800953CCu));
      uVar1 = (*(u16 *)0x800953CCu) - 1;
      if ((int)sVar3 < (int)(short)(*(u16 *)0x800953CCu)) {
        (*(u16 *)0x800953CCu) = uVar1;
        (((u32 *)0x800BC410u))[sVar3] =
             *(u32 *)P((int)((u32 *)0x800BC410u) + ((int)((u32)uVar1 << 0x10) >> 0xe));
      }
    }
  }
  return;
}

/* PS1 0x80028BD8 */
void func_80028BD8(void)
{
  short *psVar1;
  int iVar2;
  (*(u16 *)0x800953CEu) = 0;
  iVar2 = 0;
  if (0 < (*(short *)0x800953CCu)) {
    do {
      psVar1 = ((short *)P(*(u32 *)P((int)((u32 *)0x800BC410u) + ((iVar2 << 0x10) >> 0xe))));
      if ((psVar1[2] & 0x80U) == 0) {
        if (*psVar1 == 0x85) {
          func_8001A1D0();
          func_800275C8((int)psVar1);
          func_8001A1D0();
        }
        else {
          func_800275C8((int)psVar1);
        }
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 * 0x10000 >> 0x10 < (int)(*(short *)0x800953CCu));
  }
  return;
}

/* PS1 0x80028C9C */
void func_80028C9C(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  iVar3 = 0;
  if (0 < (*(short *)0x800953CEu)) {
    do {
      iVar1 = (int)(short)iVar3;
      iVar2 = (((u32 *)0x800BC4B0u))[iVar1];
      (*(int *)0x8005B38Cu) = (int)(short)(((u16 *)0x800BC3C0u))[iVar1];
      func_80016CBC(((GsCOORDINATE2 *)P(*(u32 *)P(iVar2 + 0x58))),-iVar1);
      if (((GsCOORDINATE2 *)P(*(u32 *)P(iVar2 + 0x94))) != (GsCOORDINATE2 *)P(0x0)) {
        func_80017D04(((GsCOORDINATE2 *)P(*(u32 *)P(iVar2 + 0x94))));
      }
      if (((GsCOORDINATE2 *)P(*(u32 *)P(iVar2 + 0x98))) != (GsCOORDINATE2 *)P(0x0)) {
        func_80017D04(((GsCOORDINATE2 *)P(*(u32 *)P(iVar2 + 0x98))));
      }
      if (((u32 *)P(*(u32 *)P(iVar2 + 0xa4))) != (u32 *)P(0x0)) {
        func_80037E48(((u32 *)P(*(u32 *)P(iVar2 + 0xa4))),1);
      }
      if (((u32 *)P(*(u32 *)P(iVar2 + 0xa8))) != (u32 *)P(0x0)) {
        func_80037E48(((u32 *)P(*(u32 *)P(iVar2 + 0xa8))),1);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 * 0x10000 >> 0x10 < (int)(*(short *)0x800953CEu));
  }
  return;
}

/* PS1 0x80028DA0 */
short * func_80028DA0(short param_1)
{
  int iVar1;
  short *psVar2;
  int iVar3;
  iVar3 = 0;
  if (0 < (*(short *)0x800953CCu)) {
    iVar1 = 0;
    do {
      psVar2 = ((short *)P(*(u32 *)P((int)((u32 *)0x800BC410u) + (iVar1 >> 0xe))));
      iVar3 = iVar3 + 1;
      if (*psVar2 == param_1) {
        return psVar2;
      }
      iVar1 = iVar3 * 0x10000;
    } while (iVar3 * 0x10000 >> 0x10 < (int)(*(short *)0x800953CCu));
  }
  return (short *)P(0x0);
}

/* PS1 0x80028E10 */
int func_80028E10(int param_1)
{
  int iVar1;
  int *piVar2;
  iVar1 = 0;
  if (0 < (*(short *)0x800953CCu)) {
    piVar2 = ((u32 *)0x800BC410u);
    do {
      if (*piVar2 == param_1) break;
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 < (*(short *)0x800953CCu));
  }
  return iVar1 != (*(short *)0x800953CCu);
}

/* PS1 0x80028E60 */
void func_80028E60(int param_1,short param_2,u16 param_3)
{
  int iVar1;
  int iVar2;
  int iVar3;
  if (((int)param_2 == 0) && (param_3 == 0)) {
    *(u16 *)P(param_1 + 0x44) = 0;
    *(u16 *)P(param_1 + 0x40) = 0;
  }
  else {
    iVar1 = rsin((int)*(short *)P(*(int *)P(param_1 + 0x3c) + 2));
    iVar2 = rcos((int)*(short *)P(*(int *)P(param_1 + 0x3c) + 2));
    if (((int)param_2 & 0xff80U) == 0x80) {
      param_2 = param_2 + -0x100;
    }
    if ((param_3 & 0xff80) == 0x80) {
      param_3 = param_3 - 0x100;
    }
    iVar3 = iVar1 * -0x10000 >> 0x10;
    iVar1 = iVar2 * -0x10000 >> 0x10;
    *(short *)P(param_1 + 0x40) = (short)(iVar3 * param_2 - iVar1 * (short)param_3 >> 0xc);
    *(short *)P(param_1 + 0x44) = (short)(iVar1 * param_2 + iVar3 * (short)param_3 >> 0xc);
  }
  return;
}

/* PS1 0x80028F94 */
void func_80028F94(u16 *param_1,short param_2,short param_3,short param_4)
{
  int iVar1;
  int iVar2;
  int iVar3;
  iVar1 = rsin((int)param_2);
  iVar2 = rcos((int)param_2);
  iVar3 = iVar1 * -0x10000 >> 0x10;
  iVar1 = iVar2 * -0x10000 >> 0x10;
  param_1[1] = 0;
  *param_1 = (short)(iVar3 * param_3 - iVar1 * param_4 >> 0xc);
  param_1[2] = (short)(iVar1 * param_3 + iVar3 * param_4 >> 0xc);
  return;
}

/* PS1 0x80029060 */
int func_80029060(int param_1,int param_2,int param_3)
{
  s32 lVar1;
  int iVar2;
  int iVar3;
  lVar1 = ratan2(-param_1,-param_2);
  iVar2 = lVar1 - param_3;
  iVar3 = iVar2 * 0x10000 >> 0x10;
  if (iVar3 < 0x801) {
    if (-0x800 < iVar3) goto LAB_800290b4;
  }
  else {
    iVar2 = -iVar2;
  }
  iVar2 = iVar2 + 0x1000;
LAB_800290b4:
  return iVar2 * 0x10000 >> 0x10;
}

/* PS1 0x800290C8 */
s32 func_800290C8(int param_1,short *param_2)
{
  u16 uVar1;
  s32 lVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  iVar6 = *(int *)P(*(int *)P(param_1 + 0x74) + 0x18) - *((int *)P(*(u32 *)P(param_1 + 0x38)));
  iVar5 = *(int *)P(*(int *)P(param_1 + 0x74) + 0x20) - (((int *)P(*(u32 *)P(param_1 + 0x38))))[2];
  uVar1 = *(u16 *)P(*(int *)P(param_1 + 0x3c) + 2);
  lVar2 = ratan2(-iVar6,-iVar5);
  iVar3 = lVar2 - (u32)uVar1;
  sVar4 = (short)iVar3;
  iVar3 = iVar3 * 0x10000 >> 0x10;
  if (iVar3 < 0x801) {
    if (-0x800 < iVar3) goto LAB_8002915c;
  }
  else {
    sVar4 = -sVar4;
  }
  sVar4 = sVar4 + 0x1000;
LAB_8002915c:
  *param_2 = sVar4;
  lVar2 = SquareRoot0(iVar6 * iVar6 + iVar5 * iVar5);
  return lVar2;
}

/* PS1 0x80029198 */
u16 * func_80029198(u16 *param_1,short param_2)
{
  int iVar1;
  int iVar2;
  s32 lVar3;
  u16 *puVar4;
  u32 *puVar5;
  int iVar6;
  int iVar7;
  u16 *puVar8;
  puVar8 = (u16 *)P(0x0);
  iVar7 = 20000;
  if ((*(int *)P(param_1 + 0x12) == 0) && (iVar6 = 0, 0 < (*(short *)0x800953CCu))) {
    puVar5 = ((u32 *)0x800BC410u);
    do {
      puVar4 = (u16 *)P(*puVar5);
      if ((((puVar4 != param_1) && (puVar4[1] != 0x11)) && ((puVar4[2] & 0x80) == 0)) &&
         (((*puVar4 & 0xf0) != 0x90 && (-1 < (short)puVar4[4])))) {
        iVar1 = *((int *)P(*(u32 *)P(puVar4 + 0x1c))) - *((int *)P(*(u32 *)P(param_1 + 0x1c)));
        if (iVar1 < 0) {
          iVar1 = -iVar1;
        }
        iVar2 = (((int *)P(*(u32 *)P(puVar4 + 0x1c))))[2] - (((int *)P(*(u32 *)P(param_1 + 0x1c))))[2];
        if (iVar2 < 0) {
          iVar2 = -iVar2;
        }
        lVar3 = SquareRoot0(iVar1 * iVar1 + iVar2 * iVar2);
        if ((lVar3 < param_2) && (lVar3 < iVar7)) {
          iVar7 = lVar3;
          puVar8 = puVar4;
        }
      }
      iVar6 = iVar6 + 1;
      puVar5 = puVar5 + 1;
    } while (iVar6 < (*(short *)0x800953CCu));
  }
  return puVar8;
}

/* PS1 0x80029304 */
void func_80029304(int param_1,u32 *param_2)
{
  short *psVar1;
  u32 *puVar2;
  u32 *puVar3;
  if (param_2 == (u32 *)P(0x0)) {
    Fatal("func_80029304");
  }
  puVar3 = Mem_Alloc(8);
  *(u16 *)P((int)puVar3 + 2) = 0;
  *(u16 *)P(puVar3) = 0;
  puVar3[1] = (u32)param_2;
  puVar2 = param_2;
  if (*(short *)P((int)param_2 + 10) != -1) {
    do {
      param_2 = puVar2 + 3;
      psVar1 = (short *)P((int)puVar2 + 0x16);
      puVar2 = param_2;
    } while (*psVar1 != -1);
  }
  *param_2 = *((u32 *)P(*(u32 *)P(param_1 + 0x38)));
  param_2[1] = *(u32 *)P(*(int *)P(param_1 + 0x38) + 8);
  *(short *)P(param_2 + 2) = (short)(*(int *)P(*(int *)P(param_1 + 0x38) + 4) / 100);
  *(u32 *)P(param_1 + 0x70) = A(puVar3);
  return;
}

/* PS1 0x800293D8 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800293D8(short param_1,short param_2)
{
  u8 __frame[144] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  char *pcVar1;
  int iVar2;
  u32 *puVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  (*(u16 *)0x80095678u) = 3;
  if ((*(char *)0x80010058u) != '\0') {
    (*(u16 *)0x80095678u) = 1;
  }
  if ((*(char *)0x8001001Au) != '\0') {
    (*(u32 *)0x80086BE0u) = ((char *)0x800116C0u);
    if ((*(char *)0x8001001Au) == -1) {
      pcVar1 = ((char *)0x80095660u);
    }
    else {
      pcVar1 = ((char *)0x80095658u);
    }
    (*(char *)0x8001001Au) = '\0';
    (*(u16 *)0x80095652u) = 0xffff;
    *(u32 *)0x80086BF8u /*=A()*/ = pcVar1;
  }
  iVar8 = 0;
  (*(short *)0x80095650u) = param_2;
  sVar4 = (*(short *)0x80086BD0u);
  while (sVar4 != -1) {
    sVar4 = (short)iVar8;
    iVar6 = (int)sVar4;
    if ((((u32 *)0x80086BE4u))[iVar6 * 6] != 0) {
      iVar7 = 0;
      Mem_Free((((u32 *)0x80086BE4u))[iVar6 * 6]);
      (((u32 *)0x80086BE4u))[iVar6 * 6] = 0;
      sVar5 = (*(short *)0x80086BD0u);
      while (sVar5 != -1) {
        sVar5 = (short)iVar7;
        iVar2 = strcmp((((u32 *)0x80086BE0u))[iVar6 * 6],(((u32 *)0x80086BE0u))[sVar5 * 6]);
        iVar7 = iVar7 + 1;
        if (iVar2 == 0) {
          (((u32 *)0x80086BE4u))[sVar5 * 6] = 0;
        }
        sVar5 = (((short *)0x80086BD0u))[(iVar7 * 0x10000 >> 0x10) * 0xc];
      }
    }
    iVar8 = iVar8 + 1;
    (((u32 *)0x80086BE4u))[sVar4 * 6] = 0;
    *(u32 *)P((((u32 *)0x80086BDCu))[sVar4 * 6] + 4) = 0;
    sVar4 = (((short *)0x80086BD0u))[(iVar8 * 0x10000 >> 0x10) * 0xc];
  }
  iVar8 = 0;
  if ((*(short *)0x800879B4u) != -1) {
    iVar6 = 0;
    do {
      if ((((u32 *)0x800879B8u))[(iVar6 >> 0x10) * 3] != 0) {
        Mem_Free((((u32 *)0x800879B8u))[(iVar6 >> 0x10) * 3]);
      }
      iVar8 = iVar8 + 1;
      (((u32 *)0x800879B8u))[(iVar6 >> 0x10) * 3] = 0;
      iVar6 = iVar8 * 0x10000;
    } while ((((short *)0x800879B4u))[(iVar8 * 0x10000 >> 0x10) * 6] != -1);
  }
  iVar8 = (int)param_2;
  if (iVar8 < 0) {
    if (((int *)P(P(*(u32 *)0x800953A4u))) != (int *)P(0x0)) {
      Mem_Free(P((int)((int *)P(P(*(u32 *)0x800953A4u)))));
      *(u32 *)0x800953A4u /*=A()*/ = (int *)P(0x0);
    }
    if (((int *)P(P(*(u32 *)0x800953A8u))) != (int *)P(0x0)) {
      Mem_Free(P((int)((int *)P(P(*(u32 *)0x800953A8u)))));
      *(u32 *)0x800953A8u /*=A()*/ = (int *)P(0x0);
    }
    if (((int *)P(P(*(u32 *)0x800953ACu))) != (int *)P(0x0)) {
      Mem_Free(P((int)((int *)P(P(*(u32 *)0x800953ACu)))));
      *(u32 *)0x800953ACu /*=A()*/ = (int *)P(0x0);
    }
  }
  else {
    if (((int *)P(P(*(u32 *)0x800953ACu))) != (int *)P(0x0)) {
      Mem_Free(P((int)((int *)P(P(*(u32 *)0x800953ACu)))));
    }
    (*(short *)0x80095656u) = param_2;
    sprintf(FRAME_ARR(char, 104, 0),((char *)0x800116CCu /* "%sSTAGE%d.AMD" */),((char *)0x800116DCu /* "K:\\WORK\\CDIMAGE\\HUMAN\\" */),iVar8);
    puVar3 = func_80018640(FRAME_ARR(char, 104, 0));
    *(u32 *)0x800953ACu /*=A()*/ = func_8001B898((int *)P(puVar3));
    if (iVar8 != 0) {
      if (((int *)P(P(*(u32 *)0x800953A4u))) == (int *)P(0x0)) {
        puVar3 = func_80018640(((char *)0x800116F4u /* "K:\\WORK\\CDIMAGE\\HUMAN\\COMMON.AMD" */));
        *(u32 *)0x800953A4u /*=A()*/ = func_8001B898((int *)P(puVar3));
        func_8001B988(((u16 *)0x80084CD8u));
      }
      if (((int *)P(P(*(u32 *)0x800953A8u))) != (int *)P(0x0)) {
        if (param_1 != (*(short *)0x80095654u)) {
          Mem_Free(P((int)((int *)P(P(*(u32 *)0x800953A8u)))));
          *(u32 *)0x800953A8u /*=A()*/ = (int *)P(0x0);
        }
        if (((int *)P(P(*(u32 *)0x800953A8u))) != (int *)P(0x0)) {
          return;
        }
      }
      if (param_1 == 0) {
        pcVar1 = ((char *)0x80011718u /* "K:\\WORK\\CDIMAGE\\HUMAN\\RIKIMARU.AMD" */);
      }
      else {
        pcVar1 = ((char *)0x8001173Cu /* "K:\\WORK\\CDIMAGE\\HUMAN\\AYAME.AMD" */);
      }
      (*(short *)0x80095654u) = param_1;
      puVar3 = func_80018640(pcVar1);
      *(u32 *)0x800953A8u /*=A()*/ = func_8001B898((int *)P(puVar3));
    }
  }
  return;
}

/* PS1 0x800297E0 */
int func_800297E0(u16 param_1,int param_2)
{
  u16 uVar1;
  u16 uVar2;
  u32 *puVar3;
  u16 *puVar4;
  short sVar5;
  int iVar6;
  iVar6 = 0;
  if ((*(u16 *)0x80086BD0u) != 0xffff) {
    puVar4 = ((u16 *)0x80086BD0u);
    uVar2 = (*(u16 *)0x80086BD0u);
    do {
      puVar4 = puVar4 + 0xc;
      if (uVar2 == param_1) break;
      uVar2 = *puVar4;
      iVar6 = iVar6 + 1;
    } while (uVar2 != 0xffff);
  }
  *(u16 *)P(param_2 + 6) = (((u16 *)0x80086BD4u))[iVar6 * 0xc];
  *(u16 *)P(param_2 + 0xc) = (((u16 *)0x80086BD8u))[iVar6 * 0xc];
  *(u16 *)P(param_2 + 0xe) = (((u16 *)0x80086BDAu))[iVar6 * 0xc];
  if (*(int *)P((int)(((u32 *)0x80086BDCu))[iVar6 * 6] + 4) == 0) {
    func_8001B988((short *)P((((u32 *)0x80086BDCu))[iVar6 * 6]));
  }
  puVar3 = func_8001BA14(*(u32 *)P(param_2 + 0x58),(u32)(((u32 *)0x80086BDCu))[iVar6 * 6]);
  *(u32 *)P(param_2 + 0x5c) = A(puVar3);
  uVar1 = *(u16 *)P(iVar6 * 0x18 + -0x7ff7942a);
  *(u16 *)P(param_2 + 10) = uVar1;
  *(u16 *)P(param_2 + 8) = uVar1;
  sVar5 = -1;
  if (1 < param_1) {
    puVar4 = ((u16 *)P(*(u32 *)P(((u8 *)0x8008CE30u) + (*(short *)0x80095650u) * 4)));
    sVar5 = 0;
    if (*puVar4 != param_1) {
      uVar2 = *puVar4;
      do {
        if (uVar2 == 0xffff) break;
        puVar4 = puVar4 + 1;
        uVar2 = *puVar4;
        sVar5 = sVar5 + 1;
      } while (uVar2 != param_1);
    }
  }
  *(short *)P(param_2 + 0xac) = (sVar5 + 6) * 0x10;
  return param_2;
}

/* PS1 0x80029954 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80029954(u16 param_1,int param_2,int param_3,int param_4,u16 param_5)
{
  u8 __frame[144] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  int iVar2;
  u16 *puVar3;
  int iVar4;
  u32 *puVar5;
  short *psVar6;
  iVar4 = 0;
  if ((*(u16 *)0x80086BD0u) != 0xffff) {
    puVar3 = ((u16 *)0x80086BD0u);
    uVar1 = (*(u16 *)0x80086BD0u);
    do {
      puVar3 = puVar3 + 0xc;
      if (uVar1 == param_1) break;
      uVar1 = *puVar3;
      iVar4 = iVar4 + 1;
    } while (uVar1 != 0xffff);
    if ((((u16 *)0x80086BD0u))[iVar4 * 0xc] != 0xFFFF) goto LAB_80029a04;
  }
  Fatal("func_80029954");
LAB_80029a04:
  psVar6 = (short *)P((u16 *)0x80086BD0u);
  puVar5 = (u32 *)P((((u32 *)0x80086BE4u))[iVar4 * 6]);
  if (puVar5 == (u32 *)P(0x0)) {
    sprintf(FRAME_ARR(char, 104, 0),((char *)0x80011774u /* "%s%s.MAD" */),((char *)0x800116DCu /* "K:\\WORK\\CDIMAGE\\HUMAN\\" */),(((u32 *)0x80086BE0u))[iVar4 * 6]
           );
    puVar5 = func_80018640(FRAME_ARR(char, 104, 0));
    (((u32 *)0x80086BE4u))[iVar4 * 6] = puVar5;
    if ((*(u16 *)0x80086BD0u) != 0xffff) {
      do {
        iVar2 = strcmp((((u32 *)0x80086BE0u))[iVar4 * 6],((char *)P(*(u32 *)P(psVar6 + 8))));
        if (iVar2 == 0) {
          *(u32 *)P(psVar6 + 10) = A(puVar5);
        }
        psVar6 = psVar6 + 0xc;
      } while (*psVar6 != -1);
    }
  }
  iVar4 = func_800273CC(param_1,(int)puVar5);
  psVar6 = ((short *)P(P(*(u32 *)0x8009538Cu)));
  *(int *)P(iVar4 + 0x78) = param_2;
  *(int *)P(*(int *)P(iVar4 + 0x58) + 0x18) = param_2;
  iVar2 = func_80019040(psVar6,param_2,param_3,param_4,1);
  *(int *)P(*(int *)P(iVar4 + 0x58) + 0x1c) = iVar2;
  *(int *)P(iVar4 + 0x7c) = param_4;
  *(int *)P(*(int *)P(iVar4 + 0x58) + 0x20) = param_4;
  *(u16 *)P(*(int *)P(iVar4 + 0x58) + 0x52) = param_5;
  Coord_ApplyRotation(((u32 *)P(*(u32 *)P(iVar4 + 0x58))));
  if (param_1 == 0x87) {
    *(u8 *)P(iVar4 + 0xb7) = 1;
  }
  if ((short)param_1 < 0x8b) {
    if ((0x80 < (short)param_1) || (((short)param_1 < 2 && (-1 < (short)param_1)))) {
      *(u16 *)P(iVar4 + 4) = *(u16 *)P(iVar4 + 4) | 2;
      func_8002A31C(iVar4,1);
      func_80026A3C(iVar4,0x501,1);
    }
  }
  else if (((short)param_1 < 0xa8) && (0xa5 < (short)param_1)) {
    *(u16 *)P(iVar4 + 4) = *(u16 *)P(iVar4 + 4) | 0x20;
  }
  return iVar4;
}

/* PS1 0x80029BCC */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80029BCC(int param_1,int param_2,short param_3,short param_4,u16 param_5)
{
  u8 __frame[128] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  u32 *puVar3;
  GsCOORDINATE2 *base;
  int iVar4;
  u16 uVar5;
  if (-1 < param_4) {
    uVar5 = 0;
    if ((*(short *)0x80087C06u) != -1) {
      iVar1 = 0;
      do {
        if ((((short *)0x80087C06u))[(iVar1 >> 0x10) * 0xc] == param_3) {
          *(u16 *)P(param_1 + param_4 * 2 + 0x90) = uVar5;
          break;
        }
        uVar5 = uVar5 + 1;
        iVar1 = (u32)uVar5 << 0x10;
      } while ((((short *)0x80087C06u))[(short)uVar5 * 0xc] != -1);
    }
  }
  if ((-1 < (int)((u32)param_5 << 0x10)) && (iVar1 = 0, (*(short *)0x800879B4u) != -1)) {
    iVar2 = 0;
    do {
      iVar4 = iVar1 << 0x10;
      if ((((short *)0x800879B4u))[(iVar2 >> 0x10) * 6] == param_3) goto LAB_80029d10;
      iVar1 = iVar1 + 1;
      iVar2 = iVar1 * 0x10000;
    } while ((((short *)0x800879B4u))[(iVar1 * 0x10000 >> 0x10) * 6] != -1);
    iVar4 = iVar1 * 0x10000;
LAB_80029d10:
    iVar4 = iVar4 >> 0x10;
    if ((((short *)0x800879B4u))[iVar4 * 6] != -1) {
      if ((((u32 *)0x800879B8u))[iVar4 * 3] == 0) {
        sprintf(FRAME_ARR(char, 104, 0),((char *)0x80011780u /* "%s%s.TMD" */),((char *)0x8001178Cu /* "K:\\WORK\\CDIMAGE\\HUMAN\\WEAPON\\" */),
                (((u32 *)0x800879B0u))[iVar4 * 3]);
        puVar3 = func_80018640(FRAME_ARR(char, 104, 0));
        (((u32 *)0x800879B8u))[iVar4 * 3] = puVar3;
      }
      base = (GsCOORDINATE2 *)P(func_80017C74((((u32 *)0x800879B8u))[iVar4 * 3]));
      *(u32 *)P(param_1 + ((int)((u32)param_5 << 0x10) >> 0xe) + 0x94) = A(base);
      GsInitCoordinate2(((GsCOORDINATE2 *)P(*(u32 *)P(((param_2 << 0x10) >> 0xe) + *(int *)P(*(int *)P(param_1 + 0x58) + 0x68)))),
                        base);
    }
  }
  return;
}

/* PS1 0x80029DC0 */
void func_80029DC0(short *param_1)
{
  int iVar1;
  u32 uVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  u16 uVar6;
  param_1[0x49] = -1;
  param_1[0x48] = -1;
  iVar3 = 0;
  do {
    iVar1 = iVar3 + 1;
    *(u32 *)P((int)param_1 + ((iVar3 << 0x10) >> 0xe) + 0x94) = 0;
    iVar3 = iVar1;
  } while (iVar1 * 0x10000 >> 0x10 < 4);
  iVar3 = 0;
  sVar5 = 0;
  sVar4 = (*(short *)0x80086BD0u);
  while (sVar4 != *param_1) {
    iVar3 = iVar3 + 1;
    sVar5 = (short)iVar3;
    sVar4 = (((short *)0x80086BD0u))[(iVar3 * 0x10000 >> 0x10) * 0xc];
  }
  sVar4 = (((u16 *)0x80086BD2u))[sVar5 * 0xc];
  param_1[0x47] = sVar4;
  uVar2 = (u32)(short)(sVar4 + -1);
  if (0x34 < uVar2) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar2) {
  case 0:
  case 1:
    func_80029BCC((int)param_1,0,param_1[0x47],1,0xffff);
  case 2:
    iVar3 = 0;
    sVar5 = 0;
    sVar4 = param_1[0x47];
    uVar6 = 0xffff;
    break;
  case 4:
  case 6:
    func_80029BCC((int)param_1,0,param_1[0x47] + 1,-1,0);
  case 3:
    func_80029BCC((int)param_1,0xd,param_1[0x47],0,2);
    iVar3 = 0xe;
    sVar5 = 1;
    sVar4 = param_1[0x47];
    uVar6 = 3;
    break;
  default:
    goto switchD_80029eb0_caseD_6;
  case 9:
  case 0x1f:
    func_80029BCC((int)param_1,0xd,param_1[0x47],0,0);
    sVar5 = 1;
    sVar4 = param_1[0x47];
    uVar6 = 1;
    goto LAB_8002a208;
  case 0x11:
    func_80029BCC((int)param_1,0xe,1,1,0xffff);
  case 8:
  case 0xf:
  case 0x10:
  case 0x21:
  case 0x22:
  case 0x23:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
    iVar3 = 0xd;
    sVar4 = param_1[0x47];
    sVar5 = 0;
    uVar6 = 0;
    break;
  case 0x13:
    func_80029BCC((int)param_1,0xd,0x14,0,2);
    iVar3 = 1;
    sVar4 = 0x15;
    sVar5 = -1;
    uVar6 = 0;
    break;
  case 0x15:
  case 0x18:
  case 0x1b:
    func_80029BCC((int)param_1,0,param_1[0x47] + 1,-1,1);
    func_80029BCC((int)param_1,0,param_1[0x47] + 2,-1,0);
    *(int *)P(*(int *)P(param_1 + 0x4a) + 0x18) = ((int)param_1[6] / 3) * 0x10000 >> 0x10;
    *(u32 *)P(*(int *)P(param_1 + 0x4a) + 0x1c) = 0;
    *(u32 *)P(*(int *)P(param_1 + 0x4a) + 0x20) = 0;
    *(int *)P(*(int *)P(param_1 + 0x4c) + 0x18) = ((int)param_1[6] / 3) * 0x10000 >> 0x10;
    *(u32 *)P(*(int *)P(param_1 + 0x4c) + 0x1c) = 0;
    *(u32 *)P(*(int *)P(param_1 + 0x4c) + 0x20) = 0;
  case 0xb:
  case 0x12:
    iVar3 = 0xd;
    sVar5 = 0;
    sVar4 = param_1[0x47];
    uVar6 = 2;
    break;
  case 0x1e:
    func_80029BCC((int)param_1,0xd,0x1f,0,2);
    func_80029BCC((int)param_1,0xe,0x1f,1,3);
    iVar3 = 0;
    sVar4 = 0x2d;
    sVar5 = -1;
    uVar6 = 0;
    break;
  case 0x29:
    func_80029BCC((int)param_1,0xd,0x2a,0,2);
    func_80029BCC((int)param_1,0xe,0x2b,-1,1);
    iVar3 = 0xe;
    sVar4 = 0x2c;
    sVar5 = -1;
    uVar6 = 0;
    break;
  case 0x2f:
  case 0x30:
    iVar3 = 0xd;
    sVar4 = param_1[0x47];
    sVar5 = -1;
    uVar6 = 0;
    break;
  case 0x31:
    sVar4 = 0;
    if (param_1[0x47] != 0x35) {
      sVar4 = -1;
    }
    func_80029BCC((int)param_1,0xd,param_1[0x47],sVar4,0);
    func_80029BCC((int)param_1,1,param_1[0x47] + 2,-1,1);
    sVar5 = -1;
    sVar4 = param_1[0x47];
    uVar6 = 2;
LAB_8002a208:
    sVar4 = sVar4 + 1;
    iVar3 = 0xe;
  }
  func_80029BCC((int)param_1,iVar3,sVar4,sVar5,uVar6);
switchD_80029eb0_caseD_6:
  return;
}

