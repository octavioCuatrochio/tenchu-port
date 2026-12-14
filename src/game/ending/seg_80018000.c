/* ENDING.EXE 0x80018000-0x8001A000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/ending_globals.h"

/* PS1 0x80018250 */
void ending_80018250(void)
{
  SsInit();
  SsSetTickMode(1);
  SsStart();
  SsSetMVol(0x7f,0x7f);
  if ((*(char *)0x80010059u) == '\0') {
    SsSetMono();
  }
  else {
    SsSetStereo();
  }
  SsSetSerialAttr('\0','\0','\x01');
  SsSetSerialVol('\0',(u16)(*(u8 *)0x8001005Bu),(u16)(*(u8 *)0x8001005Bu));
  return;
}

/* PS1 0x800182DC */
u32 * ending_800182DC(u32 *param_1)
{
  short sVar1;
  u32 *puVar2;
  u32 *puVar3;
  u32 uVar4;
  if (param_1 == (u32 *)P(0x0)) {
    puVar2 = (u32 *)P(0x0);
  }
  else {
    puVar2 = ending_8001324C(8);
    sVar1 = SsVabOpenHead((u8 *)P(param_1),-1);
    *(short *)P(puVar2) = sVar1;
    if (sVar1 == -1) {
      ending_80013A9C(((char *)0x80011834u /* "SOUND SETUP FAILURE" */));
    }
    uVar4 = ((int)((u32)*(u16 *)P((int)param_1 + 0x12) << 0x10) >> 7) + 0xa20;
    *(u16 *)P((int)puVar2 + 2) = *(u16 *)P((int)param_1 + 0x12);
    SsVabTransBody((u8 *)P((int)param_1 + uVar4),(short)*puVar2);
    SsVabTransCompleted(1);
    puVar3 = ending_8001341C(param_1,uVar4);
    puVar2[1] = (u32)puVar3;
    puVar2 = ending_8001378C(puVar2);
  }
  return puVar2;
}

/* PS1 0x80018398 */
void ending_80018398(short *param_1)
{
  if (param_1 != (short *)P(0x0)) {
    SsUtAllKeyOff(0);
    SsVabClose(*param_1);
    ending_80013678(*(int *)P(param_1 + 2));
    ending_80013678((int)param_1);
  }
  return;
}

/* PS1 0x800183E8 */
int ending_800183E8(short *param_1,u16 param_2,u32 param_3)
{
  u16 uVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  short voll;
  if (param_1 != (short *)P(0x0)) {
    uVar3 = (int)param_3 >> 8;
    uVar2 = (u32)(short)(param_3 >> 8);
    if ((int)uVar2 < 1) {
      if ((int)uVar2 < 0) {
        if ((int)uVar2 < 0) {
          uVar2 = -uVar2;
        }
        uVar3 = (uVar2 & 0x3ff) >> 4;
      }
    }
    else {
      uVar3 = -((uVar3 & 0x3ff) >> 4);
    }
    iVar4 = (*(short *)0x8004F0F4u) + 1;
    iVar4 = iVar4 + ((iVar4 / 6 + (iVar4 >> 0x1f) >> 2) - (iVar4 >> 0x1f)) * -0x18;
    (*(short *)0x8004F0F4u) = (short)iVar4;
    voll = (short)((param_3 & 0x7f) * (u32)(*(u8 *)0x8001005Bu) >> 7);
    uVar1 = SsUtKeyOnV((short)((u32)(iVar4 * 0x10000) >> 0x10),*param_1,(short)param_2 >> 4,
                       param_2 & 0xf,0x24,0,voll,voll);
    if (-1 < (int)((u32)uVar1 << 0x10)) {
      SsUtAutoPan((*(short *)0x8004F0F4u),0x40,(short)((0x40 - uVar3) * 0x10000 >> 0x10),1);
      return (int)(*(short *)0x8004F0F4u);
    }
  }
  return -1;
}

/* PS1 0x80018508 */
int ending_80018508(short *param_1,u16 param_2,u32 param_3)
{
  u16 uVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  short voll;
  if (param_1 != (short *)P(0x0)) {
    uVar3 = (int)param_3 >> 8;
    uVar2 = (u32)(short)(param_3 >> 8);
    if ((int)uVar2 < 1) {
      if ((int)uVar2 < 0) {
        if ((int)uVar2 < 0) {
          uVar2 = -uVar2;
        }
        uVar3 = (uVar2 & 0x3ff) >> 4;
      }
    }
    else {
      uVar3 = -((uVar3 & 0x3ff) >> 4);
    }
    iVar4 = (*(short *)0x8004F0F6u) + 1;
    iVar4 = iVar4 + ((iVar4 / 6 + (iVar4 >> 0x1f) >> 2) - (iVar4 >> 0x1f)) * -0x18;
    (*(short *)0x8004F0F6u) = (short)iVar4;
    voll = (short)((param_3 & 0x7f) * (u32)(*(u8 *)0x8001005Bu) >> 7);
    uVar1 = SsUtKeyOnV((short)((u32)(iVar4 * 0x10000) >> 0x10),*param_1,(short)param_2 >> 4,
                       param_2 & 0xf,0x30,0,voll,voll);
    if (-1 < (int)((u32)uVar1 << 0x10)) {
      SsUtAutoPan((*(short *)0x8004F0F6u),0x40,(short)((0x40 - uVar3) * 0x10000 >> 0x10),1);
      return (int)(*(short *)0x8004F0F6u);
    }
  }
  return -1;
}

