/* MAIN.EXE 0x8002C000-0x8002E000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8002C064 */
int func_8002C064(void)
{
  u8 *puVar1;
  u8 uVar2;
  s32 lVar3;
  u32 uVar4;
  int *piVar5;
  u16 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  u32 uVar10;
  uVar10 = 0;
  iVar9 = *(int *)P((*(int *)0x8009567Cu) + 0x80) - *((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
  iVar8 = *(int *)P((*(int *)0x8009567Cu) + 0x84) - (((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38))))[2];
  if (*(char *)P((*(int *)0x8009567Cu) + 0x8b) == '\0') {
    uVar10 = func_8002B1A4(iVar9,iVar8);
    lVar3 = SquareRoot0(iVar9 * iVar9 + iVar8 * iVar8);
    if ((1999 < lVar3) && (iVar8 = uVar10 << 0x10, ((*(u16 *)0x8009568Cu) & 0x400) == 0)) goto LAB_8002c568;
    (*(u32 *)0x80095670u) = 600;
    if ((*(short *)0x80095678u) != 1) {
      (*(u32 *)0x80095670u) = 300;
    }
    func_8004EFE4((*(int *)0x8009567Cu),0xe);
    if (((*(short *)0x80095678u) != 1) && (uVar4 = rand(), (uVar4 & 1) != 0)) {
      *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = 1;
    }
    uVar2 = 1;
    if ((*(char *)P((*(int *)0x8009567Cu) + 0x8a) == '\0') &&
       ((0x1d < (*(short *)0x800953CCu) || (uVar2 = 2, (*(int *)0x80095774u) == 8)))) {
      uVar2 = 1;
    }
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = uVar2;
  }
  else if (*(char *)P((*(int *)0x8009567Cu) + 0x8b) == '\x01') {
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = *(char *)P((*(int *)0x8009567Cu) + 0x8a) + 1U & 0x1f;
    if ((*(u8 *)P((*(int *)0x8009567Cu) + 0x8a) & 8) != 0) {
      if (*(u8 *)P((*(int *)0x8009567Cu) + 0x8a) != 8) {
        iVar8 = (u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x10) << 0x10;
        goto LAB_8002c568;
      }
      iVar9 = (int)(*(short *)0x80095684u);
      iVar8 = iVar9;
      if (iVar9 < 0) {
        iVar8 = -iVar9;
      }
      if (iVar8 < 0x2bd) {
        iVar8 = rand();
        uVar10 = 0x1000;
        if (iVar8 != (iVar8 / 5) * 5) {
          uVar10 = rand();
          iVar8 = 0x20000000;
          if ((uVar10 & 1) == 0) goto LAB_8002c568;
          uVar10 = 0xffff8000;
        }
      }
      else {
        uVar10 = 0xffff8000;
        if (0 < iVar9) {
          uVar10 = 0x2000;
        }
      }
    }
  }
  else {
    iVar9 = func_80029060(iVar9,iVar8,(int)*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2));
    iVar8 = (int)(short)iVar9;
    uVar4 = 0x2000;
    if (0 < iVar8) {
      uVar4 = 0x8000;
    }
    if (iVar8 < 0) {
      iVar8 = -iVar8;
    }
    uVar10 = uVar4 | 0x4000;
    if (999 < iVar8) {
      uVar10 = uVar4 | 0x1000;
    }
    if (((*(u16 *)0x8009568Cu) & 0x400) != 0) {
      iVar7 = (int)(*(short *)0x80095684u);
      iVar8 = iVar7;
      if (iVar7 < 0) {
        iVar8 = -iVar7;
      }
      if ((1000 < iVar8) && (*(int *)P((*(int *)0x8009567Cu) + 0xb0) == 0)) {
        if (*(short *)P((*(int *)0x8009567Cu) + 6) == 0) {
          trap(0x1c00);
        }
        uVar4 = 0x20000000;
        if (0 < iVar7) {
          uVar4 = 0x80000000;
        }
        *(u32 *)P((*(int *)0x8009567Cu) + 0xb0) = 1000 / (int)*(short *)P((*(int *)0x8009567Cu) + 6) | uVar4;
      }
    }
    iVar8 = uVar10 << 0x10;
    if ((*(int *)0x80095680u) < 0x4075) goto LAB_8002c568;
    (*(u32 *)0x80095670u) = 600;
    if ((*(short *)0x80095678u) != 1) {
      (*(u32 *)0x80095670u) = 300;
    }
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = 0;
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = 1;
    uVar4 = rand();
    uVar6 = 10;
    if ((uVar4 & 1) != 0) {
      uVar6 = 9;
    }
    func_8004EFE4((*(int *)0x8009567Cu),uVar6);
    iVar8 = rand();
    uVar6 = *(u16 *)P(((u8 *)0x80087F58u) + (iVar8 % 2) * 2 + (*(int *)0x80095774u) * 4);
    piVar5 = ((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar9 = (u32)*(u16 *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2) + iVar9;
    *(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2) = (short)iVar9;
    iVar8 = func_80029954(uVar6,*piVar5,piVar5[1],piVar5[2],(short)((u32)(iVar9 * 0x10000) >> 0x10))
    ;
    *(u32 *)P(iVar8 + 0x74) = *(u32 *)P((*(int *)0x8009567Cu) + 0x74);
    *(u32 *)P(iVar8 + 0x60) = A(((u8 *)P(*(u32 *)0x80087EE8u)));
    *(u32 *)P(iVar8 + 100) = A(((u8 *)P(*(u32 *)0x80087F10u)));
    *(u32 *)P(iVar8 + 0x68) = A(((u8 *)P(*(u32 *)0x80087F28u)));
    puVar1 = ((u8 *)P(P(*(u32 *)0x80087F50u)));
    *(u16 *)P(iVar8 + 4) = *(u16 *)P(iVar8 + 4) | 4;
    *(u32 *)P(iVar8 + 0x6c) = A(puVar1);
    func_8002A31C(iVar8,1);
    func_80026A3C(iVar8,0x501,1);
    *(u8 *)P(iVar8 + 0x8b) = 0;
    *(u8 *)P(iVar8 + 0x8a) = 1;
    *(u16 *)P(iVar8 + 4) = *(u16 *)P(iVar8 + 4) | 0x11;
    iVar9 = rand();
    *(int *)P(iVar8 + 0x80) = *(int *)P((*(int *)0x8009567Cu) + 0x80) + (iVar9 % 5 + -2) * 500;
    iVar9 = rand();
    *(int *)P(iVar8 + 0x84) = *(int *)P((*(int *)0x8009567Cu) + 0x84) + (iVar9 % 5 + -2) * 500;
    uVar4 = rand();
    uVar6 = 10;
    if ((uVar4 & 1) != 0) {
      uVar6 = 9;
    }
    func_8004EFE4(iVar8,uVar6);
    (*(short *)0x80095922u) = (*(short *)0x80095922u) + 1;
  }
  iVar8 = uVar10 << 0x10;
LAB_8002c568:
  return iVar8 >> 0x10;
}

/* PS1 0x8002C584 */
int func_8002C584(void)
{
  u8 *puVar1;
  u16 *puVar2;
  int iVar3;
  u16 *puVar4;
  int *piVar5;
  if ((*(int *)0x80095680u) < 0x4074) {
    if ((*(short *)0x80095686u) != -2) {
      (*(short *)0x80095686u) = 0;
    }
    iVar3 = func_8002CCC8();
    iVar3 = (int)(short)iVar3;
  }
  else {
    (*(short *)0x80095686u) = -1;
    iVar3 = rand();
    piVar5 = ((int *)P(*(u32 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x1c)));
    puVar4 = (u16 *)P(func_80029954(*(u16 *)P(((u8 *)0x80087F58u) + (iVar3 % 2) * 2 + (*(int *)0x80095774u) * 4),*piVar5,
                          piVar5[1],piVar5[2],
                          *(short *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x1e) + 2) + (*(short *)0x80095684u)));
    puVar2 = ((u16 *)P(P(*(u32 *)0x8009567Cu)));
    *(u32 *)P(puVar4 + 0x3a) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x3a);
    func_80028ADC((int)puVar2);
    *(u32 *)P(puVar4 + 0x30) = A(((u8 *)P(*(u32 *)0x80087EE8u)));
    *(u32 *)P(puVar4 + 0x32) = A(((u8 *)P(*(u32 *)0x80087F10u)));
    *(u32 *)0x80095688u /*=A()*/ = puVar4 + 8;
    *(u32 *)0x8009567Cu /*=A()*/ = puVar4;
    *(u32 *)P(puVar4 + 0x34) = A(((u8 *)P(*(u32 *)0x80087F28u)));
    puVar1 = ((u8 *)P(P(*(u32 *)0x80087F50u)));
    puVar4[2] = puVar4[2] | 4;
    *(u32 *)P(puVar4 + 0x36) = A(puVar1);
    func_8002A31C((int)puVar4,1);
    func_80026A3C((int)((u16 *)P(P(*(u32 *)0x8009567Cu))),0x501,1);
    (*(u16 *)0x8009568Cu) = ((u16 *)P(P(*(u32 *)0x8009567Cu)))[2] | 2;
    iVar3 = 0;
    if (((*((u16 *)P(P(*(u32 *)0x8009567Cu)))) & 0xf0) == 0x90) {
      (*(short *)0x80095922u) = (*(short *)0x80095922u) + 1;
      (*(short *)0x80095924u) = (*(short *)0x80095924u) + -1;
      iVar3 = 0;
    }
  }
  return iVar3;
}

