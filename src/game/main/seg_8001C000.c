/* MAIN.EXE 0x8001C000-0x8001E000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8001C254 */
u32 func_8001C254(void)
{
  int bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  iVar2 = (*(int *)0x80095B4Cu);
  if ((*(short *)0x80095B64u) == 0x803) {
    return 1;
  }
  if ((*(short *)0x80095B64u) == 0x70f) {
    return 0;
  }
  if ((*(short *)P((*(int *)0x80095B4Cu) + 2) == 9) && (0 < *(int *)P((*(int *)0x80095B4Cu) + 0x24))) {
    return 1;
  }
  if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x20) != 0) {
    return 0;
  }
  if (*(int *)P((*(int *)0x80095B4Cu) + 0x24) < 0x3e9) {
    return 0;
  }
  uVar5 = (int)((*(u16 *)P((*(int *)0x80095B4Cu) + 2) - 4) * 0x10000) >> 0x10;
  if (uVar5 < 0xe) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar5) {
    case 0:
    case 6:
      return 0;
    case 7:
      if (*(short *)P((*(int *)0x80095B60u) + 4) == 0) {
        return 0;
      }
      goto LAB_8001c334;
    }
  }
LAB_8001c334:
  *(u16 *)P((*(int *)0x80095B60u) + 8) = 0x7fff;
  piVar3 = ((int *)P(P(*(u32 *)0x80095B54u)));
  (*((int *)P(P(*(u32 *)0x80095B54u)))) =
       (*((int *)P(P(*(u32 *)0x80095B54u)))) +
       ((int)*(short *)P(iVar2 + 0xc) *
        (int)*(short *)P(((u8 *)0x800848D8u) + (u32)*(u8 *)P(iVar2 + 0x2f) * 4) >> 2);
  (*(short *)0x80095B66u) = 0;
  (*(short *)0x80095B64u) = 0x803;
  bVar1 = (*(short *)0x800953B8u) != 0;
  piVar3[2] = piVar3[2] +
              ((int)*(short *)P(iVar2 + 0xc) *
               (int)*(short *)P(((u8 *)0x800848DAu) + (u32)*(u8 *)P(iVar2 + 0x2f) * 4) >> 2);
  if (bVar1) {
    iVar6 = 0;
    iVar4 = 0;
    do {
      iVar6 = iVar6 + 1;
      if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar4 >> 0xd)) == iVar2) goto LAB_8001c424;
      iVar4 = iVar6 * 0x10000;
    } while (iVar6 * 0x10000 >> 0x10 < 5);
  }
  func_80026A3C((*(int *)0x80095B4Cu),(int)(*(short *)0x80095B64u),(*(short *)0x80095B66u));
  (*(short *)0x80095B66u) = -1;
LAB_8001c424:
  if (*(short *)P((*(int *)0x80095B4Cu) + 2) == 0xb) {
    *(short *)P((*(int *)0x80095B60u) + 2) = *(short *)P((*(int *)0x80095B60u) + 2) >> 2;
  }
  func_80026E54(3);
  return 0xffffffff;
}