/* PS1 0x80018628 */
void ending_80018628(short param_1)
{
  if (param_1 < 0) {
    SsUtAllKeyOff(0);
  }
  else {
    SsUtKeyOffV(param_1);
  }
  return;
}

/* PS1 0x80018664 */
int ending_80018664(int param_1,u32 param_2)
{
  int iVar1;
  int iVar2;
  u32 uVar3;
  uVar3 = 0;
  if (param_1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = ((int)*(short *)P(param_1 + 2) << 0x14) >> 0x10;
    if (0 < iVar1) {
      iVar2 = 0;
      do {
        if (((int)*(short *)P((iVar2 >> 0x10) * 0x20 + *(int *)P(param_1 + 4) + 0x834) ==
             (int)(param_2 << 0x10) >> 0x14) && ((uVar3 & 0xf) == (param_2 & 0xf))) {
          return iVar2 >> 0x10;
        }
        uVar3 = uVar3 + 1;
        iVar2 = uVar3 * 0x10000;
      } while ((int)(uVar3 * 0x10000) >> 0x10 < iVar1);
    }
    iVar1 = -1;
  }
  return iVar1;
}

/* PS1 0x800186FC */
int ending_800186FC(char *param_1)
{
  int iVar1;
  u32 *puVar2;
  int iVar3;
  GsIMAGE GStack_28;
  puVar2 = ending_80015AAC(param_1);
  ending_80015614((int)puVar2,&GStack_28);
  ending_800153E8((int)puVar2);
  iVar3 = ending_80014F1C((u16 *)P(&GStack_28),0x140,0xf0);
  iVar1 = (u32)*(u16 *)P(iVar3 + 0x26) * (u32)*(u16 *)P(iVar3 + 0x28);
  while (iVar1 = iVar1 + -1, -1 < iVar1) {
    *(short *)P(iVar1 * 2 + *(int *)P(iVar3 + 0x3c)) = (short)iVar1;
  }
  *(u16 *)P(iVar3 + 0x40) = 2;
  return iVar3;
}

/* PS1 0x80018790 */
void ending_80018790(u16 param_1)
{
  u16 uVar1;
  GsCOORDINATE2 *pGVar2;
  GsCOORDINATE2 *pGVar3;
  u8 uVar4;
  short sVar5;
  u32 *puVar6;
  u32 uVar7;
  int iVar8;
  u32 uVar9;
  int iVar10;
  GsIMAGE GStack_38;
  iVar10 = 0xa0;
  if ((*(short *)0x8004F0F8u) != 0) {
    iVar10 = 0x140;
  }
  if (((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu))) == (GsCOORDINATE2 *)P(0x0)) {
    puVar6 = ending_80015AAC(((char *)0x80011848u /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\fadeio.tim" */));
    ending_80015614((int)puVar6,&GStack_38);
    ending_800153E8((int)puVar6);
    *(u32 *)0x8004F0FCu /*=A()*/ = ending_80014BB8((u32 *)P(0x0),(u16 *)P(&GStack_38));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu)))[1].coord.t[0] | 0x60000000;
  }
  pGVar2 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu)));
  uVar9 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu)))[1].coord.t[0] & 0x8fffffff;
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu)))[1].coord.t[0] = uVar9;
  if ((int)((u32)param_1 << 0x10) < 1) {
    uVar7 = 0x50000000;
  }
  else {
    uVar7 = 0x60000000;
  }
  pGVar2[1].coord.t[0] = uVar9 | uVar7;
  pGVar3 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu)));
  pGVar2 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu))) + 1;
  iVar8 = (int)(short)param_1;
  if (iVar8 < 0) {
    iVar8 = -iVar8;
  }
  uVar4 = (u8)iVar8;
  *(u8 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F0FCu)))[1].workm.m[1] + 2) = uVar4;
  *(u8 *)P((int)pGVar3[1].workm.m[1] + 3) = uVar4;
  *(u8 *)P(pGVar3[1].workm.m[1] + 1) = uVar4;
  uVar1 = *(u16 *)P((int)pGVar3[1].coord.t + 10);
  *(u16 *)P((int)pGVar3[1].coord.t + 6) = 0xff88;
  if (-0x79 < (int)(uVar1 + 0x78)) {
    do {
      *(short *)P(pGVar3[1].coord.t + 1) = (short)-iVar10;
      iVar8 = -iVar10;
      while (iVar8 <= iVar10) {
        GsSortSprite((GsSPRITE *)P((pGVar2->coord).t),((GsOT *)P(P(*(u32 *)0x8004F198u))),1);
        sVar5 = (short)pGVar3[1].coord.t[1] + (short)pGVar3[1].coord.t[2];
        *(short *)P(pGVar3[1].coord.t + 1) = sVar5;
        iVar8 = (int)sVar5;
      }
      sVar5 = *(short *)P((int)pGVar3[1].coord.t + 6) + *(short *)P((int)pGVar3[1].coord.t + 10);
      *(short *)P((int)pGVar3[1].coord.t + 6) = sVar5;
    } while ((int)sVar5 <= (int)(*(u16 *)P((int)pGVar3[1].coord.t + 10) + 0x78));
  }
  return;
}

