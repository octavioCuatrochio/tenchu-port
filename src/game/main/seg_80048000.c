/* MAIN.EXE 0x80048000-0x8004A000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80049394 */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80049394(int param_1)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  for (iVar4 = 0; iVar3 = 0, iVar4 < 0x19; iVar4 = iVar4 + 1) {
    for (; iVar3 < (int)(u32)*(u8 *)P(param_1 + iVar4 + 0xb4); iVar3 = iVar3 + 1) {
      puVar1 = (u32 *)P(func_800178D8((GsCOORDINATE2 *)P(*((u32 *)P(*(u32 *)P(*(int *)P(param_1 + 0x58) + 0x68)))),0,0,
                            0));
      memset((u8 *)P(&FRAME(int, 0)),'\0',0x28);
      FRAME(u32, 8) = *puVar1;
      FRAME(u32, 12) = puVar1[1];
      FRAME(u32, 16) = puVar1[2];
      FRAME(int, 0) = iVar4;
      FRAME(int, 4) = param_1;
      iVar2 = rand();
      FRAME(int, 24) = iVar2 % 200 + -100;
      iVar2 = rand();
      FRAME(int, 28) = iVar2 % 100 + -200;
      iVar2 = rand();
      FRAME(int, 32) = iVar2 % 200 + -100;
      func_8003DE34(&FRAME(int, 0));
    }
    *(u8 *)P(param_1 + iVar4 + 0xb4) = 0;
  }
  return;
}

/* PS1 0x8004952C */
void func_8004952C(void)
{
  u32 *puVar1;
  int iVar2;
  if ((*(char *)0x80095778u) == '\0') {
    func_8003C96C();
  }
  iVar2 = 0;
  if ((*(int *)0x80095358u) == ((*(int *)0x80095358u) / 10) * 10) {
    func_8004683C();
  }
  puVar1 = ((u32 *)0x800BD808u);
  for (; iVar2 < 0x1e; iVar2 = iVar2 + 1) {
    if ((u32)(puVar1[3]) != (u32)(0x0)) {
      PSX_CALL(int, (), (puVar1[3]))(puVar1);
    }
    puVar1 = puVar1 + 0x16;
  }
  return;
}

/* PS1 0x800495D8 */
void func_800495D8(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  char cVar1;
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else if ((char)param_1[0x15] == '\0') {
    (*(u32 *)0x80095670u) = 0;
    *(short *)P(*param_1 + 0xae) = (short)param_1[2];
    func_8004ED58((int *)P(0x0),0x43);
    *(u8 *)P(param_1 + 0xb) = 0x1e;
    *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
  }
  else if (((char)param_1[0x15] == '\x01') &&
          (cVar1 = (char)param_1[0xb] + -1, *(char *)P(param_1 + 0xb) = cVar1, cVar1 == '\0')) {
    *(u16 *)P(*param_1 + 0xae) = 0;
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

/* PS1 0x800496EC */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_800496EC(u32 *param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  FRAME(u32, 0) = *param_1;
  FRAME(u32, 4) = 1;
  FRAME(int, 8) = param_1[1];
  FRAME(int, 12) = param_1[2];
  FRAME(int, 16) = param_1[3];
  FRAME(u32, 24) = 0;
  FRAME(u32, 28) = 0;
  FRAME(u32, 32) = 0;
  FRAME(int, 12) = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),FRAME(int, 8),FRAME(int, 12),FRAME(int, 16),0);
  func_8003DE34(&FRAME(u32, 0));
  return 1;
}

/* PS1 0x80049768 */
int func_80049768(int param_1,int param_2)
{
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_1 == 0) {
    if (param_2 == 0) {
      param_2 = (*(int *)0x80088044u);
    }
    *(u8 *)P(param_2 + 0xcd) = 0;
  }
  else {
    if (param_1 == 1) {
      if (param_2 == 0) {
        param_2 = (*(int *)0x80088044u);
      }
      return *(char *)P(param_2 + 0xcd) == '\x01';
    }
    AdtPrintf(((char *)0x80012184u /* "not support yet %d" */),param_1,in_a2,in_a3);
  }
  return false;
}

/* PS1 0x800497E8 */
u32 func_800497E8(int param_1)
{
  u32 *puVar1;
  int iVar2;
  iVar2 = 0;
  puVar1 = ((u32 *)0x800BD808u);
  do {
    iVar2 = iVar2 + 1;
    if (*(short *)P(puVar1[4] + 0x58) == param_1) {
      return puVar1[2];
    }
    puVar1 = puVar1 + 0x16;
  } while (iVar2 < 0x1e);
  return 0;
}

