/* MAIN.EXE 0x80024000-0x80026000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80024574 */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80024574(void)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u16 uVar2;
  short *psVar3;
  u16 *puVar4;
  u16 uVar5;
  u16 uVar6;
  u32 uVar7;
  u8 *puVar8;
  int *piVar9;
  int iVar10;
  u32 uVar11;
  short sVar12;
  u16 uVar13;
  int iVar14;
  int a;
  u16 uVar15;
  int iVar16;
  short sVar17;
  int iVar18;
  uVar11 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0xc00) * 0x10000) >> 0x10;
  iVar14 = *(int *)P((*(int *)0x80095B4Cu) + 0x58);
  if (4 < uVar11) goto LAB_80025194;
                    /* WARNING: Switch is manually overridden */
  switch(uVar11) {
  case 0:
    if ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < 0) {
      puVar8 = func_8001C938();
      uVar6 = 0xb00;
      if (puVar8 == (u8 *)P(0x0)) goto LAB_8002517c;
      uVar5 = *(u16 *)P((*(int *)0x80095B58u) + 2);
      uVar11 = uVar5 & 0xc00;
      if ((uVar5 & 0x200) != 0) {
        uVar11 = uVar11 + 0x400;
      }
      uVar7 = *(u16 *)P(((u8 *)0x800848B8u) + (u32)(u8)puVar8[0xc] * 2) - uVar11;
      iVar18 = (int)(uVar7 * 0x10000) >> 0x10;
      if (iVar18 == 0) {
        *(u16 *)P((*(int *)0x80095B58u) + 2) = uVar5 + 0x800;
      }
      puVar4 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
      iVar16 = iVar18;
      if (iVar18 < 0) {
        iVar16 = -iVar18;
      }
      if ((0x800 < iVar16) && (uVar7 = iVar18 - 0x1000, iVar18 < 1)) {
        uVar7 = iVar18 + 0x1000;
      }
      iVar16 = (int)(short)uVar11 - (int)*(short *)P((*(int *)0x80095B58u) + 2);
      iVar18 = -(int)(short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1];
      if (iVar18 == 0) {
        trap(0x1c00);
      }
      if ((iVar18 == -1) && (iVar16 == -0x80000000)) {
        trap(0x1800);
      }
      *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + (short)(iVar16 / iVar18);
      sVar17 = (short)uVar7;
      *(short *)P(*(int *)P(*(int *)P(puVar4 + 8) + 0xc) + 2) = sVar17;
      iVar18 = *(int *)P(*(int *)P(puVar4 + 8) + 0x14);
      if ((uVar7 & 0x400) == 0) {
        *(u16 *)P(iVar18 + 2) = 0;
      }
      else {
        *(short *)P(iVar18 + 2) = -sVar17;
      }
      func_80028F94(FRAME_ARR(u16, 2, 0),sVar17,-300,0);
      puVar4 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
      *((u16 *)P(*(u32 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 8))) = FRAME_ARR(u16, 2, 0)[0];
      *(u16 *)P(*(int *)P(*(int *)P(puVar4 + 8) + 8) + 4) = FRAME(u16, 4);
    }
    else if (0 < (short)((u16 *)P(P(*(u32 *)0x80095B60u)))[2]) {
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xffff;
    }
    if ((*(short *)0x80095B50u) != 0) {
      if ((*(short *)0x80095B50u) == 0x12) {
        uVar5 = 0xb06;
LAB_800247e4:
        (*(short *)0x80095B66u) = 1;
        (*(u16 *)0x80095B64u) = uVar5;
      }
      else {
        if (0x12 < (*(short *)0x80095B50u)) {
          if ((*(short *)0x80095B50u) == 0x13) {
            uVar5 = 0xb08;
          }
          else {
            uVar5 = 0xb07;
            if ((*(short *)0x80095B50u) != 0x14) goto LAB_800247f0;
          }
          goto LAB_800247e4;
        }
        uVar5 = 0xb05;
        if ((*(short *)0x80095B50u) == 0x11) goto LAB_800247e4;
      }
LAB_800247f0:
      if ((int)((u32)(*(u16 *)0x80095B64u) << 0x10) >> 0x18 == 0xb) {
        bVar1 = (*(short *)0x800953B8u) != 0;
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
        if (bVar1) {
          iVar18 = 0;
          iVar14 = 0;
          do {
            iVar18 = iVar18 + 1;
            if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar14 >> 0xd)) == (*(int *)0x80095B4Cu)) goto LAB_80024ba8;
            iVar14 = iVar18 * 0x10000;
          } while (iVar18 * 0x10000 >> 0x10 < 5);
        }
LAB_80024b8c:
        func_80026A3C((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x80095B64u),(*(short *)0x80095B66u));
        (*(short *)0x80095B66u) = -1;