/* PS1 0x80018A88 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void ending_80018A88(char *param_1,int param_2)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  u16 uVar2;
  int iVar3;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  SetDispMask(0);
  GsInitGraph2(0x140,0xf0,4,0,1);
  SsSetMVol(0x7f,0x7f);
  FRAME(RECT, 0).w = 0x1e0;
  FRAME(RECT, 0).x = 0;
  FRAME(RECT, 0).y = 0;
  FRAME(RECT, 0).h = 0x200;
  ClearImage(&FRAME(RECT, 0),'\0','\0','\0');
  DrawSync(0);
  ending_80017A20(param_1,0,0,0x1c0,1);
  SetDispMask(1);
  do {
    ending_80013C18();
    iVar3 = ending_80017B4C();
    (*(u16 *)0x8004F0A8u) = 2;
    ending_80013C94(0);
    if (param_2 <= iVar3) break;
    uVar1 = ending_8001767C(0);
  } while ((uVar1 & 0xf0) == 0);
  SsSetMVol(0,0);
  ending_80017C1C();
  do {
    uVar2 = ending_8001767C(0);
  } while (CONCAT22(extraout_var,uVar2) != 0);
  ending_80018BE4();
  GsInitGraph2(0x140,0xf0,4,1,0);
  GsInit3D();
  ending_80018BE4();
  SetDispMask(0);
  return;
}

/* PS1 0x80018BE4 */
void ending_80018BE4(void)
{
  ending_80013C18();
  ending_80013C94(2);
  ending_80013C18();
  ending_80013C94(2);
  return;
}

/* PS1 0x80018C1C */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 ending_80018C1C(char *param_1)
{
  u8 __frame[2064] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *puVar1;
  int fd;
  u32 uVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  u32 *ppcVar6;  /* was T**: elements are PS1 addresses */
  u32 *ppcVar7;  /* was T**: elements are PS1 addresses */
  u32 *puVar8;
  char *apcStack_800 [508];
  fd = PCopen(param_1,0,0);
  if (fd == -1) {
    uVar2 = 0;
  }
  else {
    PCread(fd,FRAME_ARR(char, 16, 0),0x800);
    printf(((char *)0x80011870u /* "xf = %x\n" */),FRAME_ARR(char, 16, 0));
    printf(((char *)0x8001187Cu /* "t_addr = %x, t_size = %x\n" */),apcStack_800[2],apcStack_800[3]);
    PCread(fd,apcStack_800[2],(int)apcStack_800[3]);
    printf(((char *)0x80011898u /* "read ok\n" */));
    ppcVar7 = apcStack_800;
    puVar1 = (u32 *)P(0x80084af0);
    do {
      puVar8 = puVar1;
      ppcVar6 = ppcVar7;
      pcVar3 = ppcVar6[1];
      pcVar4 = ppcVar6[2];
      pcVar5 = ppcVar6[3];
      *puVar8 = *ppcVar6;
      puVar8[1] = pcVar3;
      puVar8[2] = pcVar4;
      puVar8[3] = pcVar5;
      ppcVar7 = ppcVar6 + 4;
      puVar1 = puVar8 + 4;
    } while (ppcVar7 != apcStack_800 + 0xc);
    pcVar3 = ppcVar6[5];
    pcVar4 = ppcVar6[6];
    puVar8[4] = *ppcVar7;
    puVar8[5] = pcVar3;
    puVar8[6] = pcVar4;
    uVar2 = 0x80084af0;
  }
  return uVar2;
}

