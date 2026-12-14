/* MAIN.EXE 0x80022000-0x80024000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80022C14 */
void func_80022C14(void)
{
  short *psVar1;
  u16 *puVar2;
  u16 *puVar3;
  short *psVar4;
  u16 uVar5;
  u32 uVar6;
  int iVar7;
  u32 uVar8;
  int iVar9;
  u16 uVar10;
  u32 uVar11;
  puVar3 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
  puVar2 = ((u16 *)P(P(*(u32 *)0x8009590Cu)));
  uVar8 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0x801) * 0x10000) >> 0x10;
  if (0xf < uVar8) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar8) {
  case 0:
    iVar9 = (u32)*(u16 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 4) << 0x10;
    if ((int)(short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != (iVar9 >> 0x10) - (iVar9 >> 0x1f) >> 1) {
      if ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
        return;
      }
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
        return;
      }
    }
    (*(short *)0x80095B64u) = 0x600;
    (*(u16 *)0x80095B66u) = 1;
    iVar9 = 0;
    if ((*(short *)0x800953B8u) != 0) {
      iVar7 = 0;
      do {
        iVar9 = iVar9 + 1;
        if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar7 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) goto LAB_80023588;
        iVar7 = iVar9 * 0x10000;
      } while (iVar9 * 0x10000 >> 0x10 < 5);
    }
    func_80026A3C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x600,1);
    (*(u16 *)0x80095B66u) = 0xffff;
LAB_80023588:
    func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x13);
    return;
  default:
    goto override_jmp_80022c54_case_1;
  case 2:
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0xffc5) && (200 < ((short *)P(P(*(u32 *)0x80095B5Cu)))[1])) {
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[1] = 0xffe2;
    }
    psVar4 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    if ((0 < ((short *)P(P(*(u32 *)0x80095B5Cu)))[1]) && ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[10] & 0x80) != 0)) {
      (*(short *)0x80095B64u) = 0x70f;
      (*(u16 *)0x80095B66u) = 0;
    }
    if (((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x800) == 0) && (0 < *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x12))) {
      if ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < -0x2d) {
        psVar1 = ((short *)P(P(*(u32 *)0x80095B5Cu))) + 2;
        (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = (*((short *)P(P(*(u32 *)0x80095B5Cu)))) >> 1;
        psVar4[2] = *psVar1 >> 1;
        return;
      }
      return;
    }
    if ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < -0x28) {
      if (((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
        func_80030D0C(0);
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x40) == 0) {
        (*(short *)0x80095B64u) = 0;
      }
      else {
        (*(short *)0x80095B64u) = 0x501;
      }
      (*(u16 *)0x80095B66u) = 1;
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x19);
      return;
    }
    uVar5 = 0x804;
    if (((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < -0x14) || (uVar5 = 0x805, ((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) != 0x10)) {
      (*(short *)0x80095B64u) = uVar5;
      (*(u16 *)0x80095B66u) = 0;
      return;
    }
    (*(u16 *)0x80095B66u) = 0;
    uVar8 = rand();
    puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    (*(short *)0x80095B64u) = 0x1008;
    if ((uVar8 & 1) != 0) {
      (*(short *)0x80095B64u) = 0x1007;
    }
    uVar10 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4];
    ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] = uVar10 - 10;
    if ((int)((u32)(u16)(uVar10 - 10) << 0x10) < 0) {
      puVar2[4] = 0;
    }
    func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),8);
    func_800499CC((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))));
    return;
  case 3:
  case 4:
    if ((((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < 5) && (((*(u16 *)0x80095B52u) & 0x20) != 0)) &&
       ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[10] & 0x40) != 0)) {
      (*(short *)0x80095B64u) = 0xb09;
      (*(u16 *)0x80095B66u) = 1;
      *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + 0x800;
    }
  case 5:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      uVar10 = 0x1a;
      if ((*(short *)0x80095B64u) == 0x804) {
        uVar10 = 0x19;
      }
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),uVar10);
      func_80033214(((int *)P(P(*(u32 *)0x80095B54u))),300,0xc,10);
      if (((u16 *)P(P(*(u32 *)0x8009590Cu))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) {
        if ((*(short *)0x80095B64u) == 0x805) {
          uVar6 = 0;
          uVar11 = 0x1e;
        }
        else {
          uVar6 = 5;
          uVar11 = 0;
        }
        func_8001AA94(0,0xff,uVar6,uVar11);
      }
    }
    psVar4 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) || (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0)) {
      psVar1 = ((short *)P(P(*(u32 *)0x80095B5Cu))) + 2;
      (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = (*((short *)P(P(*(u32 *)0x80095B5Cu)))) - ((*((short *)P(P(*(u32 *)0x80095B5Cu)))) >> 2);
      psVar4[2] = *psVar1 - (*psVar1 >> 2);
      return;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
      func_80030D0C(0);
    }
    if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x40) == 0) {
LAB_80023610:
      (*(short *)0x80095B64u) = 0;
    }
    else {
      (*(short *)0x80095B64u) = 0x501;
    }
    break;
  case 0xd:
    iVar9 = (int)(short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1];
    if (iVar9 != 1) {
      iVar7 = (u32)*(u16 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 4) << 0x10;
      if (iVar9 == (iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1) {
        func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0);
        func_8002A31C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),1);
        return;
      }
      if (iVar9 != 0) {
        return;
      }
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
        return;
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 3) == 0) {
        ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] | 0x12;
        *(u32 *)P(puVar3 + 0x40) = *((u32 *)P(*(u32 *)P(puVar2 + 0x1c)));
        uVar6 = *(u32 *)P(*(int *)P(puVar2 + 0x1c) + 8);
        *(u8 *)P((int)puVar3 + 0x8b) = 1;
        *(u32 *)P(puVar3 + 0x42) = uVar6;
      }
      (*(short *)0x80095B64u) = 0x501;
      (*(u16 *)0x80095B66u) = 1;
      return;
    }
    uVar10 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47];
    if (uVar10 == 2) {
      func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x20));
      iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x2c);
