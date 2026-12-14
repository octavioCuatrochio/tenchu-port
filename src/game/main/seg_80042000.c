/* MAIN.EXE 0x80042000-0x80044000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8004202C */
/*CHECK 4 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004202C(u32 *param_1)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 *puVar2;
  u8 bVar3;
  short sVar4;
  u32 *puVar5;
  u32 *puVar6;
  u32 pcVar7;   /* code address */
  short *psVar8;
  u32 uVar9;
  int iVar10;
  u16 *puVar11;
  int iVar12;
  u32 uVar13;
  int iVar14;
  u32 uVar15;
  uVar9 = *param_1;
  iVar14 = *(int *)P(uVar9 + 0x58);
  if ((char)param_1[0x15] == -1) {
    if (param_1 == ((u32 *)P(P(*(u32 *)0x80095798u)))) {
      iVar12 = 0;
      *(u16 *)P(iVar14 + 0x56) = (*(u16 *)0x800BE288u);
      if (0 < *(short *)P(iVar14 + 100)) {
        puVar11 = ((u16 *)0x800BE288u);
        do {
          iVar10 = iVar12 * 4;
          *(u32 *)P(*(int *)P(iVar10 + *(int *)P(iVar14 + 0x68)) + 0x6c) =
               *(u32 *)P(puVar11 + 2);
          *(int *)P(*(int *)P(iVar10 + *(int *)P(iVar14 + 0x68)) + 0x18) = (int)(short)puVar11[4];
          *(int *)P(*(int *)P(iVar10 + *(int *)P(iVar14 + 0x68)) + 0x1c) = (int)(short)puVar11[5];
          iVar12 = iVar12 + 1;
          *(int *)P(*(int *)P(iVar10 + *(int *)P(iVar14 + 0x68)) + 0x20) = (int)(short)puVar11[6];
          puVar11 = puVar11 + 6;
        } while (iVar12 < *(short *)P(iVar14 + 100));
      }
      if (*(short *)P(*param_1 + 2) == 0xb) {
        func_80026AEC(*param_1);
      }
      *(u32 *)0x80095798u /*=A()*/ = (u32 *)P(0x0);
      *(u16 *)P(*param_1 + 0xae) = 0;
    }
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar3 = (u8)param_1[0x15];
  if (bVar3 == 1) {
    psVar8 = ((short *)P(*(u32 *)P(uVar9 + 0x5c)));
    if (*psVar8 == 0xf04) {
      if (psVar8[1] != 0) {
        return;
      }
      if (psVar8[2] == 0) {
        return;
      }
      func_80026AEC(uVar9);
      psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x800957A0u));
      FRAME(u32, 0) = (u32)(*(u32 *)0x800957A0u);
      psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x800957A4u));
      FRAME(u32, 4) = (u32)(*(u32 *)0x800957A4u);
      uVar13 = 6;
      func_80032D10((int *)P(iVar14 + 0x18),(short *)P(&FRAME(u32, 0)),10,6);
      puVar5 = ((u32 *)P(P(*(u32 *)0x80095798u)));
      if ((((u32 *)P(P(*(u32 *)0x80095798u))) != (u32 *)P(0x0)) &&
         (puVar2 = ((u32 *)P(P(*(u32 *)0x80095798u))) + 3, (u32)(*puVar2) != (u32)(0x0))) {
        *(u8 *)P(((u32 *)P(P(*(u32 *)0x80095798u))) + 0x15) = 0xff;
        PSX_CALL(int, (), (*puVar2))(puVar5);
        func_80019BAC(puVar5[4]);
        if ((u8)puVar5[0x15] != 0) {
          AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),puVar5[2],(u32)(u8)puVar5[0x15],
                       uVar13);
        }
        *puVar5 = 0;
        puVar5[3] = 0;
      }
      *(u32 *)0x80095798u /*=A()*/ = param_1;
      goto LAB_800423bc;
    }
    uVar13 = 0;
    puVar6 = (u32 *)P(func_800178D8((GsCOORDINATE2 *)P(param_1[4]),0,0,0));
    uVar15 = *param_1;
    uVar9 = param_1[2];
    memset((void *)P(&FRAME(u32, 0)),'\0',0x28);
    FRAME(u32, 8) = *puVar6;
    FRAME(u32, 12) = puVar6[1];
    FRAME(u32, 16) = puVar6[2];
    FRAME(u32, 0) = (u32)uVar9;
    FRAME(u32, 4) = (u32)uVar15;
    iVar14 = rand();
    FRAME(int, 24) = iVar14 % 200 + -100;
    iVar14 = rand();
    FRAME(int, 28) = iVar14 % 100 + -200;
    iVar14 = rand();
    FRAME(int, 32) = iVar14 % 200 + -100;
    func_8003DE34((u32 *)P(&FRAME(u32, 0)));
    pcVar7 = (u32)(param_1[3]);
    if (pcVar7 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  else {
    if (bVar3 < 2) {
      if (bVar3 != 0) {
        return;
      }
      func_80026A3C(uVar9,0xf04,1);
      func_8004EFE4(*param_1,0x4c);
LAB_800423bc:
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
      return;
    }
    if (bVar3 == 2) {
      iVar12 = 0;
      *(u16 *)P(iVar14 + 0x56) = (*(u16 *)0x800BE348u);
      if (0 < *(short *)P(iVar14 + 100)) {
        puVar11 = ((u16 *)0x800BE348u);
        do {
          iVar10 = iVar12 * 4;
          *(u32 *)P(*(int *)P(iVar10 + *(int *)P(iVar14 + 0x68)) + 0x6c) =
               *(u32 *)P(puVar11 + 2);
          *(int *)P(*(int *)P(iVar10 + *(int *)P(iVar14 + 0x68)) + 0x18) = (int)(short)puVar11[4];
          *(int *)P(*(int *)P(iVar10 + *(int *)P(iVar14 + 0x68)) + 0x1c) = (int)(short)puVar11[5];
          iVar12 = iVar12 + 1;
          *(int *)P(*(int *)P(iVar10 + *(int *)P(iVar14 + 0x68)) + 0x20) = (int)(short)puVar11[6];
          puVar11 = puVar11 + 6;
        } while (iVar12 < *(short *)P(iVar14 + 100));
      }
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
      (*(u16 *)0x8009579Cu) = 600;
      (*(u32 *)0x80095670u) = 0xfffffda8;
      *(short *)P(*param_1 + 0xae) = (short)param_1[2];
      return;
    }
    if (bVar3 != 3) {
      return;
    }
    (*(u16 *)0x8009579Cu) = (*(u16 *)0x8009579Cu) - 1;
    if (0 < (int)((u32)(*(u16 *)0x8009579Cu) << 0x10)) {
      sVar4 = *(short *)P(*param_1 + 2);
      if ((sVar4 != 0x10) && (sVar4 != 0x11)) {
        if (sVar4 != 7) {
          return;
        }
        psVar8 = ((short *)P(*(u32 *)P(*param_1 + 0x5c)));
        if ((-1 < psVar8[2]) && (*psVar8 < 0x714)) {
          return;
        }
      }
    }
    psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x800957A0u));
    FRAME(u32, 0) = (u32)(*(u32 *)0x800957A0u);
    psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x800957A4u));
    FRAME(u32, 4) = (u32)(*(u32 *)0x800957A4u);
    uVar13 = 6;
    func_80032D10((int *)P(iVar14 + 0x18),(short *)P(&FRAME(u32, 0)),10,6);
    pcVar7 = (u32)(param_1[3]);
    if (pcVar7 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  PSX_CALL(int, (), pcVar7)(param_1);
  func_80019BAC(param_1[4]);
  if ((u8)param_1[0x15] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)(u8)param_1[0x15],uVar13);
  }
  *param_1 = 0;
  param_1[3] = 0;
  return;
}

