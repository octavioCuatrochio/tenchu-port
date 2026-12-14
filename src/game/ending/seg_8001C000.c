/* ENDING.EXE 0x8001C000-0x8001E000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/ending_globals.h"

/* PS1 0x8001C024 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_8001C024(int param_1,char *param_2,u16 param_3)
{
  u8 __frame[440] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  strncpy(FRAME_ARR(char, 199, 0),param_2,199);
  pcVar3 = FRAME_ARR(char, 199, 0);
  FRAME(u8, 199) = 0;
  if (FRAME_ARR(char, 199, 0)[0] != '\0') {
    do {
      cVar1 = toupper(*pcVar3);
      *pcVar3 = cVar1;
      pcVar3 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
  }
  iVar6 = 0;
  if (FRAME_ARR(char, 199, 0)[0] != '\0') {
    pcVar3 = FRAME_ARR(char, 199, 0);
    do {
      uVar5 = 0;
      if (*pcVar3 == '\\') {
        *pcVar3 = '\0';
        if (*(int *)P(param_1 + 0x10) != 0) {
          iVar4 = 0;
          do {
            iVar2 = strncmp(FRAME_ARR(char, 199, 0),(char *)P(*(int *)P(param_1 + 0xc) + iVar4 + 0x10),0x14);
            if ((iVar2 == 0) && ((*(u16 *)P(iVar4 + *(int *)P(param_1 + 0xc)) & 2) != 0))
            goto LAB_8001c138;
            uVar5 = uVar5 + 1;
            iVar4 = iVar4 + 0x24;
          } while (uVar5 < *(u32 *)P(param_1 + 0x10));
        }
        uVar5 = 0xffffffff;
LAB_8001c138:
        if ((int)uVar5 < 0) goto LAB_8001c208;
        strcpy(FRAME_ARR(char, 200, 200),FRAME_ARR(char, 199, 0) + iVar6 + 1);
        sprintf(FRAME_ARR(char, 199, 0),((char *)0x80011F84u /* "@%d_%.195s" */),uVar5,FRAME_ARR(char, 200, 200));
        iVar6 = 0;
      }
      else {
        iVar6 = iVar6 + 1;
      }
      pcVar3 = FRAME_ARR(char, 199, 0) + iVar6;
    } while (FRAME_ARR(char, 199, 0)[iVar6] != '\0');
  }
  uVar5 = 0;
  if (*(int *)P(param_1 + 0x10) != 0) {
    iVar6 = 0;
    do {
      iVar4 = strncmp(FRAME_ARR(char, 199, 0),(char *)P(*(int *)P(param_1 + 0xc) + iVar6 + 0x10),0x14);
      if ((iVar4 == 0) && ((param_3 & *(u16 *)P(iVar6 + *(int *)P(param_1 + 0xc))) != 0))
      goto LAB_8001c200;
      uVar5 = uVar5 + 1;
      iVar6 = iVar6 + 0x24;
    } while (uVar5 < *(u32 *)P(param_1 + 0x10));
  }
  uVar5 = 0xffffffff;
LAB_8001c200:
  if ((int)uVar5 < 0) {
LAB_8001c208:
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)P(param_1 + 0xc) + uVar5 * 0x24;
  }
  return iVar6;
}

/* PS1 0x8001C258 */
void ending_8001C258(void)
{
  int iVar1;
  int iVar2;
  iVar2 = 9;
  iVar1 = -0x7ff7b328;
  do {
    *(u32 *)P(iVar1 + 0x18) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + -0x20;
  } while (-1 < iVar2);
  return;
}

/* PS1 0x8001C280 */
void ending_8001C280(u_char param_1,u_char *param_2,u_char *param_3)
{
  int iVar1;
  while (iVar1 = CdControlB(param_1,param_2,param_3), iVar1 == 0) {
    VSync(0);
  }
  return;
}

/* PS1 0x8001C718 */
void ending_8001C718(u8 *param_1,int param_2,int param_3)
{
  ending_8001C53C(param_1,param_2,0,param_3 << 0xb);
  return;
}

/* PS1 0x8001C7E4 */
u32 ending_8001C7E4(void)
{
  return 0;
}