/* PS1 0x8002C71C */
int func_8002C71C(void)
{
  short sVar1;
  int iVar2;
  if (((*(int *)0x80095680u) < 10000) && ((*(short *)0x80095686u) != -2)) {
    (*(short *)0x80095686u) = 0;
  }
  if ((*(int *)0x8009566Cu) + (*(short *)0x80095678u) * 0x1e < (*(int *)0x80095358u)) {
    iVar2 = (int)(*(short *)0x80095684u);
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (iVar2 < 500) {
      if ((*(int *)0x80095680u) < 0xfa1) {
        if ((*(int *)0x80095680u) < 0xbb9) {
          sVar1 = 0x80;
          if ((*(int *)0x80095680u) < 2000) {
            sVar1 = 0xa0;
          }
        }
        else {
          iVar2 = func_8001A668((*(int *)0x8009567Cu) + 0x10,0x21);
          sVar1 = (short)iVar2;
        }
      }
      else {
        sVar1 = *(short *)P((*(int *)0x8009567Cu) + 0x10);
      }
      (*(int *)0x8009566Cu) = (*(int *)0x80095358u) + (*(short *)0x80095678u) * 10;
      goto LAB_8002c848;
    }
  }
  sVar1 = PSX_CALL(int, (), ((((u32 *)0x80088024u))[(int)((u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x8e) << 0x10) >> 0x14]))();
LAB_8002c848:
  return (int)sVar1;
}

