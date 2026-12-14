/* ENDING.EXE 0x8001A000-0x8001C000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/ending_globals.h"

/* PS1 0x8001A364 */
short ending_8001A364(int param_1,int param_2)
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
    (*(int *)0x8004F148u) = 0;
    return 0;
  }
  if ((*(int *)0x8004F148u) != param_1) {
    iVar6 = 1;
    iVar9 = 0;
    if (param_1 != 1) {
      pcVar4 = ((char *)P(P(*(u32 *)0x8004F138u)));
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
    (*(int *)0x8004F14Cu) = 0;
    *(u32 *)0x8004F150u /*=A()*/ = (u8 *)P(((char *)P(P(*(u32 *)0x8004F138u))) + iVar9);
    (*(int *)0x8004F148u) = param_1;
    ending_80019458(0,0x1f);
  }
  GsSortSprite((GsSPRITE *)P((*(int *)0x8004F13Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x8004F198u))),0);
  iVar6 = 0;
  if ((*((u8 *)P(P(*(u32 *)0x8004F150u)))) != 0) {
    pbVar5 = ((u8 *)P(P(*(u32 *)0x8004F150u)));
    do {
      bVar2 = *pbVar5;
      while (pbVar5 = pbVar5 + 1, bVar2 == 0) {
        bVar2 = *pbVar5;
        iVar6 = iVar6 + 1;
        if (bVar2 == 0) goto LAB_8001a474;
      }
    } while( true );
  }
LAB_8001a474:
  iVar6 = (iVar6 * -0xe) / 2;
  bVar2 = (*((u8 *)P(P(*(u32 *)0x8004F150u))));
  pbVar5 = ((u8 *)P(P(*(u32 *)0x8004F150u)));
  while (bVar2 != 0) {
    pbVar7 = pbVar5;
    if (*pbVar5 != 0) {
      do {
        pbVar7 = pbVar7 + 1;
      } while (*pbVar7 != 0);
    }
    iVar9 = ending_80018E94(pbVar5);
    ending_80018F08(((GsOT *)P(P(*(u32 *)0x8004F198u)))->org,-(iVar9 / 2),iVar6,pbVar5);
    iVar6 = iVar6 + 0xe;
    pbVar5 = pbVar7 + 1;
    bVar2 = pbVar7[1];
  }
  sVar8 = 0;
  if ((*(int *)0x8004F14Cu) != 0) {
    param_2 = 0;
  }
  if (pbVar5[-2] == 0x2e) {
    GsSortSprite((GsSPRITE *)P((*(int *)0x80084B94u) + 0x68),((GsOT *)P(P(*(u32 *)0x8004F198u))),0);
    if (param_2 != 0x40) goto LAB_8001a724;
  }
  else {
    if (pbVar5[-2] != 0x3f) goto LAB_8001a724;
    if (param_1 == 3) {
      if ((*(short *)0x8004F140u) == 0) {
        *(u32 *)P((*(int *)0x80084B98u) + 0x68) = *(u32 *)P((*(int *)0x80084B98u) + 0x68) | 0x40000000;
        uVar3 = *(u32 *)P((*(int *)0x80084B9Cu) + 0x68) & 0xbfffffff;
      }
      else {
        *(u32 *)P((*(int *)0x80084B98u) + 0x68) = *(u32 *)P((*(int *)0x80084B98u) + 0x68) & 0xbfffffff;
        uVar3 = *(u32 *)P((*(int *)0x80084B9Cu) + 0x68) | 0x40000000;
      }
      *(u32 *)P((*(int *)0x80084B9Cu) + 0x68) = uVar3;
      GsSortSprite((GsSPRITE *)P((*(int *)0x80084B98u) + 0x68),((GsOT *)P(P(*(u32 *)0x8004F198u))),0);
      GsSortSprite((GsSPRITE *)P((*(int *)0x80084B9Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x8004F198u))),0);
      GsSortSprite((GsSPRITE *)P((*(int *)0x80084BA0u) + 0x68),((GsOT *)P(P(*(u32 *)0x8004F198u))),0);
      if (param_2 == 0x2000) {
        if ((*(short *)0x8004F140u) != 0) {
          ending_80019458(0,0x30);
          (*(short *)0x8004F140u) = 0;
        }
        goto LAB_8001a724;
      }
      if (0x2000 < param_2) {
        if ((param_2 == 0x8000) && ((*(short *)0x8004F140u) != 1)) {
          ending_80019458(0,0x30);
          (*(short *)0x8004F140u) = 1;
        }
        goto LAB_8001a724;
      }
      if (param_2 != 0x40) goto LAB_8001a724;
      if ((*(short *)0x8004F140u) == 0) goto LAB_8001a718;
    }
    else {
      GsSortSprite((GsSPRITE *)P((*(int *)0x80084B90u) + 0x68),((GsOT *)P(P(*(u32 *)0x8004F198u))),0);
      if (param_2 != 0x40) {
        if (param_2 != 0x10) goto LAB_8001a724;
LAB_8001a718:
        ending_80019458(0,0x31);
        sVar8 = 2;
        goto LAB_8001a724;
      }
    }
  }
  ending_80019458(0,0x30);
  sVar8 = 1;
