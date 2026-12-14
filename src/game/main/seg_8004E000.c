/* MAIN.EXE 0x8004E000-0x80050000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8004E11C */
void func_8004E11C(u32 param_1)
{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u8 *pbVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 uVar6;
  u8 *pbVar7;
  char *pcVar8;
  CdlLOC local_30 [2];
  CdlLOC local_28 [2];
  memset(&local_30[0].minute,'\0',4);
  uVar5 = 4;
  memset(&local_28[0].minute,'\0',4);
  if (((*(u8 *)0x80010048u) & 8) == 0) {
    pbVar7 = ((u8 *)0x80012A58u);
    bVar1 = (*(u8 *)0x80012A58u);
    while (bVar1 != 0xff) {
      if (param_1 == *pbVar7) goto LAB_8004e250;
      pbVar7 = pbVar7 + 6;
      bVar1 = *pbVar7;
    }
LAB_8004e24c:
    pbVar7 = (u8 *)P(0x0);
  }
  else {
    pbVar4 = (u8 *)P((char *)0x80012C58u);
    pbVar7 = (u8 *)P(0x0);
    if ((*(char *)0x80012C58u) != -1) {
      do {
        pbVar7 = pbVar4;
        if (param_1 == *pbVar4) goto LAB_8004e1b8;
        pbVar7 = pbVar4 + 6;
        pbVar4 = pbVar4 + 6;
      } while (*pbVar7 != 0xff);
      pbVar7 = (u8 *)P(0x0);
    }
LAB_8004e1b8:
    pcVar8 = ((u8 *)P(P(*(u32 *)0x80095934u)));
    if (pbVar7 != (u8 *)P(0x0)) goto LAB_8004e278;
    pbVar7 = ((u8 *)0x80012A58u);
    if ((*(u8 *)0x80012A58u) == 0xff) goto LAB_8004e24c;
    do {
      if (param_1 == *pbVar7) goto LAB_8004e250;
      pbVar4 = pbVar7 + 6;
      pbVar7 = pbVar7 + 6;
    } while (*pbVar4 != 0xff);
    pbVar7 = (u8 *)P(0x0);
  }
LAB_8004e250:
  pcVar8 = ((u8 *)P(P(*(u32 *)0x80095930u)));
  if (pbVar7 == (u8 *)P(0x0)) {
    AdtPrintf(((char *)0x80012DC4u /* "bad voice no %d" */),param_1,uVar5,in_a3);
    func_8004EBE8();
    return;
  }
LAB_8004e278:
  uVar6 = (u32)(*(u8 *)0x8001005Bu) + (*(u8 *)0x8001005Bu) / 5;
  if (0x7e < uVar6) {
    uVar6 = 0x7f;
  }
  SsSetMVol(0x7f,0x7f);
  func_8004ECDC((char)uVar6,(char)uVar6);
  bVar1 = pbVar7[2];
  bVar2 = pbVar7[3];
  memset(&local_30[0].minute,'\0',4);
  local_30[0].minute = bVar1;
  local_30[0].second = bVar2;
  iVar3 = CdPosToInt(local_30);
  CdIntToPos(iVar3 * 2 + 0x96,local_30);
  bVar1 = pbVar7[4];
  bVar2 = pbVar7[5];
  memset(&local_28[0].minute,'\0',4);
  local_28[0].minute = bVar1;
  local_28[0].second = bVar2;
  iVar3 = CdPosToInt(local_28);
  CdIntToPos(iVar3 * 2 + 0x96,local_28);
  iVar3 = func_8004EA84(pcVar8,local_30,local_28,pbVar7[1],0);
  if (iVar3 == 0) {
    AdtPrintf(((char *)0x80012DD4u /* "playvoice fail %s  chan %d  id %d" */),pcVar8,(u32)pbVar7[1],param_1);
  }
  return;
}

/* PS1 0x8004E38C */
u32 func_8004E38C(short *param_1,int param_2)
{
  u32 uVar1;
  short *psVar2;
  int in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_1[1] == 0) {
    in_a2 = 0;
    if (0 < *param_1) {
      psVar2 = param_1;
      do {
        in_a2 = in_a2 + 1;
        *(int *)P(psVar2 + 2) = (int)param_1 + *(int *)P(psVar2 + 2) + 4;
        psVar2 = psVar2 + 2;
      } while (in_a2 < *param_1);
    }
    param_1[1] = 1;
  }
  if ((param_2 < 0) || (*param_1 <= param_2)) {
    AdtPrintf(((char *)0x800127F8u /* "bad archive index %d" */),param_2,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    uVar1 = *(u32 *)P(param_1 + param_2 * 2 + 2);
  }
  return uVar1;
}

/* PS1 0x8004E430 */
u8 * func_8004E430(u32 param_1)
{
  u32 *puVar1;
  int iVar2;
  u8 *puVar3;
  GsIMAGE *in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar4;
  GsIMAGE *pGVar5;
  if ((*(char *)0x80095928u) == '\0') {
    puVar1 = func_80018640(((char *)0x800127B4u /* "K:\\WORK\\CDIMAGE\\IMAGE\\images.arc" */));
    if ((short)*puVar1 < 0x3e) {
      AdtPrintf(((char *)0x800127D8u /* "bad image file" */),in_a1,in_a2,in_a3);
    }
    iVar4 = 0;
    pGVar5 = (GsIMAGE *)P((u8 *)0x800C01E0u);
    do {
      iVar2 = func_8004E38C((short *)P(puVar1),iVar4);
      in_a1 = pGVar5;
      func_800180F8(iVar2,pGVar5);
      func_80017F34(iVar2);
      iVar4 = iVar4 + 1;
      pGVar5 = pGVar5 + 1;
    } while (iVar4 < 0x3e);
    Mem_Free(P((int)puVar1));
    (*(char *)0x80095928u) = '\x01';
  }
  if (param_1 < 0x3e) {
    puVar3 = ((u8 *)0x800C01E0u) + param_1 * 0x1c;
  }
  else {
    AdtPrintf(((char *)0x800127E8u /* "bad image index" */),in_a1,in_a2,in_a3);
    puVar3 = ((u8 *)0x800C01E0u);
  }
  return puVar3;
}

