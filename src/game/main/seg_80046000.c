/* MAIN.EXE 0x80046000-0x80048000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80046448 */
/*CHECK 7 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80046448(u32 *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[96] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  char cVar1;
  u8 bVar2;
  u32 *puVar3;
  int bVar4;
  int iVar5;
  u32 *puVar6;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  GsCOORDINATE2 *pGVar7;
  u32 *puVar8;
  u32 *puVar9;
  u32 uVar10;
  u32 uVar11;
  u32 uVar12;
  u32 uVar13;
  u32 uVar14;
  u32 uVar15;
  u8 *puVar16;
  u8 *puVar17;
  GsCOORDINATE2 *pGVar18;
  pGVar18 = (GsCOORDINATE2 *)P(param_1[1]);
  if (*(char *)P(param_1 + 0x15) == -1) {
    func_800384AC(param_1[0x13]);
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  func_8003D55C((int)param_1,param_1 + 8);
  cVar1 = *(char *)P(param_1 + 0x14);
  *(char *)P(param_1 + 0x14) = cVar1 + -1;
  if ((char)(cVar1 + -1) == '\0') {
    func_80019BAC(param_1[4]);
    iVar5 = func_80019A74(param_1[4]);
    iVar5 = (int)(short)iVar5;
    (((u16 *)0x800B9D74u))[iVar5 * 0x3c] = 0;
    (((u16 *)0x800B9D78u))[iVar5 * 0x3c] = 0;
    (((u16 *)0x800B9D76u))[iVar5 * 0x3c] = 0;
    (((u16 *)0x800B9D80u))[iVar5 * 0x3c] = 300;
    (((u16 *)0x800B9D7Eu))[iVar5 * 0x3c] = 300;
    (((u16 *)0x800B9D7Cu))[iVar5 * 0x3c] = 300;
    (((u32 *)0x800B9D84u))[iVar5 * 0x1e] = 1;
    *(u16 *)P(((u8 *)0x800B9D82u) + iVar5 * 0x78) = 1;
    *(u16 *)P(param_1 + 7) = 300;
    *(u16 *)P((int)param_1 + 0x1e) = 0;
    param_1[5] = 1;
    param_1[6] = 0;
  }
  uVar11 = (*(u32 *)0x80095358u);
  *(u16 *)P(param_1[4] + 0x50) = 0;
  *(short *)P(param_1[4] + 0x52) = (short)uVar11 * 0x2aa;
  *(u16 *)P(param_1[4] + 0x54) = 0;
  Coord_ApplyRotation((u32 *)P(param_1[4]));
  puVar6 = (u32 *)P(param_1[4]);
  puVar9 = puVar6 + 0x14;
  pGVar7 = pGVar18;
  do {
    uVar10 = puVar6[1];
    uVar12 = puVar6[2];
    uVar14 = puVar6[3];
    pGVar7->flg = *puVar6;
    *(u32 *)P((pGVar7->coord).m[0]) = uVar10;
    *(u32 *)P((pGVar7->coord).m[0] + 2) = uVar12;
    *(u32 *)P((pGVar7->coord).m[1] + 1) = uVar14;
    puVar6 = puVar6 + 4;
    pGVar7 = (GsCOORDINATE2 *)P((pGVar7->coord).m + 2);
  } while (puVar6 != puVar9);
  func_80016878(pGVar18);
  func_80037E48((u32 *)P(param_1[0x13]),1);
  if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
    iVar5 = -1;
  }
  else {
    iVar5 = func_80019FE8(param_1[4],0xffff);
    iVar5 = (int)(short)iVar5;
  }
  if ((iVar5 == -1) ||
     (bVar4 = func_80028E10((((u32 *)0x800B9D84u))[iVar5 * 0x1e]), CONCAT31(extraout_var,bVar4) == 0)) {
    if (*(char *)P(param_1 + 0x12) == '\0') {
      return;
    }
    bVar2 = *(u8 *)P((int)param_1 + 0x2a);
    if (bVar2 != 2) {
      if (bVar2 < 3) {
        if (bVar2 != 1) {
          return;
        }
        goto LAB_800467d4;
      }
      if (bVar2 == 3) {
        func_80033BE4((int *)P(param_1[4] + 0x18),0,0x19,10,10,0xffff00);
        func_8004ED58((int *)P(param_1[4] + 0x18),0x31);
        func_8002EEBC();
        return;
      }
      if (bVar2 != 4) {
        return;
      }
    }
    memset((u8 *)P(&FRAME(u32, 40)),'\0',0x28);
    FRAME(u32, 40) = param_1[2];
    FRAME(u32, 44) = *param_1;
    FRAME(s32, 48) = (pGVar18->coord).t[0];
    FRAME(s32, 52) = (pGVar18->coord).t[1];
    FRAME(s32, 56) = (pGVar18->coord).t[2];
    puVar3 = FRAME_ARR(u32, 10, 0);
    puVar17 = (u8 *)P(&FRAME(u32, 40));
    do {
      puVar16 = puVar17;
      puVar8 = puVar3;
      uVar11 = *(u32 *)P(puVar16 + 4);
      uVar13 = *(u32 *)P(puVar16 + 8);
      uVar15 = *(u32 *)P(puVar16 + 0xc);
      *puVar8 = *(u32 *)P(puVar16);
      puVar8[1] = uVar11;
      puVar8[2] = uVar13;
      puVar8[3] = uVar15;
      puVar17 = puVar16 + 0x10;
      puVar3 = puVar8 + 4;
    } while (puVar17 != FRAME_ARR(u8, 8, 72));
    uVar11 = *(u32 *)P(puVar16 + 0x14);
    puVar8[4] = *(u32 *)P(puVar17);
    puVar8[5] = uVar11;
    if ((u32)(param_1[3]) != (u32)(0x0)) {
      *(u8 *)P(param_1 + 0x15) = 0xff;
      PSX_CALL(int, (), (param_1[3]))(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,param_4);
      }
      *param_1 = 0;
      param_1[3] = 0;
    }
    func_8003DE34(FRAME_ARR(u32, 10, 0));
  }
  else {
    func_80033868((int *)P(param_1[4] + 0x18),0x4000,2);
    func_8004ED58((int *)P(param_1[4] + 0x18),0x30);
LAB_800467d4:
    if ((u32)(param_1[3]) != (u32)(0x0)) {
      *(u8 *)P(param_1 + 0x15) = 0xff;
      PSX_CALL(int, (), (param_1[3]))(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,param_4);
      }
      *param_1 = 0;
      param_1[3] = 0;
    }
  }
  return;
}

/* PS1 0x8004683C */
void func_8004683C(void)
{
  short sVar1;
  u16 uVar2;
  int bVar3;
  int iVar4;
  u32 uVar5;
  u32 *puVar6;
  int iVar7;
  puVar6 = ((u32 *)0x800BD808u);
  for (iVar7 = 0; iVar7 < 0x1e; iVar7 = iVar7 + 1) {
    if (puVar6[3] != 0) {
      bVar3 = false;
      iVar4 = abs((*(s32 *)0x800B5CD8u) - *(int *)P(puVar6[4] + 0x18));
      if ((iVar4 < 15000) &&
         (iVar4 = abs((*(s32 *)0x800B5CDCu) - *(int *)P(puVar6[4] + 0x1c)), iVar4 < 15000)) {
        iVar4 = abs((*(s32 *)0x800B5CE0u) - *(int *)P(puVar6[4] + 0x20));
        bVar3 = iVar4 < 15000;
      }
      if (bVar3) {
        if ((puVar6[6] != 0) && (sVar1 = *(short *)P(puVar6 + 7), sVar1 != 0)) {
          uVar2 = *(u16 *)P((int)puVar6 + 0x1e);
          uVar5 = puVar6[5];
          func_80019BAC(puVar6[4]);
          iVar4 = func_80019A74(puVar6[4]);
          iVar4 = (int)(short)iVar4;
          (((u16 *)0x800B9D74u))[iVar4 * 0x3c] = 0;
          (((u16 *)0x800B9D78u))[iVar4 * 0x3c] = 0;
          (((u16 *)0x800B9D76u))[iVar4 * 0x3c] = uVar2;
          (((u16 *)0x800B9D80u))[iVar4 * 0x3c] = sVar1;
          (((u16 *)0x800B9D7Eu))[iVar4 * 0x3c] = sVar1;
          (((u16 *)0x800B9D7Cu))[iVar4 * 0x3c] = sVar1;
          (((u32 *)0x800B9D84u))[iVar4 * 0x1e] = 1;
          *(short *)P(((u8 *)0x800B9D82u) + iVar4 * 0x78) = (short)uVar5;
          *(short *)P(puVar6 + 7) = sVar1;
          *(u16 *)P((int)puVar6 + 0x1e) = uVar2;
          puVar6[5] = uVar5;
          puVar6[6] = 0;
        }
      }
      else if ((puVar6[6] == 0) && (*(int *)P(puVar6[4] + 0x48) == 0)) {
        puVar6[6] = 1;
        func_80019BAC(puVar6[4]);
      }
    }
    puVar6 = puVar6 + 0x16;
  }
  return;
}