/* PS1 0x8002C858 */
int func_8002C858(void)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  u32 uVar6;
  uVar6 = 0;
  iVar2 = (int)((u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x8e) << 0x10) >> 0x14;
  if (*(short *)P((*(int *)0x8009567Cu) + 2) == 7) {
    iVar3 = 3000;
    if (iVar2 == 3) {
      iVar3 = 20000;
      sVar1 = 500;
    }
    else {
      sVar1 = 0x5dc;
    }
    uVar6 = func_8002F148(iVar3,sVar1);
  }
  else {
    if (((*(short *)0x80095686u) != -2) && (((iVar2 == 3 && ((*(int *)0x80095680u) < 14000)) || ((*(int *)0x80095680u) < 10000)))
       ) {
      (*(short *)0x80095686u) = 0;
    }
    sVar1 = (short)*(u16 *)P((*(int *)0x8009567Cu) + 0x8e) >> 4;
    iVar2 = (4 - sVar1) * (int)*(short *)P((*(int *)0x8009567Cu) + 6) * 0x10000 >> 0x10;
    if (iVar2 < (*(short *)0x80095684u)) {
      uVar6 = 0x2000;
    }
    else if ((int)(*(short *)0x80095684u) < -iVar2) {
      uVar6 = 0xffff8000;
    }
    if (sVar1 == 3) {
      sVar5 = 4000;
    }
    else {
      sVar5 = (short)((u32)(((int)((u32)*(u16 *)P(((u8 *)0x80095690u) + sVar1 * 2) << 0x10) >> 0x10) -
                            ((int)((u32)*(u16 *)P(((u8 *)0x80095690u) + sVar1 * 2) << 0x10) >> 0x1f))
                     >> 1);
    }
    if ((*(int *)0x80095680u) < sVar5) {
      iVar2 = (int)(*(short *)0x80095684u);
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      if ((iVar2 < 1000) && (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) == 0)) {
        if ((*(int *)0x80095680u) < 2000) {
          iVar2 = rand();
          iVar3 = (*(short *)0x80095678u) + 1;
          if (iVar3 == 0) {
            trap(0x1c00);
          }
          if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
            trap(0x1800);
          }
          uVar6 = uVar6 | 0x80;
          if (iVar2 % iVar3 == 0) {
            uVar6 = 0xa0;
          }
        }
        else {
LAB_8002cb4c:
          uVar6 = uVar6 | 0x80;
        }
      }
      else {
        uVar6 = uVar6 | 0x4000;
      }
    }
    else if ((*(int *)0x80095680u) < *(short *)P(((u8 *)0x80095690u) + sVar1 * 2)) {
      if (sVar1 == 3) {
        if ((uVar6 & 0xffff) == 0) {
          iVar2 = rand();
          iVar3 = (int)(*(short *)0x80095678u) << 2;
          if (iVar3 == 0) {
            trap(0x1c00);
          }
          if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
            trap(0x1800);
          }
          if (iVar2 % iVar3 == 0) {
            uVar6 = 0x80;
          }
        }
      }
      else {
        iVar2 = (int)(*(short *)0x80095684u);
        if (iVar2 < 0) {
          iVar2 = -iVar2;
        }
        if ((iVar2 < 100) &&
           (sVar4 = 0x21, *(short *)P(((u8 *)0x80095690u) + sVar1 * 2) + -1000 < (*(int *)0x80095680u)))
        goto LAB_8002cc18;
        if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) == 0) {
          iVar2 = (int)(*(short *)0x80095684u);
          if (iVar2 < 0) {
            iVar2 = -iVar2;
          }
          if (iVar2 < 0x4b0) goto LAB_8002cb4c;
        }
        if (sVar5 + 500 < (*(int *)0x80095680u)) {
          uVar6 = uVar6 | 0x1000;
        }
      }
    }
    else if (*(short *)P((*(int *)0x8009567Cu) + 2) == 5) {
      if (*(short *)P((*(int *)0x8009590Cu) + 2) == 0xe) {
        uVar6 = rand();
        sVar4 = 4;
        if ((uVar6 & 1) != 0) {
          sVar4 = 3;
        }
LAB_8002cc18:
        uVar6 = func_8001A668((*(int *)0x8009567Cu) + 0x10,sVar4);
      }
      else {
        if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) == 0) {
          iVar2 = rand();
          sVar4 = 1;
          if (iVar2 == (iVar2 / 3) * 3) goto LAB_8002cc18;
        }
        func_8002D3B4();
      }
    }
    iVar2 = uVar6 << 0x10;
    if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) != 0) goto LAB_8002ccb4;
    iVar3 = rand();
    iVar2 = uVar6 << 0x10;
    if ((iVar3 != (iVar3 / 0x1e) * 0x1e) ||
       (iVar2 = uVar6 << 0x10, *(short *)P((*(int *)0x8009567Cu) + 2) != 5)) goto LAB_8002ccb4;
    func_80026A3C((*(int *)0x8009567Cu),0x713,1);
  }
  iVar2 = uVar6 << 0x10;
LAB_8002ccb4:
  return iVar2 >> 0x10;
}