LAB_80024ba8:
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[1] = 0xfffb;
        goto LAB_80025194;
      }
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0xffff) goto LAB_80025194;
    uVar11 = (int)((u32)(*(u16 *)0x80095B52u) << 0x10) >> 0x10;
    if ((uVar11 & 0xf000) != 0) {
      sVar17 = 0;
      if (((int)((u32)(*(u16 *)0x80095B52u) << 0x10) >> 0x1c & 1U) == 0) {
        sVar12 = 1;
        do {
          sVar17 = sVar12;
          sVar12 = sVar17 + 1;
        } while (((int)uVar11 >> ((int)sVar17 + 0xcU & 0x1f) & 1U) == 0);
      }
      uVar11 = (u32)(short)(*(u16 *)P(*((int *)P(*(u32 *)P(iVar14 + 0x68))) + 0x52) >> 10 & 3);
      if (uVar11 != ((int)sVar17 + 2U & 3)) {
        sVar12 = 0xc02;
        if (uVar11 == ((int)sVar17 + 1U & 3)) {
          sVar12 = 0xc01;
        }
        func_8001AC34((short *)P((u16 *)P(P(*(u32 *)0x80095B60u))),sVar12);
        psVar3 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
        *(u16 *)P((*(int *)0x80095B4Cu) + 2) = 0xc;
        psVar3[2] = 0;
        *psVar3 = 0;
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0xfffe;
        *(u16 *)P(*((int *)P(*(u32 *)P(iVar14 + 0x68))) + 0x50) = 0xff97;
        Coord_ApplyRotation((u32 *)P(*((u32 *)P(*(u32 *)P(iVar14 + 0x68)))));
      }
      goto LAB_80025194;
    }
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x10) == 0) goto LAB_80025194;
    uVar5 = *(u16 *)P(*((int *)P(*(u32 *)P(iVar14 + 0x68))) + 0x52) >> 10 & 3;
    uVar15 = 0;
    if ((*(u32 *)0x80088048u) == 7) {
      uVar13 = 2;
LAB_80024a24:
      if (uVar5 == uVar13) {
        uVar15 = 0xc04;
      }
    }
    else if ((*(u32 *)0x80088048u) < 8) {
      uVar13 = 2;
      if ((*(u32 *)0x80088048u) == 6) goto LAB_80024a10;
    }
    else if ((*(u32 *)0x80088048u) == 9) {
      uVar13 = 3;
LAB_80024a10:
      if (uVar5 == uVar13) {
        uVar15 = 0xc03;
      }
    }
    else {
      uVar13 = 1;
      if ((*(u32 *)0x80088048u) == 10) goto LAB_80024a24;
    }
    (*(u32 *)0x80095B48u) = (u32)(*(short *)0x800957CAu);
    if ((int)(*(u32 *)0x80095B48u) < 6) {
      if (((int)(*(u32 *)0x80095B48u) < 4) && ((*(u32 *)0x80095B48u) != 2)) {
        uVar15 = 0;
      }
    }
    else if ((*(u32 *)0x80095B48u) != 7) {
      uVar15 = 0;
    }
    if (uVar15 == 0) {
      func_8004ED58(((int *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x38))),0xc);
    }
    else {
      (*(short *)0x80095B66u) = 1;
      (*(u16 *)0x80095B64u) = uVar15;
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0xfffe;
    }
    goto LAB_80025194;
  case 3:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
      return;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
      return;
    }
    bVar1 = (*(u16 *)0x80095B64u) != 0xc03;
    sVar17 = *(short *)P(*((int *)P(*(u32 *)P(iVar14 + 0x68))) + 0x52) + *(short *)P((*(int *)0x80095B58u) + 2);
    if (bVar1) {
      uVar5 = sVar17 - 0x400;
    }
    else {
      uVar5 = sVar17 + 0x400;
    }
    FRAME(int, 12) = (*(int *)0x80095B4Cu);
    FRAME(u32, 8) = (*(u32 *)0x80095B48u);
    *(char *)P((*(int *)0x80095B4Cu) + (*(u32 *)0x80095B48u) + 0xb4) =
         *(char *)P((*(int *)0x80095B4Cu) + (*(u32 *)0x80095B48u) + 0xb4) + -1;
    iVar16 = (int)(short)(u16)bVar1;
    piVar9 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(iVar16 * 4 + *(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) +
                                  0x34))),0,0,0));
    iVar18 = (int)(short)(uVar5 & 0xf00);
    iVar14 = rsin(iVar18);
    *piVar9 = *piVar9 - (iVar14 * 500 >> 0xc);
    iVar14 = rcos(iVar18);
    FRAME(int, 16) = *piVar9;
    piVar9[2] = piVar9[2] - (iVar14 * 500 >> 0xc);
    FRAME(int, 20) = piVar9[1];
    FRAME(int, 24) = piVar9[2];
    if (iVar16 == 0) {
      iVar18 = iVar18 + 0x200;
    }
    else {
      iVar18 = iVar18 + -0x200;
    }
    iVar14 = 0;
    if (FRAME(u32, 8) == 2) {
      do {
        iVar16 = rand();
        iVar18 = iVar18 + -10 + iVar16 % 0x14;
        a = iVar18 * 0x10000 >> 0x10;
        iVar16 = rsin(a);
        iVar10 = rand();
        FRAME(int, 32) = iVar16 * (-0x1e - iVar10 % 200) >> 0xc;
        FRAME(int, 36) = rand();
        FRAME(int, 36) = (FRAME(int, 36) / 0x1e) * 0x1e - FRAME(int, 36);
        iVar16 = rcos(a);
        iVar10 = rand();
        FRAME(int, 40) = iVar16 * (-0x1e - iVar10 % 200) >> 0xc;
        func_8003EAF8(&FRAME(u32, 8));
        iVar14 = iVar14 + 1;
      } while (iVar14 * 0x10000 >> 0x10 < 5);
    }
    else {
      iVar14 = rsin((int)(short)iVar18);
      FRAME(int, 32) = iVar14 * -0x78 >> 0xc;
      FRAME(int, 36) = 0;
      iVar14 = rcos((int)(short)iVar18);
      FRAME(int, 40) = iVar14 * -0x78 >> 0xc;
      if (FRAME(u32, 8) == 5) {
        func_8003F8C4(&FRAME(u32, 8));
      }
      else if (FRAME(u32, 8) < 6) {
        if (FRAME(u32, 8) == 4) {
          func_80044AFC(&FRAME(u32, 8));
        }
      }
      else if (FRAME(u32, 8) == 7) {
        func_80040F8C(&FRAME(u32, 8));
      }
    }
    uVar6 = 0xc00;