/* PS1 0x800425C8 */
int func_800425C8(u32 *param_1)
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
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80042690;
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
LAB_80042690:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8004202C;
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

/* PS1 0x8004273C */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004273C(int *param_1)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  u32 *puVar2;
  u8 *puVar3;
  u32 uVar4;
  int iVar5;
  if ((char)param_1[0x15] != -1) {
    if ((char)param_1[0x15] == '\0') {
      iVar5 = *param_1;
      if (((*(short *)0x80095668u) == 0) && (0 < *(short *)P(iVar5 + 8))) {
        func_80026BB0(iVar5,3);
        func_8001AC34(((short *)P(*(u32 *)P(iVar5 + 0x5c))),0xf03);
        *(u16 *)P(iVar5 + 2) = 8;
        iVar1 = *(int *)P(*(int *)P(iVar5 + 0x5c) + 0x10);
        func_80028E60(iVar5,(u16)*(u8 *)P(iVar1 + 2),(u16)*(u8 *)P(iVar1 + 3));
      }
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
      return;
    }
    if ((char)param_1[0x15] != '\x01') {
      return;
    }
    if (*((short *)P(*(u32 *)P(*param_1 + 0x5c))) == 0xf03) {
      if ((((short *)P(*(u32 *)P(*param_1 + 0x5c))))[1] != 0xf) {
        return;
      }
      FRAME(u32, 0) = 8;
      FRAME(int, 4) = *param_1;
      puVar2 = (u32 *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P(*param_1 + 0x58) + 0x68) + 0x34))),0
                            ,0,0));
      FRAME(u32, 8) = *puVar2;
      puVar3 = func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P(*param_1 + 0x58) + 0x68) + 0x34))),0
                            ,0,0);
      FRAME(u32, 12) = *(u32 *)P(puVar3 + 4);
      uVar4 = 0;
      puVar3 = func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P(*param_1 + 0x58) + 0x68) + 0x34))),0
                            ,0,0);
      FRAME(u32, 16) = *(u32 *)P(puVar3 + 8);
      FRAME(int, 24) = (int)(short)param_1[8];
      FRAME(int, 28) = (int)*(short *)P((int)param_1 + 0x22);
      FRAME(int, 32) = (int)(short)param_1[9];
      func_80026AEC(*param_1);
      if ((u32)(param_1[3]) != (u32)(0x0)) {
        *(u8 *)P(param_1 + 0x15) = 0xff;
        PSX_CALL(int, (), (param_1[3]))(param_1);
        func_80019BAC(param_1[4]);
        if (*(u8 *)P(param_1 + 0x15) != 0) {
          AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                       (u32)*(u8 *)P(param_1 + 0x15),uVar4);
        }
        *param_1 = 0;
        param_1[3] = 0;
      }
      func_8003DE34(&FRAME(u32, 0));
      return;
    }
  }
  *(u8 *)P(param_1 + 0x15) = 0;
  return;
}

