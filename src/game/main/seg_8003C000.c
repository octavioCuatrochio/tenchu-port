/* MAIN.EXE 0x8003C000-0x8003E000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8003C000 */
void func_8003C000(u8 *param_1)
{
  memcpy((u8 *)P((u16 *)0x800BC7E8u),param_1,0xff0);
  return;
}

/* PS1 0x8003C02C */
void func_8003C02C(u8 *param_1,u32 param_2)
{
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_2 < 0xff0) {
    AdtPrintf(((char *)0x800120D8u /* "enemy storing size too small %d/%d" */),param_2,0xff0,in_a3);
  }
  else {
    memcpy(param_1,(u8 *)P((u16 *)0x800BC7E8u),0xff0);
  }
  return;
}

/* PS1 0x8003C074 */
void func_8003C074(void)
{
  int iVar1;
  iVar1 = func_8003BA00();
  if (iVar1 != -1) {
    (((u16 *)0x800BC7E8u))[iVar1 * 0x44] = 0xffff;
    func_8003BBA4(0);
  }
  return;
}

/* PS1 0x8003C0CC */
void func_8003C0CC(int param_1)
{
  if (param_1 != 0) {
    Mem_Free(P(*(int *)P(param_1 + 4)));
    Mem_Free(P(param_1));
  }
  return;
}

/* PS1 0x8003C104 */
int func_8003C104(u16 param_1,u16 param_2,u32 param_3,u32 param_4,
                u32 param_5,u16 param_6)
{
  int iVar1;
  short *psVar2;
  iVar1 = 0;
  psVar2 = ((u16 *)0x800BC7E8u);
  do {
    if (*psVar2 == -1) goto LAB_8003c144;
    iVar1 = iVar1 + 1;
    psVar2 = psVar2 + 0x44;
  } while (iVar1 < 0x1e);
  iVar1 = -1;
LAB_8003c144:
  if (iVar1 == -1) {
    return -1;
  }
  (((u16 *)0x800BC7E8u))[iVar1 * 0x44] = param_1;
  (((u16 *)0x800BC7EAu))[iVar1 * 0x44] = param_2;
  (((u16 *)0x800BC7ECu))[iVar1 * 0x44] = 0;
  (((u32 *)0x800BC7F0u))[iVar1 * 0x22] = param_3;
  (((u32 *)0x800BC7F4u))[iVar1 * 0x22] = param_4;
  (((u16 *)0x800BC7FCu))[iVar1 * 0x44] = param_6;
  (((u32 *)0x800BC7F8u))[iVar1 * 0x22] = param_5;
  return iVar1;
}

/* PS1 0x8003C190 */
void func_8003C190(void)
{
  u16 *puVar1;
  int iVar2;
  iVar2 = 0x1d;
  puVar1 = ((u16 *)0x800BD750u);
  do {
    *puVar1 = 0xffff;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + -0x44;
  } while (-1 < iVar2);
  func_8003BBA4(0);
  return;
}

/* PS1 0x8003C1D4 */
void func_8003C1D4(void)
{
  u16 *puVar1;
  int iVar2;
  iVar2 = 0x1d;
  puVar1 = ((u16 *)0x800BD750u);
  do {
    *puVar1 = 0xffff;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + -0x44;
  } while (-1 < iVar2);
  return;
}

/* PS1 0x8003C200 */
void func_8003C200(int param_1)
{
  u32 *puVar1;
  char *pcVar2;
  u8 *puVar3;
  u8 *puVar4;
  u8 *local_18 [4];
  local_18[0] = ((u8 *)P(P(*(u32 *)0x800120CCu)));
  local_18[1] = ((u8 *)P(P(*(u32 *)0x800120D0u)));
  local_18[2] = ((u8 *)P(P(*(u32 *)0x800120D4u)));
  pcVar2 = local_18[param_1];
  puVar3 = ((u8 *)P(P(*(u32 *)0x800120D0u)));
  puVar4 = ((u8 *)P(P(*(u32 *)0x800120D4u)));
  puVar1 = P(func_8005A668(0,pcVar2));
  if (puVar1 == (u32 *)P(0x0)) {
    AdtPrintf(((char *)0x800120B8u /* "load layout error" */),pcVar2,puVar3,puVar4);
  }
  else {
    func_8003C000((u8 *)P(puVar1));
    func_8003C6FC((int *)P(puVar1 + 0x4e2));
    Mem_Free(P((int)puVar1));
  }
  func_8003BBA4(1);
  return;
}

/* PS1 0x8003C28C */
void func_8003C28C(u8 param_1)
{
  u32 *puVar1;
  char *in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  puVar1 = P(func_8005A668((u32)param_1,in_a1));
  if (puVar1 == (u32 *)P(0x0)) {
    AdtPrintf(((char *)0x800120B8u /* "load layout error" */),in_a1,in_a2,in_a3);
  }
  else {
    func_8003C000((u8 *)P(puVar1));
    func_8003C6FC((int *)P(puVar1 + 0x4e2));
    Mem_Free(P((int)puVar1));
  }
  return;
}

