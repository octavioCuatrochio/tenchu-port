/* MENU.EXE 0x80018000-0x8001A000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x80018338 */
void menu_80018338(void)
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

/* PS1 0x800183C4 */
u32 * menu_800183C4(u32 *param_1)
{
  short sVar1;
  u32 *puVar2;
  u32 *puVar3;
  u32 uVar4;
  if (param_1 == (u32 *)P(0x0)) {
    puVar2 = (u32 *)P(0x0);
  }
  else {
    puVar2 = menu_80013390(8);
    sVar1 = SsVabOpenHead((u8 *)P(param_1),-1);
    *(short *)P(puVar2) = sVar1;
    if (sVar1 == -1) {
      menu_80013BE0(((char *)0x80011834u /* "SOUND SETUP FAILURE" */));
    }
    uVar4 = ((int)((u32)*(u16 *)P((int)param_1 + 0x12) << 0x10) >> 7) + 0xa20;
    *(u16 *)P((int)puVar2 + 2) = *(u16 *)P((int)param_1 + 0x12);
    SsVabTransBody((u8 *)P((int)param_1 + uVar4),(short)*puVar2);
    SsVabTransCompleted(1);
    puVar3 = menu_80013560(param_1,uVar4);
    puVar2[1] = (u32)puVar3;
    puVar2 = menu_800138D0(puVar2);
  }
  return puVar2;
}

/* PS1 0x80018480 */
void menu_80018480(short *param_1)
{
  if (param_1 != (short *)P(0x0)) {
    SsUtAllKeyOff(0);
    SsVabClose(*param_1);
    menu_800137BC(*(int *)P(param_1 + 2));
    menu_800137BC((int)param_1);
  }
  return;
}

/* PS1 0x800184D0 */
int menu_800184D0(short *param_1,u16 param_2,u32 param_3)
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
    iVar4 = (*(short *)0x80059744u) + 1;
    iVar4 = iVar4 + ((iVar4 / 6 + (iVar4 >> 0x1f) >> 2) - (iVar4 >> 0x1f)) * -0x18;
    (*(short *)0x80059744u) = (short)iVar4;
    voll = (short)((param_3 & 0x7f) * (u32)(*(u8 *)0x8001005Bu) >> 7);
    uVar1 = SsUtKeyOnV((short)((u32)(iVar4 * 0x10000) >> 0x10),*param_1,(short)param_2 >> 4,
                       param_2 & 0xf,0x24,0,voll,voll);
    if (-1 < (int)((u32)uVar1 << 0x10)) {
      SsUtAutoPan((*(short *)0x80059744u),0x40,(short)((0x40 - uVar3) * 0x10000 >> 0x10),1);
      return (int)(*(short *)0x80059744u);
    }
  }
  return -1;
}

/* PS1 0x800185F0 */
int menu_800185F0(short *param_1,u16 param_2,u32 param_3)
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
    iVar4 = (*(short *)0x80059746u) + 1;
    iVar4 = iVar4 + ((iVar4 / 6 + (iVar4 >> 0x1f) >> 2) - (iVar4 >> 0x1f)) * -0x18;
    (*(short *)0x80059746u) = (short)iVar4;
    voll = (short)((param_3 & 0x7f) * (u32)(*(u8 *)0x8001005Bu) >> 7);
    uVar1 = SsUtKeyOnV((short)((u32)(iVar4 * 0x10000) >> 0x10),*param_1,(short)param_2 >> 4,
                       param_2 & 0xf,0x30,0,voll,voll);
    if (-1 < (int)((u32)uVar1 << 0x10)) {
      SsUtAutoPan((*(short *)0x80059746u),0x40,(short)((0x40 - uVar3) * 0x10000 >> 0x10),1);
      return (int)(*(short *)0x80059746u);
    }
  }
  return -1;
}

/* PS1 0x80018710 */
void menu_80018710(short param_1)
{
  if (param_1 < 0) {
    SsUtAllKeyOff(0);
  }
  else {
    SsUtKeyOffV(param_1);
  }
  return;
}

/* PS1 0x8001874C */
int menu_8001874C(int param_1,u32 param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  u32 uVar4;
  uVar4 = 0;
  if (param_1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = ((int)*(short *)P(param_1 + 2) << 0x14) >> 0x10;
    if (0 < iVar1) {
      iVar2 = 0;
      do {
        iVar3 = (iVar2 >> 0x10) * 0x20 + *(int *)P(param_1 + 4) + 0x820;
        if ((((int)*(short *)P(iVar3 + 0x14) == (int)(param_2 << 0x10) >> 0x14) &&
            (*(char *)P(iVar3 + 1) == '\x04')) && ((uVar4 & 0xf) == (param_2 & 0xf))) {
          return iVar2 >> 0x10;
        }
        uVar4 = uVar4 + 1;
        iVar2 = uVar4 * 0x10000;
      } while ((int)(uVar4 * 0x10000) >> 0x10 < iVar1);
    }
    iVar1 = -1;
  }
  return iVar1;
}