/* PS1 0x800469F4 */
/*CHECK 12 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800469F4(int param_1,int param_2)
{
  u8 __frame[88] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  short sVar2;
  FRAME(int, 8) = *(int *)P(*(int *)P(param_1 + 0x58) + 0x18);
  FRAME(int, 12) = *(int *)P(*(int *)P(param_1 + 0x58) + 0x1c) + -0x4b0;
  FRAME(int, 16) = *(int *)P(*(int *)P(param_1 + 0x58) + 0x20);
  FRAME(VECTOR, 40).vx = (*(int *)0x800121B8u);
  FRAME(VECTOR, 40).vy = (*(int *)0x800121BCu);
  FRAME(VECTOR, 40).vz = (*(int *)0x800121C0u);
  FRAME(VECTOR, 40).pad = (*(s32 *)0x800121C4u);
  FRAME(int, 0) = param_2;
  FRAME(int, 4) = param_1;
  memset(FRAME_ARR(u8, 16, 56),'\0',0x10);
  iVar1 = *(int *)P(FRAME(int, 4) + 0x58);
  if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar1) && ((*(int *)0x80088048u) == 1)) {
    func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 72),&FRAME(int, 76));
    sVar2 = 0;
  }
  else {
    FRAME(int, 72) = (int)*(short *)P(iVar1 + 0x50);
    sVar2 = *(short *)P(iVar1 + 0x54);
    FRAME(int, 76) = (int)*(short *)P(iVar1 + 0x52);
  }
  func_80039164(&FRAME(VECTOR, 40),(short)FRAME(int, 72),(short)FRAME(int, 76),sVar2);
  FRAME(int, 24) = FRAME(int, 8) + FRAME(VECTOR, 40).vx;
  FRAME(int, 28) = FRAME(int, 12) + FRAME(VECTOR, 40).vy;
  FRAME(int, 32) = FRAME(int, 16) + FRAME(VECTOR, 40).vz;
  func_80047EFC(&FRAME(int, 0));
  return;
}

/* PS1 0x80046B38 */
int func_80046B38(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  u32 *puVar3;
  int iVar4;
  int iVar5;
  u32 uVar6;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar7;
  iVar5 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar4 = (*(int *)0x8009577Cu) * 0x58;
    puVar7 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    iVar5 = iVar5 + 1;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80046c08;
  } while (iVar5 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar4] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar7);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar4] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar4],in_a3);
  }
  *puVar7 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_80046c08:
  if (puVar7 != (u32 *)P(0x0)) {
    uVar6 = *param_1;
    *puVar7 = param_1[1];
    iVar5 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_80046448;
    (((u8 *)0x800BD85Cu))[iVar4] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar6;
    *(u32 *)P(iVar5 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    uVar6 = (*(u32 *)0x80095BA0u);
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    *(u32 *)P(iVar4 + -0x7ff427f4) = uVar6;
    func_8003D744((int *)P(iVar4 + -0x7ff427d8),param_1 + 2,param_1 + 6,0x400,0x400,300);
    *(u8 *)P(iVar4 + -0x7ff427b0) = 0;
    puVar3 = func_800384F0(*(u32 *)P(iVar4 + -0x7ff427f4),10);
    *(u32 *)P(iVar4 + -0x7ff427ac) = A(puVar3);
    *(u16 *)P(puVar3 + 1) = 0x14;
    *(u16 *)P((int)puVar3 + 6) = 0;
    *(u16 *)P(puVar3 + 2) = 0;
    *(u16 *)P(puVar3 + 3) = 0xffec;
    *(u16 *)P((int)puVar3 + 0xe) = 0;
    *(u16 *)P(puVar3 + 4) = 0;
    *(u8 *)P(iVar4 + -0x7ff427a8) = 5;
  }
  return puVar7 != (u32 *)P(0x0);
}