LAB_80022d50:
      func_80019BAC(iVar9);
    }
    else {
      if (2 < (short)uVar10) {
        if (uVar10 != 3) goto LAB_80022d10;
        iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 8);
        goto LAB_80022d50;
      }
      if (uVar10 != 0) {
LAB_80022d10:
        func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x34));
        iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x38);
        goto LAB_80022d50;
      }
    }
    if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52) != 0) {
      func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52));
      puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      puVar2[0x52] = 0;
      puVar2[0x53] = 0;
    }
    if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54) != 0) {
      func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54));
      puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      puVar2[0x54] = 0;
      puVar2[0x55] = 0;
    }
    puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
    uVar10 = *puVar2;
    if (((short)uVar10 < 7) && (3 < (short)uVar10)) {
      if (puVar2 == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
        func_80030D0C(0);
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x40) == 0) goto LAB_80023610;
      (*(short *)0x80095B64u) = 0x501;
    }
    else {
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x40) == 0) {
        return;
      }
      (*(short *)0x80095B64u) = 0x501;
    }
    break;
  case 0xe:
    iVar9 = (int)(short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1];
    if (iVar9 != 1) {
      iVar7 = (u32)*(u16 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 4) << 0x10;
      if (iVar9 == (iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1) {
        func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),1);
        func_8002A31C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0);
        return;
      }
      if (iVar9 != 0) {
        return;
      }
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
        return;
      }
      (*(short *)0x80095B64u) = 0;
      (*(u16 *)0x80095B66u) = 1;
      return;
    }
    uVar10 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47];
    if (uVar10 == 2) {
      func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x20));
      iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x2c);