/* PS1 0x800187F8 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void menu_800187F8(short param_1,short param_2)
{
  u8 __frame[120] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 param4;
  u32 *puVar1;
  if (((u32 *)P(P(*(u32 *)0x80059748u))) != (u32 *)P(0x0)) {
    menu_80018480((short *)P((u32 *)P(P(*(u32 *)0x80059748u))));
  }
  *(u32 *)0x80059748u /*=A()*/ = (u32 *)P(0x0);
  if (-1 < param_2) {
    param4 = 'A';
    if (param_1 == 0) {
      param4 = 'R';
    }
    sprintf(FRAME_ARR(char, 104, 0),((char *)0x80011848u /* "%s%d%c.VAB" */),((char *)0x80011854u /* "K:\\WORK\\CDIMAGE\\SOUND\\STAGE" */),(int)param_2,param4);
    puVar1 = menu_80015BF0(FRAME_ARR(char, 104, 0));
    *(u32 *)0x80059748u /*=A()*/ = menu_800183C4(puVar1);
  }
  return;
}

/* PS1 0x80018888 */
int menu_80018888(u32 param_1,u16 param_2)
{
  int iVar1;
  iVar1 = menu_800184D0(((short *)P(P(*(u32 *)0x80059748u))),param_2,0x7f);
  return (int)(short)iVar1;
}

/* PS1 0x800188B8 */
int menu_800188B8(char *param_1)
{
  int iVar1;
  u32 *puVar2;
  int iVar3;
  GsIMAGE GStack_28;
  puVar2 = menu_80015BF0(param_1);
  menu_80015758((int)puVar2,&GStack_28);
  menu_8001552C((int)puVar2);
  iVar3 = menu_80015060((u16 *)P(&GStack_28),0x140,0xf0);
  iVar1 = (u32)*(u16 *)P(iVar3 + 0x26) * (u32)*(u16 *)P(iVar3 + 0x28);
  while (iVar1 = iVar1 + -1, -1 < iVar1) {
    *(short *)P(iVar1 * 2 + *(int *)P(iVar3 + 0x3c)) = (short)iVar1;
  }
  *(u16 *)P(iVar3 + 0x40) = 2;
  return iVar3;
}

