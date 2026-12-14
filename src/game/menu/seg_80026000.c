/* MENU.EXE 0x80026000-0x80028000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x8002604C */
void menu_8002604C(char *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  int iVar1;
  u32 uStackX_4;
  u32 uStackX_8;
  u32 uStackX_c;
  uStackX_4 = param_2;
  uStackX_8 = param_3;
  uStackX_c = param_4;
  iVar1 = menu_80025F4C(&uStackX_4,((char *)P(P(*(u32 *)0x800597F4u))),(int)((u32 *)0x800939C0u) - (int)((char *)P(P(*(u32 *)0x800597F4u))),param_1);
  *(u32 *)0x800597F4u /*=A()*/ = ((char *)P(P(*(u32 *)0x800597F4u))) + iVar1;
  return;
}

/* PS1 0x800260A4 */
void menu_800260A4(u32 param_1,u32 param_2,u32 param_3,u32 param_4)
{
  (*(u8 *)0x800929C0u) = 0x25;
  (*(u8 *)0x800929C1u) = 0x23;
  menu_80025CDC((char *)P(0x800929c0),param_2,param_3,param_4);
  (*(u32 *)0x800597F4u) = 0x800929c2;
  return;
}

/* PS1 0x800260EC */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_800260EC(int param_1,int *param_2,int param_3)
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
    iVar1 = PSX_CALL(int, (), (((u8 *)P(P(*(u32 *)0x800597ECu)))))(0);
  } while (iVar1 != 0);
  iVar1 = 0;
  if (*param_2 != 0) {
    piVar5 = param_2;
    do {
      piVar5 = piVar5 + 2;
      iVar1 = iVar1 + 1;
    } while (*piVar5 != 0);
  }
  menu_80025AE0(aDStack_80b8);
  while( true ) {
    DrawPrim(FRAME_ARR(u8, 24, 0));
    uVar2 = PSX_CALL(int, (), (((u8 *)P(P(*(u32 *)0x800597ECu)))))(0);
    uVar8 = ~unaff_s7 & uVar2;
    iVar3 = (param_3 / 0x12) * 0x12;
    iVar7 = iVar3 + 0x12;
    if (iVar1 < iVar3 + 0x12) {
      iVar7 = iVar1;
    }
    /* (*(u8 *)0x8004566Cu)(...): debug text, arguments not recovered */
    if (1 < iVar1 / 0x12 + 1) {
      /* (*(u8 *)0x8004566Cu)(...): debug text, arguments not recovered */
    }
    /* (*(u8 *)0x8004566Cu)(...): debug text, arguments not recovered */
    iVar4 = (param_3 / 0x12) * 0x120000;
    while (iVar4 >> 0x10 < iVar7) {
      /* (*(u8 *)0x8004566Cu)(...): debug text, arguments not recovered */
      /* (*(u8 *)0x8004566Cu)(...): debug text, arguments not recovered */
      /* (*(u8 *)0x8004566Cu)(...): debug text, arguments not recovered */
      iVar3 = iVar3 + 1;
      iVar4 = iVar3 * 0x10000;
    }
    FntFlush(-1);
    VSync(3);
    if ((uVar2 & 0x840) != 0) goto LAB_8002639c;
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
LAB_8002639c:
  menu_80025C48(aDStack_80b8);
  return param_2[param_3 * 2 + 1];
}

