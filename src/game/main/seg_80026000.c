/* MAIN.EXE 0x80026000-0x80028000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80026A34 */
void func_80026A34(void)
{
  return;
}

/* PS1 0x80026A3C */
u32 func_80026A3C(int param_1,u32 param_2,short param_3)
{
  u32 uVar1;
  u32 uVar2;
  int iVar3;
  if ((*(short *)P(param_1 + 2) != 0x11) ||
     (uVar1 = 0, *(short *)P(*(int *)P(param_1 + 0x5c) + 4) != -1)) {
    uVar2 = func_8001AC34(((short *)P(*(u32 *)P(param_1 + 0x5c))),(short)param_2);
    if ((uVar2 & 0xffff) == 0) {
      uVar1 = 0;
    }
    else {
      *(short *)P(param_1 + 2) = (short)(char)((u32)param_2 >> 8);
      uVar1 = 1;
      if (param_3 != 0) {
        iVar3 = *(int *)P(*(int *)P(param_1 + 0x5c) + 0x10);
        func_80028E60(param_1,(u16)*(u8 *)P(iVar3 + 2),(u16)*(u8 *)P(iVar3 + 3));
        uVar1 = 1;
      }
    }
  }
  return uVar1;
}

/* PS1 0x80026AEC */
u32 func_80026AEC(int param_1)
{
  int iVar1;
  short sVar2;
  short sVar3;
  u32 uVar4;
  u32 uVar5;
  int iVar6;
  (*(int *)0x80095B4Cu) = param_1;
  func_80026D88();
  sVar3 = (*(short *)0x80095B66u);
  sVar2 = (*(short *)0x80095B64u);
  iVar1 = (*(int *)0x80095B4Cu);
  if ((*(short *)P((*(int *)0x80095B4Cu) + 2) != 0x11) ||
     (uVar4 = 0, *(short *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x5c) + 4) != -1)) {
    uVar5 = func_8001AC34(((short *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x5c))),(*(short *)0x80095B64u));
    if ((uVar5 & 0xffff) == 0) {
      uVar4 = 0;
    }
    else {
      *(short *)P(iVar1 + 2) = (short)(char)((u16)sVar2 >> 8);
      uVar4 = 1;
      if (sVar3 != 0) {
        iVar6 = *(int *)P(*(int *)P(iVar1 + 0x5c) + 0x10);
        func_80028E60(iVar1,(u16)*(u8 *)P(iVar6 + 2),(u16)*(u8 *)P(iVar6 + 3));
        uVar4 = 1;
      }
    }
  }
  return uVar4;
}

/* PS1 0x80026BB0 */
void func_80026BB0(int param_1,short param_2)
{
  (*(u32 *)0x80095B60u) = *(u32 *)P(param_1 + 0x5c);
  (*(int *)0x80095B4Cu) = param_1;
  func_80026E54((int)param_2);
  return;
}

/* PS1 0x80026BE0 */
void func_80026BE0(int param_1,short param_2)
{
  int iVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  iVar5 = *(int *)P(param_1 + 0x58);
  sVar2 = *(short *)P(iVar5 + 100) + -1;
  if (0xc < *(short *)P(iVar5 + 100)) {
    sVar2 = 0xc;
  }
  iVar3 = (int)sVar2;
  if (param_2 == 0) {
    iVar4 = 7;
    if (6 < iVar3) {
      do {
        iVar1 = iVar4 << 0x10;
        iVar4 = iVar4 + 1;
        iVar1 = *(int *)P((iVar1 >> 0xe) + *(int *)P(iVar5 + 0x68));
        *(u16 *)P(iVar1 + 0x5a) = *(u16 *)P(iVar1 + 0x5a) & 0xfffe;
      } while (iVar4 * 0x10000 >> 0x10 <= iVar3);
    }
    *(u16 *)P(*((int *)P(*(u32 *)P(iVar5 + 0x68))) + 0x5a) =
         *(u16 *)P(*((int *)P(*(u32 *)P(iVar5 + 0x68))) + 0x5a) & 0xfffe;
    return;
  }
  iVar4 = 7;
  if (6 < iVar3) {
    do {
      iVar1 = iVar4 << 0x10;
      iVar4 = iVar4 + 1;
      iVar1 = *(int *)P((iVar1 >> 0xe) + *(int *)P(iVar5 + 0x68));
      *(u16 *)P(iVar1 + 0x5a) = *(u16 *)P(iVar1 + 0x5a) | 1;
    } while (iVar4 * 0x10000 >> 0x10 <= iVar3);
  }
  *(u16 *)P(*((int *)P(*(u32 *)P(iVar5 + 0x68))) + 0x5a) = *(u16 *)P(*((int *)P(*(u32 *)P(iVar5 + 0x68))) + 0x5a) | 1;
  return;
}