/* PS1 0x80046D18 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80046D18(GsCOORDINATE2 *param_1,MATRIX *param_2)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  MATRIX *pMVar17;
  GsGetLw(param_1,&FRAME(MATRIX, 0));
  iVar15 = 0x1000;
  iVar13 = 0;
  iVar14 = 0;
  pMVar17 = &FRAME(MATRIX, 0);
  for (iVar16 = 0; iVar16 < 3; iVar16 = iVar16 + 1) {
    iVar10 = (int)pMVar17->m[0][0];
    iVar1 = iVar15 * iVar10;
    if (iVar10 == 0) {
      iVar10 = 0x1000;
      iVar1 = iVar15 * 0x1000;
    }
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    iVar15 = iVar1 >> 0xc;
    iVar7 = 0;
    iVar1 = iVar13;
    do {
      psVar4 = (short *)P((int)FRAME(MATRIX, 0).m[0] + iVar1);
      iVar2 = (int)*psVar4 << 0xc;
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar2 == -0x80000000)) {
        trap(0x1800);
      }
      iVar7 = iVar7 + 1;
      *psVar4 = (short)(iVar2 / iVar10);
      iVar1 = iVar1 + 2;
    } while (iVar7 < 3);
    if (iVar10 == 0) {
      trap(0x1c00);
    }
    iVar2 = 0;
    FRAME(int, 32) = iVar13;
    pMVar17->m[0][0] = (short)(0x1000000 / iVar10);
    iVar1 = iVar14;
    for (iVar7 = 0; iVar7 < 3; iVar7 = iVar7 + 1) {
      psVar4 = (short *)P((int)FRAME(MATRIX, 0).m[0] + iVar1);
      if (iVar7 != iVar16) {
        iVar8 = 0;
        iVar12 = (int)*psVar4;
        iVar11 = iVar12 * -0x1000;
        iVar6 = iVar2;
        iVar9 = FRAME(int, 32);
        do {
          if (iVar8 == iVar16) {
            if (iVar10 == 0) {
              trap(0x1c00);
            }
            if ((iVar10 == -1) && (iVar11 == -0x80000000)) {
              trap(0x1800);
            }
            *psVar4 = (short)(iVar11 / iVar10);
          }
          else {
            iVar3 = *(short *)P((int)FRAME(MATRIX, 0).m[0] + iVar9) * iVar12;
            psVar5 = (short *)P((int)FRAME(MATRIX, 0).m[0] + iVar6);
            if (iVar3 < 0) {
              iVar3 = iVar3 + 0xfff;
            }
            *psVar5 = *psVar5 - (short)(iVar3 >> 0xc);
          }
          iVar9 = iVar9 + 2;
          iVar8 = iVar8 + 1;
          iVar6 = iVar6 + 2;
        } while (iVar8 < 3);
      }
      iVar1 = iVar1 + 6;
      iVar2 = iVar2 + 6;
    }
    iVar13 = iVar13 + 6;
    iVar14 = iVar14 + 2;
    pMVar17 = (MATRIX *)P(pMVar17->m[1] + 1);
  }
  if (iVar15 - 0x800U < 0x801) {
    MulMatrix(&FRAME(MATRIX, 0),param_2);
    *(u32 *)P(param_2->m[0]) = (*(u32 *)P((u8 *)P(&FRAME(MATRIX, 0).m[0]) + 0));
    *(u32 *)P(param_2->m[0] + 2) = (*(u32 *)P((u8 *)P(&FRAME(MATRIX, 0).m) + 4));
    *(u32 *)P(param_2->m[1] + 1) = (*(u32 *)P((u8 *)P(&FRAME(MATRIX, 0).m[1]) + 2));
    *(u32 *)P(param_2->m[2]) = (*(u32 *)P((u8 *)P(&FRAME(MATRIX, 0).m[2]) + 0));
    *(u32 *)P(param_2->m[2] + 2) = (*(u32 *)P((u8 *)P(&FRAME(MATRIX, 0)) + 16));
    param_2->t[0] = FRAME(MATRIX, 0).t[0];
    param_2->t[1] = FRAME(MATRIX, 0).t[1];
    param_2->t[2] = FRAME(MATRIX, 0).t[2];
  }
  return;
}

/* PS1 0x80046F94 */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80046F94(u32 *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  char cVar1;
  int bVar2;
  int iVar3;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 pcVar4;   /* code address */
  int *piVar5;
  u8 bVar6;
  u32 *puVar7;
  u32 *puVar8;
  u32 uVar9;
  u32 uVar10;
  u32 uVar11;
  u32 *puVar12;
  GsCOORDINATE2 *pGVar13;
  int iVar14;
  GsCOORDINATE2 *pGVar15;
  pGVar15 = (GsCOORDINATE2 *)P(param_1[1]);
  if (*(char *)P(param_1 + 0x15) == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar6 = *(u8 *)P(param_1 + 0x15);
  if (bVar6 == 1) {
    cVar1 = *(char *)P(param_1 + 0x13);
    *(char *)P(param_1 + 0x13) = cVar1 + -1;
    if ((char)(cVar1 + -1) == '\0') {
      *(u8 *)P(param_1 + 0x13) = 0xf;
      *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
    }
  }
  else if (bVar6 < 2) {
    if (bVar6 == 0) {
      FRAME(int, 0) = *(int *)P(param_1[4] + 0x18);
      FRAME(u32, 4) = *(u32 *)P(param_1[4] + 0x1c);
      FRAME(u32, 8) = *(u32 *)P(param_1[4] + 0x20);
      func_8003D55C((int)param_1,param_1 + 8);
      cVar1 = *(char *)P(param_1 + 0x13);
      *(char *)P(param_1 + 0x13) = cVar1 + -1;
      if ((char)(cVar1 + -1) == '\0') {
        func_80019BAC(param_1[4]);
        iVar3 = func_80019A74(param_1[4]);
        iVar3 = (int)(short)iVar3;
        (((u16 *)0x800B9D74u))[iVar3 * 0x3c] = 0;
        (((u16 *)0x800B9D78u))[iVar3 * 0x3c] = 0;
        (((u16 *)0x800B9D76u))[iVar3 * 0x3c] = 0;
        (((u16 *)0x800B9D80u))[iVar3 * 0x3c] = 300;
        (((u16 *)0x800B9D7Eu))[iVar3 * 0x3c] = 300;
        (((u16 *)0x800B9D7Cu))[iVar3 * 0x3c] = 300;
        (((u32 *)0x800B9D84u))[iVar3 * 0x1e] = 1;
        *(u16 *)P(((u8 *)0x800B9D82u) + iVar3 * 0x78) = 1;
        *(u16 *)P(param_1 + 7) = 300;
        *(u16 *)P((int)param_1 + 0x1e) = 0;
        param_1[5] = 1;
        param_1[6] = 0;
      }
      if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
        iVar3 = -1;
      }
      else {
        iVar3 = func_80019FE8(param_1[4],0xffff);
        iVar3 = (int)(short)iVar3;
      }
      if (iVar3 == -1) {
        if ((*(char *)P(param_1 + 0x12) != '\0') && (*(char *)P((int)param_1 + 0x2a) != '\0')) {
          if (*(char *)P((int)param_1 + 0x2a) != '\x01') {
            func_8004ED58((int *)P(param_1[4] + 0x18),0x31);
            func_80033BE4((int *)P(param_1[4] + 0x18),0,0x19,0x1e,0x1e,0xffff00);
            *(u8 *)P(param_1 + 0x13) = 0x1e;
            *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
            func_80019BAC(param_1[4]);
            return;
          }
          pcVar4 = (u32)(param_1[3]);
          if (pcVar4 == (u32)(0x0)) {
            return;
          }
          *(u8 *)P(param_1 + 0x15) = 0xff;
LAB_80047418:
          PSX_CALL(int, (), pcVar4)(param_1);
          func_80019BAC(param_1[4]);
          if (*(u8 *)P(param_1 + 0x15) != 0) {
            AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                         (u32)*(u8 *)P(param_1 + 0x15),param_4);
          }
          *param_1 = 0;
          param_1[3] = 0;
          return;
        }
      }
      else {
        iVar14 = (((u32 *)0x800B9D84u))[iVar3 * 0x1e];
        bVar2 = func_80028E10(iVar14);
        if (CONCAT31(extraout_var,bVar2) != 0) {
          if ((*(u16 *)P(((u8 *)0x800B9D82u) + iVar3 * 0x78) & 1) != 0) {
            pcVar4 = (u32)(param_1[3]);
            if (pcVar4 == (u32)(0x0)) {
              return;
            }
            *(u8 *)P(param_1 + 0x15) = 0xff;
            goto LAB_80047418;
          }
          puVar12 = ((u32 *)P(*(u32 *)P(*(int *)P(iVar14 + 0x58) + 0x68)));
          if (0 < *(short *)P(*(int *)P(iVar14 + 0x58) + 100)) {
            iVar3 = rand();
            iVar14 = (int)*(short *)P(*(int *)P(iVar14 + 0x58) + 100);
            if (iVar14 == 0) {
              trap(0x1c00);
            }
            if ((iVar14 == -1) && (iVar3 == -0x80000000)) {
              trap(0x1800);
            }
            puVar12 = puVar12 + iVar3 % iVar14;
          }
          pGVar13 = (GsCOORDINATE2 *)P(*puVar12);
          piVar5 = (int *)P(func_800178D8(pGVar13,0,0,0));
          func_80033868(piVar5,0x6000,2);
          piVar5 = (int *)P(func_800178D8(pGVar13,0,0,0));
          func_8004ED58(piVar5,0x30);
          func_80046D18(pGVar13,(MATRIX *)P(param_1[4] + 4));
          *(u32 *)P(param_1[4]) = 0;
          *(u32 *)P(param_1[4] + 0x48) = A(pGVar13);
          *(u32 *)P(param_1[4] + 0x18) = 0;
          *(u32 *)P(param_1[4] + 0x1c) = 0;
          *(u32 *)P(param_1[4] + 0x20) = 0;
          *(u8 *)P(param_1 + 0x13) = 0x78;
          *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
          func_80019BAC(param_1[4]);
          goto LAB_80047464;
        }
      }
      FRAME(int, 16) = *(int *)P(param_1[4] + 0x18);
      FRAME(u32, 20) = *(u32 *)P(param_1[4] + 0x1c);
      FRAME(u32, 24) = *(u32 *)P(param_1[4] + 0x20);
      func_80038DB0(&FRAME(int, 0),&FRAME(int, 16),(s32 *)P(FRAME_ARR(u16, 2, 32)),(s32 *)P(FRAME_ARR(u16, 2, 36)));
      *(u16 *)P(param_1[4] + 0x50) = FRAME_ARR(u16, 2, 32)[0];
      *(u16 *)P(param_1[4] + 0x52) = FRAME_ARR(u16, 2, 36)[0];
      *(short *)P(param_1[4] + 0x54) = (short)((*(int *)0x80095358u) << 8);
      Coord_ApplyRotation((u32 *)P(param_1[4]));
    }
  }
  else if (bVar6 == 2) {
    cVar1 = *(char *)P(param_1 + 0x13);
    bVar6 = cVar1 - 1;
    *(u8 *)P(param_1 + 0x13) = bVar6;
    if (cVar1 == '\x01') {
      pcVar4 = (u32)(param_1[3]);
      if (pcVar4 == (u32)(0x0)) {
        return;
      }
      *(u8 *)P(param_1 + 0x15) = 0xff;
      goto LAB_80047418;
    }
    if ((bVar6 & 1) != 0) {
      return;
    }
  }