LAB_8002517c:
    (*(short *)0x80095B66u) = 1;
    (*(u16 *)0x80095B64u) = uVar6;
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
    return;
  }
  if ((*(short *)0x80095B50u) != 0) {
    if ((*(short *)0x80095B50u) == 0x12) {
      uVar5 = 0xb06;
LAB_80024b10:
      (*(short *)0x80095B66u) = 1;
      (*(u16 *)0x80095B64u) = uVar5;
    }
    else {
      if (0x12 < (*(short *)0x80095B50u)) {
        if ((*(short *)0x80095B50u) == 0x13) {
          uVar5 = 0xb08;
        }
        else {
          uVar5 = 0xb07;
          if ((*(short *)0x80095B50u) != 0x14) goto LAB_80024b1c;
        }
        goto LAB_80024b10;
      }
      uVar5 = 0xb05;
      if ((*(short *)0x80095B50u) == 0x11) goto LAB_80024b10;
    }
LAB_80024b1c:
    if ((int)((u32)(*(u16 *)0x80095B64u) << 0x10) >> 0x18 == 0xb) {
      bVar1 = (*(short *)0x800953B8u) != 0;
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
      if (bVar1) {
        iVar18 = 0;
        iVar14 = 0;
        do {
          iVar18 = iVar18 + 1;
          if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar14 >> 0xd)) == (*(int *)0x80095B4Cu)) goto LAB_80024ba8;
          iVar14 = iVar18 * 0x10000;
        } while (iVar18 * 0x10000 >> 0x10 < 5);
      }
      goto LAB_80024b8c;
    }
  }
  if ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < 0) goto LAB_80025194;
  uVar11 = (int)((u32)(*(u16 *)0x80095B52u) << 0x10) >> 0x10;
  if ((uVar11 & 0xf000) == 0) {
    (*(u16 *)0x80095B64u) = 0xc00;
    (*(short *)0x80095B66u) = 1;
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
    goto LAB_80025194;
  }
  uVar15 = *(u16 *)P(*((int *)P(*(u32 *)P(iVar14 + 0x68))) + 0x52) >> 10 & 3;
  uVar5 = 0;
  if (((int)((u32)(*(u16 *)0x80095B52u) << 0x10) >> 0x1c & 1U) == 0) {
    uVar13 = 1;
    do {
      uVar5 = uVar13;
      uVar13 = uVar5 + 1;
    } while (((int)uVar11 >> ((int)(short)uVar5 + 0xcU & 0x1f) & 1U) == 0);
  }
  if ((int)(short)uVar15 == ((int)(short)uVar5 + 2U & 3)) goto LAB_80025194;
  uVar13 = 0xc02;
  if ((int)(short)uVar15 == ((int)(short)uVar5 + 1U & 3)) {
    uVar13 = 0xc01;
  }
  if ((*(u16 *)0x80095B64u) != uVar13) {
    func_8001AC34((short *)P((u16 *)P(P(*(u32 *)0x80095B60u))),uVar13);
  }
  sVar17 = 0x1e;
  if (((*(u16 *)0x80095B52u) & 0x1000) == 0) {
    sVar17 = -0x1e;
    if (((*(u16 *)0x80095B52u) & 0x4000) != 0) {
      uVar13 = 0;
      goto LAB_80024cf4;
    }
    sVar17 = 0;
    if (((*(u16 *)0x80095B52u) & 0x8000) != 0) {
      uVar13 = 0x1e;
      goto LAB_80024cf4;
    }
    uVar13 = 0xffe2;
    if (((*(u16 *)0x80095B52u) & 0x2000) != 0) goto LAB_80024cf4;
  }
  else {
    uVar13 = 0;
LAB_80024cf4:
    func_80028E60((*(int *)0x80095B4Cu),sVar17,uVar13);
  }
  psVar3 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
  piVar9 = ((int *)P(P(*(u32 *)0x80095B54u)));
  uVar13 = *(u16 *)P(*((int *)P(*(u32 *)P(iVar14 + 0x68))) + 0x52);
  uVar2 = *(u16 *)P((*(int *)0x80095B58u) + 2);
  (*((int *)P(P(*(u32 *)0x80095B54u)))) = (*((int *)P(P(*(u32 *)0x80095B54u)))) + (int)*D_80095B5C;
  piVar9[2] = piVar9[2] + (int)psVar3[2];
  puVar8 = func_8001C938();
  psVar3 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
  piVar9 = ((int *)P(P(*(u32 *)0x80095B54u)));
  if (((u32)uVar13 + (u32)uVar2 & 0xfff) !=
      (int)*(short *)P(((u8 *)0x800848B8u) + (u32)(u8)puVar8[0xc] * 2)) {
    if (uVar15 == uVar5) {
      (*(u16 *)0x80095B52u) = 0;
    }
    else {
      (*((int *)P(P(*(u32 *)0x80095B54u)))) = (*((int *)P(P(*(u32 *)0x80095B54u)))) - (int)*D_80095B5C;
      puVar4 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
      piVar9[2] = piVar9[2] - (int)psVar3[2];
      func_8001AC34((short *)P(puVar4),0xc00);
      puVar4 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xffff;
      puVar4[4] = 0x7fff;
    }
  }
  puVar4 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
  psVar3 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
  ((short *)P(P(*(u32 *)0x80095B5Cu)))[2] = 0;
  *psVar3 = 0;
  if (puVar4[1] == 1) {
    func_8004EFE4((*(int *)0x80095B4Cu),0x11);
  }
LAB_80025194:
  if (((*(u16 *)0x80095B52u) & 0x20) == 0) {
    bVar1 = (*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu);
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
    if (bVar1) {
      func_80030D0C(0);
    }
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
      (*(u16 *)0x80095B64u) = 0;
    }
    else {
      (*(u16 *)0x80095B64u) = 0x501;
    }
    (*(short *)0x80095B66u) = 1;
  }
  return;
}

