/* MENU.EXE 0x80022000-0x80024000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x80022680 */
void menu_80022680(void)
{
  u16 uVar1;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  int iVar2;
  u32 uVar3;
  int iVar4;
  int unaff_s1 = 0;  /*CHECK a register the caller left: 0 assumed*/
  menu_800245B4();
  do {
    menu_80013D5C();
    uVar1 = menu_8001778C(0);
    iVar2 = CONCAT22(extraout_var,uVar1);
    iVar4 = 0;
    if ((unaff_s1 == 0) && (iVar2 != 0)) {
      iVar4 = iVar2;
    }
    uVar3 = menu_800210D8(iVar4);
    (*(u16 *)0x800596F8u) = 2;
    menu_80013DD8(2);
    unaff_s1 = iVar2;
  } while ((short)uVar3 == 0);
  return;
}

/* PS1 0x80022708 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void menu_80022708(short param_1)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  if (((u32 *)P(P(*(u32 *)0x800597C4u))) != (u32 *)P(0x0)) {
    menu_800137BC((int)((u32 *)P(P(*(u32 *)0x800597C4u))));
  }
  sprintf(FRAME_ARR(char, 64, 0),((char *)0x80012078u /* "%sSTAGE%d%c.CAD" */),((char *)0x80012088u /* "K:\\WORK\\CDIMAGE\\ANIM\\" */),(int)param_1,'R');
  *(u32 *)0x800597C4u /*=A()*/ = menu_80015BF0(FRAME_ARR(char, 64, 0));
  *(u32 *)0x800597C8u /*=A()*/ = ((u32 *)P(P(*(u32 *)0x800597C4u)));
  (*(u8 *)0x800926F8u) = 0;
  return;
}

/* PS1 0x80022780 */
u32 menu_80022780(int param_1,short *param_2)
{
  int bVar1;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 uVar2;
  int iVar3;
  bVar1 = menu_80022834(param_2);
  if ((CONCAT31(extraout_var,bVar1) & 0xffff) == 0) {
    uVar2 = 0;
  }
  else {
    if ((*(char *)0x800926F8u) != '\0') {
      iVar3 = menu_80024654((u8 *)P((char *)0x800926F8u));
      menu_800246C8(((void *)P(*(u32 *)P((*(int *)0x80059810u) + 4))),0xa0 - iVar3 / 2,0xd4,(u8 *)P((char *)0x800926F8u));
    }
    uVar2 = 1;
    if (*(short *)P((*(int *)0x800597C8u) + 2) <= param_1) {
      (*(int *)0x800597C8u) = (*(int *)0x800597C8u) + 0xc;
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* PS1 0x80022834 */
int menu_80022834(short *param_1)
{
  short sVar1;
  sVar1 = (*((short *)P(P(*(u32 *)0x800597C8u))));
  while (sVar1 != 1) {
    sVar1 = (*((short *)P(P(*(u32 *)0x800597C8u))));
    if (sVar1 == 5) {
      menu_800185F0(param_1,((short *)P(P(*(u32 *)0x800597C8u)))[2],0x7f);
    }
    else if ((5 < sVar1) && (sVar1 == 8)) {
      if (((short *)P(P(*(u32 *)0x800597C8u)))[1] == -1) {
        (*(u8 *)0x800926F8u) = 0;
      }
      else {
        strcpy(((u8 *)0x800926F8u),(char *)P((*(int *)0x800597C4u) + ((short *)P(P(*(u32 *)0x800597C8u)))[1]));
      }
    }
    sVar1 = ((short *)P(P(*(u32 *)0x800597C8u)))[6];
    *(u32 *)0x800597C8u /*=A()*/ = ((short *)P(P(*(u32 *)0x800597C8u))) + 6;
  }
  return ((short *)P(P(*(u32 *)0x800597C8u)))[1] != 0;
}

/* PS1 0x80022910 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void menu_80022910(char *param_1,int param_2,u_short param_3)
{
  u8 __frame[192] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u16 uVar2;
  u32 *puVar3;
  int iVar4;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  int iVar5;
  SetDispMask(0);
  GsInitGraph2(0x140,0xf0,4,0,param_3);
  SsSetMVol(0x7f,0x7f);
  FRAME_ARR(RECT, 9, 0)[0].w = 0x280;
  FRAME_ARR(RECT, 9, 0)[0].x = 0;
  FRAME_ARR(RECT, 9, 0)[0].y = 0;
  FRAME_ARR(RECT, 9, 0)[0].h = 0x200;
  ClearImage(FRAME_ARR(RECT, 9, 0),'\0','\0','\0');
  menu_80018DB8();
  menu_800245B4();
  menu_800187F8(0,-1);
  sprintf(FRAME_ARR(char, 96, 72),((char *)0x800120A0u /* "%sTRAINING.VAB" */),((char *)0x800120B0u /* "K:\\WORK\\CDIMAGE\\SOUND\\" */));
  puVar3 = menu_80015BF0(FRAME_ARR(char, 96, 72));
  puVar3 = menu_800183C4(puVar3);
  DrawSync(0);
  menu_80017B30(param_1,0,0,0x1c0,param_3);
  (*(u32 *)0x800596F4u) = 0;
  SetDispMask(1);
  do {
    menu_80013D5C();
    iVar4 = menu_80017C5C();
    bVar1 = menu_80022834((short *)P(puVar3));
    if ((CONCAT31(extraout_var,bVar1) & 0xffff) != 0) {
      if ((*(char *)0x800926F8u) != '\0') {
        iVar5 = menu_80024654((u8 *)P((char *)0x800926F8u));
        menu_800246C8(((void *)P(*(u32 *)P((*(int *)0x80059810u) + 4))),0xa0 - iVar5 / 2,0xd4,(u8 *)P((char *)0x800926F8u));
      }
      if (*(short *)P((*(int *)0x800597C8u) + 2) <= iVar4) {
        (*(int *)0x800597C8u) = (*(int *)0x800597C8u) + 0xc;
      }
    }
    VSync(0);
    GsDrawOt(P((*(int *)0x80059810u)));
    DrawSync(0);
    GsSwapDispBuff();
  } while ((iVar4 < param_2) && (uVar2 = menu_8001778C(0), (uVar2 & 0x8f0) == 0));
  SsSetMVol(0,0);
  menu_80017D04();
  menu_80018480((short *)P(puVar3));
  menu_80018DB8();
  GsInitGraph2(0x140,0xf0,4,1,0);
  GsInit3D();
  menu_80018DB8();
  SetDispMask(0);
  return;
}

