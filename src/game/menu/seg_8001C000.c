/* MENU.EXE 0x8001C000-0x8001E000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x8001C174 */
u32 menu_8001C174(short param_1)
{
  char cVar1;
  GsOT *pGVar2;
  short *psVar3;
  short sVar4;
  GsCOORDINATE2 *pGVar5;
  int iVar6;
  int iVar7;
  u16 uVar8;
  u32 uVar9;
  int iVar10;
  GsIMAGE GStack_38;
  uVar9 = (u32)(*(u8 *)0x8001005Eu);
  if (param_1 == -1) {
    iVar10 = 0;
    iVar6 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),10);
    menu_80015758(iVar6,&GStack_38);
    menu_8001558C(iVar6);
    GStack_38.pw = GStack_38.pw >> 1;
    *(u32 *)0x800598C0u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    *(short *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C0u)))[1].coord.t + 1) = -((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C0u)))[1].workm.m[2][0];
    GStack_38.px = GStack_38.px + GStack_38.pw;
    *(u32 *)0x800598C4u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    psVar3 = ((short *)P(P(*(u32 *)0x80059928u)));
    *(short *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C4u)))[1].coord.t + 1) = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C4u)))[1].workm.m[2][0];
    iVar6 = menu_800167AC(psVar3,0xc);
    menu_80015758(iVar6,&GStack_38);
    menu_8001558C(iVar6);
    do {
      sVar4 = (short)iVar10;
      if (sVar4 == 0) {
        *(u32 *)0x800923F0u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
        *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800923F0u)))[1].coord.t + 10) =
             *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800923F0u)))[1].coord.t + 10) >> 2;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x800923F0u)))[1].workm.m[2][1] = GStack_38.ph >> 3;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x800923F0u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800923F0u)))[1].coord.t[0] | 0x60000000;
      }
      else {
        pGVar5 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800923F0u)))->flg,(u16 *)P(0x0));
        (((u32 *)0x800923F0u))[sVar4] = pGVar5;
      }
      cVar1 = (char)iVar10;
      iVar10 = iVar10 + 1;
      iVar6 = (int)(((u32 *)0x800923F0u))[sVar4];
      *(char *)P(iVar6 + 0x77) = *(char *)P(iVar6 + 0x77) + (char)(GStack_38.ph >> 2) * cVar1;
      iVar6 = (int)(((u32 *)0x800923F0u))[sVar4];
      *(u16 *)P(iVar6 + 0x5e) = 0xffc2;
      *(u16 *)P(iVar6 + 0x6e) = 0xffc2;
    } while (iVar10 * 0x10000 >> 0x10 < 4);
    iVar10 = 0;
    iVar6 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0xb);
    menu_80015758(iVar6,&GStack_38);
    menu_8001558C(iVar6);
    do {
      sVar4 = (short)iVar10;
      if (sVar4 == 0) {
        *(u32 *)0x80092400u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
        *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092400u)))[1].coord.t + 10) =
             *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092400u)))[1].coord.t + 10) / 6;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092400u)))[1].workm.m[2][1] = GStack_38.ph / 0xc;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092400u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092400u)))[1].coord.t[0] | 0x60000000;
      }
      else {
        pGVar5 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092400u)))->flg,(u16 *)P(0x0));
        (((u32 *)0x80092400u))[sVar4] = pGVar5;
      }
      cVar1 = (char)iVar10;
      iVar10 = iVar10 + 1;
      *(char *)P((int)(((u32 *)0x80092400u))[sVar4] + 0x77) =
           *(char *)P((int)(((u32 *)0x80092400u))[sVar4] + 0x77) + (char)(GStack_38.ph / 6) * cVar1;
    } while (iVar10 * 0x10000 >> 0x10 < 6);
    (*(u16 *)0x800598C8u) = 0xfa;
    (*(u16 *)0x800598CAu) = (u16)(*(u8 *)0x8001005Fu);
  }
  else if (param_1 == 1) {
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C0u))));
    iVar6 = 0;
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C4u))));
    do {
      iVar10 = iVar6 << 0x10;
      iVar6 = iVar6 + 1;
      menu_800137BC(*(int *)P((int)((u32 *)0x800923F0u) + (iVar10 >> 0xe)));
    } while (iVar6 * 0x10000 >> 0x10 < 4);
    iVar6 = 0;
    do {
      iVar10 = iVar6 << 0x10;
      iVar6 = iVar6 + 1;
      menu_800137BC(*(int *)P((int)((u32 *)0x80092400u) + (iVar10 >> 0xe)));
    } while (iVar6 * 0x10000 >> 0x10 < 6);
  }
  else {
    if ((*(u16 *)0x800598C8u) != 0) {
      iVar6 = (*(u16 *)0x800598C8u) - 0x14;
      if ((short)(*(u16 *)0x800598C8u) < 1) {
        iVar6 = (*(u16 *)0x800598C8u) + 0x14;
        uVar8 = (u16)iVar6;
        if (-1 < iVar6 * 0x10000) {
          (*(u16 *)0x800598C8u) = uVar8;
          return 1;
        }
        iVar6 = 0;
        sVar4 = (*(u16 *)0x800598C8u) + 0x10e;
        (*(u16 *)0x800598C8u) = uVar8;
        *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C0u)))[1].coord.t + 6) = -sVar4;
        *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C4u)))[1].coord.t + 6) = -sVar4;
        *(u16 *)P((int)(((u32 *)0x800923F0u))[(short)(*(u16 *)0x800598CAu)] + 0x6e) =
             (*(short *)P((int)(((u32 *)0x800923F0u))[(short)(*(u16 *)0x800598CAu)] + 0x5e) + -0xfa) - uVar8;
        iVar10 = 0;
        do {
          pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
          iVar7 = (uVar9 + (iVar10 >> 0x10) * 3) * 4;
          iVar10 = (int)(((u32 *)0x80092400u))[*(short *)P(((u8 *)0x80050DF0u) +
                                   (iVar10 >> 0x10) * 2 + (short)(*(u16 *)0x800598CAu) * 0x10)];
          *(u16 *)P(iVar10 + 0x6c) = *(u16 *)P(((u8 *)0x80050D90u) + iVar7);
          *(u16 *)P(iVar10 + 0x6e) = (*(short *)P(((u8 *)0x80050D92u) + iVar7) + -0xfa) - (*(u16 *)0x800598C8u);
          GsSortSprite((GsSPRITE *)P(iVar10 + 0x68),pGVar2,8);
          iVar6 = iVar6 + 1;
          iVar10 = iVar6 * 0x10000;
        } while (iVar6 * 0x10000 >> 0x10 < 8);
      }
      else {
        (*(u16 *)0x800598C8u) = (u16)iVar6;
        if (iVar6 * 0x10000 < 1) {
          (*(u16 *)0x800598C8u) = 0;
        }
        uVar8 = (*(u16 *)0x800598C8u);
        sVar4 = -(*(u16 *)0x800598C8u);
        *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C0u)))[1].coord.t + 6) = sVar4;
        iVar6 = (int)(short)(*(u16 *)0x800598CAu);
        iVar10 = 0;
        *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C4u)))[1].coord.t + 6) = sVar4;
        *(u16 *)P((int)(((u32 *)0x800923F0u))[iVar6] + 0x6e) =
             *(short *)P((int)(((u32 *)0x800923F0u))[iVar6] + 0x5e) - uVar8;
        do {
          iVar6 = (uVar9 + (short)iVar10 * 3) * 4;
          iVar7 = (int)(((u32 *)0x80092400u))[*(short *)P(((u8 *)0x80050DF0u) + (short)iVar10 * 2 + (short)(*(u16 *)0x800598CAu) * 0x10)];
          *(u16 *)P(iVar7 + 0x6c) = *(u16 *)P(((u8 *)0x80050D90u) + iVar6);
          pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
          *(u16 *)P(iVar7 + 0x6e) = *(short *)P(((u8 *)0x80050D92u) + iVar6) - (*(u16 *)0x800598C8u);
          GsSortSprite((GsSPRITE *)P(iVar7 + 0x68),pGVar2,8);
          iVar10 = iVar10 + 1;
        } while (iVar10 * 0x10000 >> 0x10 < 8);
      }
    }
    GsSortSprite((GsSPRITE *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C0u)))[1].coord.t),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
    GsSortSprite((GsSPRITE *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800598C4u)))[1].coord.t),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
    GsSortSprite((GsSPRITE *)P((int)(((u32 *)0x800923F0u))[(short)(*(u16 *)0x800598CAu)] + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),8);
    sVar4 = 0;
    pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
    while (*(u32 *)0x80059810u /*=A()*/ = pGVar2, (*(u16 *)0x800598C8u) == 0) {
      iVar6 = (int)sVar4;
      if (7 < iVar6) break;
      iVar10 = (uVar9 + iVar6 * 3) * 4;
      iVar6 = (int)(((u32 *)0x80092400u))[*(short *)P(((u8 *)0x80050DF0u) + iVar6 * 2 + (short)(*(u16 *)0x800598CAu) * 0x10)];
      *(u16 *)P(iVar6 + 0x6c) = *(u16 *)P(((u8 *)0x80050D90u) + iVar10);
      *(u16 *)P(iVar6 + 0x6e) = *(u16 *)P(((u8 *)0x80050D92u) + iVar10);
      GsSortSprite((GsSPRITE *)P(iVar6 + 0x68),pGVar2,8);
      sVar4 = sVar4 + 1;
      pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
    }
    if (((*(int *)0x8005994Cu) == 0) && ((*(u16 *)0x800598C8u) == 0)) {
      if (((*(u32 *)0x80059948u) & 0xa000) == 0) {
        if (((*(u32 *)0x80059948u) & 0x50) != 0) {
          menu_80018888(0,4);
          (*(u16 *)0x800598C8u) = 0xff06;
          (*(u16 *)0x80059950u) = 0;
          if ((*(u32 *)0x80059948u) != 0x40) {
            (*(u16 *)0x800598C8u) = 0xff06;
            (*(u16 *)0x80059950u) = 0;
            return 0;
          }
          (*(u8 *)0x8001005Fu) = (u8)(*(u16 *)0x800598CAu);
        }
      }
      else {
        if ((*(u32 *)0x80059948u) == 0x8000) {
          iVar10 = (short)(*(u16 *)0x800598CAu) + 3;
          iVar6 = iVar10;
          if (iVar10 < 0) {
            iVar6 = (short)(*(u16 *)0x800598CAu) + 6;
          }
        }
        else {
          iVar10 = (short)(*(u16 *)0x800598CAu) + 1;
          iVar6 = iVar10;
          if (iVar10 < 0) {
            iVar6 = (short)(*(u16 *)0x800598CAu) + 4;
          }
        }
        (*(u16 *)0x800598CAu) = (short)iVar10 + (short)(iVar6 >> 2) * -4;
        menu_80018888(0,3);
      }
    }
  }
  return 0;
}