/* PS1 0x80025224 */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80025224(void)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u32 *puVar2;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  if ((*((short *)P(P(*(u32 *)0x80095B60u)))) == 0xe00) {
    if ((*(int *)0x80095B4Cu) != (*(int *)0x8009590Cu)) {
      if (((short *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
        return;
      }
      if (((short *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
        return;
      }
      (*(u16 *)0x80095B64u) = 0xe01;
      (*(u16 *)0x80095B66u) = 1;
    }
    if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((short *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      ((short *)P(P(*(u32 *)0x80095B60u)))[2] = -1;
    }
    if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      FRAME(int, 0) = 1;
      FRAME(int, 4) = (*(int *)0x80095B4Cu);
      puVar2 = (u32 *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 8))),
                            0,0,0));
      FRAME(u32, 8) = *puVar2;
      FRAME(u32, 12) = puVar2[1];
      FRAME(u32, 16) = puVar2[2];
      FRAME(u32, 36) = FRAME(u32, 20);
      FRAME(u32, 24) = FRAME(u32, 8);
      FRAME(u32, 28) = FRAME(u32, 12);
      FRAME(u32, 32) = FRAME(u32, 16);
      func_80047EFC(&FRAME(int, 0));
      func_8004EFE4((*(int *)0x80095B4Cu),0x1e);
    }
    else {
      bVar1 = func_80049768(1,(*(int *)0x80095B4Cu));
      if (CONCAT31(extraout_var,bVar1) == 0) {
        (*(u16 *)0x80095B64u) = 0xe01;
        (*(u16 *)0x80095B66u) = 1;
        func_8004EFE4((*(int *)0x80095B4Cu),0x1f);
      }
      else if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0xe0) != 0) {
        func_80049768(0,0);
        if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
          func_80030D0C(0);
        }
        if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
          (*(u16 *)0x80095B64u) = 0;
          (*(u16 *)0x80095B66u) = 1;
        }
        else {
          (*(u16 *)0x80095B64u) = 0x501;
          (*(u16 *)0x80095B66u) = 1;
        }
      }
    }
  }
  else if ((*((short *)P(P(*(u32 *)0x80095B60u)))) == 0xe01) {
    if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) && ((*(int *)0x80095B4Cu) != (*(int *)0x8009590Cu))) {
      func_800469F4((*(int *)0x80095B4Cu),1);
    }
    if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((short *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
        func_80030D0C(0);
      }
      if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
        (*(u16 *)0x80095B64u) = 0;
      }
      else {
        (*(u16 *)0x80095B64u) = 0x501;
      }
      (*(u16 *)0x80095B66u) = 1;
    }
  }
  return;
}

/* PS1 0x800254C8 */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800254C8(void)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u32 *puVar2;
  u32 uVar3;
  int iVar4;
  short sVar5;
  uVar3 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0xf00) * 0x10000) >> 0x10;
  bVar1 = false;
  if (uVar3 < 6) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar3) {
    case 0:
      bVar1 = false;
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 10) goto LAB_800255fc;
      bVar1 = true;
      FRAME(int, 0) = 2;
      break;
    case 2:
      bVar1 = false;
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 5) goto LAB_800255fc;
      sVar5 = 4;
      if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
        sVar5 = (*(short *)0x800957CAu);
      }
      iVar4 = (int)sVar5;
      if ((iVar4 != 4) && (bVar1 = false, iVar4 != 5)) goto LAB_800255fc;
      bVar1 = true;
      FRAME(int, 0) = iVar4;
      break;
    case 3:
      bVar1 = false;
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 5) goto LAB_800255fc;
      bVar1 = true;
      FRAME(int, 0) = 6;
      break;
    case 4:
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
        return;
      }
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
        return;
      }
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xffff;
      return;
    }
  }
LAB_800255fc:
  if (bVar1) {
    FRAME(int, 4) = (*(int *)0x80095B4Cu);
    puVar2 = (u32 *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 8))),0,
                          0,0));
    FRAME(u32, 8) = *puVar2;
    FRAME(u32, 12) = puVar2[1];
    FRAME(u32, 16) = puVar2[2];
    FRAME(u32, 36) = FRAME(u32, 20);
    FRAME(u32, 24) = FRAME(u32, 8);
    FRAME(u32, 28) = FRAME(u32, 12);
    FRAME(u32, 32) = FRAME(u32, 16);
    func_80047EFC(&FRAME(int, 0));
  }
  if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
    if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
      func_80030D0C(0);
    }
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
      (*(u16 *)0x80095B64u) = 0;
    }
    else {
      (*(u16 *)0x80095B64u) = 0x501;
    }
    (*(u16 *)0x80095B66u) = 1;
  }
  return;
}