/* PS1 0x8004982C */
u32 * func_8004982C(void)
{
  int iVar1;
  int iVar2;
  u32 pcVar3;   /* code address */
  int iVar4;
  int iVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *unaff_s0;
  iVar5 = 0;
  while( true ) {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar2 = (*(int *)0x8009577Cu);
    iVar4 = (*(int *)0x8009577Cu) * 0x58;
    iVar1 = (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) break;
    iVar5 = iVar5 + 1;
    if (0x1c < iVar5) {
      pcVar3 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
      (((u8 *)0x800BD85Cu))[iVar4] = 0xff;
      PSX_CALL(int, (), pcVar3)(((u32 *)0x800BD808u) + iVar1);
      func_80019BAC((((u32 *)0x800BD818u))[iVar2 * 0x16]);
      if ((u8)(((u8 *)0x800BD85Cu))[iVar4] != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar2 * 0x16],
                     (u32)(u8)(((u8 *)0x800BD85Cu))[iVar4],in_a3);
      }
      (((u32 *)0x800BD808u))[iVar1] = 0;
      (((u32 *)0x800BD814u))[iVar2 * 0x16] = 0;
      return unaff_s0 = 0;  /*CHECK a register the caller left: 0 assumed*/
    }
  }
  return unaff_s0 = 0;  /*CHECK a register the caller left: 0 assumed*/
}

/* PS1 0x80049900 */
void func_80049900(void)
{
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar1;
  int iVar2;
  puVar1 = ((u32 *)0x800BD808u);
  for (iVar2 = 0; iVar2 < 0x1e; iVar2 = iVar2 + 1) {
    if ((u32)(puVar1[3]) != (u32)(0x0)) {
      *(u8 *)P(puVar1 + 0x15) = 0xff;
      PSX_CALL(int, (), (puVar1[3]))(puVar1);
      func_80019BAC(puVar1[4]);
      if (*(u8 *)P(puVar1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),puVar1[2],(u32)*(u8 *)P(puVar1 + 0x15),
                     in_a3);
      }
      *puVar1 = 0;
      puVar1[3] = 0;
    }
    puVar1 = puVar1 + 0x16;
  }
  return;
}

/* PS1 0x80049998 */
u8 func_80049998(short param_1,int param_2)
{
  return (((u8 *)0x8008C530u))[(u32)(param_1 == 1) + ((param_2 << 0x10) >> 0xf)];
}

/* PS1 0x800499CC */
u32 func_800499CC(int param_1)
{
  u32 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  iVar4 = -1;
  iVar3 = 0;
  piVar2 = ((u32 *)0x800BE520u);
  do {
    if (piVar2[3] < 1) {
      if (iVar4 == -1) {
        iVar4 = iVar3;
      }
    }
    else if (*piVar2 == param_1) {
      iVar4 = iVar3;
      break;
    }
    iVar3 = iVar3 + 1;
    piVar2 = piVar2 + 5;
  } while (iVar3 < 5);
  if (iVar4 == -1) {
    return 0;
  }
  (((u32 *)0x800BE520u))[iVar4 * 5] = param_1;
  (((u32 *)0x800BE530u))[iVar4 * 5] = 1;
  (((u32 *)0x800BE524u))[iVar4 * 5] = (int)*(short *)P(param_1 + 8);
  (((u32 *)0x800BE528u))[iVar4 * 5] = (int)*(short *)P(param_1 + 10);
  uVar1 = 300;
  if (*(short *)P(param_1 + 8) == 0) {
    uVar1 = 100;
  }
  (((u32 *)0x800BE52Cu))[iVar4 * 5] = uVar1;
  if ((int)(((u32 *)0x800BE528u))[iVar4 * 5] < 1) {
    (((u32 *)0x800BE528u))[iVar4 * 5] = 1;
  }
  return 1;
}

/* PS1 0x80049ABC */
void func_80049ABC(void)
{
  u16 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  int iVar4;
  int iVar5;
  iVar5 = 0;
  puVar3 = ((u32 *)0x8008C5F8u);
  iVar4 = 0;
  do {
    iVar5 = iVar5 + 1;
    puVar1 = (u16 *)P(func_8004E430((u32)*(u8 *)P(puVar3 + 1)));
    func_8004DC40(puVar1,(u32 *)P((int)((u32 *)0x8008C560u) + iVar4));
    *(u16 *)P((int)((u16 *)0x8008C578u) + iVar4) = 0;
    *(u16 *)P((int)((u16 *)0x8008C57Au) + iVar4) = 0;
    uVar2 = *puVar3;
    *(u32 *)P((int)((u32 *)0x8008C560u) + iVar4) = 0x40000000;
    *(u32 *)P((int)((u32 *)0x8008C580u) + iVar4) = uVar2;
    puVar1 = (u16 *)P(func_8004E430((u32)*(u8 *)P((int)puVar3 + 5)));
    func_8004DC40(puVar1,(u32 *)P((int)((u32 *)0x8008C584u) + iVar4));
    *(u16 *)P((int)((u16 *)0x8008C59Cu) + iVar4) = 0;
    *(u16 *)P((int)((u16 *)0x8008C59Eu) + iVar4) = 0;
    uVar2 = *puVar3;
    puVar3 = puVar3 + 2;
    *(u32 *)P((int)((u32 *)0x8008C584u) + iVar4) = 0x50000000;
    *(u32 *)P((int)((u32 *)0x8008C5A4u) + iVar4) = uVar2;
    iVar4 = iVar4 + 0x50;
  } while (iVar5 < 2);
  return;
}

