/* MENU.EXE 0x80020000-0x80022000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x8002024C */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_8002024C(int param_1)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  u32 *puVar5;
  if (*(short *)P(*(int *)P(param_1 + 0x10) + 4) == 0) {
    uVar2 = menu_8001FD1C(param_1);
    iVar4 = (int)(short)uVar2;
  }
  else {
    sVar1 = *(short *)P(param_1 + 2);
    *(short *)P(param_1 + 2) = sVar1 + 1;
    if ((*(u16 *)P(param_1 + 8) & 1) != 0) {
      puVar5 = (u32 *)P(*((u32 *)P(*(u32 *)P(*(int *)P(param_1 + 0xc) + 0x68))));
      menu_800206AC(&FRAME(short, 0),((int *)P(*(u32 *)P(param_1 + 0x18))),sVar1);
      puVar5[6] = (int)FRAME(short, 0);
      puVar5[8] = (int)FRAME(short, 4);
      puVar5[7] = (int)*(short *)P(*(int *)P(param_1 + 0xc) + 0x56) * (int)FRAME(short, 2) >> 0xc;
      menu_800206AC((u16 *)P(puVar5 + 0x14),(int *)P(*(int *)P(param_1 + 0x18) + 0x18),sVar1);
      menu_80013F94(puVar5);
    }
    iVar4 = 1;
    if (1 < *(short *)P(param_1 + 6)) {
      do {
        uVar3 = (u32)(short)iVar4;
        if (((int)*(short *)P(param_1 + 8) >> (uVar3 & 0x1f) & 1U) != 0) {
          puVar5 = ((u32 *)P(*(u32 *)P(uVar3 * 4 + *(int *)P(*(int *)P(param_1 + 0xc) + 0x68))));
          menu_800206AC((u16 *)P(puVar5 + 0x14),
                       (int *)P(*(int *)P(param_1 + 0x18) + uVar3 * 0x18 + 0x18),sVar1);
          menu_80013F94(puVar5);
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 * 0x10000 >> 0x10 < (int)*(short *)P(param_1 + 6));
    }
    iVar4 = 0;
    if ((int)*(short *)P(*(int *)P(param_1 + 0x10) + 4) < (int)*(short *)P(param_1 + 2)) {
      *(u16 *)P(param_1 + 2) = 0;
    }
    else {
      iVar4 = (int)*(short *)P(param_1 + 2);
    }
  }
  return iVar4;
}

