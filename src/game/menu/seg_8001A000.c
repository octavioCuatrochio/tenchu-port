/* MENU.EXE 0x8001A000-0x8001C000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x8001A410 */
void menu_8001A410(void)
{
  char cVar1;
  u_short uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  u32 tp;
  u8 bVar8;
  int iVar9;
  char cVar10;
  int iVar11;
  int iVar12;
  GsIMAGE local_58;
  short local_38;
  u16 local_30;
  iVar12 = 0;
  iVar3 = menu_800167AC(((short *)P(P(*(u32 *)0x80059840u))),0);
  menu_80015758(iVar3,&local_58);
  menu_8001558C(iVar3);
  tp = (u16)local_58.pmode & 3;
  local_38 = (local_58.pw >> 4) << (2 - tp & 0x1f);
  local_30 = local_58.ph >> 4;
  memset((u8 *)P((u16 *)0x80091FC0u),'\0',0x242);
  menu_8001A6DC();
  do {
    iVar3 = 0;
    iVar11 = (int)(short)iVar12;
    do {
      iVar9 = (int)(short)iVar3;
      iVar4 = iVar11 * 0x10 + iVar9;
      iVar5 = iVar4 * 0x28;
      SetPolyFT4(P((int)(((u8 *)0x8008F320u) + iVar5)));
      (((u8 *)0x8008F324u))[iVar5] = 0x80;
      (((u8 *)0x8008F325u))[iVar5] = 0x80;
      (((u8 *)0x8008F326u))[iVar5] = 0x80;
      (((u16 *)0x8008F328u))[iVar4 * 0x14] = (((u16 *)0x80091B20u))[iVar9 * 0x11 + iVar11];
      (((u16 *)0x8008F32Au))[iVar4 * 0x14] = (((u16 *)0x80091D70u))[iVar9 * 0x11 + iVar11];
      (((u16 *)0x8008F330u))[iVar4 * 0x14] = (((u16 *)0x80091B42u))[iVar9 * 0x11 + iVar11];
      (((u16 *)0x8008F332u))[iVar4 * 0x14] = (((u16 *)0x80091D92u))[iVar9 * 0x11 + iVar11];
      (((u16 *)0x8008F338u))[iVar4 * 0x14] = (((u16 *)0x80091B20u) + iVar9 * 0x11 + iVar11)[1];
      (((u16 *)0x8008F33Au))[iVar4 * 0x14] = (((u16 *)0x80091D70u) + iVar9 * 0x11 + iVar11)[1];
      (((u16 *)0x8008F340u))[iVar4 * 0x14] = (((u16 *)0x80091B42u) + iVar9 * 0x11 + iVar11)[1];
      (((u16 *)0x8008F342u))[iVar4 * 0x14] = (((u16 *)0x80091D92u) + iVar9 * 0x11 + iVar11)[1];
      iVar9 = (u32)local_58.pw * iVar9;
      if (iVar9 < 0) {
        iVar9 = iVar9 + 0xf;
      }
      iVar7 = (u32)local_58.ph * iVar11;
      uVar6 = (u32)(u16)local_58.px;
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0xf;
      }
      iVar7 = (u32)(u16)local_58.py + (iVar7 >> 4);
      uVar2 = GetClut((int)local_58.cx,(int)local_58.cy);
      iVar9 = (int)((uVar6 + (iVar9 >> 4)) * 0x10000) >> 0x10;
      (((u16 *)0x8008F32Eu))[iVar4 * 0x14] = uVar2;
      uVar2 = GetTPage(tp,0,iVar9,iVar7 * 0x10000 >> 0x10);
      bVar8 = (u8)(iVar9 << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
      iVar3 = iVar3 + 1;
      (((u16 *)0x8008F336u))[iVar4 * 0x14] = uVar2;
      (((u8 *)0x8008F32Cu))[iVar5] = bVar8;
      cVar10 = (char)iVar7;
      (((u8 *)0x8008F32Du))[iVar5] = cVar10;
      (((u8 *)0x8008F335u))[iVar5] = cVar10;
      (((u8 *)0x8008F33Cu))[iVar5] = bVar8;
      cVar1 = bVar8 + (char)local_38;
      (((u8 *)0x8008F334u))[iVar5] = cVar1;
      (((u8 *)0x8008F344u))[iVar5] = cVar1;
      cVar10 = cVar10 + (char)local_30;
      (((u8 *)0x8008F33Du))[iVar5] = cVar10;
      (((u8 *)0x8008F345u))[iVar5] = cVar10;
    } while (iVar3 * 0x10000 >> 0x10 < 0x10);
    iVar12 = iVar12 + 1;
  } while (iVar12 * 0x10000 >> 0x10 < 0x10);
  return;
}