/* PS1 0x8001C474 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_8001C474(void)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int *piVar1;
  u16 *puVar2;
  int *piVar3;
  u16 uVar4;
  int iVar5;
  u16 uVar6;
  int iVar7;
  int iVar8;
  if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) == 0xa0) {
    return 0;
  }
  if (((0 < *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x12)) && ((*(short *)0x80095B64u) != 0x901)) &&
     (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x57] != 0xb)) {
    iVar7 = ((int *)P(P(*(u32 *)0x80095B54u)))[1] - (int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7];
    func_80028F94(FRAME_ARR(u16, 2, 0),*(short *)P((*(int *)0x80095B58u) + 2),(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[6] >> 1,0);
    iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))) + (int)(short)FRAME_ARR(u16, 2, 0)[0],iVar7 + -0x122,
                         ((int *)P(P(*(u32 *)0x80095B54u)))[2] + (int)(short)FRAME(u16, 4),0);
    if (iVar5 < ((int *)P(P(*(u32 *)0x80095B54u)))[1]) {
      iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))) - (int)(short)FRAME_ARR(u16, 2, 0)[0],iVar7 + -0x122,
                           ((int *)P(P(*(u32 *)0x80095B54u)))[2] - (int)(short)FRAME(u16, 4),0);
      piVar1 = ((int *)P(P(*(u32 *)0x80095B54u)));
      if (iVar5 == -0x80000000) {
        return 0;
      }
      if (iVar5 <= ((int *)P(P(*(u32 *)0x80095B54u)))[1]) {
        return 0;
      }
      (*((int *)P(P(*(u32 *)0x80095B54u)))) = (*((int *)P(P(*(u32 *)0x80095B54u)))) - ((int)((u32)FRAME_ARR(u16, 2, 0)[0] << 0x10) >> 0x11);
      piVar1[2] = piVar1[2] - ((int)((u32)FRAME(u16, 4) << 0x10) >> 0x11);
    }
    else {
      iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))),iVar7 + -300,((int *)P(P(*(u32 *)0x80095B54u)))[2],0);
      if (iVar5 < ((int *)P(P(*(u32 *)0x80095B54u)))[1] - (int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7]) {
        return 0;
      }
      func_80028F94(FRAME_ARR(u16, 2, 0),*(short *)P((*(int *)0x80095B58u) + 2),((short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[6] >> 1) + 300,0);
      iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))) + (int)(short)FRAME_ARR(u16, 2, 0)[0],iVar7 + -400,
                           ((int *)P(P(*(u32 *)0x80095B54u)))[2] + (int)(short)FRAME(u16, 4),2);
      puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      if ((iVar5 != -0x80000000) && (iVar5 < 0x191)) {
        ((int *)P(P(*(u32 *)0x80095B54u)))[1] = ((int *)P(P(*(u32 *)0x80095B54u)))[1] + -0x69 + iVar5;
        if (puVar2[1] == 10) {
          return 1;
        }
        uVar6 = *(u16 *)P((*(int *)0x80095B58u) + 2);
        if (((uVar6 & 0xff) != 0) && (uVar4 = uVar6 & 0x200, uVar6 = uVar6 & 0xc00, uVar4 != 0)) {
          uVar6 = uVar6 + 0x400;
        }
        func_80028F94(FRAME_ARR(u16, 2, 0),uVar6,((short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[6] >> 1) + 300,0);
        iVar8 = (((int *)P(P(*(u32 *)0x80095B54u)))[1] - (int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7]) + -400;
        iVar7 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))) + (int)(short)FRAME_ARR(u16, 2, 0)[0],iVar8,
                             ((int *)P(P(*(u32 *)0x80095B54u)))[2] + (int)(short)FRAME(u16, 4),2);
        puVar2 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
        if ((iVar7 == -0x80000000) || (400 < iVar7)) {
          ((int *)P(P(*(u32 *)0x80095B54u)))[1] = (((int *)P(P(*(u32 *)0x80095B54u)))[1] + 5) - iVar5;
          return 0;
        }
        *(u16 *)P((*(int *)0x80095B58u) + 2) = uVar6;
        func_80028F94(FRAME_ARR(u16, 2, 0),uVar6,((short)puVar2[6] >> 1) + 100,0);
        iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),(*((int *)P(P(*(u32 *)0x80095B54u)))) + (int)(short)FRAME_ARR(u16, 2, 0)[0],iVar8,
                             ((int *)P(P(*(u32 *)0x80095B54u)))[2] + (int)(short)FRAME(u16, 4),2);
        if ((iVar5 != -0x80000000) && (iVar5 < 0x191)) {
          func_80028F94(FRAME_ARR(u16, 2, 0),*(short *)P((*(int *)0x80095B58u) + 2),-200,0);
          piVar3 = ((int *)P(P(*(u32 *)0x80095B54u)));
          piVar1 = ((int *)P(P(*(u32 *)0x80095B54u))) + 1;
          (*((int *)P(P(*(u32 *)0x80095B54u)))) = (*((int *)P(P(*(u32 *)0x80095B54u)))) + (int)(short)FRAME_ARR(u16, 2, 0)[0];
          piVar3[1] = *piVar1 + -0x69 + iVar5;
          piVar3[2] = piVar3[2] + (int)(short)FRAME(u16, 4);
        }
        (*(short *)0x80095B64u) = 0xa01;
        (*(u16 *)0x80095B66u) = 1;
        iVar5 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar7 = 0;
          do {
            iVar5 = iVar5 + 1;
            if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar7 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu))))
            goto LAB_8001c8d4;
            iVar7 = iVar5 * 0x10000;
          } while (iVar5 * 0x10000 >> 0x10 < 5);
        }
        func_80026A3C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0xa01,1);
        (*(u16 *)0x80095B66u) = 0xffff;
LAB_8001c8d4:
        func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x1b);
        if (((u16 *)P(P(*(u32 *)0x8009590Cu))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) {
          func_8001AA94(0,0x7f,0,0x1e);
          return 0xffffffff;
        }
        return 0xffffffff;
      }
    }
  }
  return 0;
}

/* PS1 0x8001C938 */
u8 * func_8001C938(void)
{
  u8 *puVar1;
  puVar1 = (u8 *)P(0x0);
  if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) < 2) &&
     (puVar1 = (u8 *)P(0x0), ((int)(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x14] & 0xc000U) == 0)) {
    func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),(int *)P((u8 *)0x800BC3A8u),((int *)P(P(*(u32 *)0x80095B54u))),(short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[6] + 100,5);
    puVar1 = (u8 *)P(0x0);
    if (((int)(*(short *)0x800BC3B0u) & 0xc000U) == 0) {
      if (((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[1] == 0xc) ||
          (puVar1 = (u8 *)P(0x0),
          (*(u16 *)P(((u8 *)0x800848B8u) + (u32)(*(u8 *)0x800BC3B4u) * 2) & 0x200) == 0)) &&
         (puVar1 = (u8 *)P(0x0), *(u16 *)P(((u8 *)0x800848B8u) + (u32)(*(u8 *)0x800BC3B4u) * 2) != 0xffff))
      {
        if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[1] != 0xc) {
          (*(u16 *)0x80095B64u) = 0xc00;
          (*(u16 *)0x80095B66u) = 1;
        }
        puVar1 = ((u8 *)0x800BC3A8u);
      }
    }
  }
  return puVar1;
}