/* PS1 0x8001C7EC */
u32 ending_8001C7EC(u32 param_1)
{
  u32 uVar1;
  uVar1 = (*(u32 *)0x80046A68u);
  (*(u32 *)0x80046A68u) = param_1;
  return uVar1;
}

/* PS1 0x8001C800 */
void ending_8001C800(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  FntOpen(param_1,param_2,param_3,param_4,param_5,param_6);
  (*(int *)0x80046A48u) = param_1;
  (*(int *)0x80046A4Cu) = param_2;
  (*(int *)0x80046A50u) = param_3;
  (*(int *)0x80046A54u) = param_4;
  (*(int *)0x80046A58u) = param_5;
  (*(int *)0x80046A5Cu) = param_6;
  return;
}

/* PS1 0x8001C88C */
void ending_8001C88C(int param_1,int param_2)
{
  FntLoad(param_1,param_2);
  (*(int *)0x80046A60u) = param_1;
  (*(int *)0x80046A64u) = param_2;
  return;
}

/* PS1 0x8001C8D0 */
void ending_8001C8D0(DRAWENV *param_1)
{
  int iVar1;
  u8 uVar2;
  int iVar3;
  DRAWENV DStack_90;
  DISPENV DStack_30;
  SetDispMask(1);
  DrawSync(0);
  param_1[1].tpage = (u_short)(*(int *)0x80046A60u);
  iVar1 = (*(int *)0x80046A64u);
  param_1[1].isbg = '@';
  param_1[1].r0 = '\0';
  param_1[1].g0 = '\0';
  iVar3 = (*(int *)0x80046A64u);
  param_1[1].b0 = '\x01';
  (*(u8 *)P((u8 *)P((int *)0x80046A64u) + 0)) = (u8)iVar1;
  (*(u8 *)P((u8 *)P((int *)0x80046A64u) + 1)) = SUB41(iVar1,1);
  uVar2 = (*(u8 *)P((u8 *)P((int *)0x80046A64u) + 1));
  param_1[1].dtd = (u8)(*(int *)0x80046A64u);
  (*(int *)0x80046A64u) = iVar3;
  param_1[1].dfe = uVar2;
  StoreImage((RECT *)P(&param_1[1].tpage),&param_1[1].dr_env.tag);
  DrawSync(0);
  GetDrawEnv(param_1);
  GetDispEnv((DISPENV *)P(param_1 + 1));
  SetDefDrawEnv(&DStack_90,0,0,0x140,0xf0);
  SetDefDispEnv(&DStack_30,0,0,0x140,0xf0);
  PutDrawEnv(&DStack_90);
  PutDispEnv(&DStack_30);
  FntLoad((*(int *)0x80046A60u),(*(int *)0x80046A64u));
  FntOpen(0x20,0x20,0x100,0xb0,0,0x200);
  *(u8 *)P((int)param_1[0x165].dr_env.code + 0xf) = 5;
                    /* Possible PsyQ macro: setPolyF4() */
  *(u8 *)P((int)param_1[0x165].dr_env.code + 0x13) = 0x28;
  *(u16 *)P(param_1[0x165].dr_env.code + 5) = 0x20;
  *(u16 *)P((int)param_1[0x165].dr_env.code + 0x16) = 0x20;
  *(u16 *)P((int)param_1[0x165].dr_env.code + 0x1a) = 0x20;
  *(u16 *)P(param_1[0x165].dr_env.code + 7) = 0x20;
  *(u16 *)P((int)param_1[0x165].dr_env.code + 0x1e) = 0xd0;
  *(u16 *)P((int)param_1[0x165].dr_env.code + 0x22) = 0xd0;
  *(u8 *)P(param_1[0x165].dr_env.code + 4) = 1;
  *(u8 *)P((int)param_1[0x165].dr_env.code + 0x11) = 1;
  *(u16 *)P(param_1[0x165].dr_env.code + 6) = 0x120;
  *(u16 *)P(param_1[0x165].dr_env.code + 8) = 0x120;
  *(u8 *)P((int)param_1[0x165].dr_env.code + 0x12) = 100;
  return;
}

