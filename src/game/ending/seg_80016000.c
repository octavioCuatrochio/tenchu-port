/* ENDING.EXE 0x80016000-0x80018000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/ending_globals.h"

/* PS1 0x80016088 */
void ending_80016088(void)
{
  u32 *puVar1;
  int iVar2;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar3;
  GsIMAGE *pGVar4;
  puVar1 = ending_80015AAC(((char *)0x800111D8u /* "K:\\WORK\\CDIMAGE\\IMAGE\\images.arc" */));
  if ((short)*puVar1 < 0x3e) {
    ending_8001CACC(((char *)0x800111FCu /* "bad image file" */),in_a1,in_a2,in_a3);
  }
  iVar3 = 0;
  pGVar4 = (GsIMAGE *)P((u8 *)0x80073338u);
  do {
    iVar2 = ending_80016668((short *)P(puVar1),iVar3);
    ending_80015614(iVar2,pGVar4);
    ending_80015448(iVar2);
    iVar3 = iVar3 + 1;
    pGVar4 = pGVar4 + 1;
  } while (iVar3 < 0x3e);
  ending_80013678((int)puVar1);
  return;
}

/* PS1 0x80016138 */
u8 * ending_80016138(u32 param_1)
{
  u32 *puVar1;
  int iVar2;
  u8 *puVar3;
  GsIMAGE *in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar4;
  GsIMAGE *pGVar5;
  if ((*(char *)0x8004F0D0u) == '\0') {
    puVar1 = ending_80015AAC(((char *)0x800111D8u /* "K:\\WORK\\CDIMAGE\\IMAGE\\images.arc" */));
    if ((short)*puVar1 < 0x3e) {
      ending_8001CACC(((char *)0x800111FCu /* "bad image file" */),in_a1,in_a2,in_a3);
    }
    iVar4 = 0;
    pGVar5 = (GsIMAGE *)P((u8 *)0x80073338u);
    do {
      iVar2 = ending_80016668((short *)P(puVar1),iVar4);
      in_a1 = pGVar5;
      ending_80015614(iVar2,pGVar5);
      ending_80015448(iVar2);
      iVar4 = iVar4 + 1;
      pGVar5 = pGVar5 + 1;
    } while (iVar4 < 0x3e);
    ending_80013678((int)puVar1);
    (*(char *)0x8004F0D0u) = '\x01';
  }
  if (param_1 < 0x3e) {
    puVar3 = ((u8 *)0x80073338u) + param_1 * 0x1c;
  }
  else {
    ending_8001CACC(((char *)0x8001120Cu /* "bad image index" */),in_a1,in_a2,in_a3);
    puVar3 = ((u8 *)0x80073338u);
  }
  return puVar3;
}

/* PS1 0x8001623C */
int ending_8001623C(int param_1)
{
  int iVar1;
  int iVar2;
  GsIMAGE GStack_28;
  ending_80015614(param_1,&GStack_28);
  iVar1 = ending_80014F1C((u16 *)P(&GStack_28),0x140,0xf0);
  *(u16 *)P(iVar1 + 0x40) = 100;
  ending_80015448(param_1);
  iVar2 = 0;
  if (0 < (int)((u32)*(u16 *)P(iVar1 + 0x26) * (u32)*(u16 *)P(iVar1 + 0x28))) {
    do {
      *(short *)P(iVar2 * 2 + *(int *)P(iVar1 + 0x3c)) = (short)iVar2;
      iVar2 = iVar2 + 1;
    } while (iVar2 < (int)((u32)*(u16 *)P(iVar1 + 0x26) * (u32)*(u16 *)P(iVar1 + 0x28)));
  }
  return iVar1;
}

