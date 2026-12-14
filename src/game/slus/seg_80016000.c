/* SLUS_007.06 0x80016000-0x80018000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/slus_globals.h"

/* PS1 0x80016164 */
u32 slus_80016164(short *param_1,int param_2)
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
    slus_80019DC8(((char *)0x8001121Cu /* "bad archive index %d" */),param_2,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    uVar1 = *(u32 *)P(param_1 + param_2 * 2 + 2);
  }
  return uVar1;
}

/* PS1 0x80016208 */
u32 slus_80016208(int param_1)
{
  u32 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  int iVar4;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (((u32 *)P(P(*(u32 *)0x8004C2C8u))) == (u32 *)P(0x0)) {
    *(u32 *)0x8004C2C8u /*=A()*/ = slus_800155A8(((char *)0x80011234u /* "K:\\WORK\\CDIMAGE\\IMAGE\\models.arc" */));
  }
  puVar1 = ((u32 *)P(P(*(u32 *)0x8004C2C8u)));
  if (*(short *)P((int)((u32 *)P(P(*(u32 *)0x8004C2C8u))) + 2) == 0) {
    iVar4 = 0;
    if (0 < (short)*D_8004C2C8) {
      puVar3 = ((u32 *)P(P(*(u32 *)0x8004C2C8u)));
      do {
        iVar4 = iVar4 + 1;
        puVar3[1] = (int)puVar1 + puVar3[1] + 4;
        puVar3 = puVar3 + 1;
      } while (iVar4 < (short)*puVar1);
    }
    *(short *)P((int)puVar1 + 2) = 1;
  }
  if ((param_1 < 0) || ((short)*puVar1 <= param_1)) {
    slus_80019DC8(((char *)0x8001121Cu /* "bad archive index %d" */),param_1,in_a2,in_a3);
    uVar2 = 0;
  }
  else {
    uVar2 = puVar1[param_1 + 1];
  }
  return uVar2;
}

/* PS1 0x800162DC */
void Slus_RunProgram(int param_1)
{
  char *pcVar1;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_1 == 0x11) {
    pcVar1 = ((char *)0x80011274u /* "cdrom:\\TENCHU\\MAIN.EXE;1" */);
LAB_80016340:
    Slus_ExecViaRun((int)pcVar1,((u8 *)0x801FFFF0u),0);
  }
  else {
    if (param_1 < 0x12) {
      if (param_1 == 0x10) {
        pcVar1 = ((char *)0x80011258u /* "cdrom:\\TENCHU\\MENU.EXE;1" */);
        goto LAB_80016340;
      }
    }
    else if (param_1 == 0x12) {
      pcVar1 = ((char *)0x80011290u /* "cdrom:\\TENCHU\\ENDING.EXE;1" */);
      goto LAB_80016340;
    }
    slus_80019DC8(((char *)0x800112ACu /* "bad process id %x" */),param_1,in_a2,in_a3);
    Slus_RunProgram(0x10);
  }
  return;
}

/* PS1 0x80016378 */
void slus_80016378(void)
{
  SsSetMVol(0x7f,0x7f);
  slus_8001686C((*(u8 *)0x8001005Au),(*(u8 *)0x8001005Au));
  return;
}