/* PS1 0x80026CF8 */
int func_80026CF8(void)
{
  int iVar1;
  u32 uVar2;
  int iVar3;
  if ((*(short *)0x800953B8u) != 0) {
    iVar3 = 0;
    iVar1 = 0;
    do {
      iVar3 = iVar3 + 1;
      if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar1 >> 0xd)) == (*(int *)0x80095B4Cu)) {
        return 0;
      }
      iVar1 = iVar3 * 0x10000;
    } while (iVar3 * 0x10000 >> 0x10 < 5);
  }
  uVar2 = func_80026A3C((*(int *)0x80095B4Cu),(int)(*(short *)0x80095B64u),(*(short *)0x80095B66u));
  (*(short *)0x80095B66u) = 0xffff;
  return (int)(short)uVar2;
}

/* PS1 0x80026D88 */
void func_80026D88(void)
{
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
  return;
}

/* PS1 0x80026DEC */
void func_80026DEC(void)
{
  u32 *puVar1;
  int iVar2;
  puVar1 = ((u32 *)P(P(*(u32 *)0x80095B54u)));
  iVar2 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68))) + 0x58);
  if (-1 < iVar2) {
    (*((u32 *)P(P(*(u32 *)0x80095B54u)))) = (((u32 *)0x800B9D64u))[iVar2 * 0x1e];
    puVar1[2] = (((u32 *)0x800B9D6Cu))[iVar2 * 0x1e];
  }
  return;
}

/* PS1 0x80026E54 */
void func_80026E54(u32 param_1)
{
  short sVar1;
  int iVar2;
  if ((param_1 & 1) == 0) goto LAB_80026f54;
  sVar1 = *(short *)P((*(int *)0x80095B4Cu) + 0x8e);
  if (sVar1 == 2) {
    func_80019BAC(*(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x20));
    iVar2 = *(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x2c);
  }
  else {
    if (sVar1 < 3) {
      if (sVar1 == 0) goto LAB_80026f54;
    }
    else if (sVar1 == 3) {
      iVar2 = *(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 8);
      goto LAB_80026f48;
    }
    func_80019BAC(*(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x34));
    iVar2 = *(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x38);
  }
LAB_80026f48:
  func_80019BAC(iVar2);
LAB_80026f54:
  if ((param_1 & 2) != 0) {
    if (*(int *)P((*(int *)0x80095B4Cu) + 0xa4) != 0) {
      func_800384AC(*(int *)P((*(int *)0x80095B4Cu) + 0xa4));
      *(u32 *)P((*(int *)0x80095B4Cu) + 0xa4) = 0;
    }
    if (*(int *)P((*(int *)0x80095B4Cu) + 0xa8) != 0) {
      func_800384AC(*(int *)P((*(int *)0x80095B4Cu) + 0xa8));
      *(u32 *)P((*(int *)0x80095B4Cu) + 0xa8) = 0;
    }
  }
  *(u16 *)P((*(int *)0x80095B60u) + 8) = 0x7fff;
  return;
}

/* PS1 0x80026FD0 */
void func_80026FD0(short param_1,short param_2)
{
  int *piVar1;
  if (*(short *)P((*(int *)0x80095B60u) + 2) == param_2) {
    piVar1 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x34))),0,param_1,
                                 -100));
    func_8002703C(0x14,piVar1);
    func_8004EFE4((*(int *)0x80095B4Cu),2);
  }
  return;
}

