/* SLUS_007.06 0x8001A000-0x8001C000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/slus_globals.h"

/* PS1 0x8001A038 */
/*CHECK 7 stack locals placed at their PS1 frame offsets (a local address escapes) */
int slus_8001A038(u32 *param_1,char *param_2,u32 param_3,char *param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  u32 *puVar3;
  u32 unaff_s0 = 0;  /*CHECK a register the caller left: 0 assumed*/
  iVar1 = strlen(param_4);
  iVar2 = 0;
  if ((u32)(iVar1 << 1) <= param_3) {
    iVar1 = 0;
    puVar3 = FRAME_ARR(u32, 4, 0);
    do {
      iVar1 = iVar1 + 1;
      *puVar3 = *param_1;
      puVar3 = puVar3 + 1;
      param_1 = param_1 + 1;
    } while (iVar1 < 10);
    iVar2 = sprintf(param_2,param_4,FRAME_ARR(u32, 4, 0)[0],FRAME_ARR(u32, 4, 0)[1],FRAME_ARR(u32, 4, 0)[2],FRAME_ARR(u32, 4, 0)[3],FRAME(u32, 16),
                    FRAME(u32, 20),FRAME(u32, 24),FRAME(u32, 28),FRAME(u32, 32),FRAME(u32, 36),unaff_s0);
  }
  return iVar2;
}

/* PS1 0x8001A138 */
void slus_8001A138(char *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  int iVar1;
  u32 uStackX_4;
  u32 uStackX_8;
  u32 uStackX_c;
  uStackX_4 = param_2;
  uStackX_8 = param_3;
  uStackX_c = param_4;
  iVar1 = slus_8001A038(&uStackX_4,((char *)P(P(*(u32 *)0x8004C314u))),(int)((u32 *)0x80083808u) - (int)((char *)P(P(*(u32 *)0x8004C314u))),param_1);
  *(u32 *)0x8004C314u /*=A()*/ = ((char *)P(P(*(u32 *)0x8004C314u))) + iVar1;
  return;
}

/* PS1 0x8001A190 */
void slus_8001A190(u32 param_1,u32 param_2,u32 param_3,u32 param_4)
{
  (*(u8 *)0x80082808u) = 0x25;
  (*(u8 *)0x80082809u) = 0x23;
  slus_80019DC8((char *)P(0x80082808),param_2,param_3,param_4);
  (*(u32 *)0x8004C314u) = 0x8008280a;
  return;
}

/* PS1 0x8001A1D8 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
int slus_8001A1D8(int param_1,int *param_2,int param_3)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  u32 uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  short sVar6;
  int iVar7;
  u32 uVar8;
  u32 unaff_s7 = 0;  /*CHECK a register the caller left: 0 assumed*/
  DRAWENV aDStack_80b8 [357];
  do {
    iVar1 = PSX_CALL(int, (), (((u8 *)P(P(*(u32 *)0x8004C30Cu)))))(0);
  } while (iVar1 != 0);
  iVar1 = 0;
  if (*param_2 != 0) {
    piVar5 = param_2;
    do {
      piVar5 = piVar5 + 2;
      iVar1 = iVar1 + 1;
    } while (*piVar5 != 0);
  }
  slus_80019BCC(aDStack_80b8);
  while( true ) {
    DrawPrim(FRAME_ARR(u8, 24, 0));
    uVar2 = PSX_CALL(int, (), (((u8 *)P(P(*(u32 *)0x8004C30Cu)))))(0);
    uVar8 = ~unaff_s7 & uVar2;
    iVar3 = (param_3 / 0x12) * 0x12;
    iVar7 = iVar3 + 0x12;
    if (iVar1 < iVar3 + 0x12) {
      iVar7 = iVar1;
    }
    /* (*(u8 *)0x8003A4A8u)(...): debug text, arguments not recovered */
    if (1 < iVar1 / 0x12 + 1) {
      /* (*(u8 *)0x8003A4A8u)(...): debug text, arguments not recovered */
    }
    /* (*(u8 *)0x8003A4A8u)(...): debug text, arguments not recovered */
    iVar4 = (param_3 / 0x12) * 0x120000;
    while (iVar4 >> 0x10 < iVar7) {
      /* (*(u8 *)0x8003A4A8u)(...): debug text, arguments not recovered */
      /* (*(u8 *)0x8003A4A8u)(...): debug text, arguments not recovered */
      /* (*(u8 *)0x8003A4A8u)(...): debug text, arguments not recovered */
      iVar3 = iVar3 + 1;
      iVar4 = iVar3 * 0x10000;
    }
    FntFlush(-1);
    VSync(3);
    if ((uVar2 & 0x840) != 0) goto LAB_8001a488;
    if ((uVar2 & 0x10) != 0) break;
    sVar6 = -1;
    if (((((uVar8 & 0x1000) == 0) && (sVar6 = 1, (uVar8 & 0x4000) == 0)) &&
        (sVar6 = -0x12, (uVar8 & 0x8000) == 0)) && (sVar6 = 0, (uVar8 & 0x2000) != 0)) {
      sVar6 = 0x12;
    }
    param_3 = param_3 + sVar6;
    unaff_s7 = uVar2;
    if (param_3 < 0) {
      param_3 = 0;
    }
    else if (iVar1 <= param_3) {
      param_3 = iVar1 + -1;
    }
  }
  param_3 = iVar1 + -1;
LAB_8001a488:
  slus_80019D34(aDStack_80b8);
  return param_2[param_3 * 2 + 1];
}