/* PS1 0x80020414 */
void menu_80020414(int param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  piVar5 = ((int *)P(*(u32 *)P(param_1 + 0x18)));
  sVar1 = *(short *)P(*(int *)P(param_1 + 0x10) + 4);
  iVar4 = *(int *)P(*(int *)P(param_1 + 0x10) + 8);
  *piVar5 = iVar4;
  *(short *)P((int)piVar5 + 0xe) = sVar1;
  if (sVar1 != 0) {
    piVar5[1] = iVar4 + 8;
    menu_800204FC(piVar5);
  }
  iVar4 = 0;
  if (0 < *(short *)P(param_1 + 6)) {
    iVar2 = 0;
    do {
      iVar3 = *(int *)P((iVar2 >> 0x10) * 4 + *(int *)P(param_1 + 0x10) + 0xc);
      piVar5 = (int *)P(*(int *)P(param_1 + 0x18) + (iVar2 >> 0x10) * 0x18 + 0x18);
      *(short *)P((int)piVar5 + 0xe) = sVar1;
      *piVar5 = iVar3;
      if (sVar1 != 0) {
        piVar5[1] = iVar3 + 8;
        menu_800204FC(piVar5);
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar4 * 0x10000;
    } while (iVar4 * 0x10000 >> 0x10 < (int)*(short *)P(param_1 + 6));
  }
  return;
}

/* PS1 0x800204FC */
void menu_800204FC(int *param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  short *psVar5;
  short *psVar6;
  short *psVar7;
  psVar4 = (short *)P(*param_1);
  psVar5 = psVar4;
  if (psVar4[3] != 0) {
    psVar5 = psVar4 + -4;
  }
  psVar6 = (short *)P(param_1[1]);
  psVar7 = psVar6;
  if (psVar6[3] < *(short *)P((int)param_1 + 0xe)) {
    psVar7 = psVar6 + 4;
  }
  iVar3 = (int)(((u32)(u16)psVar6[3] - (u32)(u16)psVar4[3]) * 0x1000000) >> 0x10;
  iVar2 = (int)psVar6[3] - (int)psVar5[3];
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  iVar1 = (int)psVar7[3] - (int)psVar4[3];
  if (iVar1 == 0) {
    trap(0x1c00);
  }
  if ((iVar1 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  iVar2 = (int)(short)(iVar3 / iVar2);
  *(short *)P(param_1 + 2) = (short)((u32)(iVar2 * ((int)*psVar6 - (int)*psVar5)) >> 8);
  *(short *)P((int)param_1 + 10) =
       (short)((u32)(iVar2 * ((int)*(short *)P(param_1[1] + 2) - (int)psVar5[1])) >> 8);
  *(short *)P(param_1 + 3) =
       (short)((u32)(iVar2 * ((int)*(short *)P(param_1[1] + 4) - (int)psVar5[2])) >> 8);
  iVar2 = (int)(short)(iVar3 / iVar1);
  *(short *)P(param_1 + 4) = (short)((u32)(iVar2 * ((int)*psVar7 - (int)*(short *)P(*param_1))) >> 8);
  *(short *)P((int)param_1 + 0x12) =
       (short)((u32)(iVar2 * ((int)psVar7[1] - (int)*(short *)P(*param_1 + 2))) >> 8);
  *(short *)P(param_1 + 5) =
       (short)((u32)(iVar2 * ((int)psVar7[2] - (int)*(short *)P(*param_1 + 4))) >> 8);
  return;
}

/* PS1 0x800206AC */
void menu_800206AC(u16 *param_1,int *param_2,short param_3)
{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  iVar2 = param_2[1];
  if (*(short *)P(param_2[1] + 6) < param_3) {
    do {
      iVar3 = iVar2;
      param_2[1] = iVar3 + 8;
      iVar2 = iVar3 + 8;
    } while (*(short *)P(iVar3 + 0xe) < param_3);
    *param_2 = iVar3;
  }
  else {
    iVar2 = *param_2;
    if (*(short *)P(*param_2 + 6) <= param_3) goto LAB_8002075c;
    do {
      iVar3 = iVar2;
      *param_2 = iVar3 + -8;
      iVar2 = iVar3 + -8;
    } while (param_3 < *(short *)P(iVar3 + -2));
    param_2[1] = iVar3;
  }
  menu_800204FC(param_2);
LAB_8002075c:
  iVar3 = ((int)param_3 - (int)*(short *)P(*param_2 + 6)) * 0x20;
  iVar2 = (int)*(short *)P(param_2[1] + 6) - (int)*(short *)P(*param_2 + 6);
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  sVar1 = (short)(iVar3 / iVar2);
  if ((int)sVar1 != (int)(*(short *)0x80059778u)) {
    iVar2 = sVar1 * 8;
    (*(short *)0x80059954u) = *(short *)P(((u8 *)0x80050E7Cu) + iVar2);
    (*(short *)0x80059956u) = *(short *)P(((u8 *)0x80050E7Eu) + iVar2);
    (*(short *)0x80059958u) = *(short *)P(((u8 *)0x80050E80u) + iVar2);
    (*(short *)0x8005995Au) = *(short *)P(((u8 *)0x80050E82u) + iVar2);
    (*(short *)0x80059778u) = sVar1;
  }
  iVar5 = (int)(*(short *)0x80059954u);
  iVar4 = (int)(*(short *)0x80059956u);
  iVar3 = (int)(*(short *)0x80059958u);
  iVar2 = (int)(*(short *)0x8005995Au);
  *param_1 = (short)(*(short *)P(*param_2) * iVar5 + *(short *)P(param_2[1]) * iVar4 +
                     (short)param_2[2] * iVar3 + (short)param_2[4] * iVar2 >> 0xc);
  param_1[1] = (short)(*(short *)P(*param_2 + 2) * iVar5 + *(short *)P(param_2[1] + 2) * iVar4 +
                       *(short *)P((int)param_2 + 10) * iVar3 +
                       *(short *)P((int)param_2 + 0x12) * iVar2 >> 0xc);
  param_1[2] = (short)(*(short *)P(*param_2 + 4) * iVar5 + *(short *)P(param_2[1] + 4) * iVar4 +
                       (short)param_2[3] * iVar3 + (short)param_2[5] * iVar2 >> 0xc);
  return;
}

/* PS1 0x80020934 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80020934(void)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  bVar1 = MemCardAccept(0);
  FRAME(u32, 4) = CONCAT31(extraout_var,bVar1);
  MemCardSync(0,&FRAME(int, 0),&FRAME(u32, 4));
  return (int)(short)FRAME(u32, 4);
}

/* PS1 0x8002096C */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_8002096C(char *param_1)
{
  u8 __frame[224] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  bVar1 = MemCardAccept(0);
  FRAME(u32, 204) = CONCAT31(extraout_var,bVar1);
  MemCardSync(0,&FRAME(int, 200),&FRAME(u32, 204));
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x80059784u),((u8 *)P(P(*(u32 *)0x80059780u))),param_1);
  FRAME(int, 212) = MemCardOpen(0,FRAME_ARR(char, 200, 0),1);
  MemCardSync(0,&FRAME(int, 208),&FRAME(int, 212));
  if (FRAME(int, 212) == 0) {
    MemCardClose();
  }
  return (int)(short)FRAME(int, 212);
}

/* PS1 0x80020A04 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80020A04(char *param_1)
{
  u8 __frame[216] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x80059784u),((u8 *)P(P(*(u32 *)0x80059780u))),param_1);
  FRAME(s32, 204) = MemCardDeleteFile(0,FRAME_ARR(char, 200, 0));
  MemCardSync(0,&FRAME(int, 200),&FRAME(s32, 204));
  return (int)(short)FRAME(s32, 204);
}

/* PS1 0x80020A58 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80020A58(void)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  FRAME(u32, 4) = MemCardFormat(0);
  MemCardSync(0,&FRAME(int, 0),&FRAME(u32, 4));
  return (int)(short)FRAME(u32, 4);
}

/* PS1 0x80020A90 */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80020A90(u32 param_1,char *param_2)
{
  u8 __frame[8424] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  u32 *puVar2;
  int bVar3;
  u32 *puVar4;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 uVar5;
  u32 uVar6;
  u32 uVar7;
  u32 *puVar8;
  u32 *puVar9;
  u32 *puVar10;
  puVar4 = menu_80013390(0x2000);
  bVar3 = MemCardAccept(0);
  FRAME(int, 8396) = CONCAT31(extraout_var,bVar3);
  MemCardSync(0,&FRAME(int, 8392),&FRAME(int, 8396));
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x80059784u),((u8 *)P(P(*(u32 *)0x80059780u))),param_2);
  FRAME(int, 8396) = MemCardReadFile(0,FRAME_ARR(char, 200, 0),FRAME_ARR(u8, 512, 200),0,0x2000);
  MemCardSync(0,&FRAME(int, 8392),&FRAME(int, 8396));
  if (FRAME(int, 8396) == 0) {
    puVar9 = FRAME_ARR(u32, 1920, 712);
    puVar2 = ((u32 *)0x80010000u);
    do {
      puVar10 = puVar2;
      puVar8 = puVar9;
      uVar5 = puVar8[1];
      uVar6 = puVar8[2];
      uVar7 = puVar8[3];
      *puVar10 = *puVar8;
      puVar10[1] = uVar5;
      puVar10[2] = uVar6;
      puVar10[3] = uVar7;
      puVar9 = puVar8 + 4;
      puVar2 = puVar10 + 4;
    } while (puVar9 != FRAME_ARR(u32, 1920, 712) + 0x118);
    uVar5 = *puVar9;
    uVar6 = puVar8[5];
    uVar7 = puVar8[6];
    uVar1 = (int)puVar10 + 0x13U & 3;
    puVar9 = (u32 *)P(((int)puVar10 + 0x13U) - uVar1);
    *puVar9 = *puVar9 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar5 >> ((((3 - uVar1) * 8)) & 31);
    puVar10[4] = uVar5;
    uVar5 = (int)puVar10 + 0x17U & 3;
    puVar9 = (u32 *)P(((int)puVar10 + 0x17U) - uVar5);
    *puVar9 = *puVar9 & -1 << ((((uVar5 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar5) * 8)) & 31);
    puVar10[5] = uVar6;
    uVar5 = (int)puVar10 + 0x1bU & 3;
    puVar9 = (u32 *)P(((int)puVar10 + 0x1bU) - uVar5);
    *puVar9 = *puVar9 & -1 << ((((uVar5 + 1) * 8)) & 31) | uVar7 >> ((((3 - uVar5) * 8)) & 31);
    puVar10[6] = uVar7;
  }
  else {
    menu_800137BC((int)puVar4);
    puVar4 = (u32 *)P(0x0);
  }
  menu_800137BC((int)puVar4);
  return (int)(short)FRAME(int, 8396);
}