/* PS1 0x8001CA38 */
void ending_8001CA38(DRAWENV *param_1)
{
  FntLoad((*(int *)0x80046A60u),(*(int *)0x80046A64u));
  FntOpen((*(int *)0x80046A48u),(*(int *)0x80046A4Cu),(*(int *)0x80046A50u),(*(int *)0x80046A54u),(*(int *)0x80046A58u),(*(int *)0x80046A5Cu));
  LoadImage((RECT *)P(&param_1[1].tpage),&param_1[1].dr_env.tag);
  DrawSync(0);
  PutDrawEnv(param_1);
  PutDispEnv((DISPENV *)P(param_1 + 1));
  return;
}

/* PS1 0x8001CD3C */
/*CHECK 7 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_8001CD3C(u32 *param_1,char *param_2,u32 param_3,char *param_4)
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

/* PS1 0x8001CE3C */
void ending_8001CE3C(char *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  int iVar1;
  u32 uStackX_4;
  u32 uStackX_8;
  u32 uStackX_c;
  uStackX_4 = param_2;
  uStackX_8 = param_3;
  uStackX_c = param_4;
  iVar1 = ending_8001CD3C(&uStackX_4,((char *)P(P(*(u32 *)0x8004F180u))),(int)((u32 *)0x80085CF8u) - (int)((char *)P(P(*(u32 *)0x8004F180u))),param_1);
  *(u32 *)0x8004F180u /*=A()*/ = ((char *)P(P(*(u32 *)0x8004F180u))) + iVar1;
  return;
}

/* PS1 0x8001CE94 */
void ending_8001CE94(u32 param_1,u32 param_2,u32 param_3,u32 param_4)
{
  (*(u8 *)0x80084CF8u) = 0x25;
  (*(u8 *)0x80084CF9u) = 0x23;
  ending_8001CACC((char *)P(0x80084cf8),param_2,param_3,param_4);
  (*(u32 *)0x8004F180u) = 0x80084cfa;
  return;
}

/* PS1 0x8001CEDC */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_8001CEDC(int param_1,int *param_2,int param_3)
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
    iVar1 = PSX_CALL(int, (), (((u8 *)P(P(*(u32 *)0x8004F178u)))))(0);
  } while (iVar1 != 0);
  iVar1 = 0;
  if (*param_2 != 0) {
    piVar5 = param_2;
    do {
      piVar5 = piVar5 + 2;
      iVar1 = iVar1 + 1;
    } while (*piVar5 != 0);
  }
  ending_8001C8D0(aDStack_80b8);
  while( true ) {
    DrawPrim(FRAME_ARR(u8, 24, 0));
    uVar2 = PSX_CALL(int, (), (((u8 *)P(P(*(u32 *)0x8004F178u)))))(0);
    uVar8 = ~unaff_s7 & uVar2;
    iVar3 = (param_3 / 0x12) * 0x12;
    iVar7 = iVar3 + 0x12;
    if (iVar1 < iVar3 + 0x12) {
      iVar7 = iVar1;
    }
    /* (*(u8 *)0x8003D1BCu)(...): debug text, arguments not recovered */
    if (1 < iVar1 / 0x12 + 1) {
      /* (*(u8 *)0x8003D1BCu)(...): debug text, arguments not recovered */
    }
    /* (*(u8 *)0x8003D1BCu)(...): debug text, arguments not recovered */
    iVar4 = (param_3 / 0x12) * 0x120000;
    while (iVar4 >> 0x10 < iVar7) {
      /* (*(u8 *)0x8003D1BCu)(...): debug text, arguments not recovered */
      /* (*(u8 *)0x8003D1BCu)(...): debug text, arguments not recovered */
      /* (*(u8 *)0x8003D1BCu)(...): debug text, arguments not recovered */
      iVar3 = iVar3 + 1;
      iVar4 = iVar3 * 0x10000;
    }
    FntFlush(-1);
    VSync(3);
    if ((uVar2 & 0x840) != 0) goto LAB_8001d18c;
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
LAB_8001d18c:
  ending_8001CA38(aDStack_80b8);
  return param_2[param_3 * 2 + 1];
}

