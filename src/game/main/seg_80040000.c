/* MAIN.EXE 0x80040000-0x80042000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80040008 */
int func_80040008(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar6;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar6 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_800400d0;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar6);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *puVar6 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_800400d0:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8003FA70;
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
  }
  return puVar6 != (u32 *)P(0x0);
}

/* PS1 0x8004017C */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004017C(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 uVar3;
  u8 bVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar4 = *(u8 *)P(param_1 + 0x15);
  if (bVar4 == 1) {
    for (iVar7 = 0; iVar7 < 0x14; iVar7 = iVar7 + 1) {
      memset((void *)P(&FRAME(u32, 16)),'\0',0x10);
      iVar5 = rand();
      FRAME(u32, 16) = (u32)
                   (*(int *)P(*(int *)P(*param_1 + 0x58) + 0x18) + -500 + iVar5 % 1000);
      iVar5 = rand();
      FRAME(u32, 20) = (u32)
                   (*(int *)P(*(int *)P(*param_1 + 0x58) + 0x1c) + -0x4b0 + iVar5 % 1000);
      iVar5 = rand();
      FRAME(int, 8) = *(int *)P(*(int *)P(*param_1 + 0x58) + 0x20) + -500 + iVar5 % 1000;
      FRAME(u32, 0) = (u32)FRAME(u32, 16);
      FRAME(int, 4) = (int)FRAME(u32, 20);
      FRAME(u32, 12) = FRAME(u32, 28);
      FRAME(u32, 24) = FRAME(int, 8);
      memset((u8 *)P(&FRAME(u32, 24)),'\0',8);
      iVar5 = rand();
      uVar3 = FRAME(u32, 28);
      FRAME(u32, 24) = CONCAT22((short)iVar5 + (short)(iVar5 / 10) * -10 + -0x1e,(u16)FRAME(u32, 24));
      FRAME(u32, 16) = (u32)FRAME(u32, 24);
      psx_usw((u8 *)P(&FRAME(u32, 16)), FRAME(u32, 24));
      psx_usw((u8 *)P(&FRAME(u32, 20)), uVar3);
      FRAME(u32, 20) = (u32)uVar3;
      iVar6 = rand();
      iVar5 = iVar6;
      if (iVar6 < 0) {
        iVar5 = iVar6 + 0xf;
      }
      func_800389AC(&FRAME(u32, 0),A(&FRAME(u32, 16)),(char)iVar6 + (char)(iVar5 >> 4) * -0x10 + '\x0f',
                   0x64c8dc);
    }
    bVar4 = (char)param_1[0xb] + 1;
    *(u8 *)P(param_1 + 0xb) = bVar4;
    if (bVar4 < 0x1f) {
      return;
    }
  }
  else {
    if (1 < bVar4) {
      if (bVar4 != 2) {
        return;
      }
      if ((u32)(param_1[3]) == (u32)(0x0)) {
        return;
      }
      *(u8 *)P(param_1 + 0x15) = 0xff;
      PSX_CALL(int, (), (param_1[3]))(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,param_4);
      }
      *param_1 = 0;
      param_1[3] = 0;
      return;
    }
    if (bVar4 != 0) {
      return;
    }
    *(u8 *)P(param_1 + 0xb) = 0;
  }
  *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
  return;
}

/* PS1 0x8004048C */
int func_8004048C(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar6;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar6 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80040554;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar6);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *puVar6 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_80040554:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8004017C;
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
  }
  return puVar6 != (u32 *)P(0x0);
}