/* PS1 0x80025704 */
void func_80025704(void)
{
  short *psVar1;
  u32 *puVar2;
  u16 uVar3;
  int bVar4;
  int bVar5;
  short *psVar6;
  u16 *puVar7;
  u16 uVar8;
  short sVar9;
  int iVar10;
  u32 uVar11;
  int iVar12;
  int iVar13;
  puVar7 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
  iVar13 = (*(int *)0x80095B4Cu);
  uVar11 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0x1005) * 0x10000) >> 0x10;
  bVar5 = false;
  bVar4 = bVar5;
  if (7 < uVar11) {
    sVar9 = (*((short *)P(P(*(u32 *)0x80095B5Cu))));
    if (sVar9 != 0) {
      if (sVar9 < 1) {
        sVar9 = sVar9 + 4;
      }
      else {
        sVar9 = sVar9 + -4;
      }
      (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = sVar9;
    }
    sVar9 = ((short *)P(P(*(u32 *)0x80095B5Cu)))[2];
    if (sVar9 != 0) {
      if (sVar9 < 1) {
        sVar9 = sVar9 + 4;
      }
      else {
        sVar9 = sVar9 + -4;
      }
      ((short *)P(P(*(u32 *)0x80095B5Cu)))[2] = sVar9;
    }
    iVar13 = (*(int *)0x80095B4Cu);
    bVar4 = false;
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) goto LAB_80025cac;
    bVar4 = bVar5;
    if (((((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0) && (bVar4 = true, *(short *)P((*(int *)0x80095B4Cu) + 0x8e) == 0x2a)) &&
       (*(int *)P((*(int *)0x80095B4Cu) + 0xa0) != 0)) {
      puVar2 = (u32 *)P((*(int *)0x80095B4Cu) + 0xa0);
      *(u32 *)P((*(int *)0x80095B4Cu) + 0x9c) = *(u32 *)P((*(int *)0x80095B4Cu) + 0x94);
      *(u32 *)P(iVar13 + 0x94) = *puVar2;
      *(u32 *)P(iVar13 + 0xa0) = 0;
      func_8004EFE4(iVar13,1);
    }
    goto LAB_80025ca8;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar11) {
  case 0:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      iVar13 = *(int *)P((*(int *)0x80095B4Cu) + 0x58);
      sVar9 = *(short *)P(iVar13 + 100) + -1;
      if (0xc < *(short *)P(iVar13 + 100)) {
        sVar9 = 0xc;
      }
      iVar12 = 7;
      if (6 < sVar9) {
        do {
          iVar10 = iVar12 << 0x10;
          iVar12 = iVar12 + 1;
          iVar10 = *(int *)P((iVar10 >> 0xe) + *(int *)P(iVar13 + 0x68));
          *(u16 *)P(iVar10 + 0x5a) = *(u16 *)P(iVar10 + 0x5a) & 0xfffe;
        } while (iVar12 * 0x10000 >> 0x10 <= (int)sVar9);
      }
      *(u16 *)P(*((int *)P(*(u32 *)P(iVar13 + 0x68))) + 0x5a) =
           *(u16 *)P(*((int *)P(*(u32 *)P(iVar13 + 0x68))) + 0x5a) & 0xfffe;
    }
    else if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xffff;
    }
    else {
      ((short *)P(P(*(u32 *)0x80095B5Cu)))[1] = (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] - *(short *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 4)) * 6;
    }
    uVar8 = 0x1007;
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x800) != 0) goto LAB_800259cc;
    iVar13 = *(int *)P((*(int *)0x80095B4Cu) + 0x24);
    uVar8 = 0x1007;
joined_r0x800259c4:
    if (iVar13 < 0) goto LAB_800259cc;
    goto LAB_800259d4;
  case 1:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      iVar13 = *(int *)P((*(int *)0x80095B4Cu) + 0x58);
      sVar9 = *(short *)P(iVar13 + 100) + -1;
      if (0xc < *(short *)P(iVar13 + 100)) {
        sVar9 = 0xc;
      }
      iVar12 = 7;
      if (6 < sVar9) {
        do {
          iVar10 = iVar12 << 0x10;
          iVar12 = iVar12 + 1;
          iVar10 = *(int *)P((iVar10 >> 0xe) + *(int *)P(iVar13 + 0x68));
          *(u16 *)P(iVar10 + 0x5a) = *(u16 *)P(iVar10 + 0x5a) & 0xfffe;
        } while (iVar12 * 0x10000 >> 0x10 <= (int)sVar9);
      }
      *(u16 *)P(*((int *)P(*(u32 *)P(iVar13 + 0x68))) + 0x5a) =
           *(u16 *)P(*((int *)P(*(u32 *)P(iVar13 + 0x68))) + 0x5a) & 0xfffe;
    }
    else if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xffff;
    }
    else {
      ((short *)P(P(*(u32 *)0x80095B5Cu)))[1] = (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] - *(short *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 4)) * 6;
    }
    uVar8 = 0x1008;
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x800) == 0) {
      iVar13 = *(int *)P((*(int *)0x80095B4Cu) + 0x24);
      uVar8 = 0x1008;
      goto joined_r0x800259c4;
    }
LAB_800259cc:
    (*(u16 *)0x80095B66u) = 0;
    (*(u16 *)0x80095B64u) = uVar8;
LAB_800259d4:
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] & 4) != 0) {
      func_80032814(((int *)P(P(*(u32 *)0x80095B54u))),1,0x3c);
      bVar4 = false;
      goto LAB_80025cac;
    }
    break;
  default:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x1d);
      func_80033214(((int *)P(P(*(u32 *)0x80095B54u))),500,0x1e,0x1e);
      if ((*(int *)0x8009590Cu) == (*(int *)0x80095B4Cu)) {
        func_8001AA94(0,0xff,0,0x1e);
      }
    }
    psVar6 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (uVar8 = 0x1009, ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) goto LAB_80025b98;
    psVar1 = ((short *)P(P(*(u32 *)0x80095B5Cu))) + 2;
    (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = (*((short *)P(P(*(u32 *)0x80095B5Cu)))) - ((*((short *)P(P(*(u32 *)0x80095B5Cu)))) >> 2);
    psVar6[2] = *psVar1 - (*psVar1 >> 2);
    break;
  case 4:
    if (*(short *)P((*(int *)0x80095B4Cu) + 8) == 0) {
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0;
      puVar7[1] = 0;
      func_8001BB5C((int)puVar7,1);
      iVar12 = (*(int *)0x80095B4Cu);
      iVar13 = (*(int *)0x8009590Cu);
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xfffe;
      *(u16 *)P(iVar12 + 2) = 0x11;
      psVar6 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
      *(u16 *)P(iVar12 + 4) = *(u16 *)P(iVar12 + 4) & 0xffef;
      psVar6[2] = 0;
      psVar6[1] = 0;
      *psVar6 = 0;
      if (iVar12 == iVar13) {
        return;
      }
      func_80019BAC(*((int *)P(*(u32 *)P(*(int *)P(iVar12 + 0x58) + 0x68))));
      func_80049394((*(int *)0x80095B4Cu));
      return;
    }
    uVar3 = ((u16 *)P(P(*(u32 *)0x80095B60u)))[2];
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = uVar3 - 1;
    bVar4 = false;
    if ((int)*(short *)P(iVar13 + 8) - (int)*(short *)P(iVar13 + 10) < (int)(short)(uVar3 - 1))
    goto LAB_80025cac;
    uVar8 = 0x100c;
LAB_80025b98:
    (*(u16 *)0x80095B66u) = 1;
    bVar4 = false;
    (*(u16 *)0x80095B64u) = uVar8;
    goto LAB_80025cac;
  case 5:
    bVar4 = false;
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) || (bVar4 = false, ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0)) goto LAB_80025cac;
    bVar4 = true;
  }