LAB_8001a724:
  if (sVar8 != 0) {
    (*(int *)0x8004F14Cu) = 1;
  }
  return sVar8;
}

/* PS1 0x8001A908 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void ending_8001A908(u8 param_1,u_short param_2)
{
  u8 __frame[160] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *puVar1;
  int iVar2;
  u8 unaff_s1 = 0;  /*CHECK a register the caller left: 0 assumed*/
  char unaff_s2 = 0;  /*CHECK a register the caller left: 0 assumed*/
  int unaff_s3 = 0;  /*CHECK a register the caller left: 0 assumed*/
  SetDispMask(0);
  GsInitGraph2(0x140,0xf0,4,0,param_2);
  SsSetMVol(0x7f,0x7f);
  FRAME(RECT, 0).w = 0x140;
  FRAME(RECT, 0).x = 0;
  FRAME(RECT, 0).y = 0;
  FRAME(RECT, 0).h = 0x1e0;
  ClearImage(&FRAME(RECT, 0),'\0','\0','\0');
  ending_80018BE4();
  if (param_1 == 1) {
    unaff_s3 = 0x273;
    unaff_s2 = '\0';
    sprintf(FRAME_ARR(char, 64, 8),((u8 *)0x8004F15Cu),((char *)0x80011D4Cu /* "\\TENCHU\\MOVIE\\ENDAYA.STR" */));
    unaff_s1 = 'A';
  }
  else if (param_1 < 2) {
    if (param_1 == 0) {
      unaff_s3 = 0x273;
      unaff_s2 = '\0';
      sprintf(FRAME_ARR(char, 64, 8),((u8 *)0x8004F15Cu),((char *)0x80011D30u /* "\\TENCHU\\MOVIE\\ENDRIKI.STR" */));
      unaff_s1 = 'R';
    }
  }
  else if (param_1 == 2) {
    unaff_s3 = 0x14b1;
    unaff_s2 = '\x01';
    sprintf(FRAME_ARR(char, 64, 8),((u8 *)0x8004F15Cu),((char *)0x80011D68u /* "\\TENCHU\\MOVIE\\ENDING.STR" */));
    unaff_s1 = 'C';
  }
  sprintf(FRAME_ARR(char, 64, 72),((char *)0x80011D84u /* "%sEND%c.VAB" */),((char *)0x80011D90u /* "K:\\WORK\\CDIMAGE\\SOUND\\" */),unaff_s1);
  puVar1 = ending_80015AAC(FRAME_ARR(char, 64, 72));
  *(u32 *)0x8004F154u /*=A()*/ = ending_800182DC(puVar1);
  DrawSync(0);
  ending_80017A20(FRAME_ARR(char, 64, 8),0,0,0x1c0,param_2);
  SetDispMask(1);
  (*(u32 *)0x8004F0A4u) = 0;
  do {
    ending_80013C18();
    iVar2 = ending_80017B4C();
    ending_80019240(iVar2,((u32 *)P(P(*(u32 *)0x8004F154u))));
    VSync(0);
    GsDrawOt(P((*(int *)0x8004F198u)));
    DrawSync(0);
    GsSwapDispBuff();
    if (unaff_s3 <= iVar2) break;
  } while ((unaff_s2 == '\0') || ((*(u16 *)0x8004F158u) = ending_8001767C(0), ((*(u16 *)0x8004F158u) & 0x840) == 0));
  SsSetMVol(0,0);
  ending_80017C1C();
  ending_80018398((short *)P((u32 *)P(P(*(u32 *)0x8004F154u))));
  *(u32 *)0x8004F154u /*=A()*/ = (u32 *)P(0x0);
  GsInitGraph2(0x140,0xf0,4,1,0);
  GsInit3D();
  ending_80018BE4();
  SetDispMask(0);
  return;
}