/* PS1 0x8002703C */
/*CHECK 11 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8002703C(short param_1,int *param_2)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  FRAME(int, 4) = (*(int *)0x80095B4Cu);
  FRAME(int, 8) = *param_2;
  FRAME(int, 12) = param_2[1];
  FRAME(int, 16) = param_2[2];
  FRAME(int, 0) = (int)param_1;
  uVar1 = func_800290C8((*(int *)0x80095B4Cu),(short *)P(0x0));
  FRAME(short, 46) = (short)uVar1;
  sVar4 = FRAME(short, 46);
  if (FRAME(short, 46) < 1000) {
    sVar4 = 1000;
  }
  func_80028F94(FRAME_ARR(short, 2, 40),*(short *)P((*(int *)0x80095B58u) + 2),sVar4,0);
  FRAME(int, 24) = FRAME(int, 8) + FRAME_ARR(short, 2, 40)[0];
  FRAME(int, 28) = *(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x74) + 0x1c);
  FRAME(int, 32) = FRAME(int, 16) + FRAME(short, 44);
  if (param_1 == 0x15) {
    iVar2 = rand();
    iVar3 = (*(short *)0x80095678u) + 1;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    if (iVar2 % iVar3 != 0) {
      FRAME(int, 28) = FRAME(int, 28) + -1000;
    }
  }
  func_80047EFC(&FRAME(int, 0));
  return;
}

/* PS1 0x80027170 */
void func_80027170(short param_1,short param_2)
{
  u32 *puVar1;
  int iVar2;
  u16 uVar3;
  iVar2 = (*(int *)0x80095B4Cu);
  if ((*(short *)P((*(int *)0x80095B60u) + 2) == param_2) || (param_2 == -1)) {
    uVar3 = 1;
    if (*(int *)P((*(int *)0x80095B4Cu) + 0xa0) == 0) {
      return;
    }
    puVar1 = (u32 *)P((*(int *)0x80095B4Cu) + 0xa0);
    *(u32 *)P((*(int *)0x80095B4Cu) + 0x9c) = *(u32 *)P((*(int *)0x80095B4Cu) + 0x94);
    *(u32 *)P(iVar2 + 0x94) = *puVar1;
    *(u32 *)P(iVar2 + 0xa0) = 0;
  }
  else {
    if (*(short *)P((*(int *)0x80095B60u) + 2) != param_1) {
      return;
    }
    uVar3 = 0;
    if (*(int *)P((*(int *)0x80095B4Cu) + 0x9c) == 0) {
      return;
    }
    puVar1 = (u32 *)P((*(int *)0x80095B4Cu) + 0x9c);
    *(u32 *)P((*(int *)0x80095B4Cu) + 0xa0) = *(u32 *)P((*(int *)0x80095B4Cu) + 0x94);
    *(u32 *)P(iVar2 + 0x94) = *puVar1;
    *(u32 *)P(iVar2 + 0x9c) = 0;
  }
  func_8004EFE4(iVar2,uVar3);
  return;
}

/* PS1 0x80027218 */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80027218(short param_1,short param_2)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  int *piVar2;
  sVar1 = *(short *)P((*(int *)0x80095B60u) + 2);
  if ((param_1 <= sVar1) && (sVar1 <= param_2)) {
    if (sVar1 == param_1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x28);
    }
    FRAME(int, 0) = 0x16;
    FRAME(int, 4) = (*(int *)0x80095B4Cu);
    piVar2 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 8))),0,-100,-300));
    FRAME(int, 8) = *piVar2;
    FRAME(int, 12) = piVar2[1];
    FRAME(int, 16) = piVar2[2];
    func_80028F94(FRAME_ARR(short, 2, 40),*(short *)P((*(int *)0x80095B58u) + 2),100,0);
    FRAME(int, 24) = FRAME(int, 8) + FRAME_ARR(short, 2, 40)[0];
    FRAME(int, 32) = FRAME(int, 16) + FRAME(short, 44);
    FRAME(int, 28) = FRAME(int, 12);
    func_80047EFC(&FRAME(int, 0));
  }
  return;
}

/* PS1 0x80027300 */
void func_80027300(void)
{
  u32 uVar1;
  uVar1 = (int)(((*(u16 *)0x800957CAu) + 1) * 0x10000) >> 0x10;
  if (uVar1 < 0xc) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar1) {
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
      goto override_jmp_8002733c_case_4;
    case 5:
      (*(u16 *)0x80095B64u) = 0xf02;
      break;
    case 6:
      (*(u16 *)0x80095B64u) = 0xf02;
      break;
    case 7:
      (*(u16 *)0x80095B64u) = 0xf03;
    }
    (*(u16 *)0x80095B66u) = 1;
  }
  else {
override_jmp_8002733c_case_4:
    func_800469F4((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x800957CAu));
  }
  return;
}

/* PS1 0x800273C4 */
void func_800273C4(void)
{
  return;
}