LAB_80023018:
      func_80019BAC(iVar9);
    }
    else {
      if (2 < (short)uVar10) {
        if (uVar10 != 3) goto LAB_80022fd8;
        iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 8);
        goto LAB_80023018;
      }
      if (uVar10 != 0) {
LAB_80022fd8:
        func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x34));
        iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x38);
        goto LAB_80023018;
      }
    }
    if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52) != 0) {
      func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52));
      puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      puVar2[0x52] = 0;
      puVar2[0x53] = 0;
    }
    if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54) != 0) {
      func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54));
      puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      puVar2[0x54] = 0;
      puVar2[0x55] = 0;
    }
    puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
    if ((puVar2[2] & 0x40) != 0) {
      return;
    }
    goto LAB_80023610;
  case 0xf:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
      return;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
      return;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
      func_80030D0C(0);
    }
    if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x40) == 0) goto LAB_80023610;
    (*(short *)0x80095B64u) = 0x501;
  }
  (*(u16 *)0x80095B66u) = 1;
override_jmp_80022c54_case_1:
  return;
}

/* PS1 0x80023628 */
/*CHECK 4 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80023628(void)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short *psVar1;
  short *psVar2;
  int bVar3;
  u16 uVar4;
  u16 uVar5;
  u32 uVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  short sVar10;
  short sVar11;
  sVar8 = (*(short *)0x80095B64u);
  uVar4 = (*(u16 *)0x80095B52u);
  if (((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x40) != 0) && ((*(short *)0x80095B64u) != 0x901)) {
    func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),FRAME_ARR(int, 3, 0),((int *)P(P(*(u32 *)0x80095B54u))),*(short *)P((*(int *)0x80095B4Cu) + 0xc) + 300,0);
    if (FRAME(u8, 12) == 0) {
      return;
    }
    uVar6 = func_8001AC34(((short *)P(P(*(u32 *)0x80095B60u))),0x901);
    if ((uVar6 & 0xffff) == 0) {
      return;
    }
    sVar8 = *(short *)P(((u8 *)0x800848B8u) + (u32)FRAME(u8, 12) * 2);
    ((int *)P(P(*(u32 *)0x80095B54u)))[1] = ((int *)P(P(*(u32 *)0x80095B54u)))[1] + -500;
    psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    iVar9 = (*(int *)0x80095B4Cu);
    if (sVar8 == -1) {
      psVar1 = ((short *)P(P(*(u32 *)0x80095B5Cu))) + 2;
      (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = -(*((short *)P(P(*(u32 *)0x80095B5Cu))));
      psVar2[2] = -*psVar1;
    }
    else {
      *(short *)P((*(int *)0x80095B58u) + 2) = sVar8 + 0x800;
      func_80028E60(iVar9,-100,0);
    }
    func_8004EFE4((*(int *)0x80095B4Cu),0x48);
    return;
  }
  if (((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0xa00) == 0) || (((short *)P(P(*(u32 *)0x80095B60u)))[1] < 2)) {
    if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((short *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      (*(short *)0x80095B64u) = 0x803;
      (*(u16 *)0x80095B66u) = 0;
      iVar9 = 0;
      if ((*(short *)0x800953B8u) != 0) {
        iVar7 = 0;
        do {
          iVar9 = iVar9 + 1;
          if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar7 >> 0xd)) == (*(int *)0x80095B4Cu)) goto LAB_80023964;
          iVar7 = iVar9 * 0x10000;
        } while (iVar9 * 0x10000 >> 0x10 < 5);
      }
      func_80026A3C((*(int *)0x80095B4Cu),0x803,0);
      (*(u16 *)0x80095B66u) = 0xffff;
LAB_80023964:
      iVar9 = (*(int *)0x80095B4Cu);
      if (sVar8 != 0x906) {
        if (sVar8 != 0x907) {
          return;
        }
        *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + 0x800;
        *(u16 *)P(*((int *)P(*(u32 *)P(*(int *)P(iVar9 + 0x58) + 0x68))) + 0x52) = 0;
      }
      ((short *)P(P(*(u32 *)0x80095B60u)))[1] = ((short *)P(P(*(u32 *)0x80095B60u)))[1] >> 1;
      return;
    }
    sVar8 = ((short *)P(P(*(u32 *)0x80095B60u)))[1] - (*(short *)P(*(int *)P(((short *)P(P(*(u32 *)0x80095B60u))) + 8) + 4) >> 1);
    if ((*(short *)0x80095B64u) == 0x906) {
      sVar8 = sVar8 * 10;
    }
    else {
      sVar8 = sVar8 * 0x14;
    }
    uVar6 = (u32)(short)(*(u16 *)0x80095B52u);
    ((short *)P(P(*(u32 *)0x80095B5Cu)))[1] = sVar8;
    if (((uVar6 & 0xf000) != 0) && ((*(short *)0x80095B64u) != 0x906)) {
      sVar8 = 10;
      if ((uVar4 & 0x1000) == 0) {
        sVar8 = -10;
        if ((uVar4 & 0x4000) == 0) {
          if ((uVar4 & 0x2000) == 0) {
            sVar8 = 0;
            sVar10 = *(short *)P((*(int *)0x80095B58u) + 2);
            sVar11 = 10;
          }
          else {
            sVar8 = 0;
            sVar10 = *(short *)P((*(int *)0x80095B58u) + 2);
            sVar11 = -10;
          }
        }
        else {
          sVar10 = *(short *)P((*(int *)0x80095B58u) + 2);
          sVar11 = 0;
        }
      }
      else {
        sVar10 = *(short *)P((*(int *)0x80095B58u) + 2);
        sVar11 = 0;
      }
      func_80028F94(FRAME_ARR(short, 2, 24),sVar10,sVar8,sVar11);
      psVar1 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
      psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu))) + 2;
      iVar9 = (int)(short)(FRAME_ARR(short, 2, 24)[0] + (*((short *)P(P(*(u32 *)0x80095B5Cu)))));
      if (iVar9 < 0) {
        iVar9 = -iVar9;
      }
      if (iVar9 < 0x65) {
        iVar9 = (int)(short)(FRAME(short, 28) + *psVar2);
        if (iVar9 < 0) {
          iVar9 = -iVar9;
        }
        if (iVar9 < 0x65) {
          (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = FRAME_ARR(short, 2, 24)[0] + (*((short *)P(P(*(u32 *)0x80095B5Cu))));
          psVar1[2] = FRAME(short, 28) + *psVar2;
        }
      }
    }
    if (((*(u16 *)0x80095B52u) & 0x80) == 0) {
      return;
    }
    if ((*(short *)0x80095B64u) == 0x907) {
      return;
    }
    if (((short *)P(P(*(u32 *)0x80095B5Cu)))[1] < 1) {
      return;
    }
    uVar5 = 0x70f;
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
      return;
    }
  }
  else {
    iVar7 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))),((int *)P(P(*(u32 *)0x80095B54u)))[1],((int *)P(P(*(u32 *)0x80095B54u)))[2],0);
    iVar9 = (*(int *)0x80095B4Cu);
    if (((int *)P(P(*(u32 *)0x80095B54u)))[1] < iVar7) {
      (*(short *)0x80095B64u) = 0x803;
      (*(u16 *)0x80095B66u) = 0;
      iVar9 = 0;
      if ((*(short *)0x800953B8u) != 0) {
        iVar7 = 0;
        do {
          iVar9 = iVar9 + 1;
          if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar7 >> 0xd)) == (*(int *)0x80095B4Cu)) goto LAB_80023810;
          iVar7 = iVar9 * 0x10000;
        } while (iVar9 * 0x10000 >> 0x10 < 5);
      }
      func_80026A3C((*(int *)0x80095B4Cu),0x803,0);
      (*(u16 *)0x80095B66u) = 0xffff;
LAB_80023810:
      func_8004EFE4((*(int *)0x80095B4Cu),6);
      bVar3 = (*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu);
      ((short *)P(P(*(u32 *)0x80095B60u)))[1] = ((short *)P(P(*(u32 *)0x80095B60u)))[1] >> 2;
      if (bVar3) {
        func_8001AA94(0,0xff,10,0);
        return;
      }
      return;
    }
    uVar5 = 0x804;
    if ((*(short *)0x80095B64u) == 0x907) {
      *(short *)P((*(int *)0x80095B58u) + 2) =
           *(short *)P((*(int *)0x80095B58u) + 2) +
           *(short *)P(*((int *)P(*(u32 *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68))) + 0x52);
      (*(short *)0x80095B64u) = 0x806;
      (*(u16 *)0x80095B66u) = 1;
      *(u16 *)P(*((int *)P(*(u32 *)P(*(int *)P(iVar9 + 0x58) + 0x68))) + 0x52) = 0;
      return;
    }
  }
  (*(u16 *)0x80095B66u) = 0;
  (*(short *)0x80095B64u) = uVar5;
  return;
}

/* PS1 0x80023B9C */
void func_80023B9C(void)
{
  u16 *puVar1;
  u16 *puVar2;
  u16 uVar3;
  u32 uVar4;
  int iVar5;
  puVar1 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
  *(u16 *)P((*(int *)0x80095B5Cu) + 2) = 0;
  puVar2 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
  uVar4 = (int)((*puVar1 - 0xa00) * 0x10000) >> 0x10;
  if (4 < uVar4) goto LAB_80023e18;
                    /* WARNING: Switch is manually overridden */
  switch(uVar4) {
  case 0:
    if (((*(u16 *)0x80095B52u) & 0x4000) != 0) {
      iVar5 = ((int *)P(P(*(u32 *)0x80095B54u)))[1];
      do {
        iVar5 = iVar5 + 100;
        ((int *)P(P(*(u32 *)0x80095B54u)))[1] = iVar5;
        uVar4 = func_8001C474();
      } while ((uVar4 & 0xffff) != 0);
      (*(u16 *)0x80095B64u) = 0x803;
      (*(u16 *)0x80095B66u) = 0;
      goto LAB_80023e18;
    }
    uVar3 = 0xa02;
    if ((((*(u16 *)0x80095B52u) & 0x2000) == 0) && (uVar3 = 0xa03, ((*(u16 *)0x80095B52u) & 0x8000) == 0)) {
      if ((((*(u16 *)0x80095B52u) & 0x1000) != 0) &&
         (iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))),((int *)P(P(*(u32 *)0x80095B54u)))[1] + -2000,((int *)P(P(*(u32 *)0x80095B54u)))[2],1)
         , iVar5 != -0x80000000)) {
        (*(u16 *)0x80095B64u) = 0xa04;
        (*(u16 *)0x80095B66u) = 1;
      }
      goto LAB_80023e18;
    }
    break;
  case 1:
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) || (uVar3 = 0xa00, ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0)) goto LAB_80023e18;
    break;
  default:
    if (((int)(short)(*(u16 *)0x80095B52u) & 0xa000U) == 0) {
      (*(u16 *)0x80095B64u) = 0xa00;
      (*(u16 *)0x80095B66u) = 1;
    }
    else {
      uVar4 = func_8001C474();
      if ((uVar4 & 0xffff) == 0) {
        (*(u16 *)0x80095B64u) = 0x803;
        (*(u16 *)0x80095B66u) = 0;
      }
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x1b);
    }
    goto LAB_80023e18;
  case 4:
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
        func_80030D0C(0);
      }
      if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
        (*(u16 *)0x80095B64u) = 0;
        (*(u16 *)0x80095B66u) = 1;
        return;
      }
      (*(u16 *)0x80095B64u) = 0x501;
      (*(u16 *)0x80095B66u) = 1;
      return;
    }
    if ((-1 < (short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1]) &&
       (*(u16 *)P((*(int *)0x80095B5Cu) + 2) = 0xffdd, 0x28 < (short)puVar2[1])) {
      func_80028E60((*(int *)0x80095B4Cu),100,0);
    }
    goto LAB_80023e18;
  }
  (*(u16 *)0x80095B66u) = 1;
  (*(u16 *)0x80095B64u) = uVar3;