/* PS1 0x8001AB90 */
/*CHECK 12 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_8001AB90(void)
{
  u8 __frame[160] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  u16 *puVar2;
  u16 *puVar3;
  u32 *puVar4;
  GsBG *pGVar5;
  int iVar6;
  u32 in_v1 = 0;  /*CHECK register input*/
  u8 *puVar7;
  u32 uVar8;
  u8 *pbVar9;
  u32 uVar10;
  u32 uVar11;
  short sVar12;
  int iVar13;
  short unaff_s8 = 0;  /*CHECK a register the caller left: 0 assumed*/
  GsSPRITE GStack_c8;
  GsSPRITE GStack_80;
  u32 *local_30;
  sVar12 = 1;
  iVar13 = 0x80;
  GsInitGraph2(0x140,0xf0,4,1,0);
  GsInit3D();
  ending_80018BE4();
  DrawSync(0);
  ending_800174B8(0,0,0,0);
  ending_800193C8(0,9);
  uVar10 = (u32)(*(u8 *)0x80010005u);
  puVar7 = ((u8 *)0x8001004Cu);
  puVar2 = ending_8001B18C(((u8 *)0x8001004Cu),(u16)(*(u8 *)0x80010005u));
  FRAME(u32, 0) = psx_ulw((void *)P(puVar2));
  uVar8 = psx_ulw((void *)P((puVar2 + 2)));
  uVar11 = psx_ulw((void *)P((puVar2 + 4)));
  psx_usw((u8 *)P(&FRAME(u32, 0)), FRAME(u32, 0));
  psx_usw((u8 *)P(&FRAME(u32, 4)), uVar8);
  FRAME(u32, 4) = (u32)uVar8;
  psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 8)), uVar11);
  uVar8 = (u32)(*(u8 *)0x80010006u);
  uVar10 = (u32)(*(u8 *)0x80010005u);
  pbVar9 = ((u8 *)0x80010064u) + uVar8 * 0xc + (u32)(*(u8 *)0x80010004u) * 0x1d4 + (u32)(*(u8 *)0x80010005u) * 0x24;
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 8)) + 0)) = uVar11;
  puVar2 = ending_8001B18C(pbVar9,(u16)(*(u8 *)0x80010005u));
  FRAME(u32, 16) = psx_ulw((void *)P(puVar2));
  uVar8 = psx_ulw((void *)P((puVar2 + 2)));
  uVar11 = psx_ulw((void *)P((puVar2 + 4)));
  psx_usw((u8 *)P(&FRAME(u32, 16)), FRAME(u32, 16));
  psx_usw((u8 *)P(&FRAME(u32, 20)), uVar8);
  FRAME(u32, 20) = (u32)uVar8;
  psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), uVar11);
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = uVar11;
  if ((*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 8)) + 2)) == 4) {
    puVar3 = (u16 *)P(ending_80016138(0x26));
    ending_800163FC(puVar3,(int)FRAME_ARR(u8, 4, 72),-0x80,0x41);
  }
  puVar4 = ending_80015AAC(((char *)0x80011DA8u /* "K:\\WORK\\CDIMAGE\\DEMO\\number.tim" */));
  ending_8001B7D0(&GStack_c8.attribute,(int)puVar4,0x14,0x50,0x80,0x50000000);
  ending_800153E8((int)puVar4);
  GStack_c8.w = 0xc;
  puVar4 = ending_80015AAC(((char *)0x80011DC8u /* "K:\\WORK\\CDIMAGE\\DEMO\\result_e.tim" */));
  pGVar5 = (GsBG *)P(ending_8001623C((int)puVar4));
  local_30 = ending_80015AAC(((char *)0x80011DECu /* "K:\\WORK\\CDIMAGE\\DEMO\\Ranks.Arc" */));
  iVar6 = ending_80016668((short *)P(local_30),(int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 8)) + 2)));
  ending_8001B7D0(&GStack_80.attribute,iVar6,0,0,0x80,0x50000000);
  ending_80015448(iVar6);
  ending_80018790(0x80);
  ending_800168B0(10,1);
  do {
    ending_80013C18();
    if (sVar12 == 2) {
      (*(u16 *)0x8004F15Au) = (*(u16 *)0x8004F158u);
      (*(u16 *)0x8004F158u) = ending_8001767C(0);
      (*(u16 *)0x8004F15Au) = (*(u16 *)0x8004F158u) & ((*(u16 *)0x8004F158u) ^ (*(u16 *)0x8004F15Au));
      if (((*(u16 *)0x8004F15Au) & 0x40) != 0) {
        unaff_s8 = 0;
        sVar12 = 3;
      }
      if (((*(u16 *)0x8004F15Au) & 0x800) != 0) {
        unaff_s8 = 1;
        sVar12 = sVar12 + 1;
      }
    }
    else if (sVar12 < 3) {
      iVar6 = iVar13 + -4;
      if (sVar12 == 1) {
        if (iVar6 * 0x10000 < 1) {
          sVar12 = 2;
          iVar6 = 0;
        }
LAB_8001aea4:
        ending_80018790((u16)iVar6);
        iVar13 = iVar6;
      }
    }
    else {
      iVar6 = iVar13 + 4;
      if (sVar12 == 3) {
        if (0x7f < iVar6 * 0x10000 >> 0x10) {
          sVar12 = 4;
          iVar6 = 0x80;
        }
        goto LAB_8001aea4;
      }
    }
    ending_80015350(pGVar5);
    ending_8001B410(&GStack_c8,(*(int *)0x80010054u),0x61,-99);
    ending_8001B2F0(&GStack_c8,(u32)(*(u8 *)0x80010050u),10,-0x37);
    ending_8001B2F0(&GStack_c8,(u32)(*(u8 *)0x8001004Du) - (u32)(*(u8 *)0x8001004Cu),0x28,-0x37);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 0)),0x52,-0x37);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 0)),0x7f,-0x37);
    ending_8001B2F0(&GStack_c8,(u32)(*(u8 *)0x8001004Fu),10,-0x1b);
    ending_8001B2F0(&GStack_c8,(u32)(*(u8 *)0x8001004Du),0x28,-0x1b);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2)),0x52,-0x1b);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 2)),0x7f,-0x1b);
    ending_8001B2F0(&GStack_c8,(u32)(*(u8 *)0x8001004Eu),0x1c,3);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 2)),0x52,3);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 2)),0x7f,3);
    ending_8001B2F0(&GStack_c8,(u32)(*(u8 *)0x80010051u),0x1c,0x20);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 0)),0x52,0x20);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 0)),0x7f,0x20);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 8)) + 0)),0x52,0x3e);
    ending_8001B2F0(&GStack_c8,(int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)),0x7f,0x3e);
    GStack_80.x = -0x1d;
    GStack_80.y = 0x52;
    iVar6 = rsin(((*(int *)0x8004F0A4u) * 0x1000) / 0x5a);
    iVar6 = iVar6 * 0x7f;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0xfff;
    }
    GStack_80.r = (char)(iVar6 >> 0xc) + '\x7f';
    GStack_80.g = GStack_80.r;
    GStack_80.b = GStack_80.r;
    GsSortSprite(&GStack_80,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    if ((*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 8)) + 2)) == 4) {
      iVar6 = rcos(((*(int *)0x8004F0A4u) * 0x1000) / 0x5a);
      FRAME(char, 76) = (char)(iVar6 * 0x50 >> 0xc) + '\x7f';
      FRAME(char, 77) = FRAME(char, 76);
      FRAME(char, 78) = FRAME(char, 76);
      GsSortPoly(FRAME_ARR(u8, 4, 72),((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    }
    (*(u16 *)0x8004F0A8u) = 2;
    ending_80013C94(0);
    if (sVar12 == 4) {
      ending_80015394((int)pGVar5);
      ending_80013678((int)local_30);
      if ((*(char *)0x8001005Cu) != '\0') {
        ending_8001B86C();
      }
      return (int)unaff_s8;
    }
  } while( true );
}

/* PS1 0x8001B18C */
u16 * ending_8001B18C(u8 *param_1,short param_2)
{
  u8 bVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  (*(short *)0x80084BA8u) = (u16)param_1[4] * 0x14;
  (*(short *)0x80084BAAu) = (u16)param_1[3] * 5;
  (*(short *)0x80084BACu) = (u16)param_1[5] * -0x1e;
  bVar1 = param_1[2];
  sVar4 = 400;
  if (bVar1 != 0) {
    sVar4 = 300;
  }
  if (param_2 == 8) {
    sVar2 = (u16)bVar1 * 0x28;
  }
  else {
    sVar2 = (u16)bVar1 * 0x14;
  }
  (*(short *)0x80084BAEu) = sVar4 - sVar2;
  if ((*(short *)0x80084BAEu) < 0) {
    (*(short *)0x80084BAEu) = 0;
  }
  (*(short *)0x80084BB0u) = (*(short *)0x80084BAEu) + (*(short *)0x80084BACu) + (*(short *)0x80084BA8u) + (*(short *)0x80084BAAu);
  iVar3 = (int)(*(short *)0x80084BB0u);
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  (*(u16 *)0x80084BB2u) = (u16)(iVar3 / 100);
  if (4 < (iVar3 / 100) * 0x10000 >> 0x10) {
    (*(u16 *)0x80084BB2u) = 4;
  }
  if ((u32)*param_1 + (u32)param_1[1] == 0) {
    memset((u8 *)P((short *)0x80084BA8u),'\0',0xc);
  }
  return ((short *)0x80084BA8u);
}

/* PS1 0x8001B2F0 */
void ending_8001B2F0(GsSPRITE *param_1,u32 param_2,short param_3,short param_4)
{
  u8 uVar1;
  int bVar2;
  short sVar3;
  param_1->x = param_3;
  param_1->y = param_4;
  if ((short)param_2 < 0) {
    param_2 = -(int)(short)param_2;
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  do {
    sVar3 = (short)param_2;
    param_2 = (int)sVar3 / 10;
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)((u32)(((int)sVar3 % 10) * 0x10000) >> 0x10) * (char)param_1->w;
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    param_1->u = uVar1;
    param_1->x = param_1->x + -0xc;
  } while ((param_2 & 0xffff) != 0);
  if (bVar2) {
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)param_1->w * '\n';
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    param_1->u = uVar1;
  }
  return;
}