/* PS1 0x80018D9C */
void Ending_SetRunTarget(int param_1,u32 param_2,u32 param_3)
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

/* PS1 0x80018DF4 */
void ending_80018DF4(void)
{
  int iVar1;
  GsIMAGE GStack_28;
  iVar1 = ending_80015B94(((char *)0x800118B0u /* "K:\\WORK\\CDIMAGE\\IMAGE\\" */),((char *)0x800118C8u /* "font.tim" */));
  ending_80015614(iVar1,&GStack_28);
  ending_800153E8(iVar1);
  ending_80018E48(&GStack_28.pmode);
  return;
}

/* PS1 0x80018E48 */
void ending_80018E48(u32 *param_1)
{
  (*(u32 *)0x80084B30u) = *param_1;
  (*(u32 *)0x80084B34u) = param_1[1];
  (*(u32 *)0x80084B38u) = param_1[2];
  (*(u32 *)0x80084B3Cu) = param_1[3];
  (*(u32 *)0x80084B40u) = param_1[4];
  (*(u32 *)0x80084B44u) = param_1[5];
  (*(u32 *)0x80084B48u) = param_1[6];
  return;
}

/* PS1 0x80018E94 */
int ending_80018E94(u8 *param_1)
{
  u8 bVar1;
  int bVar2;
  u32 uVar3;
  int iVar4;
  iVar4 = 0;
  bVar1 = *param_1;
  while (bVar1 != 0) {
    uVar3 = (u32)*param_1;
    if (uVar3 == 0x92) {
      uVar3 = 0x27;
    }
    bVar2 = 0xbf < uVar3;
    if (0x1f < uVar3) {
      uVar3 = uVar3 - 0x20;
    }
    if (bVar2) {
      uVar3 = uVar3 - 0x40;
    }
    param_1 = param_1 + 1;
    iVar4 = iVar4 + (u32)*(u8 *)P(uVar3 + 0x80046950);
    bVar1 = *param_1;
  }
  return iVar4;
}

/* PS1 0x80018F08 */
void ending_80018F08(void *param_1,int param_2,int param_3,u8 *param_4)
{
  u8 bVar1;
  int bVar2;
  u8 *pbVar3;
  u32 uVar4;
  int iVar5;
  bVar1 = *param_4;
  iVar5 = param_2;
  while (bVar1 != 0) {
    if (bVar1 == 10) {
      param_3 = param_3 + 0x10;
      iVar5 = param_2;
    }
    else {
      ending_80018FF8(param_1,(short)iVar5,(short)param_3,(u32)*param_4);
      uVar4 = (u32)*param_4;
      if (uVar4 == 0x92) {
        uVar4 = 0x27;
      }
      bVar2 = 0xbf < uVar4;
      if (0x1f < uVar4) {
        uVar4 = uVar4 - 0x20;
      }
      pbVar3 = (u8 *)P(uVar4 + 0x80046950);
      if (bVar2) {
        pbVar3 = (u8 *)P(uVar4 + 0x80046910);
      }
      iVar5 = iVar5 + (u32)*pbVar3;
    }
    param_4 = param_4 + 1;
    bVar1 = *param_4;
  }
  return;
}

/* PS1 0x8001917C */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void ending_8001917C(short param_1)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 unaff_s1 = 0;  /*CHECK a register the caller left: 0 assumed*/
  if (((u32 *)P(P(*(u32 *)0x8004F100u))) != (u32 *)P(0x0)) {
    ending_80013678((int)((u32 *)P(P(*(u32 *)0x8004F100u))));
  }
  if (param_1 == 0xc) {
    unaff_s1 = 'A';
    if ((*(char *)0x80010004u) != '\0') goto LAB_800191e8;
  }
  else if (param_1 != 0xd) goto LAB_800191e8;
  unaff_s1 = 'R';
LAB_800191e8:
  sprintf(FRAME_ARR(char, 64, 0),((char *)0x800118D4u /* "%sSTAGE%d%c.CAD" */),((char *)0x800118E4u /* "K:\\WORK\\CDIMAGE\\ANIM\\" */),(int)param_1,unaff_s1);
  *(u32 *)0x8004F100u /*=A()*/ = ending_80015AAC(FRAME_ARR(char, 64, 0));
  *(u32 *)0x8004F104u /*=A()*/ = ((u32 *)P(P(*(u32 *)0x8004F100u)));
  (*(u8 *)0x80084B50u) = 0;
  return;
}