/* PS1 0x80022B64 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80022B64(void)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  int iVar4;
  short sVar5;
  int iVar6;
  int unaff_s2 = 0;  /*CHECK a register the caller left: 0 assumed*/
  sVar5 = 1;
  puVar1 = (u8 *)P((int)&FRAME(RECT, 0).y + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x800597CCu) >> ((((3 - uVar2) * 8)) & 31);
  (*(u32 *)P((u8 *)P(&FRAME(RECT, 0)) + 0)) = (*(u32 *)0x800597CCu);
  puVar1 = (u8 *)P((int)&FRAME(RECT, 0).h + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x800597D0u) >> ((((3 - uVar2) * 8)) & 31);
  (*(u32 *)P((u8 *)P(&FRAME(RECT, 0)) + 4)) = (*(u32 *)0x800597D0u);
  iVar6 = 0x80;
  menu_80022D84();
  SetDispMask(0);
  ClearImage(&FRAME(RECT, 0),'\0','\0','\0');
  GsInitGraph2(0x280,0xf0,4,1,0);
  GsInit3D();
  menu_80023110();
  menu_800169F4(0xd,1);
  menu_80018DB8();
  DrawSync(0);
  SetDispMask(1);
  do {
    menu_80013D5C();
    if (sVar5 == 2) {
      unaff_s2 = menu_80023910();
      if ((short)unaff_s2 != 1) {
        sVar5 = 3;
      }
LAB_80022ce0:
      menu_80023528();
    }
    else if (sVar5 < 3) {
      iVar4 = iVar6 + -8;
      if (sVar5 == 1) {
        if (iVar4 * 0x10000 < 1) {
          sVar5 = 2;
          iVar4 = 0;
          (*(u32 *)0x800596F4u) = 0;
        }
        menu_8001894C((u16)iVar4);
        iVar6 = iVar4;
      }
      else {
        sVar5 = -1;
      }
    }
    else {
      iVar4 = iVar6 + 8;
      if (sVar5 == 3) {
        if (0x7f < iVar4 * 0x10000 >> 0x10) {
          iVar4 = 0x80;
          sVar5 = 0;
        }
        menu_8001894C((u16)iVar4);
        iVar6 = iVar4;
        goto LAB_80022ce0;
      }
      sVar5 = -1;
    }
    menu_800241DC(((int *)P(P(*(u32 *)0x80059984u))),0x14);
    (*(u16 *)0x800596F8u) = 2;
    menu_80013DD8(2);
    if (sVar5 == 0) {
      menu_80017294();
      menu_80018DB8();
      menu_80022FC0();
      GsInitGraph2(0x140,0xf0,4,1,0);
      GsInit3D();
      menu_80018DB8();
      SetDispMask(0);
      return (int)(short)unaff_s2;
    }
  } while( true );
}