/* PS1 0x8004E530 */
u32 func_8004E530(int param_1)
{
  u32 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  int iVar4;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (((u32 *)P(P(*(u32 *)0x8009592Cu))) == (u32 *)P(0x0)) {
    *(u32 *)0x8009592Cu /*=A()*/ = func_80018640(((char *)0x80012810u /* "K:\\WORK\\CDIMAGE\\IMAGE\\models.arc" */));
  }
  puVar1 = ((u32 *)P(P(*(u32 *)0x8009592Cu)));
  if (*(short *)P((int)((u32 *)P(P(*(u32 *)0x8009592Cu))) + 2) == 0) {
    iVar4 = 0;
    if (0 < (short)*D_8009592C) {
      puVar3 = ((u32 *)P(P(*(u32 *)0x8009592Cu)));
      do {
        iVar4 = iVar4 + 1;
        puVar3[1] = (int)puVar1 + puVar3[1] + 4;
        puVar3 = puVar3 + 1;
      } while (iVar4 < (short)*puVar1);
    }
    *(short *)P((int)puVar1 + 2) = 1;
  }
  if ((param_1 < 0) || ((short)*puVar1 <= param_1)) {
    AdtPrintf(((char *)0x800127F8u /* "bad archive index %d" */),param_1,in_a2,in_a3);
    uVar2 = 0;
  }
  else {
    uVar2 = puVar1[param_1 + 1];
  }
  return uVar2;
}

/* PS1 0x8004E600 */
void func_8004E600(void)
{
  u32 *puVar1;
  int iVar2;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar3;
  GsIMAGE *pGVar4;
  puVar1 = func_80018640(((char *)0x800127B4u /* "K:\\WORK\\CDIMAGE\\IMAGE\\images.arc" */));
  if ((short)*puVar1 < 0x3e) {
    AdtPrintf(((char *)0x800127D8u /* "bad image file" */),in_a1,in_a2,in_a3);
  }
  iVar3 = 0;
  pGVar4 = (GsIMAGE *)P((u8 *)0x800C01E0u);
  do {
    iVar2 = func_8004E38C((short *)P(puVar1),iVar3);
    func_800180F8(iVar2,pGVar4);
    func_80017F34(iVar2);
    iVar3 = iVar3 + 1;
    pGVar4 = pGVar4 + 1;
  } while (iVar3 < 0x3e);
  Mem_Free(P((int)puVar1));
  return;
}

/* PS1 0x8004E6AC */
int func_8004E6AC(int param_1)
{
  int iVar1;
  int iVar2;
  GsIMAGE GStack_28;
  func_800180F8(param_1,&GStack_28);
  iVar1 = func_800173D4((u16 *)P(&GStack_28),0x140,0xf0);
  *(u16 *)P(iVar1 + 0x40) = 100;
  func_80017F34(param_1);
  iVar2 = 0;
  if (0 < (int)((u32)*(u16 *)P(iVar1 + 0x26) * (u32)*(u16 *)P(iVar1 + 0x28))) {
    do {
      *(short *)P(iVar2 * 2 + *(int *)P(iVar1 + 0x3c)) = (short)iVar2;
      iVar2 = iVar2 + 1;
    } while (iVar2 < (int)((u32)*(u16 *)P(iVar1 + 0x26) * (u32)*(u16 *)P(iVar1 + 0x28)));
  }
  return iVar1;
}

/* PS1 0x8004E74C */
void func_8004E74C(u32 param_1)
{
  if ((int)param_1 < 100) {
    func_8004E11C(param_1);
  }
  else {
    func_8004DFBC(param_1 - 100,1);
  }
  return;
}

/* PS1 0x8004E788 */
void func_8004E788(void)
{
  SsSetMVol(0x7f,0x7f);
  func_8004ECDC((*(u8 *)0x8001005Au),(*(u8 *)0x8001005Au));
  return;
}

/* PS1 0x8004E7BC */
void func_8004E7BC(int param_1)
{
  char *pcVar1;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_1 == 0x11) {
    pcVar1 = ((char *)0x80012850u /* "cdrom:\\TENCHU\\MAIN.EXE;1" */);
LAB_8004e820:
    func_80018A78((int)pcVar1,((u8 *)0x801FFFF0u),0);
  }
  else {
    if (param_1 < 0x12) {
      if (param_1 == 0x10) {
        pcVar1 = ((char *)0x80012834u /* "cdrom:\\TENCHU\\MENU.EXE;1" */);
        goto LAB_8004e820;
      }
    }
    else if (param_1 == 0x12) {
      pcVar1 = ((char *)0x8001286Cu /* "cdrom:\\TENCHU\\ENDING.EXE;1" */);
      goto LAB_8004e820;
    }
    AdtPrintf(((char *)0x80012888u /* "bad process id %x" */),param_1,in_a2,in_a3);
    func_8004E7BC(0x10);
  }
  return;
}

/* PS1 0x8004E858 */
u8 * func_8004E858(u8 *param_1,u32 param_2)
{
  u8 bVar1;
  bVar1 = *param_1;
  while( true ) {
    if (bVar1 == 0xff) {
      return (u8 *)P(0x0);
    }
    if (param_2 == *param_1) break;
    param_1 = param_1 + 6;
    bVar1 = *param_1;
  }
  return param_1;
}