/* PS1 0x800162E0 */
void ending_800162E0(u16 *param_1,u32 *param_2)
{
  u16 uVar1;
  u_short uVar2;
  u32 tp;
  memset((u8 *)P(param_2),'\0',0x24);
  *(u8 *)P((int)param_2 + 0x16) = 0x80;
  *(u8 *)P((int)param_2 + 0x15) = 0x80;
  *(u8 *)P(param_2 + 5) = 0x80;
  *param_2 = 0;
  *(u16 *)P((int)param_2 + 0x1e) = 0x1000;
  *(u16 *)P(param_2 + 7) = 0x1000;
  if (param_1 != (u16 *)P(0x0)) {
    tp = *param_1 & 3;
    *param_2 = *param_2 | tp << 0x18;
    *(u16 *)P(param_2 + 2) = param_1[4] << (2 - tp & 0x1f);
    *(u16 *)P((int)param_2 + 10) = param_1[5];
    uVar2 = GetTPage(tp,0,(int)(short)param_1[2],(int)(short)param_1[3]);
    *(u_short *)P(param_2 + 3) = uVar2;
    *(u8 *)P((int)param_2 + 0xe) =
         (u8)((int)(short)param_1[2] << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
    *(char *)P((int)param_2 + 0xf) = (char)param_1[3];
    *(u16 *)P(param_2 + 4) = param_1[8];
    uVar1 = param_1[9];
    *(u16 *)P((int)param_2 + 0x1a) = *(u16 *)P((int)param_2 + 10) >> 1;
    *(u16 *)P(param_2 + 6) = (u16)param_2[2] >> 1;
    *(u16 *)P((int)param_2 + 0x12) = uVar1;
  }
  return;
}

/* PS1 0x800163FC */
void ending_800163FC(u16 *param_1,int param_2,short param_3,short param_4)
{
  u16 uVar1;
  u16 uVar2;
  u16 uVar3;
  u8 bVar4;
  u_short uVar5;
  char cVar6;
  int iVar7;
  char cVar8;
  u32 tp;
  short sVar9;
  short sVar10;
  SetPolyFT4(P(param_2));
  tp = *param_1 & 3;
  uVar5 = GetTPage(tp,1,(int)(short)param_1[2],(int)(short)param_1[3]);
  *(u_short *)P(param_2 + 0x16) = uVar5;
  uVar5 = GetClut((int)(short)param_1[8],(int)(short)param_1[9]);
  *(u_short *)P(param_2 + 0xe) = uVar5;
  uVar1 = param_1[2];
  cVar8 = (char)param_1[3];
  uVar2 = param_1[4];
  uVar3 = param_1[5];
  *(u8 *)P(param_2 + 4) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 5) = 0x7f;
  *(u8 *)P(param_2 + 6) = 0x7f;
  *(short *)P(param_2 + 8) = param_3;
  *(short *)P(param_2 + 10) = param_4;
  *(short *)P(param_2 + 0x12) = param_4;
  *(short *)P(param_2 + 0x18) = param_3;
  bVar4 = (u8)((int)(short)uVar1 << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
  iVar7 = (u32)uVar2 << (2 - tp & 0x1f);
  sVar9 = param_3 + (short)iVar7;
  sVar10 = param_4 + uVar3;
  cVar6 = bVar4 + (char)iVar7;
  *(char *)P(param_2 + 0xd) = cVar8;
  *(char *)P(param_2 + 0x15) = cVar8;
  cVar8 = cVar8 + (char)uVar3;
  *(short *)P(param_2 + 0x10) = sVar9;
  *(short *)P(param_2 + 0x1a) = sVar10;
  *(short *)P(param_2 + 0x20) = sVar9;
  *(short *)P(param_2 + 0x22) = sVar10;
  *(u8 *)P(param_2 + 0xc) = bVar4;
  *(char *)P(param_2 + 0x14) = cVar6;
  *(u8 *)P(param_2 + 0x1c) = bVar4;
  *(char *)P(param_2 + 0x1d) = cVar8;
  *(char *)P(param_2 + 0x24) = cVar6;
  *(char *)P(param_2 + 0x25) = cVar8;
  return;
}

/* PS1 0x80016520 */
void ending_80016520(u16 *param_1,int param_2,short param_3,short param_4)
{
  u16 uVar1;
  u16 uVar2;
  u16 uVar3;
  u8 bVar4;
  u_short uVar5;
  char cVar6;
  int iVar7;
  char cVar8;
  u32 tp;
  short sVar9;
  short sVar10;
  SetPolyGT4(P(param_2));
  tp = *param_1 & 3;
  uVar5 = GetTPage(tp,1,(int)(short)param_1[2],(int)(short)param_1[3]);
  *(u_short *)P(param_2 + 0x1a) = uVar5;
  uVar5 = GetClut((int)(short)param_1[8],(int)(short)param_1[9]);
  *(u_short *)P(param_2 + 0xe) = uVar5;
  uVar1 = param_1[2];
  cVar8 = (char)param_1[3];
  uVar2 = param_1[4];
  uVar3 = param_1[5];
  *(u8 *)P(param_2 + 4) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 5) = 0x7f;
  *(u8 *)P(param_2 + 6) = 0x7f;
  *(u8 *)P(param_2 + 0x10) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 0x11) = 0x7f;
  *(u8 *)P(param_2 + 0x12) = 0x7f;
  *(u8 *)P(param_2 + 0x1c) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 0x1d) = 0x7f;
  *(u8 *)P(param_2 + 0x1e) = 0x7f;
  *(u8 *)P(param_2 + 0x28) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 0x29) = 0x7f;
  *(u8 *)P(param_2 + 0x2a) = 0x7f;
  *(short *)P(param_2 + 8) = param_3;
  *(short *)P(param_2 + 10) = param_4;
  *(short *)P(param_2 + 0x16) = param_4;
  *(short *)P(param_2 + 0x20) = param_3;
  bVar4 = (u8)((int)(short)uVar1 << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
  iVar7 = (u32)uVar2 << (2 - tp & 0x1f);
  sVar9 = param_3 + (short)iVar7;
  sVar10 = param_4 + uVar3;
  cVar6 = bVar4 + (char)iVar7;
  *(char *)P(param_2 + 0xd) = cVar8;
  *(char *)P(param_2 + 0x19) = cVar8;
  cVar8 = cVar8 + (char)uVar3;
  *(short *)P(param_2 + 0x14) = sVar9;
  *(short *)P(param_2 + 0x22) = sVar10;
  *(short *)P(param_2 + 0x2c) = sVar9;
  *(short *)P(param_2 + 0x2e) = sVar10;
  *(u8 *)P(param_2 + 0xc) = bVar4;
  *(char *)P(param_2 + 0x18) = cVar6;
  *(u8 *)P(param_2 + 0x24) = bVar4;
  *(char *)P(param_2 + 0x25) = cVar8;
  *(char *)P(param_2 + 0x30) = cVar6;
  *(char *)P(param_2 + 0x31) = cVar8;
  return;
}