/* PS1 0x8001B410 */
void ending_8001B410(GsSPRITE *param_1,int param_2,short param_3,short param_4)
{
  u8 uVar1;
  int bVar2;
  short sVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  param_1->y = param_4;
  param_1->x = param_3 + -0x20;
  uVar5 = (param_2 / 0x1e) / 0x3c;
  iVar4 = (int)(uVar5 * 0x10000) >> 0x10;
  bVar2 = false;
  if (iVar4 < 0) {
    uVar5 = -iVar4;
    bVar2 = true;
  }
  do {
    sVar3 = (short)uVar5;
    uVar5 = (int)sVar3 / 10;
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)((u32)(((int)sVar3 % 10) * 0x10000) >> 0x10) * (char)param_1->w;
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    param_1->u = uVar1;
    param_1->x = param_1->x + -0xc;
  } while ((uVar5 & 0xffff) != 0);
  if (bVar2) {
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)param_1->w * '\n';
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    param_1->u = uVar1;
  }
  iVar6 = (param_2 / 0x1e) % 0x3c;
  param_1->y = param_4;
  param_1->x = param_3 + -0xc;
  uVar5 = iVar6 / 10;
  iVar4 = (int)(uVar5 * 0x10000) >> 0x10;
  bVar2 = false;
  if (iVar4 < 0) {
    uVar5 = -iVar4;
    bVar2 = true;
  }
  do {
    sVar3 = (short)uVar5;
    uVar5 = (int)sVar3 / 10;
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)((u32)(((int)sVar3 % 10) * 0x10000) >> 0x10) * (char)param_1->w;
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    param_1->u = uVar1;
    param_1->x = param_1->x + -0xc;
  } while ((uVar5 & 0xffff) != 0);
  if (bVar2) {
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)param_1->w * '\n';
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    param_1->u = uVar1;
  }
  param_1->x = param_3;
  uVar5 = iVar6 % 10;
  iVar4 = (int)(uVar5 * 0x10000) >> 0x10;
  param_1->y = param_4;
  if (iVar4 < 0) {
    uVar5 = -iVar4;
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  do {
    sVar3 = (short)uVar5;
    uVar5 = (int)sVar3 / 10;
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)((u32)(((int)sVar3 % 10) * 0x10000) >> 0x10) * (char)param_1->w;
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    param_1->u = uVar1;
    param_1->x = param_1->x + -0xc;
  } while ((uVar5 & 0xffff) != 0);
  if (bVar2) {
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)param_1->w * '\n';
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x8004F198u))),2);
    param_1->u = uVar1;
  }
  return;
}