/* PS1 0x8004E89C */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004E89C(void)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  if ((*(char *)0x8008C984u) == '\x1b') {
    CdIntToPos((*(int *)0x8008C970u),(CdlLOC *)P(FRAME_ARR(u8, 11, 5) + 3));
    if ((((*(u8 *)0x8008C983u) & 1) == 0) ||
       (iVar1 = CdControl('\x1b',(u_char *)P(FRAME_ARR(u8, 11, 5) + 3),(u_char *)P(0x0)), iVar1 != 0)) {
      (*(char *)0x8008C984u) = 0;
      SsSetSerialAttr('\0','\0','\x01');
      SsSetSerialVol('\0',(u16)(*(u8 *)0x8008C981u),(u16)(*(u8 *)0x8008C982u));
      return;
    }
    return;
  }
  if ((*(short *)0x8008C97Eu) < 10) {
    (*(short *)0x8008C97Eu) = (*(short *)0x8008C97Eu) + 1;
    return;
  }
  (*(short *)0x8008C97Eu) = 0;
  iVar1 = CdSync(1,FRAME_ARR(u8, 5, 0));
  iVar2 = CdLastCom();
  if (iVar1 == 2) {
    if (iVar2 == 9) {
      return;
    }
    if (iVar2 == 0x11) {
      (*(int *)0x8008C974u) = CdPosToInt((CdlLOC *)P(FRAME_ARR(u8, 11, 5)));
      if ((((*(u8 *)0x8008C980u) & 0x20) != 0) &&
         (((*(int *)0x8008C978u) < (*(int *)0x8008C974u) || ((*(int *)0x8008C974u) < (*(int *)0x8008C970u) + -300)))) {
        if ((*(short *)0x8008C97Cu) != 1) {
          SsSetSerialAttr('\0','\0','\x01');
          SsSetSerialVol('\0',0,0);
          func_8005DAAC('\t',(u_char *)P(0x0),(u_char *)P(0x0));
          (*(u8 *)0x8008C980u) = 0;
          return;
        }
        goto LAB_8004e9f4;
      }
      CdControl('\x01',(u_char *)P(0x0),FRAME_ARR(u8, 5, 0));
      (*(u8 *)0x8008C980u) = FRAME_ARR(u8, 5, 0)[0];
    }
    CdControlF('\x11',(u_char *)P(0x0));
  }
  else {
    if (iVar1 != 5) {
      return;
    }
LAB_8004e9f4:
    (*(char *)0x8008C984u) = '\x1b';
    (*(short *)0x8008C97Eu) = 0;
    (*(u8 *)0x8008C980u) = 0;
  }
  return;
}

/* PS1 0x8004EA84 */
u32
func_8004EA84(char *param_1,CdlLOC *param_2,CdlLOC *param_3,u8 param_4,u16 param_5)
{
  CdlFILE *pCVar1;
  int iVar2;
  CdlFILE CStack_48;
  u_char local_30;
  u8 local_2f;
  u_char local_28 [8];
  if (((*(u8 *)0x8008C983u) & 1) != 0) {
    func_8004EBE8();
    pCVar1 = CdSearchFile(&CStack_48,param_1);
    if (pCVar1 != (CdlFILE *)P(0x0)) {
      (*(u16 *)0x8008C97Cu) = param_5;
      iVar2 = CdPosToInt(&CStack_48.pos);
      (*(int *)0x8008C970u) = iVar2 + 0x96;
      if (param_3 == (CdlLOC *)P(0x0)) {
        (*(int *)0x8008C978u) = (*(int *)0x8008C970u) + (CStack_48.size >> 0xb);
      }
      else {
        iVar2 = CdPosToInt(param_3);
        (*(int *)0x8008C978u) = (*(int *)0x8008C970u) + iVar2;
      }
      if (param_2 != (CdlLOC *)P(0x0)) {
        iVar2 = CdPosToInt(param_2);
        (*(int *)0x8008C970u) = (*(int *)0x8008C970u) + iVar2;
      }
      local_28[0] = 0xc9;
      func_8005DAAC('\x0e',local_28,(u_char *)P(0x0));
      VSync(3);
      (*(u8 *)0x8008C984u) = 0x1b;
      (*(u16 *)0x8008C97Eu) = 0;
      (*(u8 *)0x8008C980u) = 0;
      local_30 = '\x01';
      local_2f = param_4;
      func_8005DAAC('\r',&local_30,(u_char *)P(0x0));
      VSyncCallback(PSX_CB(ADDR_func_8004E89C));
      return 1;
    }
  }
  return 0;
}

/* PS1 0x8004EBE8 */
void func_8004EBE8(void)
{
  if (((*(u8 *)0x8008C983u) & 1) != 0) {
    SsSetSerialAttr('\0','\0','\x01');
    SsSetSerialVol('\0',0,0);
    VSyncCallback(NULL);
    func_8005DAAC('\t',(u_char *)P(0x0),(u_char *)P(0x0));
    CdFlush();
    (*(u32 *)0x8008C974u) = 0xfffffffe;
    (*(u8 *)0x8008C980u) = 0;
  }
  return;
}

/* PS1 0x8004EC68 */
int func_8004EC68(void)
{
  u8 bVar1;
  int iVar2;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  iVar2 = 1;
  if (((*(u8 *)0x8008C983u) & 1) != 0) {
    bVar1 = func_8004ECCC();
    if (CONCAT31(extraout_var,bVar1) == 0) {
      iVar2 = -1;
    }
    else {
      iVar2 = (*(int *)0x8008C974u) - (*(int *)0x8008C970u);
    }
  }
  return iVar2;
}

/* PS1 0x8004ECCC */
u8 func_8004ECCC(void)
{
  return (*(u8 *)0x8008C980u) & 0x20;
}