/* PS1 0x80020C2C */
/*CHECK 20 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 21 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80020C2C(u32 param_1,char *param_2,u8 *param_3,int param_4,short param_5)
{
  u8 __frame[8440] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  u32 in_v1 = 0;  /*CHECK register input*/
  u32 uVar7;
  u32 uVar8;
  u32 uVar9;
  u32 uVar10;
  u32 uVar11;
  u32 *puVar12;
  u32 *puVar13;
  FRAME(u8, 200) = 0x53;
  FRAME(u8, 201) = 0x43;
  FRAME(u8, 202) = 0x13;
  FRAME(u8, 203) = 1;
  sprintf(FRAME_ARR(char, 64, 204),((u8 *)0x80011AE4u),'\0');
  uVar9 = 0;
  uVar10 = 0x1c;
  memset(FRAME_ARR(u8, 28, 268),'\0',0x1c);
  uVar3 = menu_80016850(0x16);
  uVar4 = menu_80016850(0x17);
  uVar7 = 0x18;
  uVar5 = menu_80016850(0x18);
  uVar6 = uVar3 + 0x17 & 3;
  uVar11 = uVar3 + 0x14 & 3;
  FRAME(u32, 296) = (u32)
                 ((*(int *)P((uVar3 + 0x17) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
                  in_v1 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar11) * 8)) & 31) |
                 *(u32 *)P((uVar3 + 0x14) - uVar11) >> uVar11 * 8);
  uVar6 = uVar3 + 0x1b & 3;
  uVar11 = uVar3 + 0x18 & 3;
  uVar8 = (*(int *)P((uVar3 + 0x1b) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
          uVar7 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar11) * 8)) & 31) |
          *(u32 *)P((uVar3 + 0x18) - uVar11) >> uVar11 * 8;
  uVar6 = uVar3 + 0x1f & 3;
  uVar11 = uVar3 + 0x1c & 3;
  uVar9 = (*(int *)P((uVar3 + 0x1f) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
          uVar9 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar11) * 8)) & 31) |
          *(u32 *)P((uVar3 + 0x1c) - uVar11) >> uVar11 * 8;
  uVar6 = uVar3 + 0x23 & 3;
  uVar11 = uVar3 + 0x20 & 3;
  uVar10 = (*(int *)P((uVar3 + 0x23) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
           uVar10 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar11) * 8)) & 31) |
           *(u32 *)P((uVar3 + 0x20) - uVar11) >> uVar11 * 8;
  psx_usw((u8 *)P(&FRAME(u32, 296)), FRAME(u32, 296));
  psx_usw((u8 *)P(&FRAME(u32, 300)), uVar8);
  FRAME(u32, 300) = (u32)uVar8;
  psx_usw((u8 *)P(&FRAME(u32, 304)), uVar9);
  FRAME(u32, 304) = (u32)uVar9;
  psx_usw((u8 *)P(&FRAME(u32, 308)), uVar10);
  FRAME(u32, 308) = (u32)uVar10;
  uVar6 = uVar3 + 0x27 & 3;
  uVar11 = uVar3 + 0x24 & 3;
  uVar7 = (*(int *)P((uVar3 + 0x27) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
          (u32)FRAME(u32, 296) & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar11) * 8)) & 31) |
          *(u32 *)P((uVar3 + 0x24) - uVar11) >> uVar11 * 8;
  uVar6 = uVar3 + 0x2b & 3;
  uVar11 = uVar3 + 0x28 & 3;
  uVar8 = (*(int *)P((uVar3 + 0x2b) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
          uVar8 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar11) * 8)) & 31) |
          *(u32 *)P((uVar3 + 0x28) - uVar11) >> uVar11 * 8;
  uVar6 = uVar3 + 0x2f & 3;
  uVar11 = uVar3 + 0x2c & 3;
  uVar9 = (*(int *)P((uVar3 + 0x2f) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
          uVar9 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar11) * 8)) & 31) |
          *(u32 *)P((uVar3 + 0x2c) - uVar11) >> uVar11 * 8;
  uVar6 = uVar3 + 0x33 & 3;
  uVar11 = uVar3 + 0x30 & 3;
  uVar11 = (*(int *)P((uVar3 + 0x33) - uVar6) << ((((3 - uVar6) * 8)) & 31) |
           uVar10 & 0xffffffffU >> ((((uVar6 + 1) * 8)) & 31)) & -1 << ((((4 - uVar11) * 8)) & 31) |
           *(u32 *)P((uVar3 + 0x30) - uVar11) >> uVar11 * 8;
  psx_usw((u8 *)P(&FRAME(u32, 312)), uVar7);
  FRAME(u32, 312) = (u32)uVar7;
  psx_usw((u8 *)P(&FRAME(u32, 316)), uVar8);
  FRAME(u32, 316) = (u32)uVar8;
  psx_usw((u8 *)P(&FRAME(u32, 320)), uVar9);
  FRAME(u32, 320) = (u32)uVar9;
  psx_usw((u8 *)P(&FRAME(u32, 324)), uVar11);
  FRAME(u32, 324) = (u32)uVar11;
  puVar13 = FRAME_ARR(u32, 32, 328);
  puVar12 = (u32 *)P(uVar3 + 0x40);
  uVar6 = (u32)puVar12 & 3;
  if (uVar6 == 0) {
    do {
      uVar7 = puVar12[1];
      uVar8 = puVar12[2];
      uVar9 = puVar12[3];
      *puVar13 = *puVar12;
      puVar13[1] = uVar7;
      puVar13[2] = uVar8;
      puVar13[3] = uVar9;
      puVar12 = puVar12 + 4;
      puVar13 = puVar13 + 4;
    } while (puVar12 != (u32 *)P(uVar3 + 0xc0));
  }
  else {
    do {
      uVar6 = psx_ulw((void *)P(puVar12));
      uVar7 = psx_ulw((void *)P((puVar12 + 1)));
      uVar8 = psx_ulw((void *)P((puVar12 + 2)));
      uVar9 = psx_ulw((void *)P((puVar12 + 3)));
      uVar11 = (int)puVar13 + 3U & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 3U) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar11) * 8)) & 31);
      *puVar13 = uVar6;
      uVar11 = (int)puVar13 + 7U & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 7U) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar7 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[1] = uVar7;
      uVar11 = (int)puVar13 + 0xbU & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 0xbU) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar8 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[2] = uVar8;
      uVar11 = (int)puVar13 + 0xfU & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 0xfU) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar9 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[3] = uVar9;
      puVar12 = puVar12 + 4;
      puVar13 = puVar13 + 4;
    } while (puVar12 != (u32 *)P(uVar3 + 0xc0));
  }
  puVar13 = FRAME_ARR(u32, 32, 456);
  puVar12 = (u32 *)P(uVar4 + 0x40);
  uVar6 = (u32)puVar12 & 3;
  if (uVar6 == 0) {
    do {
      uVar7 = puVar12[1];
      uVar8 = puVar12[2];
      uVar9 = puVar12[3];
      *puVar13 = *puVar12;
      puVar13[1] = uVar7;
      puVar13[2] = uVar8;
      puVar13[3] = uVar9;
      puVar12 = puVar12 + 4;
      puVar13 = puVar13 + 4;
    } while (puVar12 != (u32 *)P(uVar4 + 0xc0));
  }
  else {
    do {
      uVar6 = psx_ulw((void *)P(puVar12));
      uVar7 = psx_ulw((void *)P((puVar12 + 1)));
      uVar8 = psx_ulw((void *)P((puVar12 + 2)));
      uVar9 = psx_ulw((void *)P((puVar12 + 3)));
      uVar11 = (int)puVar13 + 3U & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 3U) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar11) * 8)) & 31);
      *puVar13 = uVar6;
      uVar11 = (int)puVar13 + 7U & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 7U) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar7 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[1] = uVar7;
      uVar11 = (int)puVar13 + 0xbU & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 0xbU) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar8 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[2] = uVar8;
      uVar11 = (int)puVar13 + 0xfU & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 0xfU) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar9 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[3] = uVar9;
      puVar12 = puVar12 + 4;
      puVar13 = puVar13 + 4;
    } while (puVar12 != (u32 *)P(uVar4 + 0xc0));
  }
  puVar13 = FRAME_ARR(u32, 32, 584);
  puVar12 = (u32 *)P(uVar5 + 0x40);
  uVar6 = (u32)puVar12 & 3;
  if (uVar6 == 0) {
    do {
      uVar6 = puVar12[1];
      uVar11 = puVar12[2];
      uVar3 = puVar12[3];
      *puVar13 = *puVar12;
      puVar13[1] = uVar6;
      puVar13[2] = uVar11;
      puVar13[3] = uVar3;
      puVar12 = puVar12 + 4;
      puVar13 = puVar13 + 4;
    } while (puVar12 != (u32 *)P(uVar5 + 0xc0));
  }
  else {
    do {
      uVar6 = psx_ulw((void *)P(puVar12));
      uVar7 = psx_ulw((void *)P((puVar12 + 1)));
      uVar8 = psx_ulw((void *)P((puVar12 + 2)));
      uVar9 = psx_ulw((void *)P((puVar12 + 3)));
      uVar11 = (int)puVar13 + 3U & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 3U) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar11) * 8)) & 31);
      *puVar13 = uVar6;
      uVar11 = (int)puVar13 + 7U & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 7U) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar7 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[1] = uVar7;
      uVar11 = (int)puVar13 + 0xbU & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 0xbU) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar8 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[2] = uVar8;
      uVar11 = (int)puVar13 + 0xfU & 3;
      puVar2 = (u32 *)P(((int)puVar13 + 0xfU) - uVar11);
      *puVar2 = *puVar2 & -1 << ((((uVar11 + 1) * 8)) & 31) | uVar9 >> ((((3 - uVar11) * 8)) & 31);
      puVar13[3] = uVar9;
      puVar12 = puVar12 + 4;
      puVar13 = puVar13 + 4;
    } while (puVar12 != (u32 *)P(uVar5 + 0xc0));
  }
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x80059784u),((u8 *)P(P(*(u32 *)0x80059780u))),param_2);
  FRAME(int, 8396) = MemCardCreateFile(0,FRAME_ARR(char, 200, 0),1);
  if (((FRAME(int, 8396) == 0) || (FRAME(int, 8396) == 6)) && (param_5 != 0)) {
    memcpy(FRAME_ARR(u8, 7680, 712),param_3,param_4);
    FRAME(int, 8396) = MemCardWriteFile(0,FRAME_ARR(char, 200, 0),&FRAME(u8, 200),0,0x2000);
    MemCardSync(0,&FRAME(int, 8392),&FRAME(int, 8396));
  }
  return (int)(short)FRAME(int, 8396);
}