/* PS1 0x800273CC */
u32 * func_800273CC(short param_1,int param_2)
{
  short sVar1;
  u32 *puVar2;
  u32 uVar3;
  u16 uVar4;
  int iVar5;
  int iVar6;
  if ((param_2 == 0) || (0x27 < (short)(*(u16 *)0x800953CCu))) {
    Fatal("func_800273CC");
  }
  puVar2 = Mem_AllocFill(0xd0,'\0');
  *(short *)P(puVar2) = param_1;
  *(u16 *)P((int)puVar2 + 2) = 0;
  *(u16 *)P(puVar2 + 1) = 0;
  uVar3 = func_800169C4(param_2,(GsCOORDINATE2 *)P((u8 *)0x80095BF8u));
  puVar2[0x16] = uVar3;
  puVar2[0xf] = uVar3 + 0x50;
  puVar2[0xe] = uVar3 + 0x18;
  *(u16 *)P(puVar2[0x16] + 0x5a) = 0x1c;
  func_8002EE04((int)puVar2,0);
  func_800297E0(param_1,(int)puVar2);
  iVar5 = (u32)*(u16 *)P((int)puVar2 + 0xe) << 0x10;
  *(short *)P(puVar2[0x16] + 0x5e) = -(short)((iVar5 >> 0x10) - (iVar5 >> 0x1f) >> 1);
  func_8001AC34((short *)P(puVar2[0x17]),0);
  func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),(int *)P(puVar2 + 8),(int *)P(puVar2[0xe]),(int)(short)puVar2[3],1);
  func_80029DC0((short *)P(puVar2));
  iVar5 = func_80019A74(*((int *)P(*(u32 *)P(puVar2[0x16] + 0x68))));
  iVar5 = (int)(short)iVar5;
  iVar6 = (u32)*(u16 *)P((int)puVar2 + 0xe) << 0x10;
  sVar1 = (short)((iVar6 >> 0x10) - (iVar6 >> 0x1f) >> 1);
  (((u16 *)0x800B9D7Eu))[iVar5 * 0x3c] = sVar1;
  (((u16 *)0x800B9D76u))[iVar5 * 0x3c] = -*(short *)P(puVar2[0x16] + 0x56) - sVar1;
  uVar3 = puVar2[3];
  (((u32 *)0x800B9D84u))[iVar5 * 0x1e] = puVar2;
  iVar6 = (u32)(u16)uVar3 << 0x10;
  uVar4 = (u16)((iVar6 >> 0x10) - (iVar6 >> 0x1f) >> 1);
  (((u16 *)0x800B9D80u))[iVar5 * 0x3c] = uVar4;
  (((u16 *)0x800B9D7Cu))[iVar5 * 0x3c] = uVar4;
  if ((param_1 == 0x86) || (param_1 == 0x89)) {
    (((u16 *)0x800B9D76u))[iVar5 * 0x3c] = 0xfe3b;
    (((u16 *)0x800B9D78u))[iVar5 * 0x3c] = 0xc0;
  }
  uVar3 = (u32)(*(u16 *)0x800953CCu);
  (*(u16 *)0x800953CCu) = (*(u16 *)0x800953CCu) + 1;
  *(u32 *)P((int)((u32 *)0x800BC410u) + ((int)(uVar3 << 0x10) >> 0xe)) = A(puVar2);
  return puVar2;
}