/* PS1 0x800163AC */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void slus_800163AC(u32 param_1,short param_2)
{
  u8 __frame[240] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u_char uVar1;
  u_char uVar2;
  int iVar3;
  int iVar4;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  CdlLOC aCStack_28 [2];
  CdlLOC aCStack_20 [2];
  if (param_1 < 0x1f) {
    iVar4 = param_1 * 0xc;
    sprintf(FRAME_ARR(char, 200, 0),((char *)0x800117B4u /* "\\TENCHU\\XA\\%s;1" */),*(u32 *)P(((u8 *)0x800112C0u) + iVar4));
    SsSetMVol(0x7f,0x7f);
    slus_8001686C((*(u8 *)0x8001005Au),(*(u8 *)0x8001005Au));
    uVar1 = (((u8 *)0x800112C5u))[iVar4];
    uVar2 = (((u8 *)0x800112C6u))[iVar4];
    memset(&aCStack_28[0].minute,'\0',4);
    aCStack_28[0].minute = uVar1;
    aCStack_28[0].second = uVar2;
    iVar3 = CdPosToInt(aCStack_28);
    CdIntToPos(iVar3 * 2 + 0x96,aCStack_28);
    uVar1 = (((u8 *)0x800112C7u))[iVar4];
    uVar2 = (((u8 *)0x800112C8u))[iVar4];
    memset(&aCStack_20[0].minute,'\0',4);
    aCStack_20[0].minute = uVar1;
    aCStack_20[0].second = uVar2;
    iVar3 = CdPosToInt(aCStack_20);
    CdIntToPos(iVar3 * 2 + 0x96,aCStack_20);
    iVar3 = slus_80016AE4(FRAME_ARR(char, 200, 0),aCStack_28,aCStack_20,(((u8 *)0x800112C4u))[iVar4],param_2);
    if (iVar3 == 0) {
      slus_80019DC8(((char *)0x800117C4u /* "playmusic fail %s  chan %d  id %d" */),FRAME_ARR(char, 200, 0),(u32)(u8)(((u8 *)0x800112C4u))[iVar4]
                   ,param_1);
    }
  }
  else {
    slus_80019DC8(((char *)0x800117A4u /* "bad music no" */),param_1,in_a2,in_a3);
    slus_80016C4C();
  }
  return;
}

/* PS1 0x80016510 */
u8 * slus_80016510(u8 *param_1,u32 param_2)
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

/* PS1 0x80016554 */
void slus_80016554(u32 param_1)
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
  CdlLOC aCStack_30 [2];
  CdlLOC aCStack_28 [2];
  memset(&aCStack_30[0].minute,'\0',4);
  uVar5 = 4;
  memset(&aCStack_28[0].minute,'\0',4);
  if (((*(u8 *)0x80010048u) & 8) == 0) {
    pbVar7 = ((u8 *)0x8001147Cu);
    bVar1 = (*(u8 *)0x8001147Cu);
    while (bVar1 != 0xff) {
      if (param_1 == *pbVar7) goto LAB_80016688;
      pbVar7 = pbVar7 + 6;
      bVar1 = *pbVar7;
    }
LAB_80016684:
    pbVar7 = (u8 *)P(0x0);
  }
  else {
    pbVar4 = (u8 *)P((char *)0x8001167Cu);
    pbVar7 = (u8 *)P(0x0);
    if ((*(char *)0x8001167Cu) != -1) {
      do {
        pbVar7 = pbVar4;
        if (param_1 == *pbVar4) goto LAB_800165f0;
        pbVar7 = pbVar4 + 6;
        pbVar4 = pbVar4 + 6;
      } while (*pbVar7 != 0xff);
      pbVar7 = (u8 *)P(0x0);
    }
LAB_800165f0:
    pcVar8 = ((u8 *)P(P(*(u32 *)0x8004C2D0u)));
    if (pbVar7 != (u8 *)P(0x0)) goto LAB_800166b0;
    pbVar7 = ((u8 *)0x8001147Cu);
    if ((*(u8 *)0x8001147Cu) == 0xff) goto LAB_80016684;
    do {
      if (param_1 == *pbVar7) goto LAB_80016688;
      pbVar4 = pbVar7 + 6;
      pbVar7 = pbVar7 + 6;
    } while (*pbVar4 != 0xff);
    pbVar7 = (u8 *)P(0x0);
  }
LAB_80016688:
  pcVar8 = ((u8 *)P(P(*(u32 *)0x8004C2CCu)));
  if (pbVar7 == (u8 *)P(0x0)) {
    slus_80019DC8(((char *)0x800117E8u /* "bad voice no %d" */),param_1,uVar5,in_a3);
    slus_80016C4C();
    return;
  }