/* PS1 0x80020FD8 */
void menu_80020FD8(void)
{
  memset((u8 *)P((u32 *)0x80010000u),'\0',0x46c);
  (*(u32 *)0x80010000u) = 0x19980722;
  (*(u8 *)0x80010058u) = 0;
  (*(u8 *)0x80010059u) = 0;
  (*(u8 *)0x8001005Au) = 0x60;
  (*(u8 *)0x8001005Bu) = 0x60;
  (*(u8 *)0x8001005Cu) = 0;
  (*(u8 *)0x8001005Du) = 0;
  (*(u8 *)0x80010061u) = 0;
  (*(u8 *)0x80010060u) = 0;
  memset((u8 *)P((u32 *)0x8001040Cu),0xfe,0x40);
  (*(u32 *)0x8001040Cu) = 0x20606ff;
  (*(u32 *)0x80010410u) = CONCAT22((*(u16 *)P((u8 *)P((u32 *)0x80010410u) + 2)),0x101);
  (*(u32 *)0x80010410u) = CONCAT13(3,(u32)(*(u32 *)0x80010410u));
  (*(u32 *)0x80010414u) = CONCAT31((*(u8 *)P((u8 *)P((u32 *)0x80010414u) + 1)),5);
  (*(u32 *)0x8001042Cu) = 0x20606ff;
  (*(u32 *)0x80010430u) = (*(u32 *)0x80010410u);
  (*(u32 *)0x80010434u) = (*(u32 *)0x80010414u);
  (*(u32 *)0x80010438u) = (*(u32 *)0x80010418u);
  (*(u32 *)0x8001043Cu) = (*(u32 *)0x8001041Cu);
  (*(u32 *)0x80010440u) = (*(u32 *)0x80010420u);
  (*(u32 *)0x80010444u) = (*(u32 *)0x80010424u);
  (*(u32 *)0x80010448u) = (*(u32 *)0x80010428u);
  return;
}

