/* MAIN.EXE 0x8002A000-0x8002C000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8002A228 */
int func_8002A228(int param_1,short param_2)
{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  iVar1 = func_8001BAE8(*(int *)P(param_1 + 0x5c),param_2);
  iVar4 = 0;
  sVar3 = 0;
  if ((*(short *)0x80087320u) != -1) {
    do {
      sVar3 = (short)iVar4;
      iVar2 = iVar4 << 0x10;
      iVar4 = iVar4 + 1;
      if (*(short *)P((int)((short *)0x80087320u) + (iVar2 >> 0xc)) == (short)iVar1) break;
      sVar3 = (short)iVar4;
    } while (*(short *)P((int)((short *)0x80087320u) + (iVar4 * 0x10000 >> 0xc)) != -1);
  }
  return (int)sVar3;
}

/* PS1 0x8002A2B4 */
void func_8002A2B4(int param_1)
{
  int *piVar1;
  int iVar2;
  iVar2 = 0;
  do {
    piVar1 = (int *)P(((iVar2 << 0x10) >> 0xe) + param_1 + 0x94);
    func_80017D48(*piVar1);
    iVar2 = iVar2 + 1;
    *piVar1 = 0;
  } while (iVar2 * 0x10000 >> 0x10 < 4);
  return;
}

/* PS1 0x8002A31C */
void func_8002A31C(int param_1,short param_2)
{
  u32 uVar1;
  u32 uVar2;
  u32 uVar3;
  u32 *puVar4;
  puVar4 = (u32 *)P(param_1 + 0x94);
  func_80026BB0(param_1,3);
  if (param_2 == 0) {
    if ((*(u16 *)P(param_1 + 4) & 0x40) == 0) {
      return;
    }
    *(u16 *)P(param_1 + 4) = *(u16 *)P(param_1 + 4) & 0xffbf;
  }
  else {
    if ((*(u16 *)P(param_1 + 4) & 0x40) != 0) {
      return;
    }
    *(u16 *)P(param_1 + 4) = *(u16 *)P(param_1 + 4) | 0x40;
  }
  uVar1 = (int)((*(u16 *)P(param_1 + 0x8e) - 4) * 0x10000) >> 0x10;
  if (uVar1 < 0x1c) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar1) {
    case 0:
    case 1:
    case 3:
      uVar3 = *(u32 *)P(param_1 + 0x9c);
      *(u32 *)P(param_1 + 0x9c) = *puVar4;
      uVar2 = *(u32 *)P(param_1 + 0x98);
      *puVar4 = uVar3;
      *(u32 *)P(param_1 + 0x98) = *(u32 *)P(param_1 + 0xa0);
      *(u32 *)P(param_1 + 0xa0) = uVar2;
      break;
    case 8:
      uVar3 = *puVar4;
      *puVar4 = *(u32 *)P(param_1 + 0x9c);
      *(u32 *)P(param_1 + 0x9c) = uVar3;
    }
  }
  return;
}