/* PS1 0x8001A6DC */
void menu_8001A6DC(void)
{
  int iVar1;
  int iVar2;
  s32 lVar3;
  int iVar4;
  short *psVar5;
  short *psVar6;
  int iVar7;
  short *psVar8;
  int iVar9;
  iVar9 = 0;
  do {
    iVar2 = 0;
    iVar7 = (int)(short)iVar9;
    iVar1 = 0;
    do {
      iVar4 = iVar1 >> 0x10;
      psVar6 = ((u16 *)0x80091B20u) + iVar4 * 0x11 + iVar7;
      *psVar6 = (short)((u32)iVar1 >> 0x10) * 0x14 + -0xa0;
      psVar8 = ((u16 *)0x80091D70u) + iVar4 * 0x11 + iVar7;
      iVar1 = iVar7 * 0xf + -0x78;
      *psVar8 = (short)iVar1;
      if ((((iVar4 != 0) && (iVar4 != 0x10)) && (iVar7 != 0)) && (iVar7 != 0x10)) {
        iVar1 = iVar1 * 0x10000 >> 0x10;
        lVar3 = SquareRoot0((int)*psVar6 * (int)*psVar6 + iVar1 * iVar1);
        psVar5 = ((u16 *)0x80091FC0u) + iVar4 * 0x11 + iVar7;
        iVar1 = rcos((int)*psVar5);
        *psVar6 = *psVar6 + (short)((iVar1 * *psVar6) / 0x14 >> 0xc);
        iVar1 = rcos((int)*psVar5);
        *psVar8 = *psVar8 + (short)((iVar1 * *psVar8) / 0x14 >> 0xc);
        *psVar5 = (*psVar5 + 0xfa) - (short)lVar3;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar2 * 0x10000;
    } while (iVar2 * 0x10000 >> 0x10 < 0x11);
    iVar9 = iVar9 + 1;
  } while (iVar9 * 0x10000 >> 0x10 < 0x11);
  return;
}

/* PS1 0x8001A8E4 */
void menu_8001A8E4(void)
{
  GsOT *ot;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  if ((*(int *)0x800596F4u) == ((*(int *)0x800596F4u) / 5) * 5) {
    menu_8001A6DC();
  }
  iVar5 = 0;
  do {
    iVar3 = 0;
    iVar1 = (int)(short)iVar5;
    iVar4 = 0;
    do {
      iVar4 = iVar4 >> 0x10;
      iVar2 = iVar1 * 0x10 + iVar4;
      (((u16 *)0x8008F328u))[iVar2 * 0x14] = (((u16 *)0x80091B20u))[iVar4 * 0x11 + iVar1];
      (((u16 *)0x8008F32Au))[iVar2 * 0x14] = (((u16 *)0x80091D70u))[iVar4 * 0x11 + iVar1];
      (((u16 *)0x8008F330u))[iVar2 * 0x14] = (((u16 *)0x80091B42u))[iVar4 * 0x11 + iVar1];
      (((u16 *)0x8008F332u))[iVar2 * 0x14] = (((u16 *)0x80091D92u))[iVar4 * 0x11 + iVar1];
      (((u16 *)0x8008F338u))[iVar2 * 0x14] = (((u16 *)0x80091B20u) + iVar4 * 0x11 + iVar1)[1];
      (((u16 *)0x8008F33Au))[iVar2 * 0x14] = (((u16 *)0x80091D70u) + iVar4 * 0x11 + iVar1)[1];
      (((u16 *)0x8008F340u))[iVar2 * 0x14] = (((u16 *)0x80091B42u) + iVar4 * 0x11 + iVar1)[1];
      ot = ((GsOT *)P(P(*(u32 *)0x80059810u)));
      (((u16 *)0x8008F342u))[iVar2 * 0x14] = (((u16 *)0x80091D92u) + iVar4 * 0x11 + iVar1)[1];
      GsSortPoly(((u8 *)0x8008F320u) + iVar2 * 0x28,ot,0x4e1);
      iVar3 = iVar3 + 1;
      iVar4 = iVar3 * 0x10000;
    } while (iVar3 * 0x10000 >> 0x10 < 0x10);
    iVar5 = iVar5 + 1;
  } while (iVar5 * 0x10000 >> 0x10 < 0x10);
  return;
}

/* PS1 0x8001AA98 */
int menu_8001AA98(void)
{
  int bVar1;
  short sVar2;
  u16 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  u32 *puVar7;
  GsCOORDINATE2 *pGVar8;
  short *psVar9;
  u16 uVar10;
  char cVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int a;
  iVar13 = 1;
  iVar15 = 0x80;
  a = 0;
  *(u32 *)0x80059884u /*=A()*/ = menu_80015BF0(((char *)0x8001190Cu /* "K:\\WORK\\CDIMAGE\\DEMO\\player\\play_n.arc" */));
  menu_8001B128(0);
  menu_8001AF18(0);
  menu_8001F9E0(((short *)P(P(*(u32 *)0x800598A4u))),0xf04);
  iVar14 = 0;
  ((short *)P(P(*(u32 *)0x800598A4u)))[1] = 0;
  menu_8001F9E0(((short *)P(P(*(u32 *)0x800598A8u))),0x501);
  ((short *)P(P(*(u32 *)0x800598A8u)))[1] = 0;
  menu_800169F4(0xd,1);
  menu_80018DB8();
  do {
    iVar4 = menu_80016EC8();
  } while (iVar4 < 1);
  SetDispMask(1);
  (*(int *)0x800596F4u) = 0;
  iVar4 = -1;
LAB_8001ab64:
  do {
    menu_80013D5C();
    menu_8001FC5C((int)((short *)P(P(*(u32 *)0x800598A4u))),1);
    if (0 < ((short *)P(P(*(u32 *)0x800598A4u)))[2]) {
      ((short *)P(P(*(u32 *)0x800598A4u)))[2] = -1;
    }
    menu_8001FC5C((int)((short *)P(P(*(u32 *)0x800598A8u))),1);
    if (0 < ((short *)P(P(*(u32 *)0x800598A8u)))[2]) {
      ((short *)P(P(*(u32 *)0x800598A8u)))[2] = -1;
    }
    menu_80014724(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059894u))),0);
    menu_80014724(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059898u))),0);
    if (iVar13 == -2) {
      sVar2 = *(short *)P((int)(((u32 *)0x800598A4u))[iVar14] + 2);
      if ((0x17 < sVar2) || (*(short *)P((int)(((u32 *)0x800598A4u))[iVar14] + 4) < 0)) {
        if (sVar2 == 0x18) {
          menu_80018888(0,0x52);
        }
        if (iVar14 == 0) {
          pGVar8 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092250u)));
        }
        else {
          menu_80014BA8(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092254u))));
          pGVar8 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092258u)));
        }
        menu_80014BA8(pGVar8);
      }
    }
    menu_80015494(((GsBG *)P(P(*(u32 *)0x800598B4u))));
    iVar12 = (((u32 *)0x80092260u))[iVar14];
    iVar5 = rcos(a);
    iVar6 = rsin(a * 3);
    a = a + 0xf;
    cVar11 = (char)((iVar5 + iVar6) * 0x20 >> 0xc) + -0x80;
    *(char *)P(iVar12 + 0x7e) = cVar11;
    *(char *)P(iVar12 + 0x7d) = cVar11;
    *(char *)P(iVar12 + 0x7c) = cVar11;
    GsSortSprite((GsSPRITE *)P(iVar12 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),3);
    GsSortSprite((GsSPRITE *)P((*(int *)0x80092268u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),2);
    if (iVar13 == -1) {
LAB_8001ad44:
      iVar15 = iVar15 + 8;
      uVar10 = (u16)((u32)(iVar15 * 0x10000) >> 0x10);
      if ((0x7f < iVar15) && (bVar1 = iVar13 == -1, iVar13 = 0, bVar1)) {
        iVar14 = -1;
LAB_8001ad64:
        uVar10 = (u16)iVar15;
      }
LAB_8001ad68:
      menu_8001894C(uVar10);
    }
    else {
      if (iVar13 < 0) {
        if (iVar13 == -2) {
          if (*(short *)P((int)(((u32 *)0x800598A4u))[iVar14] + 4) == -1) goto LAB_8001ad44;
          goto LAB_8001ad94;
        }
      }
      else if (iVar13 == 1) {
        iVar15 = iVar15 + -8;
        uVar10 = (u16)((u32)(iVar15 * 0x10000) >> 0x10);
        if (iVar15 < 1) {
          iVar13 = 2;
          iVar15 = 0;
          goto LAB_8001ad64;
        }
        goto LAB_8001ad68;
      }
      if (4999 < (*(int *)0x800596F4u)) {
        iVar13 = -1;
      }
    }
LAB_8001ad94:
    (*(u16 *)0x800596F8u) = 2;
    menu_80013DD8(0);
    uVar3 = menu_8001778C(0);
    iVar5 = CONCAT22(extraout_var,uVar3);
    if ((iVar4 == 0) && (iVar5 != 0)) {
      iVar4 = iVar5;
      if (iVar13 < 0) goto LAB_8001ab64;
      (*(int *)0x800596F4u) = 0;
      if (iVar5 == 0x10) {
        iVar13 = -1;
      }
      else {
        if (iVar5 == 0x40) {
          uVar10 = 7;
          if (iVar14 != 0) {
            uVar10 = 8;
          }
          menu_80018888(0,uVar10);
          iVar15 = 0;
          iVar13 = -2;
          menu_8001F9E0((((u32 *)0x800598A4u))[iVar14],0x80e);
          psVar9 = (((u32 *)0x800598A4u))[1 - iVar14];
        }
        else if ((iVar5 == 0x8000) && (iVar14 != 0)) {
          menu_80018888(0,6);
          puVar7 = ((u32 *)0x800598A4u) + iVar14;
          iVar14 = 0;
          menu_8001F9E0((short *)P(*puVar7),0x501);
          psVar9 = ((short *)P(P(*(u32 *)0x800598A4u)));
        }
        else {
          if ((iVar5 != 0x2000) || (iVar14 != 0)) goto LAB_8001aea4;
          menu_80018888(0,6);
          iVar14 = 1;
          menu_8001F9E0(((short *)P(P(*(u32 *)0x800598A4u))),0x501);
          psVar9 = ((short *)P(P(*(u32 *)0x800598A8u)));
        }
        menu_8001F9E0(psVar9,0xf04);
      }
    }
LAB_8001aea4:
    iVar4 = iVar5;
    if (iVar13 == 0) {
      menu_80017294();
      menu_80018DB8();
      SetDispMask(0);
      menu_8001B128(1);
      menu_8001AF18(1);
      menu_800137BC((int)((u32 *)P(P(*(u32 *)0x80059884u))));
      return iVar14;
    }
  } while( true );
}