/* PS1 0x8004296C */
int func_8004296C(u32 *param_1)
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
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80042a38;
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
LAB_80042a38:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8004273C;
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
    *(u16 *)P(iVar3 + -0x7ff427d8) = *(u16 *)P(param_1 + 6);
    *(u16 *)P(iVar3 + -0x7ff427d6) = *(u16 *)P(param_1 + 7);
    *(u16 *)P(iVar3 + -0x7ff427d4) = *(u16 *)P(param_1 + 8);
  }
  return puVar6 != (u32 *)P(0x0);
}

/* PS1 0x80042B10 */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80042B10(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  u32 *puVar5;
  u32 pcVar6;   /* code address */
  int iVar7;
  if ((char)param_1[0x15] == -1) {
    if (*((short *)P(*(u32 *)P(*param_1 + 0x5c))) == 0xf04) {
      func_80026AEC(*param_1);
    }
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar1 = *(u8 *)P(param_1 + 0x15);
  if (bVar1 == 1) {
    iVar7 = *(int *)P(*param_1 + 0x5c);
    if ((*(short *)P(iVar7 + 2) == 0) && (*(short *)P(iVar7 + 4) != 0)) {
      func_8004ED58((int *)P(*(int *)P(*param_1 + 0x58) + 0x18),0x28);
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
      *(u8 *)P(param_1 + 0x10) = 0x28;
    }
    if (*((short *)P(*(u32 *)P(*param_1 + 0x5c))) == 0xf04) {
      return;
    }
    param_4 = 0;
    puVar5 = (u32 *)P(func_800178D8((GsCOORDINATE2 *)P(param_1[4]),0,0,0));
    iVar4 = *param_1;
    iVar7 = param_1[2];
    memset((u8 *)P(&FRAME(int, 0)),'\0',0x28);
    FRAME(int, 8) = *puVar5;
    FRAME(int, 12) = puVar5[1];
    FRAME(int, 16) = puVar5[2];
    FRAME(int, 0) = iVar7;
    FRAME(int, 4) = iVar4;
    iVar7 = rand();
    FRAME(VECTOR, 24).vx = iVar7 % 200 + -100;
    iVar7 = rand();
    FRAME(VECTOR, 24).vy = iVar7 % 100 + -200;
    iVar7 = rand();
    FRAME(VECTOR, 24).vz = iVar7 % 200 + -100;
    func_8003DE34(&FRAME(int, 0));
    pcVar6 = (u32)(param_1[3]);
    if (pcVar6 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
LAB_80042fb4:
    PSX_CALL(int, (), pcVar6)(param_1);
    func_80019BAC(param_1[4]);
    if (*(u8 *)P(param_1 + 0x15) != 0) {
      AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15),
                   param_4);
    }
    *param_1 = 0;
    param_1[3] = 0;
    return;
  }
  if (bVar1 < 2) {
    if (bVar1 != 0) {
      return;
    }
    iVar7 = *param_1;
    if (((*(short *)0x80095668u) == 0) && (0 < *(short *)P(iVar7 + 8))) {
      func_80026BB0(iVar7,3);
      func_8001AC34(((short *)P(*(u32 *)P(iVar7 + 0x5c))),0xf04);
      *(u16 *)P(iVar7 + 2) = 0xf;
      iVar4 = *(int *)P(*(int *)P(iVar7 + 0x5c) + 0x10);
      func_80028E60(iVar7,(u16)*(u8 *)P(iVar4 + 2),(u16)*(u8 *)P(iVar4 + 3));
    }
    func_8004EFE4(*param_1,0x4c);
    *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
    return;
  }
  if (bVar1 != 2) {
    return;
  }
  if ((*((short *)P(*(u32 *)P(*param_1 + 0x5c))) != 0xf04) ||
     (cVar2 = (char)param_1[0x10] + -1, *(char *)P(param_1 + 0x10) = cVar2, cVar2 == '\0')) {
    pcVar6 = (u32)(param_1[3]);
    if (pcVar6 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
    goto LAB_80042fb4;
  }
  iVar7 = *param_1;
  if ((*(u16 *)P(iVar7 + 0x10) & 0x2000) == 0) {
    if ((*(u16 *)P(iVar7 + 0x10) & 0x8000) == 0) goto LAB_80042e4c;
    iVar7 = *(int *)P(iVar7 + 0x58);
    sVar3 = *(short *)P(iVar7 + 0x52) + -0x20;
  }
  else {
    iVar7 = *(int *)P(iVar7 + 0x58);
    sVar3 = *(short *)P(iVar7 + 0x52) + 0x20;
  }
  *(short *)P(iVar7 + 0x52) = sVar3;
LAB_80042e4c:
  FRAME(int, 4) = *param_1;
  FRAME(int, 0) = 0x16;
  FRAME(VECTOR, 24).vx = param_1[0xc];
  FRAME(VECTOR, 24).vy = param_1[0xd];
  FRAME(VECTOR, 24).vz = param_1[0xe];
  iVar7 = *(int *)P(*param_1 + 0x58);
  if ((*(int *)P((*(int *)0x80088044u) + 0x58) == iVar7) && ((*(int *)0x80088048u) == 1)) {
    func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 40),&FRAME(int, 44));
    sVar3 = 0;
  }
  else {
    FRAME(int, 40) = (int)*(short *)P(iVar7 + 0x50);
    sVar3 = *(short *)P(iVar7 + 0x54);
    FRAME(int, 44) = (int)*(short *)P(iVar7 + 0x52);
  }
  func_80039164(&FRAME(VECTOR, 24),(short)FRAME(int, 40),(short)FRAME(int, 44),sVar3);
  FRAME(int, 8) = FRAME(VECTOR, 24).vx * 0xc + param_1[8];
  FRAME(int, 12) = FRAME(VECTOR, 24).vy * 0xc + param_1[9];
  FRAME(VECTOR, 24).vx = FRAME(VECTOR, 24).vx * 2 + FRAME(int, 8);
  FRAME(VECTOR, 24).vy = FRAME(VECTOR, 24).vy * 2 + FRAME(int, 12);
  FRAME(int, 16) = FRAME(VECTOR, 24).vz * 0xc + param_1[10];
  FRAME(VECTOR, 24).vz = FRAME(VECTOR, 24).vz * 2 + FRAME(int, 16);
  func_80047EFC(&FRAME(int, 0));
  return;
}