LAB_80047464:
  puVar8 = (u32 *)P(param_1[4]);
  puVar7 = puVar8 + 0x14;
  pGVar13 = pGVar15;
  do {
    uVar9 = puVar8[1];
    uVar10 = puVar8[2];
    uVar11 = puVar8[3];
    pGVar13->flg = *puVar8;
    *(u32 *)P((pGVar13->coord).m[0]) = uVar9;
    *(u32 *)P((pGVar13->coord).m[0] + 2) = uVar10;
    *(u32 *)P((pGVar13->coord).m[1] + 1) = uVar11;
    puVar8 = puVar8 + 4;
    pGVar13 = (GsCOORDINATE2 *)P((pGVar13->coord).m + 2);
  } while (puVar8 != puVar7);
  func_80016878(pGVar15);
  return;
}

/* PS1 0x800474C4 */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_800474C4(u32 *param_1)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  int *piVar6;
  u32 *puVar7;
  func_80038DB0(param_1 + 2,param_1 + 6,(s32 *)P(FRAME_ARR(short, 2, 24)),(s32 *)P(FRAME_ARR(u16, 2, 28)));
  FRAME(u16, 4) = 0;
  FRAME(short, 0) = FRAME_ARR(short, 2, 24)[0];
  FRAME(u16, 2) = FRAME_ARR(u16, 2, 28)[0];
  piVar6 = FRAME_ARR(int, 4, 8);
  func_8003C36C(param_1[1],&FRAME(short, 0),param_1 + 2,piVar6);
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar7 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    iVar4 = iVar4 + 1;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_800475d4;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar7);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],piVar6);
  }
  *puVar7 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_800475d4:
  if (puVar7 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar7 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_80046F94;
    (((u8 *)0x800BD85Cu))[iVar3] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar5;
    *(u32 *)P(iVar4 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    uVar5 = (*(u32 *)0x80095BA4u);
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    *(u32 *)P(iVar3 + -0x7ff427f4) = uVar5;
    func_8003D744((int *)P(iVar3 + -0x7ff427d8),param_1 + 2,FRAME_ARR(int, 4, 8),0,0x800,300);
    *(u8 *)P(iVar3 + -0x7ff427ac) = 5;
  }
  return puVar7 != (u32 *)P(0x0);
}

