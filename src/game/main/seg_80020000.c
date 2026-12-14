/* MAIN.EXE 0x80020000-0x80022000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x800207D4 */
void func_800207D4(void)
{
  u16 *puVar1;
  u16 uVar2;
  u16 uVar3;
  short sVar4;
  int iVar5;
  u32 uVar6;
  puVar1 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
  iVar5 = (*(int *)0x80095B4Cu);
  uVar6 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0x500) * 0x10000) >> 0x10;
  if (5 < uVar6) goto LAB_80020b70;
                    /* WARNING: Switch is manually overridden */
  switch(uVar6) {
  case 0:
    sVar4 = (*((short *)P(P(*(u32 *)0x80095B5Cu))));
    if (sVar4 != 0) {
      if (sVar4 < 1) {
        sVar4 = sVar4 + 4;
      }
      else {
        sVar4 = sVar4 + -4;
      }
      (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = sVar4;
    }
    sVar4 = ((short *)P(P(*(u32 *)0x80095B5Cu)))[2];
    if (sVar4 != 0) {
      if (sVar4 < 1) {
        sVar4 = sVar4 + 4;
      }
      else {
        sVar4 = sVar4 + -4;
      }
      ((short *)P(P(*(u32 *)0x80095B5Cu)))[2] = sVar4;
    }
    puVar1 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
    uVar3 = ((u16 *)P(P(*(u32 *)0x80095B60u)))[1];
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[1] = uVar3 - 1;
    if ((short)(uVar3 - 1) < (short)puVar1[2]) {
      if (((*(u16 *)0x80095B52u) & 0x4000) == 0) {
        if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
          func_80030D0C(0);
        }
        if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
          (*(u16 *)0x80095B64u) = 0;
        }
        else {
          (*(u16 *)0x80095B64u) = 0x501;
        }
      }
      else {
        (*(u16 *)0x80095B64u) = 0x602;
      }
      (*(u16 *)0x80095B66u) = 1;
    }
    if (((*(u32 *)0x80095358u) & 3) == 0) {
      func_80033214(((int *)P(P(*(u32 *)0x80095B54u))),300,10,5);
      return;
    }
    return;
  case 1:
    uVar2 = 0x504;
    if ((((*(u16 *)0x80095B52u) & 0x2000) == 0) && (uVar2 = 0x505, ((*(u16 *)0x80095B52u) & 0x8000) == 0)) {
      if ((*(u16 *)0x80095B50u) == 0x22) {
        uVar2 = 0x712;
LAB_800208e0:
        (*(u16 *)0x80095B66u) = 1;
        (*(u16 *)0x80095B64u) = uVar2;
      }
      else if ((*(u16 *)0x80095B50u) == 0x31) {
        (*(u16 *)0x80095B64u) = 0x907;
        (*(u16 *)0x80095B66u) = 0;
        func_80028E60((*(int *)0x80095B4Cu),0x78,0);
      }
      else if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) {
        iVar5 = rand();
        uVar2 = 0x713;
        if (iVar5 == (iVar5 / 0x14) * 0x14) goto LAB_800208e0;
      }
    }
    else {
      (*(u16 *)0x80095B66u) = 0;
      (*(u16 *)0x80095B64u) = uVar2;
    }
    if (((*(short *)0x80095668u) == -1) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0)) {
      iVar5 = func_8001BAE8((int)((u16 *)P(P(*(u32 *)0x80095B60u))),0x503);
      (*(u16 *)0x80095B64u) = 0x503;
      if (iVar5 << 0x10 < 0) {
        (*(u16 *)0x80095B64u) = 0x80f;
      }
      (*(u16 *)0x80095B66u) = 1;
    }
    goto LAB_80020b70;
  case 2:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
      return;
    }
    uVar3 = ((u16 *)P(P(*(u32 *)0x80095B60u)))[2];
    uVar2 = 0x501;
    break;
  case 3:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
      return;
    }
    uVar3 = ((u16 *)P(P(*(u32 *)0x80095B60u)))[2];
    uVar2 = 0x80f;
    break;
  case 4:
    *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + *(short *)P((*(int *)0x80095B4Cu) + 6);
    if (puVar1[1] == 1) {
      func_8004EFE4(iVar5,0x10);
    }
    uVar3 = (*(u16 *)0x80095B52u) & 0x2000;
    goto LAB_800209c4;
  case 5:
    *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) - *(short *)P((*(int *)0x80095B4Cu) + 6);
    if (puVar1[1] == 1) {
      func_8004EFE4(iVar5,0x10);
    }
    uVar3 = (*(u16 *)0x80095B52u) & 0x8000;
LAB_800209c4:
    if (uVar3 == 0) {
      (*(u16 *)0x80095B64u) = 0x501;
      (*(u16 *)0x80095B66u) = 1;
    }