/* PS1 0x8004ECDC */
void func_8004ECDC(u8 param_1,u8 param_2)
{
  (*(u8 *)0x8008C981u) = param_1;
  (*(u8 *)0x8008C982u) = param_2;
  return;
}

/* PS1 0x8004ECF0 */
void func_8004ECF0(int param_1)
{
  u16 uVar1;
  u16 uVar2;
  if (param_1 == 0) {
    SsSetSerialAttr('\0','\0','\x01');
    uVar1 = 0;
    uVar2 = 0;
  }
  else {
    SsSetSerialAttr('\0','\0','\x01');
    uVar1 = (u16)(*(u8 *)0x8008C981u);
    uVar2 = (u16)(*(u8 *)0x8008C982u);
  }
  SsSetSerialVol('\0',uVar1,uVar2);
  return;
}

/* PS1 0x8004ED58 */
int func_8004ED58(int *param_1,u16 param_2)
{
  s32 lVar1;
  int iVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  piVar6 = ((int *)P(*(u32 *)P((*(int *)0x8009590Cu) + 0x38)));
  if ((param_1 == (int *)P(0x0)) || (param_1 == piVar6)) {
    uVar4 = 0x7f;
    if (param_2 == 0x12) {
      uVar4 = 0x3f;
    }
  }
  else {
    iVar7 = *param_1 - *piVar6;
    iVar3 = param_1[2] - piVar6[2];
    lVar1 = SquareRoot0(iVar7 * iVar7 + iVar3 * iVar3);
    if (17999 < lVar1) {
      return -1;
    }
    iVar2 = param_1[1] - piVar6[1];
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (9999 < iVar2) {
      return -1;
    }
    if ((lVar1 < 2000) && (iVar5 = 0, iVar2 < 2000)) {
      uVar4 = 0x7f;
    }
    else {
      uVar4 = ((0x7f - (lVar1 << 7) / 18000) * (10000 - iVar2)) / 10000;
      lVar1 = ratan2(-iVar7,-iVar3);
      iVar5 = lVar1 - *(short *)P(*(int *)P((*(int *)0x8009590Cu) + 0x3c) + 2);
      if ((*(int *)0x80088048u) == 1) {
        iVar5 = iVar5 - (*(short *)0x8008804Eu);
      }
      if (iVar5 < 0x801) {
        if (iVar5 < -0x7ff) {
          iVar5 = iVar5 + 0x1000;
        }
      }
      else {
        iVar5 = 0x1000 - iVar5;
      }
    }
    uVar4 = iVar5 << 8 | uVar4;
  }
  iVar3 = func_80018194(((short *)P(P(*(u32 *)0x80095938u))),param_2,uVar4);
  return (int)(short)iVar3;
}

/* PS1 0x8004EF58 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004EF58(short param_1,short param_2)
{
  u8 __frame[120] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 param4;
  u32 *puVar1;
  if (((u32 *)P(P(*(u32 *)0x80095938u))) != (u32 *)P(0x0)) {
    func_800183D0((short *)P((u32 *)P(P(*(u32 *)0x80095938u))));
  }
  *(u32 *)0x80095938u /*=A()*/ = (u32 *)P(0x0);
  if (-1 < param_2) {
    param4 = 'A';
    if (param_1 == 0) {
      param4 = 'R';
    }
    sprintf(FRAME_ARR(char, 104, 0),((char *)0x80012DF8u /* "%sSTAGE%d%c.VAB" */),((char *)0x80012E08u /* "K:\\WORK\\CDIMAGE\\SOUND\\" */),(int)param_2,param4);
    puVar1 = func_80018640(FRAME_ARR(char, 104, 0));
    *(u32 *)0x80095938u /*=A()*/ = func_80018318(puVar1);
  }
  return;
}

/* PS1 0x8004EFE4 */
int func_8004EFE4(int param_1,u16 param_2)
{
  int iVar1;
  int *piVar2;
  if ((param_2 & 0xf0) == 0) {
    if (5 < (short)param_2) {
      if ((*(short *)0x8009593Cu) != 0) {
        return -1;
      }
      if ((*(u16 *)P(param_1 + 4) & 0x80) != 0) {
        return -1;
      }
    }
    piVar2 = ((int *)P(*(u32 *)P(param_1 + 0x38)));
    param_2 = param_2 | *(u16 *)P(param_1 + 0xac);
  }
  else {
    piVar2 = ((int *)P(*(u32 *)P(param_1 + 0x38)));
  }
  iVar1 = func_8004ED58(piVar2,param_2);
  return (int)(short)iVar1;
}