/* PS1 0x80040600 */
/*CHECK 14 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80040600(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[112] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  int bVar2;
  u16 uVar3;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 pcVar4;   /* code address */
  u32 *puVar5;
  int iVar6;
  u32 extraout_var_00 = 0;  /* upper bytes of the return register */
  u32 extraout_var_01 = 0;  /* upper bytes of the return register */
  u32 *puVar7;
  int iVar8;
  int iVar9;
  u32 extraout_var_02 = 0;  /* upper bytes of the return register */
  u32 extraout_var_03 = 0;  /* upper bytes of the return register */
  int iVar10;
  GsCOORDINATE2 *pGVar11;
  u16 *puVar12;
  u32 *puVar13;
  short *psVar14;
  short sVar15;
  u32 uVar16;
  u32 uVar17;
  u32 uVar18;
  GsCOORDINATE2 *pGVar19;
  u16 *puVar20;
  u16 *puStack_70;
  pGVar19 = (GsCOORDINATE2 *)P(param_1[1]);
  if (*(u8 *)P(param_1 + 0x15) == 0xff) {
    bVar2 = func_80028E10(param_1[0xb]);
    if ((CONCAT31(extraout_var,bVar2) != 0) && (param_1[0xc] != 0)) {
      *(int *)P(param_1[0xb] + 0x60) = param_1[0xc];
      *(u32 *)P(param_1[0xb] + 0x74) = *(u32 *)P(*param_1 + 0x58);
    }
    param_1[0xb] = 0;
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  if ((*(u8 *)P(param_1 + 0x15) < 2) &&
     (func_8003CF90((int)param_1,param_1 + 8), *(char *)P((int)param_1 + 0x2a) == '\x01')) {
    pcVar4 = (u32)(param_1[3]);
    if (pcVar4 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  else {
    if (*(u8 *)P(param_1 + 0x15) < 3) {
      Coord_ApplyRotation((u32 *)P(param_1[4]));
      puVar5 = (u32 *)P(param_1[4]);
      puVar13 = puVar5 + 0x14;
      pGVar11 = pGVar19;
      do {
        uVar16 = puVar5[1];
        uVar17 = puVar5[2];
        uVar18 = puVar5[3];
        pGVar11->flg = *puVar5;
        *(u32 *)P((pGVar11->coord).m[0]) = uVar16;
        *(u32 *)P((pGVar11->coord).m[0] + 2) = uVar17;
        *(u32 *)P((pGVar11->coord).m[1] + 1) = uVar18;
        puVar5 = puVar5 + 4;
        pGVar11 = (GsCOORDINATE2 *)P((pGVar11->coord).m + 2);
      } while (puVar5 != puVar13);
      func_80017218(pGVar19);
    }
    bVar1 = *(u8 *)P(param_1 + 0x15);
    if (bVar1 == 1) {
      if (((*(u32 *)0x80095358u) & 1) != 0) {
        return;
      }
      iVar10 = param_1[4];
      FRAME(int, 8) = 0;
      FRAME(int, 12) = *(int *)P(iVar10 + 0x18);
      FRAME(u32, 16) = *(u32 *)P(iVar10 + 0x1c);
      FRAME(u32, 20) = *(u32 *)P(iVar10 + 0x20);
      FRAME(int, 28) = 10000;
      puVar20 = (u16 *)P(0x0);
      iVar10 = 10000;
      iVar8 = 10000;
LAB_800407ec:
      puVar7 = ((u32 *)0x800BC410u) + FRAME(int, 8);
      for (iVar9 = FRAME(int, 8); puVar12 = (u16 *)P(0x0), iVar9 < (*(short *)0x800953CCu); iVar9 = iVar9 + 1) {
        puVar12 = (u16 *)P(*puVar7);
        if (((0 < (short)puVar12[4]) && ((puVar12[2] & 0x80) == 0)) &&
           (iVar6 = func_80038E5C(&FRAME(int, 12),((int *)P(*(u32 *)P(puVar12 + 0x1c)))), iVar6 < FRAME(int, 28))) {
          FRAME(int, 8) = iVar9 + 1;
          puStack_70 = puVar12;
          FRAME(int, 4) = iVar6;
          break;
        }
        puVar7 = puVar7 + 1;
      }
      if (puVar12 != (u16 *)P(0x0)) {
        if ((((*puStack_70 & 0xf0) != 0x80) && (puStack_70[4] != 0xffff)) && (FRAME(int, 4) < iVar10)) {
          if (puStack_70 == (u16 *)P(*param_1)) {
            iVar8 = FRAME(int, 4);
          }
          else {
            puVar20 = puStack_70;
            iVar10 = FRAME(int, 4);
          }
        }
        goto LAB_800407ec;
      }
      if (iVar8 < 500) {
        FRAME(int, 32) = param_1[2];
        FRAME(int, 36) = *param_1;
        FRAME(u32, 40) = *(u32 *)P(param_1[4] + 0x18);
        FRAME(u32, 44) = *(u32 *)P(param_1[4] + 0x1c);
        FRAME(u32, 48) = *(u32 *)P(param_1[4] + 0x20);
        FRAME(u32, 56) = 0;
        FRAME(u32, 60) = 0;
        FRAME(u32, 64) = 0;
        if ((u32)(param_1[3]) != (u32)(0x0)) {
          *(u8 *)P(param_1 + 0x15) = 0xff;
          PSX_CALL(int, (), (param_1[3]))(param_1);
          func_80019BAC(param_1[4]);
          if (*(u8 *)P(param_1 + 0x15) != 0) {
            AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                         (u32)*(u8 *)P(param_1 + 0x15),param_4);
          }
          *param_1 = 0;
          param_1[3] = 0;
        }
        func_8003DE34(&FRAME(int, 32));
        return;
      }
      if (puVar20 == (u16 *)P(0x0)) {
        return;
      }
      bVar2 = func_80028E10(param_1[0xb]);
      if ((CONCAT31(extraout_var_00,bVar2) != 0) && (param_1[0xc] != 0)) {
        *(int *)P(param_1[0xb] + 0x60) = param_1[0xc];
        *(u32 *)P(param_1[0xb] + 0x74) = *(u32 *)P(*param_1 + 0x58);
      }
      param_1[0xb] = 0;
      param_1[0xb] = (int)puVar20;
      if ((*(int *)P(puVar20 + 0x3a) == *(int *)P(*param_1 + 0x58)) && ((puVar20[2] & 3) == 0)) {
        param_1[0xc] = *(int *)P(puVar20 + 0x30);
        *(int *)P(puVar20 + 0x3a) = param_1[4];
        *(u32 *)P(param_1[0xb] + 0x60) = A(ADDR_func_8002BD10);
      }
      else {
        param_1[0xc] = 0;
      }
      if (999 < iVar10) {
        return;
      }
      iVar10 = param_1[0xb];
      sVar15 = *(short *)P(iVar10 + 2);
      if (sVar15 == 0x10) {
        return;
      }
      if (sVar15 == 8) {
        return;
      }
      if (sVar15 == 7) {
        return;
      }
      if (*(short *)P(iVar10 + 8) < 1) {
        return;
      }
      if ((*(short *)0x80095668u) == 0) {
        func_80026BB0(iVar10,3);
        func_8001AC34(((short *)P(*(u32 *)P(iVar10 + 0x5c))),0xf01);
        *(u16 *)P(iVar10 + 2) = 0xf;
        iVar8 = *(int *)P(*(int *)P(iVar10 + 0x5c) + 0x10);
        func_80028E60(iVar10,(u16)*(u8 *)P(iVar8 + 2),(u16)*(u8 *)P(iVar8 + 3));
      }
      iVar10 = *(int *)P(param_1[0xb] + 0x58);
      if (*(short *)P(iVar10 + 100) < 0xf) {
        *(u32 *)P(param_1[4] + 0x48) = *(u32 *)P(*(int *)P(iVar10 + 0x68) + 8);
        *(u32 *)P(param_1[4] + 0x18) = 0;
        *(u32 *)P(param_1[4] + 0x1c) = 0;
        *(u32 *)P(param_1[4] + 0x20) = 0xffffff6a;
      }
      else {
        *(u32 *)P(param_1[4] + 0x48) = *(u32 *)P(*(int *)P(iVar10 + 0x68) + 0x38);
        *(u32 *)P(param_1[4] + 0x18) = 0;
        *(u32 *)P(param_1[4] + 0x1c) = 0x32;
        *(u32 *)P(param_1[4] + 0x20) = 0;
      }
LAB_80040d48:
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
      return;
    }
    if (bVar1 < 2) {
      if (bVar1 != 0) {
        return;
      }
      uVar3 = (short)param_1[0xd] - 1;
      *(u16 *)P(param_1 + 0xd) = uVar3;
      if (0 < (int)((u32)uVar3 << 0x10)) {
        return;
      }
      goto LAB_80040d48;
    }
    if (bVar1 == 2) {
      bVar2 = func_80028E10(param_1[0xb]);
      if (CONCAT31(extraout_var_01,bVar2) != 0) {
        puVar20 = (u16 *)P(param_1[0xb]);
        if (*((short *)P(*(u32 *)P(puVar20 + 0x2e))) != 0xf01) {
          puVar7 = (u32 *)P(func_800178D8((GsCOORDINATE2 *)P(param_1[4]),0,0,0));
          *(u32 *)P(param_1[4] + 0x48) = 0;
          *(u32 *)P(param_1[4] + 0x18) = *puVar7;
          *(u32 *)P(param_1[4] + 0x1c) = puVar7[1];
          *(u32 *)P(param_1[4] + 0x20) = puVar7[2];
          iVar10 = rand();
          iVar8 = rand();
          iVar9 = rand();
          *(u16 *)P(param_1 + 0xd) = 0x1e;
          *(short *)P(param_1 + 9) = (short)iVar10 + (short)(iVar10 / 200) * -200 + -100;
          *(short *)P((int)param_1 + 0x26) = (short)iVar8 + (short)(iVar8 / 100) * -100 + -200;
          param_1[8] = 0;
          *(u8 *)P((int)param_1 + 0x2a) = 0;
          *(short *)P(param_1 + 10) = (short)iVar9 + (short)(iVar9 / 200) * -200 + -100;
          *(u8 *)P(param_1 + 0x15) = 0;
          return;
        }
        if ((((short *)P(*(u32 *)P(puVar20 + 0x2e))))[1] != 0x37) {
          if ((puVar20[2] & 0x40) == 0) {
            return;
          }
          if ((*puVar20 & 0xf0) == 0xa0) {
            return;
          }
          func_80026AEC((int)puVar20);
          return;
        }
        bVar2 = func_80028E10(param_1[0xb]);
        if ((CONCAT31(extraout_var_02,bVar2) != 0) && (param_1[0xc] != 0)) {
          *(int *)P(param_1[0xb] + 0x60) = param_1[0xc];
          *(u32 *)P(param_1[0xb] + 0x74) = *(u32 *)P(*param_1 + 0x58);
        }
        param_1[0xb] = 0;
        param_1[0xb] = (int)puVar20;
        func_80026AEC((int)puVar20);
        *(u16 *)P(param_1 + 0xd) = 600;
        goto LAB_80040d48;
      }
    }
    else {
      if (bVar1 != 3) {
        return;
      }
      bVar2 = func_80028E10(param_1[0xb]);
      if (((CONCAT31(extraout_var_03,bVar2) != 0) &&
          (iVar10 = param_1[0xd], *(short *)P(param_1 + 0xd) = (short)iVar10 + -1, (short)iVar10 != 1
          )) && (0 < *(short *)P(param_1[0xb] + 8))) {
        sVar15 = *(short *)P(param_1[0xb] + 2);
        if (sVar15 == 0x10) {
          return;
        }
        if (sVar15 == 8) {
          return;
        }
        if (sVar15 == 7) {
          return;
        }
        if (sVar15 == 0xf) {
          return;
        }
        iVar10 = rand();
        if (2 < iVar10 % 0x1e) {
          return;
        }
        puVar20 = (u16 *)P(param_1[0xb]);
        if ((*puVar20 & 0xf0) == 0xa0) {
          if (((*(short *)0x80095668u) != 0) || ((short)puVar20[4] < 1)) goto LAB_80040f50;
          func_80026BB0((int)puVar20,3);
          psVar14 = ((short *)P(*(u32 *)P(puVar20 + 0x2e)));
          sVar15 = 0x1000;
        }
        else {
          if (((*(short *)0x80095668u) != 0) || ((short)puVar20[4] < 1)) goto LAB_80040f50;
          func_80026BB0((int)puVar20,3);
          psVar14 = ((short *)P(*(u32 *)P(puVar20 + 0x2e)));
          sVar15 = 0x100b;
        }
        func_8001AC34(psVar14,sVar15);
        puVar20[1] = 0xf;
        func_80028E60((int)puVar20,(u16)*(u8 *)P(*(int *)P(*(int *)P(puVar20 + 0x2e) + 0x10) + 2),
                     (u16)*(u8 *)P(*(int *)P(*(int *)P(puVar20 + 0x2e) + 0x10) + 3));
LAB_80040f50:
        func_8004EFE4(param_1[0xb],6);
        return;
      }
    }
    pcVar4 = (u32)(param_1[3]);
    if (pcVar4 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  PSX_CALL(int, (), pcVar4)(param_1);
  func_80019BAC(param_1[4]);
  if (*(u8 *)P(param_1 + 0x15) != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15),
                 param_4);
  }
  *param_1 = 0;
  param_1[3] = 0;
  return;
}

/* PS1 0x80040F8C */
int func_80040F8C(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 uVar6;
  u32 in_a3 = 0;  /*CHECK register input*/
  int *piVar7;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    piVar7 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80041058;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(piVar7);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *piVar7 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_80041058:
  if (piVar7 != (int *)P(0x0)) {
    uVar5 = *param_1;
    *piVar7 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_80040600;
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
    *(u16 *)P(iVar3 + -0x7ff427c4) = 10;
    *(u32 *)P(iVar3 + -0x7ff427cc) = 0;
    func_80026A3C(*piVar7,0xf02,1);
  }
  return piVar7 != (int *)P(0x0);
}

/* PS1 0x8004114C */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004114C(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  char cVar2;
  u32 *puVar3;
  int *piVar4;
  int iVar5;
  u16 uVar6;
  short *psVar7;
  int iVar8;
  if ((char)param_1[0x15] == -1) {
    *(u16 *)P(*param_1 + 0xae) = 0;
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar1 = *(u8 *)P(param_1 + 0x15);
  if (bVar1 == 1) {
    psVar7 = ((short *)P(*(u32 *)P(*param_1 + 0x5c)));
    if (*psVar7 != 0xf04) {
      param_4 = 0;
      puVar3 = (u32 *)P(func_800178D8((GsCOORDINATE2 *)P(param_1[4]),0,0,0));
      iVar8 = *param_1;
      iVar5 = param_1[2];
      memset((u8 *)P(&FRAME(int, 0)),'\0',0x28);
      FRAME(u32, 8) = *puVar3;
      FRAME(u32, 12) = puVar3[1];
      FRAME(u32, 16) = puVar3[2];
      FRAME(int, 0) = iVar5;
      FRAME(int, 4) = iVar8;
      iVar5 = rand();
      FRAME(int, 24) = iVar5 % 200 + -100;
      iVar5 = rand();
      FRAME(int, 28) = iVar5 % 100 + -200;
      iVar5 = rand();
      FRAME(int, 32) = iVar5 % 200 + -100;
      func_8003DE34(&FRAME(int, 0));
      goto LAB_800413d8;
    }
    if (psVar7[1] != 0) {
      return;
    }
    if (psVar7[2] == 0) {
      return;
    }
    func_80026AEC(*param_1);
    piVar4 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P(*param_1 + 0x58) + 0x68) + 4)))
                                 ,0,0,0));
    func_80033BE4(piVar4,600,100,0x14,0xf,0xb48c1e);
    *(short *)P(*param_1 + 0xae) = (short)param_1[2];
    cVar2 = (char)param_1[0x15];
    *(u16 *)P(param_1 + 8) = 0x1c2;
  }
  else {
    if (1 < bVar1) {
      if (bVar1 != 2) {
        return;
      }
      uVar6 = (short)param_1[8] - 1;
      *(u16 *)P(param_1 + 8) = uVar6;
      if (uVar6 != 0) {
        if ((uVar6 & 0x3f) == 0) {
          FRAME(int, 0) = (*(int *)0x800121A8u);
          FRAME(int, 4) = (*(u32 *)0x800121ACu);
          FRAME(u32, 8) = (*(u32 *)0x800121B0u);
          FRAME(u32, 12) = (*(u32 *)0x800121B4u);
          iVar5 = rand();
          func_80038AA0(&FRAME(int, 0),*(int *)P(*param_1 + 0x58),0x1000,0x6000,0x808080,0,
                       (short)((u32)((iVar5 % 0x168) * 0x10000) >> 0x10),2,0x78,4);
          return;
        }
        return;
      }
LAB_800413d8:
      if ((u32)(param_1[3]) == (u32)(0x0)) {
        return;
      }
      *(u8 *)P(param_1 + 0x15) = 0xff;
      PSX_CALL(int, (), (param_1[3]))(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,param_4);
      }
      *param_1 = 0;
      param_1[3] = 0;
      return;
    }
    if (bVar1 != 0) {
      return;
    }
    func_80026A3C(*param_1,0xf04,1);
    func_8004EFE4(*param_1,0x4c);
    cVar2 = (char)param_1[0x15];
  }
  *(char *)P(param_1 + 0x15) = cVar2 + '\x01';
  return;
}