/* PS1 0x80016668 */
u32 ending_80016668(short *param_1,int param_2)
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
    ending_8001CACC(((char *)0x8001121Cu /* "bad archive index %d" */),param_2,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    uVar1 = *(u32 *)P(param_1 + param_2 * 2 + 2);
  }
  return uVar1;
}

/* PS1 0x8001670C */
u32 ending_8001670C(int param_1)
{
  u32 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  int iVar4;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (((u32 *)P(P(*(u32 *)0x8004F0D4u))) == (u32 *)P(0x0)) {
    *(u32 *)0x8004F0D4u /*=A()*/ = ending_80015AAC(((char *)0x80011234u /* "K:\\WORK\\CDIMAGE\\IMAGE\\models.arc" */));
  }
  puVar1 = ((u32 *)P(P(*(u32 *)0x8004F0D4u)));
  if (*(short *)P((int)((u32 *)P(P(*(u32 *)0x8004F0D4u))) + 2) == 0) {
    iVar4 = 0;
    if (0 < (short)*D_8004F0D4) {
      puVar3 = ((u32 *)P(P(*(u32 *)0x8004F0D4u)));
      do {
        iVar4 = iVar4 + 1;
        puVar3[1] = (int)puVar1 + puVar3[1] + 4;
        puVar3 = puVar3 + 1;
      } while (iVar4 < (short)*puVar1);
    }
    *(short *)P((int)puVar1 + 2) = 1;
  }
  if ((param_1 < 0) || ((short)*puVar1 <= param_1)) {
    ending_8001CACC(((char *)0x8001121Cu /* "bad archive index %d" */),param_1,in_a2,in_a3);
    uVar2 = 0;
  }
  else {
    uVar2 = puVar1[param_1 + 1];
  }
  return uVar2;
}