/* PS1 0x8004F06C */
u32 func_8004F06C(short param_1)
{
  short *psVar1;
  u16 uVar2;
  int bVar3;
  int iVar4;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 uVar5;
  u16 *puVar6;
  u32 uVar7;
  int *piVar8;
  int iVar9;
  *(u32 *)0x80095944u /*=A()*/ = ((short *)P(P(*(u32 *)0x80095940u)));
  if ((*((short *)P(P(*(u32 *)0x80095940u)))) != -1) {
    do {
      if (((*((short *)P(P(*(u32 *)0x80095944u)))) == 0) && (((short *)P(P(*(u32 *)0x80095944u)))[1] == param_1)) break;
      psVar1 = ((short *)P(P(*(u32 *)0x80095944u))) + 6;
      *(u32 *)0x80095944u /*=A()*/ = ((short *)P(P(*(u32 *)0x80095944u))) + 6;
    } while (*psVar1 != -1);
    if ((*((short *)P(P(*(u32 *)0x80095944u)))) != -1) {
      memset((u8 *)P((u32 *)0x800C0900u),'\0',0x28);
      uVar2 = ((short *)P(P(*(u32 *)0x80095944u)))[5];
      iVar9 = 0;
      (*(int *)0x8009594Cu) = (*(int *)0x8009590Cu);
      *(u32 *)0x80095944u /*=A()*/ = ((short *)P(P(*(u32 *)0x80095944u))) + 6;
      (*(u8 *)0x800C08A8u) = 0;
      if (0 < (*(short *)0x800953CCu)) {
        iVar4 = 0;
        do {
          piVar8 = (int *)P((int)((u32 *)0x800BC410u) + (iVar4 >> 0xe));
          iVar4 = *piVar8;
          if ((*(short *)P(iVar4 + 2) != 0x11) && ((*(u16 *)P(iVar4 + 4) & 0x80) == 0)) {
            func_80026BB0(iVar4,3);
            func_80026AEC(*piVar8);
            *(u16 *)P(*piVar8 + 0x10) = 0;
          }
          iVar9 = iVar9 + 1;
          iVar4 = iVar9 * 0x10000;
        } while (iVar9 * 0x10000 >> 0x10 < (int)(*(short *)0x800953CCu));
      }
      (*(u16 *)0x80095954u) = 0;
      bVar3 = func_8004F3E0();
      if ((CONCAT31(extraout_var,bVar3) & 0xffff) != 0) {
        if ((*(short *)0x80095668u) != -1) {
          (*(short *)0x80095668u) = 1;
        }
        (*(u16 *)0x800953B8u) = 1;
        *(u32 *)P((*(int *)0x8009590Cu) + 0x74) = 0;
        func_8001AA94(0,0,0,0);
        func_8001AA34(0,0,0);
        func_8001A3D4();
        if (0 < (short)uVar2) {
          func_8004E74C((int)(short)uVar2);
          do {
            if ((*(char *)0x8008C980u) == '\0') break;
            iVar9 = func_8004EC68();
          } while (iVar9 < 1);
        }
        (*(u16 *)0x80095948u) = 0;
        (*(u16 *)0x8009593Cu) = 1;
        do {
          uVar5 = func_8004FB3C();
        } while ((uVar5 & 0xffff) != 0);
        (*(u16 *)0x8009593Cu) = 0;
        if ((*(short *)0x80095668u) != -1) {
          (*(short *)0x80095668u) = 0;
        }
        (*(u16 *)0x800953B8u) = 0;
        func_80030D0C(0);
        iVar4 = 0;
        iVar9 = 0;
        do {
          puVar6 = ((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar9 >> 0xd))));
          if ((puVar6 != (u16 *)P(0x0)) && (puVar6[1] != 0x11)) {
            uVar7 = 0x501;
            if (((puVar6[2] & 0x40) == 0) && (uVar7 = 0, (*puVar6 & 0xf0) == 0x80)) {
              uVar7 = 0x80e;
            }
            func_80026A3C((int)puVar6,uVar7,1);
          }
          iVar4 = iVar4 + 1;
          iVar9 = iVar4 * 0x10000;
        } while (iVar4 * 0x10000 >> 0x10 < 5);
        if (0 < (int)((u32)uVar2 << 0x10)) {
          VSync(0x3c);
        }
        func_8004EBE8();
        func_8001AA94(0,0,0,0);
        func_8001AA34(0,0,0);
        func_8001A3D4();
        func_8001A3D4();
        return 1;
      }
    }
  }
  return 0;
}