/* PS1 0x800275C8 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800275C8(int param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  u16 uVar2;
  u32 *puVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  u32 uVar7;
  u32 uVar8;
  u32 uVar9;
  int iVar10;
  GsCOORDINATE2 *m;
  m = ((GsCOORDINATE2 *)P(*(u32 *)P(param_1 + 0x58)));
  iVar10 = 1;
  if (*(short *)P(*(int *)P(m[1].coord.t[0]) + 0x58) < 0) {
    if (*(short *)P(param_1 + 2) == 0x11) {
      func_8002B4CC(param_1);
      func_800377E0(param_1);
    }
  }
  else {
    func_80027A44((u16 *)P(param_1));
    func_8002A40C((u16 *)P(param_1));
    func_800379E8(param_1);
  }
  func_8001BDE4(param_1);
  if ((*(short *)0x8009535Cu) == 0) {
    if (param_1 != (*(int *)0x8009590Cu)) {
      GsGetLs(m,&FRAME(MATRIX, 0));
      GsSetLsMatrix(&FRAME(MATRIX, 0));
      iVar4 = func_80017950((int)m,(s32 *)P(0x0));
      iVar10 = 0;
      if (-1 < iVar4) {
        iVar10 = -1;
      }
    }
  }
  else {
    iVar10 = 0;
  }
  iVar4 = -1;
  if (*(short *)P(param_1 + 2) != 7) {
    iVar4 = iVar10;
  }
  func_8001BB5C(*(int *)P(param_1 + 0x5c),(short)iVar4);
  puVar3 = ((u32 *)P(*(u32 *)P(param_1 + 0x38)));
  uVar7 = puVar3[1];
  uVar8 = puVar3[2];
  uVar9 = puVar3[3];
  *(u32 *)P(param_1 + 0x48) = *puVar3;
  *(u32 *)P(param_1 + 0x4c) = uVar7;
  *(u32 *)P(param_1 + 0x50) = uVar8;
  *(u32 *)P(param_1 + 0x54) = uVar9;
  *((int *)P(*(u32 *)P(param_1 + 0x38))) = *((int *)P(*(u32 *)P(param_1 + 0x38))) + (int)*(short *)P(param_1 + 0x40);
  *(int *)P(*(int *)P(param_1 + 0x38) + 8) =
       *(int *)P(*(int *)P(param_1 + 0x38) + 8) + (int)*(short *)P(param_1 + 0x44);
  *(int *)P(*(int *)P(param_1 + 0x38) + 4) =
       *(int *)P(*(int *)P(param_1 + 0x38) + 4) + (int)*(short *)P(param_1 + 0x42);
  Coord_ApplyRotation(&m->flg);
  if (iVar10 == 0) {
    return;
  }
  iVar10 = (int)(*(short *)0x800953CEu);
  (((u16 *)0x800BC3C0u))[iVar10] = (u16)(*(u16 *)0x8005B38Cu);
  sVar1 = (*(short *)0x80095668u);
  (((u32 *)0x800BC4B0u))[iVar10] = param_1;
  (*(short *)0x800953CEu) = (*(short *)0x800953CEu) + 1;
  if (sVar1 != 0) {
    return;
  }
  if (*(short *)P(param_1 + 8) < 1) {
    return;
  }
  if (param_1 == (*(int *)0x8009590Cu)) {
    if (((*(int *)0x80088048u) != 1) && ((*(int *)0x80088048u) != 3)) {
      return;
    }
    piVar6 = ((int *)P(*(u32 *)P(*(int *)P(param_1 + 0x58) + 0x68)));
    puVar3 = (u32 *)P(piVar6[2]);
    if (*(short *)P(param_1 + 2) != 0xc) {
      iVar4 = (int)(*(short *)0x8008804Eu) -
              ((int)*(short *)P(*piVar6 + 0x52) + (int)*(short *)P(piVar6[1] + 0x52));
      iVar10 = iVar4;
      if (iVar4 < 0) {
        iVar10 = -iVar4;
      }
      if (iVar10 < 0x385) {
        *(short *)P((int)puVar3 + 0x52) = (short)iVar4;
      }
      else {
        if (iVar4 == 0) {
          trap(0x1c00);
        }
        if ((iVar4 == -1) && (iVar10 * 900 == -0x80000000)) {
          trap(0x1800);
        }
        *(short *)P((int)puVar3 + 0x52) = (short)((iVar10 * 900) / iVar4);
      }
    }
    iVar10 = (int)(*(short *)0x8008804Cu);
    iVar4 = iVar10;
    if (iVar10 < 0) {
      iVar4 = -iVar10;
    }
    if (500 < iVar4) {
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar4 * 500 == -0x80000000)) {
        trap(0x1800);
      }
      *(short *)P(puVar3 + 0x14) = (short)((iVar4 * 500) / iVar10);
      goto LAB_80027a24;
    }
  }
  else {
    if (((*(u16 *)P(param_1 + 4) & 3) != 2) &&
       (*(int *)P(param_1 + 0x74) == *(int *)P((*(int *)0x8009590Cu) + 0x58))) {
      return;
    }
    piVar6 = ((int *)P(*(u32 *)P(*(int *)P(param_1 + 0x58) + 0x68)));
    iVar4 = func_80029060(*(int *)P(*(int *)P(param_1 + 0x74) + 0x18) - *((int *)P(*(u32 *)P(param_1 + 0x38))),
                         *(int *)P(*(int *)P(param_1 + 0x74) + 0x20) - (((int *)P(*(u32 *)P(param_1 + 0x38))))[2],
                         ((int)*(short *)P(*piVar6 + 0x52) + (int)*(short *)P(piVar6[1] + 0x52) +
                         (int)*(short *)P(*(int *)P(param_1 + 0x3c) + 2)) * 0x10000 >> 0x10);
    iVar5 = (int)(short)iVar4;
    iVar10 = iVar5;
    if (iVar5 < 0) {
      iVar10 = -iVar5;
    }
    if (0x707 < iVar10) {
      return;
    }
    puVar3 = ((u32 *)P(*(u32 *)P(*(int *)P(*(int *)P(param_1 + 0x58) + 0x68) + 8)));
    if (iVar10 < 0x385) {
      *(short *)P((int)puVar3 + 0x52) = (short)iVar4;
    }
    else {
      if (iVar5 == 0) {
        trap(0x1c00);
      }
      if ((iVar5 == -1) && (iVar10 * 900 == -0x80000000)) {
        trap(0x1800);
      }
      *(short *)P((int)puVar3 + 0x52) = (short)((iVar10 * 900) / iVar5);
    }
    iVar10 = (*(int *)P(*(int *)P(param_1 + 0x74) + 0x1c) - *(int *)P(*(int *)P(param_1 + 0x38) + 4)) /
             2;
    if (iVar10 == 0) goto LAB_80027a24;
    uVar2 = 0xfe0c;
    if ((iVar10 < -500) || (uVar2 = 100, 100 < iVar10)) {
      *(u16 *)P(puVar3 + 0x14) = uVar2;
      goto LAB_80027a24;
    }
  }
  *(short *)P(puVar3 + 0x14) = (short)iVar10;
LAB_80027a24:
  Coord_ApplyRotation(puVar3);
  return;
}

/* PS1 0x80027A44 */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80027A44(u16 *param_1)
{
  u8 __frame[96] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  short *psVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  u32 uVar11;
  int *piVar12;
  u16 uVar13;
  u32 uVar14;
  int *piVar15;
  u16 *puVar16;
  int iVar17;
  uVar13 = 1;
  puVar16 = param_1 + 0x10;
  piVar15 = ((int *)P(*(u32 *)P(param_1 + 0x1c)));
  iVar17 = *((int *)P(*(u32 *)P(*(int *)P(param_1 + 0x2c) + 0x68)));
  *(u16 *)P(*(int *)P(param_1 + 0x1e) + 2) = *(u16 *)P(*(int *)P(param_1 + 0x1e) + 2) & 0xfff;
  param_1[2] = (u16)(u8)param_1[2];
  if ((char)param_1[0x16] == '\0') {
    uVar13 = 0x11;
  }
  if (*param_1 != 0x85) {
    (*(u32 *)0x80095B2Cu) = *(u32 *)P(param_1 + 0x18);
    (*(u32 *)0x80095B30u) = *(u32 *)P(param_1 + 0x1a);
  }
  if (param_1[1] == 7) {
LAB_80027b50:
    iVar4 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P(param_1 + 0x2c) + 0x68))) + 0x58);
    FRAME(int, 0) = (((u32 *)0x800B9D64u))[iVar4 * 0x1e];
    FRAME(u32, 8) = (((u32 *)0x800B9D6Cu))[iVar4 * 0x1e];
    FRAME(u32, 12) = (((u32 *)0x800B9D70u))[iVar4 * 0x1e];
    FRAME(int, 4) = piVar15[1];
    piVar12 = &FRAME(int, 0);
  }
  else {
    if ((param_1[1] != 0xb) && (*(int *)P(param_1 + 0x12) == 0)) {
      iVar4 = (int)(short)param_1[0x20];
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      if (iVar4 < 0x51) {
        iVar4 = (int)(short)param_1[0x22];
        if (iVar4 < 0) {
          iVar4 = -iVar4;
        }
        if (iVar4 < 0x51) goto LAB_80027bc0;
      }
      goto LAB_80027b50;
    }
LAB_80027bc0:
    piVar12 = piVar15;
  }
  func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),(int *)P(puVar16),piVar12,(int)(short)param_1[6],uVar13);
  if ((param_1[0x14] & 2) != 0) {
    param_1[2] = param_1[2] | 0x200;
    if ((short)param_1[0x21] < 0) {
      param_1[0x21] = 0;
    }
    param_1[0x12] = 1;
    param_1[0x13] = 0;
  }
  if ((*(int *)P(param_1 + 0x12) < 1) || ((param_1[2] & 0x20) != 0)) {
    if ((0 < (short)param_1[0x21]) || (*(int *)P(puVar16) == -0x80000000)) {
      if ((param_1[0x14] & 0x200) == 0) {
        param_1[2] = param_1[2] | 0x800;
      }
      if (*(int *)P(puVar16) != -0x80000000) {
        piVar15[1] = *(int *)P(puVar16);
      }
      param_1[0x21] = 0;
    }
LAB_80027d58:
    if ((((param_1[0x14] & 0x200) != 0) && (*(int *)P(param_1 + 0x12) == 0)) && (param_1[1] != 0x11))
    {
      func_80026A3C((int)param_1,0x1100,1);
    }
  }
  else {
    param_1[2] = param_1[2] | 0x100;
    if ((short)param_1[0x21] < 400) {
      param_1[0x21] = param_1[0x21] + 0x14;
    }
    if ((param_1[0x14] & 0x200) != 0) {
      if ((*(int *)P(param_1 + 0x12) < 25000) && (param_1[4] != 0)) {
        if (param_1 == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
          func_8004EFE4((int)param_1,0x49);
          func_80030D0C(0xe);
        }
        else {
          func_8004EFE4((int)param_1,8);
        }
        param_1[4] = 0;
        if (((*param_1 & 0xf0) != 0x80) && (param_1 != ((u16 *)P(P(*(u32 *)0x8009590Cu))))) {
          func_800499CC((int)param_1);
        }
      }
      goto LAB_80027d58;
    }
  }
  if ((*(u32 *)P(param_1 + 0x16) & 0xffff0000) != 0) {
    uVar13 = param_1[2];
    param_1[2] = uVar13 | 0x2000;
    if (*(int *)P(param_1 + 0x12) < -0x1c2) {
      param_1[2] = uVar13 | 0x3000;
    }
    else if (-1 < *(int *)P(param_1 + 0x12)) goto LAB_80027dec;
    piVar15[1] = *(int *)P(puVar16);
  }