/* PS1 0x800167E0 */
void Ending_RunProgram(int param_1)
{
  char *pcVar1;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_1 == 0x11) {
    pcVar1 = ((char *)0x80011274u /* "cdrom:\\TENCHU\\MAIN.EXE;1" */);
LAB_80016844:
    Ending_ExecViaRun((int)pcVar1,((u8 *)0x801FFFF0u),0);
  }
  else {
    if (param_1 < 0x12) {
      if (param_1 == 0x10) {
        pcVar1 = ((char *)0x80011258u /* "cdrom:\\TENCHU\\MENU.EXE;1" */);
        goto LAB_80016844;
      }
    }
    else if (param_1 == 0x12) {
      pcVar1 = ((char *)0x80011290u /* "cdrom:\\TENCHU\\ENDING.EXE;1" */);
      goto LAB_80016844;
    }
    ending_8001CACC(((char *)0x800112ACu /* "bad process id %x" */),param_1,in_a2,in_a3);
    Ending_RunProgram(0x10);
  }
  return;
}

/* PS1 0x8001687C */
void ending_8001687C(void)
{
  SsSetMVol(0x7f,0x7f);
  ending_80016D70((*(u8 *)0x8001005Au),(*(u8 *)0x8001005Au));
  return;
}

/* PS1 0x800168B0 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void ending_800168B0(u32 param_1,short param_2)
{
  u8 __frame[240] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u_char uVar1;
  u_char uVar2;
  int iVar3;
  int iVar4;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  CdlLOC local_28 [2];
  CdlLOC local_20 [2];
  if (param_1 < 0x1f) {
    iVar4 = param_1 * 0xc;
    sprintf(FRAME_ARR(char, 200, 0),((char *)0x800117B4u /* "\\TENCHU\\XA\\%s;1" */),(((u32 *)0x800112C0u))[param_1 * 3]);
    SsSetMVol(0x7f,0x7f);
    ending_80016D70((*(u8 *)0x8001005Au),(*(u8 *)0x8001005Au));
    uVar1 = (((u8 *)0x800112C5u))[iVar4];
    uVar2 = (((u8 *)0x800112C6u))[iVar4];
    memset(&local_28[0].minute,'\0',4);
    local_28[0].minute = uVar1;
    local_28[0].second = uVar2;
    iVar3 = CdPosToInt(local_28);
    CdIntToPos(iVar3 * 2 + 0x96,local_28);
    uVar1 = (((u8 *)0x800112C7u))[iVar4];
    uVar2 = (((u8 *)0x800112C8u))[iVar4];
    memset(&local_20[0].minute,'\0',4);
    local_20[0].minute = uVar1;
    local_20[0].second = uVar2;
    iVar3 = CdPosToInt(local_20);
    CdIntToPos(iVar3 * 2 + 0x96,local_20);
    iVar3 = ending_80016FE8(FRAME_ARR(char, 200, 0),local_28,local_20,(((u8 *)0x800112C4u))[iVar4],param_2);
    if (iVar3 == 0) {
      ending_8001CACC(((char *)0x800117C4u /* "playmusic fail %s  chan %d  id %d" */),FRAME_ARR(char, 200, 0),(u32)(u8)(((u8 *)0x800112C4u))[iVar4]
                   ,param_1);
    }
  }
  else {
    ending_8001CACC(((char *)0x800117A4u /* "bad music no" */),param_1,in_a2,in_a3);
    ending_80017150();
  }
  return;
}

/* PS1 0x80016A14 */
u8 * ending_80016A14(u8 *param_1,u32 param_2)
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