/* PS1 0x800476AC */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800476AC(int *param_1,u32 param_2,u32 param_3,int param_4)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  u32 uVar3;
  int bVar4;
  char cVar5;
  int iVar6;
  u32 pcVar7;   /* code address */
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 extraout_var_00 = 0;  /* upper bytes of the return register */
  int iVar8;
  GsCOORDINATE2 *pGVar9;
  int iVar10;
  u32 *puVar11;
  u32 *puVar12;
  u32 uVar13;
  u32 uVar14;
  u32 uVar15;
  int *piVar16;
  GsCOORDINATE2 *pGVar17;
  int iVar18;
  pGVar17 = (GsCOORDINATE2 *)P(param_1[1]);
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar2 = *(u8 *)P(param_1 + 0x15);
  if (bVar2 == 1) {
    iVar6 = -1;
    if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) != 0) {
      iVar6 = func_80019FE8(param_1[4],0xffff);
      iVar6 = (int)(short)iVar6;
    }
    if ((iVar6 != -1) &&
       (bVar4 = func_80028E10((((u32 *)0x800B9D84u))[iVar6 * 0x1e]), CONCAT31(extraout_var,bVar4) != 0)) {
      func_80019BAC(param_1[4]);
      iVar6 = func_80019A74(param_1[4]);
      iVar6 = (int)(short)iVar6;
      (((u16 *)0x800B9D74u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D78u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D76u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D80u))[iVar6 * 0x3c] = 0x5dc;
      (((u16 *)0x800B9D7Eu))[iVar6 * 0x3c] = 0x5dc;
      (((u16 *)0x800B9D7Cu))[iVar6 * 0x3c] = 0x5dc;
      (((u32 *)0x800B9D84u))[iVar6 * 0x1e] = 1;
      *(u16 *)P(((u8 *)0x800B9D82u) + iVar6 * 0x78) = 1;
      *(u16 *)P(param_1 + 7) = 0x5dc;
      *(u16 *)P((int)param_1 + 0x1e) = 0;
      param_1[5] = 1;
      param_1[6] = 0;
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
    }
  }
  else if (bVar2 < 2) {
    if (bVar2 == 0) {
      iVar6 = param_1[4];
      param_4 = *(int *)P(iVar6 + 0x20);
      iVar6 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*(int *)P(iVar6 + 0x18),*(int *)P(iVar6 + 0x1c),param_4,1);
      *(int *)P(param_1[4] + 0x1c) = iVar6;
      if ((*(int *)P(param_1[4] + 0x1c) == -0x80000000) ||
         ((*(u16 *)P((*(int *)0x80095B2Cu) + 0xc) & 4) != 0)) {
        cVar5 = *(char *)P(*param_1 + param_1[2] + 0xb4);
        if (cVar5 != -1) {
          *(char *)P(*param_1 + param_1[2] + 0xb4) = cVar5 + '\x01';
        }
        pcVar7 = (u32)(param_1[3]);
        if (pcVar7 == (u32)(0x0)) {
          return;
        }
        *(u8 *)P(param_1 + 0x15) = 0xff;
LAB_80047ca4:
        PSX_CALL(int, (), pcVar7)(param_1);
        func_80019BAC(param_1[4]);
        if (*(u8 *)P(param_1 + 0x15) != 0) {
          AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                       (u32)*(u8 *)P(param_1 + 0x15),param_4);
        }
        *param_1 = 0;
        param_1[3] = 0;
        return;
      }
      func_80019BAC(param_1[4]);
      iVar6 = func_80019A74(param_1[4]);
      iVar6 = (int)(short)iVar6;
      (((u16 *)0x800B9D74u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D78u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D76u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D80u))[iVar6 * 0x3c] = 500;
      (((u16 *)0x800B9D7Eu))[iVar6 * 0x3c] = 500;
      (((u16 *)0x800B9D7Cu))[iVar6 * 0x3c] = 500;
      (((u32 *)0x800B9D84u))[iVar6 * 0x1e] = 1;
      *(u16 *)P(((u8 *)0x800B9D82u) + iVar6 * 0x78) = 8;
      *(u16 *)P(param_1 + 7) = 500;
      *(u16 *)P((int)param_1 + 0x1e) = 0;
      param_1[5] = 8;
      param_1[6] = 0;
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
    }
  }
  else if (bVar2 == 2) {
    psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x80095790u));
    FRAME(u32, 0) = (u32)(*(u32 *)0x80095790u);
    psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x80095794u));
    FRAME(u32, 4) = (u32)(*(u32 *)0x80095794u);
    memset((u8 *)P(&FRAME(int, 24)),'\0',0x10);
    FRAME(int, 8) = *(int *)P(param_1[4] + 0x18);
    FRAME(u32, 12) = *(u32 *)P(param_1[4] + 0x1c);
    FRAME(int, 16) = *(int *)P(param_1[4] + 0x20);
    FRAME(int, 20) = FRAME(int, 36);
    FRAME(int, 24) = FRAME(int, 8);
    FRAME(u32, 28) = FRAME(u32, 12);
    FRAME(int, 32) = FRAME(int, 16);
    func_80035D84(&FRAME(int, 8),(u16 *)P(&FRAME(u32, 0)));
    FRAME(u32, 0) = (u32)0xc8004b;
    (*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 0)) = 0x4b;
    func_80036038(&FRAME(int, 8),(u16 *)P(&FRAME(u32, 0)),10);
    FRAME(u32, 0) = (u32)0xfe700000;
    FRAME(u32, 4) = (u32)((u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 2)) << 0x10);
    func_80032D10(&FRAME(int, 8),(short *)P(&FRAME(u32, 0)),0x14,6);
    func_8004ED58(&FRAME(int, 8),0x25);
    *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
    *(u8 *)P(param_1 + 0xb) = 3;
    func_8002EEBC();
  }
  else if (bVar2 == 3) {
    if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
      iVar6 = -1;
    }
    else {
      iVar6 = func_80019FE8(param_1[4],0xffff);
      iVar6 = (int)(short)iVar6;
    }
    if (iVar6 != -1) {
      iVar18 = (((u32 *)0x800B9D84u))[iVar6 * 0x1e];
      bVar4 = func_80028E10(iVar18);
      iVar6 = 0;
      if (CONCAT31(extraout_var_00,bVar4) != 0) {
        bVar4 = true;
        while (bVar4) {
          piVar16 = ((int *)P(*(u32 *)P(*(int *)P(iVar18 + 0x58) + 0x68)));
          if (0 < *(short *)P(*(int *)P(iVar18 + 0x58) + 100)) {
            iVar8 = rand();
            iVar10 = (int)*(short *)P(*(int *)P(iVar18 + 0x58) + 100);
            if (iVar10 == 0) {
              trap(0x1c00);
            }
            if ((iVar10 == -1) && (iVar8 == -0x80000000)) {
              trap(0x1800);
            }
            piVar16 = piVar16 + iVar8 % iVar10;
          }
          param_4 = *piVar16;
          memset((u8 *)P(&FRAME(int, 16)),'\0',0x10);
          iVar6 = iVar6 + 1;
          iVar8 = rand();
          FRAME(int, 16) = iVar8 % 200 + -100;
          iVar8 = rand();
          FRAME(int, 20) = iVar8 % 200 + -100;
          iVar8 = rand();
          FRAME(int, 8) = iVar8 % 200 + -100;
          FRAME(u32, 0) = (u32)FRAME(int, 16);
          FRAME(u32, 4) = (u32)FRAME(int, 20);
          FRAME(u32, 12) = FRAME(u32, 28);
          FRAME(int, 24) = FRAME(int, 8);
          iVar8 = rand();
          func_800386F0((int *)P(&FRAME(u32, 0)),0x3000,
                       (short)((u32)((iVar8 % 0x3c + 0x3c) * 0x10000) >> 0x10),param_4);
          bVar4 = iVar6 < 10;
        }
      }
    }
    cVar5 = (char)param_1[0xb] + -1;
    *(char *)P(param_1 + 0xb) = cVar5;
    if (cVar5 != -1) {
      return;
    }
    pcVar7 = (u32)(param_1[3]);
    if (pcVar7 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
    goto LAB_80047ca4;
  }
  Coord_ApplyRotation((u32 *)P(param_1[4]));
  puVar11 = (u32 *)P(param_1[4]);
  puVar12 = puVar11 + 0x14;
  pGVar9 = pGVar17;
  do {
    uVar14 = puVar11[1];
    uVar15 = puVar11[2];
    uVar13 = puVar11[3];
    pGVar9->flg = *puVar11;
    *(u32 *)P((pGVar9->coord).m[0]) = uVar14;
    *(u32 *)P((pGVar9->coord).m[0] + 2) = uVar15;
    *(u32 *)P((pGVar9->coord).m[1] + 1) = uVar13;
    puVar11 = puVar11 + 4;
    pGVar9 = (GsCOORDINATE2 *)P((pGVar9->coord).m + 2);
  } while (puVar11 != puVar12);
  func_80017218(pGVar17);
  return;
}

/* PS1 0x80047D58 */
int func_80047D58(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 uVar6;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar7;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar7 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80047e24;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar7);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *puVar7 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_80047e24:
  if (puVar7 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar7 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_800476AC;
    (((u8 *)0x800BD85Cu))[iVar3] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar5;
    *(u32 *)P(iVar4 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    iVar4 = (((u32 *)0x800BD810u))[iVar1 * 0x16];
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    *(u32 *)P(iVar3 + -0x7ff427f4) = (((u32 *)0x8008C700u))[iVar4];
    uVar5 = param_1[7];
    uVar6 = param_1[8];
    *(short *)P(iVar3 + -0x7ff427d4) = (short)param_1[6];
    *(short *)P(iVar3 + -0x7ff427d2) = (short)uVar5;
    *(short *)P(iVar3 + -0x7ff427d0) = (short)uVar6;
    *(u32 *)P(iVar3 + -0x7ff427d8) = 0;
    *(u8 *)P(iVar3 + -0x7ff427ce) = 0;
  }
  return puVar7 != (u32 *)P(0x0);
}