/* PS1 0x8001AF18 */
void menu_8001AF18(short param_1)
{
  short *psVar1;
  GsCOORDINATE2 *pGVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  GsIMAGE GStack_30;
  if (param_1 == 0) {
    iVar5 = menu_800167AC(((short *)P(P(*(u32 *)0x80059884u))),0);
    menu_80015758(iVar5,&GStack_30);
    menu_8001558C(iVar5);
    iVar4 = menu_80015060((u16 *)P(&GStack_30),0x140,0xf0);
    iVar5 = (u32)*(u16 *)P(iVar4 + 0x26) * (u32)*(u16 *)P(iVar4 + 0x28);
    (*(int *)0x800598B4u) = iVar4;
    psVar1 = ((short *)P(P(*(u32 *)0x80059884u)));
    while (iVar5 = iVar5 + -1, *(u32 *)0x80059884u /*=A()*/ = psVar1, -1 < iVar5) {
      *(short *)P(iVar5 * 2 + *(int *)P(iVar4 + 0x3c)) = (short)iVar5;
      psVar1 = ((short *)P(P(*(u32 *)0x80059884u)));
    }
    *(u16 *)P((*(int *)0x800598B4u) + 0x40) = 0x4e1;
    iVar5 = menu_800167AC(psVar1,2);
    menu_80015758(iVar5,&GStack_30);
    menu_8001558C(iVar5);
    *(u32 *)0x80092260u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_30));
    *(u32 *)0x80092264u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_30));
    *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092260u)))[1].coord.t + 1) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092260u)))[1].coord.t[2] >> 1) - 0xa0;
    *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092264u)))[1].coord.t + 1) = 0xa0 - ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092264u)))[1].coord.t[2] >> 1);
    pGVar2 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092260u)));
    sVar3 = (*(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092260u)))[1].coord.t + 10) >> 1) - 0x78;
    *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092264u)))[1].coord.t + 6) = sVar3;
    *(short *)P((int)pGVar2[1].coord.t + 6) = sVar3;
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092260u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092260u)))[1].coord.t[0] | 0x50000000;
    psVar1 = ((short *)P(P(*(u32 *)0x80059884u)));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092264u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092264u)))[1].coord.t[0] | 0x50800000;
    iVar5 = menu_800167AC(psVar1,1);
    menu_80015758(iVar5,&GStack_30);
    menu_8001558C(iVar5);
    *(u32 *)0x80092268u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_30));
    *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092268u)))[1].coord.t + 6) = 0xffa0;
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092268u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092268u)))[1].coord.t[0] | 0x50000000;
  }
  else {
    iVar5 = 0;
    menu_800154D8((*(int *)0x800598B4u));
    piVar6 = (int *)P((u32 *)0x80092260u);
    do {
      iVar5 = iVar5 + 1;
      menu_800137BC(*piVar6);
      piVar6 = piVar6 + 1;
    } while (iVar5 < 3);
  }
  return;
}