LAB_800166b0:
  uVar6 = (u32)(*(u8 *)0x8001005Bu) + (*(u8 *)0x8001005Bu) / 5;
  if (0x7e < uVar6) {
    uVar6 = 0x7f;
  }
  SsSetMVol(0x7f,0x7f);
  slus_8001686C((char)uVar6,(char)uVar6);
  bVar1 = pbVar7[2];
  bVar2 = pbVar7[3];
  memset(&aCStack_30[0].minute,'\0',4);
  aCStack_30[0].minute = bVar1;
  aCStack_30[0].second = bVar2;
  iVar3 = CdPosToInt(aCStack_30);
  CdIntToPos(iVar3 * 2 + 0x96,aCStack_30);
  bVar1 = pbVar7[4];
  bVar2 = pbVar7[5];
  memset(&aCStack_28[0].minute,'\0',4);
  aCStack_28[0].minute = bVar1;
  aCStack_28[0].second = bVar2;
  iVar3 = CdPosToInt(aCStack_28);
  CdIntToPos(iVar3 * 2 + 0x96,aCStack_28);
  iVar3 = slus_80016AE4(pcVar8,aCStack_30,aCStack_28,pbVar7[1],0);
  if (iVar3 == 0) {
    slus_80019DC8(((char *)0x800117F8u /* "playvoice fail %s  chan %d  id %d" */),pcVar8,(u32)pbVar7[1],param_1);
  }
  return;
}

/* PS1 0x800167C8 */
void slus_800167C8(u32 param_1)
{
  if ((int)param_1 < 100) {
    slus_80016554(param_1);
  }
  else {
    slus_800163AC(param_1 - 100,1);
  }
  return;
}

/* PS1 0x80016804 */
void slus_80016804(int param_1)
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
    uVar1 = (u16)(*(u8 *)0x80043B95u);
    uVar2 = (u16)(*(u8 *)0x80043B96u);
  }
  SsSetSerialVol('\0',uVar1,uVar2);
  return;
}

/* PS1 0x8001686C */
void slus_8001686C(u8 param_1,u8 param_2)
{
  (*(u8 *)0x80043B95u) = param_1;
  (*(u8 *)0x80043B96u) = param_2;
  return;
}

/* PS1 0x80016880 */
int slus_80016880(void)
{
  u8 bVar1;
  int iVar2;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  iVar2 = 1;
  if (((*(u8 *)0x80043B97u) & 1) != 0) {
    bVar1 = slus_800168E8();
    if (CONCAT31(extraout_var,bVar1) == 0) {
      iVar2 = -1;
    }
    else {
      iVar2 = (*(int *)0x80043B88u) - (*(int *)0x80043B84u);
    }
  }
  return iVar2;
}

/* PS1 0x800168E8 */
u8 slus_800168E8(void)
{
  return (*(u8 *)0x80043B94u) & 0x20;
}