/* PS1 0x8002CCC8 */
int func_8002CCC8(void)
{
  int iVar1;
  u32 uVar2;
  u16 uVar3;
  int iVar4;
  uVar3 = 0;
  if (((*(int *)0x80095680u) < 0x4074) && ((*(short *)0x80095686u) != -2)) {
    (*(short *)0x80095686u) = 0;
  }
  if ((*(short *)0x80095684u) < 1) {
    if ((*(short *)0x80095684u) < 0) {
      uVar3 = 0x2000;
    }
  }
  else {
    uVar3 = 0x8000;
  }
  iVar1 = (int)(*(short *)0x80095684u);
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (iVar1 < 1000) {
    uVar3 = uVar3 | 0x4000;
  }
  else {
    uVar3 = uVar3 | 0x1000;
  }
  if (((*(u16 *)0x8009568Cu) & 0x400) != 0) {
    iVar4 = (int)(*(short *)0x80095684u);
    iVar1 = iVar4;
    if (iVar4 < 0) {
      iVar1 = -iVar4;
    }
    if ((1000 < iVar1) && (*(int *)P((*(int *)0x8009567Cu) + 0xb0) == 0)) {
      if (*(short *)P((*(int *)0x8009567Cu) + 6) == 0) {
        trap(0x1c00);
      }
      uVar2 = 0x80000000;
      if (0 < iVar4) {
        uVar2 = 0x20000000;
      }
      *(u32 *)P((*(int *)0x8009567Cu) + 0xb0) = 1000 / (int)*(short *)P((*(int *)0x8009567Cu) + 6) | uVar2;
    }
  }
  return (int)(short)uVar3;
}

/* PS1 0x8002CDE0 */
int func_8002CDE0(void)
{
  int iVar1;
  s32 lVar2;
  int iVar3;
  u32 uVar4;
  uVar4 = 0;
  if (*(short *)P((*(int *)0x8009567Cu) + 2) == 7) {
    iVar1 = func_8002F148(4000,500);
    iVar1 = iVar1 << 0x10;
  }
  else {
    if (((*(int *)0x80095680u) < 10000) && ((*(short *)0x80095686u) != -2)) {
      (*(short *)0x80095686u) = 0;
    }
    if ((int)((u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x8e) << 0x10) >> 0x14 == 3) {
      iVar1 = func_8002C858();
      iVar1 = iVar1 << 0x10;
    }
    else {
      iVar3 = *(int *)P((*(int *)0x8009567Cu) + 0x78) - *((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
      iVar1 = *(int *)P((*(int *)0x8009567Cu) + 0x7c) - (((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38))))[2];
      lVar2 = SquareRoot0(iVar3 * iVar3 + iVar1 * iVar1);
      if (*(char *)P((*(int *)0x8009567Cu) + 0x89) == '\0') {
        if (((*(u16 *)0x8009568Cu) & 0x4000) != 0) {
          *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = 1;
        }
        if (lVar2 < 2000) {
          if ((*(u16 *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) & 7) == 0) {
            if ((*(short *)0x80095684u) < 0x1f5) {
              if ((*(short *)0x80095684u) < -500) {
                uVar4 = 0xffff8000;
              }
              else {
                iVar1 = rand();
                if (iVar1 == (iVar1 / 10) * 10) {
                  func_80026A3C((*(int *)0x8009567Cu),0x713,1);
                  *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = 1;
                }
              }
            }
            else {
              uVar4 = 0x2000;
            }
          }
          else {
            uVar4 = (u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x10);
          }
          iVar1 = uVar4 << 0x10;
          if (3999 < (*(int *)0x80095680u)) goto LAB_8002d10c;
          iVar1 = (int)(*(short *)0x80095684u);
          if (iVar1 < 0) {
            iVar1 = -iVar1;
          }
          if (iVar1 < 100) {
            uVar4 = func_8001A668((*(int *)0x8009567Cu) + 0x10,0x21);
          }
          else if (iVar1 < 1000) {
            uVar4 = uVar4 | 0x80;
          }
          *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = 1;
        }
        else {
          uVar4 = func_8002B1A4(iVar3,iVar1);
          if (((*(u16 *)0x8009568Cu) & 0x400) != 0) {
            *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = 1;
          }
          iVar1 = uVar4 << 0x10;
          if ((*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) != 0) ||
             (iVar1 = uVar4 << 0x10, 2999 < (*(int *)0x80095680u))) goto LAB_8002d10c;
          iVar3 = (int)(*(short *)0x80095684u);
          if (iVar3 < 0) {
            iVar3 = -iVar3;
          }
          iVar1 = uVar4 << 0x10;
          if (999 < iVar3) goto LAB_8002d10c;
          uVar4 = uVar4 | 0x80;
        }
      }
      else {
        uVar4 = PSX_CALL(int, (), ((((u32 *)0x80088024u))[(int)((u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x8e) << 0x10) >> 0x14]))();
        if ((*(int *)0x80095680u) < 4000) {
          *(char *)P((*(int *)0x8009567Cu) + 0x8a) = *(char *)P((*(int *)0x8009567Cu) + 0x8a) + '\x01';
          iVar1 = uVar4 << 0x10;
          if ((*(char *)P((*(int *)0x8009567Cu) + 0x8a) == '\0') && (iVar1 = uVar4 << 0x10, 4000 < lVar2)) {
            *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = 0;
          }
          goto LAB_8002d10c;
        }
      }
      iVar1 = uVar4 << 0x10;
    }
  }
LAB_8002d10c:
  return iVar1 >> 0x10;
}