/* PS1 0x80049B90 */
void func_80049B90(void)
{
  u16 *puVar1;
  GsCOORDINATE2 *pGVar2;
  int *piVar3;
  u32 *puVar4;
  int iVar5;
  puVar1 = (u16 *)P(func_8004E430(0x32));
  func_8004DC40(puVar1,((u32 *)0x800BE400u));
  (*(u32 *)0x800BE400u) = 0x50000000;
  puVar1 = (u16 *)P(func_8004E430(0x33));
  func_8004DC40(puVar1,(u32 *)P((u8 *)0x800BE430u));
  iVar5 = 0;
  piVar3 = ((u32 *)0x8008C700u);
  do {
    puVar1 = (u16 *)P(func_8004E430(iVar5 + 0x14));
    pGVar2 = func_80017048((u32 *)P(0x0),puVar1);
    *piVar3 = (int)pGVar2;
    *(u32 *)P(pGVar2[1].coord.m[2] + 2) = 0x3000;
    iVar5 = iVar5 + 1;
    *(u16 *)P(*piVar3 + 0x5a) = 0x1c;
    piVar3 = piVar3 + 1;
  } while (iVar5 < 0x14);
  if (iVar5 < 0x1a) {
    piVar3 = ((u32 *)0x8008C700u) + iVar5;
    do {
      puVar1 = (u16 *)P(func_8004E430(0xf));
      pGVar2 = func_80017048((u32 *)P(0x0),puVar1);
      *piVar3 = (int)pGVar2;
      *(u32 *)P(pGVar2[1].coord.m[2] + 2) = 0x3000;
      iVar5 = iVar5 + 1;
      *(u16 *)P(*piVar3 + 0x5a) = 0x1c;
      piVar3 = piVar3 + 1;
    } while (iVar5 < 0x1a);
  }
  iVar5 = 0;
  puVar4 = ((u32 *)0x800BE460u);
  do {
    puVar1 = (u16 *)P(func_8004E430(iVar5 + 0x2e));
    func_8004DC40(puVar1,puVar4);
    *puVar4 = 0x50000000;
    iVar5 = iVar5 + 1;
    puVar4 = puVar4 + 9;
  } while (iVar5 < 4);
  func_8003C1D4();
  func_8004B330(-1);
  func_80049ABC();
  (*(u8 *)0x800957C8u) = 1;
  return;
}

/* PS1 0x80049CF0 */
void func_80049CF0(short param_1,short param_2)
{
  GsOT *ot;
  char cVar1;
  u8 uVar2;
  short sVar3;
  u32 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  GsSPRITE *_29;
  cVar1 = (*(char *)0x800BE43Eu);
  iVar5 = (*(int *)0x80095674u);
  if ((*(int *)0x80095674u) != 0x7fffffff) {
    if ((*(int *)0x80095674u) == 0) {
      _29 = (GsSPRITE *)P((u8 *)0x800BE4A8u);
      (*(char *)0x800BE43Eu) = cVar1;
    }
    else if ((*(int *)0x80095674u) < -20000) {
      _29 = (GsSPRITE *)P(0x800be4cc);
      iVar5 = 0;
      (*(char *)0x800BE43Eu) = cVar1;
    }
    else if ((*(int *)0x80095674u) < 0) {
      _29 = (GsSPRITE *)P((u8 *)0x800BE484u);
      iVar5 = 0;
      (*(char *)0x800BE43Eu) = cVar1;
      if ((*(int *)0x80095358u) == ((*(int *)0x80095358u) / 0x1e) * 0x1e) {
        func_8004ED58((int *)P(0x0),0xe);
      }
    }
    else {
      _29 = (GsSPRITE *)P((u32 *)0x800BE460u);
      (*(u16 *)0x800BE438u) = 4;
      (*(short *)0x800BE434u) = param_1 + 0x22;
      (*(short *)0x800BE436u) = param_2 + 8;
      iVar6 = (20000 - (*(int *)0x80095674u)) / 200;
      do {
        iVar7 = iVar6 / 10;
        (*(char *)0x800BE43Eu) = cVar1 + ((char)iVar6 + (char)iVar7 * -10) * '\x04';
        GsSortSprite((GsSPRITE *)P((u8 *)0x800BE430u),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        (*(short *)0x800BE434u) = (*(short *)0x800BE434u) + -6;
        iVar6 = iVar7;
        (*(char *)0x800BE43Eu) = cVar1;
      } while (iVar7 != 0);
    }
    iVar7 = -iVar5 + 20000;
    iVar6 = iVar7;
    if (iVar7 < 0) {
      iVar6 = -iVar5 + 0x4e3f;
    }
    _29->x = param_1;
    _29->y = param_2;
    uVar4 = (u32)(*(u16 *)0x80095BC0u) + (iVar6 >> 5);
    (*(u16 *)0x80095BC0u) = (u16)uVar4;
    iVar5 = rsin(uVar4 & 0xffff);
    iVar5 = iVar5 * 0x60;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0xfff;
    }
    uVar2 = (char)(iVar5 >> 0xc) + '\x7f';
    _29->b = uVar2;
    _29->g = uVar2;
    _29->r = uVar2;
    ot = ((GsOT *)P(P(*(u32 *)0x80095B08u)));
    sVar3 = (short)((iVar7 * 0x800) / 20000) + 0x800;
    _29->scalex = sVar3;
    _29->scaley = sVar3;
    GsSortSprite(_29,ot,0);
  }
  return;
}