/* PS1 0x8004300C */
int func_8004300C(u32 *param_1)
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
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_800430d8;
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
LAB_800430d8:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_80042B10;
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
    *(u32 *)P(iVar3 + -0x7ff427d8) = param_1[2];
    *(u32 *)P(iVar3 + -0x7ff427d4) = param_1[3];
    *(u32 *)P(iVar3 + -0x7ff427d0) = param_1[4];
    *(u32 *)P(iVar3 + -0x7ff427c8) = param_1[6];
    *(u32 *)P(iVar3 + -0x7ff427c4) = param_1[7];
    *(u32 *)P(iVar3 + -0x7ff427c0) = param_1[8];
  }
  return puVar6 != (u32 *)P(0x0);
}

/* PS1 0x800431D4 */
/*CHECK 4 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 17 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800431D4(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[112] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  short sVar3;
  u16 uVar4;
  u32 uVar5;
  int bVar6;
  int bVar7;
  u16 uVar8;
  u32 pcVar9;   /* code address */
  u32 *puVar10;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  short *psVar11;
  u32 extraout_var_00 = 0;  /* upper bytes of the return register */
  u16 *puVar12;
  u32 *puVar13;
  u32 *puVar14;
  int iVar15;
  u32 uVar16;
  u32 uVar17;
  u32 uVar18;
  if ((char)param_1[0x15] == -1) {
    if (param_1[0xb] != 0) {
      func_80026AEC(param_1[0xb]);
      *(u16 *)P(param_1[0xb] + 4) = *(u16 *)P(param_1[0xb] + 4) | 0x80;
      *(u32 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x18) = 0xf3e58;
      *(u32 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x1c) = 0xf3e58;
      *(u32 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x20) = 0xf3e58;
      Coord_ApplyRotation(((u32 *)P(*(u32 *)P(param_1[0xb] + 0x58))));
    }
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else {
    bVar2 = *(u8 *)P(param_1 + 0x15);
    if (bVar2 == 1) {
      bVar7 = false;
      bVar6 = func_80028E10((*(int *)0x80095BB0u));
      if ((CONCAT31(extraout_var,bVar6) == 0) ||
         (psVar11 = func_80028DA0(0xa9), psVar11 == (short *)P(0x0))) {
        bVar7 = true;
      }
      if (bVar7) {
        (*(int *)0x80095BB0u) = func_80029954(0xa9,0xf3e58,0xf3e58,0xf3e58,0);
        *(u16 *)P((*(int *)0x80095BB0u) + 4) = *(u16 *)P((*(int *)0x80095BB0u) + 4) | 0x80;
      }
      FRAME(u32, 0) = *(u32 *)P(param_1[4] + 0x18);
      FRAME(u32, 4) = *(u32 *)P(param_1[4] + 0x1c);
      FRAME(int, 8) = *(int *)P(param_1[4] + 0x20);
      FRAME(u32, 20) = (u32)((int)FRAME(u32, 4) + -2000);
      FRAME(u32, 16) = FRAME(u32, 0);
      FRAME(int, 24) = FRAME(int, 8);
      func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),&FRAME(int, 32),(int *)P(&FRAME(u32, 16)),500,0);
      bVar7 = false;
      if (((int)FRAME(u32, 4) + -500 <= FRAME(int, 32)) && (bVar7 = true, FRAME(int, 32) < (int)FRAME(u32, 4))) {
        FRAME(u32, 4) = (u32)FRAME(int, 32);
      }
      if ((bVar7) && ((*(u16 *)P((*(int *)0x80095BB0u) + 4) & 0x80) != 0)) {
        psx_usw((u8 *)P(&FRAME(u32, 16)), (*(u32 *)0x800957A0u));
        FRAME(u32, 16) = (u32)(*(u32 *)0x800957A0u);
        psx_usw((u8 *)P(&FRAME(u32, 20)), (*(u32 *)0x800957A4u));
        FRAME(u32, 20) = (u32)(*(u32 *)0x800957A4u);
        func_80032D10((int *)P(&FRAME(u32, 0)),(short *)P(&FRAME(u32, 16)),10,6);
        func_8004ED58((int *)P(&FRAME(u32, 0)),0x23);
        iVar15 = (*(int *)0x80095BB0u);
        param_1[0xb] = (*(int *)0x80095BB0u);
        *(u16 *)P(iVar15 + 2) = 0;
        *(u16 *)P(param_1[0xb] + 8) = *(u16 *)P(param_1[0xb] + 10);
        *(u32 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x18) = FRAME(u32, 0);
        *(u32 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x1c) = FRAME(u32, 4);
        *(int *)P(*(int *)P(param_1[0xb] + 0x58) + 0x20) = FRAME(int, 8);
        *(u16 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x50) =
             *(u16 *)P(*(int *)P(*param_1 + 0x58) + 0x50);
        *(u16 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x52) =
             *(u16 *)P(*(int *)P(*param_1 + 0x58) + 0x52);
        *(u16 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x54) =
             *(u16 *)P(*(int *)P(*param_1 + 0x58) + 0x54);
        func_8002A31C(param_1[0xb],0);
        func_80026A3C(param_1[0xb],0x80f,1);
        *(u16 *)P(param_1[0xb] + 4) = *(u16 *)P(param_1[0xb] + 4) & 0xfffc;
        *(u16 *)P(param_1[0xb] + 4) = 0;
        *(u32 *)P(param_1[0xb] + 0x74) = *(u32 *)P(*param_1 + 0x58);
        *(u16 *)P(*(int *)P(param_1[0xb] + 0x5c) + 2) = 0;
        func_8001BB5C(*(int *)P(param_1[0xb] + 0x5c),1);
        *(u16 *)P(param_1[0xb] + 4) = *(u16 *)P(param_1[0xb] + 4) & 0xff7f;
        iVar15 = *((int *)P(*(u32 *)P(*(int *)P(param_1[0xb] + 0x58) + 0x68)));
        *(u16 *)P(iVar15 + 0x5a) = *(u16 *)P(iVar15 + 0x5a) | 0x4000;
        func_80026BE0(param_1[0xb],0);
        *(u16 *)P(param_1[0xb] + 0x42) = 0;
        *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
        *(u16 *)P(param_1 + 0xc) = 0x708;
      }
      else {
        *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + -1;
        *(u16 *)P(param_1 + 0xc) = 0xf;
      }
    }
    else {
      if (bVar2 < 2) {
        if (bVar2 != 0) {
          return;
        }
        func_8003CF90((int)param_1,param_1 + 8);
        if (*(char *)P((int)param_1 + 0x2a) != '\x01') {
          if (*(char *)P((int)param_1 + 0x2a) != '\x04') {
            uVar8 = (short)param_1[0xc] - 1;
            *(u16 *)P(param_1 + 0xc) = uVar8;
            if ((int)((u32)uVar8 << 0x10) < 1) {
              *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
            }
            Coord_ApplyRotation((u32 *)P(param_1[4]));
            puVar10 = (u32 *)P(param_1[4]);
            puVar13 = (u32 *)P(param_1[1]);
            puVar14 = puVar10 + 0x14;
            do {
              uVar16 = puVar10[1];
              uVar17 = puVar10[2];
              uVar18 = puVar10[3];
              *puVar13 = *puVar10;
              puVar13[1] = uVar16;
              puVar13[2] = uVar17;
              puVar13[3] = uVar18;
              puVar10 = puVar10 + 4;
              puVar13 = puVar13 + 4;
            } while (puVar10 != puVar14);
            func_80017218((GsCOORDINATE2 *)P(param_1[1]));
            return;
          }
          memset((u8 *)P(&FRAME(int, 24)),'\0',0x14);
          FRAME(u32, 0) = (u32)param_1[2];
          FRAME(u32, 4) = *(u32 *)P(param_1[4] + 0x18);
          FRAME(int, 8) = *(int *)P(param_1[4] + 0x1c);
          FRAME(int, 12) = *(int *)P(param_1[4] + 0x20);
          FRAME(u32, 16) = (u32)FRAME(int, 40);
          FRAME(int, 24) = (int)FRAME(u32, 0);
          FRAME(int, 28) = (int)FRAME(u32, 4);
          FRAME(int, 32) = FRAME(int, 8);
          FRAME(int, 36) = FRAME(int, 12);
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
          FRAME_ARR(int, 3, 48)[0] = (int)FRAME(u32, 0);
          FRAME_ARR(int, 3, 48)[1] = 1;
          FRAME_ARR(int, 3, 48)[2] = (int)FRAME(u32, 4);
          FRAME(int, 60) = FRAME(int, 8);
          FRAME(u32, 72) = 0;
          FRAME(u32, 76) = 0;
          FRAME(u32, 80) = 0;
          FRAME(int, 64) = FRAME(int, 12);
          FRAME(int, 60) = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),A(&FRAME(u32, 4)),FRAME(int, 8),FRAME(int, 12),0);
          func_8003DE34(FRAME_ARR(int, 3, 48));
          return;
        }
        pcVar9 = (u32)(param_1[3]);
        if (pcVar9 == (u32)(0x0)) {
          return;
        }
        *(u8 *)P(param_1 + 0x15) = 0xff;
      }
      else {
        if (bVar2 != 2) {
          return;
        }
        bVar7 = func_80028E10(param_1[0xb]);
        if ((CONCAT31(extraout_var_00,bVar7) == 0) && ((u32)(param_1[3]) != (u32)(0x0))) {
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
        uVar8 = (short)param_1[0xc] - 1;
        *(u16 *)P(param_1 + 0xc) = uVar8;
        if (((0 < (int)((u32)uVar8 << 0x10)) && (iVar15 = param_1[0xb], 0 < *(short *)P(iVar15 + 8))
            ) && ((*(u16 *)P(iVar15 + 4) & 0x80) == 0)) {
          if ((*(int *)0x80095358u) != ((*(int *)0x80095358u) / 0xf) * 0xf) {
            return;
          }
          sVar3 = *(short *)P(iVar15 + 2);
          if (sVar3 == 0x10) {
            return;
          }
          if (sVar3 == 8) {
            return;
          }
          if (sVar3 == 7) {
            return;
          }
          uVar4 = *(u16 *)P(*param_1 + 4);
          *(u16 *)P(*param_1 + 4) = 0x80;
          puVar12 = func_80029198((u16 *)P(param_1[0xb]),10000);
          *(u16 *)P(*param_1 + 4) = uVar4;
          if (puVar12 == (u16 *)P(0x0)) {
            if (*(int *)P(param_1[0xb] + 0x74) == param_1[4]) {
              return;
            }
            func_8002A31C(param_1[0xb],0);
            func_80026A3C(param_1[0xb],0x80f,1);
            *(u16 *)P(param_1[0xb] + 4) = *(u16 *)P(param_1[0xb] + 4) & 0xfffc;
            func_8002EE04(param_1[0xb],0);
            *(u32 *)P(param_1[0xb] + 0x74) = *(u32 *)P(*param_1 + 0x58);
            return;
          }
          if (*(int *)P(puVar12 + 0x2c) == *(int *)P(param_1[0xb] + 0x74)) {
            return;
          }
          func_8002EE04(param_1[0xb],0x5449);
          *(u32 *)P(param_1[0xb] + 0x74) = *(u32 *)P(puVar12 + 0x2c);
          *(u16 *)P(param_1[0xb] + 4) = *(u16 *)P(param_1[0xb] + 4) | 2;
          func_8002A31C(param_1[0xb],1);
          func_80026A3C(param_1[0xb],0x80e,1);
          return;
        }
        psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x800957A0u));
        FRAME(u32, 0) = (u32)(*(u32 *)0x800957A0u);
        psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x800957A4u));
        FRAME(u32, 4) = (u32)(*(u32 *)0x800957A4u);
        param_4 = 6;
        func_80032D10((int *)P(*(int *)P(param_1[0xb] + 0x58) + 0x18),(short *)P(&FRAME(u32, 0)),10,6);
        func_8004ED58((int *)P(*(int *)P(param_1[0xb] + 0x58) + 0x18),0x23);
        func_80049394(param_1[0xb]);
        pcVar9 = (u32)(param_1[3]);
        if (pcVar9 == (u32)(0x0)) {
          return;
        }
        *(u8 *)P(param_1 + 0x15) = 0xff;
      }
      PSX_CALL(int, (), pcVar9)(param_1);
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