/* PS1 0x8001CA38 */
void func_8001CA38(void)
{
  int *piVar1;
  u16 *puVar2;
  int iVar3;
  short sVar4;
  func_80033214(((int *)P(P(*(u32 *)0x80095B54u))),0x96,0xc,8);
  iVar3 = func_8001BAE8((*(int *)0x80095B60u),0x900);
  piVar1 = ((int *)P(P(*(u32 *)0x80095B54u)));
  if (-1 < iVar3 << 0x10) {
    if ((*(short *)0x80095B64u) == 0x607) {
      if ((*(short *)P((*(int *)0x80095B60u) + 2) < 0xb) &&
         (iVar3 = func_8001BAE8((*(int *)0x80095B60u),0x906), -1 < iVar3 << 0x10)) {
        (*(short *)0x80095B64u) = 0x906;
        (*(u16 *)0x80095B66u) = 0;
        func_80028E60((*(int *)0x80095B4Cu),0x7f,0);
        if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
          func_8004EFE4((*(int *)0x80095B4Cu),0x48);
        }
        func_8004EFE4((*(int *)0x80095B4Cu),0x17);
      }
    }
    else {
      iVar3 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68))) + 0x58);
      if (-1 < iVar3) {
        (*((int *)P(P(*(u32 *)0x80095B54u)))) = (((u32 *)0x800B9D64u))[iVar3 * 0x1e];
        piVar1[2] = (((u32 *)0x800B9D6Cu))[iVar3 * 0x1e];
      }
      puVar2 = ((u16 *)P(P(*(u32 *)0x80095B5Cu)));
      (*(short *)0x80095B64u) = 0x900;
      (*(u16 *)0x80095B66u) = 0;
      if (((*(u16 *)0x80095B52u) & 0x1000) == 0) {
        if (((*(u16 *)0x80095B52u) & 0x4000) == 0) {
          if (((*(u16 *)0x80095B52u) & 0x2000) != 0) {
            iVar3 = func_8001BAE8((*(int *)0x80095B60u),0x904);
            if (-1 < iVar3 << 0x10) {
              (*(short *)0x80095B64u) = 0x904;
              (*(u16 *)0x80095B66u) = 0;
            }
            func_80028E60((*(int *)0x80095B4Cu),0,0xff9c);
            return;
          }
          if (((*(u16 *)0x80095B52u) & 0x8000) == 0) {
            ((u16 *)P(P(*(u32 *)0x80095B5Cu)))[2] = 0;
            *puVar2 = 0;
            return;
          }
          iVar3 = func_8001BAE8((*(int *)0x80095B60u),0x905);
          if (-1 < iVar3 << 0x10) {
            (*(short *)0x80095B64u) = 0x905;
            (*(u16 *)0x80095B66u) = 0;
          }
          func_80028E60((*(int *)0x80095B4Cu),0,100);
          return;
        }
        iVar3 = func_8001BAE8((*(int *)0x80095B60u),0x903);
        if (-1 < iVar3 << 0x10) {
          (*(short *)0x80095B64u) = 0x903;
          (*(u16 *)0x80095B66u) = 0;
        }
        sVar4 = -100;
      }
      else {
        iVar3 = func_8001BAE8((*(int *)0x80095B60u),0x902);
        if (-1 < iVar3 << 0x10) {
          (*(short *)0x80095B64u) = 0x902;
          (*(u16 *)0x80095B66u) = 0;
        }
        sVar4 = 100;
      }
      func_80028E60((*(int *)0x80095B4Cu),sVar4,0);
    }
  }
  return;
}