/* PS1 0x8001894C */
void menu_8001894C(u16 param_1)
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
  if ((*(short *)0x80059750u) != 0) {
    iVar10 = 0x140;
  }
  if (((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u))) == (GsCOORDINATE2 *)P(0x0)) {
    puVar6 = menu_80015BF0(((char *)0x80011870u /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\fadeio.tim" */));
    menu_80015758((int)puVar6,&GStack_38);
    menu_8001552C((int)puVar6);
    *(u32 *)0x80059754u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u)))[1].coord.t[0] | 0x60000000;
  }
  pGVar2 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u)));
  uVar9 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u)))[1].coord.t[0] & 0x8fffffff;
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u)))[1].coord.t[0] = uVar9;
  if ((int)((u32)param_1 << 0x10) < 1) {
    uVar7 = 0x50000000;
  }
  else {
    uVar7 = 0x60000000;
  }
  pGVar2[1].coord.t[0] = uVar9 | uVar7;
  pGVar3 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u)));
  pGVar2 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u))) + 1;
  iVar8 = (int)(short)param_1;
  if (iVar8 < 0) {
    iVar8 = -iVar8;
  }
  uVar4 = (u8)iVar8;
  *(u8 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059754u)))[1].workm.m[1] + 2) = uVar4;
  *(u8 *)P((int)pGVar3[1].workm.m[1] + 3) = uVar4;
  *(u8 *)P(pGVar3[1].workm.m[1] + 1) = uVar4;
  uVar1 = *(u16 *)P((int)pGVar3[1].coord.t + 10);
  *(u16 *)P((int)pGVar3[1].coord.t + 6) = 0xff88;
  if (-0x79 < (int)(uVar1 + 0x78)) {
    do {
      *(short *)P(pGVar3[1].coord.t + 1) = (short)-iVar10;
      iVar8 = -iVar10;
      while (iVar8 <= iVar10) {
        GsSortSprite((GsSPRITE *)P((pGVar2->coord).t),((GsOT *)P(P(*(u32 *)0x80059810u))),1);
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

/* PS1 0x80018C60 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void menu_80018C60(char *param_1,int param_2)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u16 uVar2;
  int iVar3;
  u16 uVar4;
  SetDispMask(0);
  GsInitGraph2(0x140,0xf0,4,0,1);
  SsSetMVol(0x7f,0x7f);
  FRAME(RECT, 0).w = 0x1e0;
  FRAME(RECT, 0).x = 0;
  FRAME(RECT, 0).y = 0;
  FRAME(RECT, 0).h = 0x200;
  ClearImage(&FRAME(RECT, 0),'\0','\0','\0');
  DrawSync(0);
  menu_80017B30(param_1,0,0,0x1c0,1);
  SetDispMask(1);
  uVar4 = 0xffff;
  do {
    iVar3 = menu_80017C5C();
    VSync(0);
    GsSwapDispBuff();
    uVar2 = menu_8001778C(0);
    if (param_2 <= iVar3) break;
    bVar1 = uVar4 != 0;
    uVar4 = uVar2;
  } while ((bVar1) || ((uVar2 & 0x8f0) == 0));
  SsSetMVol(0,0);
  menu_80017D04();
  menu_80018DB8();
  GsInitGraph2(0x140,0xf0,4,1,0);
  GsInit3D();
  menu_80018DB8();
  SetDispMask(0);
  return;
}

/* PS1 0x80018DB8 */
void menu_80018DB8(void)
{
  menu_80013D5C();
  menu_80013DD8(2);
  menu_80013D5C();
  menu_80013DD8(2);
  return;
}

/* PS1 0x80018DF0 */
void menu_80018DF0(void)
{
  return;
}

/* PS1 0x80018DF8 */
int menu_80018DF8(void)
{
  u16 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  u32 uVar5;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 uVar6;
  int in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  short sVar11;
  iVar7 = 1;
  iVar8 = 0x80;
  iVar10 = -1;
  sVar11 = -1;
  iVar9 = -1;
  *(u32 *)0x80059840u /*=A()*/ = menu_80015BF0(((char *)0x80011898u /* "K:\\WORK\\CDIMAGE\\DEMO\\open\\title.arc" */));
  *(u32 *)0x80059844u /*=A()*/ = menu_80015BF0(((char *)0x800118BCu /* "K:\\WORK\\CDIMAGE\\DEMO\\open\\ttl_n.arc" */));
  menu_8001A410();
  menu_80019808(0,in_a1,in_a2,in_a3);
  menu_800192BC(0);
  (*(u32 *)0x80059864u) = 0xffffffff;
  (*(u32 *)0x80059860u) = 0xffffffff;
  (*(u32 *)0x80059868u) = 0xffffffff;
  (*(u32 *)0x8005986Cu) = 0;
  (*(u32 *)0x80059870u) = 0x32;
  (*(u32 *)0x80059878u) = 0xffffffff;
  (*(short *)0x80059880u) = -1;
  uVar6 = 0;
  menu_800169F4(0xc,0);
  do {
    iVar3 = menu_80016EC8();
  } while (iVar3 < 1);
  menu_80018DB8();
  SetDispMask(1);
  (*(int *)0x800596F4u) = 0;
LAB_80018eb4:
  do {
    iVar4 = iVar7 << 0x10;
    iVar3 = iVar9;
LAB_80018eb8:
    do {
      if (iVar4 == 0) {
        menu_80018DB8();
        SetDispMask(0);
        menu_80017294();
        menu_80019808(1,uVar6,in_a2,in_a3);
        menu_800192BC(1);
        menu_800137BC((int)((u32 *)P(P(*(u32 *)0x80059840u))));
        menu_800137BC((int)((u32 *)P(P(*(u32 *)0x80059844u))));
        return (int)(short)iVar10;
      }
      menu_80013D5C();
      uVar5 = (iVar7 + 2) * 0x10000 >> 0x10;
      if (10 < uVar5) {
override_jmp_80018ef4_case_1:
        if (1999 < (*(int *)0x800596F4u)) {
          iVar7 = -2;
        }
        goto LAB_800190ac;
      }
                    /* WARNING: Switch is manually overridden */
      switch(uVar5) {
      default:
        iVar8 = iVar8 + 8;
        iVar9 = iVar8 * 0x10000;
        if ((0x7f < iVar8 * 0x10000 >> 0x10) && (sVar2 = (short)iVar7, iVar7 = 0, sVar2 == -2)) {
          iVar10 = -1;
LAB_80019078:
          iVar9 = iVar8 << 0x10;
        }
        goto LAB_8001907c;
      case 2:
        goto override_jmp_80018ef4_case_1;
      case 3:
        iVar8 = iVar8 + -8;
        iVar9 = iVar8 * 0x10000;
        if (iVar8 * 0x10000 < 1) {
LAB_80018fa4:
          iVar7 = iVar7 + 1;
          iVar8 = 0;
          goto LAB_80019078;
        }
        goto LAB_8001907c;
      case 4:
        if (0x77 < (*(int *)0x800596F4u)) {
          (*(u32 *)0x80059868u) = 0;
          iVar7 = iVar7 + 1;
        }
        break;
      case 5:
        iVar4 = iVar8 + -8;
        if ((*(int *)0x800596F4u) < 0xfa) break;
        iVar9 = iVar4 * 0x10000 >> 0x10;
        if (iVar9 < -0x7f) {
          iVar7 = iVar7 + 1;
        }
        goto LAB_80019080;
      case 6:
        iVar9 = iVar8 << 0x10;
        if (300 < (*(int *)0x800596F4u)) {
          iVar8 = iVar8 + 2;
          iVar9 = iVar8 * 0x10000;
          if (-1 < iVar8 * 0x10000) goto LAB_80018fa4;
        }
LAB_8001907c:
        iVar9 = iVar9 >> 0x10;
        iVar4 = iVar8;
LAB_80019080:
        menu_8001894C((u16)iVar9);
        iVar8 = iVar4;
        break;
      case 7:
        if (399 < (*(int *)0x800596F4u)) {
          (*(u32 *)0x80059860u) = 0;
          iVar7 = iVar7 + 1;
        }
        break;
      case 8:
        if (499 < (*(int *)0x800596F4u)) {
          (*(u32 *)0x80059864u) = 0;
          iVar7 = iVar7 + 1;
        }
        break;
      case 9:
        if (0x289 < (*(int *)0x800596F4u)) {
          uVar6 = 1;
          menu_80018888(0,1);
          (*(short *)0x80059880u) = 0;
          iVar7 = iVar7 + 1;
        }
        break;
      case 10:
        if (699 < (*(int *)0x800596F4u)) {
          (*(u32 *)0x80059878u) = 0;
          iVar7 = iVar7 + 1;
        }
      }
LAB_800190ac:
      menu_8001A8E4();
      menu_80019EBC();
      if (-1 < iVar10 << 0x10) {
        menu_80019534((int)sVar11);
      }
      (*(u16 *)0x800596F8u) = 2;
      menu_80013DD8(0);
      uVar1 = menu_8001778C(0);
      iVar9 = CONCAT22(extraout_var,uVar1);
      if ((iVar3 != 0) || (sVar2 = (short)iVar7, iVar9 == 0)) goto LAB_80018eb4;
      iVar3 = iVar9;
      if (sVar2 != -3) {
        if ((sVar2 < -3) || (-1 < sVar2)) {
          if ((uVar1 & 0x8f0) != 0) {
            (*(int *)0x800596F4u) = 0;
            uVar6 = 2;
            menu_80018888(0,2);
            iVar8 = 0;
            menu_8001894C(0);
            (*(u32 *)0x80059868u) = 199;
            (*(u32 *)0x80059864u) = 0x7f;
            (*(u32 *)0x80059860u) = 0x7f;
            (*(u32 *)0x80059870u) = 5;
            (*(u32 *)0x80059878u) = 0x7f;
            iVar7 = -3;
            if ((*(short *)0x80059880u) < 0) {
              (*(short *)0x80059880u) = 0;
            }
            iVar10 = 0;
            sVar11 = 0;
          }
          goto LAB_80018eb4;
        }
        iVar4 = iVar7 << 0x10;
        goto LAB_80018eb8;
      }
      (*(int *)0x800596F4u) = 0;
      if ((iVar9 == 0x40) || (iVar9 == 0x800)) {
        uVar6 = 4;
        menu_80018888(0,4);
        iVar7 = -1;
      }
      if (iVar9 == 0x1000) {
        uVar6 = 3;
        menu_80018888(0,3);
        iVar10 = (short)iVar10 + 2;
        in_a2 = iVar10 / 3 + (iVar10 >> 0x1f);
        sVar11 = sVar11 + -1;
        iVar10 = iVar10 + (in_a2 - (iVar10 >> 0x1f)) * -3;
      }
      iVar4 = iVar7 << 0x10;
    } while (iVar9 != 0x4000);
    uVar6 = 3;
    menu_80018888(0,3);
    iVar10 = (short)iVar10 + 1;
    in_a2 = iVar10 / 3 + (iVar10 >> 0x1f);
    sVar11 = sVar11 + 1;
    iVar10 = iVar10 + (in_a2 - (iVar10 >> 0x1f)) * -3;
  } while( true );
}

/* PS1 0x80019534 */
void menu_80019534(int param_1)
{
  u16 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uVar1 = *(u16 *)P(((u32 *)P(P(*(u32 *)0x8008F310u))) + 0x14);
  iVar5 = (-(u32)uVar1 - ((param_1 << 0x10) >> 4) / 3) * 0x10000;
  iVar3 = iVar5 >> 0x10;
  if (iVar3 != 0) {
    iVar6 = iVar3;
    if (iVar3 < 0) {
      iVar6 = -iVar3;
    }
    if (iVar6 < 0xc9) {
      if (iVar6 == 1) {
        sVar2 = uVar1 + (short)((u32)iVar5 >> 0x10);
      }
      else {
        sVar2 = uVar1 + (short)(iVar3 - (iVar5 >> 0x1f) >> 1);
      }
    }
    else {
      if (iVar6 == 0) {
        trap(0x1c00);
      }
      if ((iVar6 == -1) && (iVar3 * 200 == -0x80000000)) {
        trap(0x1800);
      }
      sVar2 = uVar1 + (short)((iVar3 * 200) / iVar6);
    }
    *(short *)P(((u32 *)P(P(*(u32 *)0x8008F310u))) + 0x14) = sVar2;
    menu_80013F94(((u32 *)P(P(*(u32 *)0x8008F310u))));
  }
  iVar5 = 3;
  iVar3 = 0x30000;
  do {
    iVar7 = *(int *)P((int)((u32 *)0x8008F310u) + (iVar3 >> 0xe));
    uVar1 = *(u16 *)P(iVar7 + 0x50);
    iVar6 = ((u32)*(u16 *)P(*(int *)P((iVar3 >> 0xe) + -0x7ff70cf4) + 0x50) - (u32)uVar1) *
            0x10000;
    iVar3 = iVar6 >> 0x10;
    if (iVar3 != 0) {
      iVar4 = iVar3;
      if (iVar3 < 0) {
        iVar4 = -iVar3;
      }
      if (iVar4 == 1) {
        sVar2 = (short)((u32)iVar6 >> 0x10);
      }
      else {
        sVar2 = (short)(iVar3 - (iVar6 >> 0x1f) >> 1);
      }
      *(u16 *)P(iVar7 + 0x50) = uVar1 + sVar2;
      menu_80013F94(((u32 *)P(*(u32 *)P((int)((u32 *)0x8008F310u) + ((iVar5 << 0x10) >> 0xe)))));
    }
    iVar5 = iVar5 + -1;
    iVar3 = iVar5 * 0x10000;
  } while (0 < iVar5 * 0x10000);
  iVar3 = 0;
  do {
    iVar5 = iVar3 << 0x10;
    iVar3 = iVar3 + 1;
    menu_80014230(((GsCOORDINATE2 *)P(*(u32 *)P((int)((u32 *)0x8008F310u) + (iVar5 >> 0xe)))));
  } while (iVar3 * 0x10000 >> 0x10 < 4);
  *(u32 *)P((*(int *)0x80059858u) + 0x68) = *(u32 *)P((*(int *)0x80059858u) + 0x68) & 0xffbfffff;
  *(u32 *)P((*(int *)0x8005985Cu) + 0x68) = *(u32 *)P((*(int *)0x8005985Cu) + 0x68) & 0xffbfffff;
  iVar3 = (*(int *)0x80059858u);
  *(u16 *)P((*(int *)0x8005985Cu) + 0x6e) = 0x1c;
  *(u16 *)P(iVar3 + 0x6e) = 0x1c;
  GsSortSprite((GsSPRITE *)P((*(int *)0x80059858u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),4);
  GsSortSprite((GsSPRITE *)P((*(int *)0x8005985Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),3);
  *(u32 *)P((*(int *)0x80059858u) + 0x68) = *(u32 *)P((*(int *)0x80059858u) + 0x68) | 0x400000;
  *(u32 *)P((*(int *)0x8005985Cu) + 0x68) = *(u32 *)P((*(int *)0x8005985Cu) + 0x68) | 0x400000;
  iVar3 = (*(int *)0x80059858u);
  *(u16 *)P((*(int *)0x8005985Cu) + 0x6e) = 0x3c;
  *(u16 *)P(iVar3 + 0x6e) = 0x3c;
  GsSortSprite((GsSPRITE *)P((*(int *)0x80059858u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),4);
  GsSortSprite((GsSPRITE *)P((*(int *)0x8005985Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),3);
  return;
}

/* PS1 0x80019808 */
/*CHECK 15 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void menu_80019808(short param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  u32 uVar2;
  char cVar3;
  short *psVar4;
  short sVar5;
  int iVar6;
  GsCOORDINATE2 *pGVar7;
  u32 in_t0;
  u32 uVar8;
  u16 *puVar9;
  u32 in_t2;
  int iVar10;
  GsIMAGE GStack_38;
  if (param_1 == 0) {
    iVar10 = menu_800167AC(((short *)P(P(*(u32 *)0x80059840u))),1);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    *(u32 *)0x8008F2D0u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    psVar4 = ((short *)P(P(*(u32 *)0x80059840u)));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D0u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D0u)))[1].coord.t[0] | 0x60000000;
    iVar10 = menu_800167AC(psVar4,2);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    *(u32 *)0x8008F2D4u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    psVar4 = ((short *)P(P(*(u32 *)0x80059840u)));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D4u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D4u)))[1].coord.t[0] | 0x60000000;
    *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D4u)))[1].coord.t + 6) = 0x3c;
    iVar10 = menu_800167AC(psVar4,3);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    *(u32 *)0x8008F2D8u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    psVar4 = ((short *)P(P(*(u32 *)0x80059840u)));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D8u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D8u)))[1].coord.t[0] | 0x60000000;
    *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D8u)))[1].coord.t + 6) = 2;
    iVar10 = menu_800167AC(psVar4,6);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    *(u32 *)0x80059848u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    psVar4 = ((short *)P(P(*(u32 *)0x80059840u)));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059848u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059848u)))[1].coord.t[0] | 0x40000000;
    *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059848u)))[1].coord.t + 1) = 0xffab;
    *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059848u)))[1].coord.t + 6) = 0x2d;
    iVar10 = menu_800167AC(psVar4,7);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    *(u32 *)0x8005984Cu /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x8005984Cu)))[1].coord.t + 1) = 0xffa7;
    pGVar7 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8005984Cu)));
    *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8005984Cu)))[1].coord.t + 6) = 9;
    puVar9 = ((u32 *)0x80092230u);
    (*(s32 *)0x80092230u) = psx_ulw((void *)P(GStack_38.clut));
    (*(u32 *)0x80092234u) = psx_ulw((void *)P((GStack_38.clut + 1)));
    (*(u32 *)0x80092238u) = psx_ulw((void *)P((GStack_38.clut + 2)));
    (*(u32 *)0x8009223Cu) = psx_ulw((void *)P((GStack_38.clut + 3)));
    (*(u32 *)0x80092240u) = psx_ulw((void *)P((GStack_38.clut + 4)));
    (*(u32 *)0x80092244u) = psx_ulw((void *)P((GStack_38.clut + 5)));
    (*(u32 *)0x80092248u) = psx_ulw((void *)P((GStack_38.clut + 6)));
    (*(u32 *)0x8009224Cu) = psx_ulw((void *)P((GStack_38.clut + 7)));
    memset((u8 *)P((u32 *)0x80092230u),'\0',0x20);
    FRAME(RECT, 0).w = 0x10;
    FRAME(RECT, 0).h = 1;
    (*(short *)0x8005987Cu) = GStack_38.cx;
    FRAME(RECT, 0).x = GStack_38.cx;
    (*(short *)0x8005987Eu) = GStack_38.cy;
    FRAME(RECT, 0).y = GStack_38.cy;
    LoadImage(&FRAME(RECT, 0),(u_long *)P((u32 *)0x80092230u));
    iVar10 = menu_800167AC(((short *)P(P(*(u32 *)0x80059840u))),4);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    *(u32 *)0x8008F2E0u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2E0u)))[1].coord.t + 10) =
         *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2E0u)))[1].coord.t + 10) / 5;
    iVar10 = 1;
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2E0u)))[1].workm.m[2][1] = GStack_38.ph / 10;
    do {
      pGVar7 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2E0u)))->flg,(u16 *)P(0x0));
      (((u32 *)0x8008F2E0u))[(short)iVar10 * 2] = pGVar7;
      uVar8 = (GStack_38.ph / 5) * (int)(short)iVar10;
      iVar10 = iVar10 + 1;
      *(char *)P((int)pGVar7[1].workm.m[0] + 3) =
           *(char *)P((int)pGVar7[1].workm.m[0] + 3) + (char)uVar8;
    } while (iVar10 * 0x10000 >> 0x10 < 5);
    iVar6 = 1;
    iVar10 = menu_800167AC(((short *)P(P(*(u32 *)0x80059840u))),5);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    (*(u32 *)0x80092210u) = psx_ulw((void *)P(GStack_38.clut));
    (*(u32 *)0x80092214u) = psx_ulw((void *)P((GStack_38.clut + 1)));
    (*(u32 *)0x80092218u) = psx_ulw((void *)P((GStack_38.clut + 2)));
    (*(u32 *)0x8009221Cu) = psx_ulw((void *)P((GStack_38.clut + 3)));
    (*(u32 *)0x80092220u) = psx_ulw((void *)P((GStack_38.clut + 4)));
    (*(u32 *)0x80092224u) = psx_ulw((void *)P((GStack_38.clut + 5)));
    (*(u32 *)0x80092228u) = psx_ulw((void *)P((GStack_38.clut + 6)));
    uVar8 = (int)GStack_38.clut + 0x1fU & 3;
    uVar1 = (u32)(GStack_38.clut + 7) & 3;
    (*(short *)0x80059874u) = GStack_38.cx;
    FRAME(RECT, 0).x = GStack_38.cx;
    FRAME(RECT, 0).y = GStack_38.cy;
    FRAME(RECT, 0).w = 0x10;
    (*(short *)0x80059876u) = GStack_38.cy;
    FRAME(RECT, 0).h = 1;
    (*(s32 *)0x8009222Cu) =
         ((*(int *)P(((int)GStack_38.clut + 0x1fU) - uVar8) << ((((3 - uVar8) * 8)) & 31) |
          (*(u32 *)0x80092220u) & 0xffffffffU >> ((((uVar8 + 1) * 8)) & 31)) & -1 << ((((4 - uVar1) * 8)) & 31) |
         *(u32 *)P((int)(GStack_38.clut + 7) - uVar1) >> uVar1 * 8) & 0xffff7fff;
    LoadImage(&FRAME(RECT, 0),((u32 *)0x80092210u));
    *(u32 *)0x8008F2E4u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2E4u)))[1].coord.t + 10) =
         *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2E4u)))[1].coord.t + 10) >> 2;
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2E4u)))[1].workm.m[2][1] = GStack_38.ph >> 3;
    do {
      pGVar7 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2E4u)))->flg,(u16 *)P(0x0));
      (((u32 *)0x8008F2E4u))[(short)iVar6 * 2] = pGVar7;
      cVar3 = (char)iVar6;
      iVar6 = iVar6 + 1;
      *(char *)P((int)pGVar7[1].workm.m[0] + 3) =
           *(char *)P((int)pGVar7[1].workm.m[0] + 3) + (char)(GStack_38.ph >> 2) * cVar3;
    } while (iVar6 * 0x10000 >> 0x10 < 4);
    iVar10 = 0;
    do {
      iVar6 = iVar10 << 0x10;
      iVar10 = iVar10 + 1;
      iVar6 = *(int *)P((int)((u32 *)0x8008F2E0u) + (iVar6 >> 0xe));
      *(u32 *)P(iVar6 + 0x68) = *(u32 *)P(iVar6 + 0x68) | 0x50000000;
    } while (iVar10 * 0x10000 >> 0x10 < 9);
    iVar10 = menu_800167AC(((short *)P(P(*(u32 *)0x80059844u))),0);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    *(u32 *)0x80059850u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    psVar4 = ((short *)P(P(*(u32 *)0x80059844u)));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059850u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059850u)))[1].coord.t[0] | 0x50000000;
    *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059850u)))[1].coord.t + 1) = 0xffb4;
    iVar10 = menu_800167AC(psVar4,1);
    menu_80015758(iVar10,&GStack_38);
    menu_8001558C(iVar10);
    *(u32 *)0x80059854u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059854u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059854u)))[1].coord.t[0] | 0x50000000;
    *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059854u)))[1].coord.t + 1) = 0x4c;
    pGVar7 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059850u)));
    sVar5 = 0x6c - (GStack_38.ph >> 1);
    *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059854u)))[1].coord.t + 6) = sVar5;
    *(short *)P((int)pGVar7[1].coord.t + 6) = sVar5;
  }
  else {
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D0u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D4u))));
    iVar10 = 0;
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8008F2D8u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059850u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059854u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059848u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8005984Cu))));
    do {
      iVar6 = iVar10 << 0x10;
      iVar10 = iVar10 + 1;
      menu_800137BC(*(int *)P((int)((u32 *)0x8008F2E0u) + (iVar6 >> 0xe)));
    } while (iVar10 * 0x10000 >> 0x10 < 9);
  }
  return;
}

/* PS1 0x80019EBC */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void menu_80019EBC(void)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 uVar1;
  short sVar2;
  u32 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  u16 pri;
  int a;
  int iVar7;
  GsSPRITE *pGVar8;
  GsSPRITE *_29;
  int iVar9;
  iVar6 = (*(int *)0x8008F2D0u);
  if (-1 < (int)(*(u32 *)0x80059860u)) {
    pGVar8 = (GsSPRITE *)P((*(int *)0x8008F2D0u) + 0x68);
    uVar3 = (*(u32 *)0x80059860u) + 1;
    if ((int)(*(u32 *)0x80059860u) < 0x80) {
      (*(u32 *)0x80059860u) = uVar3;
      if (0x7f < (int)uVar3) {
        (*(u32 *)0x80059860u) = 0x80;
      }
      uVar3 = (*(u32 *)0x80059860u) & 0xffff;
      *(short *)P((*(int *)0x8008F2D0u) + 0x6e) = (short)-uVar3 + 0x44;
      uVar1 = (u8)(*(u32 *)0x80059860u);
      sVar2 = (short)((int)((-uVar3 + 0x80) * 0x10000) >> 0xb) + 0x1000;
      *(short *)P(iVar6 + 0x86) = sVar2;
      *(short *)P(iVar6 + 0x84) = sVar2;
      *(u8 *)P(iVar6 + 0x7e) = uVar1;
      *(u8 *)P(iVar6 + 0x7d) = uVar1;
      *(u8 *)P(iVar6 + 0x7c) = uVar1;
    }
    GsSortSprite(pGVar8,((GsOT *)P(P(*(u32 *)0x80059810u))),0x4df);
  }
  iVar4 = (*(int *)0x8008F2D8u);
  iVar6 = (*(int *)0x8008F2D4u);
  if (-1 < (*(int *)0x80059864u)) {
    pGVar8 = (GsSPRITE *)P((*(int *)0x8008F2D8u) + 0x68);
    _29 = (GsSPRITE *)P((*(int *)0x8008F2D4u) + 0x68);
    if ((*(int *)0x80059864u) < 0x80) {
      (*(int *)0x80059864u) = (*(int *)0x80059864u) + 1;
      if (0x7f < (*(int *)0x80059864u)) {
        (*(int *)0x80059864u) = 0x80;
      }
      uVar1 = (u8)(*(int *)0x80059864u);
      *(u8 *)P((*(int *)0x8008F2D4u) + 0x7e) = (u8)(*(int *)0x80059864u);
      *(u8 *)P(iVar6 + 0x7d) = uVar1;
      *(u8 *)P(iVar6 + 0x7c) = uVar1;
      uVar1 = (u8)(*(int *)0x80059864u);
      *(u8 *)P(iVar4 + 0x7e) = (u8)(*(int *)0x80059864u);
      *(u8 *)P(iVar4 + 0x7d) = uVar1;
      *(u8 *)P(iVar4 + 0x7c) = uVar1;
      *(short *)P(iVar4 + 0x84) = (short)(*(int *)0x80059864u) << 5;
    }
    GsSortSprite(_29,((GsOT *)P(P(*(u32 *)0x80059810u))),0x4df);
    GsSortSprite(pGVar8,((GsOT *)P(P(*(u32 *)0x80059810u))),0x4df);
  }
  iVar6 = (int)(*(short *)0x80059880u);
  if (-1 < iVar6) {
    if ((2 < iVar6) && ((iVar6 % 3 & 0xffffU) == 0)) {
      iVar9 = 0;
      iVar4 = 0;
      do {
        if (iVar4 >> 0x10 == (int)*(short *)P(((u8 *)0x8004EE50u) + ((iVar6 / 3 + -1) * 0x10000 >> 0xf))) {
          iVar5 = rand();
          (((u16 *)0x80092230u))[iVar4 >> 0x10] = (u16)iVar5 & 0xf | 0x10;
        }
        iVar9 = iVar9 + 1;
        iVar4 = iVar9 * 0x10000;
      } while (iVar9 * 0x10000 >> 0x10 < 0x10);
      FRAME(RECT, 0).w = 0x10;
      FRAME(RECT, 0).h = 1;
      FRAME(RECT, 0).x = (*(short *)0x8005987Cu);
      FRAME(RECT, 0).y = (*(short *)0x8005987Eu);
      LoadImage(&FRAME(RECT, 0),(u_long *)P((u16 *)0x80092230u));
    }
    if ((*(short *)0x80059880u) < 0x2b) {
      (*(short *)0x80059880u) = (*(short *)0x80059880u) + 1;
    }
    GsSortSprite((GsSPRITE *)P((*(int *)0x8005984Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0x4de);
    GsSortSprite((GsSPRITE *)P((*(int *)0x80059848u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0x4de);
  }
  if (-1 < (*(int *)0x80059868u)) {
    (*(u32 *)0x8005986Cu) = (*(u32 *)0x8005986Cu) + (*(int *)0x80059870u);
    iVar6 = (*(int *)0x80059868u) + 1;
    if ((*(int *)0x80059868u) < 200) {
      (*(int *)0x80059868u) = iVar6;
      if (iVar6 == 200) {
        FRAME(RECT, 8).w = 0x10;
        FRAME(RECT, 8).h = 1;
        (*(u16 *)0x8009222Cu) = (*(u16 *)0x8009222Cu) | 0x8000;
        FRAME(RECT, 8).x = (*(short *)0x80059874u);
        FRAME(RECT, 8).y = (*(short *)0x80059876u);
        LoadImage(&FRAME(RECT, 8),((u32 *)0x80092210u));
      }
    }
    else if ((5 < (*(int *)0x80059870u)) && ((*(int *)0x800596F4u) == ((*(int *)0x800596F4u) / 10) * 10)) {
      (*(int *)0x80059870u) = (*(int *)0x80059870u) + -1;
    }
    iVar6 = 0;
    iVar4 = ((200 - (*(int *)0x80059868u)) * -2 + 0x50) * 0x10000 >> 0x10;
    do {
      iVar7 = (int)(short)iVar6;
      iVar9 = (((u32 *)0x8008F2E0u))[iVar7];
      a = (int)((((*(u32 *)0x8005986Cu) & 0xffff) + (iVar7 << 0xc) / 9) * 0x10000) >> 0x10;
      iVar5 = rcos(a);
      *(short *)P(iVar9 + 0x6c) = (short)(iVar4 * iVar5 >> 0xc);
      iVar5 = rsin(a);
      iVar6 = iVar6 + 1;
      *(int *)P(iVar9 + 0x88) = (iVar7 * 0x28 + ((int)((*(u32 *)0x8005986Cu) * 0x168) >> 0xc) + 0x5a) * 0x1000
      ;
      *(short *)P(iVar9 + 0x6e) = (short)(iVar4 * iVar5 >> 0xc) + -0x18;
    } while (iVar6 * 0x10000 >> 0x10 < 9);
    iVar6 = 0;
    do {
      pri = 0;
      if (199 < (*(int *)0x80059868u)) {
        pri = 0x4e0;
      }
      GsSortSprite((GsSPRITE *)P(*(int *)P((int)((u32 *)0x8008F2E0u) + ((iVar6 << 0x10) >> 0xe)) + 0x68),
                   ((GsOT *)P(P(*(u32 *)0x80059810u))),pri);
      iVar6 = iVar6 + 1;
    } while (iVar6 * 0x10000 >> 0x10 < 9);
  }
  iVar6 = (*(int *)0x80059850u);
  if (-1 < (*(int *)0x80059878u)) {
    if ((*(int *)0x80059878u) < 0x80) {
      uVar1 = (u8)(*(int *)0x80059878u);
      *(u8 *)P((*(int *)0x80059850u) + 0x7e) = (u8)(*(int *)0x80059878u);
      *(u8 *)P(iVar6 + 0x7d) = uVar1;
      *(u8 *)P(iVar6 + 0x7c) = uVar1;
      iVar6 = (*(int *)0x80059854u);
      uVar1 = (u8)(*(int *)0x80059878u);
      *(u8 *)P((*(int *)0x80059854u) + 0x7e) = (u8)(*(int *)0x80059878u);
      *(u8 *)P(iVar6 + 0x7d) = uVar1;
      *(u8 *)P(iVar6 + 0x7c) = uVar1;
      (*(int *)0x80059878u) = (*(int *)0x80059878u) + 1;
    }
    GsSortSprite((GsSPRITE *)P((*(int *)0x80059850u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),2);
    GsSortSprite((GsSPRITE *)P((*(int *)0x80059854u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),2);
  }
  return;
}