/* PS1 0x800168F8 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void slus_800168F8(void)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  if ((*(char *)0x80043B98u) == '\x1b') {
    CdIntToPos((*(int *)0x80043B84u),(CdlLOC *)P(FRAME_ARR(u8, 11, 5) + 3));
    if ((((*(u8 *)0x80043B97u) & 1) == 0) ||
       (iVar1 = CdControl('\x1b',(u_char *)P(FRAME_ARR(u8, 11, 5) + 3),(u_char *)P(0x0)), iVar1 != 0)) {
      (*(char *)0x80043B98u) = 0;
      SsSetSerialAttr('\0','\0','\x01');
      SsSetSerialVol('\0',(u16)(*(u8 *)0x80043B95u),(u16)(*(u8 *)0x80043B96u));
      return;
    }
    return;
  }
  if ((*(short *)0x80043B92u) < 10) {
    (*(short *)0x80043B92u) = (*(short *)0x80043B92u) + 1;
    return;
  }
  (*(short *)0x80043B92u) = 0;
  iVar1 = CdSync(1,FRAME_ARR(u8, 5, 0));
  iVar2 = CdLastCom();
  if (iVar1 == 2) {
    if (iVar2 == 9) {
      return;
    }
    if (iVar2 == 0x11) {
      (*(int *)0x80043B88u) = CdPosToInt((CdlLOC *)P(FRAME_ARR(u8, 11, 5)));
      if ((((*(u8 *)0x80043B94u) & 0x20) != 0) &&
         (((*(int *)0x80043B8Cu) < (*(int *)0x80043B88u) || ((*(int *)0x80043B88u) < (*(int *)0x80043B84u) + -300)))) {
        if ((*(short *)0x80043B90u) != 1) {
          SsSetSerialAttr('\0','\0','\x01');
          SsSetSerialVol('\0',0,0);
          slus_8001957C('\t',(u_char *)P(0x0),(u_char *)P(0x0));
          (*(u8 *)0x80043B94u) = 0;
          return;
        }
        goto LAB_80016a50;
      }
      CdControl('\x01',(u_char *)P(0x0),FRAME_ARR(u8, 5, 0));
      (*(u8 *)0x80043B94u) = FRAME_ARR(u8, 5, 0)[0];
    }
    CdControlF('\x11',(u_char *)P(0x0));
  }
  else {
    if (iVar1 != 5) {
      return;
    }
LAB_80016a50:
    (*(char *)0x80043B98u) = '\x1b';
    (*(short *)0x80043B92u) = 0;
    (*(u8 *)0x80043B94u) = 0;
  }
  return;
}

/* PS1 0x80016AE4 */
u32
slus_80016AE4(char *param_1,CdlLOC *param_2,CdlLOC *param_3,u8 param_4,u16 param_5)
{
  CdlFILE *pCVar1;
  int iVar2;
  CdlFILE CStack_48;
  u_char uStack_30;
  u8 uStack_2f;
  u_char auStack_28 [8];
  if (((*(u8 *)0x80043B97u) & 1) != 0) {
    slus_80016C4C();
    pCVar1 = CdSearchFile(&CStack_48,param_1);
    if (pCVar1 != (CdlFILE *)P(0x0)) {
      (*(u16 *)0x80043B90u) = param_5;
      (*(int *)0x80043B84u) = CdPosToInt(&CStack_48.pos);
      (*(int *)0x80043B84u) = (*(int *)0x80043B84u) + 0x96;
      if (param_3 == (CdlLOC *)P(0x0)) {
        (*(int *)0x80043B8Cu) = (*(int *)0x80043B84u) + (CStack_48.size >> 0xb);
      }
      else {
        (*(int *)0x80043B8Cu) = CdPosToInt(param_3);
        (*(int *)0x80043B8Cu) = (*(int *)0x80043B84u) + (*(int *)0x80043B8Cu);
      }
      if (param_2 != (CdlLOC *)P(0x0)) {
        iVar2 = CdPosToInt(param_2);
        (*(int *)0x80043B84u) = (*(int *)0x80043B84u) + iVar2;
      }
      auStack_28[0] = 0xc9;
      slus_8001957C('\x0e',auStack_28,(u_char *)P(0x0));
      VSync(3);
      (*(u8 *)0x80043B98u) = 0x1b;
      (*(u16 *)0x80043B92u) = 0;
      (*(u8 *)0x80043B94u) = 0;
      uStack_30 = '\x01';
      uStack_2f = param_4;
      slus_8001957C('\r',&uStack_30,(u_char *)P(0x0));
      VSyncCallback(PSX_CB(ADDR_slus_800168F8));
      return 1;
    }
  }
  return 0;
}