/* PS1 0x80043AD0 */
int func_80043AD0(u32 *param_1)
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
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80043b9c;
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
LAB_80043b9c:
  if (piVar7 != (int *)P(0x0)) {
    uVar5 = *param_1;
    *piVar7 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_800431D4;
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
    uVar5 = param_1[6];
    uVar6 = param_1[8];
    *(u16 *)P(iVar3 + -0x7ff427d2) = 0xff06;
    *(short *)P(iVar3 + -0x7ff427d4) = (short)uVar5;
    *(short *)P(iVar3 + -0x7ff427d0) = (short)uVar6;
    *(u32 *)P(iVar3 + -0x7ff427d8) = 0;
    *(u8 *)P(iVar3 + -0x7ff427ce) = 0;
    *(u32 *)P(iVar3 + -0x7ff427cc) = 0;
    *(u16 *)P(iVar3 + -0x7ff427c8) = 0xf;
    func_80026A3C(*piVar7,0xf02,1);
  }
  return piVar7 != (int *)P(0x0);
}

/* PS1 0x80043C8C */
void func_80043C8C(u32 *param_1)
{
  char cVar1;
  GsCOORDINATE2 *pGVar2;
  int bVar3;
  int iVar4;
  u32 *puVar5;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  GsCOORDINATE2 *pGVar6;
  u32 *puVar7;
  u32 uVar8;
  u32 uVar9;
  u32 uVar10;
  u32 uVar11;
  pGVar2 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BACu)));
  if (*(char *)P(param_1 + 0x15) == -1) {
    func_800384AC(param_1[0x13]);
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else {
    func_8003D55C((int)param_1,param_1 + 8);
    cVar1 = *(char *)P(param_1 + 0x14);
    *(char *)P(param_1 + 0x14) = cVar1 + -1;
    if ((char)(cVar1 + -1) == '\0') {
      func_80019BAC(param_1[4]);
      iVar4 = func_80019A74(param_1[4]);
      iVar4 = (int)(short)iVar4;
      (((u16 *)0x800B9D74u))[iVar4 * 0x3c] = 0;
      (((u16 *)0x800B9D78u))[iVar4 * 0x3c] = 0;
      (((u16 *)0x800B9D76u))[iVar4 * 0x3c] = 0;
      (((u16 *)0x800B9D80u))[iVar4 * 0x3c] = 300;
      (((u16 *)0x800B9D7Eu))[iVar4 * 0x3c] = 300;
      (((u16 *)0x800B9D7Cu))[iVar4 * 0x3c] = 300;
      (((u32 *)0x800B9D84u))[iVar4 * 0x1e] = 1;
      *(u16 *)P(((u8 *)0x800B9D82u) + iVar4 * 0x78) = 1;
      *(u16 *)P(param_1 + 7) = 300;
      *(u16 *)P((int)param_1 + 0x1e) = 0;
      param_1[5] = 1;
      param_1[6] = 0;
    }
    Coord_ApplyRotation((u32 *)P(param_1[4]));
    puVar5 = (u32 *)P(param_1[4]);
    puVar7 = puVar5 + 0x14;
    pGVar6 = pGVar2;
    do {
      uVar9 = puVar5[1];
      uVar10 = puVar5[2];
      uVar11 = puVar5[3];
      pGVar6->flg = *puVar5;
      *(u32 *)P((pGVar6->coord).m[0]) = uVar9;
      *(u32 *)P((pGVar6->coord).m[0] + 2) = uVar10;
      *(u32 *)P((pGVar6->coord).m[1] + 1) = uVar11;
      puVar5 = puVar5 + 4;
      pGVar6 = (GsCOORDINATE2 *)P((pGVar6->coord).m + 2);
    } while (puVar5 != puVar7);
    func_80016878(pGVar2);
    func_80037E48((u32 *)P(param_1[0x13]),1);
    if (((*(char *)P(param_1 + 0x12) != '\0') && (*(char *)P(param_1 + 0x12) == '\x01')) &&
       (*(char *)P((int)param_1 + 0x2a) != '\0')) {
      uVar8 = 10;
      func_80033BE4((int *)P(param_1[4] + 0x18),0,0x19,10,10,0xffff00);
      func_8004ED58((int *)P(param_1[4] + 0x18),0x31);
      if ((u32)(param_1[3]) != (u32)(0x0)) {
        *(u8 *)P(param_1 + 0x15) = 0xff;
        PSX_CALL(int, (), (param_1[3]))(param_1);
        func_80019BAC(param_1[4]);
        if (*(u8 *)P(param_1 + 0x15) != 0) {
          AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                       (u32)*(u8 *)P(param_1 + 0x15),uVar8);
        }
        *param_1 = 0;
        param_1[3] = 0;
      }
    }
    if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
      iVar4 = -1;
    }
    else {
      iVar4 = func_80019FE8(param_1[4],0xffff);
      iVar4 = (int)(short)iVar4;
    }
    if ((iVar4 != -1) &&
       (bVar3 = func_80028E10((((u32 *)0x800B9D84u))[iVar4 * 0x1e]), CONCAT31(extraout_var,bVar3) != 0)) {
      func_80033868((int *)P(param_1[4] + 0x18),0x4000,2);
      func_8004ED58((int *)P(param_1[4] + 0x18),0x30);
      func_80019BAC(param_1[4]);
    }
  }
  return;
}