LAB_80023e18:
  if (((int)*(short *)P((*(int *)0x80095B4Cu) + 4) & 0x8000U) != 0) {
    func_80028E60((*(int *)0x80095B4Cu),-10,0);
    (*(u16 *)0x80095B64u) = 0x803;
    (*(u16 *)0x80095B66u) = 0;
  }
  return;
}

/* PS1 0x80023E58 */
void func_80023E58(void)
{
  int *piVar1;
  short *psVar2;
  u16 uVar3;
  int iVar4;
  short sVar5;
  u32 uVar6;
  iVar4 = (u32)*(u16 *)P((*(int *)0x80095B4Cu) + 6) << 0x10;
  uVar6 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0xb00) * 0x10000) >> 0x10;
  if (9 < uVar6) {
override_jmp_80023eb8_case_5:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x13);
      return;
    }
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      (*(short *)0x80095B64u) = 0xb00;
      (*(u16 *)0x80095B66u) = 1;
      return;
    }
    if (((*((short *)P(P(*(u32 *)0x80095B5Cu)))) == 0) && (((short *)P(P(*(u32 *)0x80095B5Cu)))[2] == 0)) {
      return;
    }
    iVar4 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))) + (*((short *)P(P(*(u32 *)0x80095B5Cu)))) * 4,((int *)P(P(*(u32 *)0x80095B54u)))[1],
                         ((int *)P(P(*(u32 *)0x80095B54u)))[2] + ((short *)P(P(*(u32 *)0x80095B5Cu)))[2] * 4,3);
    psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    piVar1 = ((int *)P(P(*(u32 *)0x80095B54u)));
    if (iVar4 < -0x1c2) {
      (*((int *)P(P(*(u32 *)0x80095B54u)))) = (*((int *)P(P(*(u32 *)0x80095B54u)))) - (int)*D_80095B5C;
      piVar1[2] = piVar1[2] - (int)psVar2[2];
      psVar2[2] = 0;
      *psVar2 = 0;
      return;
    }
    return;
  }
  sVar5 = (short)((u32)((iVar4 >> 0x10) - (iVar4 >> 0x1f)) >> 1);
                    /* WARNING: Switch is manually overridden */
  switch(uVar6) {
  case 0:
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xffff;
    }
    sVar5 = 0xb01;
    if ((((((*(u16 *)0x80095B52u) & 0x1000) == 0) && (sVar5 = 0xb02, ((*(u16 *)0x80095B52u) & 0x4000) == 0)) &&
        (sVar5 = 0xb03, ((*(u16 *)0x80095B52u) & 0x2000) == 0)) &&
       (sVar5 = 0xb04, ((*(u16 *)0x80095B52u) & 0x8000) == 0)) {
      if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x40) != 0) {
        (*(short *)0x80095B64u) = 0xb09;
        (*(u16 *)0x80095B66u) = 1;
        *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + 0x800;
      }
    }
    else {
LAB_800241f0:
      (*(u16 *)0x80095B66u) = 1;
      (*(short *)0x80095B64u) = sVar5;
    }
    break;
  case 1:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x11);
    }
    if (((*(u16 *)0x80095B52u) & 0x1000) == 0) {
      (*(short *)0x80095B64u) = 0xb00;
      (*(u16 *)0x80095B66u) = 1;
    }
    else if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x40) != 0) {
      (*(short *)0x80095B64u) = 0xb09;
      (*(u16 *)0x80095B66u) = 1;
      *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + 0x800;
    }
    break;
  case 2:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x11);
    }
    psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    if (((*(u16 *)0x80095B52u) & 0x4000) == 0) {
LAB_800240f0:
      (*(short *)0x80095B64u) = 0xb00;
      (*(u16 *)0x80095B66u) = 1;
    }
    else {
      if (((*(u16 *)0x80095B52u) & 0xa000) == 0) goto LAB_80024130;
      if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
        sVar5 = -sVar5;
      }
      *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + sVar5;
      psVar2[2] = 0;
      *psVar2 = 0;
    }
    break;
  case 3:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x11);
    }
    if (((*(u16 *)0x80095B52u) & 0x2000) == 0) goto LAB_800240f0;
    if (((*(u16 *)0x80095B52u) & 0x4000) == 0) goto LAB_80024130;
    sVar5 = *(short *)P((*(int *)0x80095B58u) + 2) + sVar5;