/* PS1 0x8001B7D0 */
void ending_8001B7D0(u32 *param_1,int param_2,short param_3,short param_4,u8 param_5,
                 u32 param_6)
{
  GsIMAGE GStack_38;
  ending_80015614(param_2,&GStack_38);
  ending_800162E0((u16 *)P(&GStack_38),param_1);
  *(short *)P(param_1 + 1) = param_3 + -0xa0;
  *(short *)P((int)param_1 + 6) = param_4 + -0x78;
  *(u16 *)P(param_1 + 6) = 0;
  *(u16 *)P((int)param_1 + 0x1a) = 0;
  *param_1 = *param_1 | param_6;
  *(u8 *)P(param_1 + 5) = param_5;
  *(u8 *)P((int)param_1 + 0x15) = param_5;
  *(u8 *)P((int)param_1 + 0x16) = param_5;
  return;
}

/* PS1 0x8001B86C */
void ending_8001B86C(void)
{
  u16 uVar1;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  int iVar2;
  u32 uVar3;
  int iVar4;
  int unaff_s1 = 0;  /*CHECK a register the caller left: 0 assumed*/
  (((u8 *)0x80010060u))[(*(u8 *)0x80010004u)] = 10;
  do {
    ending_80013C18();
    uVar1 = ending_8001767C(0);
    iVar2 = CONCAT22(extraout_var,uVar1);
    iVar4 = 0;
    if ((unaff_s1 == 0) && (iVar2 != 0)) {
      iVar4 = iVar2;
    }
    uVar3 = ending_80019B2C(iVar4);
    (*(u16 *)0x8004F0A8u) = 2;
    ending_80013C94(2);
    unaff_s1 = iVar2;
  } while ((short)uVar3 == 0);
  return;
}