/* PS1 0x8001B128 */
void menu_8001B128(short param_1)
{
  u32 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  if (param_1 == 0) {
    puVar1 = menu_80015BF0(((char *)0x80011934u /* "K:\\WORK\\CDIMAGE\\HUMAN\\rikimaru.tpd" */));
    menu_8001555C((int)puVar1);
    *(u32 *)0x8005988Cu /*=A()*/ = menu_80015BF0(((char *)0x80011958u /* "K:\\WORK\\CDIMAGE\\HUMAN\\rikimaru.mad" */));
    (*(u32 *)0x80059894u) = menu_80014428((int)((u32 *)P(P(*(u32 *)0x8005988Cu))),(GsCOORDINATE2 *)P((u8 *)0x800599C0u));
    *(u32 *)P((*(u32 *)0x80059894u) + 0x18) = 0xfffffbb4;
    *(u32 *)P((*(u32 *)0x80059894u) + 0x1c) = 800;
    puVar1 = menu_80015BF0(((char *)0x8001197Cu /* "K:\\WORK\\CDIMAGE\\HUMAN\\ayame.tpd" */));
    menu_8001555C((int)puVar1);
    *(u32 *)0x80059890u /*=A()*/ = menu_80015BF0(((char *)0x8001199Cu /* "K:\\WORK\\CDIMAGE\\HUMAN\\ayame.mad" */));
    (*(u32 *)0x80059898u) = menu_80014428((int)((u32 *)P(P(*(u32 *)0x80059890u))),(GsCOORDINATE2 *)P((u8 *)0x800599C0u));
    *(u32 *)P((*(u32 *)0x80059898u) + 0x18) = 0x44c;
    *(u32 *)P((*(u32 *)0x80059898u) + 0x1c) = 800;
    *(u32 *)0x800598ACu /*=A()*/ = menu_80015BF0(((char *)0x800119BCu /* "K:\\WORK\\CDIMAGE\\HUMAN\\WEAPON\\ninja.tmd" */));
    *(u32 *)0x80092250u /*=A()*/ = (GsCOORDINATE2 *)P(menu_80014B14((int)((u32 *)P(P(*(u32 *)0x800598ACu)))));
    *(u32 *)0x800598B0u /*=A()*/ = menu_80015BF0(((char *)0x800119E4u /* "K:\\WORK\\CDIMAGE\\HUMAN\\WEAPON\\kodati.tmd" */));
    *(u32 *)0x80092254u /*=A()*/ = (GsCOORDINATE2 *)P(menu_80014B14((int)((u32 *)P(P(*(u32 *)0x800598B0u)))));
    *(u32 *)0x80092258u /*=A()*/ = (GsCOORDINATE2 *)P(menu_80014B14((int)((u32 *)P(P(*(u32 *)0x800598B0u)))));
    GsInitCoordinate2(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P((*(u32 *)0x80059894u) + 0x68) + 0x34))),((GsCOORDINATE2 *)P(P(*(u32 *)0x80092250u))));
    GsInitCoordinate2(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P((*(u32 *)0x80059898u) + 0x68) + 0x34))),((GsCOORDINATE2 *)P(P(*(u32 *)0x80092254u))));
    GsInitCoordinate2(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P((*(u32 *)0x80059898u) + 0x68) + 0x38))),((GsCOORDINATE2 *)P(P(*(u32 *)0x80092258u))));
    (*(u32 *)0x80079AB4u) = 0;
    (*(u32 *)0x80079AB0u) = 0;
    (*(u32 *)0x80079AACu) = 0;
    (*(u32 *)0x80079AA4u) = 0;
    (*(u32 *)0x80079AA0u) = 0;
    (*(u32 *)0x80079AA8u) = 0xfffff060;
    GsSetRefView2((GsRVIEW2 *)P((u32 *)0x80079AA0u));
    *(u32 *)0x8005989Cu /*=A()*/ = menu_80015BF0(((char *)0x80011A0Cu /* "K:\\WORK\\CDIMAGE\\HUMAN\\stage9.amd" */));
    *(u32 *)0x8005976Cu /*=A()*/ = menu_8001F5A0((int *)P((u32 *)P(P(*(u32 *)0x8005989Cu))));
    menu_8001F800((short *)P((u8 *)0x8004F46Cu));
    menu_8001F800((short *)P((u8 *)0x8004F4B4u));
    *(u32 *)0x800598A4u /*=A()*/ = menu_8001F890((*(u32 *)0x80059894u),0x8004f46c);
    *(u32 *)0x800598A8u /*=A()*/ = menu_8001F890((*(u32 *)0x80059898u),0x8004f4b4);
  }
  else {
    piVar6 = (int *)P((u32 *)0x80092250u);
    piVar5 = (int *)P((u32 *)0x80059894u);
    piVar4 = (int *)P((u32 *)0x8005988Cu);
    iVar3 = 0;
    do {
      iVar2 = *piVar4;
      piVar4 = piVar4 + 1;
      menu_800137BC(iVar2);
      menu_800148E0(*piVar5);
      iVar2 = iVar3 + 1;
      menu_800137BC((int)(((u32 *)0x800598ACu))[iVar3]);
      piVar5 = piVar5 + 1;
      menu_8001F930((int)(((u32 *)0x800598A4u))[iVar3]);
      iVar3 = *piVar6;
      piVar6 = piVar6 + 1;
      menu_80014BF4(iVar3);
      iVar3 = iVar2;
    } while (iVar2 < 2);
    menu_80014BF4((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092258u))));
    menu_800137BC((int)((u32 *)P(P(*(u32 *)0x8005989Cu))));
  }
  return;
}

