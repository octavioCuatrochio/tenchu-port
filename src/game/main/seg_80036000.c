/* MAIN.EXE 0x80036000-0x80038000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80036038 */
void func_80036038(int *param_1,u16 *param_2,int param_3)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  short sVar4;
  sVar4 = 0;
  do {
    iVar3 = 0;
    if (param_3 <= sVar4) {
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
        goto LAB_80036104;
      }
    } while (iVar3 < 200);
    piVar2 = ((u32 *)0x800BC560u);
LAB_80036104:
    iVar1 = rand();
    iVar3 = iVar1;
    if (iVar1 < 0) {
      iVar3 = iVar1 + 0xfff;
    }
    piVar2[8] = iVar1 + (iVar3 >> 0xc) * -0x1000 + 0x1000;
    iVar3 = rand();
    piVar2[7] = (iVar3 % 0x168) * 0x1000;
    piVar2[3] = *param_1;
    piVar2[4] = param_1[1];
    piVar2[5] = param_1[2];
    iVar3 = rand();
    iVar1 = (int)((u32)*param_2 << 0x10) >> 0x10;
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    *(short *)P(piVar2 + 1) =
         (short)(iVar3 % iVar1) - (short)(iVar1 - ((int)((u32)*param_2 << 0x10) >> 0x1f) >> 1);
    iVar3 = rand();
    iVar1 = (int)((u32)param_2[1] << 0x10) >> 0x10;
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    *(short *)P((int)piVar2 + 6) =
         -((short)(iVar3 % iVar1) + (short)(iVar1 - ((int)((u32)param_2[1] << 0x10) >> 0x1f) >> 1))
    ;
    iVar3 = rand();
    iVar1 = (int)((u32)param_2[2] << 0x10) >> 0x10;
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    *(short *)P(piVar2 + 2) =
         (short)(iVar3 % iVar1) - (short)(iVar1 - ((int)((u32)param_2[2] << 0x10) >> 0x1f) >> 1);
    iVar3 = rand();
    sVar4 = sVar4 + 1;
    *(u8 *)P((int)piVar2 + 0x25) = 0;
    *(char *)P(piVar2 + 9) = (char)iVar3 + (char)(iVar3 / 0xf) * -0xf + '\x0f';
    *piVar2 = (int)ADDR_func_80035F04;
  } while( true );
}

/* PS1 0x8003630C */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003630C(u32 *param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  if (*(char *)P(param_1 + 0x12) == '\0') {
    if (*(short *)P((int)param_1 + 0x46) == 0) {
      trap(0x1c00);
    }
    iVar1 = (u32)*(u16 *)P(param_1 + 0x11) + 0x1000 / (int)*(short *)P((int)param_1 + 0x46);
    *(short *)P(param_1 + 0x11) = (short)iVar1;
    iVar1 = iVar1 * 0x10000 >> 0x10;
    if (iVar1 < 0x1001) {
      func_80036928(param_1 + 1,param_1 + 5,param_1 + 9,iVar1);
    }
    else {
      *(u16 *)P(param_1 + 0x11) = 0;
      *(char *)P(param_1 + 0x12) = *(char *)P(param_1 + 0x12) + '\x01';
      func_80033BE4(param_1 + 5,0,0x32,10,0x1e,0xffff00);
      func_8004EFE4((*(int *)0x80088044u),0x31);
    }
  }
  else if (*(char *)P(param_1 + 0x12) == '\x01') {
    memset((u8 *)P(&FRAME(int, 16)),'\0',0x10);
    FRAME(int, 0) = (param_1[9] * (5 - *(short *)P(param_1 + 0x11)) +
                param_1[0xd] * (int)*(short *)P(param_1 + 0x11)) / 5;
    FRAME(int, 4) = (param_1[10] * (5 - *(short *)P(param_1 + 0x11)) +
                param_1[0xe] * (int)*(short *)P(param_1 + 0x11)) / 5;
    FRAME(int, 8) = (param_1[0xb] * (5 - *(short *)P(param_1 + 0x11)) +
                param_1[0xf] * (int)*(short *)P(param_1 + 0x11)) / 5;
    FRAME(u32, 12) = FRAME(u32, 28);
    FRAME(int, 16) = FRAME(int, 0);
    FRAME(int, 20) = FRAME(int, 4);
    FRAME(int, 24) = FRAME(int, 8);
    func_80036928(param_1 + 1,param_1 + 5,&FRAME(int, 0),0x1000);
    if (4 < *(short *)P(param_1 + 0x11)) {
      *param_1 = 0;
    }
    *(short *)P(param_1 + 0x11) = *(short *)P(param_1 + 0x11) + 1;
  }
  return;
}