/* PS1 0x8001CC80 */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8001CC80(void)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 *puVar1;
  short *psVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  u32 *puVar6;
  u32 *puVar7;
  u32 uVar8;
  int iVar9;
  short sVar10;
  int iVar11;
  u16 *puVar12;
  u16 uVar13;
  short sVar14;
  u16 uVar15;
  u32 uVar16;
  u16 *puVar17;
  uVar13 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x23];
  uVar16 = 0;
  if ((short)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] < 1) {
    return;
  }
  if ((*(short *)0x800953B8u) != 0) {
    return;
  }
  if (((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
    func_80030D0C(0);
  }
  if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) == 0xa0) {
    puVar17 = (u16 *)P((((u32 *)0x800B9D84u))[(short)uVar13 * 0x1e]);
    if (puVar17 == (u16 *)P(0x1)) {
      ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] = 0;
    }
    else {
      func_8004EFE4((int)puVar17,4);
      func_80019BAC((((u32 *)0x800B9D60u))[(short)uVar13 * 0x1e]);
      iVar4 = func_8002A228((int)puVar17,*((short *)P(*(u32 *)P(puVar17 + 0x2e))));
      puVar12 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      uVar13 = *(u16 *)P(((u8 *)0x80087322u) + ((iVar4 << 0x10) >> 0xc));
      uVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4];
      ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] = (u16)((u32)uVar15 - (u32)uVar13);
      if (((int)(((u32)uVar15 - (u32)uVar13) * 0x10000) < 0) || ((puVar12[2] & 0x40) == 0)) {
        puVar12[4] = 0;
      }
      FRAME(int, 8) = *(int *)P((u16 *)P(P(*(u32 *)0x80095B54u)));
      FRAME(int, 12) = *(int *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 2) -
                 (((int)((u32)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7] << 0x10) >> 0x10) -
                  ((int)((u32)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7] << 0x10) >> 0x1f) >> 1);
      FRAME(u32, 16) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 4);
      func_80033868(&FRAME(int, 8),0x6000,2);
      if (((u16 *)P(P(*(u32 *)0x8009590Cu))) == puVar17) {
        func_8001AA94(0,0xff,10,10);
      }
    }
    func_800499CC((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))));
    if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] == 0) {
      (*(u16 *)0x80095B64u) = 0x1100;
      (*(short *)0x80095B66u) = 1;
      if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) != 0xa9) && ((((u16 *)P(P(*(u32 *)0x8009590Cu))) == puVar17 || (puVar17 == (u16 *)P(0x1))))) {
        if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x42) == 0) {
          (*(short *)0x80095918u) = (*(short *)0x80095918u) + 1;
        }
        else {
          (*(short *)0x8009591Cu) = (*(short *)0x8009591Cu) + 1;
        }
      }
      uVar13 = 8;
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x42) == 0) goto LAB_8001cf08;
    }
    else {
      (*(u16 *)0x80095B64u) = 0x1000;
      uVar13 = 6;
    }
    (*(short *)0x80095B66u) = 1;
    func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),uVar13);
    func_8002EEBC();
LAB_8001cf08:
    iVar4 = 0;
    if ((*(short *)0x800953B8u) != 0) {
      iVar5 = 0;
      do {
        iVar4 = iVar4 + 1;
        if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar5 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) goto LAB_8001cf74;
        iVar5 = iVar4 * 0x10000;
      } while (iVar4 * 0x10000 >> 0x10 < 5);
    }
    func_80026A3C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),(int)(short)(*(u16 *)0x80095B64u),(*(short *)0x80095B66u));
    (*(short *)0x80095B66u) = -1;