/* PS1 0x800210D8 */
u32 menu_800210D8(int param_1)
{
  short sVar1;
  int iVar2;
  u32 uVar3;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  menu_80021B74(0);
  uVar3 = (int)(((*(u16 *)0x800597AAu) - 0x28) * 0x10000) >> 0x10;
  if (0x18 < uVar3) {
override_jmp_8002112c_case_1:
    uVar3 = menu_80021A10((short *)P((u16 *)0x800597AAu),((short *)0x800597ACu));
    if ((uVar3 & 0xffff) == 0) {
      (*(short *)0x800597ACu) = 0;
      (*(u16 *)0x800597AEu) = 0;
      menu_80021B74(1);
      if ((short)(*(u16 *)0x800597AAu) < 0) {
        (*(u8 *)0x80010048u) = 2;
        (*(u16 *)0x800597AAu) = 3;
        return 1;
      }
      (*(u8 *)0x80010048u) = 2;
      (*(u16 *)0x800597AAu) = 3;
      return 0xffffffff;
    }
    goto LAB_8002140c;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar3) {
  case 0:
    iVar2 = menu_8002096C(((u8 *)P(P(*(u32 *)0x80059794u))));
    if ((short)iVar2 == 0) {
      (*(u16 *)0x800597AAu) = 0x32;
      break;
    }
    if ((short)iVar2 == 5) {
      (*(u16 *)0x800597AAu) = 0x3c;
      break;
    }
    goto override_jmp_8002112c_case_6;
  default:
    goto override_jmp_8002112c_case_1;
  case 10:
    (*(short *)0x800597ACu) = 6;
  case 0xb:
  case 0xc:
    goto override_jmp_8002112c_case_3;
  case 0xd:
    uVar3 = menu_80020A90(0,((u8 *)P(P(*(u32 *)0x80059794u))));
    if ((uVar3 & 0xffff) == 0) {
      (*(u16 *)0x800597AAu) = 0x39;
    }
    else {
      (*(u16 *)0x800597AAu) = 0x37;
    }
    break;
  case 0xf:
    (*(short *)0x800597ACu) = 0xd;
    break;
  case 0x10:
    goto override_jmp_8002112c_case_6;
  case 0x11:
    if ((*(int *)0x80010000u) != 0x19980722) {
      menu_80025CDC(((char *)0x80011B1Cu /* "version mismatch [%x]" */),(*(int *)0x80010000u),in_a2,in_a3);
      memset((u8 *)P((int *)0x80010000u),'\0',0x46c);
      (*(int *)0x80010000u) = 0x19980722;
      (*(u8 *)0x80010058u) = 0;
      (*(u8 *)0x80010059u) = 0;
      (*(u8 *)0x8001005Au) = 0x60;
      (*(u8 *)0x8001005Bu) = 0x60;
      (*(u8 *)0x8001005Cu) = 0;
      (*(u8 *)0x8001005Du) = 0;
      (*(u8 *)0x80010061u) = 0;
      (*(u8 *)0x80010060u) = 0;
      memset((u8 *)P((u32 *)0x8001040Cu),0xfe,0x40);
      (*(u32 *)0x8001040Cu) = 0x20606ff;
      (*(u32 *)0x80010410u) = CONCAT22((*(u16 *)P((u8 *)P((u32 *)0x80010410u) + 2)),0x101);
      (*(u32 *)0x80010410u) = CONCAT13(3,(u32)(*(u32 *)0x80010410u));
      (*(u32 *)0x80010414u) = CONCAT31((*(u8 *)P((u8 *)P((u32 *)0x80010414u) + 1)),5);
      (*(u32 *)0x8001042Cu) = 0x20606ff;
      (*(u32 *)0x80010430u) = (*(u32 *)0x80010410u);
      (*(u32 *)0x80010434u) = (*(u32 *)0x80010414u);
      (*(u32 *)0x80010438u) = (*(u32 *)0x80010418u);
      (*(u32 *)0x8001043Cu) = (*(u32 *)0x8001041Cu);
      (*(u32 *)0x80010440u) = (*(u32 *)0x80010420u);
      (*(u32 *)0x80010444u) = (*(u32 *)0x80010424u);
      (*(u32 *)0x80010448u) = (*(u32 *)0x80010428u);
    }
    goto override_jmp_8002112c_case_3;
  case 0x14:
    iVar2 = menu_80020C2C(0,((u8 *)P(P(*(u32 *)0x80059794u))),(u8 *)P((int *)0x80010000u),0x800,0);
    if ((short)iVar2 == 0) {
      (*(u16 *)0x800597AAu) = 0x3f;
      break;
    }
    if ((short)iVar2 == 7) {
      (*(u16 *)0x800597AAu) = 0x3d;
      break;
    }
    goto override_jmp_8002112c_case_6;
  case 0x15:
    (*(short *)0x800597ACu) = 0x13;
    break;
  case 0x16:
    (*(u16 *)0x800597AAu) = 0xffff;
    break;
  case 0x17:
    uVar3 = menu_80020A04(((u8 *)P(P(*(u32 *)0x80059794u))));
    if ((uVar3 & 0xffff) == 0) {
      (*(u16 *)0x800597AAu) = 0x40;
      break;
    }
override_jmp_8002112c_case_6:
    (*(u16 *)0x800597AAu) = 0;
  }
LAB_8002140c:
  sVar1 = menu_80021F60((int)(*(short *)0x800597ACu),param_1);
  (*(u16 *)0x800597AAu) = (*(u16 *)0x800597AAu) + sVar1;
  return 0;
override_jmp_8002112c_case_3:
  (*(u16 *)0x800597AAu) = (*(u16 *)0x800597AAu) + 1;
  goto LAB_8002140c;
}