/* PS1 0x8001C8E8 */
u32 menu_8001C8E8(short param_1)
{
  char cVar1;
  GsOT *ot;
  u16 uVar2;
  u8 bVar3;
  u16 uVar4;
  GsCOORDINATE2 *pGVar5;
  int iVar6;
  u32 uVar7;
  int *piVar8;
  GsSPRITE *_29;
  short sVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  u32 uVar13;
  GsIMAGE GStack_38;
  if (param_1 != -1) {
    iVar12 = 0;
    if (param_1 == 1) {
      piVar8 = (int *)P((u32 *)0x80092420u);
      do {
        iVar12 = iVar12 + 1;
        menu_800137BC(*piVar8);
        piVar8 = piVar8 + 1;
      } while (iVar12 < 6);
      return 0;
    }
    if ((*(u16 *)0x800598D0u) != 0) {
      if ((short)(*(u16 *)0x800598D0u) < 1) {
        (*(u16 *)0x800598D0u) = (*(u16 *)0x800598D0u) + 0x14;
        iVar12 = 0;
        if (-1 < (int)((u32)(*(u16 *)0x800598D0u) << 0x10)) {
          if ((*(short *)0x800598DAu) == 0) {
            return 1;
          }
          (*(u16 *)0x800598D0u) = 0;
        }
        uVar2 = (*(u16 *)0x800598D0u);
        iVar10 = (int)(*(short *)0x800598D6u);
        *(u16 *)P((*(int *)0x80059940u) + 0x6e) = -((*(u16 *)0x800598D0u) + 0xfa);
        if (0 < iVar10) {
          iVar11 = (int)(*(short *)0x800598D4u);
          iVar6 = iVar11;
          do {
            iVar12 = iVar12 + 1;
            *(u16 *)P((int)(((u32 *)0x80092420u))[iVar6] + 0x6e) =
                 (*(short *)P((int)(((u32 *)0x80092420u))[iVar6] + 0x5e) + -0xfa) - uVar2;
            iVar6 = iVar11 + iVar12;
          } while (iVar12 < iVar10);
        }
      }
      else {
        (*(u16 *)0x800598D0u) = (*(u16 *)0x800598D0u) - 0x14;
        iVar12 = 0;
        if ((int)((u32)(*(u16 *)0x800598D0u) << 0x10) < 1) {
          (*(u16 *)0x800598D0u) = 0;
        }
        uVar2 = (*(u16 *)0x800598D0u);
        iVar10 = (int)(*(short *)0x800598D6u);
        *(u16 *)P((*(int *)0x80059940u) + 0x6e) = -(*(u16 *)0x800598D0u);
        if (0 < iVar10) {
          iVar11 = (int)(*(short *)0x800598D4u);
          iVar6 = iVar11;
          do {
            iVar12 = iVar12 + 1;
            *(u16 *)P((int)(((u32 *)0x80092420u))[iVar6] + 0x6e) =
                 *(short *)P((int)(((u32 *)0x80092420u))[iVar6] + 0x5e) - uVar2;
            iVar6 = iVar11 + iVar12;
          } while (iVar12 < iVar10);
        }
      }
      *(u16 *)P((*(int *)0x80059944u) + 0x6e) =
           *(u16 *)P((int)(((u32 *)0x80092420u))[(int)(*(short *)0x800598D4u) + (int)(short)(*(u16 *)0x800598D8u)] + 0x6e);
      if ((*(u16 *)0x800598D0u) != 0) goto LAB_8001d0bc;
    }
    if ((*(short *)0x800598DAu) != 0) {
      uVar13 = 0;
      if ((((*(int *)0x8005994Cu) == 0) && ((*(u32 *)0x80059948u) != 0)) && ((*(u16 *)0x800598D0u) == 0)) {
        uVar13 = (*(u32 *)0x80059948u);
      }
      if ((*(short *)0x800598DAu) == 1) {
        uVar7 = menu_80021448(uVar13);
        sVar9 = (short)uVar7;
      }
      else {
        uVar7 = menu_80021728(uVar13);
        sVar9 = (short)uVar7;
      }
      if (sVar9 == 0) {
        return 0;
      }
      (*(u16 *)0x800598D0u) = 0xfa;
      (*(short *)0x800598DAu) = 0;
      return 0;
    }
    GsSortSprite((GsSPRITE *)P((*(int *)0x800598CCu) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
    piVar8 = ((u32 *)0x80059938u);
    if ((*(u16 *)0x800598D2u) != 8) {
      piVar8 = ((u32 *)0x8005993Cu);
    }
    GsSortSprite((GsSPRITE *)P(*piVar8 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
LAB_8001d0bc:
    GsSortSprite((GsSPRITE *)P((*(int *)0x80059940u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
    iVar12 = (*(int *)0x80059944u);
    if ((*(u16 *)0x800598D2u) != 8) {
      *(u8 *)P((*(int *)0x80059944u) + 0x7e) = 0xff;
      *(u8 *)P(iVar12 + 0x7d) = 0xff;
      *(u8 *)P(iVar12 + 0x7c) = 0xff;
      ot = ((GsOT *)P(P(*(u32 *)0x80059810u)));
      _29 = (GsSPRITE *)P((*(int *)0x80059944u) + 0x68);
      *(u32 *)P(iVar12 + 0x68) = *(u32 *)P(iVar12 + 0x68) & 0x8fffffff | 0x60000000;
      GsSortSprite(_29,ot,8);
      iVar12 = (*(int *)0x80059944u);
      *(u8 *)P((*(int *)0x80059944u) + 0x7c) = 0x8f;
      iVar10 = (*(int *)0x80059944u);
      *(u32 *)P(iVar12 + 0x68) = *(u32 *)P(iVar12 + 0x68) & 0x8fffffff | 0x50000000;
      *(u8 *)P(iVar10 + 0x7d) = 8;
      *(u8 *)P((*(int *)0x80059944u) + 0x7e) = 10;
      GsSortSprite((GsSPRITE *)P((*(int *)0x80059944u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),7);
    }
    iVar12 = 0;
    if (0 < (*(short *)0x800598D6u)) {
      do {
        iVar10 = (int)(((u32 *)0x80092420u))[(*(short *)0x800598D4u) + iVar12];
        if (iVar12 == (short)(*(u16 *)0x800598D8u)) {
          *(u8 *)P(iVar10 + 0x7e) = 0x80;
          *(u8 *)P(iVar10 + 0x7d) = 0x80;
          *(u8 *)P(iVar10 + 0x7c) = 0x80;
        }
        else {
          *(u8 *)P(iVar10 + 0x7e) = 0x20;
          *(u8 *)P(iVar10 + 0x7d) = 0x20;
          *(u8 *)P(iVar10 + 0x7c) = 0x20;
        }
        GsSortSprite((GsSPRITE *)P(iVar10 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),8);
        iVar12 = iVar12 + 1;
      } while (iVar12 < (*(short *)0x800598D6u));
    }
    uVar2 = (*(u16 *)0x800598D8u);
    if ((*(int *)0x8005994Cu) != 0) {
      return 0;
    }
    if ((*(u16 *)0x800598D0u) != 0) {
      return 0;
    }
    if (((*(u32 *)0x80059948u) & 0x5000) == 0) {
      if (((*(u32 *)0x80059948u) & 0x50) != 0) {
        menu_80018888(0,4);
        (*(u16 *)0x800598D0u) = 0xff06;
        (*(u16 *)0x80059950u) = 0;
        if ((*(u32 *)0x80059948u) == 0x10) {
          if ((*(u16 *)0x800598D2u) == 8) {
            (*(u8 *)0x8001005Cu) = (*(u16 *)0x800598DCu);
            (*(u16 *)0x800598D0u) = 0xff06;
            (*(u16 *)0x80059950u) = 0;
            return 0;
          }
          (*(u16 *)0x800598D0u) = 0xff06;
          (*(u16 *)0x80059950u) = 0;
          return 0;
        }
        uVar13 = (int)(((*(u16 *)0x800598D2u) - 2) * 0x10000) >> 0x10;
        if (uVar13 < 9) {
                    /* WARNING: Switch is manually overridden */
          switch(uVar13) {
          case 0:
            (*(char *)0x80010058u) = (char)(*(u16 *)0x800598D8u);
            (*(u16 *)0x800598D0u) = 0xff06;
            (*(u16 *)0x80059950u) = 0;
            return 0;
          case 1:
            (*(u8 *)0x80010059u) = '\x01' - (char)(*(u16 *)0x800598D8u);
            if ((*(u8 *)0x80010059u) == '\0') {
              SsSetMono();
              return 0;
            }
            SsSetStereo();
            return 0;
          case 5:
            (*(u8 *)0x8001005Du) = '\x01' - (char)(*(u16 *)0x800598D8u);
            (*(u16 *)0x800598D0u) = 0xff06;
            (*(u16 *)0x80059950u) = 0;
            return 0;
          case 6:
            (*(short *)0x800598DAu) = (*(u16 *)0x800598D8u) + 1;
            break;
          case 7:
            (*(u8 *)0x8001005Cu) = '\x01' - (char)(*(u16 *)0x800598D8u);
            (*(u16 *)0x800598D0u) = 0xff06;
            (*(u16 *)0x80059950u) = 0;
            return 0;
          case 8:
            (*(u8 *)0x8001005Eu) = (char)(*(u16 *)0x800598D8u);
            (*(u16 *)0x800598D0u) = 0xff06;
            (*(u16 *)0x80059950u) = 0;
            return 0;
          }
        }
      }
    }
    else {
      if ((((*(u32 *)0x80059948u) == 0x1000) && (uVar4 = (*(u16 *)0x800598D8u) - 1, 0 < (short)(*(u16 *)0x800598D8u))) ||
         (((*(u32 *)0x80059948u) == 0x4000 &&
          (uVar4 = (*(u16 *)0x800598D8u) + 1, (int)(short)(*(u16 *)0x800598D8u) < (*(short *)0x800598D6u) + -1)))) {
        (*(u16 *)0x800598D8u) = uVar4;
      }
      if (uVar2 != (*(u16 *)0x800598D8u)) {
        menu_80018888(0,3);
        *(u16 *)P((*(int *)0x80059944u) + 0x6e) =
             *(u16 *)P((int)(((u32 *)0x80092420u))[(int)(*(short *)0x800598D4u) + (int)(short)(*(u16 *)0x800598D8u)] + 0x6e);
      }
    }
    return 0;
  }
  iVar10 = 0;
  piVar8 = (int *)P((u32 *)0x80092420u);
  iVar12 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0xd);
  menu_80015758(iVar12,&GStack_38);
  menu_8001558C(iVar12);
  do {
    if (iVar10 == 0) {
      *(u32 *)0x80092420u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t + 10) =
           *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t + 10) / 6;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].workm.m[2][1] = GStack_38.ph / 0xc;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t[0] | 0x60000000;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t + 1) = 0xf;
    }
    else {
      pGVar5 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))->flg,(u16 *)P(0x0));
      *piVar8 = (int)pGVar5;
    }
    cVar1 = (char)iVar10;
    iVar10 = iVar10 + 1;
    *(char *)P(*piVar8 + 0x77) = *(char *)P(*piVar8 + 0x77) + (char)(GStack_38.ph / 6) * cVar1;
    piVar8 = piVar8 + 1;
  } while (iVar10 < 6);
  (*(u16 *)0x800598D2u) = (*(u16 *)0x80059950u);
  if (8 < (u32)(int)(short)((*(u16 *)0x80059950u) - 2)) goto switchD_8001ca58_caseD_4;
                    /* WARNING: Switch is manually overridden */
  switch((int)(short)((*(u16 *)0x80059950u) - 2)) {
  case 0:
    (*(int *)0x800598CCu) = (*(int *)0x80059930u);
    *(char *)P((*(int *)0x80059930u) + 0x77) =
         *(char *)P((*(int *)0x80059930u) + 0x58) + (char)*(u16 *)P((*(int *)0x80059930u) + 0x72) * '\x02';
    (*(short *)0x800598D4u) = 0;
    (*(short *)0x800598D6u) = 2;
    (*(u16 *)0x800598D8u) = (u16)((*(char *)0x80010058u) != '\0');
    goto LAB_8001cdcc;
  case 1:
    (*(int *)0x800598CCu) = (*(int *)0x80059930u);
    *(char *)P((*(int *)0x80059930u) + 0x77) =
         *(char *)P((*(int *)0x80059930u) + 0x58) + (char)*(u16 *)P((*(int *)0x80059930u) + 0x72) * '\x03';
    (*(short *)0x800598D4u) = 2;
    bVar3 = (*(u8 *)0x80010059u);
    break;
  default:
    goto switchD_8001ca58_caseD_4;
  case 5:
    (*(int *)0x800598CCu) = (*(int *)0x80059934u);
    *(char *)P((*(int *)0x80059934u) + 0x77) = *(char *)P((*(int *)0x80059934u) + 0x58) + *(char *)P((*(int *)0x80059934u) + 0x72)
    ;
    (*(short *)0x800598D4u) = 4;
    bVar3 = (*(u8 *)0x8001005Du);
    break;
  case 6:
    iVar10 = 0;
    (*(int *)0x800598CCu) = (*(int *)0x80059934u);
    *(char *)P((*(int *)0x80059934u) + 0x77) =
         *(char *)P((*(int *)0x80059934u) + 0x58) + (char)*(u16 *)P((*(int *)0x80059934u) + 0x72) * '\x02';
    piVar8 = (int *)P((u32 *)0x80092420u);
    iVar12 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0xf);
    menu_80015758(iVar12,&GStack_38);
    menu_8001558C(iVar12);
    do {
      menu_800137BC(*piVar8);
      if (iVar10 == 0) {
        *(u32 *)0x80092420u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
        *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t + 10) =
             *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t + 10) >> 1;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].workm.m[2][1] = GStack_38.ph >> 2;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t[0] | 0x60000000;
      }
      else {
        pGVar5 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))->flg,(u16 *)P(0x0));
        *piVar8 = (int)pGVar5;
      }
      cVar1 = (char)iVar10;
      iVar10 = iVar10 + 1;
      *(char *)P(*piVar8 + 0x77) = *(char *)P(*piVar8 + 0x77) + (char)(GStack_38.ph >> 1) * cVar1;
      piVar8 = piVar8 + 1;
    } while (iVar10 < 2);
    menu_800245B4();
    bVar3 = (*(u8 *)0x8001005Cu);
    (*(short *)0x800598D4u) = 0;
    (*(short *)0x800598D6u) = 2;
    (*(u16 *)0x800598D8u) = 0;
    (*(u8 *)0x8001005Cu) = 0;
    (*(u16 *)0x800598DCu) = (u16)bVar3;
    goto LAB_8001cdcc;
  case 7:
    (*(int *)0x800598CCu) = (*(int *)0x80059934u);
    *(char *)P((*(int *)0x80059934u) + 0x77) =
         *(char *)P((*(int *)0x80059934u) + 0x58) + (char)*(u16 *)P((*(int *)0x80059934u) + 0x72) * '\x03';
    (*(short *)0x800598D4u) = 4;
    bVar3 = (*(u8 *)0x8001005Cu);
    break;
  case 8:
    iVar10 = 0;
    (*(int *)0x800598CCu) = (*(int *)0x80059934u);
    *(char *)P((*(int *)0x80059934u) + 0x77) =
         *(char *)P((*(int *)0x80059934u) + 0x58) + (char)*(u16 *)P((*(int *)0x80059934u) + 0x72) * '\x04';
    piVar8 = (int *)P((u32 *)0x80092420u);
    iVar12 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0xe);
    menu_80015758(iVar12,&GStack_38);
    menu_8001558C(iVar12);
    do {
      menu_800137BC(*piVar8);
      if (iVar10 == 0) {
        *(u32 *)0x80092420u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
        *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t + 10) =
             *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t + 10) / 3;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].workm.m[2][1] = GStack_38.ph / 6;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t[0] | 0x60000000;
        *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))[1].coord.t + 1) = 0xf;
      }
      else {
        pGVar5 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092420u)))->flg,(u16 *)P(0x0));
        *piVar8 = (int)pGVar5;
      }
      cVar1 = (char)iVar10;
      iVar10 = iVar10 + 1;
      *(char *)P(*piVar8 + 0x77) = *(char *)P(*piVar8 + 0x77) + (char)(GStack_38.ph / 3) * cVar1;
      piVar8 = piVar8 + 1;
    } while (iVar10 < 3);
    (*(short *)0x800598D4u) = 0;
    (*(short *)0x800598D6u) = 3;
    (*(u16 *)0x800598D8u) = (u16)(*(u8 *)0x8001005Eu);
    if ((*(u8 *)0x8001005Eu) < 3) goto LAB_8001cdcc;
    (*(u16 *)0x800598D8u) = 0;
    goto switchD_8001ca58_caseD_4;
  }
  (*(short *)0x800598D6u) = 2;
  (*(u16 *)0x800598D8u) = (u16)(bVar3 == 0);