/* PS1 0x80019240 */
u32 ending_80019240(int param_1,u32 param_2)
{
  int bVar1;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 uVar2;
  int iVar3;
  (*(u32 *)0x8004F108u) = param_2;
  bVar1 = ending_800192F4();
  if ((CONCAT31(extraout_var,bVar1) & 0xffff) == 0) {
    uVar2 = 0;
  }
  else {
    if ((*(char *)0x80084B50u) != '\0') {
      iVar3 = ending_80018E94((u8 *)P((char *)0x80084B50u));
      ending_80018F08(((void *)P(*(u32 *)P((*(int *)0x8004F198u) + 4))),0xa0 - iVar3 / 2,0xd4,(u8 *)P((char *)0x80084B50u));
    }
    uVar2 = 1;
    if (*(short *)P((*(int *)0x8004F104u) + 2) <= param_1) {
      (*(int *)0x8004F104u) = (*(int *)0x8004F104u) + 0xc;
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* PS1 0x800192F4 */
int ending_800192F4(void)
{
  short sVar1;
  sVar1 = (*((short *)P(P(*(u32 *)0x8004F104u))));
  while (sVar1 != 1) {
    sVar1 = (*((short *)P(P(*(u32 *)0x8004F104u))));
    if (sVar1 == 5) {
      ending_80018508(((short *)P(P(*(u32 *)0x8004F108u))),((short *)P(P(*(u32 *)0x8004F104u)))[2],0x7f);
    }
    else if ((5 < sVar1) && (sVar1 == 8)) {
      if (((short *)P(P(*(u32 *)0x8004F104u)))[1] == -1) {
        (*(u8 *)0x80084B50u) = 0;
      }
      else {
        strcpy(((u8 *)0x80084B50u),(char *)P((*(int *)0x8004F100u) + ((short *)P(P(*(u32 *)0x8004F104u)))[1]));
      }
    }
    sVar1 = ((short *)P(P(*(u32 *)0x8004F104u)))[6];
    *(u32 *)0x8004F104u /*=A()*/ = ((short *)P(P(*(u32 *)0x8004F104u))) + 6;
  }
  return ((short *)P(P(*(u32 *)0x8004F104u)))[1] != 0;
}

/* PS1 0x800193C8 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void ending_800193C8(short param_1,short param_2)
{
  u8 __frame[120] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 param4;
  u32 *puVar1;
  if (((u32 *)P(P(*(u32 *)0x8004F10Cu))) != (u32 *)P(0x0)) {
    ending_80018398((short *)P((u32 *)P(P(*(u32 *)0x8004F10Cu))));
  }
  *(u32 *)0x8004F10Cu /*=A()*/ = (u32 *)P(0x0);
  if (-1 < param_2) {
    param4 = 'A';
    if (param_1 == 0) {
      param4 = 'R';
    }
    sprintf(FRAME_ARR(char, 104, 0),((char *)0x800118FCu /* "%s%d%c.VAB" */),((char *)0x80011908u /* "K:\\WORK\\CDIMAGE\\SOUND\\STAGE" */),(int)param_2,param4);
    puVar1 = ending_80015AAC(FRAME_ARR(char, 104, 0));
    *(u32 *)0x8004F10Cu /*=A()*/ = ending_800182DC(puVar1);
  }
  return;
}

/* PS1 0x80019458 */
int ending_80019458(u32 param_1,u16 param_2)
{
  int iVar1;
  iVar1 = ending_800183E8(((short *)P(P(*(u32 *)0x8004F10Cu))),param_2,0x7f);
  return (int)(short)iVar1;
}

/* PS1 0x80019488 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_80019488(void)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  bVar1 = MemCardAccept(0);
  FRAME(u32, 4) = CONCAT31(extraout_var,bVar1);
  MemCardSync(0,&FRAME(int, 0),&FRAME(u32, 4));
  return (int)(short)FRAME(u32, 4);
}

/* PS1 0x800194C0 */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_800194C0(char *param_1)
{
  u8 __frame[224] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  bVar1 = MemCardAccept(0);
  FRAME(u32, 204) = CONCAT31(extraout_var,bVar1);
  MemCardSync(0,&FRAME(int, 200),&FRAME(u32, 204));
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x8004F11Cu),((u8 *)P(P(*(u32 *)0x8004F118u))),param_1);
  FRAME(int, 212) = MemCardOpen(0,FRAME_ARR(char, 200, 0),1);
  MemCardSync(0,&FRAME(int, 208),&FRAME(int, 212));
  if (FRAME(int, 212) == 0) {
    MemCardClose();
  }
  return (int)(short)FRAME(int, 212);
}