/* PS1 0x8003C2E4 */
void func_8003C2E4(int param_1)
{
  int iVar1;
  int iVar2;
  if (param_1 != 0) {
    iVar2 = 0;
    if (0 < *(short *)P(param_1 + 0x5c)) {
      do {
        iVar1 = iVar2 * 4;
        iVar2 = iVar2 + 1;
        func_80017D48(*(int *)P(iVar1 + *(int *)P(param_1 + 0x60)));
      } while (iVar2 < *(short *)P(param_1 + 0x5c));
    }
    Mem_Free(P(*(int *)P(param_1 + 0x60)));
    Mem_Free(P(*(int *)P(param_1 + 100)));
    Mem_Free(P(param_1));
  }
  return;
}

/* PS1 0x8003C36C */
/*CHECK 4 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_8003C36C(int param_1,short *param_2,int *param_3,int *param_4)
{
  u8 __frame[112] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  iVar8 = 0;
  FRAME(VECTOR, 40).vx = (*(int *)0x80012150u);
  FRAME(VECTOR, 40).vy = (*(int *)0x80012154u);
  FRAME(VECTOR, 40).vz = (*(int *)0x80012158u);
  FRAME(VECTOR, 40).pad = (*(int *)0x8001215Cu);
  func_80039164(&FRAME(VECTOR, 40),*param_2,param_2[1],param_2[2]);
  FRAME(VECTOR, 40).vx = FRAME(VECTOR, 40).vx + *param_3;
  FRAME(VECTOR, 40).vy = FRAME(VECTOR, 40).vy + param_3[1];
  FRAME(VECTOR, 40).vz = FRAME(VECTOR, 40).vz + param_3[2];
  func_80039430(param_3,&FRAME(VECTOR, 40).vx,&FRAME(VECTOR, 56).vx,0);
  *param_4 = FRAME(VECTOR, 56).vx;
  param_4[1] = FRAME(VECTOR, 56).vy;
  param_4[2] = FRAME(VECTOR, 56).vz;
  iVar2 = func_80038E5C(&FRAME(VECTOR, 56).vx,param_3);
  FRAME(SVECTOR, 32).vx = -*param_2;
  FRAME(SVECTOR, 32).vy = -param_2[1];
  FRAME(SVECTOR, 32).vz = -param_2[2];
  RotMatrix(&FRAME(SVECTOR, 32),&FRAME(MATRIX, 0));
  piVar6 = ((u32 *)0x800BC410u);
  for (iVar7 = 0; iVar7 < (*(short *)0x800953CCu); iVar7 = iVar7 + 1) {
    iVar5 = *piVar6;
    piVar3 = (int *)P(func_800178D8((GsCOORDINATE2 *)P(*((u32 *)P(*(u32 *)P(*(int *)P(iVar5 + 0x58) + 0x68)))),0
                                 ,0,0));
    FRAME(VECTOR, 40).vx = *piVar3;
    FRAME(VECTOR, 40).vy = piVar3[1];
    FRAME(VECTOR, 40).vz = piVar3[2];
    FRAME(VECTOR, 40).pad = piVar3[3];
    FRAME(VECTOR, 56).vx = FRAME(VECTOR, 40).vx;
    FRAME(VECTOR, 56).vy = FRAME(VECTOR, 40).vy;
    FRAME(VECTOR, 56).vz = FRAME(VECTOR, 40).vz;
    FRAME(VECTOR, 56).pad = FRAME(VECTOR, 40).pad;
    if ((0 < *(short *)P(iVar5 + 8)) && (iVar5 != param_1)) {
      FRAME(VECTOR, 56).vx = FRAME(VECTOR, 40).vx - *param_3;
      FRAME(VECTOR, 56).vy = FRAME(VECTOR, 40).vy - param_3[1];
      FRAME(VECTOR, 56).vz = FRAME(VECTOR, 40).vz - param_3[2];
      ApplyMatrixLV(&FRAME(MATRIX, 0),&FRAME(VECTOR, 56),&FRAME(VECTOR, 56));
      FRAME(VECTOR, 56).vz = -FRAME(VECTOR, 56).vz;
      if (100 < FRAME(VECTOR, 56).vz) {
        bVar1 = false;
        iVar4 = abs(FRAME(VECTOR, 56).vx);
        if (iVar4 < 500) {
          iVar4 = abs(FRAME(VECTOR, 56).vy);
          bVar1 = iVar4 < 1000;
        }
        if ((bVar1) && (FRAME(VECTOR, 56).vz < iVar2)) {
          *param_4 = FRAME(VECTOR, 40).vx;
          param_4[1] = FRAME(VECTOR, 40).vy;
          param_4[2] = FRAME(VECTOR, 40).vz;
          param_4[3] = FRAME(VECTOR, 40).pad;
          iVar2 = FRAME(VECTOR, 56).vz;
          iVar8 = iVar5;
        }
      }
    }
    piVar6 = piVar6 + 1;
  }
  return iVar8;
}

/* PS1 0x8003C644 */
void func_8003C644(u32 *param_1,u32 param_2)
{
  u32 *puVar1;
  int iVar2;
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_2 < 600) {
    AdtPrintf(((char *)0x80012160u /* "item storing size too small %d/%d" */),param_2,600,in_a3);
  }
  else {
    iVar2 = 0;
    puVar1 = ((u32 *)0x800BD808u);
    do {
      if (puVar1[3] == 0) {
        *param_1 = 0xffffffff;
      }
      else {
        *param_1 = puVar1[2];
        param_1[1] = *(u32 *)P(puVar1[4] + 0x18);
        param_1[2] = *(u32 *)P(puVar1[4] + 0x1c);
        param_1[3] = *(u32 *)P(puVar1[4] + 0x20);
      }
      param_1 = param_1 + 5;
      iVar2 = iVar2 + 1;
      puVar1 = puVar1 + 0x16;
    } while (iVar2 < 0x1e);
  }
  return;
}