/* PS1 0x80021448 */
u32 menu_80021448(int param_1)
{
  short sVar1;
  int iVar2;
  u32 uVar3;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  menu_80021B74(0);
  uVar3 = (int)(((*(u16 *)0x800597B0u) - 10) * 0x10000) >> 0x10;
  if (uVar3 < 0x2a) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar3) {
    case 0:
      (*(short *)0x800597B2u) = 1;
      break;
    default:
      goto override_jmp_8002149c_case_1;
    case 0x1e:
      (*(short *)0x800597B2u) = 6;
    case 0x1f:
    case 0x20:
      (*(u16 *)0x800597B0u) = (*(u16 *)0x800597B0u) + 1;
      break;
    case 0x21:
      iVar2 = menu_80020A90(0,((u8 *)P(P(*(u32 *)0x80059794u))));
      if ((short)iVar2 == 0) {
        (*(u16 *)0x800597B0u) = 0x2e;
        break;
      }
      if ((short)iVar2 != 5) {
        (*(u16 *)0x800597B0u) = 0x2c;
        break;
      }
    case 0x1d:
      (*(u16 *)0x800597B0u) = 0x32;
      break;
    case 0x22:
      (*(short *)0x800597B2u) = 0xd;
      break;
    case 0x23:
      (*(u16 *)0x800597B0u) = 0;
      break;
    case 0x24:
      if ((*(int *)0x80010000u) != 0x19980722) {
        menu_80025CDC(((char *)0x80011B1Cu /* "version mismatch [%x]" */),(*(int *)0x80010000u),in_a2,in_a3);
        memset((u8 *)P((int *)0x80010000u),'\0',0x46c);
        (*(int *)0x80010000u) = 0x19980722;
        (*(u8 *)0x80010058u) = 0;
        (*(u8 *)0x80010059u) = 0;
        (*(u8 *)0x8001005Au) = 0x60;
        (*(u8 *)0x8001005Bu) = 0x60;
        (*(u8 *)0x8001005Cu) = 0;
        (*(u8 *)0x8001005Du) = 0;
        (*(u8 *)0x80010061u) = 0;
        (*(u8 *)0x80010060u) = 0;
        memset((u8 *)P((u32 *)0x8001040Cu),0xfe,0x40);
        (*(u32 *)0x8001040Cu) = 0x20606ff;
        (*(u32 *)0x80010410u) = CONCAT22((*(u16 *)P((u8 *)P((u32 *)0x80010410u) + 2)),0x101);
        (*(u32 *)0x80010410u) = CONCAT13(3,(u32)(*(u32 *)0x80010410u));
        (*(u32 *)0x80010414u) = CONCAT31((*(u8 *)P((u8 *)P((u32 *)0x80010414u) + 1)),5);
        (*(u32 *)0x8001042Cu) = 0x20606ff;
        (*(u32 *)0x80010430u) = (*(u32 *)0x80010410u);
        (*(u32 *)0x80010434u) = (*(u32 *)0x80010414u);
        (*(u32 *)0x80010438u) = (*(u32 *)0x80010418u);
        (*(u32 *)0x8001043Cu) = (*(u32 *)0x8001041Cu);
        (*(u32 *)0x80010440u) = (*(u32 *)0x80010420u);
        (*(u32 *)0x80010444u) = (*(u32 *)0x80010424u);
        (*(u32 *)0x80010448u) = (*(u32 *)0x80010428u);
      }
      (*(short *)0x800597B2u) = 8;
      break;
    case 0x28:
      (*(short *)0x800597B2u) = 4;
      break;
    case 0x29:
      (*(u16 *)0x800597B0u) = 0xffff;
    }
  }
  else {
override_jmp_8002149c_case_1:
    uVar3 = menu_80021A10((short *)P((u16 *)0x800597B0u),((short *)0x800597B2u));
    if ((uVar3 & 0xffff) == 0) {
      (*(short *)0x800597B2u) = 0;
      menu_80021B74(1);
      if ((short)(*(u16 *)0x800597B0u) < 0) {
        (*(u8 *)0x80010048u) = 2;
        (*(u16 *)0x800597B0u) = 3;
        return 1;
      }
      (*(u8 *)0x80010048u) = 2;
      (*(u16 *)0x800597B0u) = 3;
      return 0xffffffff;
    }
  }
  sVar1 = menu_80021F60((int)(*(short *)0x800597B2u),param_1);
  (*(u16 *)0x800597B0u) = (*(u16 *)0x800597B0u) + sVar1;
  return 0;
}

/* PS1 0x80021728 */
u32 menu_80021728(int param_1)
{
  short sVar1;
  int iVar2;
  u32 uVar3;
  menu_80021B74(0);
  uVar3 = (int)(((*(u16 *)0x800597B4u) - 10) * 0x10000) >> 0x10;
  if (0x3e < uVar3) {
override_jmp_80021774_case_3:
    uVar3 = menu_80021A10((short *)P((u16 *)0x800597B4u),((short *)0x800597B6u));
    if ((uVar3 & 0xffff) == 0) {
      (*(short *)0x800597B6u) = 0;
      menu_80021B74(1);
      if ((short)(*(u16 *)0x800597B4u) < 0) {
        (*(u16 *)0x800597B4u) = 3;
        return 1;
      }
      (*(u16 *)0x800597B4u) = 3;
      return 0xffffffff;
    }
    goto LAB_800219dc;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar3) {
  case 0:
    (*(short *)0x800597B6u) = 0x18;
    break;
  case 1:
  case 0xb:
    (*(u16 *)0x800597B4u) = 0xffff;
    break;
  default:
    goto override_jmp_80021774_case_3;
  case 10:
    (*(short *)0x800597B6u) = 0x19;
    break;
  case 0x1e:
    (*(u16 *)0x800597B4u) = 0x2b;
    break;
  case 0x21:
    iVar2 = menu_8002096C(((u8 *)P(P(*(u32 *)0x80059794u))));
    if ((short)iVar2 == 0) {
      (*(u16 *)0x800597B4u) = 0x3c;
      break;
    }
    if ((short)iVar2 == 5) {
      (*(u16 *)0x800597B4u) = 0x32;
      break;
    }
  case 2:
  case 0xc:
  case 0x1d:
    (*(u16 *)0x800597B4u) = 0;
    break;
  case 0x28:
    (*(short *)0x800597B6u) = 7;
  case 0x1f:
  case 0x20:
  case 0x29:
  case 0x2a:
  case 0x35:
  case 0x36:
    (*(u16 *)0x800597B4u) = (*(u16 *)0x800597B4u) + 1;
    break;
  case 0x2b:
    menu_80020C2C(0,((u8 *)P(P(*(u32 *)0x80059794u))),(u8 *)P((u32 *)0x80010000u),0x800,0);
    iVar2 = menu_80020C2C(0,((u8 *)P(P(*(u32 *)0x80059794u))),(u8 *)P((u32 *)0x80010000u),0x800,1);
    if ((short)iVar2 == 0) {
LAB_80021934:
      (*(u16 *)0x800597B4u) = 0x36;
      break;
    }
    if ((short)iVar2 == 7) {
      (*(u16 *)0x800597B4u) = 0x46;
      break;
    }
    goto LAB_80021944;
  case 0x2c:
    if ((*(char *)0x8001005Cu) == '\0') {
      (*(short *)0x800597B6u) = 9;
      break;
    }
    goto LAB_80021888;
  case 0x2d:
LAB_80021888:
    (*(u16 *)0x800597B4u) = 99;
    break;
  case 0x2e:
    (*(short *)0x800597B6u) = 0xe;
    break;
  case 0x2f:
  case 0x34:
    (*(u16 *)0x800597B4u) = 0x5a;
    break;
  case 0x32:
    (*(short *)0x800597B6u) = 0xf;
    break;
  case 0x33:
    (*(short *)0x800597B6u) = 7;
    (*(u16 *)0x800597B4u) = 0x3f;
    break;
  case 0x37:
    menu_80020C2C(0,((u8 *)P(P(*(u32 *)0x80059794u))),(u8 *)P((u32 *)0x80010000u),0x800,0);
    uVar3 = menu_80020C2C(0,((u8 *)P(P(*(u32 *)0x80059794u))),(u8 *)P((u32 *)0x80010000u),0x800,1);
    if ((uVar3 & 0xffff) == 0) goto LAB_80021934;
LAB_80021944:
    (*(u16 *)0x800597B4u) = 0x38;
    break;
  case 0x3c:
    (*(short *)0x800597B6u) = 0x1a;
  }
LAB_800219dc:
  sVar1 = menu_80021F60((int)(*(short *)0x800597B6u),param_1);
  (*(u16 *)0x800597B4u) = (*(u16 *)0x800597B4u) + sVar1;
  return 0;
}