/* PS1 0x80016A58 */
void ending_80016A58(u32 param_1)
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
      if (param_1 == *pbVar7) goto LAB_80016b8c;
      pbVar7 = pbVar7 + 6;
      bVar1 = *pbVar7;
    }
LAB_80016b88:
    pbVar7 = (u8 *)P(0x0);
  }
  else {
    pbVar4 = (u8 *)P((char *)0x8001167Cu);
    pbVar7 = (u8 *)P(0x0);
    if ((*(char *)0x8001167Cu) != -1) {
      do {
        pbVar7 = pbVar4;
        if (param_1 == *pbVar4) goto LAB_80016af4;
        pbVar7 = pbVar4 + 6;
        pbVar4 = pbVar4 + 6;
      } while (*pbVar7 != 0xff);
      pbVar7 = (u8 *)P(0x0);
    }
LAB_80016af4:
    pcVar8 = ((u8 *)P(P(*(u32 *)0x8004F0DCu)));
    if (pbVar7 != (u8 *)P(0x0)) goto LAB_80016bb4;
    pbVar7 = ((u8 *)0x8001147Cu);
    if ((*(u8 *)0x8001147Cu) == 0xff) goto LAB_80016b88;
    do {
      if (param_1 == *pbVar7) goto LAB_80016b8c;
      pbVar4 = pbVar7 + 6;
      pbVar7 = pbVar7 + 6;
    } while (*pbVar4 != 0xff);
    pbVar7 = (u8 *)P(0x0);
  }
LAB_80016b8c:
  pcVar8 = ((u8 *)P(P(*(u32 *)0x8004F0D8u)));
  if (pbVar7 == (u8 *)P(0x0)) {
    ending_8001CACC(((char *)0x800117E8u /* "bad voice no %d" */),param_1,uVar5,in_a3);
    ending_80017150();
    return;
  }
LAB_80016bb4:
  uVar6 = (u32)(*(u8 *)0x8001005Bu) + (*(u8 *)0x8001005Bu) / 5;
  if (0x7e < uVar6) {
    uVar6 = 0x7f;
  }
  SsSetMVol(0x7f,0x7f);
  ending_80016D70((char)uVar6,(char)uVar6);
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
  iVar3 = ending_80016FE8(pcVar8,aCStack_30,aCStack_28,pbVar7[1],0);
  if (iVar3 == 0) {
    ending_8001CACC(((char *)0x800117F8u /* "playvoice fail %s  chan %d  id %d" */),pcVar8,(u32)pbVar7[1],param_1);
  }
  return;
}

/* PS1 0x80016CCC */
void ending_80016CCC(u32 param_1)
{
  if ((int)param_1 < 100) {
    ending_80016A58(param_1);
  }
  else {
    ending_800168B0(param_1 - 100,1);
  }
  return;
}

/* PS1 0x80016D08 */
void ending_80016D08(int param_1)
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
    uVar1 = (u16)(*(u8 *)0x800468A9u);
    uVar2 = (u16)(*(u8 *)0x800468AAu);
  }
  SsSetSerialVol('\0',uVar1,uVar2);
  return;
}

/* PS1 0x80016D70 */
void ending_80016D70(u8 param_1,u8 param_2)
{
  (*(u8 *)0x800468A9u) = param_1;
  (*(u8 *)0x800468AAu) = param_2;
  return;
}

/* PS1 0x80016D84 */
int ending_80016D84(void)
{
  u8 bVar1;
  int iVar2;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  iVar2 = 1;
  if (((*(u8 *)0x800468ABu) & 1) != 0) {
    bVar1 = ending_80016DEC();
    if (CONCAT31(extraout_var,bVar1) == 0) {
      iVar2 = -1;
    }
    else {
      iVar2 = (*(int *)0x8004689Cu) - (*(int *)0x80046898u);
    }
  }
  return iVar2;
}

/* PS1 0x80016DEC */
u8 ending_80016DEC(void)
{
  return (*(u8 *)0x800468A8u) & 0x20;
}