/* PS1 0x8002B1A4 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_8002B1A4(int param_1,int param_2)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int *piVar2;
  int iVar3;
  u32 uVar4;
  short sVar5;
  u32 uVar6;
  uVar6 = 0;
  if ((param_1 == 0) && (param_2 == 0)) {
    sVar5 = (*(short *)0x80095684u);
  }
  else {
    iVar1 = func_80029060(param_1,param_2,(int)*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2));
    sVar5 = (short)iVar1;
  }
  if ((int)*(short *)P((*(int *)0x8009567Cu) + 6) < (int)sVar5) {
    uVar6 = 0x2000;
  }
  else if ((int)sVar5 < -(int)*(short *)P((*(int *)0x8009567Cu) + 6)) {
    uVar6 = 0xffff8000;
  }
  iVar1 = (int)sVar5;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (iVar1 < 500) {
    uVar6 = uVar6 | 0x1000;
  }
  iVar1 = uVar6 << 0x10;
  if (((*(u16 *)0x8009568Cu) & 3) != 0) goto LAB_8002b368;
  if (((*(u16 *)0x8009568Cu) & 0x400) != 0) {
    iVar1 = uVar6 << 0x10;
    if (((*(int *)0x80095B68u) != -0x80000000) || (iVar1 = uVar6 << 0x10, *(int *)P((*(int *)0x8009567Cu) + 0xb0) != 0)
       ) goto LAB_8002b368;
    func_80028F94(FRAME_ARR(short, 2, 0),*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2),0,
                 *(short *)P((*(int *)0x8009567Cu) + 0xc));
    piVar2 = ((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar1 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*piVar2 + (int)FRAME_ARR(short, 2, 0)[0],piVar2[1] + -500,
                         piVar2[2] + (int)FRAME(short, 4),0x1a);
    piVar2 = ((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar3 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*piVar2 - (int)FRAME_ARR(short, 2, 0)[0],piVar2[1] + -500,
                         piVar2[2] - (int)FRAME(short, 4),0x1a);
    if (((uVar6 & 0x2000) == 0) || (iVar1 == -0x80000000)) {
      if (((uVar6 & 0x8000) == 0) || (uVar4 = 0x80000000, iVar3 == -0x80000000)) {
        uVar6 = 0;
        goto LAB_8002b364;
      }
    }
    else {
      uVar4 = 0x20000000;
    }
    *(u32 *)P((*(int *)0x8009567Cu) + 0xb0) = uVar4 | 0x1e;
  }
LAB_8002b364:
  iVar1 = uVar6 << 0x10;
LAB_8002b368:
  return iVar1 >> 0x10;
}

/* PS1 0x8002B384 */
int func_8002B384(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  iVar3 = (*(int *)0x8009567Cu);
  iVar4 = *(int *)P((*(int *)0x8009567Cu) + 0x74);
  iVar1 = 0;
  if (iVar4 != 0) {
    iVar5 = (*(int *)P(iVar4 + 0x18) + *(int *)P((*(int *)0x8009567Cu) + 0x80)) -
            *((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar4 = (*(int *)P(iVar4 + 0x20) + *(int *)P((*(int *)0x8009567Cu) + 0x84)) -
            (((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38))))[2];
    iVar1 = iVar5;
    if (iVar5 < 0) {
      iVar1 = -iVar5;
    }
    if (iVar1 < 500) {
      iVar1 = iVar4;
      if (iVar4 < 0) {
        iVar1 = -iVar4;
      }
      if (iVar1 < 500) {
        return 0;
      }
    }
    iVar1 = 0;
    if ((((*(u16 *)0x8009568Cu) & 0x400) == 0) && (iVar1 = 0, 999 < (*(int *)0x80095680u))) {
      if ((((*(u16 *)0x8009568Cu) & 0xc000) != 0) ||
         (*(int *)P((*(int *)0x8009567Cu) + 0x80) == 0 && *(int *)P((*(int *)0x8009567Cu) + 0x84) == 0)) {
        iVar1 = rand();
        iVar2 = rcos((int)(short)iVar1);
        *(int *)P(iVar3 + 0x80) = iVar2 * param_1 >> 0xc;
        iVar1 = rsin((int)(short)iVar1);
        *(int *)P(iVar3 + 0x84) = iVar1 * param_1 >> 0xc;
      }
      iVar3 = func_8002B1A4(iVar5,iVar4);
      iVar1 = (int)(short)iVar3;
    }
  }
  return iVar1;
}

/* PS1 0x8002B4CC */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8002B4CC(int param_1)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  s32 lVar1;
  u32 *puVar2;
  u32 uVar3;
  int iVar4;
  u16 uVar5;
  int iVar6;
  uVar5 = 1;
  if ((*(u16 *)P(param_1 + 4) & 0x10) == 0) {
    iVar4 = (int)(*(short *)0x800953CCu);
    iVar6 = (int)(short)((*(short *)0x8009568Eu) + 1) % iVar4;
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && ((short)((*(short *)0x8009568Eu) + 1) == -0x80000000)) {
      trap(0x1800);
    }
    iVar4 = *(int *)P((int)((u32 *)0x800BC410u) + ((iVar6 << 0x10) >> 0xe));
    (*(short *)0x8009568Eu) = (short)iVar6;
    if (((((*(u16 *)P(iVar4 + 4) & 0x83) == 0) && (*(short *)P(iVar4 + 2) != 0x11)) &&
        (*(short *)P(iVar4 + 2) != 0x10)) && (iVar4 != (*(int *)0x8009590Cu))) {
      FRAME(int, 0) = *((int *)P(*(u32 *)P(param_1 + 0x38))) - *((int *)P(*(u32 *)P(iVar4 + 0x38)));
      FRAME(int, 8) = *(int *)P(*(int *)P(param_1 + 0x38) + 8) - *(int *)P(*(int *)P(iVar4 + 0x38) + 8);
      iVar6 = func_80029060(FRAME(int, 0),FRAME(int, 8),(int)*(short *)P(*(int *)P(iVar4 + 0x3c) + 2));
      iVar6 = (int)(short)iVar6;
      if (iVar6 < 0) {
        iVar6 = -iVar6;
      }
      if ((iVar6 < 0x385) &&
         (lVar1 = SquareRoot0(FRAME(int, 0) * FRAME(int, 0) + FRAME(int, 8) * FRAME(int, 8)), lVar1 < 0x4e21)) {
        FRAME(int, 4) = (*(int *)P(*(int *)P(param_1 + 0x38) + 4) - *(int *)P(*(int *)P(iVar4 + 0x38) + 4)) -
                   (int)*(short *)P(iVar4 + 0xe);
        iVar6 = FRAME(int, 0);
        if (FRAME(int, 0) < 0) {
          iVar6 = -FRAME(int, 0);
        }
        if (500 < iVar6) goto LAB_8002b6ac;
        iVar6 = FRAME(int, 4);
        if (FRAME(int, 4) < 0) {
          iVar6 = -FRAME(int, 4);
        }
        if (500 < iVar6) goto LAB_8002b6ac;
        uVar5 = 1;
        iVar6 = FRAME(int, 8);
        if (FRAME(int, 8) < 0) {
          iVar6 = -FRAME(int, 8);
        }
        while (500 < iVar6) {
LAB_8002b6ac:
          do {
            do {
              uVar5 = uVar5 << 1;
              FRAME(int, 0) = FRAME(int, 0) >> 1;
              FRAME(int, 4) = FRAME(int, 4) >> 1;
              FRAME(int, 8) = FRAME(int, 8) >> 1;
              iVar6 = FRAME(int, 0);
              if (FRAME(int, 0) < 0) {
                iVar6 = -FRAME(int, 0);
              }
            } while (500 < iVar6);
            iVar6 = FRAME(int, 4);
            if (FRAME(int, 4) < 0) {
              iVar6 = -FRAME(int, 4);
            }
          } while (500 < iVar6);
          iVar6 = FRAME(int, 8);
          if (FRAME(int, 8) < 0) {
            iVar6 = -FRAME(int, 8);
          }
        }
        FRAME(short, 16) = (short)FRAME(int, 0);
        FRAME(u16, 18) = (u16)FRAME(int, 4);
        FRAME(u16, 20) = (u16)FRAME(int, 8);
        puVar2 = func_800196F4(((short *)P(P(*(u32 *)0x8009538Cu))),((int *)P(*(u32 *)P(iVar4 + 0x38))),&FRAME(short, 16),uVar5);
        if (puVar2 == (u32 *)P(0x0)) {
          (*(u32 *)0x80095670u) = 600;
          if ((*(short *)0x80095678u) != 1) {
            (*(u32 *)0x80095670u) = 300;
          }
          func_8004EFE4(iVar4,0xc);
          func_80026A3C(iVar4,0x80e,1);
          *(u16 *)P(param_1 + 4) = *(u16 *)P(param_1 + 4) | 0x10;
          *(u16 *)P(iVar4 + 4) = *(u16 *)P(iVar4 + 4) | 0x11;
          *(u32 *)P(iVar4 + 0x80) = *((u32 *)P(*(u32 *)P(param_1 + 0x38)));
          uVar3 = *(u32 *)P(*(int *)P(param_1 + 0x38) + 8);
          *(u8 *)P(iVar4 + 0x8a) = 0;
          *(u8 *)P(iVar4 + 0x8b) = 0;
          *(u32 *)P(iVar4 + 0x84) = uVar3;
        }
      }
    }
  }
  return;
}