/* PS1 0x80047EFC */
/*CHECK 36 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_80047EFC(int *param_1)
{
  u8 __frame[208] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  char cVar1;
  int bVar2;
  u32 uVar3;
  VECTOR *pVVar4;
  int iVar5;
  u32 pcVar6;   /* code address */
  VECTOR *pVVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  short sVar11;
  u32 in_a3 = 0;  /*CHECK register input*/
  s32 lVar12;
  s32 lVar13;
  s32 lVar14;
  VECTOR *pVVar15;
  int *piVar16;
  VECTOR *pVVar17;
  cVar1 = *(char *)P(param_1[1] + *param_1 + 0xb4);
  if ((cVar1 != '\0') && (cVar1 != -1)) {
    *(char *)P(param_1[1] + *param_1 + 0xb4) = cVar1 + -1;
  }
  iVar5 = (*(int *)0x800121E0u);
  iVar9 = (*(int *)0x800121DCu);
  if (0x18 < (u32)*param_1) goto switchD_80047f6c_caseD_13;
                    /* WARNING: Switch is manually overridden */
  switch(*param_1) {
  case 0:
    iVar9 = 0;
    do {
      (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
      if (0x1d < (*(int *)0x8009577Cu)) {
        (*(int *)0x8009577Cu) = 0;
      }
      iVar5 = (*(int *)0x8009577Cu);
      iVar8 = (*(int *)0x8009577Cu) * 0x58;
      piVar16 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
      if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80048d58;
      iVar9 = iVar9 + 1;
    } while (iVar9 < 0x1d);
    pcVar6 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
    (((u8 *)0x800BD85Cu))[iVar8] = 0xff;
    PSX_CALL(int, (), pcVar6)(piVar16);
    func_80019BAC((((u32 *)0x800BD818u))[iVar5 * 0x16]);
    if ((u8)(((u8 *)0x800BD85Cu))[iVar8] != 0) {
      AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar5 * 0x16],
                   (u32)(u8)(((u8 *)0x800BD85Cu))[iVar8],in_a3);
    }
    *piVar16 = 0;
    (((u32 *)0x800BD814u))[iVar5 * 0x16] = 0;
LAB_80048d58:
    if (piVar16 == (int *)P(0x0)) {
      return 0;
    }
    iVar10 = *param_1;
    *piVar16 = param_1[1];
    iVar9 = (((u32 *)0x800BD818u))[iVar5 * 0x16];
    (((u32 *)0x800BD814u))[iVar5 * 0x16] = ADDR_func_8003E42C;
    (((u8 *)0x800BD85Cu))[iVar8] = 0;
    (((u32 *)0x800BD810u))[iVar5 * 0x16] = iVar10;
    *(int *)P(iVar9 + 0x18) = param_1[2];
    *(int *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x1c) = param_1[3];
    *(int *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar5 * 0x16]));
    iVar9 = *piVar16;
    (((u16 *)0x800BD824u))[iVar5 * 0x2c] = 0;
    *(u32 *)P(iVar8 + -0x7ff427f4) = 0;
    *(u8 *)P(iVar9 + 0xcd) = 1;
    func_80030D0C(3);
    (*(u16 *)0x8008804Cu) = 0xfeab;
    (*(u16 *)0x8008804Eu) = 0;
    goto switchD_80047f6c_caseD_13;
  case 1:
    if (param_1[1] == (*(int *)0x80088044u)) {
      iVar9 = 0;
      do {
        (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
        if (0x1d < (*(int *)0x8009577Cu)) {
          (*(int *)0x8009577Cu) = 0;
        }
        iVar5 = (*(int *)0x8009577Cu);
        iVar8 = (*(int *)0x8009577Cu) * 0x58;
        piVar16 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
        if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80048254;
        iVar9 = iVar9 + 1;
      } while (iVar9 < 0x1d);
      pcVar6 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
      (((u8 *)0x800BD85Cu))[iVar8] = 0xff;
      PSX_CALL(int, (), pcVar6)(piVar16);
      func_80019BAC((((u32 *)0x800BD818u))[iVar5 * 0x16]);
      if ((u8)(((u8 *)0x800BD85Cu))[iVar8] != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar5 * 0x16],
                     (u32)(u8)(((u8 *)0x800BD85Cu))[iVar8],in_a3);
      }
      *piVar16 = 0;
      (((u32 *)0x800BD814u))[iVar5 * 0x16] = 0;