/* PS1 0x80016DFC */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void ending_80016DFC(void)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  if ((*(char *)0x800468ACu) == '\x1b') {
    CdIntToPos((*(int *)0x80046898u),(CdlLOC *)P(FRAME_ARR(u8, 11, 5) + 3));
    if ((((*(u8 *)0x800468ABu) & 1) == 0) ||
       (iVar1 = CdControl('\x1b',(u_char *)P(FRAME_ARR(u8, 11, 5) + 3),(u_char *)P(0x0)), iVar1 != 0)) {
      (*(char *)0x800468ACu) = 0;
      SsSetSerialAttr('\0','\0','\x01');
      SsSetSerialVol('\0',(u16)(*(u8 *)0x800468A9u),(u16)(*(u8 *)0x800468AAu));
      return;
    }
    return;
  }
  if ((*(short *)0x800468A6u) < 10) {
    (*(short *)0x800468A6u) = (*(short *)0x800468A6u) + 1;
    return;
  }
  (*(short *)0x800468A6u) = 0;
  iVar1 = CdSync(1,FRAME_ARR(u8, 5, 0));
  iVar2 = CdLastCom();
  if (iVar1 == 2) {
    if (iVar2 == 9) {
      return;
    }
    if (iVar2 == 0x11) {
      (*(int *)0x8004689Cu) = CdPosToInt((CdlLOC *)P(FRAME_ARR(u8, 11, 5)));
      if ((((*(u8 *)0x800468A8u) & 0x20) != 0) &&
         (((*(int *)0x800468A0u) < (*(int *)0x8004689Cu) || ((*(int *)0x8004689Cu) < (*(int *)0x80046898u) + -300)))) {
        if ((*(short *)0x800468A4u) != 1) {
          SsSetSerialAttr('\0','\0','\x01');
          SsSetSerialVol('\0',0,0);
          ending_8001C280('\t',(u_char *)P(0x0),(u_char *)P(0x0));
          (*(u8 *)0x800468A8u) = 0;
          return;
        }
        goto LAB_80016f54;
      }
      CdControl('\x01',(u_char *)P(0x0),FRAME_ARR(u8, 5, 0));
      (*(u8 *)0x800468A8u) = FRAME_ARR(u8, 5, 0)[0];
    }
    CdControlF('\x11',(u_char *)P(0x0));
  }
  else {
    if (iVar1 != 5) {
      return;
    }
LAB_80016f54:
    (*(char *)0x800468ACu) = '\x1b';
    (*(short *)0x800468A6u) = 0;
    (*(u8 *)0x800468A8u) = 0;
  }
  return;
}

/* PS1 0x80016FE8 */
u32
ending_80016FE8(char *param_1,CdlLOC *param_2,CdlLOC *param_3,u8 param_4,u16 param_5)
{
  CdlFILE *pCVar1;
  int iVar2;
  CdlFILE CStack_48;
  u_char local_30;
  u8 local_2f;
  u_char local_28 [8];
  if (((*(u8 *)0x800468ABu) & 1) != 0) {
    ending_80017150();
    pCVar1 = CdSearchFile(&CStack_48,param_1);
    if (pCVar1 != (CdlFILE *)P(0x0)) {
      (*(u16 *)0x800468A4u) = param_5;
      iVar2 = CdPosToInt(&CStack_48.pos);
      (*(int *)0x80046898u) = iVar2 + 0x96;
      if (param_3 == (CdlLOC *)P(0x0)) {
        (*(int *)0x800468A0u) = (*(int *)0x80046898u) + (CStack_48.size >> 0xb);
      }
      else {
        iVar2 = CdPosToInt(param_3);
        (*(int *)0x800468A0u) = (*(int *)0x80046898u) + iVar2;
      }
      if (param_2 != (CdlLOC *)P(0x0)) {
        iVar2 = CdPosToInt(param_2);
        (*(int *)0x80046898u) = (*(int *)0x80046898u) + iVar2;
      }
      local_28[0] = 0xc9;
      ending_8001C280('\x0e',local_28,(u_char *)P(0x0));
      VSync(3);
      (*(u8 *)0x800468ACu) = 0x1b;
      (*(u16 *)0x800468A6u) = 0;
      (*(u8 *)0x800468A8u) = 0;
      local_30 = '\x01';
      local_2f = param_4;
      ending_8001C280('\r',&local_30,(u_char *)P(0x0));
      VSyncCallback(PSX_CB(ADDR_ending_80016DFC));
      return 1;
    }
  }
  return 0;
}