LAB_80025ca8:
LAB_80025cac:
  if (bVar4) {
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
      (*(u16 *)0x80095B64u) = 0x80e;
      (*(u16 *)0x80095B66u) = 1;
    }
    else {
      (*(u16 *)0x80095B64u) = 0x501;
      (*(u16 *)0x80095B66u) = 1;
      *(u16 *)P((*(int *)0x80095B4Cu) + 4) = *(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0xfffc | 2;
    }
  }
  return;
}

/* PS1 0x80025D10 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 9 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80025D10(void)
{
  u8 __frame[104] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u16 *puVar2;
  u16 *puVar3;
  short *psVar4;
  short sVar5;
  u16 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  u32 uVar10;
  s32 *plVar11;
  short sVar12;
  int *piVar13;
  u32 uVar14;
  u16 *puVar15;
  u8 *puVar16;
  u32 *puVar17;
  GsCOORDINATE2 *base;
  int iVar18;
  int iVar19;
  u16 unaff_s6 = 0;  /*CHECK a register the caller left: 0 assumed*/
  u16 unaff_s7 = 0;  /*CHECK a register the caller left: 0 assumed*/
  iVar18 = *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c);
  piVar13 = ((int *)P(*(u32 *)P(iVar18 + 0x68)));
  uVar6 = 0xffff;
  iVar19 = 0;
  if ((*(short *)P(*piVar13 + 0x58) < 0) && (((short *)P(P(*(u32 *)0x80095B60u)))[2] < 0)) {
    return;
  }
  iVar7 = *(u16 *)P(iVar18 + 100) - 1;
  sVar5 = (short)iVar7;
  iVar8 = iVar7 * 0x10000 >> 0x10;
  if (iVar8 < 1) {
LAB_80025e18:
    sVar5 = (short)iVar7;
    iVar7 = iVar7 << 0x10;
  }
  else {
    iVar7 = iVar7 * 0x10000;
    if ((*(u16 *)P(piVar13[iVar8] + 0x5a) & 2) == 0) {
      iVar7 = *(u16 *)P(iVar18 + 100) - 2;
      iVar8 = iVar7 * 0x10000 >> 0x10;
      if (0 < iVar8) {
        piVar13 = piVar13 + iVar8;
        while ((iVar8 = iVar7 + -1, (*(u16 *)P(*piVar13 + 0x5a) & 2) == 0 &&
               (iVar9 = iVar8 * 0x10000 >> 0x10, iVar7 = iVar8, 0 < iVar9))) {
          piVar13 = (int *)P(iVar9 * 4 + *(int *)P(iVar18 + 0x68));
        }
      }
      goto LAB_80025e18;
    }
  }
  if (iVar7 >> 0x10 != 0) {
    puVar17 = ((u32 *)P(*(u32 *)P((iVar7 >> 0x10) * 4 + *(int *)P(iVar18 + 0x68))));
    iVar7 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),puVar17[6],puVar17[7],puVar17[8],2);
    if ((iVar7 < 1) || (iVar7 == -0x80000000)) {
      func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),FRAME_ARR(int, 3, 24),puVar17 + 6,(int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[6],1);
      if ((*(short *)P(((u8 *)0x800848D8u) + (u32)FRAME(u8, 38) * 4) == 0) &&
         (*(short *)P(((u8 *)0x800848DAu) + (u32)FRAME(u8, 38) * 4) == 0)) {
        sVar12 = (short)(((int)((u32)*(u16 *)P(puVar17 + 0x18) << 0x10) >> 0x10) -
                         ((int)((u32)*(u16 *)P(puVar17 + 0x18) << 0x10) >> 0x1f) >> 1);
        *(short *)P(puVar17 + 0x17) =
             (short)(((int)((u32)*(u16 *)P(puVar17 + 0x17) << 0x10) >> 0x10) -
                     ((int)((u32)*(u16 *)P(puVar17 + 0x17) << 0x10) >> 0x1f) >> 1);
      }
      else {
        *(short *)P(puVar17 + 0x17) = *(short *)P(((u8 *)0x800848D8u) + (u32)FRAME(u8, 38) * 4) * -0x32;
        sVar12 = *(short *)P(((u8 *)0x800848DAu) + (u32)FRAME(u8, 38) * 4) * -0x32;
      }
      *(short *)P(puVar17 + 0x18) = sVar12;
      iVar7 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),puVar17[6],puVar17[7],puVar17[8],1);
      puVar17[7] = iVar7;
      sVar12 = (short)(-(int)*(short *)P((int)puVar17 + 0x5e) / 2);
      *(short *)P((int)puVar17 + 0x5e) = sVar12;
      iVar7 = (int)sVar12;
      if (iVar7 < 0) {
        iVar7 = -iVar7;
      }
      if (iVar7 < 0x14) {
        *(u16 *)P((int)puVar17 + 0x5a) = *(u16 *)P((int)puVar17 + 0x5a) & 0xfffd;
      }
      func_80032814(puVar17 + 6,1,0x1e);
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x1b);
    }
    else {
      *(short *)P((int)puVar17 + 0x5e) = *(short *)P((int)puVar17 + 0x5e) + 0x14;
    }
    sVar12 = *(short *)P((int)puVar17 + 0x5e);
    puVar17[6] = puVar17[6] + (int)*(short *)P(puVar17 + 0x17);
    puVar17[7] = puVar17[7] + (int)sVar12;
    puVar17[8] = puVar17[8] + (int)*(short *)P(puVar17 + 0x18);
    if (sVar5 == 2) {
      if (sVar12 < 0) {
        sVar12 = -sVar12;
      }
      *(short *)P(puVar17 + 0x14) = *(short *)P(puVar17 + 0x14) + sVar12;
    }
    Coord_ApplyRotation(puVar17);
  }
  if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) {
    if (((short *)P(P(*(u32 *)0x80095B60u)))[2] != 0) {
      ((short *)P(P(*(u32 *)0x80095B60u)))[2] = -1;
      goto LAB_8002607c;
    }
  }
  else {
LAB_8002607c:
    psVar4 = ((short *)P(P(*(u32 *)0x80095B60u)));
    if ((((short *)P(P(*(u32 *)0x80095B60u)))[2] < 0) && (((u16 *)P(P(*(u32 *)0x80095B5Cu)))[1] == 0)) {
      sVar5 = *(short *)P(*(int *)P(((short *)P(P(*(u32 *)0x80095B60u))) + 8) + 4);
      ((short *)P(P(*(u32 *)0x80095B60u)))[2] = 0;
      psVar4[1] = sVar5;
      func_8001BB5C((int)psVar4,1);
      ((short *)P(P(*(u32 *)0x80095B60u)))[2] = -1;
      if ((*(short *)0x80095B64u) == 0x1108) {
        uVar6 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] | 0x10;
      }
      else {
        uVar6 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0xffef;
      }
      ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] = uVar6;
      puVar3 = ((u16 *)P(P(*(u32 *)0x80095B5Cu)));
      puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      puVar15 = ((u16 *)P(P(*(u32 *)0x8009590Cu)));
      ((u16 *)P(P(*(u32 *)0x80095B5Cu)))[2] = 0;
      *puVar3 = 0;
      if ((puVar2 != puVar15) &&
         (func_80019BAC(*((int *)P(*(u32 *)P(iVar18 + 0x68)))), ((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) != 0x80)) {
        func_80049394((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))));
      }
      if (0x1108 < (*((short *)P(P(*(u32 *)0x80095B60u))))) {
        (*(u16 *)0x80095668u) = 0;
        (*(u8 *)0x80088051u) = 1;
      }
      iVar19 = *(u16 *)P(iVar18 + 100) - 1;
      if (iVar19 * 0x10000 < 1) {
        return;
      }
      do {
        puVar17 = ((u32 *)P(*(u32 *)P((iVar19 * 0x10000 >> 0xe) + *(int *)P(iVar18 + 0x68))));
        iVar19 = iVar19 + -1;
        if ((*(u16 *)P((int)puVar17 + 0x5a) & 2) != 0) {
          iVar18 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),puVar17[6],puVar17[7] + -100,puVar17[8],0);
          puVar17[7] = iVar18;
          *(u16 *)P((int)puVar17 + 0x5a) = *(u16 *)P((int)puVar17 + 0x5a) & 0xfffd;
          Coord_ApplyRotation(puVar17);
          return;
        }
      } while (0 < iVar19 * 0x10000);
      return;
    }
  }
  psVar4 = ((short *)P(P(*(u32 *)0x80095B60u)));
  if ((0x1108 < (*((short *)P(P(*(u32 *)0x80095B60u))))) && (((int *)P(P(*(u32 *)0x80095B54u)))[1] != *(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x8009590Cu))) + 0x1c) + 4)))
  {
    ((int *)P(P(*(u32 *)0x80095B54u)))[1] = ((int *)P(P(*(u32 *)0x80095B54u)))[1] + -1;
    (*(short *)0x80095B64u) = 0x1100;
    (*(u16 *)0x80095668u) = 0;
    (*(u16 *)0x80095B66u) = 1;
    if (psVar4[1] < 10) {
      func_8001AA94(0,0xff,10,10);
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),8);
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x8009590Cu))),5);
      return;
    }
    (*(u16 *)0x80095668u) = 0;
    (*(short *)0x80095B64u) = 0x1100;
    (*(u16 *)0x80095B66u) = 1;
    return;
  }
  sVar5 = (*((short *)P(P(*(u32 *)0x80095B60u))));
  if (sVar5 == 0x1108) {
    iVar7 = rand();
    if (iVar7 == (iVar7 / 0x14) * 0x14) {
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x16);
    }
    FRAME(u32, 4) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x10);
    uVar14 = rand();
    if ((uVar14 & 5) == 0) {
      iVar7 = 0;
      do {
        iVar8 = rand();
        FRAME(int, 0) = (int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[6];
        if (FRAME(int, 0) == 0) {
          trap(0x1c00);
        }
        if ((FRAME(int, 0) == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        FRAME(int, 0) = ((*((int *)P(P(*(u32 *)0x80095B54u)))) + (iVar8 % FRAME(int, 0)) * 2) - FRAME(int, 0);
        iVar8 = rand();
        FRAME(int, 8) = (int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[6];
        if (FRAME(int, 8) == 0) {
          trap(0x1c00);
        }
        if ((FRAME(int, 8) == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        FRAME(int, 8) = (((int *)P(P(*(u32 *)0x80095B54u)))[2] + (iVar8 % FRAME(int, 8)) * 2) - FRAME(int, 8);
        uVar14 = rand();
        uVar10 = rand();
        func_800388E8(&FRAME(int, 0),(short)((uVar14 & 7) << 0xc),(short)((uVar10 & 7) << 0xc),6);
        iVar7 = iVar7 + 1;
      } while (iVar7 * 0x10000 >> 0x10 < 5);
    }
    if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((short *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      *(u16 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x5a) =
           *(u16 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x5a) | 1;
    }
    goto LAB_80026778;
  }
  if ((sVar5 < 0x1108) || (0x110e < sVar5)) {
    if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) != 0xa0) {
      if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) == 0x8f) && (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1)) {
        iVar19 = 2;
      }
      if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 5) && (((u16 *)P(P(*(u32 *)0x800953B4u))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu))))) {
        func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x800953B4u))),0x38);
        if ((*((u16 *)P(*(u32 *)P(((u16 *)P(P(*(u32 *)0x8009590Cu))) + 0x2e))) - 0x70f < 2) &&
           (iVar7 = rand(), iVar7 == (iVar7 / 0x19) * 0x19)) {
          iVar19 = 2;
        }
        else {
          uVar14 = rand();
          if ((uVar14 & 1) != 0) {
            iVar19 = 6;
            uVar14 = rand();
            if ((uVar14 & 1) != 0) {
              iVar19 = 4;
            }
          }
        }
        *(u32 *)0x800953B4u /*=A()*/ = (u16 *)P(0x0);
      }
      uVar6 = 1;
      unaff_s7 = 100;
      unaff_s6 = 0;
    }
    goto LAB_80026778;
  }
  puVar16 = (((u32 *)0x80084C50u))[(*((short *)P(P(*(u32 *)0x80095B60u)))) + -0x1109];
  iVar7 = 0;
  if (*(short *)P(puVar16 + 2) != 4) {
    do {
      iVar8 = iVar7 + 1;
      if (*(short *)P(puVar16 + ((iVar7 << 0x10) >> 0xd)) == ((short *)P(P(*(u32 *)0x80095B60u)))[1]) break;
      iVar7 = iVar8;
    } while (*(short *)P(puVar16 + (iVar8 * 0x10000 >> 0xd) + 2) != 4);
  }
  if (((short *)P(P(*(u32 *)0x80095B60u)))[1] < *(short *)P(puVar16 + ((iVar7 << 0x10) >> 0xd))) {
    return;
  }
  uVar14 = (u32)*(short *)P((int)(puVar16 + ((iVar7 << 0x10) >> 0xd)) + 2);
  if (4 < uVar14) goto switchD_80026530_default;
                    /* WARNING: Switch is manually overridden */
  switch(uVar14) {
  case 0:
    puVar15 = ((u16 *)P(P(*(u32 *)0x8009590Cu)));
    goto LAB_80026560;
  case 1:
    puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
LAB_80026560:
    func_8004EFE4((int)puVar15,*(u16 *)P(puVar16 + ((iVar7 << 0x10) >> 0xd) + 4));
    break;
  case 2:
    iVar7 = (iVar7 << 0x10) >> 0xd;
    func_8001AA94(0,0xff,(int)*(short *)P(puVar16 + iVar7 + 4),(int)*(short *)P(puVar16 + iVar7 + 6));
    break;
  case 3:
    func_800499CC((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))));
    iVar7 = (iVar7 << 0x10) >> 0xd;
    uVar6 = *(u16 *)P(puVar16 + iVar7 + 4);
    unaff_s7 = *(u16 *)P(puVar16 + iVar7 + 6) >> 8;
    unaff_s6 = *(u16 *)P(puVar16 + iVar7 + 6) & 0xff;
  }