/* PS1 0x80016C4C */
void slus_80016C4C(void)
{
  if (((*(u8 *)0x80043B97u) & 1) != 0) {
    SsSetSerialAttr('\0','\0','\x01');
    SsSetSerialVol('\0',0,0);
    VSyncCallback(NULL);
    slus_8001957C('\t',(u_char *)P(0x0),(u_char *)P(0x0));
    CdFlush();
    (*(u32 *)0x80043B88u) = 0xfffffffe;
    (*(u8 *)0x80043B94u) = 0;
  }
  return;
}

/* PS1 0x80016D74 */
void slus_80016D74(u32 param_1,u8 param_2,u8 param_3)
{
  int iVar1;
  iVar1 = ((int)param_1 >> 4) * 0x30 + (param_1 & 3) * 0xc;
  if ((*(char *)0x8001005Du) == '\0') {
    (((u8 *)0x80070BE0u))[iVar1 + 7] = 0;
    (((u8 *)0x80070BE0u))[iVar1 + 8] = 0;
  }
  else {
    (((u8 *)0x80070BE0u))[iVar1 + 7] = param_2;
    (((u8 *)0x80070BE0u))[iVar1 + 8] = param_3;
  }
  return;
}

/* PS1 0x80016DD8 */
void slus_80016DD8(u32 param_1,char *param_2)
{
  char cVar1;
  char cVar2;
  u16 uVar3;
  u16 uVar4;
  u8 uVar5;
  int iVar6;
  u16 *puVar7;
  int iVar8;
  if ((u8)param_2[1] >> 4 == 8) {
    iVar6 = 0;
    iVar8 = 2;
    do {
      slus_80016DD8(param_1 + iVar6,param_2 + iVar8);
      iVar6 = iVar6 + 1;
      iVar8 = iVar8 + 8;
    } while (iVar6 < 4);
  }
  else {
    puVar7 = (u16 *)P(((u8 *)0x80070BE0u) + ((int)param_1 >> 4) * 0x30 + (param_1 & 3) * 0xc);
    if (*param_2 == '\0') {
      cVar1 = param_2[2];
      cVar2 = param_2[3];
      puVar7[2] = 0;
      puVar7[1] = 0;
      uVar4 = ~CONCAT11(cVar1,cVar2);
      *puVar7 = uVar4;
      uVar3 = 0x2d;
      if (((uVar4 & 0x2000) != 0) || (uVar3 = 0xffd3, (uVar4 & 0x8000) != 0)) {
        puVar7[1] = uVar3;
      }
      uVar4 = 0x2d;
      if (((*puVar7 & 0x4000) != 0) || (uVar4 = 0xffd3, (*puVar7 & 0x1000) != 0)) {
        puVar7[2] = uVar4;
      }
      if ((u8)param_2[1] >> 4 == 7) {
        *(u8 *)P(puVar7 + 3) = 1;
      }
      else {
        *(u8 *)P(puVar7 + 3) = 0;
      }
      iVar6 = PadInfoMode(param_1,2,0);
      if (iVar6 == 0) {
        uVar5 = *(u8 *)P((int)puVar7 + 7);
                    /* Possible PsyQ macro: setLineF2() */
        *(u8 *)P((int)puVar7 + 9) = 0x40;
      }
      else {
        uVar5 = (u8)puVar7[4];
        *(u8 *)P((int)puVar7 + 9) = *(u8 *)P((int)puVar7 + 7);
      }
      *(u8 *)P(puVar7 + 5) = uVar5;
      iVar6 = PadGetState(param_1);
      if (iVar6 == 1) {
        *(u8 *)P((int)puVar7 + 0xb) = 0;
      }
      if (*(char *)P((int)puVar7 + 0xb) == '\0') {
        PadSetAct(param_1,(u8 *)P((int)puVar7 + 9),2);
        if (iVar6 != 2) {
          if (iVar6 != 6) {
            return;
          }
          PadSetActAlign(param_1,((u8 *)0x8004C2D4u));
        }
        *(u8 *)P((int)puVar7 + 0xb) = 1;
      }
    }
    else {
      *puVar7 = 0;
      puVar7[1] = 0;
      puVar7[2] = 0;
    }
  }
  return;
}