/* PS1 0x80019558 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_80019558(u32 param_1)
{
  u8 __frame[216] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x8004F11Cu),((u8 *)P(P(*(u32 *)0x8004F118u))),param_1);
  FRAME(s32, 204) = MemCardDeleteFile(0,FRAME_ARR(char, 200, 0));
  MemCardSync(0,&FRAME(int, 200),&FRAME(s32, 204));
  return (int)(short)FRAME(s32, 204);
}

/* PS1 0x800195AC */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_800195AC(void)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  FRAME(u32, 4) = MemCardFormat(0);
  MemCardSync(0,&FRAME(int, 0),&FRAME(u32, 4));
  return (int)(short)FRAME(u32, 4);
}

/* PS1 0x800195E4 */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_800195E4(u32 param_1,u32 param_2)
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
  puVar4 = ending_8001324C(0x2000);
  bVar3 = MemCardAccept(0);
  FRAME(int, 8396) = CONCAT31(extraout_var,bVar3);
  MemCardSync(0,&FRAME(int, 8392),&FRAME(int, 8396));
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x8004F11Cu),((u8 *)P(P(*(u32 *)0x8004F118u))),param_2);
  FRAME(int, 8396) = MemCardReadFile(0,FRAME_ARR(char, 200, 0),FRAME_ARR(u8, 512, 200),0,0x2000);
  MemCardSync(0,&FRAME(int, 8392),&FRAME(int, 8396));
  if (FRAME(int, 8396) == 0) {
    puVar9 = FRAME_ARR(u32, 1920, 712);
    puVar2 = (u32 *)P((u8 *)0x80010000u);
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
    uVar1 = (u32)((int)puVar10 + 0x13) & 3;
    puVar9 = (u32 *)P((u8 *)P((int)puVar10 + 0x13) + -uVar1);
    *puVar9 = *puVar9 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar5 >> ((((3 - uVar1) * 8)) & 31);
    puVar10[4] = uVar5;
    uVar5 = (u32)((int)puVar10 + 0x17) & 3;
    puVar9 = (u32 *)P((u8 *)P((int)puVar10 + 0x17) + -uVar5);
    *puVar9 = *puVar9 & -1 << ((((uVar5 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar5) * 8)) & 31);
    puVar10[5] = uVar6;
    uVar5 = (u32)((int)puVar10 + 0x1b) & 3;
    puVar9 = (u32 *)P((u8 *)P((int)puVar10 + 0x1b) + -uVar5);
    *puVar9 = *puVar9 & -1 << ((((uVar5 + 1) * 8)) & 31) | uVar7 >> ((((3 - uVar5) * 8)) & 31);
    puVar10[6] = uVar7;
  }
  else {
    ending_80013678((int)puVar4);
    puVar4 = (u32 *)P(0x0);
  }
  ending_80013678((int)puVar4);
  return (int)(short)FRAME(int, 8396);
}