/* PS1 0x80022D84 */
void menu_80022D84(void)
{
  u32 *puVar1;
  u32 uVar2;
  u16 *puVar3;
  u32 *puVar4;
  u8 *pbVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  short sVar11;
  iVar6 = 0;
  puVar4 = ((u32 *)0x80092748u);
  (*(u32 *)0x8005996Cu) = 0;
  (*(u32 *)0x80059988u) = 0;
  (*(u32 *)0x80059984u) = 0;
  (*(u32 *)0x80059974u) = 0;
  (*(u32 *)0x80059978u) = 0;
  (*(u32 *)0x8005997Cu) = 0;
  (*(u32 *)0x80059980u) = 0;
  do {
    iVar8 = 2;
    puVar1 = puVar4 + 2;
    do {
      *puVar1 = 0;
      iVar8 = iVar8 + -1;
      puVar1 = puVar1 + -1;
    } while (-1 < iVar8);
    iVar6 = iVar6 + 1;
    puVar4 = puVar4 + 3;
  } while (iVar6 < 5);
  iVar6 = 2;
  puVar4 = ((u32 *)0x80092790u);
  do {
    *puVar4 = 0;
    iVar6 = iVar6 + -1;
    puVar4 = puVar4 + -1;
  } while (-1 < iVar6);
  iVar6 = 0;
  iVar10 = 0;
  uVar2 = (u32)(*(u8 *)0x80010004u);
  iVar8 = 0;
  (*(u8 *)0x8005998Cu) = (((u8 *)0x80010060u))[uVar2];
  (*(u16 *)0x8005998Eu) = 1;
  (*(u16 *)0x80059990u) = 1;
  (*(u16 *)0x80059992u) = 0;
  (*(u16 *)0x80059994u) = 0;
  (*(u32 *)0x800596F4u) = 0;
  (*(u32 *)0x80059998u) = 0;
  (*(u32 *)0x8005999Cu) = 0;
  do {
    sVar11 = -1;
    iVar7 = 0;
    iVar9 = 0;
    do {
      pbVar5 = (u8 *)P(uVar2 * 0x1d4 + *(short *)P((int)((u16 *)0x80050FB6u) + iVar10) * 0x24 + -0x7ffeff9c
                       + iVar9);
      puVar3 = P(menu_8002432C(pbVar5,*(short *)P((int)((u16 *)0x80050FB6u) + iVar10)));
      if ((u32)*pbVar5 + (u32)pbVar5[1] == 0) {
        *(u16 *)P((int)((u16 *)0x800927A8u) + iVar7 * 2 + iVar8) = 0xffff;
      }
      else {
        *(u16 *)P((int)((u16 *)0x800927A8u) + iVar7 * 2 + iVar8) = puVar3[5];
        if (sVar11 < (short)puVar3[5]) {
          sVar11 = puVar3[5];
        }
      }
      iVar7 = iVar7 + 1;
      iVar9 = iVar9 + 0xc;
    } while (iVar7 < 3);
    *(short *)P((int)((u16 *)0x800927E8u) + iVar10) = sVar11;
    iVar10 = iVar10 + 2;
    iVar6 = iVar6 + 1;
    iVar8 = iVar8 + 6;
  } while (iVar6 < 10);
  (*(u16 *)0x80059750u) = 1;
  return;
}

/* PS1 0x80022FC0 */
void menu_80022FC0(void)
{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  if ((*(int *)0x8005996Cu) != 0) {
    menu_800137BC((*(int *)0x8005996Cu));
  }
  if ((*(int *)0x80059974u) != 0) {
    menu_800137BC((*(int *)0x80059974u));
  }
  if ((*(int *)0x80059978u) != 0) {
    menu_800137BC((*(int *)0x80059978u));
  }
  if ((*(int *)0x8005997Cu) != 0) {
    menu_800137BC((*(int *)0x8005997Cu));
  }
  if ((*(int *)0x80059980u) != 0) {
    menu_800137BC((*(int *)0x80059980u));
  }
  iVar4 = 0;
  menu_800242E4(((int *)P(P(*(u32 *)0x80059988u))));
  menu_800242E4(((int *)P(P(*(u32 *)0x80059984u))));
  menu_800137BC((*(int *)0x800599A4u));
  piVar3 = ((u32 *)0x80092748u);
  do {
    iVar2 = 0;
    piVar1 = piVar3;
    do {
      if (*piVar1 != 0) {
        menu_800137BC(*piVar1);
      }
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 1;
    } while (iVar2 < 3);
    iVar4 = iVar4 + 1;
    piVar3 = piVar3 + 3;
  } while (iVar4 < 5);
  iVar4 = 0;
  piVar3 = ((u32 *)0x80092788u);
  do {
    if (*piVar3 != 0) {
      menu_800137BC(*piVar3);
    }
    iVar4 = iVar4 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar4 < 3);
  (*(u16 *)0x80059750u) = 0;
  return;
}

/* PS1 0x80023110 */
void menu_80023110(void)
{
  u32 *puVar1;
  short sVar2;
  *(u32 *)0x800599A4u /*=A()*/ = menu_80015BF0(((char *)0x800120F0u /* "K:\\WORK\\CDIMAGE\\DEMO\\score\\SelectStg.Arc" */));
  puVar1 = menu_80013390(0x30);
  *(u16 *)P(puVar1 + 1) = 0xfec0;
  *(u16 *)P((int)puVar1 + 6) = 0xff88;
  *(u16 *)P(puVar1 + 2) = 0x80;
  *(u16 *)P((int)puVar1 + 10) = 0xf0;
  *(u32 *)0x80059984u /*=A()*/ = puVar1;
  *(u16 *)P(puVar1 + 3) = 5;
  *(u16 *)P((int)puVar1 + 0xe) = 1;
  *(u16 *)P(puVar1 + 4) = 5;
  *(u16 *)P((int)puVar1 + 0x12) = 1;
  menu_80023ED4((int *)P(puVar1),0);
  *(u32 *)0x80059988u /*=A()*/ = menu_80013390(0x30);
  *(u16 *)P(((u32 *)P(P(*(u32 *)0x80059988u))) + 1) = 0xfed5;
  *(u16 *)P((int)((u32 *)P(P(*(u32 *)0x80059988u))) + 6) = 0x1e;
  *(u16 *)P(((u32 *)P(P(*(u32 *)0x80059988u))) + 2) = 0x10;
  *(u16 *)P((int)((u32 *)P(P(*(u32 *)0x80059988u))) + 10) = 0x44;
  *(u16 *)P(((u32 *)P(P(*(u32 *)0x80059988u))) + 3) = 0x25;
  *(u16 *)P((int)((u32 *)P(P(*(u32 *)0x80059988u))) + 0xe) = 1;
  *(u16 *)P(((u32 *)P(P(*(u32 *)0x80059988u))) + 4) = 2;
  *(u16 *)P((int)((u32 *)P(P(*(u32 *)0x80059988u))) + 0x12) = 1;
  sVar2 = 2;
  if (((*(u8 *)0x80010048u) & 4) != 0) {
    sVar2 = 1;
  }
  menu_80023ED4((int *)P((u32 *)P(P(*(u32 *)0x80059988u))),sVar2);
  menu_80023200();
  return;
}