/* PS1 0x8003C6FC */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003C6FC(int *param_1)
{
  u8 __frame[88] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  int iVar8;
  puVar3 = ((u32 *)0x800BD808u);
  for (iVar4 = 0; iVar8 = 0, iVar4 < 0x1e; iVar4 = iVar4 + 1) {
    if ((u32)(puVar3[3]) != (u32)(0x0)) {
      *(u8 *)P(puVar3 + 0x15) = 0xff;
      PSX_CALL(int, (), (puVar3[3]))(puVar3);
      func_80019BAC(puVar3[4]);
      if (*(u8 *)P(puVar3 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),puVar3[2],(u32)*(u8 *)P(puVar3 + 0x15),
                     in_a3);
      }
      *puVar3 = 0;
      puVar3[3] = 0;
    }
    puVar3 = puVar3 + 0x16;
  }
  do {
    if (0x1d < iVar8) {
      return;
    }
    if (*param_1 != -1) {
      memset((u8 *)P(&FRAME(int, 24)),'\0',0x14);
      FRAME(int, 0) = *param_1;
      FRAME(int, 4) = param_1[1];
      FRAME(int, 8) = param_1[2];
      FRAME(int, 12) = param_1[3];
      FRAME(int, 16) = param_1[4];
      FRAME(int, 24) = FRAME(int, 0);
      FRAME(int, 28) = FRAME(int, 4);
      FRAME(int, 32) = FRAME(int, 8);
      FRAME(int, 36) = FRAME(int, 12);
      FRAME(int, 40) = FRAME(int, 16);
      iVar4 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),FRAME(int, 4),FRAME(int, 8),FRAME(int, 12),1);
      if ((iVar4 == -0x80000000) || (iVar1 = abs(iVar4 - FRAME(int, 8)), 999 < iVar1)) {
        psVar7 = ((u16 *)0x8008C548u);
        iVar1 = 0;
        while( true ) {
          if (3 < iVar1) break;
          iVar6 = FRAME(int, 4) + *psVar7 * 1000;
          iVar5 = FRAME(int, 12) + psVar7[1] * 1000;
          iVar4 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),iVar6,FRAME(int, 8),iVar5,1);
          if ((iVar4 != -0x80000000) && (iVar2 = abs(iVar4 - FRAME(int, 8)), iVar2 < 1000)) {
            FRAME(int, 4) = iVar6;
            FRAME(int, 12) = iVar5;
            break;
          }
          psVar7 = psVar7 + 2;
          iVar1 = iVar1 + 1;
        }
        if (iVar1 == 4) goto LAB_8003c924;
      }
      FRAME(int, 8) = iVar4;
      func_800496EC(&FRAME(int, 0));
    }
LAB_8003c924:
    param_1 = param_1 + 5;
    iVar8 = iVar8 + 1;
  } while( true );
}

/* PS1 0x8003C96C */
void func_8003C96C(void)
{
  u32 uVar1;
  u32 uVar2;
  u16 *puVar3;
  u32 *puVar4;
  u32 *puVar5;
  int iVar6;
  uVar1 = func_8004E530(0x14);
  (*(u32 *)0x80095BA0u) = func_80017A78(uVar1);
  uVar1 = func_8004E530(0x15);
  (*(u32 *)0x80095BA4u) = func_80017A78(uVar1);
  uVar1 = func_8004E530(0x1b);
  (*(u32 *)0x80095BA8u) = func_80017A78(uVar1);
  uVar1 = func_8004E530(0x1c);
  (*(u32 *)0x80095BACu) = func_80017A78(uVar1);
  iVar6 = 0;
  puVar4 = ((u32 *)0x800BD808u);
  do {
    uVar2 = func_80017A78(0);
    puVar4[4] = uVar2;
    puVar4[3] = 0;
    iVar6 = iVar6 + 1;
    puVar4 = puVar4 + 0x16;
  } while (iVar6 < 0x1e);
  puVar5 = ((u32 *)0x800BE258u);
  for (iVar6 = 0; iVar6 < 1; iVar6 = iVar6 + 1) {
    puVar3 = (u16 *)P(func_8004E430(0x34));
    func_8004DC40(puVar3,puVar5);
    *puVar5 = 0x50000000;
    puVar5 = puVar5 + 9;
  }
  puVar3 = (u16 *)P(func_8004E430(7));
  *(u32 *)0x80095BB4u /*=A()*/ = func_80017048((u32 *)P(0x0),puVar3);
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB4u)))[1].coord.t[0] = 0x50000000;
  puVar3 = (u16 *)P(func_8004E430(6));
  *(u32 *)0x80095BB8u /*=A()*/ = func_80017048((u32 *)P(0x0),puVar3);
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)))[1].coord.t[0] = 0x60000000;
  puVar3 = (u16 *)P(func_8004E430(0xd));
  func_8004DC40(puVar3,(u32 *)P((u8 *)0x800BD7D8u));
  (*(u8 *)0x80095778u) = 1;
  return;
}