/* PS1 0x8002B7E8 */
int func_8002B7E8(void)
{
  u8 bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  iVar5 = 0;
  if (*(char *)P((*(int *)0x8009567Cu) + 0x8a) == '\0') {
    bVar1 = *(u8 *)P((*(int *)0x8009567Cu) + 0x8b);
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = bVar1 + 1;
    if (bVar1 < 0x3c) {
      iVar4 = (int)(*(short *)0x80095684u);
      iVar2 = iVar4;
      if (iVar4 < 0) {
        iVar2 = -iVar4;
      }
      iVar3 = 0;
      if (iVar2 <= *(short *)P((*(int *)0x8009567Cu) + 6)) goto LAB_8002b8b0;
      if ((*(u8 *)P((*(int *)0x8009567Cu) + 0x8b) < 0x1e) &&
         (iVar5 = -0x8000, *(short *)P((*(int *)0x8009567Cu) + 6) < iVar4)) {
        iVar5 = 0x2000;
      }
    }
    else {
      *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = 1;
      *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = 0;
    }
  }
  else {
    *(char *)P((*(int *)0x8009567Cu) + 0x8a) = *(char *)P((*(int *)0x8009567Cu) + 0x8a) + '\x01';
    iVar3 = 0;
    if (((*(u16 *)0x8009568Cu) & 8) == 0) goto LAB_8002b8b0;
    iVar5 = func_800288E4((*(int *)0x8009567Cu));
  }
  iVar3 = iVar5 << 0x10;
LAB_8002b8b0:
  return iVar3 >> 0x10;
}