LAB_80027dec:
  if ((char)param_1[0x16] != '\0') {
    param_1[2] = param_1[2] | 0x400;
    psVar2 = ((short *)P(P(*(u32 *)0x8009538Cu)));
    if (*(int *)P(puVar16) == -0x80000000) {
      iVar4 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P(param_1 + 0x2c) + 0x68))) + 0x58);
      FRAME(int, 40) = (((u32 *)0x800B9D64u))[iVar4 * 0x1e];
      FRAME(int, 48) = (((u32 *)0x800B9D6Cu))[iVar4 * 0x1e];
      FRAME(u32, 52) = (((u32 *)0x800B9D70u))[iVar4 * 0x1e];
      *piVar15 = *(int *)P(param_1 + 0x24);
      piVar15[2] = *(int *)P(param_1 + 0x28);
      FRAME(int, 44) = *(int *)P(param_1 + 0x26);
      piVar15[1] = FRAME(int, 44);
      FRAME(int, 44) = FRAME(int, 44) + -500;
      func_800194D0(psVar2,FRAME_ARR(int, 3, 16),&FRAME(int, 40),300,4);
      iVar4 = FRAME(int, 40) - *piVar15;
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      *piVar15 = *piVar15 + *(short *)P(((u8 *)0x800848D8u) + (u32)FRAME(u8, 28) * 4) * iVar4;
      iVar4 = FRAME(int, 48) - piVar15[2];
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      piVar15[2] = piVar15[2] + *(short *)P(((u8 *)0x800848DAu) + (u32)FRAME(u8, 28) * 4) * iVar4;
      if ((FRAME_ARR(int, 3, 16)[0] == -0x80000000) || (iVar4 = piVar15[1], FRAME_ARR(int, 3, 16)[0] <= iVar4)) {
        param_1[0x22] = 0;
        param_1[0x20] = 0;
      }
      else {
        iVar5 = iVar4 + (short)param_1[0x21];
        if ((short)param_1[0x21] < 1) {
          iVar5 = iVar4 + 0x14;
        }
        piVar15[1] = iVar5;
      }
    }
    else {
      iVar4 = (int)*(short *)P(((u8 *)0x800848B8u) + (u32)(u8)param_1[0x16] * 2);
      if (iVar4 == -1) {
        iVar5 = (int)(short)param_1[0x20];
        if ((iVar5 == 0) && (param_1[0x22] == 0)) {
          iVar4 = (u32)(u8)param_1[0x16] * 4;
          iVar10 = (int)((u32)param_1[6] << 0x10) >> 0x12;
          iVar5 = *(short *)P(((u8 *)0x800848D8u) + iVar4) * iVar10;
          iVar10 = *(short *)P(((u8 *)0x800848DAu) + iVar4) * iVar10;
        }
        else {
          iVar5 = -iVar5;
          iVar10 = -(int)(short)param_1[0x22];
        }
        iVar5 = *piVar15 + iVar5;
        iVar10 = piVar15[2] + iVar10;
      }
      else {
        iVar6 = rsin(iVar4);
        uVar13 = param_1[6];
        iVar5 = iVar6 * (short)uVar13 >> 0xe;
        iVar7 = rcos(iVar4);
        uVar1 = param_1[6];
        iVar4 = *(short *)P(*(int *)P(param_1 + 0x1e) + 2) - iVar4;
        iVar9 = iVar4;
        if (iVar4 < 0) {
          iVar9 = -iVar4;
        }
        iVar10 = iVar7 * (short)uVar1 >> 0xe;
        iVar8 = iVar4;
        if ((1999 < iVar9) && (iVar8 = iVar4 + -0x1000, iVar4 < 1)) {
          iVar8 = iVar4 + 0x1000;
        }
        iVar4 = iVar8;
        if (iVar8 < 0) {
          iVar4 = -iVar8;
        }
        if (((iVar4 < 0x708) || (param_1 != ((u16 *)P(P(*(u32 *)0x8009590Cu))))) || (*(int *)P(param_1 + 0x12) != 0)) {
          if ((*(char *)P((int)param_1 + 0x2f) == '\0') && ((param_1[1] == 2 || (param_1[1] == 6))))
          {
            sVar3 = *(short *)P(*(int *)P(param_1 + 0x1e) + 2);
            if (iVar8 < 1) {
              sVar3 = sVar3 + 0x20;
            }
            else {
              sVar3 = sVar3 + -0x20;
            }
            *(short *)P(*(int *)P(param_1 + 0x1e) + 2) = sVar3;
            func_80028E60((int)param_1,
                         (u16)*(u8 *)P(*(int *)P(*(int *)P(param_1 + 0x2e) + 0x10) + 2),
                         (u16)*(u8 *)P(*(int *)P(*(int *)P(param_1 + 0x2e) + 0x10) + 3));
          }
          iVar5 = iVar6 * (short)uVar13 >> 0xf;
          iVar10 = iVar7 * (short)uVar1 >> 0xf;
        }
        iVar5 = *piVar15 - iVar5;
        iVar10 = piVar15[2] - iVar10;
      }
      *piVar15 = iVar5;
      piVar15[2] = iVar10;
    }
  }
  if (((int)*(short *)P(iVar17 + 0x5a) & 0x8000U) != 0) {
    while( true ) {
      iVar4 = func_80019FE8(iVar17,0xffff);
      uVar14 = (u32)(short)(u16)iVar4;
      if ((int)uVar14 < 0) break;
      if ((u16 *)P((((u32 *)0x800B9D84u))[uVar14 * 0x1e]) != param_1) {
        if ((*(u16 *)P(((u8 *)0x800B9D82u) + uVar14 * 0x78) & 1) == 0) {
          if (((*(u16 *)P(((u8 *)0x800B9D82u) + uVar14 * 0x78) & 8) == 0) && ((param_1[2] & 0x20) == 0))
          {
            param_1[2] = param_1[2] | 0x8000;
            iVar5 = *piVar15;
            iVar4 = piVar15[2];
            if ((*(short *)0x80095B20u) < 0) {
              iVar9 = -(int)(short)param_1[6];
            }
            else {
              iVar9 = (int)(short)param_1[6];
            }
            if (iVar9 < 0) {
              iVar9 = iVar9 + 7;
            }
            *piVar15 = iVar5 - (iVar9 >> 3);
            if ((*(short *)0x80095B24u) < 0) {
              iVar9 = -(int)(short)param_1[6];
            }
            else {
              iVar9 = (int)(short)param_1[6];
            }
            if (iVar9 < 0) {
              iVar9 = iVar9 + 7;
            }
            piVar15[2] = piVar15[2] - (iVar9 >> 3);
            iVar9 = (((u32 *)0x800B9D68u))[uVar14 * 0x1e] - (int)(short)(((u16 *)0x800B9D7Eu))[uVar14 * 0x3c];
            if ((int)(((u32 *)0x800B9D68u))[*(short *)P(iVar17 + 0x58) * 0x1e] < iVar9) {
              *piVar15 = iVar5;
              piVar15[2] = iVar4;
              if ((*(u16 *)P(((u8 *)0x800B9D82u) + uVar14 * 0x78) & 4) == 0) {
                param_1[0x21] = 10;
              }
              else {
                param_1[0x21] = 0;
                *(int *)P(puVar16) = iVar9;
                piVar15[1] = iVar9;
                param_1[0x12] = 0;
                param_1[0x13] = 0;
                param_1[0x14] = param_1[0x14] & 0xff80;
                param_1[2] = param_1[2] & 0x7eff;
              }
            }
            else {
              if (((((u32 *)0x800B9D68u))[uVar14 * 0x1e] + (int)(short)(((u16 *)0x800B9D7Eu))[uVar14 * 0x3c] <
                   (int)(((u32 *)0x800B9D68u))[*(short *)P(iVar17 + 0x58) * 0x1e]) &&
                 ((((uVar13 = param_1[1], uVar13 == 0 || (uVar13 == 2)) || (uVar13 == 5)) ||
                  (uVar13 == 6)))) {
                iVar4 = func_80029060((((u32 *)0x800B9D64u))[uVar14 * 0x1e] - *piVar15,
                                     (((u32 *)0x800B9D6Cu))[uVar14 * 0x1e] - piVar15[2],
                                     (int)*(short *)P(*(int *)P(param_1 + 0x1c) + 4));
                iVar4 = (int)(short)iVar4;
                if (iVar4 < 0) {
                  iVar4 = -iVar4;
                }
                uVar11 = 0x1003;
                if (iVar4 < 0x44c) {
                  uVar11 = 0x1000;
                }
                func_80026A3C((int)param_1,uVar11,1);
                func_8004EFE4((int)param_1,6);
              }
              if ((uVar14 & 1) == 0) {
                uVar13 = -param_1[3];
              }
              else {
                uVar13 = param_1[3];
              }
              *(u16 *)P(*(int *)P(param_1 + 0x1e) + 2) =
                   *(short *)P(*(int *)P(param_1 + 0x1e) + 2) + uVar13;
              if ((param_1[0x20] != 0) || (param_1[0x22] != 0)) {
                func_80028E60((int)param_1,
                             (u16)*(u8 *)P(*(int *)P(*(int *)P(param_1 + 0x2e) + 0x10) + 2),
                             (u16)*(u8 *)P(*(int *)P(*(int *)P(param_1 + 0x2e) + 0x10) + 3));
                if ((*(int *)P(param_1 + 0x38) != 0) && ((param_1[2] & 8) != 0)) {
                  *(u16 *)P(*(int *)P(param_1 + 0x38) + 2) = 0xffec;
                }
              }
            }
          }
        }
        else if (param_1[1] != 0x11) {
          param_1[0x23] = (u16)iVar4;
          param_1[2] = param_1[2] | 0x4000;
        }
      }
    }
  }
  return (int)(short)param_1[2];
}