/* PS1 0x8003CAB0 */
void func_8003CAB0(short param_1,int param_2)
{
  int iVar1;
  int iVar2;
  u16 *puVar3;
  int iVar4;
  int iVar5;
  (*(int *)0x80095BB0u) = func_80029954(0xa9,0xf3e58,0xf3e58,0xf3e58,0);
  *(u16 *)P((*(int *)0x80095BB0u) + 4) = *(u16 *)P((*(int *)0x80095BB0u) + 4) | 0x80;
  iVar4 = *(int *)P((*(int *)0x80088044u) + 0x58);
  iVar5 = 0;
  (*(s32 *)0x800BE288u) = (int)*(short *)P(iVar4 + 0x56);
  if (0 < *(short *)P(iVar4 + 100)) {
    puVar3 = ((int *)0x800BE288u);
    do {
      iVar1 = iVar5 * 4;
      *(u32 *)P(puVar3 + 2) = *(u32 *)P(*(int *)P(iVar1 + *(int *)P(iVar4 + 0x68)) + 0x6c)
      ;
      puVar3[4] = *(u16 *)P(*(int *)P(iVar1 + *(int *)P(iVar4 + 0x68)) + 0x18);
      puVar3[5] = *(u16 *)P(*(int *)P(iVar1 + *(int *)P(iVar4 + 0x68)) + 0x1c);
      iVar5 = iVar5 + 1;
      puVar3[6] = *(u16 *)P(*(int *)P(iVar1 + *(int *)P(iVar4 + 0x68)) + 0x20);
      puVar3 = puVar3 + 6;
    } while (iVar5 < *(short *)P(iVar4 + 100));
  }
  iVar4 = func_80029954((u16)(u8)(((u8 *)0x8008C530u))[(u32)(param_1 == 1) + ((param_2 << 0x10) >> 0xf)],0xf3e58,
                       0xf3e58,0xf3e58,0);
  iVar5 = *(int *)P(iVar4 + 0x58);
  iVar1 = 0;
  (*(s32 *)0x800BE348u) = (int)*(short *)P(iVar5 + 0x56);
  if (0 < *(short *)P(iVar5 + 100)) {
    puVar3 = ((int *)0x800BE348u);
    do {
      iVar2 = iVar1 * 4;
      *(u32 *)P(puVar3 + 2) = *(u32 *)P(*(int *)P(iVar2 + *(int *)P(iVar5 + 0x68)) + 0x6c)
      ;
      puVar3[4] = *(u16 *)P(*(int *)P(iVar2 + *(int *)P(iVar5 + 0x68)) + 0x18);
      puVar3[5] = *(u16 *)P(*(int *)P(iVar2 + *(int *)P(iVar5 + 0x68)) + 0x1c);
      iVar1 = iVar1 + 1;
      puVar3[6] = *(u16 *)P(*(int *)P(iVar2 + *(int *)P(iVar5 + 0x68)) + 0x20);
      puVar3 = puVar3 + 6;
    } while (iVar1 < *(short *)P(iVar5 + 100));
  }
  func_80028ADC(iVar4);
  return;
}

/* PS1 0x8003CCF0 */
void func_8003CCF0(int param_1,int param_2,int *param_3)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  iVar6 = *param_3;
  if (iVar6 < 1) {
    iVar6 = 1;
  }
  iVar1 = rsin(param_3[1]);
  iVar2 = rcos(param_3[1]);
  if (iVar6 == 0) {
    trap(0x1c00);
  }
  if ((iVar6 == -1) && (param_1 == -0x80000000)) {
    trap(0x1800);
  }
  if (iVar6 == 0) {
    trap(0x1c00);
  }
  if ((iVar6 == -1) && (param_2 == -0x80000000)) {
    trap(0x1800);
  }
  iVar3 = (param_1 / iVar6) * iVar2 + (param_2 / iVar6) * iVar1;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  iVar4 = (param_1 / iVar6) * iVar1 - (param_2 / iVar6) * iVar2;
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xfff;
  }
  func_80031B60((short)(iVar3 >> 0xc) + (short)param_3[2],(short)(iVar4 >> 0xc) + (short)param_3[3],0
               ,0xc81414);
  piVar5 = ((u32 *)0x800BD808u);
  for (iVar3 = 0; iVar3 < 0x1e; iVar3 = iVar3 + 1) {
    if (((piVar5[3] != 0) && (piVar5[2] == 8)) && (*piVar5 == (*(int *)0x80088044u))) {
      iVar4 = *(int *)P(piVar5[4] + 0x18);
      iVar7 = iVar4 / iVar6;
      if (iVar6 == 0) {
        trap(0x1c00);
      }
      if ((iVar6 == -1) && (iVar4 == -0x80000000)) {
        trap(0x1800);
      }
      iVar4 = *(int *)P(piVar5[4] + 0x20);
      iVar8 = iVar4 / iVar6;
      if (iVar6 == 0) {
        trap(0x1c00);
      }
      if ((iVar6 == -1) && (iVar4 == -0x80000000)) {
        trap(0x1800);
      }
      iVar4 = iVar7 * iVar2 + iVar8 * iVar1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0xfff;
      }
      iVar7 = iVar7 * iVar1 - iVar8 * iVar2;
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0xfff;
      }
      func_80031B60((short)(iVar4 >> 0xc) + (short)param_3[2],
                   (short)(iVar7 >> 0xc) + (short)param_3[3],0,0x1414c8);
    }
    piVar5 = piVar5 + 0x16;
  }
  return;
}