/* PS1 0x80036550 */
int func_80036550(int *param_1,int *param_2)
{
  int bVar1;
  s32 lVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  iVar5 = 0;
  piVar4 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar3 = (*(int *)0x800956ECu);
  while( true ) {
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 0x13;
    if (199 < iVar3) {
      piVar4 = ((u32 *)0x800881C4u);
      iVar3 = 0;
    }
    iVar5 = iVar5 + 1;
    if (*piVar4 == 0) break;
    if (199 < iVar5) {
      piVar4 = ((u32 *)0x800BC560u);
LAB_800365f8:
      bVar1 = false;
      iVar3 = param_1[1];
      iVar5 = param_1[2];
      iVar6 = param_1[3];
      piVar4[1] = *param_1;
      piVar4[2] = iVar3;
      piVar4[3] = iVar5;
      piVar4[4] = iVar6;
      iVar3 = param_2[1];
      iVar5 = param_2[2];
      iVar6 = param_2[3];
      piVar4[5] = *param_2;
      piVar4[6] = iVar3;
      piVar4[7] = iVar5;
      piVar4[8] = iVar6;
      *(u16 *)P(piVar4 + 0x11) = 0;
      *(u8 *)P(piVar4 + 0x12) = 0;
      iVar5 = piVar4[1] - piVar4[5];
      iVar6 = piVar4[2] - piVar4[6];
      iVar7 = piVar4[3] - piVar4[7];
      iVar3 = abs(iVar5);
      if (((0x1000 < iVar3) || (iVar3 = abs(iVar6), 0x1000 < iVar3)) ||
         (iVar3 = abs(iVar7), 0x1000 < iVar3)) {
        bVar1 = true;
      }
      if (bVar1) {
        if (iVar5 < 0) {
          iVar5 = iVar5 + 0xff;
        }
        if (iVar6 < 0) {
          iVar6 = iVar6 + 0xff;
        }
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0xff;
        }
        lVar2 = SquareRoot0((iVar5 >> 8) * (iVar5 >> 8) + (iVar6 >> 8) * (iVar6 >> 8) +
                            (iVar7 >> 8) * (iVar7 >> 8));
        iVar3 = lVar2 << 8;
      }
      else {
        iVar3 = SquareRoot0(iVar5 * iVar5 + iVar6 * iVar6 + iVar7 * iVar7);
      }
      piVar4[0xd] = (piVar4[1] + piVar4[5]) / 2;
      piVar4[0xe] = (piVar4[2] + piVar4[6]) / 2;
      piVar4[0xf] = (piVar4[3] + piVar4[7]) / 2;
      *(short *)P((int)piVar4 + 0x46) = (short)(iVar3 / 1000);
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0xf;
      }
      iVar3 = iVar3 >> 4;
      iVar6 = piVar4[0xd];
      iVar5 = iVar3 << 1;
      if (iVar5 < 1) {
        iVar5 = -iVar3;
      }
      else {
        iVar7 = rand();
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar7 == -0x80000000)) {
          trap(0x1800);
        }
        iVar5 = iVar7 % iVar5 - iVar3;
      }
      iVar7 = piVar4[0xe];
      piVar4[9] = iVar6 + iVar5;
      if (iVar3 < 1) {
        iVar5 = -iVar3;
      }
      else {
        iVar5 = rand();
        if (iVar3 == 0) {
          trap(0x1c00);
        }
        if ((iVar3 == -1) && (iVar5 == -0x80000000)) {
          trap(0x1800);
        }
        iVar5 = iVar5 % iVar3 - iVar3;
      }
      iVar8 = piVar4[0xf];
      iVar6 = iVar3 << 1;
      piVar4[10] = iVar7 + iVar5;
      if (iVar6 < 1) {
        iVar3 = -iVar3;
      }
      else {
        iVar5 = rand();
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
          trap(0x1800);
        }
        iVar3 = iVar5 % iVar6 - iVar3;
      }
      piVar4[0xb] = iVar8 + iVar3;
      if (*(short *)P((int)piVar4 + 0x46) < 1) {
        iVar3 = 0;
      }
      else {
        *piVar4 = (int)ADDR_func_8003630C;
        iVar3 = *(short *)P((int)piVar4 + 0x46) + 5;
      }
      return iVar3;
    }
  }
  (*(int *)0x800956ECu) = iVar3 + 1;
  if (199 < (*(int *)0x800956ECu)) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_800365f8;
}