/* PS1 0x8002B8C0 */
int func_8002B8C0(void)
{
  int iVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  cVar2 = *(char *)P((*(int *)0x8009567Cu) + 0x8a) + '\x01';
  *(char *)P((*(int *)0x8009567Cu) + 0x8a) = cVar2;
  sVar5 = 0;
  if (cVar2 == '\x01') {
    iVar1 = rand();
    *(int *)P((*(int *)0x8009567Cu) + 0x80) = *(int *)P((*(int *)0x8009567Cu) + 0x78) + iVar1 % 10000 + -5000;
    iVar1 = rand();
    *(int *)P((*(int *)0x8009567Cu) + 0x84) = *(int *)P((*(int *)0x8009567Cu) + 0x7c) + iVar1 % 10000 + -5000;
    goto LAB_8002ba18;
  }
  iVar3 = *(int *)P((*(int *)0x8009567Cu) + 0x80) - *((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
  iVar4 = *(int *)P((*(int *)0x8009567Cu) + 0x84) - (((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38))))[2];
  iVar1 = iVar3;
  if (iVar3 < 0) {
    iVar1 = -iVar3;
  }
  if (iVar1 < 1000) {
    iVar1 = iVar4;
    if (iVar4 < 0) {
      iVar1 = -iVar4;
    }
    if (999 < iVar1) goto LAB_8002b9ec;
  }
  else {
LAB_8002b9ec:
    if (((*(u16 *)0x8009568Cu) & 0x400) == 0) {
      iVar1 = func_8002B1A4(iVar3,iVar4);
      sVar5 = (short)iVar1;
      goto LAB_8002ba18;
    }
  }
  *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = 0;
LAB_8002ba18:
  return (int)sVar5;
}

/* PS1 0x8002BA34 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_8002BA34(void)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  iVar5 = 0;
  if (*(short *)P((*(int *)0x8009567Cu) + 2) == 9) {
    return 0;
  }
  bVar1 = *(u8 *)P((*(int *)0x8009567Cu) + 0x8b);
  *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = bVar1 + 1;
  if (0x1e < bVar1) {
    iVar2 = func_8002B8C0();
    iVar5 = iVar2 << 0x10;
    if (*((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))) != 0x200) goto LAB_8002bb80;
    func_80028F94(FRAME_ARR(short, 2, 0),*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2),
                 *(short *)P((*(int *)0x8009567Cu) + 0xc) * 5,0);
    piVar4 = ((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*piVar4,piVar4[1] + -0xbea,piVar4[2],0x19);
    piVar4 = ((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar3 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*piVar4 + (int)FRAME_ARR(short, 2, 0)[0],piVar4[1] + -0xbea,
                         piVar4[2] + (int)FRAME(short, 4),0x1a);
    if (iVar5 == *(int *)P((*(int *)0x8009567Cu) + 0x20)) {
      iVar5 = iVar3;
      if (iVar3 < 0) {
        iVar5 = -iVar3;
      }
      if (499 < iVar5) goto LAB_8002bb6c;
    }
    else {
LAB_8002bb6c:
      iVar5 = iVar2 << 0x10;
      if (iVar3 < 0x17d5) goto LAB_8002bb80;
    }
    iVar5 = 0x1040;
  }
  iVar5 = iVar5 << 0x10;
LAB_8002bb80:
  return iVar5 >> 0x10;
}

/* PS1 0x8002BB98 */
int func_8002BB98(void)
{
  u16 *puVar1;
  u16 *puVar2;
  int iVar3;
  char cVar4;
  u32 uVar5;
  cVar4 = (char)((u16 *)P(P(*(u32 *)0x8009567Cu)))[0x45] + '\x01';
  *(char *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x45) = cVar4;
  uVar5 = 0;
  if (cVar4 == '\x01') {
    puVar2 = func_80029198(((u16 *)P(P(*(u32 *)0x8009567Cu))),5000);
    puVar1 = ((u16 *)P(P(*(u32 *)0x8009567Cu)));
    if (puVar2 == (u16 *)P(0x0)) {
      iVar3 = rand();
      *(int *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x40) = *(int *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x3c) + iVar3 % 10000 + -5000;
      iVar3 = rand();
      *(int *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x42) = *(int *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x3e) + iVar3 % 10000 + -5000;
    }
    else {
      *(u32 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x40) = *((u32 *)P(*(u32 *)P(puVar2 + 0x1c)));
      *(u32 *)P(puVar1 + 0x42) = *(u32 *)P(*(int *)P(puVar2 + 0x1c) + 8);
    }
  }
  else {
    uVar5 = func_8002B1A4(*(int *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x40) - *((int *)P(*(u32 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x1c))),
                         *(int *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x42) - (((int *)P(*(u32 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x1c))))[2]);
    iVar3 = uVar5 << 0x10;
    uVar5 = uVar5 | 0x80;
    if (iVar3 != 0) goto LAB_8002bcf8;
    *(u8 *)P(((u16 *)P(P(*(u32 *)0x8009567Cu))) + 0x45) = 0;
  }
  iVar3 = uVar5 << 0x10;
LAB_8002bcf8:
  return iVar3 >> 0x10;
}

/* PS1 0x8002BD10 */
int func_8002BD10(void)
{
  u8 bVar1;
  int iVar2;
  s32 lVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  if (*(int *)P((*(int *)0x8009567Cu) + 0x74) == 0) {
    iVar6 = 0;
    if ((*(u8 *)P((*(int *)0x8009567Cu) + 0x8a) & 0x7f) == 0) {
      iVar6 = -0x8000;
      if (*(char *)P((*(int *)0x8009567Cu) + 0x89) != '\0') {
        iVar6 = 0x2000;
      }
      bVar1 = *(u8 *)P((*(int *)0x8009567Cu) + 0x8b);
      *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = bVar1 + 1;
      if (10 < bVar1) {
        iVar2 = rand();
        *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = (u8)iVar2 & 1;
        *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = 0;
        *(char *)P((*(int *)0x8009567Cu) + 0x8a) = *(char *)P((*(int *)0x8009567Cu) + 0x8a) + '\x01';
      }
    }
    else {
      *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) + 1;
    }
    iVar6 = iVar6 << 0x10;
  }
  else {
    (*(u16 *)0x80095686u) = 0xffff;
    if (((*(u32 *)0x80095358u) & 0x1f) == 0) {
      piVar5 = ((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
      piVar4 = ((int *)P(*(u32 *)P((*(int *)0x8009590Cu) + 0x38)));
      iVar7 = *piVar4 - *piVar5;
      iVar2 = piVar4[2] - piVar5[2];
      iVar6 = piVar4[1] - piVar5[1];
      lVar3 = SquareRoot0(iVar7 * iVar7 + iVar2 * iVar2);
      iVar2 = func_80029060(iVar7,iVar2,(int)*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2));
      iVar7 = (*(int *)0x8009567Cu);
      iVar2 = (int)(short)iVar2;
      if (lVar3 < 0xfa1) {
        if (iVar6 < 0) {
          iVar6 = -iVar6;
        }
        if (iVar6 < 0xbb9) {
          if (iVar2 < 0) {
            iVar2 = -iVar2;
          }
          if ((iVar2 < 900) && (*(short *)P((*(int *)0x8009590Cu) + 0xae) != 0xb)) {
            (*(u16 *)0x8009568Cu) = (*(u16 *)0x8009568Cu) & 0xfffc | 2;
            *(u32 *)P((*(int *)0x8009567Cu) + 0x74) = *(u32 *)P((*(int *)0x8009590Cu) + 0x58);
            func_80026A3C(iVar7,0x80e,1);
            iVar6 = (*(int *)0x8009567Cu);
            *(u32 *)P((*(int *)0x8009567Cu) + 0x84) = 0;
            *(u32 *)P(iVar6 + 0x80) = 0;
            func_8004EFE4(iVar6,0xd);
            (*(u32 *)0x80095670u) = 600;
            if ((*(short *)0x80095678u) != 1) {
              (*(u32 *)0x80095670u) = 300;
            }
          }
        }
      }
    }
    iVar2 = *(int *)P(*(int *)P((*(int *)0x8009567Cu) + 0x74) + 0x18) - *((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar6 = *(int *)P(*(int *)P((*(int *)0x8009567Cu) + 0x74) + 0x20) - (((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38))))[2];
    lVar3 = SquareRoot0(iVar2 * iVar2 + iVar6 * iVar6);
    if (lVar3 < 200) {
      return 0;
    }
    if (lVar3 < 4000) {
      iVar7 = *(int *)P(*(int *)P((*(int *)0x8009567Cu) + 0x74) + 0x1c) -
              *(int *)P(*(int *)P((*(int *)0x8009567Cu) + 0x38) + 4);
      if (iVar7 < 0) {
        iVar7 = -iVar7;
      }
      if (2000 < iVar7) {
        iVar6 = 0;
        if ((*(u8 *)P((*(int *)0x8009567Cu) + 0x8a) & 0x7f) == 0) {
          iVar6 = -0x8000;
          if (*(char *)P((*(int *)0x8009567Cu) + 0x89) != '\0') {
            iVar6 = 0x2000;
          }
          bVar1 = *(u8 *)P((*(int *)0x8009567Cu) + 0x8b);
          *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = bVar1 + 1;
          if (10 < bVar1) {
            iVar2 = rand();
            *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = (u8)iVar2 & 1;
            *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = 0;
            *(char *)P((*(int *)0x8009567Cu) + 0x8a) = *(char *)P((*(int *)0x8009567Cu) + 0x8a) + '\x01';
          }
        }
        else {
          *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) + 1;
        }
        iVar6 = iVar6 << 0x10;
        goto LAB_8002c044;
      }
    }
    iVar6 = func_8002B1A4(iVar2,iVar6);
    iVar6 = iVar6 << 0x10;
  }
LAB_8002c044:
  return iVar6 >> 0x10;
}