/* PS1 0x80021A10 */
u32 menu_80021A10(short *param_1,u16 *param_2)
{
  short sVar1;
  int iVar2;
  u32 uVar3;
  short sVar4;
  u16 uVar5;
  sVar4 = *param_1;
  uVar5 = *param_2;
  if (0x5c < (u32)(int)sVar4) {
LAB_80021b58:
    return 0;
  }
                    /* WARNING: Switch is manually overridden */
  switch((int)sVar4) {
  case 0:
    uVar5 = 0x10;
  case 1:
  case 2:
  case 0x21:
  case 0x22:
    sVar4 = sVar4 + 1;
    break;
  case 3:
    iVar2 = menu_80020934();
    sVar1 = (short)iVar2;
    if (sVar1 == 2) {
      sVar4 = 0x14;
    }
    else if (sVar1 < 3) {
      sVar4 = 0x28;
      if (sVar1 == 1) {
        sVar4 = 10;
      }
    }
    else {
      sVar4 = 0x28;
      if (sVar1 == 4) {
        (*(u16 *)0x800597A8u) = 0;
        sVar4 = 0x1e;
      }
    }
    break;
  default:
    goto LAB_80021b58;
  case 10:
    uVar5 = 0x12;
    break;
  case 0xb:
  case 0x15:
    sVar4 = -1;
    break;
  case 0x14:
    uVar5 = 2;
    break;
  case 0x1e:
    uVar5 = 3;
    break;
  case 0x1f:
    uVar5 = 10;
    sVar4 = 0x21;
    break;
  case 0x20:
    sVar4 = 0x5a;
    break;
  case 0x23:
    uVar3 = menu_80020A58();
    sVar4 = 0x24;
    if ((uVar3 & 0xffff) == 0) {
      sVar4 = 0x26;
    }
    break;
  case 0x24:
    uVar5 = 0xc;
    break;
  case 0x25:
    sVar4 = 0;
    break;
  case 0x26:
    uVar5 = 0xb;
    break;
  case 0x5a:
    uVar5 = 0x14;
  }
  *param_1 = sVar4;
  *param_2 = uVar5;
  return 0xffffffff;
}

/* PS1 0x80021B74 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 menu_80021B74(short param_1)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  u32 uVar2;
  int iVar3;
  u32 *puVar4;
  u8 *pbVar5;
  GsIMAGE GStack_38;
  if (param_1 == 0) {
    uVar2 = 0;
    if (((u_long *)P(P(*(u32 *)0x8005979Cu))) == (u_long *)P(0x0)) {
      *(u32 *)0x8005979Cu /*=A()*/ = menu_80013390(0x8000);
      FRAME(RECT, 0).x = 0x3c0;
      FRAME(RECT, 0).y = 0x100;
      FRAME(RECT, 0).w = 0x40;
      FRAME(RECT, 0).h = 0x100;
      StoreImage(&FRAME(RECT, 0),((u_long *)P(P(*(u32 *)0x8005979Cu))));
      DrawSync(0);
      *(u32 *)0x800597A0u /*=A()*/ = menu_80015BF0((((u32 *)0x80050F84u))[(*(u8 *)0x8001005Eu)]);
      menu_80021F60(0,0);
      iVar3 = menu_800138C4((int)((u32 *)P(P(*(u32 *)0x800597A0u))));
      while (iVar3 = iVar3 + -1, -1 < iVar3) {
        pbVar5 = (u8 *)P((int)((u32 *)P(P(*(u32 *)0x800597A0u))) + iVar3);
        bVar1 = *pbVar5;
        if ((bVar1 < 0x20) || (bVar1 == 0x5c)) {
          *pbVar5 = 0;
        }
        else if (bVar1 == 0x2e) {
          pbVar5[1] = 0;
        }
      }
      puVar4 = menu_80015BF0(((char *)0x80011BACu /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\mcard.tim" */));
      menu_80015758((int)puVar4,&GStack_38);
      menu_8001552C((int)puVar4);
      *(u32 *)0x800597A4u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800597A4u)))[1].coord.t + 6) = 0xffc4;
      puVar4 = menu_80015BF0((((u32 *)0x80050F90u))[(*(u8 *)0x8001005Eu)]);
      menu_80015758((int)puVar4,&GStack_38);
      menu_8001552C((int)puVar4);
      *(u32 *)0x800926E0u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))[1].coord.t + 10) =
           *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))[1].coord.t + 10) >> 1;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))[1].workm.m[2][1] = GStack_38.ph >> 2;
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))[1].coord.t + 6) = 0x3c;
      *(u32 *)0x800926E4u /*=A()*/ = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))->flg,(u16 *)P(0x0));
      *(char *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E4u)))[1].workm.m[0] + 3) =
           *(char *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E4u)))[1].workm.m[0] + 3) + (char)(GStack_38.ph >> 1);
      *(u32 *)0x800926E8u /*=A()*/ = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))->flg,(u16 *)P(0x0));
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))[1].coord.t[2] >> 1) - 0x14;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u)))[1].workm.m[2][0] = (u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u)))[1].coord.t[2] >> 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u)))[1].coord.t + 1) = 0xffec;
      *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u)))[1].workm.m[0] + 1) = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u)))[1].workm.m[0][1] + '\x14';
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u)))[1].coord.t[0] | 0x30000000;
      *(u32 *)0x800926ECu /*=A()*/ = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))->flg,(u16 *)P(0x0));
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u)))[1].coord.t[2] >> 1) - 0x14;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu)))[1].workm.m[2][0] = (u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu)))[1].coord.t[2] >> 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu)))[1].coord.t + 1) = 0x1c;
      *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu)))[1].workm.m[0] + 1) =
           (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu)))[1].workm.m[0][1] + (char)(GStack_38.pw >> 1) * '\x04' + '\x14';
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu)))[1].coord.t[0] | 0x30000000;
      puVar4 = menu_80015BF0(((char *)0x80011C4Cu /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\xtosel.tim" */));
      menu_80015758((int)puVar4,&GStack_38);
      menu_8001552C((int)puVar4);
      *(u32 *)0x800926F0u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
      uVar2 = 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800926F0u)))[1].coord.t + 1) = 2;
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926F0u)))[1].coord.t + 6) = 0x5a;
    }
  }
  else {
    FRAME(RECT, 0).x = 0x3c0;
    FRAME(RECT, 0).y = 0x100;
    FRAME(RECT, 0).w = 0x40;
    FRAME(RECT, 0).h = 0x100;
    LoadImage(&FRAME(RECT, 0),((u_long *)P(P(*(u32 *)0x8005979Cu))));
    DrawSync(0);
    menu_800137BC((int)((u_long *)P(P(*(u32 *)0x8005979Cu))));
    *(u32 *)0x8005979Cu /*=A()*/ = (u_long *)P(0x0);
    menu_800137BC((int)((u32 *)P(P(*(u32 *)0x800597A0u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800597A4u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E0u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E4u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926E8u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926ECu))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800926F0u))));
    uVar2 = 0;
  }
  return uVar2;
}

