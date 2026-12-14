/* MAIN.EXE 0x8003E000-0x80040000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8003E00C */
/*CHECK 13 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003E00C(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  char cVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(*param_1 + 0xcd) = 0;
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else {
    iVar3 = *param_1;
    if (*(char *)P(iVar3 + 0xcd) == '\0') {
      cVar1 = *(char *)P(iVar3 + param_1[2] + 0xb4);
      if (cVar1 != -1) {
        *(char *)P(iVar3 + param_1[2] + 0xb4) = cVar1 + '\x01';
      }
      func_80030D0C(1);
    }
    else {
      if (*((short *)P(*(u32 *)P(iVar3 + 0x5c))) == 0xe00) {
        if ((char)param_1[0x14] != '\0') {
          *(char *)P(param_1 + 0x14) = (char)param_1[0x14] + -1;
        }
        if ((*(u16 *)P(*param_1 + 0x10) & 0x10) != 0) {
          if ((char)param_1[0x14] == '\0') {
            func_80030D0C(3);
            GsSortSprite((GsSPRITE *)P((u32 *)0x800BE258u),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
            return;
          }
          return;
        }
        if ((char)param_1[0x14] == '\0') {
          FRAME(int, 0) = param_1[2];
          FRAME(int, 4) = *param_1;
          FRAME(int, 8) = *(int *)P(param_1[4] + 0x18);
          FRAME(int, 12) = *(u32 *)P(param_1[4] + 0x1c);
          FRAME(int, 16) = *(u32 *)P(param_1[4] + 0x20);
          func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),(s32 *)P(FRAME_ARR(short, 2, 48)),(s32 *)P(FRAME_ARR(u16, 2, 52)));
          piVar2 = &FRAME(int, 24);
          FRAME(u16, 44) = 0;
          FRAME(short, 40) = FRAME_ARR(short, 2, 48)[0];
          FRAME(u16, 42) = FRAME_ARR(u16, 2, 52)[0];
          func_8003C36C(FRAME(int, 4),&FRAME(short, 40),(int *)P((u16 *)0x800B5CD8u),piVar2);
          if ((u32)(param_1[3]) != (u32)(0x0)) {
            *(u8 *)P(param_1 + 0x15) = 0xff;
            PSX_CALL(int, (), (param_1[3]))(param_1);
            func_80019BAC(param_1[4]);
            if (*(u8 *)P(param_1 + 0x15) != 0) {
              AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                           (u32)*(u8 *)P(param_1 + 0x15),piVar2);
            }
            *param_1 = 0;
            param_1[3] = 0;
          }
          func_80030D0C(0xd);
        }
        else {
          FRAME(int, 0) = param_1[2];
          FRAME(int, 4) = *param_1;
          FRAME(int, 8) = *(int *)P(param_1[4] + 0x18);
          FRAME(int, 12) = *(u32 *)P(param_1[4] + 0x1c);
          FRAME(int, 16) = *(u32 *)P(param_1[4] + 0x20);
          piVar2 = &FRAME(int, 24);
          func_8003C36C(FRAME(int, 4),(short *)P(*(int *)P(*param_1 + 0x58) + 0x50),&FRAME(int, 8),piVar2);
          if ((u32)(param_1[3]) != (u32)(0x0)) {
            *(u8 *)P(param_1 + 0x15) = 0xff;
            PSX_CALL(int, (), (param_1[3]))(param_1);
            func_80019BAC(param_1[4]);
            if (*(u8 *)P(param_1 + 0x15) != 0) {
              AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                           (u32)*(u8 *)P(param_1 + 0x15),piVar2);
            }
            *param_1 = 0;
            param_1[3] = 0;
          }
        }
        func_80046B38(&FRAME(int, 0));
        return;
      }
      param_4 = 0;
      piVar2 = (int *)P(func_800178D8((GsCOORDINATE2 *)P(param_1[4]),0,0,0));
      iVar4 = *param_1;
      iVar3 = param_1[2];
      memset((u8 *)P(&FRAME(int, 0)),'\0',0x28);
      FRAME(int, 8) = *piVar2;
      FRAME(int, 12) = piVar2[1];
      FRAME(int, 16) = piVar2[2];
      FRAME(int, 0) = iVar3;
      FRAME(int, 4) = iVar4;
      iVar3 = rand();
      FRAME(int, 24) = iVar3 % 200 + -100;
      iVar3 = rand();
      FRAME(int, 28) = iVar3 % 100 + -200;
      iVar3 = rand();
      FRAME(int, 32) = iVar3 % 200 + -100;
      func_8003DE34(&FRAME(int, 0));
    }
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

/* PS1 0x8003E42C */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003E42C(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 pcVar1;   /* code address */
  int iVar2;
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  if (*(char *)P(*param_1 + 0xcd) == '\0') {
    func_80030D0C(1);
    pcVar1 = (u32)(param_1[3]);
    if (pcVar1 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  else if (*((short *)P(*(u32 *)P(*param_1 + 0x5c))) == 0x400) {
    func_80038DB0((int *)P((int *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(int, 32),(s32 *)P(FRAME_ARR(short, 2, 36)));
    if ((*(u16 *)P(*param_1 + 0x10) & 0x10) != 0) {
      if (FRAME(int, 32) < 0) {
        GsSortSprite((GsSPRITE *)P((u32 *)0x800BE258u),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        return;
      }
      return;
    }
    FRAME(VECTOR, 0).vx = (*(int *)0x80012198u);
    FRAME(VECTOR, 0).vy = (*(int *)0x8001219Cu);
    FRAME(VECTOR, 0).vz = (*(int *)0x800121A0u);
    FRAME(VECTOR, 0).pad = (*(s32 *)0x800121A4u);
    func_80039164(&FRAME(VECTOR, 0),(short)FRAME(int, 32),FRAME_ARR(short, 2, 36)[0],0);
    param_4 = 0;
    FRAME(int, 16) = FRAME(VECTOR, 0).vx + (*(s32 *)0x800B5CD8u);
    FRAME(int, 20) = FRAME(VECTOR, 0).vy + (*(s32 *)0x800B5CDCu);
    FRAME(int, 24) = FRAME(VECTOR, 0).vz + (*(s32 *)0x800B5CE0u);
    func_80039430((int *)P((int *)0x800B5CD8u),&FRAME(int, 16),((int *)0x80088034u),0);
    if (FRAME(VECTOR, 0).vx < 0) {
      FRAME(VECTOR, 0).vx = FRAME(VECTOR, 0).vx + 0xf;
    }
    FRAME(VECTOR, 0).vx = FRAME(VECTOR, 0).vx >> 4;
    if (FRAME(VECTOR, 0).vy < 0) {
      FRAME(VECTOR, 0).vy = FRAME(VECTOR, 0).vy + 0xf;
    }
    FRAME(VECTOR, 0).vy = FRAME(VECTOR, 0).vy >> 4;
    if (FRAME(VECTOR, 0).vz < 0) {
      FRAME(VECTOR, 0).vz = FRAME(VECTOR, 0).vz + 0xf;
    }
    FRAME(VECTOR, 0).vz = FRAME(VECTOR, 0).vz >> 4;
    (*(int *)0x80088034u) = (*(int *)0x80088034u) + FRAME(VECTOR, 0).vx;
    (*(int *)0x80088038u) = (*(int *)0x80088038u) + FRAME(VECTOR, 0).vy;
    (*(int *)0x8008803Cu) = (*(int *)0x8008803Cu) + FRAME(VECTOR, 0).vz;
    iVar2 = func_80038E5C((int *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x18),((int *)0x80088034u));
    if ((0 < FRAME(int, 32)) || (15000 < iVar2)) {
      iVar2 = *(int *)P((*(int *)0x80088044u) + 0x58);
      (*(int *)0x80088034u) = *(int *)P(iVar2 + 0x18);
      (*(int *)0x80088038u) = *(int *)P(iVar2 + 0x1c);
      (*(int *)0x8008803Cu) = *(int *)P(iVar2 + 0x20);
      (*(u32 *)0x80088040u) = *(u32 *)P(iVar2 + 0x24);
    }
    func_80030D0C(0xd);
    *(u8 *)P(*param_1 + 0xcd) = 0;
    pcVar1 = (u32)(param_1[3]);
    if (pcVar1 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  else {
    pcVar1 = (u32)(param_1[3]);
    if (pcVar1 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  PSX_CALL(int, (), pcVar1)(param_1);
  func_80019BAC(param_1[4]);
  if (*(u8 *)P(param_1 + 0x15) != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15),
                 param_4);
  }
  *param_1 = 0;
  param_1[3] = 0;
  return;
}

/* PS1 0x8003E714 */
void func_8003E714(int *param_1)
{
  int iVar1;
  u32 uVar2;
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else if ((*(u16 *)P(*param_1 + 0x10) & 0x10) == 0) {
    func_8002F21C();
    iVar1 = func_80038E5C((int *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x18),((u32 *)0x80088034u));
    uVar2 = 0xff0000;
    if (iVar1 < 20000) {
      *(u32 *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x18) = (*(u32 *)0x80088034u);
      *(u32 *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x1c) = (*(u32 *)0x80088038u);
      *(u32 *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x20) = (*(u32 *)0x8008803Cu);
      uVar2 = 0x32;
      func_80033BE4(((u32 *)0x80088034u),1000,0x14,0x32,0x3c,0xffffff);
    }
    func_80030D0C(0);
    if ((u32)(param_1[3]) != (u32)(0x0)) {
      *(u8 *)P(param_1 + 0x15) = 0xff;
      PSX_CALL(int, (), (param_1[3]))(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,uVar2);
      }
      *param_1 = 0;
      param_1[3] = 0;
    }
  }
  else {
    func_80030D0C(3);
    GsSortSprite((GsSPRITE *)P((u32 *)0x800BE258u),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
  }
  return;
}

/* PS1 0x8003E88C */
void func_8003E88C(u32 *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  int bVar1;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 pcVar2;   /* code address */
  GsCOORDINATE2 *pGVar3;
  u32 *puVar4;
  int iVar5;
  u32 *puVar6;
  u32 uVar7;
  u32 uVar8;
  u32 uVar9;
  GsCOORDINATE2 *pGVar10;
  pGVar10 = (GsCOORDINATE2 *)P(param_1[1]);
  if (*(char *)P(param_1 + 0x15) == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  if (*(char *)P(param_1 + 0x15) == '\0') {
    func_8003CF90((int)param_1,param_1 + 8);
    if (*(char *)P((int)param_1 + 0x2a) == '\x01') {
      pcVar2 = (u32)(param_1[3]);
      if (pcVar2 == (u32)(0x0)) {
        return;
      }
      *(u8 *)P(param_1 + 0x15) = 0xff;
LAB_8003ea50:
      PSX_CALL(int, (), pcVar2)(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,param_4);
      }
      *param_1 = 0;
      param_1[3] = 0;
      return;
    }
    if (*(char *)P((int)param_1 + 0x2a) == '\x04') {
      *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
      func_80019BAC(param_1[4]);
      iVar5 = func_80019A74(param_1[4]);
      iVar5 = (int)(short)iVar5;
      (((u16 *)0x800B9D74u))[iVar5 * 0x3c] = 0;
      (((u16 *)0x800B9D78u))[iVar5 * 0x3c] = 0;
      (((u16 *)0x800B9D76u))[iVar5 * 0x3c] = 0;
      (((u16 *)0x800B9D80u))[iVar5 * 0x3c] = 100;
      (((u16 *)0x800B9D7Eu))[iVar5 * 0x3c] = 100;
      (((u16 *)0x800B9D7Cu))[iVar5 * 0x3c] = 100;
      (((u32 *)0x800B9D84u))[iVar5 * 0x1e] = 1;
      *(u16 *)P(((u8 *)0x800B9D82u) + iVar5 * 0x78) = 1;
      *(u16 *)P(param_1 + 7) = 100;
      *(u16 *)P((int)param_1 + 0x1e) = 0;
      param_1[5] = 1;
      param_1[6] = 0;
    }
  }
  else if (*(char *)P(param_1 + 0x15) == '\x01') {
    if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
      iVar5 = -1;
    }
    else {
      iVar5 = func_80019FE8(param_1[4],0xffff);
      iVar5 = (int)(short)iVar5;
    }
    if ((iVar5 != -1) &&
       (bVar1 = func_80028E10((((u32 *)0x800B9D84u))[iVar5 * 0x1e]), CONCAT31(extraout_var,bVar1) != 0)) {
      param_4 = 10;
      func_80033BE4((int *)P(param_1[4] + 0x18),0,0x14,10,0xf,0x7f0000);
      func_8004ED58((int *)P(param_1[4] + 0x18),0x30);
      pcVar2 = (u32)(param_1[3]);
      if (pcVar2 == (u32)(0x0)) {
        return;
      }
      *(u8 *)P(param_1 + 0x15) = 0xff;
      goto LAB_8003ea50;
    }
  }
  Coord_ApplyRotation((u32 *)P(param_1[4]));
  puVar6 = (u32 *)P(param_1[4]);
  puVar4 = puVar6 + 0x14;
  pGVar3 = pGVar10;
  do {
    uVar7 = puVar6[1];
    uVar8 = puVar6[2];
    uVar9 = puVar6[3];
    pGVar3->flg = *puVar6;
    *(u32 *)P((pGVar3->coord).m[0]) = uVar7;
    *(u32 *)P((pGVar3->coord).m[0] + 2) = uVar8;
    *(u32 *)P((pGVar3->coord).m[1] + 1) = uVar9;
    puVar6 = puVar6 + 4;
    pGVar3 = (GsCOORDINATE2 *)P((pGVar3->coord).m + 2);
  } while (puVar6 != puVar4);
  func_80017218(pGVar10);
  return;
}

/* PS1 0x8003EAF8 */
int func_8003EAF8(u32 *param_1)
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
    iVar4 = iVar4 + 1;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_8003ebc8;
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
LAB_8003ebc8:
  if (puVar7 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar7 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8003E88C;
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
    func_8004ED58(param_1 + 2,0x22);
  }
  return puVar7 != (u32 *)P(0x0);
}

/* PS1 0x8003ECB4 */
int func_8003ECB4(u32 *param_1)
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
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_8003ed7c;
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
LAB_8003ed7c:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_800495D8;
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

/* PS1 0x8003EE28 */
/*CHECK 9 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003EE28(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  int bVar2;
  char cVar3;
  int *piVar4;
  u32 pcVar5;   /* code address */
  short *psVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar1 = *(u8 *)P(param_1 + 0x15);
  if (bVar1 == 1) {
    psVar6 = ((short *)P(*(u32 *)P(*param_1 + 0x5c)));
    if (*psVar6 == 0xf05) {
      if (psVar6[1] != 0) {
        return;
      }
      if (psVar6[2] == 0) {
        return;
      }
      func_80033214(((int *)P(*(u32 *)P(*param_1 + 0x38))),0x96,0xc,8);
      *(u8 *)P(param_1 + 10) = 0x4b;
      goto LAB_8003f038;
    }
    param_4 = 0;
    piVar4 = (int *)P(func_800178D8((GsCOORDINATE2 *)P(param_1[4]),0,0,0));
    iVar9 = *param_1;
    iVar7 = param_1[2];
    memset((u8 *)P(&FRAME(int, 16)),'\0',0x28);
    FRAME(int, 24) = *piVar4;
    FRAME(int, 28) = piVar4[1];
    FRAME_ARR(int, 2, 32)[0] = piVar4[2];
    FRAME(int, 16) = iVar7;
    FRAME(int, 20) = iVar9;
    iVar7 = rand();
    FRAME(int, 40) = iVar7 % 200 + -100;
    iVar7 = rand();
    FRAME(int, 44) = iVar7 % 100 + -200;
    iVar7 = rand();
    FRAME(int, 48) = iVar7 % 200 + -100;
    func_8003DE34(&FRAME(int, 16));
    pcVar5 = (u32)(param_1[3]);
    if (pcVar5 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
    goto LAB_8003f30c;
  }
  if (bVar1 < 2) {
    if (bVar1 != 0) {
      return;
    }
    func_80026A3C(*param_1,0xf05,1);
    func_8004EFE4(*param_1,0x4c);
LAB_8003f038:
    *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
    return;
  }
  if (bVar1 != 2) {
    return;
  }
  if (*((short *)P(*(u32 *)P(*param_1 + 0x5c))) != 0xf05) {
    pcVar5 = (u32)(param_1[3]);
    if (pcVar5 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
    goto LAB_8003f30c;
  }
  iVar9 = *(int *)P(*(int *)P(*param_1 + 0x58) + 0x18) + (int)(short)param_1[8];
  FRAME(int, 4) = *(int *)P(*(int *)P(*param_1 + 0x58) + 0x1c) + (int)*(short *)P((int)param_1 + 0x22);
  iVar7 = *(int *)P(*(int *)P(*param_1 + 0x58) + 0x20) + (int)(short)param_1[9];
  param_4 = 500;
  FRAME(int, 20) = FRAME(int, 4) + -2000;
  FRAME(int, 16) = iVar9;
  FRAME(int, 24) = iVar7;
  func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),FRAME_ARR(int, 2, 32),&FRAME(int, 16),500,0);
  bVar2 = false;
  if ((FRAME(int, 4) + -500 <= FRAME_ARR(int, 2, 32)[0]) && (bVar2 = true, FRAME_ARR(int, 2, 32)[0] < FRAME(int, 4))) {
    FRAME(int, 4) = FRAME_ARR(int, 2, 32)[0];
  }
  if (bVar2) {
    *(int *)P(*(int *)P(*param_1 + 0x58) + 0x18) = iVar9;
    *(int *)P(*(int *)P(*param_1 + 0x58) + 0x1c) = FRAME(int, 4);
    *(int *)P(*(int *)P(*param_1 + 0x58) + 0x20) = iVar7;
  }
  if ((*(u8 *)P(param_1 + 10) & 3) == 0) {
    iVar7 = *(int *)P(*param_1 + 0x58);
    FRAME(int, 16) = *(int *)P(iVar7 + 0x18);
    FRAME(int, 24) = *(int *)P(iVar7 + 0x20);
    FRAME(int, 28) = *(int *)P(iVar7 + 0x24);
    param_4 = 0x5000;
    FRAME(int, 20) = *(int *)P(iVar7 + 0x1c) + -300;
    func_80038AA0(&FRAME(int, 16),0,0x2000,0x5000,0x808080,0,0,0xffe2,0x10,3);
  }
  if ((*(int *)0x80088044u) == *param_1) {
    func_80030D0C(0xb);
  }
  iVar7 = *param_1;
  if ((*(u16 *)P(iVar7 + 0x10) & 0x2000) == 0) {
    if ((*(u16 *)P(iVar7 + 0x10) & 0x8000) != 0) {
      iVar7 = *(int *)P(iVar7 + 0x58);
      sVar8 = -0x40;
      goto LAB_8003f294;
    }
  }
  else {
    iVar7 = *(int *)P(iVar7 + 0x58);
    sVar8 = 0x40;
LAB_8003f294:
    param_4 = 0;
    *(short *)P(iVar7 + 0x52) = *(short *)P(iVar7 + 0x52) + sVar8;
    func_800390B8((SVECTOR *)P(param_1 + 8),0,sVar8,0);
  }
  cVar3 = (char)param_1[10] + -1;
  *(char *)P(param_1 + 10) = cVar3;
  if ((cVar3 != '\0') && ((*(u16 *)P(*param_1 + 0x14) & 0xf0) == 0)) {
    return;
  }
  func_80026AEC(*param_1);
  func_80030D0C(0);
  pcVar5 = (u32)(param_1[3]);
  if (pcVar5 == (u32)(0x0)) {
    return;
  }
  *(u8 *)P(param_1 + 0x15) = 0xff;
LAB_8003f30c:
  PSX_CALL(int, (), pcVar5)(param_1);
  func_80019BAC(param_1[4]);
  if (*(u8 *)P(param_1 + 0x15) != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15),
                 param_4);
  }
  *param_1 = 0;
  param_1[3] = 0;
  return;
}

/* PS1 0x8003F368 */
u32 func_8003F368(u32 *param_1)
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
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_8003f434;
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
LAB_8003f434:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8003EE28;
    (((u8 *)0x800BD85Cu))[iVar3] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar5;
    *(u32 *)P(iVar4 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    *(u32 *)P(iVar3 + -0x7ff427f4) = 0;
    *(u16 *)P(iVar3 + -0x7ff427d8) = *(u16 *)P(param_1 + 6);
    *(u16 *)P(iVar3 + -0x7ff427d6) = *(u16 *)P(param_1 + 7);
    *(u16 *)P(iVar3 + -0x7ff427d4) = *(u16 *)P(param_1 + 8);
  }
  return 0;
}

/* PS1 0x8003F4F0 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003F4F0(u32 *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  char cVar2;
  u32 auVar3;
  u32 pcVar4;   /* code address */
  u32 *puVar5;
  u32 uVar6;
  u32 uVar7;
  GsCOORDINATE2 *pGVar8;
  u32 *puVar9;
  u32 uVar10;
  u32 uVar11;
  u32 uVar12;
  GsCOORDINATE2 *pGVar13;
  int iVar14;
  u32 *puVar15;
  pGVar13 = (GsCOORDINATE2 *)P(param_1[1]);
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  func_8003CF90((int)param_1,(int *)P(param_1 + 8));
  if (*(char *)P((int)param_1 + 0x2a) == '\x01') {
    pcVar4 = (u32)(param_1[3]);
    if (pcVar4 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  else {
    Coord_ApplyRotation((u32 *)P(param_1[4]));
    puVar5 = (u32 *)P(param_1[4]);
    puVar9 = puVar5 + 0x14;
    pGVar8 = pGVar13;
    do {
      uVar10 = puVar5[1];
      uVar11 = puVar5[2];
      uVar12 = puVar5[3];
      pGVar8->flg = *puVar5;
      *(u32 *)P((pGVar8->coord).m[0]) = uVar10;
      *(u32 *)P((pGVar8->coord).m[0] + 2) = uVar11;
      *(u32 *)P((pGVar8->coord).m[1] + 1) = uVar12;
      puVar5 = puVar5 + 4;
      pGVar8 = (GsCOORDINATE2 *)P((pGVar8->coord).m + 2);
    } while (puVar5 != puVar9);
    func_80017218(pGVar13);
    cVar2 = (char)param_1[0xb];
    *(u8 *)P(param_1 + 0xb) = cVar2 - 1U;
    if ((char)param_1[0x15] == '\0') {
      if (cVar2 == '\x01') {
        func_8004ED58((int *)P(param_1[4] + 0x18),0x23);
        *(u8 *)P(param_1 + 0xb) = 0x78;
        *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
        return;
      }
      return;
    }
    if ((char)param_1[0x15] != '\x01') {
      return;
    }
    if (cVar2 != '\x01') {
      if ((cVar2 - 1U & 1) == 0) {
        psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x80095788u));
        FRAME(u32, 0) = (u32)(*(u32 *)0x80095788u);
        psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x8009578Cu));
        FRAME(u32, 4) = (u32)(*(u32 *)0x8009578Cu);
        memset((u8 *)P(&FRAME(int, 24)),'\0',0x10);
        FRAME(int, 8) = *(int *)P(param_1[4] + 0x18);
        FRAME(int, 12) = *(int *)P(param_1[4] + 0x1c);
        FRAME(u32, 16) = *(u32 *)P(param_1[4] + 0x20);
        FRAME(u32, 20) = FRAME(u32, 36);
        FRAME(int, 24) = FRAME(int, 8);
        FRAME(int, 28) = FRAME(int, 12);
        FRAME(u32, 32) = FRAME(u32, 16);
        func_80032D10(&FRAME(int, 8),(short *)P(&FRAME(u32, 0)),1,3);
      }
      if (((*(u32 *)0x80095358u) & 0xf) != 0) {
        return;
      }
      uVar6 = param_1[4];
      FRAME(int, 8) = 0;
      FRAME(int, 12) = *(int *)P(uVar6 + 0x18);
      FRAME(u32, 16) = *(u32 *)P(uVar6 + 0x1c);
      FRAME(u32, 20) = *(u32 *)P(uVar6 + 0x20);
      FRAME(int, 28) = 2000;
      do {
        puVar15 = ((u32 *)0x800BC410u) + FRAME(int, 8);
        for (iVar14 = FRAME(int, 8); uVar6 = 0, iVar14 < (*(short *)0x800953CCu); iVar14 = iVar14 + 1) {
          uVar6 = *puVar15;
          if (((0 < *(short *)P(uVar6 + 8)) && ((*(u16 *)P(uVar6 + 4) & 0x80) == 0)) &&
             (uVar7 = func_80038E5C(&FRAME(int, 12),((int *)P(*(u32 *)P(uVar6 + 0x38)))), (int)uVar7 < FRAME(int, 28))) {
            FRAME(int, 8) = iVar14 + 1;
            FRAME(u32, 0) = (u32)uVar6;
            FRAME(u32, 4) = (u32)uVar7;
            break;
          }
          puVar15 = puVar15 + 1;
        }
        auVar3 = FRAME(u32, 0);
        if (uVar6 == 0) {
          return;
        }
        if (((FRAME(u32, 0) != (u32)*param_1) && (*(short *)P((int)FRAME(u32, 0) + 8) != -1))
           && (*((short *)P(*(u32 *)P((int)FRAME(u32, 0) + 0x5c))) != 0x100b)) {
          if (((*(short *)0x80095668u) == 0) && (0 < *(short *)P((int)FRAME(u32, 0) + 8))) {
            func_80026BB0(A(&FRAME(u32, 0)),3);
            func_8001AC34(((short *)P(*(u32 *)P((int)auVar3 + 0x5c))),0x100b);
            *(u16 *)P((int)auVar3 + 2) = 0x10;
            iVar14 = *(int *)P(*(int *)P((int)auVar3 + 0x5c) + 0x10);
            func_80028E60((int)auVar3,(u16)*(u8 *)P(iVar14 + 2),(u16)*(u8 *)P(iVar14 + 3));
          }
          func_8004EFE4(A(&FRAME(u32, 0)),6);
        }
      } while( true );
    }
    pcVar4 = (u32)(param_1[3]);
    if (pcVar4 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  PSX_CALL(int, (), pcVar4)(param_1);
  func_80019BAC(param_1[4]);
  if ((u8)param_1[0x15] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)(u8)param_1[0x15],param_4);
  }
  *param_1 = 0;
  param_1[3] = 0;
  return;
}