/* PS1 0x8001B904 */
void ending_8001B904(char *param_1)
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

/* PS1 0x8001B958 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 ending_8001B958(int *param_1,char *param_2)
{
  u8 __frame[96] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u32 uVar2;
  u32 uVar3;
  CdlFILE *pCVar4;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  int iVar5;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  ending_8001BD24(param_1);
  uVar2 = strlen(param_2);
  if (uVar2 < 0x4c) {
    strcpy(FRAME_ARR(char, 80, 0),param_2);
    strcat(FRAME_ARR(char, 80, 0),((u8 *)0x8004F160u));
    uVar3 = 0;
    pCVar4 = ending_8001C2E4(FRAME_ARR(char, 80, 0));
    *param_1 = (int)pCVar4;
    if (pCVar4 == (CdlFILE *)P(0x0)) {
      ending_8001CACC(((char *)0x80011E0Cu /* "AfsOpenVolume: %s open err\n" */),FRAME_ARR(char, 80, 0),in_a2,in_a3);
      uVar3 = 1;
    }
    else {
      bVar1 = ending_8001BA30(param_1);
      if (CONCAT31(extraout_var,bVar1) == 0) {
        iVar5 = ending_8001BAEC(param_1);
        if (iVar5 == 0) {
          uVar3 = 0;
        }
        else {
          ending_8001CACC(((char *)0x80011E44u /* "AfsOpenVolume: Entry error" */),uVar3,in_a2,in_a3);
          uVar3 = 3;
        }
      }
      else {
        ending_8001CACC(((char *)0x80011E28u /* "AfsOpenVolume: Header error" */),uVar3,in_a2,in_a3);
        uVar3 = 2;
      }
    }
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}