LAB_8001cdcc:
  iVar12 = 0;
  if (0 < (*(short *)0x800598D6u)) {
    sVar9 = -0x1c;
    iVar10 = (int)(*(short *)0x800598D4u);
    do {
      if ((*(short *)0x800598D6u) == 2) {
        if (iVar12 == 0) {
          *(u16 *)P((int)(((u32 *)0x80092420u))[iVar10] + 0x5e) = 0xffec;
        }
        else {
          *(u16 *)P((int)(((u32 *)0x80092420u))[iVar10] + 0x5e) = 0x14;
        }
      }
      else {
        *(short *)P((int)(((u32 *)0x80092420u))[iVar10] + 0x5e) = sVar9;
      }
      sVar9 = sVar9 + 0x1c;
      iVar12 = iVar12 + 1;
      iVar10 = iVar10 + 1;
    } while (iVar12 < (*(short *)0x800598D6u));
  }
  (*(short *)0x800598DAu) = 0;
  (*(u16 *)0x800598D0u) = 0xfa;
  return 0;
switchD_8001ca58_caseD_4:
  goto LAB_8001cdcc;
}

/* PS1 0x8001D428 */
u32 menu_8001D428(short param_1)
{
  u32 uVar1;
  u32 uVar2;
  short sVar3;
  short *psVar4;
  u16 uVar5;
  u16 uVar6;
  GsCOORDINATE2 *pGVar7;
  int iVar8;
  int iVar9;
  u16 uVar10;
  u16 *puVar11;
  int iVar12;
  GsIMAGE GStack_38;
  if (param_1 == -1) {
    *(char *)P((*(int *)0x80059930u) + 0x77) =
         *(char *)P((*(int *)0x80059930u) + 0x58) + (char)*(u16 *)P((*(int *)0x80059930u) + 0x72) * '\x04';
    iVar12 = 0;
    iVar8 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x13);
    menu_80015758(iVar8,&GStack_38);
    menu_8001558C(iVar8);
    *(u32 *)0x800598F0u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    psVar4 = ((short *)P(P(*(u32 *)0x80059928u)));
    *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F0u)))[1].coord.t + 1) = 0x32;
    iVar8 = menu_800167AC(psVar4,0x14);
    menu_80015758(iVar8,&GStack_38);
    menu_8001558C(iVar8);
    *(u32 *)0x800598F4u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    iVar8 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x12);
    menu_80015758(iVar8,&GStack_38);
    menu_8001558C(iVar8);
    *(u32 *)0x80059900u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    iVar8 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x10);
    menu_80015758(iVar8,&GStack_38);
    menu_8001558C(iVar8);
    iVar8 = 0;
    do {
      if (iVar8 >> 0x10 == 0) {
        *(u32 *)0x800598F8u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
        *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F8u)))[1].coord.t + 10) =
             *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F8u)))[1].coord.t + 10) >> 1;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F8u)))[1].workm.m[2][1] = GStack_38.ph >> 2;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F8u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F8u)))[1].coord.t[0] | 0x60000000;
        *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F8u)))[1].coord.t + 1) = 0xffce;
      }
      else {
        pGVar7 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F8u)))->flg,(u16 *)P(0x0));
        (((u32 *)0x800598F8u))[iVar8 >> 0x10] = pGVar7;
      }
      iVar8 = (int)(((u32 *)0x800598F8u))[(short)iVar12];
      *(char *)P(iVar8 + 0x77) = *(char *)P(iVar8 + 0x77) + (char)(GStack_38.ph >> 1) * (char)iVar12;
      uVar5 = 0x18;
      if ((short)iVar12 == 0) {
        uVar5 = 0xffe8;
      }
      *(u16 *)P((int)(((u32 *)0x800598F8u))[(short)iVar12] + 0x5e) = uVar5;
      iVar12 = iVar12 + 1;
      iVar8 = iVar12 * 0x10000;
    } while (iVar12 * 0x10000 >> 0x10 < 2);
    menu_800169F4((*(u32 *)0x80059758u),1);
    uVar1 = ((u32)(*(u8 *)0x8001005Au) * 0x50) / 0x7f;
    (*(short *)0x800598E4u) = (short)uVar1;
    uVar2 = ((u32)(*(u8 *)0x8001005Bu) * 0x50) / 0x7f;
    (*(short *)0x800598E6u) = (short)uVar2;
    if ((0x50 < (u32)((int)(uVar1 * 0x10000) >> 0x10)) ||
       (0x50 < (u32)((int)(uVar2 * 0x10000) >> 0x10))) {
      (*(short *)0x800598E6u) = 0x50;
      (*(short *)0x800598E4u) = 0x50;
    }
    (*(u16 *)0x800598DEu) = 0xfa;
    (*(u16 *)0x800598E0u) = 0;
    (*(u16 *)0x800598E8u) = (u16)(*(u8 *)0x8001005Au);
    (*(u16 *)0x800598EAu) = (u16)(*(u8 *)0x8001005Bu);
    return 0;
  }
  if (param_1 == 1) {
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F0u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F4u))));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F8u))));
    menu_800137BC((*(int *)0x800598FCu));
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059900u))));
    return 0;
  }
  if ((*(u16 *)0x800598DEu) == 0) {
LAB_8001d850:
    GsSortSprite((GsSPRITE *)P((*(int *)0x80059930u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
    GsSortSprite((GsSPRITE *)P((*(int *)0x8005993Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
  }
  else {
    iVar8 = (*(u16 *)0x800598DEu) - 0x14;
    if ((short)(*(u16 *)0x800598DEu) < 1) {
      iVar8 = (*(u16 *)0x800598DEu) + 0x14;
      uVar10 = (u16)iVar8;
      if (-1 < iVar8 * 0x10000) {
        (*(u16 *)0x800598DEu) = uVar10;
        return 1;
      }
      iVar8 = 0;
      sVar3 = (*(u16 *)0x800598DEu) + 0x10e;
      (*(u16 *)0x800598DEu) = uVar10;
      *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059900u))) + 0x6e) = -sVar3;
      do {
        iVar12 = iVar8 << 0x10;
        iVar8 = iVar8 + 1;
        iVar12 = *(int *)P((int)((u32 *)0x800598F8u) + (iVar12 >> 0xe));
        *(u16 *)P(iVar12 + 0x6e) = (*(short *)P(iVar12 + 0x5e) + -0xfa) - uVar10;
      } while (iVar8 * 0x10000 >> 0x10 < 2);
    }
    else {
      (*(u16 *)0x800598DEu) = (u16)iVar8;
      iVar12 = 0;
      if (iVar8 * 0x10000 < 1) {
        (*(u16 *)0x800598DEu) = 0;
      }
      uVar10 = (*(u16 *)0x800598DEu);
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059900u))) + 0x6e) = -(*(u16 *)0x800598DEu);
      do {
        iVar8 = *(int *)P((int)((u32 *)0x800598F8u) + ((iVar12 << 0x10) >> 0xe));
        iVar12 = iVar12 + 1;
        *(u16 *)P(iVar8 + 0x6e) = *(short *)P(iVar8 + 0x5e) - uVar10;
      } while (iVar12 * 0x10000 >> 0x10 < 2);
    }
    if ((*(u16 *)0x800598DEu) == 0) goto LAB_8001d850;
  }
  iVar8 = 0;
  GsSortSprite((GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059900u))) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
  iVar12 = 0;
  do {
    iVar9 = (int)(((u32 *)0x800598F8u))[iVar12 >> 0x10];
    if (iVar12 >> 0x10 == (int)(short)(*(u16 *)0x800598E0u)) {
      *(u8 *)P(iVar9 + 0x7e) = 0x80;
      *(u8 *)P(iVar9 + 0x7d) = 0x80;
      *(u8 *)P(iVar9 + 0x7c) = 0x80;
    }
    else {
      *(u8 *)P(iVar9 + 0x7e) = 0x20;
      *(u8 *)P(iVar9 + 0x7d) = 0x20;
      *(u8 *)P(iVar9 + 0x7c) = 0x20;
    }
    GsSortSprite((GsSPRITE *)P(iVar9 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),8);
    iVar12 = (int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F0u)));
    uVar5 = *(u16 *)P((int)(((u32 *)0x800598F8u))[(short)iVar8] + 0x6e);
    *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F4u))) + 0x6e) = uVar5;
    *(u16 *)P(iVar12 + 0x6e) = uVar5;
    *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F4u))) + 0x6c) = (((short *)0x800598E4u))[(short)iVar8] + 10;
    GsSortSprite((GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F0u))) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),8);
    GsSortSprite((GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800598F4u))) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),7);
    iVar8 = iVar8 + 1;
    iVar12 = iVar8 * 0x10000;
  } while (iVar8 * 0x10000 >> 0x10 < 2);
  if ((*(u16 *)0x800598DEu) != 0) {
    return 0;
  }
  if (((*(u32 *)0x80059948u) & 0xa000) != 0) {
    puVar11 = (u16 *)P(((short *)0x800598E4u) + (short)(*(u16 *)0x800598E0u));
    uVar10 = *puVar11;
    if (((*(u32 *)0x80059948u) != 0x8000) || (uVar6 = uVar10 - 1, (int)((u32)uVar10 << 0x10) < 1)) {
      if ((*(u32 *)0x80059948u) != 0x2000) goto LAB_8001da1c;
      puVar11 = (u16 *)P(((short *)0x800598E4u) + (short)(*(u16 *)0x800598E0u));
      uVar6 = *puVar11 + 1;
      if (0x4f < (short)*puVar11) goto LAB_8001da1c;
    }
    *puVar11 = uVar6;
LAB_8001da1c:
    if (uVar10 == (((short *)0x800598E4u))[(short)(*(u16 *)0x800598E0u)]) {
      return 0;
    }
    if (((*(int *)0x800596F4u) != ((*(int *)0x800596F4u) / 0xf) * 0xf) && ((*(int *)0x8005994Cu) != 0)) {
      return 0;
    }
    if ((short)(*(u16 *)0x800598E0u) == 0) {
      (*(u8 *)0x8001005Au) = (u8)(((*(short *)0x800598E4u) * 0x7f) / 0x50);
      SsSetSerialVol('\0',(u16)(*(u8 *)0x8001005Au),(u16)(*(u8 *)0x8001005Au));
      return 0;
    }
    (*(u8 *)0x8001005Bu) = (u8)(((*(short *)0x800598E6u) * 0x7f) / 0x50);
    iVar8 = rand();
    menu_80018888(0,(u16)((u32)((iVar8 % 0xb + 0xb5) * 0x10000) >> 0x10));
    return 0;
  }
  if ((*(int *)0x8005994Cu) != 0) {
    return 0;
  }
  if (((*(u32 *)0x80059948u) & 0x5000) == 0) {
    if (((*(u32 *)0x80059948u) & 0x50) == 0) {
      return 0;
    }
    menu_80017294();
    menu_80018888(0,4);
    if ((*(u32 *)0x80059948u) == 0x10) {
      (*(u8 *)0x8001005Au) = (u8)(*(u16 *)0x800598E8u);
      (*(u8 *)0x8001005Bu) = (u8)(*(u16 *)0x800598EAu);
      (*(u16 *)0x800598DEu) = 0xff06;
      (*(u16 *)0x80059950u) = 0;
      return 0;
    }
    (*(u8 *)0x8001005Au) = (u8)(((*(short *)0x800598E4u) * 0x7f) / 0x50);
    (*(u8 *)0x8001005Bu) = (u8)(((*(short *)0x800598E6u) * 0x7f) / 0x50);
    (*(u16 *)0x800598DEu) = 0xff06;
    (*(u16 *)0x80059950u) = 0;
    return 0;
  }
  if (((*(u32 *)0x80059948u) != 0x1000) || (uVar10 = (*(u16 *)0x800598E0u) - 1, (*(u16 *)0x800598E0u) != 1)) {
    iVar8 = (u32)(*(u16 *)0x800598E0u) << 0x10;
    if (((*(u32 *)0x80059948u) != 0x4000) || (iVar8 = (u32)(*(u16 *)0x800598E0u) << 0x10, (*(u16 *)0x800598E0u) != 0))
    goto LAB_8001dbb8;
    uVar10 = 1;
  }
  iVar8 = (u32)(*(u16 *)0x800598E0u) << 0x10;
  (*(u16 *)0x800598E0u) = uVar10;