/* PS1 0x8002D12C */
int func_8002D12C(void)
{
  int iVar1;
  u32 uVar2;
  if (((*(int *)0x80095680u) < 10000) && ((*(short *)0x80095686u) != -2)) {
    (*(short *)0x80095686u) = 0;
  }
  if (*(short *)P((*(int *)0x8009567Cu) + 2) == 7) {
    *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = 0;
    iVar1 = (*(int *)0x8009567Cu);
    *(u32 *)P((*(int *)0x8009567Cu) + 0x84) = 0;
    *(u32 *)P(iVar1 + 0x80) = 0;
    iVar1 = func_8002F148(3000,0x5dc);
    iVar1 = iVar1 << 0x10;
  }
  else {
    if (*(char *)P((*(int *)0x8009567Cu) + 0x89) == '\0') {
      iVar1 = (int)(*(short *)0x80095684u);
      if (iVar1 < 0) {
        iVar1 = -iVar1;
      }
      if (iVar1 < 1000) {
        uVar2 = func_8002B1A4(0,0);
        uVar2 = uVar2 & 0xe000 | 0x4000;
      }
      else {
        uVar2 = func_8002B384(5000);
      }
      if (((*(int *)0x80095680u) < 2000) && (iVar1 = rand(), iVar1 == (iVar1 / 0x1e) * 0x1e)) {
        uVar2 = uVar2 | 0x40;
      }
      if (((*(int *)0x80095680u) < 0xfa1) && (iVar1 = uVar2 << 0x10, ((*(u16 *)0x8009568Cu) & 0x400) == 0))
      goto LAB_8002d29c;
      *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = 1;
    }
    else {
      uVar2 = PSX_CALL(int, (), ((((u32 *)0x80088024u))[(int)((u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x8e) << 0x10) >> 0x14]))();
    }
    iVar1 = uVar2 << 0x10;
  }
LAB_8002d29c:
  return iVar1 >> 0x10;
}

/* PS1 0x8002D2B0 */
int func_8002D2B0(void)
{
  u32 uVar1;
  int iVar2;
  int iVar3;
  uVar1 = func_8002B1A4(0,0);
  if (((*(int *)0x80095680u) < 10000) && ((*(short *)0x80095686u) != -2)) {
    (*(short *)0x80095686u) = 0;
  }
  if (((*((u16 *)P(P(*(u32 *)0x8009567Cu)))) & 0xf0) == 0x90) {
    (*(u16 *)0x8009568Cu) = (*(u16 *)0x8009568Cu) | 0x10;
  }
  iVar2 = (int)((u32)((u16 *)P(P(*(u32 *)0x8009567Cu)))[0x47] << 0x10) >> 0x14;
  if (iVar2 == 3) {
    uVar1 = uVar1 & 0xffffa000;
    iVar3 = (int)(*(short *)0x80095684u);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    if (100 < iVar3) {
      iVar3 = uVar1 << 0x10;
      goto LAB_8002d3a0;
    }
  }
  iVar3 = uVar1 << 0x10;
  if ((*(int *)0x80095680u) < *(short *)P(((u8 *)0x80095698u) + ((iVar2 << 0x10) >> 0xf))) {
    (*(u16 *)0x8009568Cu) = (*(u16 *)0x8009568Cu) | 0x10;
    iVar3 = (uVar1 | 0x80) << 0x10;
  }
LAB_8002d3a0:
  return iVar3 >> 0x10;
}

/* PS1 0x8002D3B4 */
void func_8002D3B4(void)
{
  int iVar1;
  u32 uVar2;
  if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) != 0) {
    return;
  }
  if (*(short *)P((*(int *)0x8009567Cu) + 2) != 5) {
    return;
  }
  if ((*(char *)P((*(int *)0x8009567Cu) + 0xb7) != '\0') &&
     ((int)*(short *)P((*(int *)0x8009567Cu) + 8) < ((int)*(short *)P((*(int *)0x8009567Cu) + 10) / 3) * 0x10000 >> 0x10
     )) {
    func_800469F4((*(int *)0x8009567Cu),3);
    return;
  }
  if (*(char *)P((*(int *)0x8009567Cu) + 0xb5) != '\0') {
    iVar1 = (int)(*(short *)0x80095684u);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    uVar2 = 0xe00;
    if (iVar1 < 100) goto LAB_8002d4a8;
  }
  if (*(char *)P((*(int *)0x8009567Cu) + 0xb8) == '\0') {
    return;
  }
  iVar1 = (int)(*(short *)0x80095684u);
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  uVar2 = 0xf02;
  if (299 < iVar1) {
    return;
  }
LAB_8002d4a8:
  func_80026A3C((*(int *)0x8009567Cu),uVar2,1);
  return;
}