LAB_80020b70:
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) != 0) {
      if ((*(u16 *)0x80095B50u) == 0) {
        uVar3 = *(u16 *)P((*(int *)0x80095B4Cu) + 0x14);
        if ((uVar3 & 0x40) != 0) {
          func_8001CA38();
          return;
        }
        if ((uVar3 & 0x10) == 0) {
          if (((*(u16 *)0x80095B52u) & 0x20) == 0) {
            if ((uVar3 & 0x80) != 0) {
              func_8001E2D4();
              return;
            }
            uVar2 = 0x600;
            if (((*(u16 *)0x80095B52u) & 0x1000) == 0) {
              uVar3 = (*(u16 *)0x80095B52u) & 0x4000;
              uVar2 = 0x602;
              break;
            }
          }
          else {
            uVar2 = 0x70c;
            if ((uVar3 & 0x80) == 0) {
              uVar2 = 0xb00;
            }
          }
        }
        else {
          uVar6 = (int)(((*(u16 *)0x800957CAu) + 1) * 0x10000) >> 0x10;
          if (0xb < uVar6) {
override_jmp_80020c64_case_4:
            func_800469F4((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x800957CAu));
            return;
          }
                    /* WARNING: Switch is manually overridden */
          switch(uVar6) {
          case 0:
            func_8004ED58(((int *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x38))),0xc);
            return;
          case 1:
            uVar2 = 0x400;
            break;
          case 2:
            uVar2 = 0xe00;
            break;
          case 3:
            uVar2 = 0xf00;
            break;
          case 4:
            goto override_jmp_80020c64_case_4;
          case 5:
            uVar2 = 0xf02;
            break;
          case 6:
            uVar2 = 0xf02;
            break;
          case 7:
            uVar2 = 0xf03;
          }
        }
      }
      else {
        uVar6 = (int)(((*(u16 *)0x80095B50u) - 1) * 0x10000) >> 0x10;
        if (0x20 < uVar6) {
          return;
        }
                    /* WARNING: Switch is manually overridden */
        switch(uVar6) {
        case 0:
          uVar2 = 0x607;
          break;
        case 1:
          uVar2 = 0x604;
          break;
        case 2:
          uVar2 = 0x606;
          break;
        case 3:
          uVar2 = 0x605;
          break;
        default:
          goto override_jmp_80020bd0_case_4;
        case 0x20:
          uVar2 = 0x70d;
        }
      }
      goto LAB_80020d24;
    }
    (*(u16 *)0x80095B64u) = 0;
    goto LAB_80020d2c;
  }
  if (uVar3 != 0) {
LAB_80020d24:
    (*(u16 *)0x80095B64u) = uVar2;
LAB_80020d2c:
    (*(u16 *)0x80095B66u) = 1;
  }
override_jmp_80020bd0_case_4:
  return;
}

/* PS1 0x80020D40 */
void func_80020D40(void)
{
  u16 *puVar1;
  short sVar2;
  u16 uVar3;
  int iVar4;
  int iVar5;
  u32 uVar6;
  u16 uVar7;
  u32 uVar8;
  u32 uVar9;
  iVar4 = (u32)*(u16 *)P((*(int *)0x80095B4Cu) + 6) << 0x10;
  uVar8 = (u32)((iVar4 >> 0x10) - (iVar4 >> 0x1f)) >> 1;
  uVar6 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0x600) * 0x10000) >> 0x10;
  if (7 < uVar6) goto override_jmp_80020da0_case_1;
                    /* WARNING: Switch is manually overridden */
  switch(uVar6) {
  case 0:
    break;
  case 1:
  case 3:
    goto override_jmp_80020da0_case_1;
  case 2:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x11);
    }
    iVar4 = (*(int *)0x80095B4Cu);
    if (((*(u16 *)0x80095B52u) & 0x4000) == 0) {
      (*(u16 *)0x80095B64u) = 0x501;
LAB_80021014:
      (*(u16 *)0x80095B66u) = 1;
    }
    else {
      if ((*(short *)0x80095B50u) == 0x22) {
        (*(u16 *)0x80095B64u) = 0x712;
        goto LAB_80021014;
      }
      if (((*(u16 *)0x80095B52u) & 0xa000) != 0) {
        sVar2 = (short)((int)(uVar8 << 0x10) >> 0xe);
        if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
          sVar2 = -sVar2;
        }
        *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + sVar2;
        iVar5 = *(int *)P(*(int *)P(iVar4 + 0x5c) + 0x10);
        func_80028E60(iVar4,(u16)*(u8 *)P(iVar5 + 2),(u16)*(u8 *)P(iVar5 + 3));
      }
    }
    if (((*(u16 *)0x80095B52u) & 0x20) == 0) goto override_jmp_80020da0_case_1;
    (*(u16 *)0x80095B64u) = 0x70c;
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x80) == 0) {
      uVar3 = 0xb00;
      goto LAB_800210b0;
    }
    goto LAB_80021258;
  case 7:
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x80) == 0) {
      if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x40) != 0) {
        func_8001CA38();
      }
    }
    else {
      func_8001E2D4();
    }
  default:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x13);
    }
    if ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < 7) {
      func_80033214(((int *)P(P(*(u32 *)0x80095B54u))),0x96,0xc,1);
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
      return;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
      return;
    }
    (*(u16 *)0x80095B64u) = 0x501;
    (*(u16 *)0x80095B66u) = 1;
    return;
  }
  if (((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) ||
     (iVar4 = (u32)*(u16 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 4) << 0x10,
     (int)(short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == (iVar4 >> 0x10) - (iVar4 >> 0x1f) >> 1)) {
    uVar7 = 0x12;
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x28) & 8) != 0) {
      uVar7 = 0x14;
    }
    func_8004EFE4((*(int *)0x80095B4Cu),uVar7);
  }
  iVar4 = (*(int *)0x80095B4Cu);
  uVar3 = 0x501;
  if (((*(u16 *)0x80095B52u) & 0x1000) == 0) {
LAB_800210b0:
    (*(u16 *)0x80095B66u) = 1;
    (*(u16 *)0x80095B64u) = uVar3;
  }
  else if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x1000) == 0) {
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x400) == 0) {
      if (((*(u16 *)0x80095B52u) & 0xa000) == 0) {
        uVar3 = 0xb00;
        if (((*(u16 *)0x80095B52u) & 0x20) != 0) goto LAB_800210b0;
      }
      else {
        sVar2 = (short)uVar8;
        if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
          sVar2 = -sVar2;
        }
        *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + sVar2;
        iVar5 = *(int *)P(*(int *)P(iVar4 + 0x5c) + 0x10);
        func_80028E60(iVar4,(u16)*(u8 *)P(iVar5 + 2),(u16)*(u8 *)P(iVar5 + 3));
      }
    }
    else {
      iVar5 = ((int *)P(P(*(u32 *)0x80095B54u)))[1];
      uVar9 = *(u32 *)P((*(int *)0x80095B4Cu) + 0x24);
      ((int *)P(P(*(u32 *)0x80095B54u)))[1] = iVar5 + -400;
      *(u32 *)P(iVar4 + 0x24) = 1;
      uVar6 = func_8001C474();
      iVar4 = (*(int *)0x80095B4Cu);
      if ((uVar6 & 0xffff) == 0) {
        ((int *)P(P(*(u32 *)0x80095B54u)))[1] = iVar5;
        *(u32 *)P(iVar4 + 0x24) = uVar9;
      }
    }
  }
  else {
    (*(u16 *)0x80095B64u) = 0x801;
    (*(u16 *)0x80095B66u) = 0;
    iVar4 = 0;
    if ((*(short *)0x800953B8u) != 0) {
      iVar5 = 0;
      do {
        iVar4 = iVar4 + 1;
        if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar5 >> 0xd)) == (*(int *)0x80095B4Cu)) goto LAB_80020eb4;
        iVar5 = iVar4 * 0x10000;
      } while (iVar4 * 0x10000 >> 0x10 < 5);
    }
    func_80026A3C((*(int *)0x80095B4Cu),0x801,0);
    (*(u16 *)0x80095B66u) = 0xffff;