LAB_80048254:
      if (piVar16 == (int *)P(0x0)) {
        return 0;
      }
      iVar10 = *param_1;
      *piVar16 = param_1[1];
      iVar9 = (((u32 *)0x800BD818u))[iVar5 * 0x16];
      (((u32 *)0x800BD814u))[iVar5 * 0x16] = ADDR_func_8003E00C;
      (((u8 *)0x800BD85Cu))[iVar8] = 0;
      (((u32 *)0x800BD810u))[iVar5 * 0x16] = iVar10;
      *(int *)P(iVar9 + 0x18) = param_1[2];
      *(int *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x1c) = param_1[3];
      *(int *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x20) = param_1[4];
      *(u32 *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x48) = 0;
      Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar5 * 0x16]));
      uVar3 = (*(u32 *)0x80095BA0u);
      (((u16 *)0x800BD824u))[iVar5 * 0x2c] = 0;
      *(u32 *)P(iVar8 + -0x7ff427f4) = uVar3;
      *(u8 *)P(iVar8 + -0x7ff427a8) = 5;
      *(u8 *)P(*piVar16 + 0xcd) = 1;
    }
    else {
      FRAME(VECTOR, 0).vx = *param_1;
      FRAME(VECTOR, 0).vy = param_1[1];
      FRAME(VECTOR, 0).vz = param_1[2];
      FRAME(VECTOR, 0).pad = param_1[3];
      FRAME(int, 16) = param_1[4];
      func_8003C36C(FRAME(VECTOR, 0).vy,(short *)P(*(int *)P(FRAME(VECTOR, 0).vy + 0x58) + 0x50),&FRAME(VECTOR, 0).vz,&FRAME(int, 24)
                  );
      func_80046B38(&FRAME(VECTOR, 0).vx);
      *(u8 *)P(param_1[1] + 0xcd) = 0;
    }
    goto switchD_80047f6c_caseD_13;
  case 2:
    memset((u8 *)P(&FRAME(VECTOR, 40)),'\0',0x28);
    FRAME(VECTOR, 40).vx = *param_1;
    FRAME(VECTOR, 40).vy = param_1[1];
    FRAME(VECTOR, 40).vz = param_1[2];
    FRAME(VECTOR, 40).pad = param_1[3];
    FRAME(int, 56) = param_1[4];
    FRAME(int, 60) = param_1[5];
    pVVar4 = &FRAME(VECTOR, 0);
    pVVar15 = &FRAME(VECTOR, 40);
    do {
      pVVar17 = pVVar15;
      pVVar7 = pVVar4;
      lVar12 = pVVar17->vy;
      lVar13 = pVVar17->vz;
      lVar14 = pVVar17->pad;
      pVVar7->vx = pVVar17->vx;
      pVVar7->vy = lVar12;
      pVVar7->vz = lVar13;
      pVVar7->pad = lVar14;
      pVVar15 = pVVar17 + 1;
      pVVar4 = pVVar7 + 1;
    } while (pVVar15 != &FRAME(VECTOR, 72));
    lVar12 = pVVar17[1].vy;
    pVVar7[1].vx = pVVar15->vx;
    pVVar7[1].vy = lVar12;
    FRAME(VECTOR, 40).vx = (*(int *)0x800121C8u);
    FRAME(VECTOR, 40).vy = (*(int *)0x800121CCu);
    FRAME(VECTOR, 40).vz = (*(int *)0x800121D0u);
    FRAME(VECTOR, 40).pad = (*(s32 *)0x800121D4u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(VECTOR, 72).vz,&FRAME(VECTOR, 72).pad);
      sVar11 = 0;
    }
    else {
      FRAME(VECTOR, 72).vz = (s32)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(VECTOR, 72).pad = (s32)*(short *)P(iVar9 + 0x52);
    }
    iVar9 = 0;
    func_80039164(&FRAME(VECTOR, 40),(short)FRAME(VECTOR, 72).vz,(short)FRAME(VECTOR, 72).pad,sVar11);
    bVar2 = true;
    while (bVar2) {
      iVar9 = iVar9 + 1;
      iVar5 = rand();
      FRAME(int, 24) = FRAME(VECTOR, 40).vx + iVar5 % 100 + -0x32;
      iVar5 = rand();
      FRAME(int, 28) = (FRAME(VECTOR, 40).vy - iVar5 % 0x32) + -0x32;
      iVar5 = rand();
      FRAME(int, 32) = FRAME(VECTOR, 40).vz + iVar5 % 100 + -0x32;
      func_8003EAF8(&FRAME(VECTOR, 0).vx);
      bVar2 = iVar9 < 5;
    }
    break;
  case 3:
    FRAME(VECTOR, 0).vx = (*(int *)0x80012208u);
    FRAME(VECTOR, 0).vy = (*(int *)0x8001220Cu);
    FRAME(VECTOR, 0).vz = (*(int *)0x80012210u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x80012214u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 176),&FRAME(int, 180));
      sVar11 = 0;
    }
    else {
      FRAME(int, 176) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 180) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 176),(short)FRAME(int, 180),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_80040008(param_1);
    break;
  case 4:
    FRAME(VECTOR, 0).vx = (*(int *)0x80012208u);
    FRAME(VECTOR, 0).vy = (*(int *)0x8001220Cu);
    FRAME(VECTOR, 0).vz = (*(int *)0x80012210u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x80012214u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 144),&FRAME(int, 148));
      sVar11 = 0;
    }
    else {
      FRAME(int, 144) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 148) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 144),(short)FRAME(int, 148),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_80044AFC(param_1);
    break;
  case 5:
    FRAME(VECTOR, 0).vx = (*(int *)0x800121D8u);
    FRAME(VECTOR, 0).vy = (*(int *)0x800121DCu);
    FRAME(VECTOR, 0).vz = (*(int *)0x800121E0u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x800121E4u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 88),&FRAME(int, 92));
      sVar11 = 0;
    }
    else {
      FRAME(int, 88) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 92) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 88),(short)FRAME(int, 92),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_8003F8C4(param_1);
    break;
  case 6:
    memset((u8 *)P(&FRAME(VECTOR, 40)),'\0',0x28);
    FRAME(VECTOR, 40).vx = *param_1;
    FRAME(VECTOR, 40).vy = param_1[1];
    FRAME(VECTOR, 40).vz = param_1[2];
    FRAME(VECTOR, 40).pad = param_1[3];
    FRAME(int, 56) = param_1[4];
    FRAME(int, 60) = param_1[5];
    pVVar4 = &FRAME(VECTOR, 0);
    pVVar15 = &FRAME(VECTOR, 40);
    do {
      pVVar17 = pVVar15;
      pVVar7 = pVVar4;
      lVar13 = pVVar17->vy;
      lVar14 = pVVar17->vz;
      lVar12 = pVVar17->pad;
      pVVar7->vx = pVVar17->vx;
      pVVar7->vy = lVar13;
      pVVar7->vz = lVar14;
      pVVar7->pad = lVar12;
      pVVar15 = pVVar17 + 1;
      pVVar4 = pVVar7 + 1;
    } while (pVVar15 != &FRAME(VECTOR, 72));
    lVar12 = pVVar17[1].vy;
    pVVar7[1].vx = pVVar15->vx;
    pVVar7[1].vy = lVar12;
    FRAME(VECTOR, 40).vx = (*(int *)0x80012228u);
    FRAME(VECTOR, 40).vy = (*(int *)0x8001222Cu);
    FRAME(VECTOR, 40).vz = (*(int *)0x80012230u);
    FRAME(VECTOR, 40).pad = (*(s32 *)0x80012234u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 160),&FRAME(int, 164));
      sVar11 = 0;
    }
    else {
      FRAME(int, 160) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 164) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 40),(short)FRAME(int, 160),(short)FRAME(int, 164),sVar11);
    FRAME(VECTOR, 0).vz = FRAME(VECTOR, 0).vz + FRAME(VECTOR, 40).vx;
    FRAME(int, 24) = FRAME(VECTOR, 40).vx;
    FRAME(int, 28) = FRAME(VECTOR, 40).vy;
    FRAME(int, 32) = FRAME(VECTOR, 40).vz;
    FRAME(VECTOR, 0).pad = FRAME(VECTOR, 0).pad + FRAME(VECTOR, 40).vy;
    FRAME(int, 16) = FRAME(int, 16) + FRAME(VECTOR, 40).vz;
    func_80047D58(&FRAME(VECTOR, 0).vx);
    break;
  case 7:
    FRAME(VECTOR, 0).vx = (*(int *)0x800121E8u);
    FRAME(VECTOR, 0).vy = (*(int *)0x800121ECu);
    FRAME(VECTOR, 0).vz = (*(int *)0x800121F0u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x800121F4u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 96),&FRAME(int, 100));
      sVar11 = 0;
    }
    else {
      FRAME(int, 96) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 100) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 96),(short)FRAME(int, 100),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_80040F8C(param_1);
    break;
  case 8:
    FRAME(VECTOR, 0).vx = (*(int *)0x800121B8u);
    FRAME(VECTOR, 0).vy = (*(int *)0x800121BCu);
    FRAME(VECTOR, 0).vz = (*(int *)0x800121C0u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x800121C4u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 120),&FRAME(int, 124));
      sVar11 = 0;
    }
    else {
      FRAME(int, 120) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 124) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 120),(short)FRAME(int, 124),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_8004296C(param_1);
    break;
  case 9:
    FRAME(VECTOR, 0).vx = (*(int *)0x800121F8u);
    FRAME(VECTOR, 0).vy = (*(int *)0x800121FCu);
    FRAME(VECTOR, 0).vz = (*(int *)0x80012200u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x80012204u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 104),&FRAME(int, 108));
      sVar11 = 0;
    }
    else {
      FRAME(int, 104) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 108) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 104),(short)FRAME(int, 108),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_80045340(param_1);
    break;
  case 10:
    func_8004048C(param_1);
    break;
  case 0xb:
    func_800425C8(param_1);
    break;
  case 0xc:
    FRAME(VECTOR, 0).vx = (*(int *)0x80012208u);
    FRAME(VECTOR, 0).vy = (*(int *)0x8001220Cu);
    FRAME(VECTOR, 0).vz = (*(int *)0x80012210u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x80012214u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 184),&FRAME(int, 188));
      sVar11 = 0;
    }
    else {
      FRAME(int, 184) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 188) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 184),(short)FRAME(int, 188),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_80041504(param_1);
    break;
  case 0xd:
    FRAME(VECTOR, 0).vx = (*(int *)0x80012238u);
    FRAME(VECTOR, 0).vy = (*(int *)0x8001223Cu);
    FRAME(VECTOR, 0).vz = (*(int *)0x80012240u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x80012244u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 168),&FRAME(int, 172));
      sVar11 = 0;
    }
    else {
      FRAME(int, 168) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 172) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 168),(short)FRAME(int, 172),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_8003F368(param_1);
    break;
  case 0xe:
    FRAME(VECTOR, 0).vx = (*(int *)0x80012208u);
    FRAME(VECTOR, 0).vy = (*(int *)0x8001220Cu);
    FRAME(VECTOR, 0).vz = (*(int *)0x80012210u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x80012214u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 112),&FRAME(int, 116));
      sVar11 = 0;
    }
    else {
      FRAME(int, 112) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 116) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 112),(short)FRAME(int, 116),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_80041E00(param_1);
    break;
  case 0xf:
    FRAME(VECTOR, 0).vx = (*(int *)0x80012208u);
    FRAME(VECTOR, 0).vy = (*(int *)0x8001220Cu);
    FRAME(VECTOR, 0).vz = (*(int *)0x80012210u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x80012214u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 136),&FRAME(int, 140));
      sVar11 = 0;
    }
    else {
      FRAME(int, 136) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 140) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 136),(short)FRAME(int, 140),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_80043F18(param_1);
    break;
  case 0x10:
    FRAME(VECTOR, 0).vx = (*(int *)0x80012208u);
    FRAME(VECTOR, 0).vy = (*(int *)0x8001220Cu);
    FRAME(VECTOR, 0).vz = (*(int *)0x80012210u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x80012214u);
    iVar9 = *(int *)P(param_1[1] + 0x58);
    if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 128),&FRAME(int, 132));
      sVar11 = 0;
    }
    else {
      FRAME(int, 128) = (int)*(short *)P(iVar9 + 0x50);
      sVar11 = *(short *)P(iVar9 + 0x54);
      FRAME(int, 132) = (int)*(short *)P(iVar9 + 0x52);
    }
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 128),(short)FRAME(int, 132),sVar11);
    param_1[6] = FRAME(VECTOR, 0).vx;
    param_1[7] = FRAME(VECTOR, 0).vy;
    param_1[8] = FRAME(VECTOR, 0).vz;
    func_80043AD0(param_1);
    break;
  case 0x11:
    FRAME(VECTOR, 0).vx = (*(int *)0x800121D8u);
    FRAME(VECTOR, 0).vy = (*(int *)0x800121DCu);
    FRAME(VECTOR, 0).vz = (*(int *)0x800121E0u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x800121E4u);
    param_1[6] = (*(int *)0x800121D8u);
    param_1[7] = iVar9;
    param_1[8] = iVar5;
    func_8004300C(param_1);
    break;
  case 0x12:
    func_8003ECB4(param_1);
  case 0x13:
    goto switchD_80047f6c_caseD_13;
  case 0x14:
    func_80045C54(param_1);
    break;
  case 0x15:
    func_800474C4(param_1);
    break;
  case 0x16:
    iVar9 = 0;
    do {
      (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
      if (0x1d < (*(int *)0x8009577Cu)) {
        (*(int *)0x8009577Cu) = 0;
      }
      iVar5 = (*(int *)0x8009577Cu);
      iVar8 = (*(int *)0x8009577Cu) * 0x58;
      piVar16 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
      if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80049278;
      iVar9 = iVar9 + 1;
    } while (iVar9 < 0x1d);
    pcVar6 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
    (((u8 *)0x800BD85Cu))[iVar8] = 0xff;
    PSX_CALL(int, (), pcVar6)(piVar16);
    func_80019BAC((((u32 *)0x800BD818u))[iVar5 * 0x16]);
    if ((u8)(((u8 *)0x800BD85Cu))[iVar8] != 0) {
      AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar5 * 0x16],
                   (u32)(u8)(((u8 *)0x800BD85Cu))[iVar8],in_a3);
    }
    *piVar16 = 0;
    (((u32 *)0x800BD814u))[iVar5 * 0x16] = 0;