/* PS1 0x80023200 */
void menu_80023200(void)
{
  short *psVar1;
  int iVar2;
  GsCOORDINATE2 *pGVar3;
  int iVar4;
  u32 *puVar5;
  int iVar6;
  short sVar7;
  u32 *puVar8;
  GsIMAGE aGStack_c0 [5];
  iVar2 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),3);
  menu_80015758(iVar2,aGStack_c0);
  menu_8001558C(iVar2);
  *(u32 *)0x8005996Cu /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(aGStack_c0));
  psVar1 = ((short *)P(P(*(u32 *)0x800599A4u)));
  *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x8005996Cu)))[1].coord.t + 1) = 0xff42;
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8005996Cu)))[1].coord.t + 6) = 0x41;
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x8005996Cu)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8005996Cu)))[1].coord.t[0] | 0x8000000;
  iVar2 = menu_800167AC(psVar1,0x1c);
  menu_80015758(iVar2,aGStack_c0);
  menu_8001558C(iVar2);
  *(u32 *)0x8005997Cu /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(aGStack_c0));
  psVar1 = ((short *)P(P(*(u32 *)0x800599A4u)));
  *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x8005997Cu)))[1].coord.t + 1) = 0x23;
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8005997Cu)))[1].coord.t + 6) = 0xff06;
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x8005997Cu)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x8005997Cu)))[1].coord.t[0] | 0x10000000;
  iVar2 = menu_800167AC(psVar1,0xd);
  menu_80015758(iVar2,aGStack_c0);
  menu_8001558C(iVar2);
  pGVar3 = menu_80014CFC((u32 *)P(0x0),(u16 *)P(aGStack_c0));
  *(u32 *)0x80059974u /*=A()*/ = pGVar3;
  *(u16 *)P(pGVar3[1].coord.t + 2) = 0x100;
  *(u16 *)P((int)pGVar3[1].coord.t + 10) = 0xc;
  pGVar3[1].workm.m[2][0] = 0;
  pGVar3[1].workm.m[2][1] = 0;
  *(u16 *)P(pGVar3[1].coord.t + 1) = 0xff8c;
  *(u16 *)P((int)pGVar3[1].coord.t + 6) = 0x28;
  iVar2 = 0;
  pGVar3[1].coord.t[0] = pGVar3[1].coord.t[0] | 0x8000000;
  pGVar3 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80059974u)))->flg,(u16 *)P(aGStack_c0));
  sVar7 = pGVar3[1].workm.m[0][0];
  *(u32 *)0x80059978u /*=A()*/ = pGVar3;
  *(u16 *)P(pGVar3[1].coord.t + 2) = 0x88;
  *(u16 *)P((int)pGVar3[1].coord.t + 10) = 0xc;
  pGVar3[1].workm.m[2][0] = 0;
  pGVar3[1].workm.m[2][1] = 0;
  *(u16 *)P(pGVar3[1].coord.t + 1) = 0x8c;
  *(u16 *)P((int)pGVar3[1].coord.t + 6) = 0x28;
  pGVar3[1].workm.m[0][0] = sVar7 + 1;
  puVar8 = ((u32 *)0x80092748u);
  pGVar3[1].coord.t[0] = pGVar3[1].coord.t[0] | 0x8000000;
  do {
    iVar6 = 0;
    sVar7 = -0x2a;
    iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),0x1b - iVar2);
    menu_80015758(iVar4,aGStack_c0);
    menu_8001558C(iVar4);
    puVar5 = puVar8;
    do {
      iVar6 = iVar6 + 1;
      pGVar3 = menu_80014CFC((u32 *)P(*puVar8),(u16 *)P(aGStack_c0));
      *puVar5 = pGVar3;
      *(short *)P(pGVar3[1].coord.t + 1) = sVar7;
      sVar7 = sVar7 + 0x78;
      *(u16 *)P((int)pGVar3[1].coord.t + 6) = 0x4d;
      pGVar3[1].coord.t[0] = pGVar3[1].coord.t[0] | 0x78000000;
      puVar5 = puVar5 + 1;
    } while (iVar6 < 3);
    iVar2 = iVar2 + 1;
    puVar8 = puVar8 + 3;
  } while (iVar2 < 5);
  iVar4 = 0;
  sVar7 = -0x2a;
  puVar8 = ((u32 *)0x80092788u);
  iVar2 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),0x1d);
  menu_80015758(iVar2,aGStack_c0);
  menu_8001558C(iVar2);
  do {
    iVar4 = iVar4 + 1;
    pGVar3 = menu_80014CFC(((u32 *)P(P(*(u32 *)0x80092788u))),(u16 *)P(aGStack_c0));
    *puVar8 = pGVar3;
    *(short *)P(pGVar3[1].coord.t + 1) = sVar7;
    sVar7 = sVar7 + 0x78;
    *(u16 *)P((int)pGVar3[1].coord.t + 6) = 0x4b;
    pGVar3[1].coord.t[0] = pGVar3[1].coord.t[0] | 0x78000000;
    puVar8 = puVar8 + 1;
  } while (iVar4 < 3);
  iVar2 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),(*(short *)0x800927E8u) + 0x1f);
  menu_80015758(iVar2,aGStack_c0);
  menu_8001558C(iVar2);
  *(u32 *)0x80059980u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(aGStack_c0));
  *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059980u)))[1].coord.t + 1) = 0x4e;
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059980u)))[1].coord.t + 6) = 0x49;
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059980u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059980u)))[1].coord.t[0] | 0x8000000;
  return;
}