/* PS1 0x80049F30 */
void func_80049F30(short param_1,short param_2,int param_3,int param_4,int param_5)
{
  u16 uVar1;
  int iVar2;
  GsOT *pGVar3;
  char cVar4;
  u8 uVar5;
  int iVar6;
  cVar4 = (*(char *)0x800BE43Eu);
  (*(u16 *)0x800BE438u) = 4;
  (*(short *)0x800BE434u) = param_1 + *(short *)P(((u8 *)0x8008C55Cu) + param_5 * 0x50);
  (*(short *)0x800BE436u) = param_2 + *(short *)P(((u8 *)0x8008C55Eu) + param_5 * 0x50);
  iVar6 = param_3;
  do {
    iVar2 = iVar6 / 10;
    (*(char *)0x800BE43Eu) = cVar4 + ((char)iVar6 + (char)iVar2 * -10) * '\x04';
    GsSortSprite((GsSPRITE *)P((u8 *)0x800BE430u),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    pGVar3 = ((GsOT *)P(P(*(u32 *)0x80095B08u)));
    (*(short *)0x800BE434u) = (*(short *)0x800BE434u) + -6;
    iVar6 = iVar2;
  } while (iVar2 != 0);
  iVar6 = param_5 * 0x50;
  (*(char *)0x800BE43Eu) = cVar4;
  *(short *)P(((u8 *)0x8008C564u) + iVar6) = param_1;
  *(short *)P(iVar6 + -0x7ff73a9a) = param_2;
  GsSortSprite((GsSPRITE *)P(((u32 *)0x8008C560u) + param_5 * 0x14),pGVar3,1);
  if (param_4 == 0) {
    trap(0x1c00);
  }
  if ((param_4 == -1) && (*(short *)P(((u8 *)0x8008C55Au) + iVar6) * param_3 == -0x80000000)) {
    trap(0x1800);
  }
  uVar1 = *(u16 *)P(((u8 *)0x8008C58Eu) + iVar6);
  *(short *)P(((u8 *)0x8008C58Eu) + iVar6) =
       *(short *)P(((u8 *)0x8008C558u) + iVar6) +
       (short)((*(short *)P(((u8 *)0x8008C55Au) + iVar6) * param_3) / param_4);
  if (param_4 < 0) {
    param_4 = param_4 + 3;
  }
  uVar5 = 0x80;
  if ((param_3 <= param_4 >> 2) && (uVar5 = 0xe6, ((*(u32 *)0x80095358u) & 1) == 0)) {
    uVar5 = 0x80;
  }
  (((u8 *)0x8008C59Au))[iVar6] = uVar5;
  (((u8 *)0x8008C599u))[iVar6] = uVar5;
  (((u8 *)0x8008C598u))[iVar6] = uVar5;
  pGVar3 = ((GsOT *)P(P(*(u32 *)0x80095B08u)));
  *(short *)P(((u8 *)0x8008C588u) + iVar6) = param_1;
  *(short *)P(iVar6 + -0x7ff73a76) = param_2;
  GsSortSprite((GsSPRITE *)P(((u32 *)0x8008C584u) + param_5 * 0x14),pGVar3,0);
  *(u16 *)P(((u8 *)0x8008C58Eu) + iVar6) = uVar1;
  return;
}