/* PS1 0x8004F3E0 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_8004F3E0(void)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 uVar4;
  short *psVar5;
  short *psVar6;
  short sVar7;
  int iVar8;
  u32 *puVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  sVar7 = (*((short *)P(P(*(u32 *)0x80095944u))));
  do {
    if (sVar7 == 1) {
      return ((short *)P(P(*(u32 *)0x80095944u)))[1] != 0;
    }
    if ((u32)(int)*D_80095944 < 9) {
                    /* WARNING: Switch is manually overridden */
      switch((int)*D_80095944) {
      case 0:
        if (((short *)P(P(*(u32 *)0x80095944u)))[5] == -1) {
          func_8004EBE8();
        }
        break;
      case 2:
        psVar6 = func_80028DA0(((short *)P(P(*(u32 *)0x80095944u)))[1]);
        iVar12 = 0;
        if (psVar6 == (short *)P(0x0)) {
          return false;
        }
        piVar10 = ((u32 *)0x800C0900u);
        psVar6[2] = psVar6[2] & 0xff7f;
        *(u16 *)P(*(int *)P(psVar6 + 0x2e) + 8) = 0x7fff;
        do {
          if (*piVar10 == 0) break;
          iVar12 = iVar12 + 1;
          piVar10 = piVar10 + 2;
        } while (iVar12 < 5);
        if (iVar12 == 5) {
          func_80026A3C((int)psVar6,0x501,1);
        }
        uVar4 = (*(u32 *)0x80095354u);
        uVar3 = (*(u32 *)0x80095350u);
        uVar1 = (int)psVar6 + 0x43U & 3;
        puVar2 = (u32 *)P(((int)psVar6 + 0x43U) - uVar1);
        *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | (*(u32 *)0x80095350u) >> ((((3 - uVar1) * 8)) & 31);
        uVar1 = (u32)(psVar6 + 0x20) & 3;
        puVar2 = (u32 *)P((int)(psVar6 + 0x20) - uVar1);
        *puVar2 = *puVar2 & 0xffffffffU >> ((((4 - uVar1) * 8)) & 31) | uVar3 << uVar1 * 8;
        uVar1 = (int)psVar6 + 0x47U & 3;
        puVar2 = (u32 *)P(((int)psVar6 + 0x47U) - uVar1);
        *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar4 >> ((((3 - uVar1) * 8)) & 31);
        uVar1 = (u32)(psVar6 + 0x22) & 3;
        puVar2 = (u32 *)P((int)(psVar6 + 0x22) - uVar1);
        *puVar2 = *puVar2 & 0xffffffffU >> ((((4 - uVar1) * 8)) & 31) | uVar4 << uVar1 * 8;
        *(u16 *)P(*((int *)P(*(u32 *)P(*(int *)P(psVar6 + 0x2c) + 0x68))) + 0x5a) =
             *(u16 *)P(*((int *)P(*(u32 *)P(*(int *)P(psVar6 + 0x2c) + 0x68))) + 0x5a) | 0x4000;
        iVar12 = *(int *)P(psVar6 + 0x2c);
        iVar11 = 0;
        if (0 < *(short *)P(iVar12 + 100)) {
          do {
            iVar8 = *(int *)P(iVar11 * 4 + *(int *)P(iVar12 + 0x68));
            *(u16 *)P(iVar8 + 0x5a) = *(u16 *)P(iVar8 + 0x5a) & 0xfffe;
            iVar11 = iVar11 + 1;
          } while (iVar11 < *(short *)P(iVar12 + 100));
        }
        if ((((short *)P(P(*(u32 *)0x8009590Cu))) != psVar6) && (psVar6[4] == -1)) {
          psVar6[2] = psVar6[2] | 4;
          psVar6[4] = psVar6[5];
        }
        psVar5 = ((short *)P(P(*(u32 *)0x80095944u)));
        if (((short *)P(P(*(u32 *)0x80095944u)))[5] != -1) {
          sVar7 = ((short *)P(P(*(u32 *)0x80095944u)))[2];
          *(int *)P(psVar6 + 0x3c) = sVar7 * 1000;
          *((int *)P(*(u32 *)P(psVar6 + 0x1c))) = sVar7 * 1000;
          iVar12 = psVar5[4] * 1000;
          *(int *)P(psVar6 + 0x3e) = iVar12;
          *(int *)P(*(int *)P(psVar6 + 0x1c) + 8) = iVar12;
          iVar11 = psVar5[3] * 1000;
          iVar12 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*((int *)P(*(u32 *)P(psVar6 + 0x1c))),iVar11 + -1000,
                                (((int *)P(*(u32 *)P(psVar6 + 0x1c))))[2],0);
          *(int *)P(*(int *)P(psVar6 + 0x1c) + 4) = iVar12;
          iVar12 = *(int *)P(*(int *)P(psVar6 + 0x1c) + 4);
          if ((iVar11 < iVar12) || (iVar12 == -0x80000000)) {
            *(int *)P(*(int *)P(psVar6 + 0x1c) + 4) = iVar11;
          }
          *(short *)P(*(int *)P(psVar6 + 0x1e) + 2) = ((short *)P(P(*(u32 *)0x80095944u)))[5];
          Coord_ApplyRotation(((u32 *)P(*(u32 *)P(psVar6 + 0x2c))));
          iVar12 = *(int *)P(*(int *)P(psVar6 + 0x1c) + 4) -
                   *(int *)P(*(int *)P(((short *)P(P(*(u32 *)0x8009590Cu))) + 0x1c) + 4);
          if (iVar12 < 0) {
            iVar12 = -iVar12;
          }
          if (20000 < iVar12) {
            psVar6[2] = psVar6[2] | 0x80;
          }
        }
        break;
      case 3:
        psVar5 = func_80028DA0(((short *)P(P(*(u32 *)0x80095944u)))[1]);
        psVar6 = ((short *)P(P(*(u32 *)0x80095944u)));
        if (psVar5 == (short *)P(0x0)) {
          return false;
        }
        if ((int)((u32)(u16)((short *)P(P(*(u32 *)0x80095944u)))[2] << 0x10) >> 0x10 == -1) {
          psVar5[4] = -1;
          psVar5[2] = psVar5[2] & 0xfffbU | 0x82;
          *((u16 *)P(*(u32 *)P(psVar5 + 0x2e))) = 0xffff;
          func_80026A3C((int)psVar5,0,1);
          func_8001BB5C(*(int *)P(psVar5 + 0x2e),1);
          *(short *)P(*(int *)P(psVar5 + 0x2e) + 2) = *(short *)P(*(int *)P(psVar5 + 0x2e) + 2) + -1;
        }
        else {
          if ((psVar5[1] == 0x11) &&
             (1 < ((int)((u32)(u16)((short *)P(P(*(u32 *)0x80095944u)))[2] << 0x10) >> 0x18) - 0x10U)) {
            return false;
          }
          iVar12 = 0;
          puVar9 = ((u32 *)0x800C0900u);
          do {
            if ((short *)P(*puVar9) == psVar5) break;
            iVar12 = iVar12 + 1;
            puVar9 = puVar9 + 2;
          } while (iVar12 < 5);
          piVar10 = ((u32 *)0x800C0900u);
          if (iVar12 == 5) {
            iVar12 = 0;
            do {
              if (*piVar10 == 0) break;
              iVar12 = iVar12 + 1;
              piVar10 = piVar10 + 2;
            } while (iVar12 < 5);
            if (iVar12 == 5) {
              return false;
            }
          }
          *((u16 *)P(*(u32 *)P(psVar5 + 0x2e))) = 0xffff;
          func_80026A3C((int)psVar5,(int)psVar6[2],1);
          func_8001BB5C(*(int *)P(psVar5 + 0x2e),1);
          psVar6 = ((short *)P(P(*(u32 *)0x80095944u)));
          *(short *)P(*(int *)P(psVar5 + 0x2e) + 2) = *(short *)P(*(int *)P(psVar5 + 0x2e) + 2) + -1;
          (((u32 *)0x800C0900u))[iVar12 * 2] = psVar5;
          sVar7 = psVar6[3];
          if (psVar6[3] < 1) {
            sVar7 = 0x7fff;
          }
          (((u16 *)0x800C0904u))[iVar12 * 4] = sVar7;
          sVar7 = psVar6[4];
          if (psVar6[4] == 0) {
            sVar7 = 0x501;
          }
          (((u16 *)0x800C0906u))[iVar12 * 4] = sVar7;
          if ((*psVar5 == 0xa7) && (psVar6[2] == 0x1100)) {
            func_8004ED58((int *)P(0x0),0x41);
          }
        }
        break;
      case 4:
        func_8004FC9C();