/* PS1 0x80043F18 */
/*CHECK 5 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_80043F18(u32 *param_1)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  u32 pcVar5;   /* code address */
  u32 *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  u32 uVar10;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 in_t1;
  u32 uVar11;
  u32 in_t2;
  u32 uVar12;
  u32 *puVar13;
  int iVar14;
  iVar14 = 0;
  func_80026A3C(param_1[1],0xf02,1);
  do {
    iVar9 = 0;
    if (7 < iVar14) {
      func_8004EFE4(param_1[1],0x4c);
      return 1;
    }
    do {
      (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
      if (0x1d < (*(int *)0x8009577Cu)) {
        (*(int *)0x8009577Cu) = 0;
      }
      iVar4 = (*(int *)0x8009577Cu);
      iVar7 = (*(int *)0x8009577Cu) * 0x58;
      puVar13 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
      iVar9 = iVar9 + 1;
      if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80044010;
    } while (iVar9 < 0x1d);
    pcVar5 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
    (((u8 *)0x800BD85Cu))[iVar7] = 0xff;
    PSX_CALL(int, (), pcVar5)(puVar13);
    func_80019BAC((((u32 *)0x800BD818u))[iVar4 * 0x16]);
    if ((u8)(((u8 *)0x800BD85Cu))[iVar7] != 0) {
      AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar4 * 0x16],
                   (u32)(u8)(((u8 *)0x800BD85Cu))[iVar7],in_a3);
    }
    *puVar13 = 0;
    (((u32 *)0x800BD814u))[iVar4 * 0x16] = 0;