LAB_80020eb4:
    func_80028E60((*(int *)0x80095B4Cu),0x23,0);
    puVar1 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
    uVar7 = ((u16 *)P(P(*(u32 *)0x80095B60u)))[5];
    if ((uVar7 & 1) == 0) {
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[5] = uVar7 | 1;
    }
    else {
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[5] = uVar7 & 0xfffe;
      puVar1[1] = 0xd;
    }
  }
override_jmp_80020da0_case_1:
  if ((*(short *)0x80095B50u) == 0x31) {
    (*(u16 *)0x80095B64u) = 0x907;
    (*(u16 *)0x80095B66u) = 0;
    func_80028E60((*(int *)0x80095B4Cu),0x78,0);
    return;
  }
  uVar7 = *(u16 *)P((*(int *)0x80095B4Cu) + 0x14);
  if ((uVar7 & 0x40) != 0) {
    func_8001CA38();
    return;
  }
  if ((uVar7 & 0x10) == 0) {
    if ((uVar7 & 0x80) == 0) {
      return;
    }
    func_8001E2D4();
    return;
  }
  uVar6 = (int)(((*(u16 *)0x800957CAu) + 1) * 0x10000) >> 0x10;
  if (uVar6 < 0xc) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar6) {
    case 0:
      func_8004ED58(((int *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x38))),0xc);
      return;
    case 1:
      (*(u16 *)0x80095B64u) = 0x400;
      break;
    case 2:
      (*(u16 *)0x80095B64u) = 0xe00;
      break;
    case 3:
      (*(u16 *)0x80095B64u) = 0xf00;
      break;
    case 4:
      goto override_jmp_80021224_case_4;
    case 5:
      (*(u16 *)0x80095B64u) = 0xf02;
      break;
    case 6:
      (*(u16 *)0x80095B64u) = 0xf02;
      break;
    case 7:
      (*(u16 *)0x80095B64u) = 0xf03;
    }
LAB_80021258:
    (*(u16 *)0x80095B66u) = 1;
  }
  else {
override_jmp_80021224_case_4:
    func_800469F4((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x800957CAu));
  }
  return;
}