/* PS1 0x80037460 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 9 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80037460(int param_1,int param_2)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  u32 *puVar7;
  GsCOORDINATE2 *pGVar8;
  if (param_2 == 0) {
    puVar7 = ((u32 *)P(*(u32 *)P(*(int *)P(param_1 + 0x58) + 0x68)));
    if (0 < *(short *)P(*(int *)P(param_1 + 0x58) + 100)) {
      iVar3 = rand();
      iVar4 = (int)*(short *)P(*(int *)P(param_1 + 0x58) + 100);
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar3 == -0x80000000)) {
        trap(0x1800);
      }
      puVar7 = puVar7 + iVar3 % iVar4;
    }
    pGVar8 = (GsCOORDINATE2 *)P(*puVar7);
    memset((void *)P(&FRAME(u32, 16)),'\0',0x10);
    iVar3 = rand();
    FRAME(u32, 16) = (u32)(iVar3 % 200 - 100);
    iVar3 = rand();
    FRAME(u32, 20) = (u32)(iVar3 % 200 + -100);
    iVar3 = rand();
    FRAME(int, 8) = iVar3 % 200 + -100;
    FRAME(int, 24) = FRAME(int, 8);
    FRAME(u32, 0) = (u32)FRAME(u32, 16);
    FRAME(int, 4) = (int)FRAME(u32, 20);
    FRAME(int, 12) = FRAME(int, 28);
    psx_usw((u8 *)P(&FRAME(u32, 16)), (*(u32 *)0x80095708u));
    FRAME(u32, 16) = (u32)(*(u32 *)0x80095708u);
    psx_usw((u8 *)P(&FRAME(u32, 20)), (*(u32 *)0x8009570Cu));
    FRAME(u32, 20) = (u32)(*(u32 *)0x8009570Cu);
    iVar4 = rand();
    iVar6 = 0;
    piVar5 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar3 = (*(int *)0x800956ECu);
    do {
      iVar3 = iVar3 + 1;
      piVar5 = piVar5 + 0x13;
      if (199 < iVar3) {
        piVar5 = ((u32 *)0x800881C4u);
        iVar3 = 0;
      }
      iVar6 = iVar6 + 1;
      if (*piVar5 == 0) {
        (*(int *)0x800956ECu) = iVar3 + 1;
        if (199 < (*(int *)0x800956ECu)) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_80037744;
      }
    } while (iVar6 < 200);
    piVar5 = ((u32 *)0x800BC560u);
LAB_80037744:
    piVar5[2] = FRAME(u32, 0);
    piVar5[3] = FRAME(int, 4);
    *(u16 *)P(piVar5 + 5) = 0x3000;
    *(u8 *)P(piVar5 + 6) = 0;
    *(short *)P((int)piVar5 + 0x16) = (short)iVar4 + (short)(iVar4 / 0x3c) * -0x3c + 0x3c;
    piVar5[4] = FRAME(int, 8);
    piVar5[1] = (int)pGVar8;
    *piVar5 = (int)ADDR_func_800346E8;
    piVar5 = (int *)P(func_800178D8(pGVar8,0,0,0));
    func_80034914(piVar5,(u32 *)P(&FRAME(u32, 16)),100,10,0x1e,0x64643c);
    func_8004ED58((int *)P(*(int *)P(param_1 + 0x58) + 0x18),0x39);
  }
  else {
    FRAME(u32, 0) = 0x16;
    FRAME(int, 8) = *(int *)P(*(int *)P(param_1 + 0x58) + 0x18);
    FRAME(int, 28) = *(int *)P(*(int *)P(param_1 + 0x58) + 0x1c);
    FRAME(u32, 16) = *(u32 *)P(*(int *)P(param_1 + 0x58) + 0x20);
    FRAME(int, 12) = FRAME(int, 28) + -100;
    FRAME(int, 24) = FRAME(int, 8) + *(short *)P(param_1 + 0x40);
    FRAME(int, 28) = FRAME(int, 28) + -0x73;
    FRAME(int, 32) = (int)FRAME(u32, 16) + (int)*(short *)P(param_1 + 0x44);
    FRAME(int, 4) = param_1;
    func_80047EFC((int *)P(&FRAME(u32, 0)));
  }
  return;
}
