/* MAIN.EXE 0x8005C000-0x8005E000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8005CC64 */
void func_8005CC64(int param_1,u32 param_2,u32 param_3)
{
  char cVar1;
  char *pcVar2;
  int iVar3;
  pcVar2 = (char *)P(param_1 + 6);
  (*(u32 *)0x80100000u) = 0xdef0c0de;
  iVar3 = 0;
  cVar1 = *pcVar2;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    (((u8 *)0x80100004u))[iVar3] = cVar1;
    iVar3 = iVar3 + 1;
    cVar1 = *pcVar2;
  }
  (((u8 *)0x80100004u))[iVar3] = 0;
  (*(u32 *)0x80100054u) = param_2;
  (*(u32 *)0x80100058u) = param_3;
  return;
}

/* PS1 0x8005CCBC */
void func_8005CCBC(void)
{
  return;
}

/* PS1 0x8005D258 */
void func_8005D258(char *param_1)
{
  char cVar1;
  cVar1 = *param_1;
  while (cVar1 != '\0') {
    cVar1 = toupper(*param_1);
    *param_1 = cVar1;
    param_1 = param_1 + 1;
    cVar1 = *param_1;
  }
  return;
}

/* PS1 0x8005D480 */
u32 func_8005D480(int param_1,char *param_2,u16 param_3)
{
  int iVar1;
  int iVar2;
  u32 uVar3;
  uVar3 = 0;
  if (*(int *)P(param_1 + 0x10) != 0) {
    iVar2 = 0;
    do {
      iVar1 = strncmp(param_2,(char *)P(*(int *)P(param_1 + 0xc) + iVar2 + 0x10),0x14);
      if ((iVar1 == 0) && ((param_3 & *(u16 *)P(iVar2 + *(int *)P(param_1 + 0xc))) != 0)) {
        return uVar3;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x24;
    } while (uVar3 < *(u32 *)P(param_1 + 0x10));
  }
  return 0xffffffff;
}

/* PS1 0x8005D8CC */
u32 func_8005D8CC(int param_1)
{
  u32 uVar1;
  if (param_1 == 0) {
    puts(((char *)0x80014068u /* "close:invalid handle" */));
    uVar1 = 0xffffffff;
  }
  else {
    *(u32 *)P(param_1 + 0x18) = 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* PS1 0x8005DA4C */
u32 func_8005DA4C(int param_1)
{
  u32 uVar1;
  if (param_1 == 0) {
    puts(((char *)0x800140B0u /* "cd_getsize:invalid handle" */));
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = *(u32 *)P(param_1 + 4);
  }
  return uVar1;
}

/* PS1 0x8005DAAC */
void func_8005DAAC(u_char param_1,u_char *param_2,u_char *param_3)
{
  int iVar1;
  while (iVar1 = CdControlB(param_1,param_2,param_3), iVar1 == 0) {
    VSync(0);
  }
  return;
}

/* PS1 0x8005DB0C */
u32 func_8005DB0C(int param_1)
{
  u32 uVar1;
  if (param_1 == 0) {
    puts(((char *)0x80014098u /* "cd_tell:invalid handle" */));
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = *(u32 *)P(param_1 + 0x1c);
  }
  return uVar1;
}

/* PS1 0x8005DB44 */
void func_8005DB44(u8 *param_1,int param_2,int param_3)
{
  Cd_ReadSectors(param_1,param_2,0,param_3 << 0xb);
  return;
}

/* PS1 0x8005DB68 */
void func_8005DB68(DRAWENV *param_1)
{
  int iVar1;
  u8 uVar2;
  int iVar3;
  DRAWENV DStack_90;
  DISPENV DStack_30;
  SetDispMask(1);
  DrawSync(0);
  param_1[1].tpage = (u_short)(*(int *)0x8008CE78u);
  iVar1 = (*(int *)0x8008CE7Cu);
  param_1[1].isbg = '@';
  param_1[1].r0 = '\0';
  param_1[1].g0 = '\0';
  iVar3 = (*(int *)0x8008CE7Cu);
  param_1[1].b0 = '\x01';
  (*(u8 *)P((u8 *)P((int *)0x8008CE7Cu) + 0)) = (u8)iVar1;
  (*(u8 *)P((u8 *)P((int *)0x8008CE7Cu) + 1)) = SUB41(iVar1,1);
  uVar2 = (*(u8 *)P((u8 *)P((int *)0x8008CE7Cu) + 1));
  param_1[1].dtd = (u8)(*(int *)0x8008CE7Cu);
  (*(int *)0x8008CE7Cu) = iVar3;
  param_1[1].dfe = uVar2;
  StoreImage((RECT *)P(&param_1[1].tpage),&param_1[1].dr_env.tag);
  DrawSync(0);
  GetDrawEnv(param_1);
  GetDispEnv((DISPENV *)P(param_1 + 1));
  SetDefDrawEnv(&DStack_90,0,0,0x140,0xf0);
  SetDefDispEnv(&DStack_30,0,0,0x140,0xf0);
  PutDrawEnv(&DStack_90);
  PutDispEnv(&DStack_30);
  FntLoad((*(int *)0x8008CE78u),(*(int *)0x8008CE7Cu));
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

/* PS1 0x8005DF3C */
u32 func_8005DF3C(u32 param_1)
{
  u32 uVar1;
  uVar1 = (*(u32 *)0x8008CE80u);
  (*(u32 *)0x8008CE80u) = param_1;
  return uVar1;
}