/* PS1 0x8003CF90 */
/*CHECK 1 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003CF90(int param_1,int *param_2)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  if (*(char *)P((int)param_2 + 10) == '\x04') {
    return;
  }
  *(int *)P(*(int *)P(param_1 + 0x10) + 0x18) =
       *(int *)P(*(int *)P(param_1 + 0x10) + 0x18) + (int)(short)param_2[1];
  *(int *)P(*(int *)P(param_1 + 0x10) + 0x1c) =
       *(int *)P(*(int *)P(param_1 + 0x10) + 0x1c) + (int)*(short *)P((int)param_2 + 6);
  *(int *)P(*(int *)P(param_1 + 0x10) + 0x20) =
       *(int *)P(*(int *)P(param_1 + 0x10) + 0x20) + (int)(short)param_2[2];
  iVar5 = *(int *)P(param_1 + 0x10);
  iVar5 = func_800392A8(param_2,*(int *)P(iVar5 + 0x18),*(int *)P(iVar5 + 0x1c),*(int *)P(iVar5 + 0x20),
                       0);
  iVar6 = *(int *)P(param_1 + 0x10);
  if (iVar5 < *(int *)P(iVar6 + 0x1c)) {
    *(int *)P(iVar6 + 0x18) = *(int *)P(iVar6 + 0x18) - (int)(short)param_2[1];
    *(int *)P(*(int *)P(param_1 + 0x10) + 0x1c) =
         *(int *)P(*(int *)P(param_1 + 0x10) + 0x1c) - (int)*(short *)P((int)param_2 + 6);
    *(int *)P(*(int *)P(param_1 + 0x10) + 0x20) =
         *(int *)P(*(int *)P(param_1 + 0x10) + 0x20) - (int)(short)param_2[2];
    func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),&FRAME(int, 0),(int *)P(*(int *)P(param_1 + 0x10) + 0x18),500,0);
    if (*param_2 == 0) {
      iVar5 = *(int *)P(param_1 + 0x10);
      iVar5 = func_800392A8(param_2,*(int *)P(iVar5 + 0x18),*(int *)P(iVar5 + 0x1c),
                           *(int *)P(iVar5 + 0x20),0);
      if (iVar5 == -0x80000000) {
        if (*(char *)P((int)param_2 + 10) == '\x05') {
          iVar5 = rand();
          *(short *)P(param_2 + 1) = (short)iVar5 + (short)(iVar5 / 0x640) * -0x640 + -800;
          iVar5 = rand();
          *(short *)P((int)param_2 + 6) = (short)iVar5 + (short)(iVar5 / 0x640) * -0x640 + -800;
          iVar5 = rand();
          *(short *)P(param_2 + 2) = (short)iVar5 + (short)(iVar5 / 0x640) * -0x640 + -800;
        }
        else {
          *(u16 *)P(param_2 + 1) = 0;
          *(u16 *)P((int)param_2 + 6) = 0xfa;
          *(u16 *)P(param_2 + 2) = 0;
        }
        *(u8 *)P((int)param_2 + 10) = 5;
        return;
      }
    }
    if ((FRAME(u8, 12) != 0) && (500 < FRAME(int, 4))) {
      iVar5 = abs((int)(short)param_2[1]);
      sVar4 = *(short *)P(((u8 *)0x800848D8u) + (u32)FRAME(u8, 12) * 4);
      if (iVar5 < 0) {
        iVar5 = iVar5 + 3;
      }
      iVar6 = (u32)*(u16 *)P((int)param_2 + 6) << 0x10;
      *(short *)P((int)param_2 + 6) = (short)((iVar6 >> 0x10) - (iVar6 >> 0x1f) >> 1);
      *(short *)P(param_2 + 1) = sVar4 * (short)(iVar5 >> 2);
      iVar5 = abs((int)(short)param_2[2]);
      sVar4 = *(short *)P(((u8 *)0x800848DAu) + (u32)FRAME(u8, 12) * 4);
      if (iVar5 < 0) {
        iVar5 = iVar5 + 3;
      }
      *(u8 *)P((int)param_2 + 10) = 3;
      *(short *)P(param_2 + 2) = sVar4 * (short)(iVar5 >> 2);
      return;
    }
    if ((FRAME(u16, 8) & 4) == 0) {
      *(short *)P(param_2 + 1) =
           (short)(((int)((u32)*(u16 *)P(param_2 + 1) << 0x10) >> 0x10) -
                   ((int)((u32)*(u16 *)P(param_2 + 1) << 0x10) >> 0x1f) >> 1);
      *(short *)P(param_2 + 2) =
           (short)(((int)((u32)*(u16 *)P(param_2 + 2) << 0x10) >> 0x10) -
                   ((int)((u32)*(u16 *)P(param_2 + 2) << 0x10) >> 0x1f) >> 1);
      if ((FRAME(int, 0) == -0x80000000) || (0x5dc < FRAME(int, 4))) {
        iVar5 = abs((int)*(short *)P((int)param_2 + 6));
        iVar6 = rand();
        *(u8 *)P((int)param_2 + 10) = 3;
        *(short *)P((int)param_2 + 6) =
             (short)(iVar5 / 2) + 0x19 + (short)iVar6 + (short)(iVar6 / 0x19) * -0x19;
        return;
      }
      *(int *)P(*(int *)P(param_1 + 0x10) + 0x1c) = FRAME(int, 0);
      if (*(short *)P((int)param_2 + 6) < 0x2e) {
        *(u8 *)P((int)param_2 + 10) = 4;
        return;
      }
      iVar5 = rand();
      *(short *)P(param_2 + 1) =
           (short)param_2[1] +
           *(short *)P(((u8 *)0x800848D8u) + (u32)FRAME(u8, 12) * 4) *
           ((short)iVar5 + (short)(iVar5 / 0x19) * -0x19 + 0x19);
      iVar5 = rand();
      sVar4 = *(short *)P(((u8 *)0x800848DAu) + (u32)FRAME(u8, 12) * 4);
      *(u8 *)P((int)param_2 + 10) = 2;
      *(short *)P(param_2 + 2) =
           (short)param_2[2] + sVar4 * ((short)iVar5 + (short)(iVar5 / 0x19) * -0x19 + 0x19);
      iVar5 = abs((int)*(short *)P((int)param_2 + 6));
      sVar4 = (short)(-iVar5 / 2);
    }
    else {
      iVar5 = rand();
      *(short *)P(param_2 + 1) = (short)iVar5 + (short)(iVar5 / 0x14) * -0x14 + -10;
      iVar5 = rand();
      *(short *)P(param_2 + 2) = (short)iVar5 + (short)(iVar5 / 0x14) * -0x14 + -10;
      if (0x14 < *(short *)P((int)param_2 + 6)) {
        psx_usw((u8 *)P(&FRAME(u32, 24)), (*(u32 *)0x80095780u));
        FRAME(u32, 24) = (u32)(*(u32 *)0x80095780u);
        uVar2 = (int)&FRAME(u32, 28) + 3U & 3;
        puVar3 = (u32 *)P(((int)&FRAME(u32, 28) + 3U) - uVar2);
        *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x80095784u) >> ((((3 - uVar2) * 8)) & 31);
        FRAME(u32, 28) = (*(u32 *)0x80095784u);
        func_800388E8((int *)P(*(int *)P(param_1 + 0x10) + 0x18),0x2000,0x2000,4);
        *(u8 *)P((int)param_2 + 10) = 1;
      }
      iVar5 = -(int)*(short *)P((int)param_2 + 6);
      if (iVar5 < 0) {
        iVar5 = iVar5 + 7;
      }
      sVar4 = (short)(iVar5 >> 3);
    }
  }
  else {
    *(u8 *)P((int)param_2 + 10) = 0;
    sVar4 = *(short *)P((int)param_2 + 6) + 0xf;
  }
  *(short *)P((int)param_2 + 6) = sVar4;
  return;
}

/* PS1 0x8003D55C */
void func_8003D55C(int param_1,int *param_2)
{
  int iVar1;
  u32 uVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u32 uVar6;
  u32 uVar7;
  int iVar8;
  int iVar9;
  u32 uVar10;
  if ((char)param_2[10] == '\0') {
    uVar10 = (u32)*(u8 *)P(param_2 + 9);
    uVar2 = (u32)*(u8 *)P((int)param_2 + 0x25);
    if (uVar2 == 0) {
      trap(0x1c00);
    }
    if ((uVar2 == 0xffffffff) && (uVar10 == 0x80000)) {
      trap(0x1800);
    }
    iVar1 = 0x1000 - (uVar10 << 0xc) / uVar2;
    iVar3 = iVar1 * iVar1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    iVar3 = iVar3 >> 0xc;
    iVar9 = iVar1 * -2 + 0x1000 + iVar3;
    iVar8 = iVar1 * 2 + iVar3 * -2;
    iVar1 = iVar9 * *param_2 + iVar8 * param_2[6] + iVar3 * param_2[3];
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    iVar5 = iVar9 * param_2[1] + iVar8 * param_2[7] + iVar3 * param_2[4];
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0xfff;
    }
    iVar3 = iVar9 * param_2[2] + iVar8 * param_2[8] + iVar3 * param_2[5];
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    if (uVar10 == 0) {
      iVar8 = *(int *)P(param_1 + 0x10);
      uVar4 = *(u32 *)P(iVar8 + 0x18);
      uVar6 = *(u32 *)P(iVar8 + 0x1c);
      uVar7 = *(u32 *)P(iVar8 + 0x20);
      *param_2 = 0;
      *(u8 *)P((int)param_2 + 10) = 0;
      *(u8 *)P(param_2 + 10) = 1;
      *(short *)P(param_2 + 1) = (short)(iVar1 >> 0xc) - (short)uVar4;
      *(short *)P((int)param_2 + 6) = (short)(iVar5 >> 0xc) - (short)uVar6;
      *(short *)P(param_2 + 2) = (short)(iVar3 >> 0xc) - (short)uVar7;
    }
    else {
      *(u8 *)P(param_2 + 9) = *(u8 *)P(param_2 + 9) - 1;
    }
    *(int *)P(*(int *)P(param_1 + 0x10) + 0x18) = iVar1 >> 0xc;
    *(int *)P(*(int *)P(param_1 + 0x10) + 0x1c) = iVar5 >> 0xc;
    *(int *)P(*(int *)P(param_1 + 0x10) + 0x20) = iVar3 >> 0xc;
  }
  else if ((char)param_2[10] == '\x01') {
    func_8003CF90(param_1,param_2);
  }
  return;
}