/* PS1 0x80017150 */
void ending_80017150(void)
{
  if (((*(u8 *)0x800468ABu) & 1) != 0) {
    SsSetSerialAttr('\0','\0','\x01');
    SsSetSerialVol('\0',0,0);
    VSyncCallback(NULL);
    ending_8001C280('\t',(u_char *)P(0x0),(u_char *)P(0x0));
    CdFlush();
    (*(u32 *)0x8004689Cu) = 0xfffffffe;
    (*(u8 *)0x800468A8u) = 0;
  }
  return;
}

/* PS1 0x80017278 */
void ending_80017278(u32 param_1,u8 param_2,u8 param_3)
{
  int iVar1;
  iVar1 = ((int)param_1 >> 4) * 0x30 + (param_1 & 3) * 0xc;
  if ((*(char *)0x8001005Du) == '\0') {
    (((u8 *)0x80073A48u))[iVar1 + 7] = 0;
    (((u8 *)0x80073A48u))[iVar1 + 8] = 0;
  }
  else {
    (((u8 *)0x80073A48u))[iVar1 + 7] = param_2;
    (((u8 *)0x80073A48u))[iVar1 + 8] = param_3;
  }
  return;
}

/* PS1 0x800172DC */
void ending_800172DC(u32 param_1,char *param_2)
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
      ending_800172DC(param_1 + iVar6,param_2 + iVar8);
      iVar6 = iVar6 + 1;
      iVar8 = iVar8 + 8;
    } while (iVar6 < 4);
  }
  else {
    puVar7 = (u16 *)P(((u8 *)0x80073A48u) + ((int)param_1 >> 4) * 0x30 + (param_1 & 3) * 0xc);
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
          PadSetActAlign(param_1,((u8 *)0x8004F0E0u));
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

/* PS1 0x800174B8 */
void ending_800174B8(u32 param_1,u32 param_2,u32 param_3,u32 param_4)
{
  (*(u32 *)0x80073AACu) = 0;
  (*(u32 *)0x80073AA8u) = param_2;
  (*(u32 *)0x80073AB0u) = param_3;
  (*(u32 *)0x80073AB4u) = param_4;
  return;
}

/* PS1 0x800174D4 */
void ending_800174D4(void)
{
  int iVar1;
  ending_800172DC(0,((u8 *)0x80073A00u));
  ending_800172DC(0x10,((u8 *)0x80073A22u));
  iVar1 = (*(int *)0x80073AB0u) - (*(int *)0x80073AACu);
  if (iVar1 < 1) {
    if (iVar1 + (*(int *)0x80073AB4u) < 1) {
      (*(u8 *)0x80073A4Fu) = 0;
      (*(u8 *)0x80073A50u) = 0;
      (*(int *)0x80073AACu) = (*(int *)0x80073AACu) + 1;
      return;
    }
    iVar1 = (*(int *)0x80073AA8u) * (iVar1 + (*(int *)0x80073AB4u));
    if ((*(int *)0x80073AB4u) == 0) {
      trap(0x1c00);
    }
    if (((*(int *)0x80073AB4u) == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    if ((*(char *)0x8001005Du) == '\0') {
      (*(u8 *)0x80073A4Fu) = 0;
      (*(u8 *)0x80073A50u) = 0;
    }
    else {
      (*(u8 *)0x80073A4Fu) = 0;
      (*(u8 *)0x80073A50u) = (u8)(iVar1 / (*(int *)0x80073AB4u));
    }
  }
  else {
    iVar1 = (*(int *)0x80073AA8u) * ((*(int *)0x80073AB0u) - iVar1);
    if ((*(int *)0x80073AB0u) == 0) {
      trap(0x1c00);
    }
    if (((*(int *)0x80073AB0u) == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    if ((*(char *)0x8001005Du) == '\0') {
      (*(u8 *)0x80073A4Fu) = 0;
      (*(u8 *)0x80073A50u) = 0;
    }
    else {
      (*(u8 *)0x80073A4Fu) = 1;
      (*(u8 *)0x80073A50u) = (u8)(iVar1 / (*(int *)0x80073AB0u));
    }
  }
  (*(int *)0x80073AACu) = (*(int *)0x80073AACu) + 2;
  return;
}

/* PS1 0x80017648 */
void ending_80017648(void)
{
  if ((*(char *)0x80073A4Eu) == '\0') {
    (*(u8 *)0x80010047u) = (*(u8 *)0x80010047u) & 0xfe;
  }
  else {
    (*(u8 *)0x80010047u) = (*(u8 *)0x80010047u) | 1;
  }
  return;
}

/* PS1 0x8001767C */
u16 ending_8001767C(u32 param_1)
{
  ending_800174D4();
  return *(u16 *)P(((u8 *)0x80073A48u) + ((int)param_1 >> 4) * 0x30 + (param_1 & 3) * 0xc);
}

/* PS1 0x800176D8 */
void ending_800176D8(short param_1,u16 *param_2,u16 *param_3)
{
  *param_2 = *(u16 *)P(param_1 * 0x30 + -0x7ff8c5b6);
  *param_3 = *(u16 *)P(param_1 * 0x30 + -0x7ff8c5b4);
  return;
}

/* PS1 0x80017720 */
int ending_80017720(short param_1)
{
  return (int)*(short *)P(((u8 *)0x80073A48u) + param_1 * 0x30);
}

/* PS1 0x80017758 */
int ending_80017758(u16 *param_1,u16 param_2)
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

/* PS1 0x80017804 */
int ending_80017804(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  u8 *puVar4;
  int iVar5;
  int iVar6;
  iVar1 = 0;
  puVar4 = ((u8 *)P(P(*(u32 *)0x80046920u)));
  while( true ) {
    if (puVar4 == (u8 *)P(0x0)) {
      return 0;
    }
    iVar2 = *(int *)P((int)((u32 *)0x80046920u) + ((iVar1 << 0x10) >> 0xe));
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
    puVar4 = ((u8 *)P(*(u32 *)P((int)((u32 *)0x80046920u) + ((iVar1 + 1) * 0x10000 >> 0xe))));
    iVar1 = iVar1 + 1;
  }
  iVar6 = 3;
  do {
    iVar2 = ((iVar6 << 0x10) >> 0xf) + param_1;
    iVar6 = iVar6 + -1;
    *(u16 *)P(iVar2 + 8) = *(u16 *)P(iVar2 + 6);
  } while (0 < iVar6 * 0x10000);
  *(u16 *)P(param_1 + 8) = 0;
  return (int)*((short *)P(*(u32 *)P((int)((u32 *)0x80046920u) + ((iVar1 << 0x10) >> 0xe))));
}

/* PS1 0x8001791C */
int ending_8001791C(int param_1,short param_2)
{
  u16 uVar1;
  int iVar2;
  u16 *puVar3;
  short sVar4;
  int iVar5;
  u16 *puVar6;
  iVar5 = 0;
  if (((u8 *)P(P(*(u32 *)0x80046920u))) != (u8 *)P(0x0)) {
    do {
      puVar3 = ((u16 *)P(*(u32 *)P((int)((u32 *)0x80046920u) + ((iVar5 << 0x10) >> 0xe))));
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
    } while (*(int *)P((int)((u32 *)0x80046920u) + (iVar5 * 0x10000 >> 0xe)) != 0);
  }
  return 0;
}

/* PS1 0x80017BF4 */
void ending_80017BF4(void)
{
  ending_80018120(-0x7ff8c548);
  return;
}