/* PS1 0x8001B3B8 */
void menu_8001B3B8(void)
{
  u32 *puVar1;
  u16 uVar2;
  u16 uVar3;
  short sVar4;
  int iVar5;
  GsBG *pGVar6;
  int iVar7;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  short sVar8;
  u32 uVar9;
  GsIMAGE GStack_40;
  *(u32 *)0x80059928u /*=A()*/ = menu_80015BF0(((char *)0x80011A30u /* "K:\\WORK\\CDIMAGE\\DEMO\\menu\\menu_n.arc" */));
  iVar5 = menu_800167AC((short *)P((u32 *)P(P(*(u32 *)0x80059928u))),0);
  menu_80015758(iVar5,&GStack_40);
  menu_8001558C(iVar5);
  pGVar6 = (GsBG *)P(menu_80015060((u16 *)P(&GStack_40),0x140,0xf0));
  uVar2 = *(short *)P((int)&pGVar6[1].attribute + 2) * pGVar6[1].x;
  iVar5 = 0x80;
  *(u32 *)0x8005992Cu /*=A()*/ = pGVar6;
  pGVar6[1].scalex = 10;
  while( true ) {
    uVar2 = uVar2 - 1;
    if ((int)((u32)uVar2 << 0x10) < 0) break;
    *(u16 *)P(((int)((u32)uVar2 << 0x10) >> 0xf) + *(int *)P(&pGVar6[1].mx)) = uVar2;
  }
  iVar7 = menu_800167AC((short *)P((u32 *)P(P(*(u32 *)0x80059928u))),1);
  menu_80015758(iVar7,&GStack_40);
  menu_8001558C(iVar7);
  *(u32 *)0x80059930u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059930u)))[1].coord.t + 10) =
       *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059930u)))[1].coord.t + 10) / 6;
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059930u)))[1].workm.m[2][1] = GStack_40.ph / 0xc;
  puVar1 = ((u32 *)P(P(*(u32 *)0x80059928u)));
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059930u)))[1].coord.m[0][2] = (u16)*(u8 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059930u)))[1].workm.m[0] + 3);
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059930u)))[1].coord.t + 6) = 0xffa0;
  iVar7 = menu_800167AC((short *)P(puVar1),2);
  menu_80015758(iVar7,&GStack_40);
  menu_8001558C(iVar7);
  *(u32 *)0x80059934u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059934u)))[1].coord.t + 10) =
       *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059934u)))[1].coord.t + 10) / 5;
  sVar8 = 0;
  uVar9 = 0;
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059934u)))[1].workm.m[2][1] = GStack_40.ph / 10;
  puVar1 = ((u32 *)P(P(*(u32 *)0x80059928u)));
  ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059934u)))[1].coord.m[0][2] = (u16)*(u8 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059934u)))[1].workm.m[0] + 3);
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059934u)))[1].coord.t + 6) = 0xffa0;
  iVar7 = menu_800167AC((short *)P(puVar1),3);
  menu_80015758(iVar7,&GStack_40);
  menu_8001558C(iVar7);
  *(u32 *)0x80059938u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
  puVar1 = ((u32 *)P(P(*(u32 *)0x80059928u)));
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059938u)))[1].coord.t + 6) = 0x60;
  iVar7 = menu_800167AC((short *)P(puVar1),4);
  menu_80015758(iVar7,&GStack_40);
  menu_8001558C(iVar7);
  *(u32 *)0x8005993Cu /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
  puVar1 = ((u32 *)P(P(*(u32 *)0x80059928u)));
  *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8005993Cu)))[1].coord.t + 6) = 0x60;
  iVar7 = menu_800167AC((short *)P(puVar1),5);
  menu_80015758(iVar7,&GStack_40);
  menu_8001558C(iVar7);
  *(u32 *)0x80059940u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
  iVar7 = menu_800167AC((short *)P((u32 *)P(P(*(u32 *)0x80059928u))),6);
  menu_80015758(iVar7,&GStack_40);
  menu_8001558C(iVar7);
  *(u32 *)0x80059944u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
  *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059944u)))[1].coord.t + 1) = 0xffda;
  menu_80018DB8();
  SetDispMask(1);
  (*(u16 *)0x80059950u) = 0;
  (*(u16 *)0x80059952u) = 0;
  PSX_CALL(int, (), (((u8 *)P(P(*(u32 *)0x80050D64u)))))(0xffffffff);
  do {
    menu_80013D5C();
    menu_80015494(((GsBG *)P(P(*(u32 *)0x8005992Cu))));
    if (sVar8 == 1) {
      (*(u32 *)0x8005994Cu) = (*(u32 *)0x80059948u);
      uVar3 = menu_8001778C(0);
      (*(u32 *)0x80059948u) = CONCAT22(extraout_var,uVar3);
    }
    else {
      (*(u32 *)0x80059948u) = 0xffffffff;
      (*(u32 *)0x8005994Cu) = 0xffffffff;
    }
    sVar4 = PSX_CALL(int, (), *(u32 *)P(((int)((u32 *)0x80050D64u) + ((int)(uVar9 << 0x10) >> 0xe))))(0);
    if (sVar4 != 0) {
      sVar8 = 4;
      if (sVar4 < 0) {
        sVar8 = 2;
      }
    }
    if (sVar8 == 0) {
      iVar5 = iVar5 + -8;
      if (iVar5 * 0x10000 < 1) {
        sVar8 = 1;
        iVar5 = 0;
      }
LAB_8001b770:
      menu_8001894C((u16)iVar5);
    }
    else if (sVar8 == 2) {
      iVar5 = iVar5 + 8;
      if (0x7f < iVar5 * 0x10000 >> 0x10) {
        sVar8 = 3;
        iVar5 = 0x80;
      }
      goto LAB_8001b770;
    }
    (*(u16 *)0x800596F8u) = 2;
    menu_80013DD8(0);
    iVar7 = uVar9 << 0x10;
    if (2 < sVar8) {
      PSX_CALL(int, (), *(u32 *)P(((int)((u32 *)0x80050D64u) + (iVar7 >> 0xe))))(1);
      uVar9 = (u32)(*(u16 *)0x80059950u);
      if (-1 < (short)(*(u16 *)0x80059950u)) {
        PSX_CALL(int, (), ((((u32 *)0x80050D64u))[(short)(*(u16 *)0x80059950u)]))(0xffffffff);
      }
      sVar8 = sVar8 + -3;
      iVar7 = uVar9 << 0x10;
    }
    if (iVar7 < 0) {
      menu_80018DB8();
      SetDispMask(0);
      menu_800154D8((int)((GsBG *)P(P(*(u32 *)0x8005992Cu))));
      menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059930u))));
      menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059934u))));
      menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059938u))));
      menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8005993Cu))));
      menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059940u))));
      menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059944u))));
      menu_800137BC((int)((u32 *)P(P(*(u32 *)0x80059928u))));
      return;
    }
  } while( true );
}