LAB_8001cf74:
    func_80026E54(3);
    return;
  }
  if (0x713 < (short)(*(u16 *)0x80095B64u)) {
    if ((short)(*(u16 *)0x80095B64u) < 0x71a) {
      (*(u16 *)0x80095668u) = 0;
      if (((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
        func_80030D0C(0);
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x40) == 0) {
        (*(u16 *)0x80095B64u) = 0;
      }
      else {
        (*(u16 *)0x80095B64u) = 0x501;
      }
      (*(short *)0x80095B66u) = 1;
      *(int *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 2) = *(int *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 2) + -1;
      return;
    }
    if ((*(u16 *)0x80095B64u) == 0x1009) {
      return;
    }
  }
  ((short *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
  func_80026E54(3);
  puVar17 = (u16 *)P((((u32 *)0x800B9D84u))[(short)uVar13 * 0x1e]);
  if (puVar17 != (u16 *)P(0x1)) {
    if ((((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) == 0x80) && (puVar17 != ((u16 *)P(P(*(u32 *)0x8009590Cu))))) {
      return;
    }
    uVar15 = 1;
    FRAME(u16, 0) = (u16)((u32)*((u16 *)P(*(u32 *)P(puVar17 + 0x1c))) - (u32)*D_80095B54);
    iVar4 = (int)(((u32)*((u16 *)P(*(u32 *)P(puVar17 + 0x1c))) - (u32)*D_80095B54) * 0x10000) >> 0x10;
    iVar5 = (u32)*(u16 *)P(*(int *)P(puVar17 + 0x1c) + 4) - (u32)((u16 *)P(P(*(u32 *)0x80095B54u)))[2];
    FRAME(u16, 2) = (u16)iVar5;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    iVar11 = (u32)*(u16 *)P(*(int *)P(puVar17 + 0x1c) + 8) - (u32)((u16 *)P(P(*(u32 *)0x80095B54u)))[4];
    FRAME(u16, 4) = (u16)iVar11;
    if (100 < iVar4) goto LAB_8001d550;
    iVar4 = iVar5 * 0x10000 >> 0x10;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    if (100 < iVar4) goto LAB_8001d550;
    iVar4 = iVar11 * 0x10000 >> 0x10;
    uVar15 = 1;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    while (100 < iVar4) {
LAB_8001d550:
      do {
        do {
          uVar15 = uVar15 << 1;
          iVar5 = (int)((u32)FRAME(u16, 0) << 0x10) >> 0x11;
          iVar11 = (int)((u32)FRAME(u16, 2) << 0x10) >> 0x11;
          iVar4 = (int)((u32)FRAME(u16, 4) << 0x10) >> 0x11;
          FRAME(u16, 0) = (short)FRAME(u16, 0) >> 1;
          if (iVar5 < 0) {
            iVar5 = -iVar5;
          }
          FRAME(u16, 2) = (short)FRAME(u16, 2) >> 1;
          FRAME(u16, 4) = (short)FRAME(u16, 4) >> 1;
        } while (100 < iVar5);
        if (iVar11 < 0) {
          iVar11 = -iVar11;
        }
      } while (100 < iVar11);
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
    }
    FRAME(int, 8) = *(int *)P((u16 *)P(P(*(u32 *)0x80095B54u)));
    FRAME(u32, 16) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 4);
    FRAME(u32, 20) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 6);
    FRAME(int, 12) = *(int *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 2) + -1000;
    puVar6 = func_800196F4(((short *)P(P(*(u32 *)0x8009538Cu))),&FRAME(int, 8),(short *)P(&FRAME(u16, 0)),uVar15);
    if (puVar6 != (u32 *)P(0x0)) {
      return;
    }
    iVar4 = func_80029060(*((int *)P(*(u32 *)P(puVar17 + 0x1c))) - *(int *)P((u16 *)P(P(*(u32 *)0x80095B54u))),
                         (((int *)P(*(u32 *)P(puVar17 + 0x1c))))[2] - *(int *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 4),
                         (int)*(short *)P((*(int *)0x80095B58u) + 2));
    iVar5 = func_8002A228((int)puVar17,*((short *)P(*(u32 *)P(puVar17 + 0x2e))));
    if ((((((u16 *)P(P(*(u32 *)0x80095B4Cu))) != ((u16 *)P(P(*(u32 *)0x8009590Cu)))) && (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[1] != 7)) &&
        ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x40) != 0)) && (*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x12) == 0)) {
      iVar11 = rand();
      iVar9 = (*(short *)0x80095678u) + 1;
      if (iVar9 == 0) {
        trap(0x1c00);
      }
      if ((iVar9 == -1) && (iVar11 == -0x80000000)) {
        trap(0x1800);
      }
      if ((iVar11 % iVar9 == 0) ||
         ((((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) == 0x87 || ((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) == 0x8a)) &&
          (uVar16 = rand(), (uVar16 & 1) != 0)))) {
        (*(u16 *)0x80095B64u) = 0x602;
      }
    }
    sVar3 = (short)iVar4;
    iVar4 = (int)sVar3;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    if (iVar4 < 700) {
      if ((*(u16 *)0x80095B64u) != 0x602) {
        if ((*(u16 *)0x80095B64u) == 0x500) {
          return;
        }
        goto LAB_8001d764;
      }
LAB_8001d774:
      if ((*(u16 *)0x80095B64u) == 0x500) {
        return;
      }
      uVar16 = func_8001AC34(((short *)P(P(*(u32 *)0x80095B60u))),0x500);
      puVar12 = ((u16 *)P(P(*(u32 *)0x80095B54u)));
      if ((uVar16 & 0xffff) != 0) {
        iVar4 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68))) + 0x58);
        if (-1 < iVar4) {
          *(u32 *)P(*(u32 *)0x80095B54u) /*=A()*/ = (((u32 *)0x800B9D64u))[iVar4 * 0x1e];
          *(u32 *)P(puVar12 + 4) = (((u32 *)0x800B9D6Cu))[iVar4 * 0x1e];
        }
        psVar2 = ((short *)P(P(*(u32 *)0x80095B60u)));
        *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + sVar3;
        ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[1] = 5;
        psVar2[1] = 0;
        func_8001BB5C((int)psVar2,1);
        puVar12 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
        sVar3 = *(short *)P(((u8 *)0x80087322u) + ((iVar5 << 0x10) >> 0xc));
        ((short *)P(P(*(u32 *)0x80095B60u)))[2] = -8 - sVar3;
        func_80028E60((int)puVar12,(short)((u32)(((sVar3 * 5) / 2 + 0x50) * -0x10000) >> 0x10),0);
        puVar12 = ((u16 *)P(P(*(u32 *)0x8009590Cu)));
        if (puVar17[1] == 7) {
          *(short *)P(*(int *)P(puVar17 + 0x2e) + 4) = -1 - sVar3 / 3;
          puVar17[0x22] = 0;
          puVar17[0x20] = 0;
          if (puVar12 == puVar17) {
            func_8001AA94(0,0x7f,10,0);
          }
        }
        iVar4 = 0;
        func_80019BAC((((u32 *)0x800B9D60u))[(short)uVar13 * 0x1e]);
        puVar7 = (u32 *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68) + 8))),0,
                                      sVar3 * 10 + 100,0));
        do {
          iVar5 = rand();
          FRAME(short, 24) = (short)iVar5 + (short)(iVar5 / 100) * -100 + -0x32;
          iVar5 = rand();
          FRAME(short, 26) = (short)iVar5 + (short)(iVar5 / 100) * -100 + -0x32;
          iVar5 = rand();
          FRAME(short, 28) = (short)iVar5 + (short)(iVar5 / 100) * -100 + -0x32;
          iVar5 = rand();
          func_800389AC(puVar7,(u32)&FRAME(short, 24),(char)iVar5 + (char)(iVar5 / 0x14) * -0x14 + '\x14',
                       0xffff00);
          iVar4 = iVar4 + 1;
        } while (iVar4 * 0x10000 >> 0x10 < 10);
        puVar12 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
        if (((u16 *)P(P(*(u32 *)0x8009590Cu))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) {
          func_8001AA94(0,0x7f,10,0);
          puVar12 = puVar17;
        }
        func_800499CC((int)puVar12);
        iVar4 = rand();
        func_80038AA0((int *)P(puVar7),0,0x2000,0x6000,0xdcdcdc,0,
                     (short)((u32)((iVar4 % 0x168) * 0x10000) >> 0x10),6,9,1);
        uVar16 = rand();
        if ((uVar16 & 1) != 0) {
          func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),10);
        }
        if ((*puVar17 & 0xf0) == 0xa0) {
          return;
        }
        func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),3);
        return;
      }
    }
    else {
LAB_8001d764:
      if ((*(u16 *)0x80095B64u) == 0x100c) goto LAB_8001d774;
    }
    puVar12 = ((u16 *)P(P(*(u32 *)0x80095B54u)));
    iVar4 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c) + 0x68))) + 0x58);
    if (-1 < iVar4) {
      *(u32 *)P(*(u32 *)0x80095B54u) /*=A()*/ = (((u32 *)0x800B9D64u))[iVar4 * 0x1e];
      *(u32 *)P(puVar12 + 4) = (((u32 *)0x800B9D6Cu))[iVar4 * 0x1e];
    }
    uVar16 = (u32)*(u16 *)P(((u8 *)0x80087322u) + ((iVar5 << 0x10) >> 0xc));
    if (puVar17 == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x40) == 0) {
        ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] = 0;
      }
    }
    else if (((u16 *)P(P(*(u32 *)0x80095B4Cu))) != ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
      uVar16 = (int)(short)*(u16 *)P(((u8 *)0x80087322u) + ((iVar5 << 0x10) >> 0xc)) / 3;
    }
    iVar4 = (*(int *)0x80095B58u);
    if (*puVar17 == 0xa9) {
      uVar16 = (short)uVar16 * 6;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x57] == 0xc) {
      uVar16 = (int)(short)uVar16 / 3;
    }
    if (puVar17[0x57] == 0xc) {
      uVar16 = (uVar16 & 0xffff) << 1;
    }
    iVar5 = uVar16 << 0x10;
    if ((((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) && ((*(short *)0x80095652u) != 0)) {
      uVar16 = ((short)uVar16 * 7) / 10;
      iVar5 = uVar16 * 0x10000;
    }
    iVar11 = iVar5 >> 0x13;
    if (3 < iVar11) {
      iVar11 = 3;
    }
    if (0 < *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x12)) {
      iVar11 = 3;
    }
    sVar14 = (short)(((iVar5 >> 0x10) * 5) / 2) + 0x50;
    sVar10 = *(short *)P((*(int *)0x80095B58u) + 2) + sVar3;
    iVar5 = (int)sVar3;
    if (iVar5 < 0) {
      iVar5 = -iVar5;
    }
    *(short *)P((*(int *)0x80095B58u) + 2) = sVar10;
    if (iVar5 < 0x400) {
      sVar14 = -sVar14;
    }
    else {
      *(short *)P(iVar4 + 2) = sVar10 + -0x800;
    }
    if ((short)iVar11 == 3) {
      iVar4 = (int)sVar3;
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      sVar14 = -0x46;
      if (0x400 < iVar4) {
        sVar14 = 0x46;
      }
    }
    func_80028E60((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),sVar14,0);
    puVar12 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    uVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4];
    ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] = (u16)(uVar15 - uVar16);
    if ((int)((uVar15 - uVar16) * 0x10000) < 1) {
      puVar12[4] = 0;
      *(u32 *)0x800953B4u /*=A()*/ = puVar12;
      if ((short)iVar11 == 3) {
        iVar4 = (int)sVar3;
        if (iVar4 < 0) {
          iVar4 = -iVar4;
        }
        if (0x400 < iVar4) {
          iVar11 = iVar11 + 4;
        }
        (*((short *)P(P(*(u32 *)0x80095B60u)))) = -1;
        (*(u16 *)0x80095B64u) = *(u16 *)P(((iVar11 << 0x10) >> 0xf) + -0x7ff7b350);
      }
      else {
        (*(u16 *)0x80095B64u) = 0x1100;
        (*(short *)0x80095B66u) = 1;
        iVar4 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar5 = 0;
          do {
            iVar4 = iVar4 + 1;
            if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar5 >> 0xd)))) == puVar12) goto LAB_8001de80;
            iVar5 = iVar4 * 0x10000;
          } while (iVar4 * 0x10000 >> 0x10 < 5);
        }
        func_80026A3C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),0x1100,1);
        (*(short *)0x80095B66u) = -1;