/* PS1 0x8003F8C4 */
int func_8003F8C4(u32 *param_1)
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
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_8003f990;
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
LAB_8003f990:
  if (puVar7 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar7 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8003F4F0;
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
    *(u8 *)P(iVar3 + -0x7ff427cc) = 10;
  }
  return puVar7 != (u32 *)P(0x0);
}

/* PS1 0x8003FA70 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 9 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003FA70(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  short sVar3;
  u32 uVar4;
  int iVar5;
  int *piVar6;
  u32 *puVar7;
  int iVar8;
  u32 pcVar9;   /* code address */
  GsCOORDINATE2 *pGVar10;
  u32 *puVar11;
  u32 uVar12;
  u32 uVar13;
  u32 uVar14;
  GsCOORDINATE2 *pGVar15;
  int iVar16;
  u32 uVar17;
  pGVar15 = (GsCOORDINATE2 *)P(param_1[1]);
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar2 = *(u8 *)P(param_1 + 0x15);
  if (bVar2 == 1) {
    if (*((short *)P(*(u32 *)P(*param_1 + 0x5c))) == 0xf01) {
      sVar3 = (((short *)P(*(u32 *)P(*param_1 + 0x5c))))[1];
      if (sVar3 == 0x37) {
        *(u8 *)P(param_1 + 0x15) = 2;
        return;
      }
      if (sVar3 < 4) {
        return;
      }
      Coord_ApplyRotation((u32 *)P(param_1[4]));
      puVar7 = (u32 *)P(param_1[4]);
      puVar11 = puVar7 + 0x14;
      pGVar10 = pGVar15;
      do {
        uVar13 = puVar7[1];
        uVar14 = puVar7[2];
        uVar12 = puVar7[3];
        pGVar10->flg = *puVar7;
        *(u32 *)P((pGVar10->coord).m[0]) = uVar13;
        *(u32 *)P((pGVar10->coord).m[0] + 2) = uVar14;
        *(u32 *)P((pGVar10->coord).m[1] + 1) = uVar12;
        puVar7 = puVar7 + 4;
        pGVar10 = (GsCOORDINATE2 *)P((pGVar10->coord).m + 2);
      } while (puVar7 != puVar11);
      *(u32 *)P(pGVar15[1].coord.m[2] + 2) = 0x2000;
      func_80017218(pGVar15);
      return;
    }
    param_4 = 0;
    piVar6 = (int *)P(func_800178D8((GsCOORDINATE2 *)P(param_1[4]),0,0,0));
    iVar16 = *param_1;
    uVar17 = param_1[2];
    memset((u8 *)P(&FRAME(u32, 0)),'\0',0x28);
    FRAME(int, 8) = *piVar6;
    FRAME(u32, 12) = piVar6[1];
    FRAME(u32, 16) = (u32)piVar6[2];
    FRAME(u32, 0) = uVar17;
    FRAME(int, 4) = iVar16;
    iVar16 = rand();
    FRAME(u32, 24) = iVar16 % 200 - 100;
    iVar16 = rand();
    FRAME(u32, 28) = iVar16 % 100 - 200;
    iVar16 = rand();
    FRAME(int, 32) = iVar16 % 200 + -100;
    func_8003DE34(&FRAME(u32, 0));
    pcVar9 = (u32)(param_1[3]);
    if (pcVar9 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  else {
    if (bVar2 < 2) {
      if (bVar2 != 0) {
        return;
      }
      iVar16 = *param_1;
      if (((*(short *)0x80095668u) == 0) && (0 < *(short *)P(iVar16 + 8))) {
        func_80026BB0(iVar16,3);
        func_8001AC34(((short *)P(*(u32 *)P(iVar16 + 0x5c))),0xf01);
        *(u16 *)P(iVar16 + 2) = 0xf;
        iVar5 = *(int *)P(*(int *)P(iVar16 + 0x5c) + 0x10);
        func_80028E60(iVar16,(u16)*(u8 *)P(iVar5 + 2),(u16)*(u8 *)P(iVar5 + 3));
      }
      iVar16 = *(int *)P(*param_1 + 0x58);
      if (*(short *)P(iVar16 + 100) < 0xf) {
        *(u32 *)P(param_1[4] + 0x48) = *(u32 *)P(*(int *)P(iVar16 + 0x68) + 8);
      }
      else {
        *(u32 *)P(param_1[4] + 0x48) = *(u32 *)P(*(int *)P(iVar16 + 0x68) + 0x38);
      }
      *(u32 *)P(param_1[4] + 0x18) = 0;
      *(u32 *)P(param_1[4] + 0x1c) = 0x32;
      *(u32 *)P(param_1[4] + 0x20) = 0;
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
      return;
    }
    iVar16 = 0;
    if (bVar2 != 2) {
      return;
    }
    *(u16 *)P(*param_1 + 8) = *(u16 *)P(*param_1 + 10);
    for (; iVar16 < 0x14; iVar16 = iVar16 + 1) {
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
      uVar4 = FRAME(u32, 28);
      FRAME(u32, 24) = CONCAT22((short)iVar5 + (short)(iVar5 / 10) * -10 + -0x1e,(u16)FRAME(u32, 24));
      FRAME(u32, 16) = (u32)FRAME(u32, 24);
      psx_usw((u8 *)P(&FRAME(u32, 16)), FRAME(u32, 24));
      psx_usw((u8 *)P(&FRAME(u32, 20)), uVar4);
      FRAME(u32, 20) = (u32)uVar4;
      iVar8 = rand();
      iVar5 = iVar8;
      if (iVar8 < 0) {
        iVar5 = iVar8 + 0xf;
      }
      param_4 = 0xffff7e;
      func_800389AC(&FRAME(u32, 0),A(&FRAME(u32, 16)),(char)iVar8 + (char)(iVar5 >> 4) * -0x10 + '\x0f',
                   0xffff7e);
    }
    func_8004ED58(((int *)P(*(u32 *)P(*param_1 + 0x38))),0x24);
    pcVar9 = (u32)(param_1[3]);
    if (pcVar9 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
  }
  PSX_CALL(int, (), pcVar9)(param_1);
  func_80019BAC(param_1[4]);
  if (*(u8 *)P(param_1 + 0x15) != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15),
                 param_4);
  }
  *param_1 = 0;
  param_1[3] = 0;
  return;
}