LAB_8004fadc:
        (*(u16 *)0x80095954u) = 1;
        break;
      case 5:
        if (((short *)P(P(*(u32 *)0x80095944u)))[1] == 0) {
          (*(int *)0x800B5CE4u) = ((short *)P(P(*(u32 *)0x80095944u)))[2] * 1000;
          (*(int *)0x800B5CE8u) = ((short *)P(P(*(u32 *)0x80095944u)))[3] * 1000;
          (*(int *)0x800B5CECu) = ((short *)P(P(*(u32 *)0x80095944u)))[4] * 1000;
        }
        else {
          psVar6 = func_80028DA0(((short *)P(P(*(u32 *)0x80095944u)))[5]);
          if (psVar6 == (short *)P(0x0)) {
            return false;
          }
          (*(int *)0x800B5CE4u) = *((int *)P(*(u32 *)P(psVar6 + 0x1c)));
          (*(int *)0x800B5CE8u) = (*(int *)P(*(int *)P(psVar6 + 0x1c) + 4) - (int)psVar6[7]) + 300;
          (*(int *)0x800B5CECu) = *(int *)P(*(int *)P(psVar6 + 0x1c) + 8);
          *(u32 *)0x8009594Cu /*=A()*/ = psVar6;
        }
        GsSetRefView2((GsRVIEW2 *)P((u16 *)0x800B5CD8u));
        break;
      case 6:
        (*(short *)0x80095950u) = ((short *)P(P(*(u32 *)0x80095944u)))[5];
        (*(short *)0x80095952u) = ((short *)P(P(*(u32 *)0x80095944u)))[1];
        if (((short *)P(P(*(u32 *)0x80095944u)))[5] == 0) {
          (*(short *)0x80095950u) = 0x14;
        }
        break;
      case 7:
        FRAME(int, 0) = ((short *)P(P(*(u32 *)0x80095944u)))[2] * 10;
        FRAME(int, 4) = ((short *)P(P(*(u32 *)0x80095944u)))[3] * 10;
        FRAME(int, 8) = ((short *)P(P(*(u32 *)0x80095944u)))[4] * 10;
        if (((short *)P(P(*(u32 *)0x80095944u)))[1] == 1) {
          func_80032814(&FRAME(int, 0),((short *)P(P(*(u32 *)0x80095944u)))[5],0x1e);
        }
        else if (((short *)P(P(*(u32 *)0x80095944u)))[1] == 3) {
          func_80038630((char)((short *)P(P(*(u32 *)0x80095944u)))[2],(char)((short *)P(P(*(u32 *)0x80095944u)))[3],(char)((short *)P(P(*(u32 *)0x80095944u)))[4],
                       (int)((short *)P(P(*(u32 *)0x80095944u)))[5]);
        }
        break;
      case 8:
        if (((short *)P(P(*(u32 *)0x80095944u)))[1] != -1) {
          strcpy(((u8 *)0x800C08A8u),(char *)P((*(int *)0x80095940u) + ((short *)P(P(*(u32 *)0x80095944u)))[1]));
          goto LAB_8004fadc;
        }
        (*(u8 *)0x800C08A8u) = 0;
      }
    }
    sVar7 = ((short *)P(P(*(u32 *)0x80095944u)))[6];
    *(u32 *)0x80095944u /*=A()*/ = ((short *)P(P(*(u32 *)0x80095944u))) + 6;
  } while( true );
}

/* PS1 0x8004FB3C */
int func_8004FB3C(void)
{
  short sVar1;
  int bVar2;
  int iVar3;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  int iVar4;
  int *piVar5;
  int iVar6;
  func_80019CB8();
  iVar6 = 0;
  func_80017804();
  func_8004FE50();
  func_80028BD8();
  func_8003B3E4();
  func_80039210();
  func_8004952C();
  func_8004C6DC();
  func_80050044();
  func_80028C9C();
  func_80016660(-2);
  iVar3 = 0;
  do {
    iVar3 = iVar3 >> 0xd;
    piVar5 = (int *)P((int)((u32 *)0x800C0900u) + iVar3);
    iVar4 = *piVar5;
    if ((iVar4 != 0) &&
       (*(short *)P((int)((u16 *)0x800C0904u) + iVar3) <= *(short *)P(*(int *)P(iVar4 + 0x5c) + 4))) {
      sVar1 = *(short *)P((int)((u16 *)0x800C0906u) + iVar3);
      if (sVar1 == -1) {
        *(short *)P(*(int *)P(iVar4 + 0x5c) + 4) = sVar1;
        iVar3 = *piVar5;
        *(u16 *)P(iVar3 + 0x44) = 0;
        *(u16 *)P(iVar3 + 0x40) = 0;
      }
      else if (*(short *)P(iVar4 + 2) != 0x11) {
        func_80026A3C(iVar4,(int)sVar1,1);
        *piVar5 = 0;
      }
    }
    iVar6 = iVar6 + 1;
    iVar3 = iVar6 * 0x10000;
  } while (iVar6 * 0x10000 >> 0x10 < 5);
  (*(short *)0x80095948u) = (*(short *)0x80095948u) + 1;
  iVar3 = 1;
  if (*(short *)P((*(int *)0x80095944u) + 2) <= (*(short *)0x80095948u)) {
    (*(int *)0x80095944u) = (*(int *)0x80095944u) + 0xc;
    bVar2 = func_8004F3E0();
    iVar3 = (int)(short)CONCAT31(extraout_var,bVar2);
  }
  return iVar3;
}