LAB_8001de80:
        uVar8 = rand();
        if ((uVar8 & 1) != 0) {
          (*(u16 *)0x80095B64u) = 0x1101;
          (*(short *)0x80095B66u) = 1;
        }
      }
      if (puVar17 == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
        if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) == 0x90) {
          (*(short *)0x8009591Eu) = (*(short *)0x8009591Eu) + 1;
        }
        else if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x42) == 0) {
          (*(short *)0x80095918u) = (*(short *)0x80095918u) + 1;
        }
        else {
          (*(short *)0x8009591Cu) = (*(short *)0x8009591Cu) + 1;
        }
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x42) != 0) {
        func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),8);
        goto LAB_8001e00c;
      }
    }
    else {
      iVar4 = (int)sVar3;
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      if (0x400 < iVar4) {
        iVar11 = iVar11 + 4;
      }
      (*((short *)P(P(*(u32 *)0x80095B60u)))) = -1;
      (*(u16 *)0x80095B64u) = *(u16 *)P(((iVar11 << 0x10) >> 0xf) + -0x7ff7b350);
      (*(short *)0x80095B66u) = 0;
LAB_8001e00c:
      func_8002EEBC();
    }
    puVar12 = ((u16 *)P(P(*(u32 *)0x8009590Cu)));
    if (puVar17[1] == 7) {
      *(short *)P(*(int *)P(puVar17 + 0x2e) + 4) = -1 - (short)uVar16 / 3;
      puVar17[0x22] = 0;
      puVar17[0x20] = 0;
      if (puVar12 == puVar17) {
        func_8001AA94(0,0xff,10,10);
      }
    }
    func_80019BAC((((u32 *)0x800B9D60u))[(short)uVar13 * 0x1e]);
    FRAME(int, 8) = *(int *)P((u16 *)P(P(*(u32 *)0x80095B54u)));
    FRAME(int, 12) = *(int *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 2) -
               (((int)((u32)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7] << 0x10) >> 0x10) -
                ((int)((u32)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7] << 0x10) >> 0x1f) >> 1);
    FRAME(u32, 16) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 4);
    func_80032814(&FRAME(int, 8),5,0x78);
    func_80033868(&FRAME(int, 8),0x6000,2);
    puVar12 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    if (((u16 *)P(P(*(u32 *)0x8009590Cu))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) {
      func_8001AA94(0,0x7f,10,0x1e);
      puVar12 = puVar17;
    }
    func_800499CC((int)puVar12);
    uVar16 = rand();
    uVar13 = 7;
    if ((uVar16 & 1) != 0) {
      uVar13 = 6;
    }
    func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),uVar13);
    uVar16 = rand();
    uVar13 = 4;
    if (((uVar16 & 1) == 0) && (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] == 0)) {
      uVar13 = 5;
    }
    func_8004EFE4((int)puVar17,uVar13);
    goto LAB_8001e194;
  }
  if (((u16 *)P(P(*(u32 *)0x80095B4Cu)))[1] == 0x10) {
    return;
  }
  func_80019FE8(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x2c),uVar13);
  iVar4 = func_800497E8((int)(short)uVar13);
  uVar8 = (iVar4 + -1) * 0x10000 >> 0x10;
  if (0x16 < uVar8) {
override_jmp_8001d0c0_case_2:
    uVar16 = 0;
    goto LAB_8001d1fc;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar8) {
  case 0:
    uVar16 = 0x14;
    if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) == 0x87) || ((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) == 0x8a)) {
      *(char *)P((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0xb5) = *(char *)P((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0xb5) + '\x01';
      goto override_jmp_8001d0c0_case_4;
    }
    break;
  case 1:
    uVar16 = 3;
    (*(u16 *)0x80095B64u) = 0x100a;
    goto LAB_8001d1bc;
  default:
    goto override_jmp_8001d0c0_case_2;
  case 3:
  case 5:
    uVar16 = 0x1e;
    if ((short)iVar4 == 6) {
      uVar16 = 0x2d;
    }
    puVar17 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    puVar17[0x12] = 1;
    puVar17[0x13] = 0;
    goto LAB_8001d1fc;
  case 0xe:
override_jmp_8001d0c0_case_4:
    break;
  case 0x13:
    goto override_jmp_8001d0c0_case_5;
  case 0x14:
    goto override_jmp_8001d0c0_case_6;
  case 0x15:
    uVar16 = 0x19;
    uVar8 = rand();
    (*(u16 *)0x80095B64u) = 0x1001;
    if ((uVar8 & 1) == 0) {
      (*(u16 *)0x80095B64u) = 0x1003;
    }
LAB_8001d1bc:
    (*(short *)0x80095B66u) = 1;
    goto LAB_8001d1fc;
  }
  if (uVar16 == 0) {
    uVar16 = 0x1e;
override_jmp_8001d0c0_case_5:
    if (uVar16 == 0) {
      uVar16 = 0x14;
override_jmp_8001d0c0_case_6:
      if (uVar16 == 0) {
        uVar16 = 10;
      }
    }
  }
  FRAME(int, 8) = *(int *)P((u16 *)P(P(*(u32 *)0x80095B54u)));
  (*(u16 *)0x80095B64u) = 0x1000;
  FRAME(int, 12) = *(int *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 2) -
             (((int)((u32)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7] << 0x10) >> 0x10) -
              ((int)((u32)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[7] << 0x10) >> 0x1f) >> 1);
  FRAME(u32, 16) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B54u))) + 4);
  (*(short *)0x80095B66u) = 1;
  func_80032814(&FRAME(int, 8),5,0x5a);