/* PS1 0x80023528 */
void menu_80023528(void)
{
  short sVar1;
  short sVar2;
  short sVar3;
  u8 uVar4;
  u32 uVar5;
  int iVar6;
  u32 uVar7;
  short *psVar8;
  int *piVar9;
  u32 *puVar10;
  void *pvVar11;
  int iVar12;
  short sVar13;
  short sVar14;
  void *pvVar15;
  if ((*(int *)0x800596F4u) == 1) {
    (*(short *)0x8005995Cu) = 0xc5;
    (*(short *)0x8005995Eu) = 0x1e;
    (*(short *)0x80059960u) = 0x22;
    (*(short *)0x80059962u) = 3;
    (*(short *)0x80059964u) = 2;
    (*(u16 *)0x80059968u) = 1;
  }
  else if ((*(int *)0x800596F4u) < 0xf) {
    iVar12 = (int)(*(short *)0x8005995Cu);
    (*(short *)0x8005995Cu) = (*(short *)0x8005995Cu) + -0x50;
    if (iVar12 + -0x50 < -0x12a) {
      (*(short *)0x8005995Cu) = -299;
    }
    sVar2 = 3;
    if (3 < (*(short *)0x80059960u) + -5) {
      sVar2 = (*(short *)0x80059960u) + -5;
    }
    (*(short *)0x80059960u) = sVar2;
  }
  else {
    (*(u16 *)0x80059994u) = 1;
  }
  if ((*(short *)0x80059960u) < 6) {
    GsSortSprite((GsSPRITE *)P((*(int *)0x8005996Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),5);
  }
  if ((*(short *)0x80059960u) < 0x10) {
    (*(short *)0x80059964u) = 0;
  }
  else if ((*(short *)0x80059960u) < 0x14) {
    (*(short *)0x80059964u) = 1;
  }
  if ((*(short *)0x80059960u) < 0x12) {
    (*(short *)0x80059962u) = 0;
  }
  else {
    sVar2 = 1;
    if (((*(short *)0x80059960u) < 0x17) || (sVar2 = 2, (*(short *)0x80059960u) < 0x1c)) {
      (*(short *)0x80059962u) = sVar2;
    }
  }
  iVar12 = (int)(*(short *)0x80059964u);
  if (iVar12 < 2) {
    piVar9 = ((u32 *)0x80059974u) + iVar12;
    do {
      iVar6 = *piVar9;
      piVar9 = piVar9 + 1;
      iVar12 = iVar12 + 1;
      GsSortSprite((GsSPRITE *)P(iVar6 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),5);
    } while (iVar12 < 2);
  }
  if (((*(u8 *)0x80010048u) & 4) == 0) {
    if ((*(short *)0x80059962u) < 1) {
      GsSortSprite((GsSPRITE *)P((*(int *)0x80059980u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),5);
    }
  }
  else {
    iVar12 = (int)(*(short *)0x80059962u);
    if (iVar12 < 3) {
      puVar10 = ((u32 *)0x80092798u) + iVar12;
      do {
        if ((GsSPRITE *)P(*puVar10) != (GsSPRITE *)P(0x0)) {
          GsSortSprite((GsSPRITE *)P(*puVar10),((GsOT *)P(P(*(u32 *)0x80059810u))),5);
        }
        iVar12 = iVar12 + 1;
        puVar10 = puVar10 + 1;
      } while (iVar12 < 3);
    }
  }
  sVar1 = (*(short *)0x8005995Eu);
  iVar12 = 0;
  sVar2 = *(short *)P(((u32 *)P(P(*(u32 *)0x80059988u))) + 2);
  pvVar15 = (void *)P(*D_80059988);
  sVar14 = (*(short *)0x8005995Eu) + *(short *)P((int)((u32 *)P(P(*(u32 *)0x80059988u))) + 10);
  pvVar11 = pvVar15;
  sVar13 = (*(short *)0x8005995Cu);
  do {
    sVar3 = sVar13 + sVar2;
    *(short *)P((int)pvVar11 + 8) = sVar13;
    *(short *)P((int)pvVar11 + 0x18) = sVar13;
    *(short *)P((int)pvVar11 + 10) = sVar1;
    *(short *)P((int)pvVar11 + 0x10) = sVar3;
    *(short *)P((int)pvVar11 + 0x12) = sVar1;
    *(short *)P((int)pvVar11 + 0x1a) = sVar14;
    *(short *)P((int)pvVar11 + 0x20) = sVar3;
    *(short *)P((int)pvVar11 + 0x22) = sVar14;
    iVar12 = iVar12 + 1;
    GsSortPoly(pvVar11,((GsOT *)P(P(*(u32 *)0x80059810u))),8);
    pvVar11 = (void *)P((int)pvVar11 + 0x28);
    sVar13 = sVar3;
  } while (iVar12 < 3);
  iVar12 = (int)(*(short *)0x80059960u);
  if (iVar12 < 0x25) {
    pvVar11 = (void *)P(iVar12 * 0x28 + (int)pvVar15);
    do {
      iVar12 = iVar12 + 1;
      GsSortPoly(pvVar11,((GsOT *)P(P(*(u32 *)0x80059810u))),8);
      pvVar11 = (void *)P((int)pvVar11 + 0x28);
    } while (iVar12 < 0x25);
  }
  iVar12 = (*(int *)0x8005997Cu);
  uVar7 = *(u8 *)P((*(int *)0x8005997Cu) + 0x7c) + 0x10;
  uVar5 = 0x50;
  if (uVar7 < 0xd1) {
    uVar5 = uVar7;
  }
  uVar4 = (u8)uVar5;
  *(u8 *)P((*(int *)0x8005997Cu) + 0x7c) = uVar4;
  *(u8 *)P(iVar12 + 0x7e) = uVar4;
  *(u8 *)P(iVar12 + 0x7d) = uVar4;
  iVar6 = (*(short *)0x80059990u) * 4;
  psVar8 = (short *)P(((u8 *)0x80051014u) + iVar6);
  sVar2 = *psVar8;
  if ((int)*(short *)P(iVar12 + 0x6c) != (int)*psVar8) {
    if ((int)*psVar8 <= *(short *)P(iVar12 + 0x6c) + -10) {
      sVar2 = *(short *)P(iVar12 + 0x6c) + -10;
    }
    *(short *)P(iVar12 + 0x6c) = sVar2;
    sVar2 = *(short *)P(((u8 *)0x80051016u) + iVar6);
    if (*(short *)P(iVar12 + 0x6e) + 0x32 <= (int)*(short *)P(((u8 *)0x80051016u) + iVar6)) {
      sVar2 = *(short *)P(iVar12 + 0x6e) + 0x32;
    }
    *(short *)P(iVar12 + 0x6e) = sVar2;
    if (*(short *)P(iVar12 + 0x6c) == *psVar8) {
      menu_80018888(0,6);
    }
  }
  GsSortSprite((GsSPRITE *)P((*(int *)0x8005997Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),0xf);
  return;
}

/* PS1 0x80023910 */
int menu_80023910(void)
{
  u16 uVar1;
  short sVar2;
  short sVar3;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  int iVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  u32 *puVar8;
  u16 uVar9;
  short *psVar10;
  int *piVar11;
  u32 *puVar12;
  int iVar13;
  short sVar14;
  (*(u32 *)0x8005999Cu) = (*(u32 *)0x80059998u);
  uVar1 = menu_8001778C(0);
  (*(u32 *)0x80059998u) = CONCAT22(extraout_var,uVar1);
  (*(u32 *)0x8005999Cu) = ((*(u32 *)0x8005999Cu) ^ (*(u32 *)0x80059998u)) & (*(u32 *)0x80059998u);
  sVar14 = 1;
  sVar2 = 1;
  if ((*(u32 *)0x8005999Cu) != 0) {
    if ((*(short *)0x80059994u) == 0) goto LAB_80023de8;
    iVar4 = menu_80024490(uVar1,(short)(*(u32 *)0x8005999Cu));
    sVar2 = (short)iVar4;
    if (sVar2 == 0x200) {
      (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) | 8;
      if ((*(u8 *)0x80010004u) == 0) {
LAB_80023a38:
        uVar9 = 7;
      }
      else {
        uVar9 = 8;
      }
LAB_80023a40:
      menu_80018888(0,uVar9);
    }
    else if (sVar2 < 0x201) {
      if (sVar2 == 0x100) {
        (*(u8 *)0x8005998Cu) = 10;
        (((u8 *)0x80010060u))[(*(u8 *)0x80010004u)] = 10;
        if ((*(u8 *)0x80010004u) == 0) goto LAB_80023a38;
        uVar9 = 8;
        goto LAB_80023a40;
      }
    }
    else if (sVar2 == 0x400) {
      iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),1);
      menu_8001558C(iVar4);
      (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) | 4;
      if ((*(u8 *)0x80010004u) == 0) goto LAB_80023a38;
      uVar9 = 8;
      goto LAB_80023a40;
    }
    sVar2 = (*(short *)0x80059990u);
    sVar3 = (*(short *)0x80059990u) + -1;
    if ((*(u32 *)0x80059998u) == 0x1000) {
      if (sVar3 < 1) {
        (*(short *)0x80059990u) = 1;
      }
      else {
        (*(short *)0x80059990u) = sVar3;
        iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),*(short *)P(((u8 *)0x800927E6u) + sVar3 * 2) + 0x1f);
        menu_8001558C(iVar4);
        menu_80018888(0,3);
      }
      iVar4 = (int)(short)(*(u16 *)0x80059992u);
      sVar3 = *(short *)P(((u8 *)0x800927A2u) + iVar4 * 2 + (*(short *)0x80059990u) * 6);
      while (sVar3 == -2) {
        iVar4 = iVar4 + -1;
        (*(u16 *)0x80059992u) = (u16)iVar4;
        sVar3 = *(short *)P(((u8 *)0x800927A2u) + (iVar4 * 0x10000 >> 0xf) + (*(short *)0x80059990u) * 6);
      }
    }
    if ((*(u32 *)0x80059998u) == 0x4000) {
      (*(short *)0x80059990u) = (*(short *)0x80059990u) + 1;
      iVar4 = (int)(*(short *)0x80059990u);
      if (iVar4 == 0xb) {
        (*(short *)0x80059990u) = 10;
      }
      else if ((int)((*(u8 *)0x8005998Cu) + 1) < iVar4) {
        (*(short *)0x80059990u) = (*(u8 *)0x8005998Cu) + 1;
      }
      else {
        iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),*(short *)P(((u8 *)0x800927E6u) + iVar4 * 2) + 0x1f);
        menu_8001558C(iVar4);
        menu_80018888(0,3);
      }
      iVar4 = (int)(short)(*(u16 *)0x80059992u);
      sVar3 = *(short *)P(((u8 *)0x800927A2u) + iVar4 * 2 + (*(short *)0x80059990u) * 6);
      while (sVar3 == -2) {
        iVar4 = iVar4 + -1;
        (*(u16 *)0x80059992u) = (u16)iVar4;
        sVar3 = *(short *)P(((u8 *)0x800927A2u) + (iVar4 * 0x10000 >> 0xf) + (*(short *)0x80059990u) * 6);
      }
    }
    if ((*(u32 *)0x80059998u) == 0x8000) {
      (*(u16 *)0x80059992u) = (*(u16 *)0x80059992u) - 1;
      if ((int)((u32)(*(u16 *)0x80059992u) << 0x10) < 0) {
        (*(u16 *)0x80059992u) = 0;
      }
      else if (((*(u8 *)0x80010048u) & 4) != 0) {
        menu_80018888(0,5);
      }
    }
    if ((*(u32 *)0x80059998u) == 0x2000) {
      (*(u16 *)0x80059992u) = (*(u16 *)0x80059992u) + 1;
      if ((short)(*(u16 *)0x80059992u) < 3) {
        if (((*(u8 *)0x80010048u) & 4) != 0) {
          menu_80018888(0,5);
        }
      }
      else {
        (*(u16 *)0x80059992u) = 2;
      }
    }
    if (((*(u32 *)0x80059998u) == 0x40) &&
       (*(short *)P(((u8 *)0x800927A2u) + (short)(*(u16 *)0x80059992u) * 2 + (*(short *)0x80059990u) * 6) != -2)) {
      menu_80018888(0,4);
      (*(u8 *)0x80010005u) = (((u8 *)0x80050FB4u))[(*(short *)0x80059990u) * 2];
      sVar14 = 0;
      if (((*(u8 *)0x80010048u) & 4) == 0) {
        (*(u8 *)0x80010006u) = 0xff;
      }
      else {
        (*(u8 *)0x80010006u) = (u8)(*(u16 *)0x80059992u);
      }
    }
    if ((*(u32 *)0x80059998u) == 0x10) {
      menu_80018888(0,4);
      sVar14 = -1;
    }
    if ((int)sVar2 != (int)(*(short *)0x80059990u)) {
      iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),(*(short *)0x80059990u) + 2);
      menu_8001558C(iVar4);
      iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x800599A4u))),(*(short *)0x80059990u) + 0xc);
      menu_8001558C(iVar4);
      iVar4 = (*(int *)0x8005997Cu);
      iVar5 = ((*(short *)0x80059990u) + -1) * 4;
      *(u16 *)P((*(int *)0x8005997Cu) + 0x6c) = *(u16 *)P(((u8 *)0x80051040u) + iVar5);
      *(u16 *)P(iVar4 + 0x6e) = *(u16 *)P(((u8 *)0x80051042u) + iVar5);
    }
  }
  sVar2 = sVar14;