LAB_80049278:
    if (piVar16 == (int *)P(0x0)) {
      return 0;
    }
    if (((*(u32 *)0x80095358u) & 1) == 0) {
      return 0;
    }
    iVar10 = *param_1;
    *piVar16 = param_1[1];
    iVar9 = (((u32 *)0x800BD818u))[iVar5 * 0x16];
    (((u32 *)0x800BD814u))[iVar5 * 0x16] = ADDR_func_80045DC0;
    (((u8 *)0x800BD85Cu))[iVar8] = 0;
    (((u32 *)0x800BD810u))[iVar5 * 0x16] = iVar10;
    *(int *)P(iVar9 + 0x18) = param_1[2];
    *(int *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x1c) = param_1[3];
    *(int *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar5 * 0x16]));
    uVar3 = (*(u32 *)0x80095BB4u);
    (((u16 *)0x800BD824u))[iVar5 * 0x2c] = 0;
    *(u32 *)P(iVar8 + -0x7ff427f4) = uVar3;
    *(short *)P(iVar8 + -0x7ff427d8) = (short)param_1[6] - (short)param_1[2];
    *(short *)P(iVar8 + -0x7ff427d6) = (short)param_1[7] - (short)param_1[3];
    *(short *)P(iVar8 + -0x7ff427d4) = (short)param_1[8] - (short)param_1[4];
    goto switchD_80047f6c_caseD_13;
  case 0x17:
    if (param_1[1] == (*(int *)0x80088044u)) {
      FRAME(VECTOR, 0).vx = (*(int *)0x80012218u);
      FRAME(VECTOR, 0).vy = (*(int *)0x8001221Cu);
      FRAME(VECTOR, 0).vz = (*(int *)0x80012220u);
      FRAME(VECTOR, 0).pad = (*(int *)0x80012224u);
      iVar9 = *(int *)P(param_1[1] + 0x58);
      if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar9) && ((*(int *)0x80088048u) == 1)) {
        func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 152),&FRAME(int, 156));
        sVar11 = 0;
      }
      else {
        FRAME(int, 152) = (int)*(short *)P(iVar9 + 0x50);
        sVar11 = *(short *)P(iVar9 + 0x54);
        FRAME(int, 156) = (int)*(short *)P(iVar9 + 0x52);
      }
      func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 152),(short)FRAME(int, 156),sVar11);
      param_1[6] = FRAME(VECTOR, 0).vx;
      param_1[7] = FRAME(VECTOR, 0).vy;
      param_1[6] = param_1[6] + param_1[2];
      param_1[8] = FRAME(VECTOR, 0).vz;
      param_1[7] = param_1[7] + param_1[3];
      param_1[8] = param_1[8] + param_1[4];
    }
    func_80045758(param_1);
    break;
  case 0x18:
    iVar9 = 0;
    do {
      (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
      if (0x1d < (*(int *)0x8009577Cu)) {
        (*(int *)0x8009577Cu) = 0;
      }
      iVar5 = (*(int *)0x8009577Cu);
      iVar8 = (*(int *)0x8009577Cu) * 0x58;
      piVar16 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
      if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80048f7c;
      iVar9 = iVar9 + 1;
    } while (iVar9 < 0x1d);
    pcVar6 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
    (((u8 *)0x800BD85Cu))[iVar8] = 0xff;
    PSX_CALL(int, (), pcVar6)(piVar16);
    func_80019BAC((((u32 *)0x800BD818u))[iVar5 * 0x16]);
    if ((u8)(((u8 *)0x800BD85Cu))[iVar8] != 0) {
      AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar5 * 0x16],
                   (u32)(u8)(((u8 *)0x800BD85Cu))[iVar8],in_a3);
    }
    *piVar16 = 0;
    (((u32 *)0x800BD814u))[iVar5 * 0x16] = 0;
LAB_80048f7c:
    if (piVar16 == (int *)P(0x0)) {
      return 0;
    }
    iVar10 = *param_1;
    *piVar16 = param_1[1];
    iVar9 = (((u32 *)0x800BD818u))[iVar5 * 0x16];
    (((u32 *)0x800BD814u))[iVar5 * 0x16] = ADDR_func_8003E714;
    (((u8 *)0x800BD85Cu))[iVar8] = 0;
    (((u32 *)0x800BD810u))[iVar5 * 0x16] = iVar10;
    *(int *)P(iVar9 + 0x18) = param_1[2];
    *(int *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x1c) = param_1[3];
    *(int *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar5 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar5 * 0x16]));
    (((u16 *)0x800BD824u))[iVar5 * 0x2c] = 0;
    *(u32 *)P(iVar8 + -0x7ff427f4) = 0;
    (*(int *)0x80088048u) = 3;
switchD_80047f6c_caseD_13:
  }
  return 1;
}