/* PS1 0x8003D744 */
void func_8003D744(int *param_1,int *param_2,int *param_3,int param_4,int param_5,int param_6)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  *(u8 *)P(param_1 + 10) = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = *param_3;
  param_1[4] = param_3[1];
  param_1[5] = param_3[2];
  iVar1 = func_80038E5C(param_2,param_3);
  if (0 < param_6) {
    if (param_6 == 0) {
      trap(0x1c00);
    }
    if ((param_6 == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    *(char *)P(param_1 + 9) = (char)(iVar1 / param_6);
    if ((iVar1 / param_6 & 0xffU) != 0) goto LAB_8003d814;
  }
  *(u8 *)P(param_1 + 9) = 1;
LAB_8003d814:
  iVar7 = iVar1 * (param_4 / 2);
  *(char *)P((int)param_1 + 0x25) = (char)param_1[9];
  if (iVar7 < 0) {
    iVar7 = iVar7 + 0xfff;
  }
  iVar1 = iVar1 * (param_5 / 2);
  iVar7 = iVar7 >> 0xc;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar2 = *param_1;
  iVar5 = param_1[3];
  iVar8 = iVar7 << 1;
  if (iVar8 < 1) {
    iVar8 = -iVar7;
  }
  else {
    iVar3 = rand();
    if (iVar8 == 0) {
      trap(0x1c00);
    }
    if ((iVar8 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    iVar8 = iVar3 % iVar8 - iVar7;
  }
  iVar4 = param_1[1];
  iVar6 = param_1[4];
  iVar3 = (iVar1 >> 0xc) - (iVar1 >> 0x1f) >> 1;
  iVar1 = (iVar1 >> 0xc) - iVar3;
  param_1[6] = (iVar2 + iVar5) / 2 + iVar8;
  if (0 < iVar1) {
    iVar2 = rand();
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    iVar3 = iVar2 % iVar1 + iVar3;
  }
  iVar1 = param_1[2];
  iVar2 = param_1[5];
  iVar5 = iVar7 << 1;
  param_1[7] = (iVar4 + iVar6) / 2 - iVar3;
  if (iVar5 < 1) {
    iVar7 = -iVar7;
  }
  else {
    iVar8 = rand();
    if (iVar5 == 0) {
      trap(0x1c00);
    }
    if ((iVar5 == -1) && (iVar8 == -0x80000000)) {
      trap(0x1800);
    }
    iVar7 = iVar8 % iVar5 - iVar7;
  }
  param_1[8] = (iVar1 + iVar2) / 2 + iVar7;
  *(char *)P(param_1 + 9) = (char)param_1[9] + -1;
  return;
}

/* PS1 0x8003D9DC */
void func_8003D9DC(int *param_1)
{
  u8 bVar1;
  int bVar2;
  char cVar3;
  u32 *puVar4;
  u32 pcVar5;   /* code address */
  int iVar6;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  int iVar7;
  int iVar8;
  GsCOORDINATE2 *pGVar9;
  GsCOORDINATE2 *pGVar10;
  u32 *puVar11;
  u32 uVar12;
  u32 uVar13;
  u32 uVar14;
  u32 uVar15;
  pGVar10 = (GsCOORDINATE2 *)P(param_1[1]);
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  puVar4 = (u32 *)P(param_1[4]);
  puVar11 = puVar4 + 0x14;
  pGVar9 = pGVar10;
  do {
    uVar12 = *puVar4;
    uVar13 = puVar4[1];
    uVar14 = puVar4[2];
    uVar15 = puVar4[3];
    pGVar9->flg = uVar12;
    *(u32 *)P((pGVar9->coord).m[0]) = uVar13;
    *(u32 *)P((pGVar9->coord).m[0] + 2) = uVar14;
    *(u32 *)P((pGVar9->coord).m[1] + 1) = uVar15;
    puVar4 = puVar4 + 4;
    pGVar9 = (GsCOORDINATE2 *)P((pGVar9->coord).m + 2);
  } while (puVar4 != puVar11);
  func_80017218(pGVar10);
  bVar1 = *(u8 *)P(param_1 + 0x15);
  if (bVar1 == 1) {
    if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
      iVar6 = -1;
    }
    else {
      iVar6 = func_80019FE8(param_1[4],0xffff);
      iVar6 = (int)(short)iVar6;
    }
    if (iVar6 == -1) {
      return;
    }
    iVar6 = (((u32 *)0x800B9D84u))[iVar6 * 0x1e];
    bVar2 = func_80028E10(iVar6);
    if (CONCAT31(extraout_var,bVar2) == 0) {
      return;
    }
    if (*((short *)P(*(u32 *)P(iVar6 + 0x5c))) == 0x810) {
      return;
    }
    if ((*(short *)P(iVar6 + 2) != 6) && (*(short *)P(iVar6 + 2) != 2)) {
      return;
    }
    if (((*(short *)0x80095668u) == 0) && (0 < *(short *)P(iVar6 + 8))) {
      func_80026BB0(iVar6,3);
      func_8001AC34(((short *)P(*(u32 *)P(iVar6 + 0x5c))),0x810);
      *(u16 *)P(iVar6 + 2) = 8;
      iVar7 = *(int *)P(*(int *)P(iVar6 + 0x5c) + 0x10);
      func_80028E60(iVar6,(u16)*(u8 *)P(iVar7 + 2),(u16)*(u8 *)P(iVar7 + 3));
    }
    *param_1 = iVar6;
    *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
    *(u8 *)P(param_1 + 0xb) = 0;
    return;
  }
  if (bVar1 < 2) {
    if (bVar1 != 0) {
      return;
    }
    func_8003CF90((int)param_1,param_1 + 8);
    bVar1 = *(u8 *)P((int)param_1 + 0x2a);
    if (bVar1 != 2) {
      if (bVar1 < 3) {
        if (bVar1 != 1) {
          return;
        }
        pcVar5 = (u32)(param_1[3]);
        if (pcVar5 == (u32)(0x0)) {
          return;
        }
        *(u8 *)P(param_1 + 0x15) = 0xff;
        goto LAB_8003ddd8;
      }
      if (bVar1 != 4) {
        return;
      }
    }
    func_80019BAC(param_1[4]);
    iVar6 = func_80019A74(param_1[4]);
    iVar6 = (int)(short)iVar6;
    (((u16 *)0x800B9D74u))[iVar6 * 0x3c] = 0;
    (((u16 *)0x800B9D78u))[iVar6 * 0x3c] = 0;
    (((u16 *)0x800B9D76u))[iVar6 * 0x3c] = 0;
    (((u16 *)0x800B9D80u))[iVar6 * 0x3c] = 0xb4;
    (((u16 *)0x800B9D7Eu))[iVar6 * 0x3c] = 0xb4;
    (((u16 *)0x800B9D7Cu))[iVar6 * 0x3c] = 0xb4;
    (((u32 *)0x800B9D84u))[iVar6 * 0x1e] = 1;
    *(u16 *)P(((u8 *)0x800B9D82u) + iVar6 * 0x78) = 8;
    *(u16 *)P(param_1 + 7) = 0xb4;
    *(u16 *)P((int)param_1 + 0x1e) = 0;
    param_1[5] = 8;
    param_1[6] = 0;
    *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
  }
  else {
    if (bVar1 != 2) {
      return;
    }
    if (*((short *)P(*(u32 *)P(*param_1 + 0x5c))) != 0x810) {
      iVar6 = rand();
      iVar7 = rand();
      iVar8 = rand();
      uVar12 = (u32)((u64)((s64)iVar8 * 0x51eb851f) >> 0x20);
      *(short *)P(param_1 + 9) = (short)iVar6 + (short)(iVar6 / 200) * -200 + -100;
      *(short *)P((int)param_1 + 0x26) = (short)iVar7 + (short)(iVar7 / 100) * -100 + -200;
      param_1[8] = 0;
      *(u8 *)P((int)param_1 + 0x2a) = 0;
      *(short *)P(param_1 + 10) = (short)iVar8 + (short)(iVar8 / 200) * -200 + -100;
      *(u8 *)P(param_1 + 0x15) = 0;
    }
    cVar3 = (char)param_1[0xb] + '\x01';
    *(char *)P(param_1 + 0xb) = cVar3;
    if (cVar3 != '\n') {
      return;
    }
    func_8004ED58(((int *)P(*(u32 *)P(*param_1 + 0x38))),0xd);
    cVar3 = *(char *)P(*param_1 + param_1[2] + 0xb4);
    if (cVar3 != -1) {
      *(char *)P(*param_1 + param_1[2] + 0xb4) = cVar3 + '\x01';
    }
    pcVar5 = (u32)(param_1[3]);
    if (pcVar5 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
LAB_8003ddd8:
    PSX_CALL(int, (), pcVar5)(param_1);
    func_80019BAC(param_1[4]);
    if (*(u8 *)P(param_1 + 0x15) != 0) {
      AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15),
                   uVar12);
    }
    *param_1 = 0;
    param_1[3] = 0;
  }
  return;
}

/* PS1 0x8003DE34 */
u32 func_8003DE34(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  u32 uVar3;
  int iVar4;
  int iVar5;
  u32 uVar6;
  u32 uVar7;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar8;
  iVar5 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar4 = (*(int *)0x8009577Cu) * 0x58;
    puVar8 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_8003df00;
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar4] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar8);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar4] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar4],in_a3);
  }
  *puVar8 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_8003df00:
  if (puVar8 == (u32 *)P(0x0)) {
    uVar3 = 0;
  }
  else {
    iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),param_1[2],param_1[3],param_1[4],0);
    uVar3 = 0;
    if ((int)param_1[3] <= iVar5) {
      uVar3 = *param_1;
      *puVar8 = param_1[1];
      iVar5 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
      (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_8003D9DC;
      (((u8 *)0x800BD85Cu))[iVar4] = 0;
      (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar3;
      *(u32 *)P(iVar5 + 0x18) = param_1[2];
      *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
      *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
      *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
      Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
      iVar5 = (((u32 *)0x800BD810u))[iVar1 * 0x16];
      (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
      *(u32 *)P(iVar4 + -0x7ff427f4) = (((u32 *)0x8008C700u))[iVar5];
      uVar6 = param_1[7];
      uVar7 = param_1[8];
      uVar3 = 1;
      *(short *)P(iVar4 + -0x7ff427d4) = (short)param_1[6];
      *(short *)P(iVar4 + -0x7ff427d2) = (short)uVar6;
      *(short *)P(iVar4 + -0x7ff427d0) = (short)uVar7;
      *(u32 *)P(iVar4 + -0x7ff427d8) = 0;
      *(u8 *)P(iVar4 + -0x7ff427ce) = 0;
    }
  }
  return uVar3;
}