/* PS1 0x8001B88C */
u32 menu_8001B88C(short param_1)
{
  short *psVar1;
  u8 uVar2;
  short sVar3;
  u16 uVar4;
  GsCOORDINATE2 *pGVar5;
  u16 uVar6;
  int *piVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  GsIMAGE GStack_40;
  if (param_1 == -1) {
    iVar11 = 0;
    *(u8 *)P((*(int *)0x80059930u) + 0x77) = *(u8 *)P((*(int *)0x80059930u) + 0x58);
    iVar10 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),7);
    menu_80015758(iVar10,&GStack_40);
    menu_8001558C(iVar10);
    do {
      iVar10 = (int)(short)iVar11;
      if (iVar10 == 0) {
        *(u32 *)0x80092390u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
      }
      else {
        pGVar5 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092390u)))->flg,(u16 *)P(0x0));
        (((u32 *)0x80092390u))[iVar10] = pGVar5;
        if (4 < iVar10) {
          pGVar5[1].coord.t[0] = pGVar5[1].coord.t[0] | 0xc00000;
        }
      }
      iVar10 = (int)(short)iVar11;
      iVar9 = (int)(((u32 *)0x80092390u))[iVar10];
      sVar3 = *(short *)P(iVar9 + 0x80) + -0xa4;
      if (4 < iVar10) {
        sVar3 = -sVar3;
      }
      iVar11 = iVar11 + 1;
      *(short *)P(iVar9 + 0x5c) = sVar3;
      *(short *)P((int)(((u32 *)0x80092390u))[iVar10] + 0x6e) =
           (short)((u32)((iVar10 % 5) * 0x10000) >> 0x10) * 0x22 + -0x44;
    } while (iVar11 * 0x10000 >> 0x10 < 10);
    iVar11 = 0;
    iVar10 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),8);
    menu_80015758(iVar10,&GStack_40);
    menu_8001558C(iVar10);
    *(u32 *)0x800598B8u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
    psVar1 = ((short *)P(P(*(u32 *)0x80059928u)));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x800598B8u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800598B8u)))[1].coord.t[0] | 0x50000000;
    iVar10 = menu_800167AC(psVar1,9);
    menu_80015758(iVar10,&GStack_40);
    menu_8001558C(iVar10);
    do {
      sVar3 = (short)iVar11;
      if (sVar3 == 0) {
        *(u32 *)0x800923C0u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_40));
        *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800923C0u)))[1].coord.t + 10) =
             *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800923C0u)))[1].coord.t + 10) / 10;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x800923C0u)))[1].workm.m[2][1] = GStack_40.ph / 0x14;
      }
      else {
        pGVar5 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800923C0u)))->flg,(u16 *)P(0x0));
        (((u32 *)0x800923C0u))[sVar3] = pGVar5;
      }
      iVar10 = (int)(((u32 *)0x800923C0u))[sVar3];
      *(char *)P(iVar10 + 0x77) = *(char *)P(iVar10 + 0x77) + (char)(GStack_40.ph / 10) * (char)iVar11
      ;
      iVar11 = iVar11 + 1;
      *(u16 *)P((int)(((u32 *)0x800923C0u))[sVar3] + 0x6e) =
           *(u16 *)P((int)(((u32 *)0x80092390u))[sVar3] + 0x6e);
    } while (iVar11 * 0x10000 >> 0x10 < 10);
    (*(u16 *)0x800598BCu) = 0xfa;
    return 0;
  }
  iVar10 = 0;
  if (param_1 == 1) {
    iVar11 = 0;
    do {
      menu_800137BC(*(int *)P((int)((u32 *)0x80092390u) + (iVar11 >> 0xe)));
      menu_800137BC(*(int *)P((int)((u32 *)0x800923C0u) + (iVar11 >> 0xe)));
      iVar10 = iVar10 + 1;
      iVar11 = iVar10 * 0x10000;
    } while (iVar10 * 0x10000 >> 0x10 < 10);
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598B8u))));
    return 0;
  }
  if ((*(u16 *)0x800598BCu) == 0) {
LAB_8001bd78:
    GsSortSprite((GsSPRITE *)P((*(int *)0x80059930u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
    GsSortSprite((GsSPRITE *)P((*(int *)0x80059938u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
  }
  else {
    iVar10 = (*(u16 *)0x800598BCu) + 0x14;
    if ((short)(*(u16 *)0x800598BCu) < 1) {
      uVar6 = (u16)iVar10;
      if (-1 < iVar10 * 0x10000) {
        if ((*(short *)0x80059950u) == 1) {
          (*(u16 *)0x800598BCu) = 0;
          return 0;
        }
        (*(u16 *)0x800598BCu) = uVar6;
        return 1;
      }
      iVar10 = 0;
      (*(u16 *)0x800598BCu) = uVar6;
      do {
        iVar11 = (int)(short)iVar10;
        if (iVar11 < 5) {
          iVar11 = (int)(((u32 *)0x80092390u))[iVar11];
          sVar3 = (*(short *)P(iVar11 + 0x5c) + -0xfa) - uVar6;
        }
        else {
          iVar11 = (int)(((u32 *)0x80092390u))[iVar11];
          sVar3 = uVar6 + *(short *)P(iVar11 + 0x5c) + 0xfa;
        }
        *(short *)P(iVar11 + 0x6c) = sVar3;
        iVar11 = (iVar10 << 0x10) >> 0xe;
        iVar10 = iVar10 + 1;
        *(u16 *)P(*(int *)P((int)((u32 *)0x800923C0u) + iVar11) + 0x6c) =
             *(u16 *)P(*(int *)P((int)((u32 *)0x80092390u) + iVar11) + 0x6c);
      } while (iVar10 * 0x10000 >> 0x10 < 10);
    }
    else {
      iVar10 = (*(u16 *)0x800598BCu) - 0x14;
      (*(u16 *)0x800598BCu) = (u16)iVar10;
      iVar11 = 0;
      uVar6 = (*(u16 *)0x800598BCu);
      if (iVar10 * 0x10000 < 1) {
        (*(u16 *)0x800598BCu) = 0;
        uVar6 = (*(u16 *)0x800598BCu);
      }
      do {
        iVar10 = (int)(short)iVar11;
        if (iVar10 < 5) {
          iVar10 = (int)(((u32 *)0x80092390u))[iVar10];
          sVar3 = *(short *)P(iVar10 + 0x5c) - uVar6;
        }
        else {
          iVar10 = (int)(((u32 *)0x80092390u))[iVar10];
          sVar3 = *(short *)P(iVar10 + 0x5c) + uVar6;
        }
        *(short *)P(iVar10 + 0x6c) = sVar3;
        iVar10 = (iVar11 << 0x10) >> 0xe;
        iVar11 = iVar11 + 1;
        *(u16 *)P(*(int *)P((int)((u32 *)0x800923C0u) + iVar10) + 0x6c) =
             *(u16 *)P(*(int *)P((int)((u32 *)0x80092390u) + iVar10) + 0x6c);
      } while (iVar11 * 0x10000 >> 0x10 < 10);
    }
    if ((*(u16 *)0x800598BCu) == 0) goto LAB_8001bd78;
  }
  iVar10 = 0;
  do {
    iVar9 = (int)(short)iVar10;
    piVar8 = (int *)P(((u32 *)0x800923C0u) + iVar9);
    iVar11 = *piVar8;
    *(u8 *)P(iVar11 + 0x7e) = 0x80;
    *(u8 *)P(iVar11 + 0x7d) = 0x80;
    *(u8 *)P(iVar11 + 0x7c) = 0x80;
    *(u32 *)P(*piVar8 + 0x68) = *(u32 *)P(*piVar8 + 0x68) & 0x8fffffff | 0x60000000;
    GsSortSprite((GsSPRITE *)P(*piVar8 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),7);
    if (iVar9 == (short)(*(u16 *)0x80059952u)) {
      piVar7 = (int *)P(((u32 *)0x80092390u) + iVar9);
      *(u32 *)P(*piVar7 + 0x68) = *(u32 *)P(*piVar7 + 0x68) & 0xbfffffff;
      iVar11 = (int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598B8u)));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598B8u))) + 0x6c) = *(u16 *)P(*piVar7 + 0x6c);
      *(u16 *)P(iVar11 + 0x6e) = *(u16 *)P(*piVar7 + 0x6e);
      *(u8 *)P(*piVar8 + 0x7c) = 0xe3;
      *(u8 *)P(*piVar8 + 0x7d) = 0;
      iVar11 = *piVar8;
      uVar2 = 0x10;
    }
    else {
      *(u32 *)P((int)(((u32 *)0x80092390u))[iVar9] + 0x68) =
           *(u32 *)P((int)(((u32 *)0x80092390u))[iVar9] + 0x68) | 0x40000000;
      *(u8 *)P(*piVar8 + 0x7c) = 0x22;
      *(u8 *)P(*piVar8 + 0x7d) = 0;
      iVar11 = *piVar8;
      uVar2 = 0x57;
    }
    *(u8 *)P(iVar11 + 0x7e) = uVar2;
    iVar9 = (iVar10 << 0x10) >> 0xe;
    piVar8 = (int *)P((int)((u32 *)0x800923C0u) + iVar9);
    iVar11 = *piVar8;
    *(u32 *)P(iVar11 + 0x68) = *(u32 *)P(iVar11 + 0x68) & 0x8fffffff | 0x50000000;
    GsSortSprite((GsSPRITE *)P(*piVar8 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),6);
    GsSortSprite((GsSPRITE *)P(*(int *)P((int)((u32 *)0x80092390u) + iVar9) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
    iVar10 = iVar10 + 1;
  } while (iVar10 * 0x10000 >> 0x10 < 9);
  GsSortSprite((GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598B8u))) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),8);
  uVar6 = (*(u16 *)0x80059952u);
  if ((*(int *)0x8005994Cu) != 0) {
    return 0;
  }
  if ((*(u16 *)0x800598BCu) != 0) {
    return 0;
  }
  if (((*(u32 *)0x80059948u) & 0xf000) == 0) {
    if (((*(u32 *)0x80059948u) & 0x850) == 0) {
      return 0;
    }
    menu_80018888(0,4);
    if ((*(u32 *)0x80059948u) == 0x40) {
      (*(short *)0x80059950u) = (*(u16 *)0x80059952u) + 1;
      if ((*(short *)0x80059950u) == 1) {
        (*(u16 *)0x800598BCu) = 0xff06;
        return 0xffffffff;
      }
      (*(u16 *)0x800598BCu) = 0xff06;
      return 0;
    }
    if (((*(u32 *)0x80059948u) == 0x10) || ((*(u32 *)0x80059948u) == 0x800)) {
      (*(u16 *)0x800598BCu) = 0xff06;
      (*(short *)0x80059950u) = 0xffff;
      return 0xffffffff;
    }
    (*(u16 *)0x800598BCu) = 0xff06;
    return 0;
  }
  if ((((*(u32 *)0x80059948u) != 0x1000) ||
      (uVar4 = (*(u16 *)0x80059952u) - 1, ((int)(short)(*(u16 *)0x80059952u) % 5) * 0x10000 < 1)) &&
     (((*(u32 *)0x80059948u) != 0x4000 ||
      (uVar4 = (*(u16 *)0x80059952u) + 1, 3 < ((int)(short)(*(u16 *)0x80059952u) % 5) * 0x10000 >> 0x10)))) {
    if (((*(u32 *)0x80059948u) == 0x8000) && (4 < (short)(*(u16 *)0x80059952u))) {
      uVar4 = (*(u16 *)0x80059952u) - 5;
    }
    else if (((*(u32 *)0x80059948u) != 0x2000) || (uVar4 = (*(u16 *)0x80059952u) + 5, 4 < (short)(*(u16 *)0x80059952u)))
    goto LAB_8001c084;
  }
  (*(u16 *)0x80059952u) = uVar4;
LAB_8001c084:
  iVar11 = (int)(short)(*(u16 *)0x80059952u);
  iVar10 = (u32)uVar6 << 0x10;
  if (iVar11 == 9) {
    (*(u16 *)0x80059952u) = 8;
    iVar10 = (u32)uVar6 << 0x10;
    if ((*(u32 *)0x80059948u) == 0x4000) {
      iVar10 = 0x80000;
    }
    iVar11 = 8;
  }
  if (iVar10 >> 0x10 == iVar11) {
    return 0;
  }
  menu_80018888(0,3);
  return 0;
}