LAB_80024120:
    psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    *(short *)P((*(int *)0x80095B58u) + 2) = sVar5;
    psVar2[2] = 0;
    *psVar2 = 0;
    break;
  case 4:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x11);
    }
    if (((int)(short)(*(u16 *)0x80095B52u) & 0x8000U) == 0) goto LAB_800240f0;
    if (((*(u16 *)0x80095B52u) & 0x4000) != 0) {
      sVar5 = *(short *)P((*(int *)0x80095B58u) + 2) - sVar5;
      goto LAB_80024120;
    }
LAB_80024130:
    if (((*((short *)P(P(*(u32 *)0x80095B5Cu)))) == 0) && (((short *)P(P(*(u32 *)0x80095B5Cu)))[2] == 0)) {
      iVar4 = *(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x5c) + 0x10);
      func_80028E60((*(int *)0x80095B4Cu),(u16)*(u8 *)P(iVar4 + 2),(u16)*(u8 *)P(iVar4 + 3));
    }
    break;
  default:
    goto override_jmp_80023eb8_case_5;
  case 9:
    if ((int)(short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] ==
        (int)((u32)*(u16 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 4) << 0x10) >> 0x11) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x13);
      (*(u8 *)0x80088051u) = 1;
    }
    if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (sVar5 = 0xb00, ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) goto LAB_800241f0;
  }
  if ((*(short *)0x80095B64u) == 0xb09) {
    return;
  }
  if (((*(short *)0x80095B64u) != 0xb00) && (((*((short *)P(P(*(u32 *)0x80095B5Cu)))) != 0 || (((short *)P(P(*(u32 *)0x80095B5Cu)))[2] != 0)))) {
    iVar4 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))) + (*((short *)P(P(*(u32 *)0x80095B5Cu)))) * 0x10,((int *)P(P(*(u32 *)0x80095B54u)))[1],
                         ((int *)P(P(*(u32 *)0x80095B54u)))[2] + ((short *)P(P(*(u32 *)0x80095B5Cu)))[2] * 0x10,3);
    psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    if (499 < iVar4) {
      ((short *)P(P(*(u32 *)0x80095B5Cu)))[2] = 0;
      *psVar2 = 0;
    }
  }
  if ((*(short *)0x80095B50u) == 0) {
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x80) != 0) {
      func_8001E2D4();
      return;
    }
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x10) == 0) {
      if (((*(u16 *)0x80095B52u) & 0x20) != 0) {
        if ((*(int *)0x80095B74u) == 0) {
          return;
        }
        func_8001C938();
        return;
      }
      if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
        func_80030D0C(0);
      }
      uVar3 = 0x501;
      if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
        (*(short *)0x80095B64u) = 0;
        (*(u16 *)0x80095B66u) = 1;
        return;
      }
    }
    else {
      uVar6 = (int)(((*(u16 *)0x800957CAu) + 1) * 0x10000) >> 0x10;
      if (0xb < uVar6) {
override_jmp_80024460_case_4:
        func_800469F4((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x800957CAu));
        return;
      }
                    /* WARNING: Switch is manually overridden */
      switch(uVar6) {
      case 0:
        func_8004ED58(((int *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x38))),0xc);
        return;
      case 1:
        uVar3 = 0x400;
        break;
      case 2:
        uVar3 = 0xe00;
        break;
      case 3:
        uVar3 = 0xf00;
        break;
      case 4:
        goto override_jmp_80024460_case_4;
      case 5:
        uVar3 = 0xf02;
        break;
      case 6:
        uVar3 = 0xf02;
        break;
      case 7:
        uVar3 = 0xf03;
      }
    }
  }
  else if ((*(short *)0x80095B50u) == 0x12) {
    uVar3 = 0xb06;
  }
  else if ((*(short *)0x80095B50u) < 0x13) {
    uVar3 = 0xb05;
    if ((*(short *)0x80095B50u) != 0x11) {
      return;
    }
  }
  else if ((*(short *)0x80095B50u) == 0x13) {
    uVar3 = 0xb08;
  }
  else {
    uVar3 = 0xb07;
    if ((*(short *)0x80095B50u) != 0x14) {
      return;
    }
  }
  (*(u16 *)0x80095B66u) = 1;
  (*(short *)0x80095B64u) = uVar3;
  return;
}

