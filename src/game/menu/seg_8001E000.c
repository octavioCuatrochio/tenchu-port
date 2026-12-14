/* MENU.EXE 0x8001E000-0x80020000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x8001E458 */
void menu_8001E458(short param_1,short param_2,u16 param_3)
{
  GsOT *ot;
  int iVar1;
  int iVar2;
  iVar2 = 0;
  iVar1 = 0;
  do {
    ot = ((GsOT *)P(P(*(u32 *)0x80059810u)));
    if (iVar1 == 0) {
      iVar1 = (int)param_1 / 10;
    }
    else {
      iVar1 = (int)param_1 % 10;
    }
    iVar1 = *(int *)P((int)((u32 *)0x80092570u) + ((iVar1 << 0x10) >> 0xe));
    *(short *)P(iVar1 + 0x6c) = param_2 + (short)((iVar2 << 0x10) >> 0xc);
    *(u16 *)P(iVar1 + 0x6e) = param_3;
    GsSortSprite((GsSPRITE *)P(iVar1 + 0x68),ot,7);
    iVar2 = iVar2 + 1;
    iVar1 = iVar2 * 0x10000;
  } while (iVar2 * 0x10000 >> 0x10 < 2);
  return;
}

/* PS1 0x8001E544 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 menu_8001E544(short param_1)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  GsOT *pGVar2;
  short *psVar3;
  char cVar4;
  u16 *puVar5;
  GsCOORDINATE2 *pGVar6;
  int iVar7;
  u32 uVar8;
  char cVar9;
  u16 uVar10;
  u16 uVar11;
  int iVar12;
  int *piVar13;
  GsSPRITE *pGVar14;
  u16 uVar15;
  int iVar16;
  short sVar17;
  u8 *pbVar18;
  short sVar19;
  int iVar20;
  int iVar21;
  short sVar22;
  GsIMAGE GStack_68;
  u32 *puStack_34;
  if (param_1 != -1) {
    if (param_1 == 1) {
      menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059920u))));
      iVar7 = 0;
      menu_800137BC((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059924u))));
      do {
        iVar20 = iVar7 << 0x10;
        iVar7 = iVar7 + 1;
        menu_800137BC(*(int *)P((int)((u32 *)0x80092510u) + (iVar20 >> 0xe)));
      } while (iVar7 * 0x10000 >> 0x10 < 5);
      iVar7 = 0;
      do {
        iVar20 = iVar7 << 0x10;
        iVar7 = iVar7 + 1;
        menu_800137BC(*(int *)P((int)((u32 *)0x80092570u) + (iVar20 >> 0xe)));
      } while (iVar7 * 0x10000 >> 0x10 < 10);
      iVar7 = 0;
      do {
        iVar20 = iVar7 << 0x10;
        iVar7 = iVar7 + 1;
        menu_800137BC(*(int *)P((int)((u32 *)0x80092530u) + (iVar20 >> 0xe)));
      } while (iVar7 * 0x10000 >> 0x10 < 0xb);
      iVar7 = 0;
      do {
        iVar20 = iVar7 << 0x10;
        iVar7 = iVar7 + 1;
        menu_800137BC(*(int *)P((int)((u32 *)0x80092560u) + (iVar20 >> 0xe)));
      } while (iVar7 * 0x10000 >> 0x10 < 4);
      *(u16 *)P((*(int *)0x80059930u) + 0x6c) = 0;
    }
    else {
      iVar20 = 0;
      iVar7 = 0;
      do {
        iVar16 = (int)(((u32 *)0x80059920u))[iVar7 >> 0x10];
        if (iVar7 >> 0x10 == (int)(short)(*(u16 *)0x8005991Cu)) {
          uVar8 = *(u32 *)P(iVar16 + 0x68) & 0x8fffffff;
        }
        else {
          uVar8 = *(u32 *)P(iVar16 + 0x68) | 0x70000000;
        }
        *(u32 *)P(iVar16 + 0x68) = uVar8;
        GsSortSprite((GsSPRITE *)P(iVar16 + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
        iVar20 = iVar20 + 1;
        iVar7 = iVar20 * 0x10000;
      } while (iVar20 * 0x10000 >> 0x10 < 2);
      sVar22 = 0;
      iVar7 = 1;
      GsSortSprite((GsSPRITE *)P((*(int *)0x80059930u) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
      GsSortSprite((GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu))) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),9);
      do {
        iVar20 = 0;
        do {
          pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
          if ((short)(((u16 *)0x800925A0u))[(short)(*(u16 *)0x8005991Cu) * 0x21 + (short)iVar7 * 3 + (int)(short)iVar20] != -1) {
            sVar17 = (short)iVar20 * 0x43 + -0x4d;
            iVar16 = (int)(((u32 *)0x80092510u))[(short)(((u16 *)0x800925A0u))[(short)(*(u16 *)0x8005991Cu) * 0x21 +
                                   (short)iVar7 * 3 + (int)(short)iVar20]];
            *(short *)P(iVar16 + 0x6c) = sVar17;
            *(short *)P(iVar16 + 0x6e) = sVar22 * 0xf + -0x41;
            GsSortSprite((GsSPRITE *)P(iVar16 + 0x68),pGVar2,2);
            iVar16 = (int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092564u)));
            pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
            pGVar14 = (GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092564u))) + 0x68);
            *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092564u))) + 0x6c) = sVar17;
            *(short *)P(iVar16 + 0x6e) = sVar22 * 0xf + -0x40;
            GsSortSprite(pGVar14,pGVar2,3);
          }
          iVar20 = iVar20 + 1;
        } while (iVar20 * 0x10000 >> 0x10 < 3);
        iVar20 = (int)(short)iVar7;
        if ((((u32 *)0x80092630u))[(short)(*(u16 *)0x8005991Cu) * 0x16 + iVar20 * 2] != -1) {
          sprintf(FRAME_ARR(char, 16, 0),((u8 *)0x8005975Cu));
          sVar1 = sVar22 * 0xf;
          sVar19 = sVar1 + -0x3f;
          menu_8001F4F4(FRAME_ARR(char, 16, 0),0x74,sVar19);
          sVar17 = *(short *)P(((u32 *)0x80092634u) + (short)(*(u16 *)0x8005991Cu) * 0x16 + iVar20 * 2);
          sVar22 = sVar22 + 1;
          sprintf(FRAME_ARR(char, 16, 0),((u8 *)0x80059760u),((int)sVar17 % 0x3c) * 0x10000 >> 0x10);
          menu_8001F4F4(FRAME_ARR(char, 16, 0),0x97,sVar19);
          sprintf(FRAME_ARR(char, 16, 0),((u8 *)0x8005975Cu),((int)sVar17 / 0x3c) * 0x10000 >> 0x10);
          menu_8001F4F4(FRAME_ARR(char, 16, 0),0x85,sVar19);
          pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
          pGVar14 = (GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092568u))) + 0x68);
          *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092568u))) + 0x6e) = sVar19;
          GsSortSprite(pGVar14,pGVar2,3);
          pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
          iVar20 = *(int *)P(iVar20 * 4 + -0x7ff6dad4);
          *(short *)P(iVar20 + 0x6e) = sVar1 + -0x41;
          GsSortSprite((GsSPRITE *)P(iVar20 + 0x68),pGVar2,3);
        }
        pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
        iVar7 = iVar7 + 1;
      } while (iVar7 * 0x10000 >> 0x10 < 0xb);
      if ((short)(((u16 *)0x800925A0u))[(short)(*(u16 *)0x8005991Cu) * 0x21] != -1) {
        iVar7 = (int)(((u32 *)0x80092510u))[(short)(((u16 *)0x800925A0u))[(short)(*(u16 *)0x8005991Cu) * 0x21]];
        sVar1 = sVar22 * 0xf;
        *(u16 *)P(iVar7 + 0x6c) = 0xffb3;
        *(short *)P(iVar7 + 0x6e) = sVar1 + -0x41;
        GsSortSprite((GsSPRITE *)P(iVar7 + 0x68),pGVar2,2);
        iVar7 = (int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092564u)));
        pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
        pGVar14 = (GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092564u))) + 0x68);
        *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092564u))) + 0x6c) = 0xffb3;
        *(short *)P(iVar7 + 0x6e) = sVar1 + -0x40;
        GsSortSprite(pGVar14,pGVar2,3);
        sVar17 = *(short *)P(((u32 *)0x80092634u) + (short)(*(u16 *)0x8005991Cu) * 0x16);
        sVar22 = sVar22 + 1;
        sprintf(FRAME_ARR(char, 16, 0),((u8 *)0x80059760u),((int)sVar17 % 0x3c) * 0x10000 >> 0x10);
        sVar19 = sVar1 + -0x3f;
        menu_8001F4F4(FRAME_ARR(char, 16, 0),0x97,sVar19);
        sprintf(FRAME_ARR(char, 16, 0),((u8 *)0x8005975Cu),((int)sVar17 / 0x3c) * 0x10000 >> 0x10);
        menu_8001F4F4(FRAME_ARR(char, 16, 0),0x85,sVar19);
        pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
        pGVar14 = (GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092568u))) + 0x68);
        *(short *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092568u))) + 0x6e) = sVar19;
        GsSortSprite(pGVar14,pGVar2,3);
        pGVar2 = ((GsOT *)P(P(*(u32 *)0x80059810u)));
        pGVar14 = (GsSPRITE *)P((*(int *)0x80092558u) + 0x68);
        *(short *)P((*(int *)0x80092558u) + 0x6e) = sVar1 + -0x41;
        GsSortSprite(pGVar14,pGVar2,3);
      }
      if (sVar22 != 0) {
        GsSortSprite((GsSPRITE *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092560u))) + 0x68),((GsOT *)P(P(*(u32 *)0x80059810u))),3);
      }
      if ((*(int *)0x8005994Cu) != 0) {
        return 0;
      }
      if ((*(short *)0x8005991Eu) != 0) {
        return 0;
      }
      if (((*(u32 *)0x80059948u) & 0xa000) != 0) {
        uVar10 = (u16)((*(u32 *)0x80059948u) != 0x8000);
        uVar11 = (u16)((*(u32 *)0x80059948u) != 0x8000);
        if ((*(u16 *)0x8005991Cu) == uVar10) {
          (*(u16 *)0x8005991Cu) = uVar11;
          return 0;
        }
        uVar15 = 7;
        if (uVar10 != 0) {
          uVar15 = 8;
        }
        (*(u16 *)0x8005991Cu) = uVar11;
        menu_80018888(0,uVar15);
        return 0;
      }
      if ((*(u32 *)0x80059948u) == 0x10) {
        (*(short *)0x8005991Eu) = 1;
        menu_80017294();
        menu_80018888(0,4);
        (*(u16 *)0x80059950u) = 0;
        return 0xffffffff;
      }
    }
    return 0;
  }
  memset((u8 *)P((u32 *)0x80092630u),0xff,0xb0);
  memset((u8 *)P((u16 *)0x800925A0u),0xff,0x84);
  iVar7 = 0;
  puStack_34 = ((u32 *)0x80092630u);
  do {
    iVar20 = 0;
    iVar16 = (int)(short)iVar7;
    FRAME(int, 24) = iVar16 << 3;
    FRAME(int, 16) = iVar7;
    do {
      iVar12 = (int)(short)iVar20;
      sVar22 = (((u16 *)0x80050D4Cu))[iVar12];
      iVar21 = 0;
      iVar7 = FRAME(int, 24) * 0x40;
      do {
        pbVar18 = (u8 *)P(iVar7 + iVar16 * -0x2c + sVar22 * 0x24 + -0x7ffeff9c +
                          (short)iVar21 * 0xc);
        puVar5 = P(menu_8002432C(pbVar18,sVar22));
        if ((u32)*pbVar18 + (u32)pbVar18[1] != 0) {
          (((u16 *)0x800925A0u))[iVar16 * 0x21 + iVar12 * 3 + (int)(short)iVar21] = 4 - puVar5[5];
          piVar13 = puStack_34 + iVar16 * 0x16 + iVar12 * 2;
          if (*piVar13 < (int)(short)puVar5[4]) {
            *piVar13 = (int)(short)puVar5[4];
          }
          if ((piVar13[1] == -1) || (*(int *)P(pbVar18 + 8) < piVar13[1])) {
            piVar13[1] = *(int *)P(pbVar18 + 8);
          }
          if (iVar12 == 0) break;
        }
        iVar21 = iVar21 + 1;
      } while (iVar21 * 0x10000 >> 0x10 < 3);
      iVar7 = ((iVar20 << 0x10) >> 0xd) + iVar16 * 0x58;
      if (*(int *)P((int)puStack_34 + iVar7 + 4) < -1) {
        *(u32 *)P((int)puStack_34 + iVar7 + 4) = 0;
      }
      iVar20 = iVar20 + 1;
      *(int *)P((int)puStack_34 + iVar7 + 4) = *(int *)P((int)puStack_34 + iVar7 + 4) / 0x1e;
    } while (iVar20 * 0x10000 >> 0x10 < 0xb);
    iVar7 = FRAME(int, 16) + 1;
    iVar20 = 0;
    if (1 < iVar7 * 0x10000 >> 0x10) {
      iVar7 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x17);
      menu_80015758(iVar7,&GStack_68);
      menu_8001558C(iVar7);
      *(u32 *)0x80059920u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_68));
      iVar7 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x18);
      menu_80015758(iVar7,&GStack_68);
      menu_8001558C(iVar7);
      *(u32 *)0x80059924u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_68));
      psVar3 = ((short *)P(P(*(u32 *)0x80059928u)));
      pGVar6 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80059920u)));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80059924u)))[1].coord.t + 6) = 0xffa0;
      *(u16 *)P((int)pGVar6[1].coord.t + 6) = 0xffa0;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059920u)))[1].coord.t + 1) = 0x28;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80059924u)))[1].coord.t + 1) = 0x78;
      iVar7 = menu_800167AC(psVar3,0x19);
      menu_80015758(iVar7,&GStack_68);
      menu_8001558C(iVar7);
      iVar7 = 0;
      do {
        if (iVar7 >> 0x10 == 0) {
          *(u32 *)0x80092510u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_68));
          *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092510u)))[1].coord.t + 10) =
               *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092510u)))[1].coord.t + 10) / 5;
          ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092510u)))[1].workm.m[2][1] = GStack_68.ph / 10;
        }
        else {
          pGVar6 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092510u)))->flg,(u16 *)P(0x0));
          (((u32 *)0x80092510u))[iVar7 >> 0x10] = pGVar6;
          *(char *)P((int)pGVar6[1].workm.m[0] + 3) =
               *(char *)P((int)pGVar6[1].workm.m[0] + 3) +
               (char)(GStack_68.ph / 5) * (char)((u32)iVar7 >> 0x10);
        }
        iVar20 = iVar20 + 1;
        iVar7 = iVar20 * 0x10000;
      } while (iVar20 * 0x10000 >> 0x10 < 5);
      iVar20 = 0;
      iVar7 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x16);
      menu_80015758(iVar7,&GStack_68);
      menu_8001558C(iVar7);
      iVar7 = 0;
      do {
        if (iVar7 >> 0x10 == 0) {
          *(u32 *)0x80092570u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_68));
          *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].coord.t + 10) =
               *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].coord.t + 10) / 10;
          ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].workm.m[2][1] = GStack_68.ph / 0x14;
          ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))[1].coord.t[0] | 0x50000000;
        }
        else {
          pGVar6 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092570u)))->flg,(u16 *)P(0x0));
          (((u32 *)0x80092570u))[iVar7 >> 0x10] = pGVar6;
          *(char *)P((int)pGVar6[1].workm.m[0] + 3) =
               *(char *)P((int)pGVar6[1].workm.m[0] + 3) +
               (char)(GStack_68.ph / 10) * (char)((u32)iVar7 >> 0x10);
        }
        iVar20 = iVar20 + 1;
        iVar7 = iVar20 * 0x10000;
      } while (iVar20 * 0x10000 >> 0x10 < 10);
      iVar20 = 0;
      iVar7 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x1a);
      menu_80015758(iVar7,&GStack_68);
      menu_8001558C(iVar7);
      iVar7 = 0;
      do {
        if (iVar7 >> 0x10 == 0) {
          *(u32 *)0x80092530u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_68));
          *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092530u)))[1].coord.t + 10) =
               *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092530u)))[1].coord.t + 10) / 0xb;
          ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092530u)))[1].workm.m[2][1] = GStack_68.ph / 0x16;
          ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092530u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092530u)))[1].coord.t[0] | 0x50000000;
          *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092530u)))[1].coord.t + 1) = 0xff7c;
        }
        else {
          pGVar6 = menu_80014CFC(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80092530u)))->flg,(u16 *)P(0x0));
          (((u32 *)0x80092530u))[iVar7 >> 0x10] = pGVar6;
          *(char *)P((int)pGVar6[1].workm.m[0] + 3) =
               *(char *)P((int)pGVar6[1].workm.m[0] + 3) +
               (char)(GStack_68.ph / 0xb) * (char)((u32)iVar7 >> 0x10);
        }
        iVar20 = iVar20 + 1;
        iVar7 = iVar20 * 0x10000;
      } while (iVar20 * 0x10000 >> 0x10 < 0xb);
      iVar7 = menu_800167AC(((short *)P(P(*(u32 *)0x80059928u))),0x1b);
      menu_80015758(iVar7,&GStack_68);
      menu_8001558C(iVar7);
      *(u32 *)0x80092560u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_68));
      psVar3 = ((short *)P(P(*(u32 *)0x80059928u)));
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092560u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092560u)))[1].coord.t[0] | 0x50000000;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092560u)))[1].coord.t + 1) = 0x19;
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80092560u)))[1].coord.t + 6) = 0xffb3;
      iVar7 = menu_800167AC(psVar3,0x1c);
      menu_80015758(iVar7,&GStack_68);
      menu_8001558C(iVar7);
      *(u32 *)0x80092564u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_68));
      psVar3 = ((short *)P(P(*(u32 *)0x80059928u)));
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092564u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092564u)))[1].coord.t[0] | 0x50000000;
      iVar7 = menu_800167AC(psVar3,0x1d);
      menu_80015758(iVar7,&GStack_68);
      menu_8001558C(iVar7);
      *(u32 *)0x80092568u /*=A()*/ = menu_80014CFC((u32 *)P(0x0),(u16 *)P(&GStack_68));
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092568u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80092568u)))[1].coord.t[0] | 0x50000000;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80092568u)))[1].coord.t + 1) = 0x8b;
      *(char *)P((*(int *)0x80059930u) + 0x77) =
           *(char *)P((*(int *)0x80059930u) + 0x58) + *(char *)P((*(int *)0x80059930u) + 0x72);
      *(u16 *)P((*(int *)0x80059930u) + 0x6c) = 0xffa6;
      *(u32 *)0x8009256Cu /*=A()*/ = menu_80014CFC(((u32 *)P(P(*(u32 *)0x80059938u))),(u16 *)P(0x0));
      if ((*(char *)0x8001005Eu) == '\x01') {
        *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t[2] >> 1) - 0x18;
        iVar7 = (u32)(u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[2][0] << 0x10;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[2][0] = (short)((iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1) + -0x18;
        cVar9 = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t[2];
        cVar4 = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[0][1] + '0';
      }
      else if ((*(char *)0x8001005Eu) == '\x02') {
        *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t[2] >> 1) - 0x10;
        iVar7 = (u32)(u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[2][0] << 0x10;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[2][0] = (short)((iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1) + -0x10;
        cVar9 = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t[2];
        cVar4 = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[0][1] + ' ';
      }
      else {
        *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t[2] >> 1) - 2;
        iVar7 = (u32)(u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[2][0] << 0x10;
        ((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[2][0] = (short)((iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1);
        cVar9 = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].coord.t[2];
        cVar4 = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[0][1] + '\x04';
      }
      *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x8009256Cu)))[1].workm.m[0] + 1) = cVar9 + cVar4;
      menu_800169F4(10,1);
      (*(u16 *)0x8005991Cu) = 0;
      (*(short *)0x8005991Eu) = 0;
      return 0;
    }
  } while( true );
}