/* PS1 0x80016FB4 */
void slus_80016FB4(u32 param_1,u32 param_2,u32 param_3,u32 param_4)
{
  (*(u32 *)0x80070C44u) = 0;
  (*(u32 *)0x80070C40u) = param_2;
  (*(u32 *)0x80070C48u) = param_3;
  (*(u32 *)0x80070C4Cu) = param_4;
  return;
}

/* PS1 0x80016FD0 */
void slus_80016FD0(void)
{
  int iVar1;
  slus_80016DD8(0,((u8 *)0x80070B98u));
  slus_80016DD8(0x10,((u8 *)0x80070BBAu));
  iVar1 = (*(int *)0x80070C48u) - (*(int *)0x80070C44u);
  if (iVar1 < 1) {
    if (iVar1 + (*(int *)0x80070C4Cu) < 1) {
      (*(u8 *)0x80070BE7u) = 0;
      (*(u8 *)0x80070BE8u) = 0;
      (*(int *)0x80070C44u) = (*(int *)0x80070C44u) + 1;
      return;
    }
    iVar1 = (*(int *)0x80070C40u) * (iVar1 + (*(int *)0x80070C4Cu));
    if ((*(int *)0x80070C4Cu) == 0) {
      trap(0x1c00);
    }
    if (((*(int *)0x80070C4Cu) == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    if ((*(char *)0x8001005Du) == '\0') {
      (*(u8 *)0x80070BE7u) = 0;
      (*(u8 *)0x80070BE8u) = 0;
    }
    else {
      (*(u8 *)0x80070BE7u) = 0;
      (*(u8 *)0x80070BE8u) = (u8)(iVar1 / (*(int *)0x80070C4Cu));
    }
  }
  else {
    iVar1 = (*(int *)0x80070C40u) * ((*(int *)0x80070C48u) - iVar1);
    if ((*(int *)0x80070C48u) == 0) {
      trap(0x1c00);
    }
    if (((*(int *)0x80070C48u) == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    if ((*(char *)0x8001005Du) == '\0') {
      (*(u8 *)0x80070BE7u) = 0;
      (*(u8 *)0x80070BE8u) = 0;
    }
    else {
      (*(u8 *)0x80070BE7u) = 1;
      (*(u8 *)0x80070BE8u) = (u8)(iVar1 / (*(int *)0x80070C48u));
    }
  }
  (*(int *)0x80070C44u) = (*(int *)0x80070C44u) + 2;
  return;
}

/* PS1 0x80017144 */
void slus_80017144(void)
{
  if ((*(char *)0x80070BE6u) == '\0') {
    (*(u8 *)0x80010047u) = (*(u8 *)0x80010047u) & 0xfe;
  }
  else {
    (*(u8 *)0x80010047u) = (*(u8 *)0x80010047u) | 1;
  }
  return;
}

/* PS1 0x80017178 */
u16 slus_80017178(u32 param_1)
{
  slus_80016FD0();
  return *(u16 *)P(((u8 *)0x80070BE0u) + ((int)param_1 >> 4) * 0x30 + (param_1 & 3) * 0xc);
}

/* PS1 0x800171D4 */
void slus_800171D4(short param_1,u16 *param_2,u16 *param_3)
{
  *param_2 = *(u16 *)P(param_1 * 0x30 + -0x7ff8f41e);
  *param_3 = *(u16 *)P(param_1 * 0x30 + -0x7ff8f41c);
  return;
}

/* PS1 0x8001721C */
int slus_8001721C(short param_1)
{
  return (int)*(short *)P(((u8 *)0x80070BE0u) + param_1 * 0x30);
}

/* PS1 0x80017254 */
int slus_80017254(u16 *param_1,u16 param_2)
{
  u16 uVar1;
  int iVar2;
  int iVar3;
  uVar1 = param_1[3];
  if (((short)param_1[3] < 6) &&
     (param_1[3] = uVar1 + 1, (int)((u32)(u16)(uVar1 + 1) << 0x10) < 0)) {
    param_2 = 0;
  }
  uVar1 = *param_1;
  *param_1 = param_2;
  param_1[1] = uVar1;
  param_1[2] = param_2 & ~uVar1;
  if ((param_1[1] != *param_1) && (*param_1 != 0)) {
    iVar3 = 3;
    if (5 < (short)param_1[3]) {
      param_1[4] = 0;
    }
    do {
      iVar2 = (iVar3 << 0x10) >> 0xf;
      iVar3 = iVar3 + -1;
      *(u16 *)P((int)param_1 + iVar2 + 8) = *(u16 *)P((int)param_1 + iVar2 + 6);
    } while (0 < iVar3 * 0x10000);
    param_1[3] = 0;
    param_1[4] = *param_1;
  }
  return (int)(short)param_2;
}

/* PS1 0x80017300 */
int slus_80017300(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  u8 *puVar4;
  int iVar5;
  int iVar6;
  iVar1 = 0;
  puVar4 = ((u8 *)P(P(*(u32 *)0x80043C0Cu)));
  while( true ) {
    if (puVar4 == (u8 *)P(0x0)) {
      return 0;
    }
    iVar2 = *(int *)P((int)((u32 *)0x80043C0Cu) + ((iVar1 << 0x10) >> 0xe));
    iVar6 = 0;
    iVar5 = iVar2 + 2;
    if (*(short *)P(iVar2 + 2) == -1) break;
    do {
      iVar2 = (iVar6 << 0x10) >> 0xf;
      iVar3 = iVar6 + 1;
      if (*(short *)P(iVar2 + iVar5) != *(short *)P(iVar2 + param_1 + 8)) break;
      iVar6 = iVar3;
    } while (*(short *)P((iVar3 * 0x10000 >> 0xf) + iVar5) != -1);
    if (*(short *)P(((iVar6 << 0x10) >> 0xf) + iVar5) == -1) break;
    puVar4 = ((u8 *)P(*(u32 *)P((int)((u32 *)0x80043C0Cu) + ((iVar1 + 1) * 0x10000 >> 0xe))));
    iVar1 = iVar1 + 1;
  }
  iVar6 = 3;
  do {
    iVar2 = ((iVar6 << 0x10) >> 0xf) + param_1;
    iVar6 = iVar6 + -1;
    *(u16 *)P(iVar2 + 8) = *(u16 *)P(iVar2 + 6);
  } while (0 < iVar6 * 0x10000);
  *(u16 *)P(param_1 + 8) = 0;
  return (int)*((short *)P(*(u32 *)P((int)((u32 *)0x80043C0Cu) + ((iVar1 << 0x10) >> 0xe))));
}

/* PS1 0x80017418 */
int slus_80017418(int param_1,short param_2)
{
  u16 uVar1;
  int iVar2;
  u16 *puVar3;
  short sVar4;
  int iVar5;
  u16 *puVar6;
  iVar5 = 0;
  if (((u8 *)P(P(*(u32 *)0x80043C0Cu))) != (u8 *)P(0x0)) {
    do {
      puVar3 = ((u16 *)P(*(u32 *)P((int)((u32 *)0x80043C0Cu) + ((iVar5 << 0x10) >> 0xe))));
      iVar5 = iVar5 + 1;
      if ((u32)*puVar3 == (int)param_2) {
        puVar6 = puVar3 + 1;
        iVar5 = 0;
        sVar4 = 0;
        uVar1 = puVar3[1];
        while (uVar1 != 0xffff) {
          iVar5 = iVar5 + 1;
          sVar4 = (short)iVar5;
          uVar1 = *(u16 *)P((iVar5 * 0x10000 >> 0xf) + (int)puVar6);
        }
        iVar5 = 1;
        if (1 < sVar4) {
          do {
            iVar2 = iVar5 << 0x10;
            iVar5 = iVar5 + 1;
            iVar2 = iVar2 >> 0xf;
            *(u16 *)P(param_1 + iVar2 + 6) = *(u16 *)P(iVar2 + (int)puVar6);
          } while (iVar5 * 0x10000 >> 0x10 < (int)sVar4);
        }
        *(u16 *)P(param_1 + 6) = 1;
        return (int)(short)*puVar6;
      }
    } while (*(int *)P((int)((u32 *)0x80043C0Cu) + (iVar5 * 0x10000 >> 0xe)) != 0);
  }
  return 0;
}

/* PS1 0x80017D0C */
void slus_80017D0C(void)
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

/* PS1 0x80017D98 */
u32 * slus_80017D98(u32 *param_1)
{
  short sVar1;
  u32 *puVar2;
  u32 *puVar3;
  u32 uVar4;
  if (param_1 == (u32 *)P(0x0)) {
    puVar2 = (u32 *)P(0x0);
  }
  else {
    puVar2 = slus_80012D48(8);
    sVar1 = SsVabOpenHead((u8 *)P(param_1),-1);
    *(short *)P(puVar2) = sVar1;
    if (sVar1 == -1) {
      slus_80013598(((u8 *)0x80011834u));
    }
    uVar4 = ((int)((u32)*(u16 *)P((int)param_1 + 0x12) << 0x10) >> 7) + 0xa20;
    *(u16 *)P((int)puVar2 + 2) = *(u16 *)P((int)param_1 + 0x12);
    SsVabTransBody((u8 *)P((int)param_1 + uVar4),(short)*puVar2);
    SsVabTransCompleted(1);
    puVar3 = slus_80012F18(param_1,uVar4);
    puVar2[1] = (u32)puVar3;
    puVar2 = slus_80013288(puVar2);
  }
  return puVar2;
}

/* PS1 0x80017E54 */
void slus_80017E54(short *param_1)
{
  if (param_1 != (short *)P(0x0)) {
    SsUtAllKeyOff(0);
    SsVabClose(*param_1);
    slus_80013174(*(int *)P(param_1 + 2));
    slus_80013174((int)param_1);
  }
  return;
}

/* PS1 0x80017EA4 */
int slus_80017EA4(short *param_1,u16 param_2,u32 param_3)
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
    iVar4 = (*(short *)0x8004C2E8u) + 1;
    iVar4 = iVar4 + ((iVar4 / 6 + (iVar4 >> 0x1f) >> 2) - (iVar4 >> 0x1f)) * -0x18;
    (*(short *)0x8004C2E8u) = (short)iVar4;
    voll = (short)((param_3 & 0x7f) * (u32)(*(u8 *)0x8001005Bu) >> 7);
    uVar1 = SsUtKeyOnV((short)((u32)(iVar4 * 0x10000) >> 0x10),*param_1,(short)param_2 >> 4,
                       param_2 & 0xf,0x24,0,voll,voll);
    if (-1 < (int)((u32)uVar1 << 0x10)) {
      SsUtAutoPan((*(short *)0x8004C2E8u),0x40,(short)((0x40 - uVar3) * 0x10000 >> 0x10),1);
      return (int)(*(short *)0x8004C2E8u);
    }
  }
  return -1;
}

/* PS1 0x80017FC4 */
void slus_80017FC4(short param_1)
{
  if (param_1 < 0) {
    SsUtAllKeyOff(0);
  }
  else {
    SsUtKeyOffV(param_1);
  }
  return;
}