/* PS1 0x80021F60 */
short menu_80021F60(int param_1,int param_2)
{
  char cVar1;
  u8 bVar2;
  u32 uVar3;
  char *pcVar4;
  u8 *pbVar5;
  int iVar6;
  u8 *pbVar7;
  short sVar8;
  int iVar9;
  if (param_1 == 0) {
    (*(int *)0x800597B8u) = 0;
    return 0;
  }
  if ((*(int *)0x800597B8u) != param_1) {
    iVar6 = 1;
    iVar9 = 0;
    if (param_1 != 1) {
      pcVar4 = ((char *)P(P(*(u32 *)0x800597A0u)));
      do {
        cVar1 = *pcVar4;
        while ((cVar1 != '\0' || (pcVar4[1] != '\0'))) {
          pcVar4 = pcVar4 + 1;
          cVar1 = *pcVar4;
          iVar9 = iVar9 + 1;
        }
        pcVar4 = pcVar4 + 2;
        iVar6 = iVar6 + 1;
        iVar9 = iVar9 + 2;
      } while (param_1 != iVar6);
    }
    (*(int *)0x800597BCu) = 0;
    *(u32 *)0x800597C0u /*=A()*/ = (u8 *)P(((char *)P(P(*(u32 *)0x800597A0u))) + iVar9);
    (*(int *)0x800597B8u) = param_1;
    menu_80018888(0,0x1f);
  }
  GsSortSprite((GsSPRITE *)P((*(int *)0x800597A4u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0);
  iVar6 = 0;
  if ((*((u8 *)P(P(*(u32 *)0x800597C0u)))) != 0) {
    pbVar5 = ((u8 *)P(P(*(u32 *)0x800597C0u)));
    do {
      bVar2 = *pbVar5;
      while (pbVar5 = pbVar5 + 1, bVar2 == 0) {
        bVar2 = *pbVar5;
        iVar6 = iVar6 + 1;
        if (bVar2 == 0) goto LAB_80022070;
      }
    } while( true );
  }
LAB_80022070:
  iVar6 = (iVar6 * -0xe) / 2;
  bVar2 = (*((u8 *)P(P(*(u32 *)0x800597C0u))));
  pbVar5 = ((u8 *)P(P(*(u32 *)0x800597C0u)));
  while (bVar2 != 0) {
    pbVar7 = pbVar5;
    if (*pbVar5 != 0) {
      do {
        pbVar7 = pbVar7 + 1;
      } while (*pbVar7 != 0);
    }
    iVar9 = menu_80024654(pbVar5);
    menu_800246C8(((GsOT *)P(P(*(u32 *)0x80059810u)))->org,-(iVar9 / 2),iVar6,pbVar5);
    iVar6 = iVar6 + 0xe;
    pbVar5 = pbVar7 + 1;
    bVar2 = pbVar7[1];
  }
  sVar8 = 0;
  if ((*(int *)0x800597BCu) != 0) {
    param_2 = 0;
  }
  if (pbVar5[-2] == 0x2e) {
    GsSortSprite((GsSPRITE *)P((*(int *)0x800926E4u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0);
    if (param_2 != 0x40) goto LAB_80022320;
  }
  else {
    if (pbVar5[-2] != 0x3f) goto LAB_80022320;
    if (param_1 == 3) {
      if ((*(short *)0x800597A8u) == 0) {
        *(u32 *)P((*(int *)0x800926E8u) + 0x68) = *(u32 *)P((*(int *)0x800926E8u) + 0x68) | 0x40000000;
        uVar3 = *(u32 *)P((*(int *)0x800926ECu) + 0x68) & 0xbfffffff;
      }
      else {
        *(u32 *)P((*(int *)0x800926E8u) + 0x68) = *(u32 *)P((*(int *)0x800926E8u) + 0x68) & 0xbfffffff;
        uVar3 = *(u32 *)P((*(int *)0x800926ECu) + 0x68) | 0x40000000;
      }
      *(u32 *)P((*(int *)0x800926ECu) + 0x68) = uVar3;
      GsSortSprite((GsSPRITE *)P((*(int *)0x800926E8u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0);
      GsSortSprite((GsSPRITE *)P((*(int *)0x800926ECu) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0);
      GsSortSprite((GsSPRITE *)P((*(int *)0x800926F0u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0);
      if (param_2 == 0x2000) {
        if ((*(short *)0x800597A8u) != 0) {
          menu_80018888(0,0x30);
          (*(short *)0x800597A8u) = 0;
        }
        goto LAB_80022320;
      }
      if (0x2000 < param_2) {
        if ((param_2 == 0x8000) && ((*(short *)0x800597A8u) != 1)) {
          menu_80018888(0,0x30);
          (*(short *)0x800597A8u) = 1;
        }
        goto LAB_80022320;
      }
      if (param_2 != 0x40) goto LAB_80022320;
      if ((*(short *)0x800597A8u) == 0) goto LAB_80022314;
    }
    else {
      GsSortSprite((GsSPRITE *)P((*(int *)0x800926E0u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0);
      if (param_2 != 0x40) {
        if (param_2 != 0x10) goto LAB_80022320;
LAB_80022314:
        menu_80018888(0,0x31);
        sVar8 = 2;
        goto LAB_80022320;
      }
    }
  }
  menu_80018888(0,0x30);
  sVar8 = 1;
LAB_80022320:
  if (sVar8 != 0) {
    (*(int *)0x800597BCu) = 1;
  }
  return sVar8;
}