/* PS1 0x8001BA30 */
/*CHECK 9 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_8001BA30(u32 *param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  ending_8001C428(*param_1,0,0);
  ending_8001C73C((CdlLOC *)P(*param_1),FRAME_ARR(char, 12, 0),0x28);
  iVar1 = strcmp(FRAME_ARR(char, 12, 0),((char *)0x80011E60u /* "AFS_VOL_200" */));
  if (iVar1 == 0) {
    param_1[4] = (u32)FRAME(u8, 12) << 0x18 | (u32)FRAME(u8, 13) << 0x10 | (u32)FRAME(u8, 14) << 8 |
                 (u32)FRAME(u8, 15);
    param_1[1] = 0;
    param_1[2] = (u32)FRAME(u8, 16) << 0x18 | (u32)FRAME(u8, 17) << 0x10 | (u32)FRAME(u8, 18) << 8 |
                 (u32)FRAME(u8, 19);
  }
  return iVar1 != 0;
}

/* PS1 0x8001BAEC */
u32 ending_8001BAEC(u32 *param_1)
{
  u32 uVar1;
  u32 *puVar2;
  u32 *puVar3;
  char *pcVar4;
  u32 *in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  u8 *puVar5;
  u32 *puVar6;
  u32 *puVar7;
  u32 uVar8;
  if (param_1[4] == 0) {
    ending_8001CACC(((char *)0x80011E70u /* "AfsGetEntry: empty index" */),in_a1,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    puVar2 = ending_8001324C(param_1[4] * 0x24);
    if (puVar2 == (u32 *)P(0x0)) {
      ending_8001CACC(((char *)0x80011E8Cu /* "AfsGetEnty: memory not enough!" */),in_a1,in_a2,in_a3);
      ending_80013678(0);
      uVar1 = 1;
    }
    else {
      puVar3 = ending_8001324C(param_1[4] * 0x24);
      uVar1 = 0;
      if (puVar3 == (u32 *)P(0x0)) {
        pcVar4 = ((char *)0x80011EACu /* "AfsGetEntry: memory not enough!" */);
LAB_8001bba4:
        ending_8001CACC(pcVar4,in_a1,uVar1,in_a3);
        uVar1 = 1;
      }
      else {
        uVar8 = 0;
        ending_8001C428(*param_1,param_1[2],0);
        ending_8001C73C((CdlLOC *)P(*param_1),(u8 *)P(puVar3),param_1[4] * 0x24);
        uVar1 = 0;
        if (param_1[4] != 0) {
          puVar5 = (u8 *)P((int)puVar3 + 1);
          puVar6 = puVar2;
          puVar7 = puVar3;
          do {
            in_a1 = puVar7 + 4;
            uVar1 = 0x13;
            *(u16 *)P(puVar6) = CONCAT11(puVar5[1],puVar5[2]);
            puVar6[1] = (u32)(u8)puVar5[3] << 0x18 | (u32)(u8)puVar5[4] << 0x10 |
                        (u32)(u8)puVar5[5] << 8 | (u32)(u8)puVar5[6];
            puVar6[2] = (u32)(u8)puVar5[0xb] << 0x18 | (u32)(u8)puVar5[0xc] << 0x10 |
                        (u32)(u8)puVar5[0xd] << 8 | (u32)(u8)puVar5[0xe];
            in_a3 = (u32)(u8)puVar5[9] << 8;
            puVar6[3] = (u32)(u8)puVar5[7] << 0x18 | (u32)(u8)puVar5[8] << 0x10 | in_a3 |
                        (u32)(u8)puVar5[10];
            strncpy((char *)P(puVar6 + 4),(char *)P(in_a1),0x13);
            *(u8 *)P((int)puVar6 + 0x23) = 0;
            if (CONCAT11((char)*puVar7,*puVar5) != 0x4958) {
              pcVar4 = ((char *)0x80011ECCu /* "Illigal index data\n" */);
              goto LAB_8001bba4;
            }
            puVar5 = puVar5 + 0x24;
            puVar7 = puVar7 + 9;
            *(u8 *)P((int)puVar6 + 0x23) = 0;
            uVar8 = uVar8 + 1;
            puVar6 = puVar6 + 9;
          } while (uVar8 < (u32)param_1[4]);
          uVar1 = param_1[4];
        }
        param_1[3] = puVar2;
        param_1[5] = uVar1;
        ending_80013678((int)puVar3);
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}

/* PS1 0x8001BD24 */
void ending_8001BD24(u32 *param_1)
{
  u32 *puVar1;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  *param_1 = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[3] = 0;
  puVar1 = ending_8001324C(0x3c);
  param_1[6] = puVar1;
  if (puVar1 == (u32 *)P(0x0)) {
    ending_8001CACC(((char *)0x80011EE0u /* "AfsInit: not enough memory!" */),in_a1,in_a2,in_a3);
  }
  else {
    memset((u8 *)P(puVar1),'\0',0x3c);
  }
  return;
}

/* PS1 0x8001BD8C */
int * ending_8001BD8C(int param_1,char *param_2)
{
  int iVar1;
  u32 uVar2;
  char *pcVar3;
  int *piVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  uVar5 = 1;
  iVar1 = ending_8001C024(param_1,param_2,1);
  uVar2 = 0;
  if (iVar1 == 0) {
    pcVar3 = ((char *)0x80011EFCu /* "AfsOpen: %s not found\n" */);
  }
  else {
    piVar4 = ((int *)P(*(u32 *)P(param_1 + 0x18)));
    do {
      uVar2 = uVar2 + 1;
      if (*piVar4 == 0) {
        piVar4[2] = iVar1;
        piVar4[1] = 0;
        *piVar4 = 1;
        return piVar4;
      }
      piVar4 = piVar4 + 6;
    } while (uVar2 < 5);
    pcVar3 = ((char *)0x80011F14u /* "AfsOpen: no more handle\n[%s]" */);
  }
  ending_8001CACC(pcVar3,param_2,uVar5,in_a3);
  return (int *)P(0x0);
}

/* PS1 0x8001BE2C */
u32 ending_8001BE2C(u32 *param_1)
{
  u32 uVar1;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_1 == (u32 *)P(0x0)) {
    ending_8001CACC(((char *)0x80011F34u /* "AfsClose: invalid handle" */),in_a1,in_a2,in_a3);
    uVar1 = 0xffffffff;
  }
  else {
    *param_1 = 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* PS1 0x8001BE64 */
u32 ending_8001BE64(u32 param_1,int param_2)
{
  u32 uVar1;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_2 == 0) {
    ending_8001CACC(((char *)0x80011F50u /* "AfsFileSize: invalid handle" */),0,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    uVar1 = *(u32 *)P(*(int *)P(param_2 + 8) + 8);
  }
  return uVar1;
}

/* PS1 0x8001BEA4 */
int ending_8001BEA4(u32 *param_1,int param_2,u8 *param_3,int param_4)
{
  u32 uVar1;
  if (param_2 == 0) {
    ending_8001CACC(((char *)0x80011F6Cu /* "AfsRead: invalid handle" */),0,param_3,param_4);
    param_4 = 0;
  }
  else {
    ending_8001C428(*param_1,*(int *)P(*(int *)P(param_2 + 8) + 4) + *(int *)P(param_2 + 4),0);
    uVar1 = *(u32 *)P(*(int *)P(param_2 + 8) + 8);
    if ((uVar1 < (u32)(param_4 + *(int *)P(param_2 + 4))) &&
       (param_4 = uVar1 - *(int *)P(param_2 + 4), param_4 == 0)) {
      param_4 = 0;
    }
    else {
      ending_8001C73C((CdlLOC *)P(*param_1),param_3,param_4);
      *(int *)P(param_2 + 4) = *(int *)P(param_2 + 4) + param_4;
    }
  }
  return param_4;
}

/* PS1 0x8001BF6C */
u32 ending_8001BF6C(int param_1,char *param_2,u16 param_3)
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