/* PS1 0x8004FC9C */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004FC9C(void)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short *psVar1;
  int iVar2;
  short sVar3;
  iVar2 = (int)*(short *)P((*(int *)0x80095944u) + 2);
  if (iVar2 == 4) {
    (*(s32 *)0x800B5CD8u) = *(short *)P((*(int *)0x80095944u) + 4) * 1000;
    (*(s32 *)0x800B5CDCu) = *(short *)P((*(int *)0x80095944u) + 6) * 1000;
    (*(s32 *)0x800B5CE0u) = *(short *)P((*(int *)0x80095944u) + 8) * 1000;
  }
  else if (iVar2 < 5) {
    if (-1 < iVar2) {
      iVar2 = (u32)*(u16 *)P(*(int *)P(((short *)P(P(*(u32 *)0x8009594Cu))) + 0x1e) + 2) + iVar2 * 0x400;
      FRAME(u16, 6) = (u16)iVar2;
      sVar3 = 3000;
      if (*(short *)P((*(int *)0x80095944u) + 10) != 0) {
        sVar3 = *(short *)P((*(int *)0x80095944u) + 10);
      }
      func_80028F94(FRAME_ARR(short, 2, 0),(short)((u32)(iVar2 * 0x10000) >> 0x10),sVar3,0);
      (*(s32 *)0x800B5CD8u) = *((int *)P(*(u32 *)P(((short *)P(P(*(u32 *)0x8009594Cu))) + 0x1c))) + (int)FRAME_ARR(short, 2, 0)[0];
      (*(s32 *)0x800B5CDCu) = (*(int *)P(*(int *)P(((short *)P(P(*(u32 *)0x8009594Cu))) + 0x1c) + 4) - (int)((short *)P(P(*(u32 *)0x8009594Cu)))[7]) + 300;
      (*(s32 *)0x800B5CE0u) = *(int *)P(*(int *)P(((short *)P(P(*(u32 *)0x8009594Cu))) + 0x1c) + 8) + (int)FRAME(short, 4);
    }
  }
  else if (iVar2 == 5) {
    psVar1 = func_80028DA0(*(short *)P((*(int *)0x80095944u) + 10));
    if (psVar1 == (short *)P(0x0)) {
      return;
    }
    (*(s32 *)0x800B5CD8u) = *((int *)P(*(u32 *)P(psVar1 + 0x1c)));
    (*(s32 *)0x800B5CDCu) = (*(int *)P(*(int *)P(psVar1 + 0x1c) + 4) - (int)psVar1[7]) + 300;
    (*(s32 *)0x800B5CE0u) = *(int *)P(*(int *)P(psVar1 + 0x1c) + 8);
    *(u32 *)0x8009594Cu /*=A()*/ = psVar1;
  }
  GsSetRefView2((GsRVIEW2 *)P((int *)0x800B5CD8u));
  return;
}

/* PS1 0x8004FE50 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004FE50(void)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  s32 lVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  iVar4 = (*(s32 *)0x800B5CD8u) - (*(int *)0x800B5CE4u);
  iVar3 = (*(s32 *)0x800B5CE0u) - (*(int *)0x800B5CECu);
  lVar1 = SquareRoot0(iVar4 * iVar4 + iVar3 * iVar3);
  sVar5 = (short)lVar1;
  iVar3 = func_80029060(iVar4,iVar3,0);
  sVar2 = (short)iVar3;
  if (8 < (u32)(int)(*(short *)0x80095952u)) goto switchD_8004fee0_default;
                    /* WARNING: Switch is manually overridden */
  switch((int)(*(short *)0x80095952u)) {
  case 0:
    goto switchD_8004fee0_caseD_0;
  case 1:
    func_8003104C();
    return;
  default:
    if ((*(short *)0x80095952u) == 2) {
      sVar2 = sVar2 + (*(short *)0x80095950u);
    }
    else {
      sVar2 = sVar2 - (*(short *)0x80095950u);
    }
    goto LAB_8004ff8c;
  case 4:
  case 5:
    if ((*(short *)0x80095952u) == 4) {
      iVar3 = -(int)(*(short *)0x80095950u);
    }
    else {
      iVar3 = (int)(*(short *)0x80095950u);
    }
    (*(s32 *)0x800B5CDCu) = (*(s32 *)0x800B5CDCu) + iVar3;
    break;
  case 6:
  case 7:
    if ((*(short *)0x80095952u) == 6) {
      sVar5 = sVar5 - (*(short *)0x80095950u);
    }
    else {
      sVar5 = sVar5 + (*(short *)0x80095950u);
    }
LAB_8004ff8c:
    func_80028F94(FRAME_ARR(short, 2, 0),sVar2,sVar5,0);
    (*(s32 *)0x800B5CD8u) = (*(int *)0x800B5CE4u) + FRAME_ARR(short, 2, 0)[0];
    (*(s32 *)0x800B5CE0u) = (*(int *)0x800B5CECu) + FRAME(short, 4);
    break;
  case 8:
    (*(int *)0x800B5CE4u) = *((int *)P(*(u32 *)P((*(int *)0x8009594Cu) + 0x38)));
    (*(int *)0x800B5CE8u) = (*(int *)P(*(int *)P((*(int *)0x8009594Cu) + 0x38) + 4) -
                   (int)*(short *)P((*(int *)0x8009594Cu) + 0xe)) + 300;
    (*(int *)0x800B5CECu) = *(int *)P(*(int *)P((*(int *)0x8009594Cu) + 0x38) + 8);
  }
switchD_8004fee0_default:
  GsSetRefView2((GsRVIEW2 *)P((int *)0x800B5CD8u));
switchD_8004fee0_caseD_0:
  return;
}