/* PS1 0x8002D4C0 */
int func_8002D4C0(void)
{
  u16 uVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
  u16 *puVar5;
  short sVar6;
  short *psVar7;
  u32 uVar8;
  uVar8 = 0;
  if (((*((u16 *)P(P(*(u32 *)0x8009567Cu)))) & 0xf0) == 0xa0) {
    iVar2 = func_8002E838();
    iVar2 = iVar2 << 0x10;
    goto LAB_8002daf8;
  }
  if (((u16 *)P(P(*(u32 *)0x8009567Cu)))[1] != 7) {
    if (((u16 *)P(P(*(u32 *)0x8009567Cu)))[1] == 9) {
      return 0;
    }
    psVar7 = ((short *)P(*(u32 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x2e)));
    if (*psVar7 == 0x500) {
      iVar2 = rand();
      iVar4 = (*(short *)0x80095678u) + 1;
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar2 == -0x80000000)) {
        trap(0x1800);
      }
      return (u32)(iVar2 % iVar4 != 0) << 0xe;
    }
    if ((char)((u16 *)P(P(*(u32 *)0x8009567Cu)))[0x44] == '\0') {
      if ((*(int *)0x80095680u) < 0x9c4) {
        iVar4 = (int)(*(short *)0x80095684u);
        iVar2 = iVar4;
        if (iVar4 < 0) {
          iVar2 = -iVar4;
        }
        if (0x5db < iVar2) goto LAB_8002d6b0;
        if ((psVar7[1] & 0xfU) != 0) {
          return 0;
        }
        if (iVar4 < 0x1f5) {
          if (iVar4 < -500) {
            uVar8 = 0xffff8000;
          }
        }
        else {
          uVar8 = 0x2000;
        }
        uVar8 = uVar8 | 0x80;
      }
      else {
LAB_8002d6b0:
        uVar8 = func_8002B384(2000);
        if ((uVar8 & 0xffff) == 0) {
          *(u8 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x44) = 1;
        }
        if (4000 < (*(int *)0x80095680u)) {
          iVar2 = (int)(*(short *)0x80095684u);
          if (iVar2 < 0) {
            iVar2 = -iVar2;
          }
          if ((iVar2 < 100) && (iVar2 = rand(), iVar2 == (iVar2 / 5) * 5)) {
            uVar8 = 0x1040;
          }
        }
        iVar2 = uVar8 << 0x10;
        if (((*(u16 *)0x8009568Cu) & 0x4000) == 0) goto LAB_8002daf8;
      }
      *(u8 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x44) = 1;
    }
    else if ((psVar7[1] & 0xfU) == 0) {
      if ((*(int *)0x80095680u) < 0xfa1) {
        if (((*(u16 *)0x8009568Cu) & 0x400) != 0) {
          *(u8 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x44) = 0;
        }
        if ((*(short *)0x80095684u) < 0x1f5) {
          if ((*(short *)0x80095684u) < -500) {
            uVar8 = 0xffff8000;
          }
        }
        else {
          uVar8 = 0x2000;
        }
        if ((*(int *)0x80095680u) - 0x5ddU < 0x9c3) {
          iVar2 = (int)(*(short *)0x80095684u);
          if (iVar2 < 0) {
            iVar2 = -iVar2;
          }
          if (iVar2 < 1000) {
            iVar2 = rand();
            iVar4 = (*(short *)0x80095678u) + 1;
            if (iVar4 == 0) {
              trap(0x1c00);
            }
            if ((iVar4 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            if ((iVar2 % iVar4 == 0) && ((*(int *)0x8009566Cu) < (*(int *)0x80095358u))) {
              (*(int *)0x8009566Cu) = (*(int *)0x80095358u) + (*(short *)0x80095678u) * 10;
              iVar2 = rand();
              if (iVar2 == (iVar2 / 3) * 3) {
                uVar8 = 0x4000;
              }
              iVar2 = (uVar8 | 0x80) << 0x10;
              goto LAB_8002daf8;
            }
          }
        }
        iVar4 = (int)(*(short *)0x80095684u);
        iVar2 = iVar4;
        if (iVar4 < 0) {
          iVar2 = -iVar4;
        }
        if (iVar2 < 0x5dd) {
          if ((*(int *)0x80095680u) < 0xbb9) {
            if ((*(int *)0x80095680u) < 0x5dc) {
              if (iVar4 < 0x12d) {
                sVar6 = 4;
                if (iVar4 < -300) {
                  puVar5 = ((u16 *)P(P(*(u32 *)0x8009567Cu))) + 8;
                  goto LAB_8002dae8;
                }
                uVar8 = uVar8 | 0x80;
                if ((*(int *)0x80095680u) < 1000) {
                  uVar8 = rand();
                  iVar2 = 0xa00000;
                  if ((uVar8 & 1) == 0) goto LAB_8002daf8;
                  uVar8 = 0x4040;
                }
                goto LAB_8002daf4;
              }
              sVar6 = 3;
            }
            else {
              uVar3 = rand();
              iVar2 = uVar8 << 0x10;
              if ((uVar3 & 1) == 0) goto LAB_8002daf8;
              if ((*(short *)0x80095684u) < 0x65) {
                sVar6 = 3;
                if ((*(short *)0x80095684u) < -100) {
                  puVar5 = ((u16 *)P(P(*(u32 *)0x8009567Cu))) + 8;
                  goto LAB_8002dae8;
                }
                sVar6 = 2;
              }
              else {
                sVar6 = 4;
              }
            }
LAB_8002dae4:
            puVar5 = ((u16 *)P(P(*(u32 *)0x8009567Cu))) + 8;
          }
          else {
            if ((199 < iVar2) || ((*(int *)0x80095680u) < 0xdad)) {
              uVar8 = uVar8 | 0x1000;
              goto LAB_8002daf4;
            }
            uVar3 = rand();
            sVar6 = 1;
            if ((uVar3 & 1) == 0) {
              uVar3 = rand();
              sVar6 = 0x21;
              if ((uVar3 & 1) == 0) {
                func_8002D3B4();
                iVar2 = uVar8 << 0x10;
                goto LAB_8002daf8;
              }
              puVar5 = ((u16 *)P(P(*(u32 *)0x8009567Cu))) + 8;
            }
            else {
              puVar5 = ((u16 *)P(P(*(u32 *)0x8009567Cu))) + 8;
            }
          }
LAB_8002dae8:
          uVar8 = func_8001A668((int)puVar5,sVar6);
        }
        else {
          uVar8 = uVar8 | 0x4000;
        }
      }
      else {
        *(u8 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x44) = 0;
        puVar5 = ((u16 *)P(P(*(u32 *)0x8009567Cu)));
        puVar5[0x42] = 0;
        puVar5[0x43] = 0;
        puVar5[0x40] = 0;
        puVar5[0x41] = 0;
        func_8002D3B4();
        iVar2 = 0;
        if ((*(int *)0x80095680u) < 0x1389) goto LAB_8002daf8;
        uVar8 = 0x1040;
      }
    }
    else {
      uVar1 = ((u16 *)P(P(*(u32 *)0x8009567Cu)))[8];
      iVar2 = (u32)uVar1 << 0x10;
      if (0x5db < (*(int *)0x80095680u)) goto LAB_8002daf8;
      iVar2 = (int)(*(short *)0x80095684u);
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      if (iVar2 < 1000) {
        uVar8 = 0x4000;
      }
      else {
        if (iVar2 < 0x5dd) {
          iVar4 = rand();
          iVar2 = (u32)uVar1 << 0x10;
          if (iVar4 != (iVar4 / 0x1e) * 0x1e) goto LAB_8002daf8;
          sVar6 = 0x21;
          goto LAB_8002dae4;
        }
        puVar5 = ((u16 *)P(P(*(u32 *)0x8009567Cu))) + 8;
        if ((*(int *)0x80095680u) < 1000) {
          sVar6 = 1;
          goto LAB_8002dae8;
        }
        uVar8 = 0x1000;
      }
    }
LAB_8002daf4:
    iVar2 = uVar8 << 0x10;
    goto LAB_8002daf8;
  }
  if (*(short *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x2e) + 2) ==
      *(short *)P(((u8 *)0x80087328u) + (short)((u16 *)P(P(*(u32 *)0x8009567Cu)))[0x46] * 0x10)) {
    if ((*(int *)0x80095680u) < 2000) {
      iVar2 = (int)(*(short *)0x80095684u);
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      if (999 < iVar2) goto LAB_8002d56c;
    }
    else {
LAB_8002d56c:
      uVar8 = rand();
      uVar3 = 0;
      if ((uVar8 & 1) == 0) goto LAB_8002d5b4;
    }
    if ((*(short *)0x80095684u) < 0x12d) {
      uVar3 = 0x80;
      if (-0x12d < (*(short *)0x80095684u)) goto LAB_8002d5b4;
      uVar3 = 0xffff8000;
    }
    else {
      uVar3 = 0x2000;
    }
    uVar3 = uVar3 | 0x80;
  }
  else {
    uVar3 = 0;
  }