/* PS1 0x80019780 */
/*CHECK 20 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 21 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_80019780(u32 param_1,char *param_2,u8 *param_3,int param_4,short param_5)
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
  sprintf(FRAME_ARR(char, 64, 204),((u8 *)0x80011944u),'\0');
  uVar9 = 0;
  uVar10 = 0x1c;
  memset(FRAME_ARR(u8, 28, 268),'\0',0x1c);
  uVar3 = ending_8001670C(0x16);
  uVar4 = ending_8001670C(0x17);
  uVar7 = 0x18;
  uVar5 = ending_8001670C(0x18);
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
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x8004F11Cu),((u8 *)P(P(*(u32 *)0x8004F118u))),param_2);
  FRAME(int, 8396) = MemCardCreateFile(0,FRAME_ARR(char, 200, 0),1);
  if (((FRAME(int, 8396) == 0) || (FRAME(int, 8396) == 6)) && (param_5 != 0)) {
    memcpy(FRAME_ARR(u8, 7680, 712),param_3,param_4);
    FRAME(int, 8396) = MemCardWriteFile(0,FRAME_ARR(char, 200, 0),&FRAME(u8, 200),0,0x2000);
    MemCardSync(0,&FRAME(int, 8392),&FRAME(int, 8396));
  }
  return (int)(short)FRAME(int, 8396);
}

/* PS1 0x80019B2C */
u32 ending_80019B2C(int param_1)
{
  short sVar1;
  int iVar2;
  u32 uVar3;
  ending_80019F78(0);
  uVar3 = (int)(((*(u16 *)0x8004F142u) - 10) * 0x10000) >> 0x10;
  if (0x3e < uVar3) {
override_jmp_80019b78_case_3:
    uVar3 = ending_80019E14((short *)P((u16 *)0x8004F142u),((short *)0x8004F144u));
    if ((uVar3 & 0xffff) == 0) {
      (*(short *)0x8004F144u) = 0;
      ending_80019F78(1);
      if ((short)(*(u16 *)0x8004F142u) < 0) {
        (*(u16 *)0x8004F142u) = 3;
        return 1;
      }
      (*(u16 *)0x8004F142u) = 3;
      return 0xffffffff;
    }
    goto LAB_80019de0;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar3) {
  case 0:
    (*(short *)0x8004F144u) = 0x18;
    break;
  case 1:
  case 0xb:
    (*(u16 *)0x8004F142u) = 0xffff;
    break;
  default:
    goto override_jmp_80019b78_case_3;
  case 10:
    (*(short *)0x8004F144u) = 0x19;
    break;
  case 0x1e:
    (*(u16 *)0x8004F142u) = 0x2b;
    break;
  case 0x21:
    iVar2 = ending_800194C0(((u8 *)P(P(*(u32 *)0x8004F12Cu))));
    if ((short)iVar2 == 0) {
      (*(u16 *)0x8004F142u) = 0x3c;
      break;
    }
    if ((short)iVar2 == 5) {
      (*(u16 *)0x8004F142u) = 0x32;
      break;
    }
  case 2:
  case 0xc:
  case 0x1d:
    (*(u16 *)0x8004F142u) = 0;
    break;
  case 0x28:
    (*(short *)0x8004F144u) = 7;
  case 0x1f:
  case 0x20:
  case 0x29:
  case 0x2a:
  case 0x35:
  case 0x36:
    (*(u16 *)0x8004F142u) = (*(u16 *)0x8004F142u) + 1;
    break;
  case 0x2b:
    ending_80019780(0,((u8 *)P(P(*(u32 *)0x8004F12Cu))),((u8 *)0x80010000u),0x800,0);
    iVar2 = ending_80019780(0,((u8 *)P(P(*(u32 *)0x8004F12Cu))),((u8 *)0x80010000u),0x800,1);
    if ((short)iVar2 == 0) {
LAB_80019d38:
      (*(u16 *)0x8004F142u) = 0x36;
      break;
    }
    if ((short)iVar2 == 7) {
      (*(u16 *)0x8004F142u) = 0x46;
      break;
    }
    goto LAB_80019d48;
  case 0x2c:
    if ((*(char *)0x8001005Cu) == '\0') {
      (*(short *)0x8004F144u) = 9;
      break;
    }
    goto LAB_80019c8c;
  case 0x2d:
LAB_80019c8c:
    (*(u16 *)0x8004F142u) = 99;
    break;
  case 0x2e:
    (*(short *)0x8004F144u) = 0xe;
    break;
  case 0x2f:
  case 0x34:
    (*(u16 *)0x8004F142u) = 0x5a;
    break;
  case 0x32:
    (*(short *)0x8004F144u) = 0xf;
    break;
  case 0x33:
    (*(short *)0x8004F144u) = 7;
    (*(u16 *)0x8004F142u) = 0x3f;
    break;
  case 0x37:
    ending_80019780(0,((u8 *)P(P(*(u32 *)0x8004F12Cu))),((u8 *)0x80010000u),0x800,0);
    uVar3 = ending_80019780(0,((u8 *)P(P(*(u32 *)0x8004F12Cu))),((u8 *)0x80010000u),0x800,1);
    if ((uVar3 & 0xffff) == 0) goto LAB_80019d38;
LAB_80019d48:
    (*(u16 *)0x8004F142u) = 0x38;
    break;
  case 0x3c:
    (*(short *)0x8004F144u) = 0x1a;
  }
LAB_80019de0:
  sVar1 = ending_8001A364((int)(*(short *)0x8004F144u),param_1);
  (*(u16 *)0x8004F142u) = (*(u16 *)0x8004F142u) + sVar1;
  return 0;
}

/* PS1 0x80019E14 */
u32 ending_80019E14(short *param_1,u16 *param_2)
{
  short sVar1;
  int iVar2;
  u32 uVar3;
  short sVar4;
  u16 uVar5;
  sVar4 = *param_1;
  uVar5 = *param_2;
  if (0x5c < (u32)(int)sVar4) {
LAB_80019f5c:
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
    iVar2 = ending_80019488();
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
        (*(u16 *)0x8004F140u) = 0;
        sVar4 = 0x1e;
      }
    }
    break;
  default:
    goto LAB_80019f5c;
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
    uVar3 = ending_800195AC();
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