LAB_80023de8:
  iVar4 = 0;
  puVar12 = ((u32 *)0x80092798u);
  iVar5 = 0;
  piVar11 = ((u32 *)0x80092788u);
  iVar13 = (int)(short)(*(u16 *)0x80059992u);
  psVar10 = (short *)P(((u8 *)0x800927A2u) + (*(short *)0x80059990u) * 6);
  do {
    iVar7 = (int)*psVar10;
    if (iVar7 < 0) {
      puVar8 = (u32 *)P(0x0);
      if (iVar7 == -1) {
        puVar8 = (u32 *)P(*piVar11 + 0x68);
      }
    }
    else {
      puVar8 = (u32 *)P(*(int *)P((int)((u32 *)0x80092748u) + iVar5 + iVar7 * 0xc) + 0x68);
    }
    if (iVar4 == iVar13) {
      uVar6 = *puVar8 & 0xbfffffff;
    }
    else {
      uVar6 = *puVar8 | 0x40000000;
    }
    *puVar8 = uVar6;
    *puVar12 = puVar8;
    psVar10 = psVar10 + 1;
    puVar12 = puVar12 + 1;
    iVar5 = iVar5 + 4;
    iVar4 = iVar4 + 1;
    piVar11 = piVar11 + 1;
  } while (iVar4 < 3);
  return (int)sVar2;
}