LAB_8001dbb8:
  if (iVar8 >> 0x10 == (int)(short)(*(u16 *)0x800598E0u)) {
    return 0;
  }
  menu_80018888(0,3);
  return 0;
}

/* PS1 0x8001DCA4 */
u32 menu_8001DCA4(short param_1)
{
  int bVar1;
  u16 uVar2;
  GsCOORDINATE2 *pGVar3;
  int iVar4;
  int iVar5;
  u16 uVar6;
  short sVar7;
  int iVar8;
  GsIMAGE GStack_38;
  if (param_1 == -1) {
    *(char *)P((*(int *)0x80059930u) + 0x77) =
         *(char *)P((*(int *)0x80059930u) + 0x58) + (char)*(u16 *)P((*(int *)0x80059930u) + 0x72) * '\x05';
    iVar8 = 0;
    iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x11);
    menu_80015758(iVar4,&GStack_38);
    menu_8001558C(iVar4);
    iVar4 = 0;
    do {
      if (iVar4 >> 0x10 == 0) {
        *(u32 *)0x80059908u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
        *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u)))[1].coord.t + 10) =
             *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u)))[1].coord.t + 10) >> 1;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u)))[1].workm.m[2][1] = GStack_38.ph >> 2;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u)))[1].coord.t[0] | 0x60000000;
        *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u)))[1].coord.t + 1) = 0xffe7;
      }
      else {
        pGVar3 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u)))->flg,(u16 *)P(0x0));
        (((u32 *)0x80059908u))[iVar4 >> 0x10] = pGVar3;
      }
      iVar4 = (int)(((u32 *)0x80059908u))[(short)iVar8];
      *(char *)P(iVar4 + 0x77) = *(char *)P(iVar4 + 0x77) + (char)(GStack_38.ph >> 1) * (char)iVar8;
      uVar2 = 0x18;
      if ((short)iVar8 == 0) {
        uVar2 = 0xffe8;
      }
      *(u16 *)P((int)(((u32 *)0x80059908u))[(short)iVar8] + 0x5e) = uVar2;
      iVar8 = iVar8 + 1;
      iVar4 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < 2);
    iVar8 = 0;
    iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x12);
    menu_80015758(iVar4,&GStack_38);
    menu_8001558C(iVar4);
    *(u32 *)0x80059910u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
    iVar4 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x15);
    menu_80015758(iVar4,&GStack_38);
    menu_8001558C(iVar4);
    iVar4 = 0;
    do {
      if (iVar4 >> 0x10 == 0) {
        *(u32 *)0x80092570u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_38));
        *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].coord.t + 2) = 0xe;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].workm.m[2][0] = 7;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].coord.t[0] | 0x60000000;
      }
      else {
        pGVar3 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))->flg,(u16 *)P(0x0));
        (((u32 *)0x80092570u))[iVar4 >> 0x10] = pGVar3;
        *(char *)P(pGVar3[1].workm.m[0] + 1) =
             (char)pGVar3[1].workm.m[0][1] + (char)((u32)iVar4 >> 0x10) * '\x0e';
      }
      iVar8 = iVar8 + 1;
      iVar4 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < 10);
    iVar4 = 0;
    sVar7 = 0;
    do {
      while (iVar8 = menu_8001874C((*(int *)0x80059748u),(int)sVar7), (short)iVar8 == -1) {
        sVar7 = sVar7 + 1;
      }
      iVar8 = iVar4 + 1;
      *(short *)P((int)((u16 *)0x80092440u) + ((iVar4 << 0x10) >> 0xf)) = sVar7;
      iVar4 = iVar8;
      sVar7 = sVar7 + 1;
    } while (iVar8 * 0x10000 >> 0x10 < 100);
    (*(u16 *)0x80059914u) = 0xfa;
    (*(short *)0x80059916u) = 0;
    (*(short *)0x80059918u) = 0;
    (*(short *)0x8005991Au) = 0;
    return 0;
  }
  if (param_1 == 1) {
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u))));
    iVar4 = 0;
    menu_800137BC((*(int *)0x8005990Cu));
    do {
      iVar8 = iVar4 << 0x10;
      iVar4 = iVar4 + 1;
      menu_800137BC(*(int *)P((int)((u32 *)0x80092570u) + (iVar8 >> 0xe)));
    } while (iVar4 * 0x10000 >> 0x10 < 10);
    menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059910u))));
    return 0;
  }
  if ((*(u16 *)0x80059914u) != 0) {
    iVar4 = (*(u16 *)0x80059914u) - 0x14;
    if ((short)(*(u16 *)0x80059914u) < 1) {
      iVar4 = (*(u16 *)0x80059914u) + 0x14;
      uVar6 = (u16)iVar4;
      if (-1 < iVar4 * 0x10000) {
        (*(u16 *)0x80059914u) = uVar6;
        return 1;
      }
      iVar4 = 0;
      sVar7 = (*(u16 *)0x80059914u) + 0x10e;
      (*(u16 *)0x80059914u) = uVar6;
      *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059910u))) + 0x6e) = -sVar7;
      do {
        iVar8 = iVar4 << 0x10;
        iVar4 = iVar4 + 1;
        iVar8 = *(int *)P((int)((u32 *)0x80059908u) + (iVar8 >> 0xe));
        *(u16 *)P(iVar8 + 0x6e) = (*(short *)P(iVar8 + 0x5e) + -0xfa) - uVar6;
      } while (iVar4 * 0x10000 >> 0x10 < 2);
    }
    else {
      (*(u16 *)0x80059914u) = (u16)iVar4;
      iVar8 = 0;
      if (iVar4 * 0x10000 < 1) {
        (*(u16 *)0x80059914u) = 0;
      }
      uVar6 = (*(u16 *)0x80059914u);
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059910u))) + 0x6e) = -(*(u16 *)0x80059914u);
      do {
        iVar4 = *(int *)P((int)((u32 *)0x80059908u) + ((iVar8 << 0x10) >> 0xe));
        iVar8 = iVar8 + 1;
        *(u16 *)P(iVar4 + 0x6e) = *(short *)P(iVar4 + 0x5e) - uVar6;
      } while (iVar8 * 0x10000 >> 0x10 < 2);
    }
    if ((*(u16 *)0x80059914u) != 0) goto LAB_8001e12c;
  }
  GsSortSprite((GsSPRITE *)P((*(int *)0x80059930u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
  GsSortSprite((GsSPRITE *)P((*(int *)0x80059938u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
LAB_8001e12c:
  iVar4 = 0;
  GsSortSprite((GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059910u))) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
  iVar8 = 0;
  do {
    iVar5 = (int)(((u32 *)0x80059908u))[iVar8 >> 0x10];
    if (iVar8 >> 0x10 == (int)(*(short *)0x80059916u)) {
      *(u8 *)P(iVar5 + 0x7e) = 0x80;
      *(u8 *)P(iVar5 + 0x7d) = 0x80;
      *(u8 *)P(iVar5 + 0x7c) = 0x80;
    }
    else {
      *(u8 *)P(iVar5 + 0x7e) = 0x20;
      *(u8 *)P(iVar5 + 0x7d) = 0x20;
      *(u8 *)P(iVar5 + 0x7c) = 0x20;
    }
    GsSortSprite((GsSPRITE *)P(iVar5 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),8);
    iVar4 = iVar4 + 1;
    iVar8 = iVar4 * 0x10000;
  } while (iVar4 * 0x10000 >> 0x10 < 2);
  menu_8001E458((*(short *)0x80059918u),0x41,*(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059908u)))[1].coord.t + 6));
  menu_8001E458((*(short *)0x8005991Au),0x41,*(u16 *)P((*(int *)0x8005990Cu) + 0x6e));
  if (((*(int *)0x8005994Cu) == 0) && ((*(u16 *)0x80059914u) == 0)) {
    if (((*(u32 *)0x80059948u) & 0xa000) == 0) {
      if (((*(u32 *)0x80059948u) & 0x5000) == 0) {
        if ((*(u32 *)0x80059948u) == 0x10) {
          menu_80017294();
          menu_80018888(0,4);
          (*(u16 *)0x80059914u) = 0xff06;
          (*(u16 *)0x80059950u) = 0;
          if ((*(short *)0x80059918u) == 0) {
            (*(u32 *)0x80059758u) = 0xd;
          }
          else {
            (*(u32 *)0x80059758u) = *(u32 *)P(((u8 *)0x80050E2Cu) + (*(short *)0x80059918u) * 4);
          }
        }
        else if ((*(u32 *)0x80059948u) == 0x40) {
          if ((*(short *)0x80059916u) == 0) {
            if ((*(short *)0x80059918u) == 0) {
              menu_80017294();
            }
            else {
              menu_800169F4(*(u32 *)P(((u8 *)0x80050E2Cu) + (*(short *)0x80059918u) * 4),1);
            }
          }
          else {
            menu_80018888(0,(((u16 *)0x80092440u))[(*(short *)0x8005991Au)]);
          }
        }
      }
      else if (((*(u32 *)0x80059948u) == 0x1000) && ((*(short *)0x80059916u) == 1)) {
        menu_80018888(0,3);
        (*(short *)0x80059916u) = 0;
      }
      else if (((*(u32 *)0x80059948u) == 0x4000) && ((*(short *)0x80059916u) == 0)) {
        menu_80018888(0,3);
        (*(short *)0x80059916u) = 1;
      }
    }
    else {
      sVar7 = (((short *)0x80059918u))[(*(short *)0x80059916u)];
      if ((*(u32 *)0x80059948u) == 0x2000) {
        sVar7 = sVar7 + 1;
      }
      else {
        sVar7 = sVar7 + -1;
      }
      bVar1 = (*(short *)0x80059916u) == 0;
      (((short *)0x80059918u))[(*(short *)0x80059916u)] = sVar7;
      if (bVar1) {
        (*(short *)0x80059918u) = (short)((*(short *)0x80059918u) + 0x14) + (short)(((*(short *)0x80059918u) + 0x14) / 0x14) * -0x14;
      }
      else {
        (*(short *)0x8005991Au) = (short)((*(short *)0x8005991Au) + 100) + (short)(((*(short *)0x8005991Au) + 100) / 100) * -100;
      }
    }
  }
  return 0;
}