/* PS1 0x80019F78 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 ending_80019F78(short param_1)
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
    if (((u_long *)P(P(*(u32 *)0x8004F134u))) == (u_long *)P(0x0)) {
      *(u32 *)0x8004F134u /*=A()*/ = ending_8001324C(0x8000);
      FRAME(RECT, 0).x = 0x3c0;
      FRAME(RECT, 0).y = 0x100;
      FRAME(RECT, 0).w = 0x40;
      FRAME(RECT, 0).h = 0x100;
      StoreImage(&FRAME(RECT, 0),((u_long *)P(P(*(u32 *)0x8004F134u))));
      DrawSync(0);
      *(u32 *)0x8004F138u /*=A()*/ = ending_80015AAC((((u32 *)0x80046A30u))[(*(u8 *)0x8001005Eu)]);
      ending_8001A364(0,0);
      iVar3 = ending_80013780((int)((u32 *)P(P(*(u32 *)0x8004F138u))));
      while (iVar3 = iVar3 + -1, -1 < iVar3) {
        pbVar5 = (u8 *)P((int)((u32 *)P(P(*(u32 *)0x8004F138u))) + iVar3);
        bVar1 = *pbVar5;
        if ((bVar1 < 0x20) || (bVar1 == 0x5c)) {
          *pbVar5 = 0;
        }
        else if (bVar1 == 0x2e) {
          pbVar5[1] = 0;
        }
      }
      puVar4 = ending_80015AAC(((char *)0x800119F4u /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\mcard.tim" */));
      ending_80015614((int)puVar4,&GStack_38);
      ending_800153E8((int)puVar4);
      *(u32 *)0x8004F13Cu /*=A()*/ = ending_80014BB8((u32 *)P(0x0),(u16 *)P(&GStack_38));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F13Cu)))[1].coord.t + 6) = 0xffc4;
      puVar4 = ending_80015AAC((((u32 *)0x80046A3Cu))[(*(u8 *)0x8001005Eu)]);
      ending_80015614((int)puVar4,&GStack_38);
      ending_800153E8((int)puVar4);
      *(u32 *)0x80084B90u /*=A()*/ = ending_80014BB8((u32 *)P(0x0),(u16 *)P(&GStack_38));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))[1].coord.t + 10) =
           *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))[1].coord.t + 10) >> 1;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))[1].workm.m[2][1] = GStack_38.ph >> 2;
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))[1].coord.t + 6) = 0x3c;
      *(u32 *)0x80084B94u /*=A()*/ = ending_80014BB8(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))->flg,(u16 *)P(0x0));
      *(char *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B94u)))[1].workm.m[0] + 3) =
           *(char *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B94u)))[1].workm.m[0] + 3) + (char)(GStack_38.ph >> 1);
      *(u32 *)0x80084B98u /*=A()*/ = ending_80014BB8(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))->flg,(u16 *)P(0x0));
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))[1].coord.t[2] >> 1) - 0x14;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u)))[1].workm.m[2][0] = (u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u)))[1].coord.t[2] >> 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u)))[1].coord.t + 1) = 0xffec;
      *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u)))[1].workm.m[0] + 1) = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u)))[1].workm.m[0][1] + '\x14';
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u)))[1].coord.t[0] | 0x30000000;
      *(u32 *)0x80084B9Cu /*=A()*/ = ending_80014BB8(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))->flg,(u16 *)P(0x0));
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u)))[1].coord.t[2] >> 1) - 0x14;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu)))[1].workm.m[2][0] = (u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu)))[1].coord.t[2] >> 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu)))[1].coord.t + 1) = 0x1c;
      *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu)))[1].workm.m[0] + 1) =
           (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu)))[1].workm.m[0][1] + (char)(GStack_38.pw >> 1) * '\x04' + '\x14';
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu)))[1].coord.t[0] | 0x30000000;
      puVar4 = ending_80015AAC(((char *)0x80011A94u /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\xtosel.tim" */));
      ending_80015614((int)puVar4,&GStack_38);
      ending_800153E8((int)puVar4);
      *(u32 *)0x80084BA0u /*=A()*/ = ending_80014BB8((u32 *)P(0x0),(u16 *)P(&GStack_38));
      uVar2 = 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80084BA0u)))[1].coord.t + 1) = 2;
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084BA0u)))[1].coord.t + 6) = 0x5a;
    }
  }
  else {
    FRAME(RECT, 0).x = 0x3c0;
    FRAME(RECT, 0).y = 0x100;
    FRAME(RECT, 0).w = 0x40;
    FRAME(RECT, 0).h = 0x100;
    LoadImage(&FRAME(RECT, 0),((u_long *)P(P(*(u32 *)0x8004F134u))));
    DrawSync(0);
    ending_80013678((int)((u_long *)P(P(*(u32 *)0x8004F134u))));
    *(u32 *)0x8004F134u /*=A()*/ = (u_long *)P(0x0);
    ending_80013678((int)((u32 *)P(P(*(u32 *)0x8004F138u))));
    ending_80013678((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8004F13Cu))));
    ending_80013678((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B90u))));
    ending_80013678((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B94u))));
    ending_80013678((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B98u))));
    ending_80013678((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084B9Cu))));
    ending_80013678((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80084BA0u))));
    uVar2 = 0;
  }
  return uVar2;
}