/* PS1 0x80023ED4 */
void menu_80023ED4(int *param_1,short param_2)
{
  u16 uVar1;
  u16 uVar2;
  short sVar3;
  u16 uVar4;
  short sVar5;
  short *psVar6;
  u32 *puVar7;
  u32 *puVar8;
  u32 *puVar9;
  int iVar10;
  u32 uVar11;
  u32 uVar12;
  u32 uVar13;
  u32 uVar14;
  u32 uVar15;
  u32 uVar16;
  u32 *puVar17;
  u32 *puVar18;
  short sVar19;
  int iVar20;
  u32 uVar21;
  int iVar22;
  uVar1 = *(u16 *)P(param_1 + 3);
  uVar2 = *(u16 *)P((int)param_1 + 0xe);
  puVar9 = menu_80013390((u32)uVar1 * (u32)uVar2 * 0x28);
  psVar6 = ((short *)P(P(*(u32 *)0x800599A4u)));
  *param_1 = (int)puVar9;
  iVar10 = menu_800167AC(psVar6,(int)param_2);
  menu_80015758(iVar10,(GsIMAGE *)P(param_1 + 5));
  menu_8001558C(iVar10);
  iVar22 = 0;
  uVar21 = (u32)*(u16 *)P((int)param_1 + 6);
  uVar11 = *(u16 *)P(param_1 + 5) & 3;
  iVar10 = param_1[2];
  sVar3 = (short)iVar10;
  uVar4 = *(u16 *)P((int)param_1 + 10);
  if (uVar2 != 0) {
    do {
      sVar19 = (short)param_1[1];
      iVar20 = 0;
      if (uVar1 != 0) {
        sVar5 = (short)uVar21;
        do {
          (*(u8 *)P((u8 *)P((u8 *)SPAD(0x1F800000u)) + 3)) = 9;
          (*(u8 *)SPAD(0x1F800007u)) = 0x2c;
          (*(u8 *)SPAD(0x1F800004u)) = 0x80;
          (*(u8 *)SPAD(0x1F800005u)) = 0x80;
          (*(u8 *)SPAD(0x1F800006u)) = 0x80;
          (*(short *)SPAD(0x1F800010u)) = sVar19 + sVar3;
          (*(u32 *)SPAD(0x1F800020u)) = CONCAT22(sVar5 + uVar4,(*(short *)SPAD(0x1F800010u)));
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
          (*(u16 *)P((u8 *)P((u8 *)SPAD(0x1F80000Cu)) + 2)) =
               *(short *)P((int)param_1 + 0x26) << 6 | *(u16 *)P(param_1 + 9) >> 4 & 0x3f;
          uVar15 = (u32)*(u16 *)P(param_1 + 6) +
                   ((int)sVar3 * (int)(short)iVar20 >> (2 - uVar11 & 0x1f));
          (*(u8 *)P((u8 *)P((u8 *)SPAD(0x1F80000Cu)) + 0)) =
               (u8)(((int)(uVar15 * 0x10000) >> 0x10) << (2 - uVar11 & 0x1f)) &
               (char)(1 << (8 - uVar11 & 0x1f)) - 1U;
          uVar13 = (u32)*(u16 *)P((int)param_1 + 0x1a) + (u32)uVar4 * iVar22;
          (*(u16 *)P((u8 *)P((char *)SPAD(0x1F800014u)) + 2)) =
               (short)uVar11 << 7 | (short)((u16)uVar13 & 0x100) >> 4 |
               (u16)((uVar15 & 0x3ff) >> 6) | (u16)((uVar13 & 0x200) << 2);
          (*(u8 *)P((u8 *)P((char *)SPAD(0x1F800014u)) + 0)) = (u8)(*(u8 *)SPAD(0x1F80000Cu)) + (char)iVar10 + -1;
          (*(u8 *)P((u8 *)P((u8 *)SPAD(0x1F80000Cu)) + 1)) = (char)uVar13;
          (*(u8 *)P((u8 *)P((u8 *)SPAD(0x1F80001Cu)) + 1)) = (*(u8 *)P((u8 *)P((u8 *)SPAD(0x1F80000Cu)) + 1)) + (char)uVar4 + -1;
          puVar7 = (u32 *)P(((int)(short)iVar22 * (u32)uVar1 + (int)(short)iVar20) * 0x28 + *param_1);
          puVar8 = ((u8 *)SPAD(0x1F800000u));
          (*(short *)SPAD(0x1F800008u)) = sVar19;
          (*(short *)SPAD(0x1F80000Au)) = sVar5;
          (*(u16 *)SPAD(0x1F800012u)) = sVar5;
          (*(u8 *)P((u8 *)P((char *)SPAD(0x1F800014u)) + 1)) = (*(u8 *)P((u8 *)P((u8 *)SPAD(0x1F80000Cu)) + 1));
          (*(u16 *)P((u8 *)P((short *)SPAD(0x1F800018u)) + 0)) = sVar19;
          (*(u16 *)P((u8 *)P((short *)SPAD(0x1F800018u)) + 2)) = sVar5 + uVar4;
          (*(u8 *)P((u8 *)P((u8 *)SPAD(0x1F80001Cu)) + 0)) = (u8)(*(u8 *)SPAD(0x1F80000Cu));
          (*(u8 *)P((u8 *)P((char *)SPAD(0x1F800024u)) + 0)) = (char)(*(char *)SPAD(0x1F800014u));
          (*(u8 *)P((u8 *)P((char *)SPAD(0x1F800024u)) + 1)) = (*(u8 *)P((u8 *)P((u8 *)SPAD(0x1F80001Cu)) + 1));
          do {
            puVar18 = puVar8;
            puVar17 = puVar7;
            uVar12 = puVar18[1];
            uVar14 = puVar18[2];
            uVar16 = puVar18[3];
            *puVar17 = *puVar18;
            puVar17[1] = uVar12;
            puVar17[2] = uVar14;
            puVar17[3] = uVar16;
            puVar7 = puVar17 + 4;
            puVar8 = puVar18 + 4;
          } while (puVar18 + 4 != ((u32 *)SPAD(0x1F800020u)));
          uVar12 = puVar18[5];
          puVar17[4] = (*(u32 *)SPAD(0x1F800020u));
          puVar17[5] = uVar12;
          iVar20 = iVar20 + 1;
          sVar19 = sVar19 + sVar3;
        } while (iVar20 * 0x10000 >> 0x10 < (int)(u32)uVar1);
      }
      iVar22 = iVar22 + 1;
      uVar21 = uVar21 + uVar4;
    } while (iVar22 * 0x10000 >> 0x10 < (int)(u32)uVar2);
  }
  return;
}