switchD_80026530_default:
  if (((((*(short *)0x80095B64u) == 0x1109) && (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0x44)) ||
      (((*(short *)0x80095B64u) == 0x110c && (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0x24)))) &&
     (iVar7 = rand(), iVar7 == (iVar7 / 0x19) * 0x19)) {
    iVar19 = 2;
  }
LAB_80026778:
  if (((((short *)P(P(*(u32 *)0x80095B60u)))[1] & 4U) != 0) && (uVar6 != 0xffff)) {
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 48)), (*(u32 *)0x800953C4u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 0)) = (*(u32 *)0x800953C4u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 4, (*(u32 *)0x800953C8u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 4)) = (*(u32 *)0x800953C8u);
    memset(FRAME_ARR(u8, 2, 56),'\0',8);
    FRAME(short, 58) = -unaff_s6;
    FRAME(short, 60) = -unaff_s7;
    if (unaff_s6 == 0) {
      (*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 0)) = 0;
      (*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 2)) = -200;
      (*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 4)) = 0xff10;
    }
    else {
      (*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 0)) = 0;
      (*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 2)) = -0x19a;
      (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 4)) = (u32)(u16)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 48)) + 6)) << 0x10;
    }
    func_80035598(((GsCOORDINATE2 *)P(*(u32 *)P(((int)((u32)uVar6 << 0x10) >> 0xe) +
                  *(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68)))),(SVECTOR *)P(FRAME_ARR(u8, 8, 48)),
                 (u32)FRAME_ARR(u8, 2, 56));
  }
  if (((iVar19 != 0) && (((u16 *)P(P(*(u32 *)0x80095B4Cu))) != ((u16 *)P(P(*(u32 *)0x8009590Cu))))) &&
     ((((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) != 0x80 || ((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) == 0x8f)))) {
    ((short *)P(P(*(u32 *)0x80095B60u)))[4] = ((short *)P(P(*(u32 *)0x80095B60u)))[4] & ~((u16)(1 << iVar19) | 0x6000);
    base = ((GsCOORDINATE2 *)P(*(u32 *)P(iVar19 * 4 + *(int *)P(iVar18 + 0x68))));
    base[1].coord.m[1][0] = base[1].coord.m[1][0] | 2;
    plVar11 = (s32 *)P(func_800178D8(base,0,0,0));
    GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x80095BF8u),base);
    iVar18 = (*(int *)0x80095B58u);
    (base->coord).t[0] = *plVar11;
    (base->coord).t[1] = plVar11[1];
    (base->coord).t[2] = plVar11[2];
    *(u16 *)P((int)&base[1].flg + 2) = *(u16 *)P(iVar18 + 2);
    if (iVar19 == 2) {
      func_80028F94(base[1].coord.m[1] + 1,*(short *)P(iVar18 + 2),100,0);
    }
    else {
      iVar18 = rand();
      base[1].coord.m[1][2] = 0;
      base[1].coord.m[1][1] = (short)iVar18 + (short)(iVar18 / 100) * -100 + -0x32;
      iVar18 = rand();
      base[1].coord.m[2][0] = (short)iVar18 + (short)(iVar18 / 100) * -100 + -0x32;
    }
    base[1].coord.m[1][2] = -100;
  }
  return;
}