LAB_80044010:
    if (puVar13 == (u32 *)P(0x0)) {
      return 0;
    }
    uVar10 = *param_1;
    *puVar13 = param_1[1];
    iVar9 = (((u32 *)0x800BD818u))[iVar4 * 0x16];
    (((u32 *)0x800BD814u))[iVar4 * 0x16] = ADDR_func_80043C8C;
    (((u8 *)0x800BD85Cu))[iVar7] = 0;
    (((u32 *)0x800BD810u))[iVar4 * 0x16] = uVar10;
    *(u32 *)P(iVar9 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar4 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar4 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar4 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar4 * 0x16]));
    (((u16 *)0x800BD824u))[iVar4 * 0x2c] = 0;
    iVar8 = (((u32 *)0x800BD818u))[iVar4 * 0x16];
    iVar9 = *(int *)P(param_1[1] + 0x58);
    uVar11 = psx_ulw((void *)P(iVar9 + 0x50U));
    uVar12 = psx_ulw((void *)P(iVar9 + 0x54U));
    uVar2 = iVar8 + 0x53U & 3;
    puVar6 = (u32 *)P((iVar8 + 0x53U) - uVar2);
    *puVar6 = *puVar6 & -1 << ((((uVar2 + 1) * 8)) & 31) | uVar11 >> ((((3 - uVar2) * 8)) & 31);
    uVar2 = iVar8 + 0x50U & 3;
    puVar6 = (u32 *)P((iVar8 + 0x50U) - uVar2);
    *puVar6 = *puVar6 & 0xffffffffU >> ((((4 - uVar2) * 8)) & 31) | uVar11 << uVar2 * 8;
    uVar2 = iVar8 + 0x57U & 3;
    puVar6 = (u32 *)P((iVar8 + 0x57U) - uVar2);
    *puVar6 = *puVar6 & -1 << ((((uVar2 + 1) * 8)) & 31) | uVar12 >> ((((3 - uVar2) * 8)) & 31);
    uVar2 = iVar8 + 0x54U & 3;
    puVar6 = (u32 *)P((iVar8 + 0x54U) - uVar2);
    *puVar6 = *puVar6 & 0xffffffffU >> ((((4 - uVar2) * 8)) & 31) | uVar12 << uVar2 * 8;
    iVar9 = *(int *)P(param_1[1] + 0x58);
    in_t1 = psx_ulw((void *)P(iVar9 + 0x50U));
    in_t2 = psx_ulw((void *)P(iVar9 + 0x54U));
    psx_usw((u8 *)P(&FRAME(u32, 0)), in_t1);
    uVar2 = (int)&FRAME(u32, 4) + 3U & 3;
    puVar6 = (u32 *)P(((int)&FRAME(u32, 4) + 3U) - uVar2);
    *puVar6 = *puVar6 & -1 << ((((uVar2 + 1) * 8)) & 31) | in_t2 >> ((((3 - uVar2) * 8)) & 31);
    FRAME(u32, 0) = (u32)in_t1;
    FRAME(u32, 4) = in_t2;
    iVar8 = rand();
    iVar9 = iVar8;
    if (iVar8 < 0) {
      iVar9 = iVar8 + 0x1ff;
    }
    (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2)) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2)) + -0x100 + (short)iVar8 + (short)(iVar9 >> 9) * -0x200;
    iVar14 = iVar14 + 1;
    func_8003C36C(param_1[1],(short *)P(&FRAME(u32, 0)),param_1 + 2,param_1 + 6);
    in_a3 = 0x1000;
    func_8003D744((int *)P(iVar7 + -0x7ff427d8),param_1 + 2,param_1 + 6,0x1000,0x400,400);
    puVar6 = func_800384F0((((u32 *)0x800BD818u))[iVar4 * 0x16],10);
    *(u32 *)P(iVar7 + -0x7ff427ac) = A(puVar6);
    *(u16 *)P(puVar6 + 1) = 0x1e;
    *(u16 *)P((int)puVar6 + 6) = 0;
    *(u16 *)P(puVar6 + 2) = 0;
    *(u16 *)P(puVar6 + 3) = 0xffe2;
    *(u16 *)P((int)puVar6 + 0xe) = 0;
    *(u16 *)P(puVar6 + 4) = 0;
    *(u8 *)P(iVar7 + -0x7ff427a8) = 8;
  } while( true );
}