LAB_8002d5b4:
  iVar2 = uVar3 << 0x10;
LAB_8002daf8:
  return iVar2 >> 0x10;
}

/* PS1 0x8002DB0C */
int func_8002DB0C(void)
{
  int iVar1;
  u32 uVar2;
  int iVar3;
  short sVar4;
  u32 uVar5;
  uVar5 = 0;
  if (*(short *)P((*(int *)0x8009567Cu) + 2) != 7) {
    if (*(short *)P((*(int *)0x8009567Cu) + 2) == 9) {
      return 0;
    }
    if (*((short *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))) == 0x500) {
      iVar1 = rand();
      iVar3 = (*(short *)0x80095678u) + 1;
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
        trap(0x1800);
      }
      return (u32)(iVar1 % iVar3 != 0) << 0xe;
    }
    if (*(char *)P((*(int *)0x8009567Cu) + 0x88) == '\0') {
      uVar5 = func_8002B384(3000);
      if (((uVar5 & 0xffff) == 0) || (((*(u16 *)0x8009568Cu) & 0x4000) != 0)) {
        *(u8 *)P((*(int *)0x8009567Cu) + 0x88) = 1;
      }
      iVar1 = uVar5 << 0x10;
      if ((*(int *)0x80095680u) < 0x1389) goto LAB_8002e064;
      iVar3 = (int)(*(short *)0x80095684u);
      if (iVar3 < 0) {
        iVar3 = -iVar3;
      }
      iVar1 = uVar5 << 0x10;
      if (99 < iVar3) goto LAB_8002e064;
      iVar3 = rand();
      iVar1 = uVar5 << 0x10;
      if (iVar3 != (iVar3 / 5) * 5) goto LAB_8002e064;
      uVar5 = 0x1040;
    }
    else if (((((short *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))))[1] & 0xfU) == 0) {
      if (5000 < (*(int *)0x80095680u)) {
        *(u8 *)P((*(int *)0x8009567Cu) + 0x88) = 0;
        iVar1 = (*(int *)0x8009567Cu);
        *(u32 *)P((*(int *)0x8009567Cu) + 0x84) = 0;
        *(u32 *)P(iVar1 + 0x80) = 0;
        func_8002D3B4();
        return 0;
      }
      if (((*(u16 *)0x8009568Cu) & 0x400) != 0) {
        *(u8 *)P((*(int *)0x8009567Cu) + 0x88) = 0;
      }
      if ((*(short *)0x80095684u) < 0x1f5) {
        if ((*(short *)0x80095684u) < -500) {
          uVar5 = 0xffff8000;
        }
      }
      else {
        uVar5 = 0x2000;
      }
      if ((*(int *)0x80095680u) - 0x3e9U < 1999) {
        iVar1 = (int)(*(short *)0x80095684u);
        if (iVar1 < 0) {
          iVar1 = -iVar1;
        }
        if (iVar1 < 0x4b0) {
          iVar1 = rand();
          iVar3 = (*(short *)0x80095678u) + 1;
          if (iVar3 == 0) {
            trap(0x1c00);
          }
          if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
            trap(0x1800);
          }
          if ((iVar1 % iVar3 == 0) && ((*(int *)0x8009566Cu) < (*(int *)0x80095358u))) {
            (*(int *)0x8009566Cu) = (*(int *)0x80095358u) + (*(short *)0x80095678u) * 10;
            iVar1 = rand();
            if (iVar1 == (iVar1 / 3) * 3) {
              uVar5 = 0x4000;
            }
            iVar1 = (uVar5 | 0x80) << 0x10;
            goto LAB_8002e064;
          }
        }
      }
      iVar1 = (int)(*(short *)0x80095684u);
      if (iVar1 < 0) {
        iVar1 = -iVar1;
      }
      if ((iVar1 < 0x3e9) && (1999 < (*(int *)0x80095680u))) {
        if ((*(int *)0x80095680u) < 0xbb9) {
          uVar2 = rand();
          iVar1 = uVar5 << 0x10;
          if ((uVar2 & 1) == 0) goto LAB_8002e064;
          if ((*(short *)0x80095684u) < 0x65) {
            sVar4 = 3;
            if (-0x65 < (*(short *)0x80095684u)) goto LAB_8002e060;
          }
          else {
            sVar4 = 4;
          }
        }
        else {
          uVar5 = uVar5 | 0x1000;
          if ((*(int *)0x80095680u) < 0xfa1) goto LAB_8002e060;
          uVar2 = rand();
          sVar4 = 1;
          if ((uVar2 & 1) == 0) {
            iVar1 = (int)(*(short *)0x80095684u);
            if (iVar1 < 0) {
              iVar1 = -iVar1;
            }
            sVar4 = 0x21;
            if (499 < iVar1) {
              func_8002D3B4();
              iVar1 = uVar5 << 0x10;
              goto LAB_8002e064;
            }
          }
        }
LAB_8002e054:
        uVar5 = func_8001A668((*(int *)0x8009567Cu) + 0x10,sVar4);
      }
      else if ((*(int *)0x80095680u) < 1000) {
        iVar3 = rand();
        iVar1 = iVar3;
        if (iVar3 < 0) {
          iVar1 = iVar3 + 3;
        }
        iVar3 = iVar3 + (iVar1 >> 2) * -4;
        if (iVar3 == 1) {
          uVar5 = 0xa0;
        }
        else if (iVar3 < 2) {
          if (iVar3 != 0) {
            return (int)(short)uVar5;
          }
          uVar5 = 0x4040;
        }
        else {
          if (iVar3 == 2) {
            sVar4 = 2;
            goto LAB_8002e054;
          }
          if (iVar3 != 3) {
            return (int)(short)uVar5;
          }
          uVar5 = uVar5 | 0x80;
        }
      }
      else {
        uVar5 = uVar5 | 0x4000;
      }
    }
    else {
      iVar1 = (u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x10) << 0x10;
      if (1999 < (*(int *)0x80095680u)) goto LAB_8002e064;
      iVar3 = (int)(*(short *)0x80095684u);
      if (iVar3 < 0) {
        iVar3 = -iVar3;
      }
      if (iVar3 < 1000) {
        uVar5 = 0x4000;
      }
      else {
        iVar1 = (u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x10) << 0x10;
        if (iVar3 < 0x5dd) goto LAB_8002e064;
        uVar5 = 0x1000;
      }
    }
LAB_8002e060:
    iVar1 = uVar5 << 0x10;
    goto LAB_8002e064;
  }
  uVar5 = 0;
  if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) ==
      *(short *)P(((u8 *)0x80087328u) + *(short *)P((*(int *)0x8009567Cu) + 0x8c) * 0x10)) {
    if ((*(int *)0x80095680u) < 2000) {
      iVar1 = (int)(*(short *)0x80095684u);
      if (iVar1 < 0) {
        iVar1 = -iVar1;
      }
      if (499 < iVar1) goto LAB_8002db8c;
    }
    else {
LAB_8002db8c:
      uVar2 = rand();
      uVar5 = 0;
      if ((uVar2 & 1) == 0) goto LAB_8002dbd4;
    }
    if ((*(short *)0x80095684u) < 0x12d) {
      uVar5 = 0x80;
      if (-0x12d < (*(short *)0x80095684u)) goto LAB_8002dbd4;
      uVar5 = 0xffff8000;
    }
    else {
      uVar5 = 0x2000;
    }
    uVar5 = uVar5 | 0x80;
  }
LAB_8002dbd4:
  iVar1 = uVar5 << 0x10;
LAB_8002e064:
  return iVar1 >> 0x10;
}