LAB_8001d1fc:
  if (0 < *(int *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x12)) {
    iVar4 = func_80029060((int)(*(short *)0x80095B20u),(int)(*(short *)0x80095B24u),(int)*(short *)P((*(int *)0x80095B58u) + 2));
    puVar17 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
    sVar3 = (short)iVar4;
    iVar4 = (int)sVar3;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    sVar14 = -0x46;
    if (iVar4 < 0x400) {
      (*(u16 *)0x80095B64u) = 0x1005;
      (*(short *)0x80095B66u) = 0;
      *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + sVar3;
    }
    else {
      sVar14 = 0x46;
      (*(u16 *)0x80095B64u) = 0x1006;
      (*(short *)0x80095B66u) = 0;
      *(short *)P((*(int *)0x80095B58u) + 2) = sVar3 + *(short *)P((*(int *)0x80095B58u) + 2) + 0x800;
    }
    func_80028E60((int)puVar17,sVar14,0);
  }
  puVar17 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
  if ((((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) && ((*(short *)0x80095652u) != 0)) {
    uVar16 = (u32)((short)uVar16 * 7) / 10;
  }
  uVar15 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4];
  ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] = (u16)(uVar15 - uVar16);
  if ((int)((uVar15 - uVar16) * 0x10000) < 1) {
    uVar16 = (u32)(*(u16 *)0x80095B64u);
    puVar17[4] = 0;
    if (1 < uVar16 - 0x1005) {
      (*(u16 *)0x80095B64u) = 0x1100;
      (*(short *)0x80095B66u) = 1;
    }
    func_8004EFE4((int)puVar17,8);
    uVar16 = func_800497E8((int)(short)uVar13);
    if ((uVar16 < 0x14) || ((0x15 < uVar16 && (uVar16 != 0x17)))) {
      if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) & 0xf0) == 0x90) {
        (*(short *)0x8009591Eu) = (*(short *)0x8009591Eu) + 1;
      }
      else if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[2] & 0x42) == 0) {
        (*(short *)0x80095918u) = (*(short *)0x80095918u) + 1;
      }
      else {
        (*(short *)0x8009591Cu) = (*(short *)0x8009591Cu) + 1;
      }
    }
  }
  else {
    uVar16 = rand();
    uVar13 = 7;
    if ((uVar16 & 1) != 0) {
      uVar13 = 6;
    }
    func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),uVar13);
  }
  if (((u16 *)P(P(*(u32 *)0x8009590Cu))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) {
    func_8001AA94(0,0xff,10,0x14);
  }
  else {
    func_800499CC((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))));
  }
  func_8002EEBC();