/* PS1 0x80041504 */
int func_80041504(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar6;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar6 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_800415cc;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar6);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *puVar6 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_800415cc:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8004114C;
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
  }
  return puVar6 != (u32 *)P(0x0);
}

/* PS1 0x80041678 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 7 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80041678(u32 *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  char cVar3;
  u32 uVar4;
  u32 *puVar5;
  u32 *puVar6;
  int iVar7;
  int iVar8;
  GsCOORDINATE2 *pGVar9;
  int iVar10;
  u32 *puVar11;
  u32 *puVar12;
  u32 *puVar13;
  int iVar14;
  int *piVar15;
  u32 uVar16;
  u32 uVar17;
  u32 uVar18;
  u32 uVar19;
  u32 uVar20;
  u32 uVar21;
  u16 *puVar22;
  u16 uVar23;
  piVar15 = param_1 + 8;
  if (*(char *)P(param_1 + 0x15) == -1) {
    iVar10 = (int)(*(short *)0x800953CCu);
    iVar14 = 0;
    if (0 < iVar10) {
      piVar15 = ((u32 *)0x800BC410u);
      do {
        if (*(int *)P(*piVar15 + 0x74) == param_1[4]) {
          *(u32 *)P(*piVar15 + 0x74) = *(u32 *)P((*(int *)0x80088044u) + 0x58);
        }
        iVar14 = iVar14 + 1;
        piVar15 = piVar15 + 1;
      } while (iVar14 < iVar10);
    }
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else {
    func_8003CF90((int)param_1,piVar15);
    if (*(char *)P((int)param_1 + 0x2a) == '\x01') {
      if ((u32)(param_1[3]) != (u32)(0x0)) {
        *(u8 *)P(param_1 + 0x15) = 0xff;
        PSX_CALL(int, (), (param_1[3]))(param_1);
        func_80019BAC(param_1[4]);
        if (*(u8 *)P(param_1 + 0x15) != 0) {
          AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                       (u32)*(u8 *)P(param_1 + 0x15),param_4);
        }
        *param_1 = 0;
        param_1[3] = 0;
      }
    }
    else {
      bVar2 = *(u8 *)P(param_1 + 0x15);
      if (bVar2 == 1) {
        *(char *)P(param_1 + 0xb) = *(char *)P(param_1 + 0xb) + '\x01';
        memset((u8 *)P(&FRAME(int, 24)),'\0',0x10);
        FRAME(VECTOR, 8).vx = (u32)*(u8 *)P(param_1 + 0xb) << 8;
        FRAME(VECTOR, 8).vy = (u32)*(u8 *)P(param_1 + 0xb) << 8;
        FRAME(VECTOR, 8).vz = (u32)*(u8 *)P(param_1 + 0xb) << 8;
        FRAME(VECTOR, 8).pad = FRAME(s32, 36);
        FRAME(int, 24) = FRAME(VECTOR, 8).vx;
        FRAME(int, 28) = FRAME(VECTOR, 8).vy;
        FRAME(int, 32) = FRAME(VECTOR, 8).vz;
        RotMatrixYXZ((SVECTOR *)P(param_1[4] + 0x50),(MATRIX *)P(param_1[4] + 4));
        ScaleMatrix((MATRIX *)P(param_1[4] + 4),&FRAME(VECTOR, 8));
        *(u32 *)P(param_1[4]) = 0;
        puVar6 = (u32 *)P(param_1[4]);
        puVar13 = puVar6 + 0x14;
        pGVar9 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BA8u)));
        do {
          uVar16 = puVar6[1];
          uVar19 = puVar6[2];
          uVar21 = puVar6[3];
          pGVar9->flg = *puVar6;
          *(u32 *)P((pGVar9->coord).m[0]) = uVar16;
          *(u32 *)P((pGVar9->coord).m[0] + 2) = uVar19;
          *(u32 *)P((pGVar9->coord).m[1] + 1) = uVar21;
          puVar6 = puVar6 + 4;
          pGVar9 = (GsCOORDINATE2 *)P((pGVar9->coord).m + 2);
        } while (puVar6 != puVar13);
        func_80016878(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BA8u))));
        if (0xf < *(u8 *)P(param_1 + 0xb)) {
          func_80019BAC(param_1[4]);
          iVar10 = func_80019A74(param_1[4]);
          iVar10 = (int)(short)iVar10;
          (((u32 *)0x800B9D84u))[iVar10 * 0x1e] = 1;
          (((u16 *)0x800B9D74u))[iVar10 * 0x3c] = 0;
          (((u16 *)0x800B9D78u))[iVar10 * 0x3c] = 0;
          (((u16 *)0x800B9D76u))[iVar10 * 0x3c] = 0xff06;
          (((u16 *)0x800B9D80u))[iVar10 * 0x3c] = 500;
          (((u16 *)0x800B9D7Eu))[iVar10 * 0x3c] = 500;
          (((u16 *)0x800B9D7Cu))[iVar10 * 0x3c] = 500;
          *(u16 *)P(((u8 *)0x800B9D82u) + iVar10 * 0x78) = 0xc;
          param_1[5] = 0xc;
          *(u16 *)P(param_1 + 7) = 500;
          *(u16 *)P((int)param_1 + 0x1e) = 0xff06;
          param_1[6] = 0;
          *(u8 *)P(param_1 + 0xb) = 3;
          *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
        }
      }
      else if (bVar2 < 2) {
        if (bVar2 == 0) {
          cVar3 = *(char *)P(param_1 + 0xb);
          *(char *)P(param_1 + 0xb) = cVar3 + -1;
          if ((char)(cVar3 + -1) == '\0') {
            *(u8 *)P(param_1 + 0xb) = 0;
            *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
            psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x80095790u));
            FRAME(u32, 0) = (u32)(*(u32 *)0x80095790u);
            psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x80095794u));
            FRAME(u32, 4) = (u32)(*(u32 *)0x80095794u);
            func_80032D10((int *)P(param_1[4] + 0x18),(short *)P(&FRAME(u32, 0)),10,6);
            func_8004ED58((int *)P(param_1[4] + 0x18),0x23);
          }
          Coord_ApplyRotation((u32 *)P(param_1[4]));
          puVar5 = (u32 *)P(param_1[4]);
          puVar11 = (u32 *)P(param_1[1]);
          puVar12 = puVar5 + 0x14;
          do {
            uVar17 = puVar5[1];
            uVar18 = puVar5[2];
            uVar20 = puVar5[3];
            *puVar11 = *puVar5;
            puVar11[1] = uVar17;
            puVar11[2] = uVar18;
            puVar11[3] = uVar20;
            puVar5 = puVar5 + 4;
            puVar11 = puVar11 + 4;
          } while (puVar5 != puVar12);
          func_80017218((GsCOORDINATE2 *)P(param_1[1]));
        }
      }
      else if (bVar2 == 2) {
        if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
          iVar10 = -1;
        }
        else {
          iVar10 = func_80019FE8(param_1[4],0xffff);
          iVar10 = (int)(short)iVar10;
        }
        cVar3 = *(char *)P(param_1 + 0xb);
        *(char *)P(param_1 + 0xb) = cVar3 + -1;
        if ((char)(cVar3 + -1) == '\0') {
          puVar5 = ((u32 *)0x800BC410u);
          for (iVar10 = 0; iVar10 < (*(short *)0x800953CCu); iVar10 = iVar10 + 1) {
            puVar22 = (u16 *)P(*puVar5);
            iVar14 = func_80038E5C((int *)P(param_1[4] + 0x18),((int *)P(*(u32 *)P(puVar22 + 0x1c))));
            if ((((iVar14 < 10000) && (*(int *)P(puVar22 + 0x3a) != 0)) &&
                (iVar7 = func_80038E5C((int *)P(*(int *)P(puVar22 + 0x3a) + 0x18),
                                      ((int *)P(*(u32 *)P(puVar22 + 0x1c)))), iVar14 < iVar7)) &&
               ((*puVar22 & 0xf0) != 0x80)) {
              *(u32 *)P(puVar22 + 0x3a) = param_1[4];
            }
            puVar5 = puVar5 + 1;
          }
          *(u8 *)P(param_1 + 0xb) = 0x1e;
        }
        else if (iVar10 != -1) {
          if (*(short *)P(((u8 *)0x800B9D82u) + iVar10 * 0x78) == 1) {
            if (*(char *)P((int)param_1 + 0x2d) == '\0') {
              uVar17 = 0x1e;
              func_80033BE4((int *)P(param_1[4] + 0x18),0,0x1e,0x1e,0x1e,0xffff00);
              func_8004ED58((int *)P(param_1[4] + 0x18),0x23);
              if ((u32)(param_1[3]) != (u32)(0x0)) {
                *(u8 *)P(param_1 + 0x15) = 0xff;
                PSX_CALL(int, (), (param_1[3]))(param_1);
                func_80019BAC(param_1[4]);
                if (*(u8 *)P(param_1 + 0x15) != 0) {
                  AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                               (u32)*(u8 *)P(param_1 + 0x15),uVar17);
                }
                *param_1 = 0;
                param_1[3] = 0;
              }
              *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
            }
            else {
              memset((u8 *)P(&FRAME(VECTOR, 8).vz),'\0',0x10);
              FRAME(u32, 0) = (u32)(((u32 *)0x800B9D64u))[iVar10 * 0x1e];
              FRAME(u32, 4) = (u32)(((u32 *)0x800B9D68u))[iVar10 * 0x1e];
              FRAME(VECTOR, 8).vx = (((u32 *)0x800B9D6Cu))[iVar10 * 0x1e];
              iVar10 = -(int)(*(short *)0x80095B20u);
              FRAME(VECTOR, 8).vy = FRAME(int, 28);
              if (iVar10 < 0) {
                iVar10 = iVar10 + 0xf;
              }
              iVar14 = -(int)(*(short *)0x80095B24u);
              if (iVar14 < 0) {
                iVar14 = iVar14 + 0xf;
              }
              *(short *)P(param_1 + 9) = (short)(iVar10 >> 4);
              *(u16 *)P((int)param_1 + 0x26) = 0xff9c;
              *(short *)P(param_1 + 10) = (short)(iVar14 >> 4);
              *piVar15 = 0;
              *(u8 *)P((int)param_1 + 0x2a) = 0;
              *(char *)P((int)param_1 + 0x2d) = *(char *)P((int)param_1 + 0x2d) + -1;
              FRAME(VECTOR, 8).vz = (s32)FRAME(u32, 0);
              FRAME(VECTOR, 8).pad = (s32)FRAME(u32, 4);
              FRAME(int, 24) = FRAME(VECTOR, 8).vx;
              func_8004ED58((int *)P(param_1[4] + 0x18),0x30);
            }
          }
          else if (*(short *)P(((u8 *)0x800B9D82u) + iVar10 * 0x78) != 8) {
            iVar14 = rand();
            iVar10 = -(int)(*(short *)0x80095B20u);
            if (iVar10 < 0) {
              iVar10 = iVar10 + 7;
            }
            uVar23 = 0;
            if (-0x1f5 < (*(short *)0x80095B22u)) {
              uVar23 = 0xff9c;
            }
            iVar8 = rand();
            iVar7 = -(int)(*(short *)0x80095B24u);
            if (iVar7 < 0) {
              iVar7 = iVar7 + 7;
            }
            *(short *)P(param_1 + 9) =
                 (short)(iVar10 >> 3) + (short)iVar14 + (short)(iVar14 / 0x14) * -0x14 + -10;
            *(u16 *)P((int)param_1 + 0x26) = uVar23;
            *piVar15 = 0;
            *(u8 *)P((int)param_1 + 0x2a) = 0;
            *(short *)P(param_1 + 10) =
                 (short)(iVar7 >> 3) + (short)iVar8 + (short)(iVar8 / 0x14) * -0x14 + -10;
          }
        }
        Coord_ApplyRotation((u32 *)P(param_1[4]));
        puVar13 = (u32 *)P(param_1[4]);
        puVar6 = puVar13 + 0x14;
        pGVar9 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BA8u)));
        do {
          uVar19 = puVar13[1];
          uVar21 = puVar13[2];
          uVar16 = puVar13[3];
          pGVar9->flg = *puVar13;
          *(u32 *)P((pGVar9->coord).m[0]) = uVar19;
          *(u32 *)P((pGVar9->coord).m[0] + 2) = uVar21;
          *(u32 *)P((pGVar9->coord).m[1] + 1) = uVar16;
          puVar13 = puVar13 + 4;
          pGVar9 = (GsCOORDINATE2 *)P((pGVar9->coord).m + 2);
        } while (puVar13 != puVar6);
        func_80016878(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BA8u))));
      }
    }
  }
  return;
}

/* PS1 0x80041E00 */
u32 func_80041E00(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  u32 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  u32 uVar7;
  u32 in_a3 = 0;  /*CHECK register input*/
  int *piVar8;
  iVar6 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar5 = (*(int *)0x8009577Cu) * 0x58;
    piVar8 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80041ecc;
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar5] = 0xff;
  PSX_CALL(int, (), pcVar2)(piVar8);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar5] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar5],in_a3);
  }
  *piVar8 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_80041ecc:
  if (piVar8 == (int *)P(0x0)) {
    uVar3 = 0;
  }
  else {
    uVar3 = *param_1;
    *piVar8 = param_1[1];
    iVar6 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_80041678;
    (((u8 *)0x800BD85Cu))[iVar5] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar3;
    *(u32 *)P(iVar6 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    iVar6 = (((u32 *)0x800BD810u))[iVar1 * 0x16];
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    *(u32 *)P(iVar5 + -0x7ff427f4) = (((u32 *)0x8008C700u))[iVar6];
    uVar3 = param_1[7];
    uVar7 = param_1[8];
    *(short *)P(iVar5 + -0x7ff427d4) = (short)param_1[6];
    *(short *)P(iVar5 + -0x7ff427d2) = (short)uVar3;
    *(short *)P(iVar5 + -0x7ff427d0) = (short)uVar7;
    *(u32 *)P(iVar5 + -0x7ff427d8) = 0;
    *(u8 *)P(iVar5 + -0x7ff427ce) = 0;
    *(u8 *)P(iVar5 + -0x7ff427cc) = 0x5a;
    *(u16 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x50) = 0;
    iVar4 = rand();
    iVar6 = iVar4;
    if (iVar4 < 0) {
      iVar6 = iVar4 + 0xfff;
    }
    *(short *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x52) =
         (short)iVar4 + (short)(iVar6 >> 0xc) * -0x1000;
    iVar6 = rand();
    *(short *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x54) = (short)iVar6 + (short)(iVar6 / 0x44) * -0x44;
    *(u8 *)P(iVar5 + -0x7ff427cb) = 3;
    func_80026A3C(*piVar8,0xf02,1);
    uVar3 = 1;
  }
  return uVar3;
}