/* PS1 0x800212C8 */
/*CHECK 13 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800212C8(void)
{
  u8 __frame[112] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 *puVar1;
  short *psVar2;
  int bVar3;
  u16 uVar4;
  u32 uVar5;
  u32 uVar6;
  u32 *puVar7;
  short sVar8;
  int iVar9;
  u32 uVar10;
  int *piVar11;
  int iVar12;
  u32 *puVar13;
  int iVar14;
  u16 *puVar15;
  u16 uVar16;
  short sVar17;
  int iVar18;
  short sVar19;
  short *psVar20;
  u16 *puStack_3c;
  if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
    iVar9 = func_8002A228((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),(*(short *)0x80095B64u));
    sVar8 = (*(short *)0x80095B64u);
    puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x46] = (u16)iVar9;
    uVar16 = 0xb;
    if (sVar8 != 0x713) {
      uVar10 = rand();
      uVar16 = 10;
      if ((uVar10 & 1) != 0) {
        uVar16 = 9;
      }
      puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    }
    func_8004EFE4((int)puVar15,uVar16);
  }
  iVar18 = *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x3a);
  iVar9 = (short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x46] * 0x10;
  psVar20 = ((u16 *)0x80087320u) + (short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x46] * 8;
  if (((iVar18 != 0) && ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < *(short *)P(((u8 *)0x8008732Au) + iVar9))) &&
     (-1 < (short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1])) {
    iVar18 = func_80029060(*(int *)P(iVar18 + 0x18) - (*((int *)P(P(*(u32 *)0x80095B54u)))),
                          *(int *)P(iVar18 + 0x20) - ((int *)P(P(*(u32 *)0x80095B54u)))[2],
                          (int)*(short *)P((*(int *)0x80095B58u) + 2));
    puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    if ((int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[3] < (int)(short)iVar18) {
      sVar8 = *(short *)P((*(int *)0x80095B58u) + 2) + 100;
    }
    else {
      if (-(int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[3] <= (int)(short)iVar18) goto LAB_80021420;
      sVar8 = *(short *)P((*(int *)0x80095B58u) + 2) + -100;
    }
    *(short *)P((*(int *)0x80095B58u) + 2) = sVar8;
    iVar18 = *(int *)P(*(int *)P(puVar15 + 0x2e) + 0x10);
    func_80028E60((int)puVar15,(u16)*(u8 *)P(iVar18 + 2),(u16)*(u8 *)P(iVar18 + 3));
  }
LAB_80021420:
  piVar11 = ((int *)P(P(*(u32 *)0x80095B54u)));
  puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
  uVar10 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0x700) * 0x10000) >> 0x10;
  if (uVar10 < 0x1a) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar10) {
    case 0:
      iVar18 = func_8001BAE8((int)((u16 *)P(P(*(u32 *)0x80095B60u))),0x700);
      puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      sVar8 = (short)iVar18;
      if (sVar8 == 0xe9) {
        func_8001EC1C(0xd);
      }
      else if (sVar8 < 0xea) {
        if (sVar8 == 0xab) {
          if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0x14) {
            iVar18 = *(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68);
            sVar8 = 100;
LAB_800215e4:
            piVar11 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(iVar18 + 0x34))),0,sVar8,-100));
            func_8002703C(0x14,piVar11);
            func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),2);
          }
        }
        else if (sVar8 < 0xac) {
          if (sVar8 == 0xaa) {
LAB_800216f8:
            func_8001EB0C(0);
          }
        }
        else if ((sVar8 == 0xac) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0x16)) {
          iVar18 = *(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68);
          sVar8 = 700;
          goto LAB_800215e4;
        }
      }
      else if (sVar8 == 0xf5) {
        uVar16 = ((u16 *)P(P(*(u32 *)0x80095B60u)))[1];
        if ((0x23 < (short)uVar16) && ((short)uVar16 < 0x42)) {
          if (uVar16 == 0x24) {
            func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x28);
          }
          FRAME(int, 48) = 0x16;
          puStack_3c = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
          piVar11 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 8))),0,-100
                                        ,-300));
          FRAME(int, 56) = *piVar11;
          FRAME(int, 60) = piVar11[1];
          FRAME(int, 64) = piVar11[2];
          func_80028F94(FRAME_ARR(short, 2, 88),*(short *)P((*(int *)0x80095B58u) + 2),100,0);
          FRAME(int, 72) = FRAME(int, 56) + FRAME_ARR(short, 2, 88)[0];
          FRAME(int, 80) = FRAME(int, 64) + FRAME(short, 92);
          FRAME(int, 76) = FRAME(int, 60);
          func_80047EFC(&FRAME(int, 48));
        }
      }
      else if (sVar8 < 0xf6) {
        if (sVar8 == 0xf1) {
          if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0x2a) {
            if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50) != 0) {
              puVar1 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50;
              *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4a);
              *(u32 *)P(puVar15 + 0x4a) = *(u32 *)P(puVar1);
              puVar15[0x50] = 0;
              puVar15[0x51] = 0;
              func_8004EFE4((int)puVar15,1);
            }
          }
          else if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 6) && (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e) != 0)) {
            puVar1 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e;
            *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4a);
            *(u32 *)P(puVar15 + 0x4a) = *(u32 *)P(puVar1);
            puVar15[0x4e] = 0;
            puVar15[0x4f] = 0;
            func_8004EFE4((int)puVar15,0);
          }
        }
      }
      else if (sVar8 == 0x1a4) goto LAB_800216f8;
      if (((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[10] & 0x80) != 0) &&
         (uVar10 = func_8001E6E4((int)psVar20), (uVar10 & 0xffff) != 0)) {
        (*(short *)0x80095B64u) = 0x702;
        if ((((*(u16 *)0x80095B52u) & 0x2000) == 0) && ((*(short *)0x80095B64u) = 0x703, ((*(u16 *)0x80095B52u) & 0x8000) == 0))
        {
          (*(short *)0x80095B64u) = 0x701;
        }
        iVar18 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar12 = 0;
          do {
            iVar18 = iVar18 + 1;
            if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar12 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu))))
            goto LAB_80021c3c;
            iVar12 = iVar18 * 0x10000;
          } while (iVar18 * 0x10000 >> 0x10 < 5);
        }
LAB_80021ca4:
        (*(short *)0x80095B66u) = 1;
        uVar10 = func_80026A3C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),(int)(*(short *)0x80095B64u),1);
        (*(short *)0x80095B66u) = 0xffff;
        goto LAB_80021cc4;
      }
      break;
    case 1:
      uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47];
      if (uVar16 == 0x2a) {
        if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0x34) {
          if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50) != 0) {
            puVar1 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50;
            *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4a);
            *(u32 *)P(puVar15 + 0x4a) = *(u32 *)P(puVar1);
            puVar15[0x50] = 0;
            puVar15[0x51] = 0;
            func_8004EFE4((int)puVar15,1);
          }
        }
        else if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) && (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e) != 0)) {
          puVar1 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e;
          *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4a);
          *(u32 *)P(puVar15 + 0x4a) = *(u32 *)P(puVar1);
          puVar15[0x4e] = 0;
          puVar15[0x4f] = 0;
          func_8004EFE4((int)puVar15,0);
        }
      }
      else if (uVar16 == 0x29) {
        func_8001EC1C(0xd);
      }
      else if (uVar16 == 0x35) {
        func_8001EB0C(1);
      }
      if (((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[10] & 0x80) != 0) &&
         (uVar10 = func_8001E6E4((int)psVar20), (uVar10 & 0xffff) != 0)) {
        (*(short *)0x80095B64u) = 0x704;
        iVar18 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar12 = 0;
          do {
            iVar18 = iVar18 + 1;
            if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar12 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu))))
            goto LAB_80021c3c;
            iVar12 = iVar18 * 0x10000;
          } while (iVar18 * 0x10000 >> 0x10 < 5);
        }
        goto LAB_80021ca4;
      }
      break;
    case 4:
      if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47] == 0x29) {
        func_8001EC1C(0xd);
      }
      else if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47] == 0x35) {
        func_8001EB0C(1);
      }
      if (((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[10] & 0x80) != 0) &&
         (uVar10 = func_8001E6E4((int)psVar20), (uVar10 & 0xffff) != 0)) {
        (*(short *)0x80095B64u) = 0x705;
        iVar18 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar12 = 0;
          do {
            iVar18 = iVar18 + 1;
            if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar12 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu))))
            goto LAB_80021c3c;
            iVar12 = iVar18 * 0x10000;
          } while (iVar18 * 0x10000 >> 0x10 < 5);
        }
        goto LAB_80021ca4;
      }
      break;
    case 5:
      if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47] == 0x29) {
        func_8001EC1C(0xd);
      }
      break;
    case 6:
      if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47] == 0x2a) {
        if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0x34) {
          uVar16 = 1;
          if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50) != 0) {
            puVar1 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50;
            *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4a);
            *(u32 *)P(puVar15 + 0x4a) = *(u32 *)P(puVar1);
            puVar15[0x50] = 0;
            puVar15[0x51] = 0;
LAB_80021a84:
            func_8004EFE4((int)puVar15,uVar16);
          }
        }
        else if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0x10) && (uVar16 = 0, *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e) != 0)) {
          puVar1 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e;
          *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4a);
          *(u32 *)P(puVar15 + 0x4a) = *(u32 *)P(puVar1);
          puVar15[0x4e] = 0;
          puVar15[0x4f] = 0;
          goto LAB_80021a84;
        }
      }
      if ((((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[10] & 0x80) != 0) && (((int)(short)(*(u16 *)0x80095B52u) & 0xa000U) != 0)) &&
         (uVar10 = func_8001E6E4((int)psVar20), (uVar10 & 0xffff) != 0)) {
        (*(short *)0x80095B64u) = 0x708;
        if (((int)(short)(*(u16 *)0x80095B52u) & 0x8000U) == 0) {
          (*(short *)0x80095B64u) = 0x707;
        }
        iVar18 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar12 = 0;
          do {
            iVar18 = iVar18 + 1;
            if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar12 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu))))
            goto LAB_80021c3c;
            iVar12 = iVar18 * 0x10000;
          } while (iVar18 * 0x10000 >> 0x10 < 5);
        }
        goto LAB_80021ca4;
      }
      break;
    case 9:
      if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47] == 0x2a) {
        if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0x2b) {
          uVar16 = 1;
          if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50) != 0) {
            puVar1 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50;
            *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4a);
            *(u32 *)P(puVar15 + 0x4a) = *(u32 *)P(puVar1);
            puVar15[0x50] = 0;
            puVar15[0x51] = 0;
LAB_80021bd4:
            func_8004EFE4((int)puVar15,uVar16);
          }
        }
        else if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0xd) && (uVar16 = 0, *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e) != 0)) {
          puVar1 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4e;
          *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x50) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x4a);
          *(u32 *)P(puVar15 + 0x4a) = *(u32 *)P(puVar1);
          puVar15[0x4e] = 0;
          puVar15[0x4f] = 0;
          goto LAB_80021bd4;
        }
      }
      if ((((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[10] & 0x80) != 0) && (((int)(short)(*(u16 *)0x80095B52u) & 0xa000U) != 0)) &&
         (uVar10 = func_8001E6E4((int)psVar20), (uVar10 & 0xffff) != 0)) {
        (*(short *)0x80095B64u) = 0x70b;
        if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
          (*(short *)0x80095B64u) = 0x70a;
        }
        iVar18 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar12 = 0;
          do {
            iVar18 = iVar18 + 1;
            if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar12 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu))))
            goto LAB_80021c3c;
            iVar12 = iVar18 * 0x10000;
          } while (iVar18 * 0x10000 >> 0x10 < 5);
        }
        goto LAB_80021ca4;
      }
      break;
    case 0xf:
      if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) && (3000 < *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x12))) {
        func_80030D0C(0xe);
      }
      if (((int)(short)(*(u16 *)0x80095B52u) & 0xf000U) != 0) {
        if (((*(u16 *)0x80095B52u) & 0x1000) == 0) {
          sVar8 = -10;
          if (((*(u16 *)0x80095B52u) & 0x4000) == 0) {
            if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
              sVar8 = 0;
              sVar17 = *(short *)P((*(int *)0x80095B58u) + 2);
              sVar19 = 10;
            }
            else {
              sVar8 = 0;
              sVar17 = *(short *)P((*(int *)0x80095B58u) + 2);
              sVar19 = -10;
            }
          }
          else {
            sVar17 = *(short *)P((*(int *)0x80095B58u) + 2);
            sVar19 = 0;
          }
        }
        else {
          sVar8 = 10;
          sVar17 = *(short *)P((*(int *)0x80095B58u) + 2);
          sVar19 = 0;
        }
        func_80028F94(FRAME_ARR(short, 2, 8),sVar17,sVar8,sVar19);
        psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
        FRAME_ARR(short, 2, 8)[0] = FRAME_ARR(short, 2, 8)[0] + (*((short *)P(P(*(u32 *)0x80095B5Cu))));
        FRAME(short, 12) = FRAME(short, 12) + ((short *)P(P(*(u32 *)0x80095B5Cu)))[2];
        iVar18 = (int)FRAME_ARR(short, 2, 8)[0];
        if (iVar18 < 0) {
          iVar18 = -iVar18;
        }
        if (iVar18 < 0x65) {
          iVar18 = (int)FRAME(short, 12);
          if (iVar18 < 0) {
            iVar18 = -iVar18;
          }
          if (iVar18 < 0x65) {
            (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = FRAME_ARR(short, 2, 8)[0];
            psVar2[2] = FRAME(short, 12);
          }
        }
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x800) != 0) {
        (*(short *)0x80095B64u) = 0x710;
        (*(short *)0x80095B66u) = 0;
        func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x1a);
        func_80033214(((int *)P(P(*(u32 *)0x80095B54u))),300,0xc,10);
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 1)) {
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xffff;
      }
      uVar16 = ((u16 *)P(P(*(u32 *)0x80095B60u)))[2];
      if (((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[2] < 0) &&
         (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = uVar16 - 1, (short)(uVar16 - 1) < -0x1e)) {
        (*(short *)0x80095B64u) = 0x803;
        (*(short *)0x80095B66u) = 0;
      }
      if ((*(short *)0x80095B64u) != 0x70f) {
        uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47];
        if (uVar16 == 2) {
          func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x20));
          iVar18 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x2c);
LAB_80021ffc:
          func_80019BAC(iVar18);
        }
        else {
          if (2 < (short)uVar16) {
            if (uVar16 != 3) goto LAB_80021fbc;
            iVar18 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 8);
            goto LAB_80021ffc;
          }
          if (uVar16 != 0) {
LAB_80021fbc:
            func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x34));
            iVar18 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x38);
            goto LAB_80021ffc;
          }
        }
        if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52) != 0) {
          func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52));
          puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
          puVar15[0x52] = 0;
          puVar15[0x53] = 0;
        }
        if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54) != 0) {
          func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54));
          puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
          puVar15[0x54] = 0;
          puVar15[0x55] = 0;
        }
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
        func_80030D0C(0);
        if ((*(short *)0x80095B64u) == 0x803) {
          return;
        }
      }
      break;
    case 0x10:
      if ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[2] < 0) {
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0;
      }
      psVar20 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
      if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) || (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0)) {
        if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x12) < 1) {
          psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu))) + 2;
          (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = (*((short *)P(P(*(u32 *)0x80095B5Cu)))) - ((*((short *)P(P(*(u32 *)0x80095B5Cu)))) >> 2);
          psVar20[2] = *psVar2 - (*psVar2 >> 2);
          return;
        }
        return;
      }
      uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47];
      if (uVar16 == 2) {
        func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x20));
        iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x2c);
LAB_800221b8:
        func_80019BAC(iVar9);
      }
      else {
        if (2 < (short)uVar16) {
          if (uVar16 != 3) goto LAB_80022178;
          iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 8);
          goto LAB_800221b8;
        }
        if (uVar16 != 0) {
LAB_80022178:
          func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x34));
          iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x38);
          goto LAB_800221b8;
        }
      }
      if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52) != 0) {
        func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52));
        puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
        puVar15[0x52] = 0;
        puVar15[0x53] = 0;
      }
      if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54) != 0) {
        func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54));
        puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
        puVar15[0x54] = 0;
        puVar15[0x55] = 0;
      }
      (*(short *)0x80095B64u) = 0x501;
      (*(short *)0x80095B66u) = 1;
      goto LAB_80022bfc;
    case 0x13:
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
        return;
      }
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
        return;
      }
      (*(short *)0x80095B64u) = 0x501;
      (*(short *)0x80095B66u) = 1;
      return;
    case 0x14:
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
        (*(u16 *)0x80095668u) = 1;
        func_80030D0C(4);
        (*(u8 *)0x80088051u) = 1;
        return;
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) &&
         (((int *)P(P(*(u32 *)0x80095B54u)))[1] == *(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x3a) + 0x1c))) {
        return;
      }
      iVar18 = *((int *)P(*(u32 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68)));
      (*(u16 *)0x80095668u) = 0;
      (*(short *)0x80095B66u) = 1;
      (*(short *)0x80095B64u) = 0x501;
      iVar9 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68))) + 0x58);
      if (-1 < iVar9) {
        (*((int *)P(P(*(u32 *)0x80095B54u)))) = (((u32 *)0x800B9D64u))[iVar9 * 0x1e];
        piVar11[2] = (((u32 *)0x800B9D6Cu))[iVar9 * 0x1e];
      }
      *(u32 *)P(iVar18 + 0x20) = 0;
      *(u32 *)P(iVar18 + 0x18) = 0;
      func_80030D0C(0);
      (*(u8 *)0x80088051u) = 1;
      return;
    }
  }
override_jmp_8002145c_case_2:
  uVar16 = ((u16 *)P(P(*(u32 *)0x80095B60u)))[2];
  if ((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[2] < 0) {
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = uVar16 + 1;
    if (uVar16 == 0xffff) {
      func_80028E60((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),
                   (u16)*(u8 *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2e) + 0x10) + 2),
                   (u16)*(u8 *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2e) + 0x10) + 3));
    }
    puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    if ((*(char *)0x80010058u) == '\0') {
      ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[9] = 0;
      puVar15[0xb] = 0;
      return;
    }
    return;
  }
  if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) || (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 1)) {
    if (*psVar20 == 0) {
      return;
    }
    if (*(short *)P(((u8 *)0x80087324u) + iVar9) < 1) {
      return;
    }
    iVar18 = *(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68);
    if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47] == 2) {
      FRAME(u32, 0) = *(u32 *)P(iVar18 + 0x20);
      FRAME(u32, 4) = *(u32 *)P(iVar18 + 0x2c);
    }
    else if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47] == 3) {
      FRAME(u32, 0) = *(u32 *)P(iVar18 + 8);
      FRAME(u32, 4) = *(u32 *)P(iVar18 + 4);
    }
    else {
      FRAME(u32, 0) = *(u32 *)P(iVar18 + 0x34);
      FRAME(u32, 4) = *(u32 *)P(iVar18 + 0x38);
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == *(u16 *)P(((u8 *)0x80087324u) + iVar9)) {
      uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x48];
      if (-1 < (short)uVar16) {
        iVar18 = func_80019A74(FRAME(u32, 0));
        iVar18 = (int)(short)iVar18;
        iVar14 = iVar18 * 0x78;
        iVar12 = (short)uVar16 * 0x18;
        uVar10 = *(u32 *)P(iVar12 + -0x7ff78410);
        uVar5 = *(u32 *)P(iVar12 + -0x7ff7840c);
        uVar6 = iVar14 + 0x800b9d77U & 3;
        puVar7 = (u32 *)P((iVar14 + 0x800b9d77U) - uVar6);
        *puVar7 = *puVar7 & -1 << ((((uVar6 + 1) * 8)) & 31) | uVar10 >> ((((3 - uVar6) * 8)) & 31);
        *(u32 *)P(((u16 *)0x800B9D74u) + iVar18 * 0x3c) = uVar10;
        uVar10 = iVar14 + 0x800b9d7bU & 3;
        puVar7 = (u32 *)P((iVar14 + 0x800b9d7bU) - uVar10);
        *puVar7 = *puVar7 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar5 >> ((((3 - uVar10) * 8)) & 31);
        *(u32 *)P(((u16 *)0x800B9D78u) + iVar18 * 0x3c) = uVar5;
        puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
        uVar4 = *(u16 *)P(((u8 *)0x80087BF6u) + iVar12);
        *(u16 *)P(((u8 *)0x800B9D82u) + iVar14) = 1;
        (((u16 *)0x800B9D80u))[iVar18 * 0x3c] = uVar4;
        (((u16 *)0x800B9D7Eu))[iVar18 * 0x3c] = uVar4;
        (((u16 *)0x800B9D7Cu))[iVar18 * 0x3c] = uVar4;
        (((u32 *)0x800B9D84u))[iVar18 * 0x1e] = puVar15;
      }
      uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x49];
      if (-1 < (short)uVar16) {
        iVar18 = func_80019A74(FRAME(u32, 4));
        iVar18 = (int)(short)iVar18;
        iVar14 = iVar18 * 0x78;
        iVar12 = (short)uVar16 * 0x18;
        uVar10 = *(u32 *)P(iVar12 + -0x7ff78410);
        uVar5 = *(u32 *)P(iVar12 + -0x7ff7840c);
        uVar6 = iVar14 + 0x800b9d77U & 3;
        puVar7 = (u32 *)P((iVar14 + 0x800b9d77U) - uVar6);
        *puVar7 = *puVar7 & -1 << ((((uVar6 + 1) * 8)) & 31) | uVar10 >> ((((3 - uVar6) * 8)) & 31);
        *(u32 *)P(((u16 *)0x800B9D74u) + iVar18 * 0x3c) = uVar10;
        uVar10 = iVar14 + 0x800b9d7bU & 3;
        puVar7 = (u32 *)P((iVar14 + 0x800b9d7bU) - uVar10);
        *puVar7 = *puVar7 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar5 >> ((((3 - uVar10) * 8)) & 31);
        *(u32 *)P(((u16 *)0x800B9D78u) + iVar18 * 0x3c) = uVar5;
        puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
        uVar4 = *(u16 *)P(((u8 *)0x80087BF6u) + iVar12);
        *(u16 *)P(((u8 *)0x800B9D82u) + iVar14) = 1;
        (((u16 *)0x800B9D80u))[iVar18 * 0x3c] = uVar4;
        (((u16 *)0x800B9D7Eu))[iVar18 * 0x3c] = uVar4;
        (((u16 *)0x800B9D7Cu))[iVar18 * 0x3c] = uVar4;
        (((u32 *)0x800B9D84u))[iVar18 * 0x1e] = puVar15;
      }
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),2);
      if (((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
        func_8001AA94(0,0xff,5,0);
      }
    }
    else if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == *(u16 *)P(((u8 *)0x80087326u) + iVar9)) {
      uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47];
      if (uVar16 == 2) {
        func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x20));
        func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x2c));
      }
      else if ((short)uVar16 < 3) {
        if (uVar16 != 0) {
LAB_80022984:
          func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x34));
          func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x38));
        }
      }
      else {
        if (uVar16 != 3) goto LAB_80022984;
        func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 8));
      }
      ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
    }
    if (((short)((u16 *)P(P(*(u32 *)0x80095B60u)))[1] < *(short *)P(((u8 *)0x80087326u) + iVar9)) &&
       (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) != 0xa0)) {
      if (*(short *)P(FRAME(u32, 0) + 0x58) != -1) {
        func_8001E888(FRAME(u32, 0));
      }
      if (*(short *)P(FRAME(u32, 4) + 0x58) != -1) {
        func_8001E888(FRAME(u32, 4));
      }
    }
    if ((short)*(u16 *)P(((u8 *)0x8008732Cu) + iVar9) < 1) {
      return;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == *(u16 *)P(((u8 *)0x8008732Cu) + iVar9)) {
      uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x48];
      if (-1 < (short)uVar16) {
        puVar13 = P(func_800384F0(FRAME(u32, 0),10));
        puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
        iVar9 = (short)uVar16 * 0x18;
        uVar10 = *(u32 *)P(iVar9 + -0x7ff78408);
        uVar5 = *(u32 *)P(iVar9 + -0x7ff78404);
        uVar6 = (int)puVar13 + 7U & 3;
        puVar7 = (u32 *)P(((int)puVar13 + 7U) - uVar6);
        *puVar7 = *puVar7 & -1 << ((((uVar6 + 1) * 8)) & 31) | uVar10 >> ((((3 - uVar6) * 8)) & 31);
        uVar6 = (u32)(puVar13 + 1) & 3;
        puVar7 = (u32 *)P((int)(puVar13 + 1) - uVar6);
        *puVar7 = *puVar7 & 0xffffffffU >> ((((4 - uVar6) * 8)) & 31) | uVar10 << uVar6 * 8;
        uVar10 = (int)puVar13 + 0xbU & 3;
        puVar7 = (u32 *)P(((int)puVar13 + 0xbU) - uVar10);
        *puVar7 = *puVar7 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar5 >> ((((3 - uVar10) * 8)) & 31);
        uVar10 = (u32)(puVar13 + 2) & 3;
        puVar7 = (u32 *)P((int)(puVar13 + 2) - uVar10);
        *puVar7 = *puVar7 & 0xffffffffU >> ((((4 - uVar10) * 8)) & 31) | uVar5 << uVar10 * 8;
        uVar10 = *(u32 *)P(iVar9 + -0x7ff78400);
        uVar5 = *(u32 *)P(iVar9 + -0x7ff783fc);
        uVar6 = (int)puVar13 + 0xfU & 3;
        puVar7 = (u32 *)P(((int)puVar13 + 0xfU) - uVar6);
        *puVar7 = *puVar7 & -1 << ((((uVar6 + 1) * 8)) & 31) | uVar10 >> ((((3 - uVar6) * 8)) & 31);
        uVar6 = (u32)(puVar13 + 3) & 3;
        puVar7 = (u32 *)P((int)(puVar13 + 3) - uVar6);
        *puVar7 = *puVar7 & 0xffffffffU >> ((((4 - uVar6) * 8)) & 31) | uVar10 << uVar6 * 8;
        uVar10 = (int)puVar13 + 0x13U & 3;
        puVar7 = (u32 *)P(((int)puVar13 + 0x13U) - uVar10);
        *puVar7 = *puVar7 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar5 >> ((((3 - uVar10) * 8)) & 31);
        uVar10 = (u32)(puVar13 + 4) & 3;
        puVar7 = (u32 *)P((int)(puVar13 + 4) - uVar10);
        *puVar7 = *puVar7 & 0xffffffffU >> ((((4 - uVar10) * 8)) & 31) | uVar5 << uVar10 * 8;
        *(u32 *)P(puVar15 + 0x52) = A(puVar13);
      }
      uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x49];
      if ((short)uVar16 < 0) {
        return;
      }
      puVar13 = P(func_800384F0(FRAME(u32, 4),10));
      puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      iVar9 = (short)uVar16 * 0x18;
      uVar10 = *(u32 *)P(iVar9 + -0x7ff78408);
      uVar5 = *(u32 *)P(iVar9 + -0x7ff78404);
      uVar6 = (int)puVar13 + 7U & 3;
      puVar7 = (u32 *)P(((int)puVar13 + 7U) - uVar6);
      *puVar7 = *puVar7 & -1 << ((((uVar6 + 1) * 8)) & 31) | uVar10 >> ((((3 - uVar6) * 8)) & 31);
      uVar6 = (u32)(puVar13 + 1) & 3;
      puVar7 = (u32 *)P((int)(puVar13 + 1) - uVar6);
      *puVar7 = *puVar7 & 0xffffffffU >> ((((4 - uVar6) * 8)) & 31) | uVar10 << uVar6 * 8;
      uVar10 = (int)puVar13 + 0xbU & 3;
      puVar7 = (u32 *)P(((int)puVar13 + 0xbU) - uVar10);
      *puVar7 = *puVar7 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar5 >> ((((3 - uVar10) * 8)) & 31);
      uVar10 = (u32)(puVar13 + 2) & 3;
      puVar7 = (u32 *)P((int)(puVar13 + 2) - uVar10);
      *puVar7 = *puVar7 & 0xffffffffU >> ((((4 - uVar10) * 8)) & 31) | uVar5 << uVar10 * 8;
      uVar10 = *(u32 *)P(iVar9 + -0x7ff78400);
      uVar5 = *(u32 *)P(iVar9 + -0x7ff783fc);
      uVar6 = (int)puVar13 + 0xfU & 3;
      puVar7 = (u32 *)P(((int)puVar13 + 0xfU) - uVar6);
      *puVar7 = *puVar7 & -1 << ((((uVar6 + 1) * 8)) & 31) | uVar10 >> ((((3 - uVar6) * 8)) & 31);
      uVar6 = (u32)(puVar13 + 3) & 3;
      puVar7 = (u32 *)P((int)(puVar13 + 3) - uVar6);
      *puVar7 = *puVar7 & 0xffffffffU >> ((((4 - uVar6) * 8)) & 31) | uVar10 << uVar6 * 8;
      uVar10 = (int)puVar13 + 0x13U & 3;
      puVar7 = (u32 *)P(((int)puVar13 + 0x13U) - uVar10);
      *puVar7 = *puVar7 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar5 >> ((((3 - uVar10) * 8)) & 31);
      uVar10 = (u32)(puVar13 + 4) & 3;
      puVar7 = (u32 *)P((int)(puVar13 + 4) - uVar10);
      *puVar7 = *puVar7 & 0xffffffffU >> ((((4 - uVar10) * 8)) & 31) | uVar5 << uVar10 * 8;
      *(u32 *)P(puVar15 + 0x54) = A(puVar13);
      return;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != *(u16 *)P(((u8 *)0x8008732Eu) + iVar9)) {
      return;
    }
    if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52) != 0) {
      func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52));
      puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      puVar15[0x52] = 0;
      puVar15[0x53] = 0;
    }
    if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54) != 0) {
      func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54));
      puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      puVar15[0x54] = 0;
      puVar15[0x55] = 0;
    }
LAB_80022bfc:
    ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
    return;
  }
  uVar16 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x47];
  if (uVar16 == 2) {
    func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x20));
    iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x2c);
  }
  else {
    if ((short)uVar16 < 3) {
      if (uVar16 == 0) goto LAB_8002254c;
    }
    else if (uVar16 == 3) {
      iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 8);
      goto LAB_80022540;
    }
    func_80019BAC(*(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x34));
    iVar9 = *(int *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 0x38);
  }
LAB_80022540:
  func_80019BAC(iVar9);
LAB_8002254c:
  if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52) != 0) {
    func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x52));
    puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    puVar15[0x52] = 0;
    puVar15[0x53] = 0;
  }
  if (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54) != 0) {
    func_800384AC(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x54));
    puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    puVar15[0x54] = 0;
    puVar15[0x55] = 0;
  }
  (*(short *)0x80095B64u) = 0x501;
  (*(short *)0x80095B66u) = 1;
  bVar3 = (*(short *)0x800953B8u) != 0;
  ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
  if (bVar3) {
    iVar18 = 0;
    iVar9 = 0;
    do {
      iVar18 = iVar18 + 1;
      if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar9 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) goto LAB_80022634;
      iVar9 = iVar18 * 0x10000;
    } while (iVar18 * 0x10000 >> 0x10 < 5);
  }
  func_80026A3C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),(int)(*(short *)0x80095B64u),(*(short *)0x80095B66u));
  (*(short *)0x80095B66u) = -1;
LAB_80022634:
  puVar1 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
  puVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
  *(short *)P((*(int *)0x80095B58u) + 2) =
       *(short *)P((*(int *)0x80095B58u) + 2) +
       (*(short *)P(*((int *)P(*(u32 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68))) + 0x52) -
       *(short *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 0xc) + 2));
  bVar3 = puVar15 == ((u16 *)P(P(*(u32 *)0x8009590Cu)));
  *(u16 *)P(*((int *)P(*(u32 *)P(*(int *)P(puVar15 + 0x2c) + 0x68))) + 0x52) =
       *(u16 *)P(*(int *)P(*(int *)P(puVar1 + 8) + 0xc) + 2);
  if (bVar3) {
    func_80030D0C(0);
  }
  ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0xb] = 0;
  return;
LAB_80021c3c:
  (*(short *)0x80095B66u) = 1;
  uVar10 = 0;
LAB_80021cc4:
  piVar11 = ((int *)P(P(*(u32 *)0x80095B54u)));
  if (((uVar10 & 0xffff) != 0) &&
     (iVar18 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68))) + 0x58), -1 < iVar18
     )) {
    (*((int *)P(P(*(u32 *)0x80095B54u)))) = (((u32 *)0x800B9D64u))[iVar18 * 0x1e];
    piVar11[2] = (((u32 *)0x800B9D6Cu))[iVar18 * 0x1e];
  }
  goto override_jmp_8002145c_case_2;
}