LAB_8001e194:
  if ((((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] == 0) && ((char)((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0x5f] != '\0')) {
    func_800469F4((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),10);
    uVar16 = (u32)(*(u16 *)0x80095B64u);
    ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[4] = ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[5];
    if (1 < uVar16 - 0x1005) {
      (*(u16 *)0x80095B64u) = 0x1002;
      (*(short *)0x80095B66u) = 1;
    }
  }
  psVar2 = ((short *)P(P(*(u32 *)0x80095B60u)));
  puVar17 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
  ((u16 *)P(P(*(u32 *)0x80095B4Cu)))[0xb] = 0;
  puVar1 = ((u16 *)P(P(*(u32 *)0x80095B5Cu)));
  if ((*psVar2 == 0x300) || (*psVar2 == 0x302)) {
    ((u16 *)P(P(*(u32 *)0x80095B5Cu)))[2] = 0;
    *puVar1 = 0;
    if (puVar17[4] != 0) {
      (*(short *)0x80095B66u) = 0xffff;
      return;
    }
    (*(u16 *)0x80095B64u) = 0x1108;
    (*(short *)0x80095B66u) = 1;
  }
  iVar4 = 0;
  if ((*(short *)0x800953B8u) != 0) {
    iVar5 = 0;
    do {
      iVar4 = iVar4 + 1;
      if (((u16 *)P(*(u32 *)P((int)((u32 *)0x800C0900u) + (iVar5 >> 0xd)))) == ((u16 *)P(P(*(u32 *)0x80095B4Cu)))) {
        return;
      }
      iVar5 = iVar4 * 0x10000;
    } while (iVar4 * 0x10000 >> 0x10 < 5);
  }
  func_80026A3C((int)((u16 *)P(P(*(u32 *)0x80095B4Cu))),(int)(short)(*(u16 *)0x80095B64u),(*(short *)0x80095B66u));
  (*(short *)0x80095B66u) = 0xffff;
  return;
}