/* PS1 0x8001F4F4 */
void menu_8001F4F4(char *param_1,short param_2,u16 param_3)
{
  GsOT *ot;
  int iVar1;
  int iVar2;
  iVar1 = strlen(param_1);
  ot = ((GsOT *)P(P(*(u32 *)0x80059810u)));
  while (iVar1 = iVar1 + -1, -1 < iVar1) {
    *(u32 *)0x80059810u /*=A()*/ = ot;
    if ((u8)param_1[iVar1] - 0x30 < 10) {
      iVar2 = (((u32 *)0x80092570u))[(u8)param_1[iVar1] - 0x30];
      *(short *)P(iVar2 + 0x6c) = param_2;
      *(u16 *)P(iVar2 + 0x6e) = param_3;
      GsSortSprite((GsSPRITE *)P(iVar2 + 0x68),ot,5);
    }
    param_2 = param_2 + -6;
    ot = ((GsOT *)P(P(*(u32 *)0x80059810u)));
  }
  *(u32 *)0x80059810u /*=A()*/ = ot;
  return;
}

/* PS1 0x8001F5A0 */
int * menu_8001F5A0(int *param_1)
{
  int iVar1;
  int iVar2;
  u8 *pbVar3;
  int iVar4;
  if (param_1 == (int *)P(0x0)) {
    menu_80013BE0(((char *)0x80011AA4u /* "NO MOTION DATA" */));
  }
  iVar4 = 0;
  if (0 < *param_1) {
    iVar1 = 0;
    do {
      pbVar3 = (u8 *)P(*(int *)P((int)param_1 + (iVar1 >> 0xe) + 4) + (int)param_1);
      *(u32 *)P((int)param_1 + (iVar1 >> 0xe) + 4) = A(pbVar3);
      if (*pbVar3 != 0) {
        iVar1 = 0;
        *(u32 *)P(pbVar3 + 8) = A(pbVar3 + *(int *)(pbVar3 + 8));
        if (*pbVar3 != 0) {
          iVar2 = 0;
          do {
            iVar1 = iVar1 + 1;
            *(u32 *)P(pbVar3 + (iVar2 >> 0xe) + 0xc) = A(pbVar3 + *(int *)(pbVar3 + (iVar2 >> 0xe) + 0xc));
            iVar2 = iVar1 * 0x10000;
          } while (iVar1 * 0x10000 >> 0x10 < (int)(u32)*pbVar3);
        }
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar4 * 0x10000;
    } while (iVar4 * 0x10000 >> 0x10 < *param_1);
  }
  *(u32 *)0x80059768u /*=A()*/ = param_1;
  return param_1;
}

/* PS1 0x8001F694 */
int menu_8001F694(short param_1)
{
  int iVar1;
  int in_a2 = 0;  /*CHECK register input*/
  if (((int *)P(P(*(u32 *)0x8005976Cu))) != (int *)P(0x0)) {
    in_a2 = 0;
    if (0 < (*((int *)P(P(*(u32 *)0x8005976Cu))))) {
      iVar1 = 0;
      do {
        iVar1 = *(int *)P((int)((int *)P(P(*(u32 *)0x8005976Cu))) + (iVar1 >> 0xe) + 4);
        in_a2 = in_a2 + 1;
        if (*(short *)P(iVar1 + 6) == param_1) {
          return iVar1;
        }
        iVar1 = in_a2 * 0x10000;
      } while (in_a2 * 0x10000 >> 0x10 < (*((int *)P(P(*(u32 *)0x8005976Cu)))));
    }
  }
  if (((int *)P(P(*(u32 *)0x80059770u))) != (int *)P(0x0)) {
    in_a2 = 0;
    if (0 < (*((int *)P(P(*(u32 *)0x80059770u))))) {
      iVar1 = 0;
      do {
        iVar1 = *(int *)P((int)((int *)P(P(*(u32 *)0x80059770u))) + (iVar1 >> 0xe) + 4);
        in_a2 = in_a2 + 1;
        if (*(short *)P(iVar1 + 6) == param_1) {
          return iVar1;
        }
        iVar1 = in_a2 * 0x10000;
      } while (in_a2 * 0x10000 >> 0x10 < (*((int *)P(P(*(u32 *)0x80059770u)))));
    }
  }
  if (((int *)P(P(*(u32 *)0x80059774u))) != (int *)P(0x0)) {
    in_a2 = 0;
    if (0 < (*((int *)P(P(*(u32 *)0x80059774u))))) {
      iVar1 = 0;
      do {
        iVar1 = *(int *)P((int)((int *)P(P(*(u32 *)0x80059774u))) + (iVar1 >> 0xe) + 4);
        in_a2 = in_a2 + 1;
        if (*(short *)P(iVar1 + 6) == param_1) {
          return iVar1;
        }
        iVar1 = in_a2 * 0x10000;
      } while (in_a2 * 0x10000 >> 0x10 < (*((int *)P(P(*(u32 *)0x80059774u)))));
    }
  }
  menu_80025CDC(((char *)0x80011AB4u /* "no-assign [%d]" */),(int)param_1,in_a2,((int *)P(P(*(u32 *)0x80059774u))));
  return 0;
}

/* PS1 0x8001F800 */
short * menu_8001F800(short *param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  iVar4 = 0;
  sVar1 = *param_1;
  while (sVar1 != -1) {
    iVar3 = (iVar4 << 0x10) >> 0xd;
    iVar2 = menu_8001F694(*(short *)P((int)param_1 + iVar3 + 2));
    iVar4 = iVar4 + 1;
    *(int *)P((int)param_1 + iVar3 + 4) = iVar2;
    sVar1 = *(short *)P((iVar4 * 0x10000 >> 0xd) + (int)param_1);
  }
  return param_1;
}

/* PS1 0x8001F890 */
u32 * menu_8001F890(u32 param_1,u32 param_2)
{
  u32 *puVar1;
  u32 *puVar2;
  puVar1 = menu_80013390(0x1c);
  *(u16 *)P(puVar1) = 0xffff;
  *(u16 *)P(puVar1 + 2) = 0xffff;
  *(u16 *)P(puVar1 + 1) = 0;
  *(u16 *)P((int)puVar1 + 2) = 0;
  *(u16 *)P((int)puVar1 + 10) = 0;
  if (param_1 == 0) {
    *(u16 *)P((int)puVar1 + 6) = 2;
  }
  else {
    *(u16 *)P((int)puVar1 + 6) = *(u16 *)P(param_1 + 100);
  }
  puVar1[4] = 0;
  puVar1[3] = param_1;
  puVar1[5] = param_2;
  puVar2 = menu_80013390((*(short *)P((int)puVar1 + 6) + 1) * 0x18);
  puVar1[6] = (u32)puVar2;
  return puVar1;
}

/* PS1 0x8001F930 */
void menu_8001F930(int param_1)
{
  if (param_1 != 0) {
    menu_800137BC(*(int *)P(param_1 + 0x18));
    menu_800137BC(param_1);
  }
  return;
}

/* PS1 0x8001F96C */
int menu_8001F96C(int param_1,short param_2)
{
  short sVar1;
  int iVar2;
  short *psVar3;
  psVar3 = ((short *)P(*(u32 *)P(param_1 + 0x14)));
  sVar1 = *psVar3;
  iVar2 = 0;
  while ((sVar1 != -1 && (*(short *)P(((iVar2 << 0x10) >> 0xd) + (int)psVar3) != param_2))) {
    sVar1 = *(short *)P(((iVar2 + 1) * 0x10000 >> 0xd) + (int)psVar3);
    iVar2 = iVar2 + 1;
  }
  return (int)*(short *)P((int)psVar3 + ((iVar2 << 0x10) >> 0xd) + 2);
}

/* PS1 0x8001F9E0 */
u32 menu_8001F9E0(short *param_1,short param_2)
{
  u8 bVar1;
  u32 uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  int iVar6;
  u16 uVar7;
  short *psVar8;
  int iVar9;
  int iVar10;
  uVar2 = 0xffffffff;
  if (param_2 != *param_1) {
    psVar8 = ((short *)P(*(u32 *)P(param_1 + 10)));
    sVar5 = *psVar8;
    iVar3 = 0;
    while ((sVar5 != param_2 && (*(short *)P(((iVar3 << 0x10) >> 0xd) + (int)psVar8) != -1))) {
      sVar5 = *(short *)P(((iVar3 + 1) * 0x10000 >> 0xd) + (int)psVar8);
      iVar3 = iVar3 + 1;
    }
    if (*(int *)P((int)psVar8 + ((iVar3 << 0x10) >> 0xd) + 4) == 0) {
      psVar8 = ((short *)0x8004EE6Cu);
      iVar3 = 0;
      sVar5 = (*(short *)0x8004EE6Cu);
      while ((sVar5 != param_2 && (*(short *)P((int)((short *)0x8004EE6Cu) + ((iVar3 << 0x10) >> 0xd)) != -1))
            ) {
        sVar5 = *(short *)P((int)((short *)0x8004EE6Cu) + ((iVar3 + 1) * 0x10000 >> 0xd));
        iVar3 = iVar3 + 1;
      }
      if (*(int *)P((int)((u32 *)0x8004EE70u) + ((iVar3 << 0x10) >> 0xd)) == 0) {
        return 0;
      }
    }
    iVar3 = *(int *)P((int)psVar8 + ((iVar3 << 0x10) >> 0xd) + 4);
    *param_1 = param_2;
    *(int *)P(param_1 + 8) = iVar3;
    bVar1 = *(u8 *)P(iVar3 + 1);
    param_1[1] = (u16)bVar1;
    if ((bVar1 & 0x80) != 0) {
      param_1[1] = bVar1 - 0x100;
    }
    param_1[2] = 0;
    uVar7 = *(u16 *)P(*(int *)P(param_1 + 6) + 100);
    if ((short)(u16)*((u8 *)P(*(u32 *)P(param_1 + 8))) < (short)*(u16 *)P(*(int *)P(param_1 + 6) + 100)) {
      uVar7 = (u16)*((u8 *)P(*(u32 *)P(param_1 + 8)));
    }
    param_1[3] = uVar7;
    menu_80020414((int)param_1);
    iVar9 = *(int *)P(param_1 + 6);
    iVar3 = 0;
    if (0 < *(short *)P(iVar9 + 100)) {
      iVar4 = 0;
      do {
        iVar10 = 0;
        iVar4 = *(int *)P((iVar4 >> 0xe) + *(int *)P(iVar9 + 0x68)) + 0x50;
        iVar9 = 0;
        do {
          psVar8 = (short *)P((iVar9 >> 0xf) + iVar4);
          sVar5 = *psVar8;
          iVar6 = (int)sVar5;
          iVar9 = iVar6;
          if (iVar6 < 0) {
            iVar9 = -iVar6;
          }
          if (0x800 < iVar9) {
            if (iVar6 < 0) {
              sVar5 = sVar5 + 0x1000;
            }
            else {
              sVar5 = sVar5 + -0x1000;
            }
            *psVar8 = sVar5;
          }
          psVar8 = (short *)P(((iVar10 << 0x10) >> 0xf) + iVar4);
          sVar5 = *psVar8;
          iVar9 = (int)sVar5;
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0xfff;
          }
          *psVar8 = sVar5 + (short)(iVar9 >> 0xc) * -0x1000;
          iVar10 = iVar10 + 1;
          iVar9 = iVar10 * 0x10000;
        } while (iVar10 * 0x10000 >> 0x10 < 3);
        iVar3 = iVar3 + 1;
        iVar9 = *(int *)P(param_1 + 6);
        iVar4 = iVar3 * 0x10000;
      } while (iVar3 * 0x10000 >> 0x10 < (int)*(short *)P(iVar9 + 100));
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* PS1 0x8001FC5C */
int menu_8001FC5C(int param_1,short param_2)
{
  short sVar1;
  u32 uVar2;
  if (*(short *)P(param_1 + 4) < 0) {
    return 0;
  }
  if (param_2 == 0) {
    sVar1 = *(short *)P(param_1 + 2) + 1;
    *(short *)P(param_1 + 2) = sVar1;
    if (sVar1 <= *(short *)P(*(int *)P(param_1 + 0x10) + 4)) goto LAB_8001fd04;
    sVar1 = *(short *)P(param_1 + 4);
    *(u16 *)P(param_1 + 2) = 0;
  }
  else {
    if (*(short *)P(param_1 + 2) < 0) {
      menu_8001FE70(param_1);
      goto LAB_8001fd04;
    }
    uVar2 = menu_8002024C(param_1);
    if ((uVar2 & 0xffff) != 0) goto LAB_8001fd04;
    sVar1 = *(short *)P(param_1 + 4);
  }
  *(short *)P(param_1 + 4) = sVar1 + 1;
LAB_8001fd04:
  return (int)*(short *)P(param_1 + 2);
}

/* PS1 0x8001FD1C */
u32 menu_8001FD1C(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  u32 *puVar4;
  int iVar5;
  iVar5 = *(int *)P(param_1 + 0x10);
  if ((*(u16 *)P(param_1 + 8) & 1) != 0) {
    iVar3 = *((int *)P(*(u32 *)P(*(int *)P(param_1 + 0xc) + 0x68)));
    *(int *)P(iVar3 + 0x18) = (int)*((short *)P(*(u32 *)P(iVar5 + 8)));
    *(int *)P(iVar3 + 0x20) = (int)*(short *)P(*(int *)P(iVar5 + 8) + 4);
    *(int *)P(iVar3 + 0x1c) =
         (int)*(short *)P(*(int *)P(param_1 + 0xc) + 0x56) * (int)*(short *)P(*(int *)P(iVar5 + 8) + 2)
         >> 0xc;
  }
  iVar3 = 0;
  if (0 < *(short *)P(param_1 + 6)) {
    do {
      if (((int)*(short *)P(param_1 + 8) >> ((int)(short)iVar3 & 0x1fU) & 1U) != 0) {
        iVar1 = (short)iVar3 * 4;
        iVar2 = iVar1 + iVar5;
        puVar4 = ((u32 *)P(*(u32 *)P(iVar1 + *(int *)P(*(int *)P(param_1 + 0xc) + 0x68))));
        *(u16 *)P(puVar4 + 0x14) = *((u16 *)P(*(u32 *)P(iVar2 + 0xc)));
        *(u16 *)P((int)puVar4 + 0x52) = *(u16 *)P(*(int *)P(iVar2 + 0xc) + 2);
        *(u16 *)P(puVar4 + 0x15) = *(u16 *)P(*(int *)P(iVar2 + 0xc) + 4);
        menu_80013F94(puVar4);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 * 0x10000 >> 0x10 < (int)*(short *)P(param_1 + 6));
  }
  *(u16 *)P(param_1 + 4) = 0xfffe;
  *(u16 *)P(param_1 + 2) = 0;
  return 0;
}

/* PS1 0x8001FE70 */
int menu_8001FE70(int param_1)
{
  u16 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  u32 *puVar6;
  int iVar7;
  uVar1 = *(u16 *)P(param_1 + 2);
  iVar7 = *(int *)P(param_1 + 0x10);
  *(u16 *)P(param_1 + 2) = uVar1 + 1;
  if ((*(u16 *)P(param_1 + 8) & 1) != 0) {
    puVar6 = (u32 *)P(*((u32 *)P(*(u32 *)P(*(int *)P(param_1 + 0xc) + 0x68))));
    iVar3 = (int)((u32)uVar1 * -0x10000) >> 0x10;
    iVar2 = (int)*((short *)P(*(u32 *)P(iVar7 + 8))) - puVar6[6];
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    puVar6[6] = puVar6[6] + iVar2 / iVar3;
    iVar2 = (int)*(short *)P(*(int *)P(iVar7 + 8) + 4) - puVar6[8];
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    puVar6[8] = puVar6[8] + iVar2 / iVar3;
    iVar2 = ((int)*(short *)P(*(int *)P(param_1 + 0xc) + 0x56) *
             (int)*(short *)P(*(int *)P(iVar7 + 8) + 2) >> 0xc) - puVar6[7];
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    puVar6[7] = puVar6[7] + iVar2 / iVar3;
    iVar2 = (int)*((short *)P(*(u32 *)P(iVar7 + 0xc))) - (int)*(short *)P(puVar6 + 0x14);
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    *(short *)P(puVar6 + 0x14) = *(short *)P(puVar6 + 0x14) + (short)(iVar2 / iVar3);
    iVar2 = (int)*(short *)P(*(int *)P(iVar7 + 0xc) + 2) - (int)*(short *)P((int)puVar6 + 0x52);
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    *(short *)P((int)puVar6 + 0x52) = *(short *)P((int)puVar6 + 0x52) + (short)(iVar2 / iVar3);
    iVar2 = (int)*(short *)P(*(int *)P(iVar7 + 0xc) + 4) - (int)*(short *)P(puVar6 + 0x15);
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    *(short *)P(puVar6 + 0x15) = *(short *)P(puVar6 + 0x15) + (short)(iVar2 / iVar3);
    menu_80013F94(puVar6);
  }
  iVar2 = 1;
  if (1 < *(short *)P(param_1 + 6)) {
    iVar3 = (int)((u32)uVar1 * -0x10000) >> 0x10;
    do {
      if (((int)*(short *)P(param_1 + 8) >> ((int)(short)iVar2 & 0x1fU) & 1U) != 0) {
        iVar4 = (short)iVar2 * 4;
        iVar5 = iVar4 + iVar7;
        puVar6 = ((u32 *)P(*(u32 *)P(iVar4 + *(int *)P(*(int *)P(param_1 + 0xc) + 0x68))));
        iVar4 = (int)*((short *)P(*(u32 *)P(iVar5 + 0xc))) - (int)*(short *)P(puVar6 + 0x14);
        if (iVar3 == 0) {
          trap(0x1c00);
        }
        if ((iVar3 == -1) && (iVar4 == -0x80000000)) {
          trap(0x1800);
        }
        *(short *)P(puVar6 + 0x14) = *(short *)P(puVar6 + 0x14) + (short)(iVar4 / iVar3);
        iVar4 = (int)*(short *)P(*(int *)P(iVar5 + 0xc) + 2) - (int)*(short *)P((int)puVar6 + 0x52);
        if (iVar3 == 0) {
          trap(0x1c00);
        }
        if ((iVar3 == -1) && (iVar4 == -0x80000000)) {
          trap(0x1800);
        }
        *(short *)P((int)puVar6 + 0x52) = *(short *)P((int)puVar6 + 0x52) + (short)(iVar4 / iVar3);
        iVar4 = (int)*(short *)P(*(int *)P(iVar5 + 0xc) + 4) - (int)*(short *)P(puVar6 + 0x15);
        if (iVar3 == 0) {
          trap(0x1c00);
        }
        if ((iVar3 == -1) && (iVar4 == -0x80000000)) {
          trap(0x1800);
        }
        *(short *)P(puVar6 + 0x15) = *(short *)P(puVar6 + 0x15) + (short)(iVar4 / iVar3);
        menu_80013F94(puVar6);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 * 0x10000 >> 0x10 < (int)*(short *)P(param_1 + 6));
  }
  return (int)*(short *)P(param_1 + 2);
}

