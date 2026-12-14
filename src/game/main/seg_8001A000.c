/* MAIN.EXE 0x8001A000-0x8001C000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8001A158 */
void func_8001A158(int param_1)
{
  int iVar1;
  iVar1 = (*(int *)0x8009538Cu);
  if ((param_1 == 0) && ((*(int *)0x8009538Cu) != 0)) {
    (*(int *)0x8009538Cu) = 0;
    param_1 = iVar1;
  }
  Mem_Free(P(param_1));
  return;
}

/* PS1 0x8001A194 */
int func_8001A194(int param_1)
{
  int iVar1;
  iVar1 = (*(int *)0x8009538Cu);
  (*(int *)0x80095390u) = func_80018DD4(param_1);
  (*(int *)0x8009538Cu) = iVar1;
  (*(int *)0x80095B30u) = iVar1;
  (*(u32 *)0x80095B2Cu) = *(u32 *)P(iVar1 + 4);
  return (*(int *)0x80095390u);
}

/* PS1 0x8001A1D0 */
void func_8001A1D0(void)
{
  u32 *puVar1;
  u32 uVar2;
  (*(int *)0x80095B30u) = (*(int *)0x80095390u);
  uVar2 = (*(int *)0x8009538Cu);
  puVar1 = (u32 *)P((*(int *)0x80095390u) + 4);
  (*(int *)0x8009538Cu) = (*(int *)0x80095390u);
  (*(int *)0x80095390u) = uVar2;
  (*(u32 *)0x80095B2Cu) = *puVar1;
  return;
}

/* PS1 0x8001A1F4 */
void func_8001A1F4(u32 param_1,char *param_2)
{
  char cVar1;
  char cVar2;
  u16 uVar3;
  u16 uVar4;
  u8 uVar5;
  int iVar6;
  u16 *puVar7;
  int iVar8;
  if ((u8)param_2[1] >> 4 == 8) {
    iVar6 = 0;
    iVar8 = 2;
    do {
      func_8001A1F4(param_1 + iVar6,param_2 + iVar8);
      iVar6 = iVar6 + 1;
      iVar8 = iVar8 + 8;
    } while (iVar6 < 4);
  }
  else {
    puVar7 = (u16 *)P(((u8 *)0x800BC328u) + ((int)param_1 >> 4) * 0x38 + (param_1 & 3) * 0xe);
    if (*param_2 == '\0') {
      cVar1 = param_2[2];
      cVar2 = param_2[3];
      puVar7[2] = 0;
      puVar7[1] = 0;
      uVar4 = ~CONCAT11(cVar1,cVar2);
      *puVar7 = uVar4;
      uVar3 = 0x2d;
      if (((uVar4 & 0x2000) != 0) || (uVar3 = 0xffd3, (uVar4 & 0x8000) != 0)) {
        puVar7[1] = uVar3;
      }
      uVar4 = 0x2d;
      if (((*puVar7 & 0x4000) != 0) || (uVar4 = 0xffd3, (*puVar7 & 0x1000) != 0)) {
        puVar7[2] = uVar4;
      }
      if ((u8)param_2[1] >> 4 == 7) {
        *(u8 *)P((int)puVar7 + 7) = 1;
      }
      else {
        *(u8 *)P((int)puVar7 + 7) = 0;
      }
      iVar6 = PadInfoMode(param_1,2,0);
      if (iVar6 == 0) {
        uVar5 = (u8)puVar7[4];
        *(u8 *)P(puVar7 + 5) = 0x40;
      }
      else {
        uVar5 = *(u8 *)P((int)puVar7 + 9);
        *(char *)P(puVar7 + 5) = (char)puVar7[4];
      }
      *(u8 *)P((int)puVar7 + 0xb) = uVar5;
      iVar6 = PadGetState(param_1);
      *(u8 *)P(puVar7 + 3) = 1;
      if (iVar6 == 1) {
        *(u8 *)P(puVar7 + 6) = 0;
      }
      if ((char)puVar7[6] == '\0') {
        PadSetAct(param_1,(u8 *)P(puVar7 + 5),2);
        if (iVar6 != 2) {
          if (iVar6 != 6) {
            return;
          }
          PadSetActAlign(param_1,((u8 *)0x80095398u));
        }
        *(u8 *)P(puVar7 + 6) = 1;
      }
    }
    else {
      *puVar7 = 0;
      puVar7[1] = 0;
      puVar7[2] = 0;
      *(u8 *)P(puVar7 + 3) = 0;
    }
  }
  return;
}

/* PS1 0x8001A3D4 */
void func_8001A3D4(void)
{
  int iVar1;
  func_8001A1F4(0,((u8 *)0x800BC2E0u));
  func_8001A1F4(0x10,((u8 *)0x800BC302u));
  { extern void modern_pad(void); modern_pad(); }   /* port: camera-relative movement (src/port/modern.c) */
  iVar1 = (*(int *)0x800BC3A0u) - (*(int *)0x800BC39Cu);
  if (iVar1 < 1) {
    if (iVar1 + (*(int *)0x800BC3A4u) < 1) {
      (*(u8 *)0x800BC330u) = 0;
      (*(u8 *)0x800BC331u) = 0;
      (*(int *)0x800BC39Cu) = (*(int *)0x800BC39Cu) + 1;
      return;
    }
    iVar1 = (*(int *)0x800BC398u) * (iVar1 + (*(int *)0x800BC3A4u));
    if ((*(int *)0x800BC3A4u) == 0) {
      trap(0x1c00);
    }
    if (((*(int *)0x800BC3A4u) == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    if ((*(char *)0x8001005Du) == '\0') {
      (*(u8 *)0x800BC330u) = 0;
      (*(u8 *)0x800BC331u) = 0;
    }
    else {
      (*(u8 *)0x800BC330u) = 0;
      (*(u8 *)0x800BC331u) = (u8)(iVar1 / (*(int *)0x800BC3A4u));
    }
  }
  else {
    iVar1 = (*(int *)0x800BC398u) * ((*(int *)0x800BC3A0u) - iVar1);
    if ((*(int *)0x800BC3A0u) == 0) {
      trap(0x1c00);
    }
    if (((*(int *)0x800BC3A0u) == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    if ((*(char *)0x8001005Du) == '\0') {
      (*(u8 *)0x800BC330u) = 0;
      (*(u8 *)0x800BC331u) = 0;
    }
    else {
      (*(u8 *)0x800BC330u) = 1;
      (*(u8 *)0x800BC331u) = (u8)(iVar1 / (*(int *)0x800BC3A0u));
    }
  }
  (*(int *)0x800BC39Cu) = (*(int *)0x800BC39Cu) + 2;
  return;
}

/* PS1 0x8001A544 */
int func_8001A544(int param_1)
{
  int iVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  u8 *puVar5;
  int iVar6;
  int iVar7;
  iVar1 = 0;
  puVar5 = (*(u32 *)0x800849B0u);
  while( true ) {
    if (puVar5 == (u8 *)P(0x0)) {
      return 0;
    }
    iVar3 = *(int *)P((int)((u32 *)0x800849B0u) + ((iVar1 << 0x10) >> 0xe));
    iVar7 = 0;
    iVar6 = iVar3 + 2;
    if (*(short *)P(iVar3 + 2) == -1) break;
    do {
      iVar3 = (iVar7 << 0x10) >> 0xf;
      iVar4 = iVar7 + 1;
      if (*(short *)P(iVar3 + iVar6) != *(short *)P(param_1 + iVar3 + 8)) break;
      iVar7 = iVar4;
    } while (*(short *)P((iVar4 * 0x10000 >> 0xf) + iVar6) != -1);
    if (*(short *)P(((iVar7 << 0x10) >> 0xf) + iVar6) == -1) break;
    puVar5 = ((u8 *)P(*(u32 *)P((int)((u32 *)0x800849B0u) + ((iVar1 + 1) * 0x10000 >> 0xe))));
    iVar1 = iVar1 + 1;
  }
  iVar7 = 3;
  do {
    sVar2 = (short)iVar7;
    iVar7 = iVar7 + -1;
    *(u16 *)P(param_1 + sVar2 * 2 + 8) = *(u16 *)P(param_1 + (sVar2 + -1) * 2 + 8);
  } while (0 < iVar7 * 0x10000);
  *(u16 *)P(param_1 + 8) = 0;
  return (int)*((short *)P(*(u32 *)P((int)((u32 *)0x800849B0u) + ((iVar1 << 0x10) >> 0xe))));
}

/* PS1 0x8001A668 */
int func_8001A668(int param_1,short param_2)
{
  u16 uVar1;
  short sVar2;
  u16 *puVar3;
  short sVar4;
  int iVar5;
  u16 *puVar6;
  iVar5 = 0;
  if ((*(u32 *)0x800849B0u) != (u8 *)P(0x0)) {
    do {
      puVar3 = ((u16 *)P(*(u32 *)P((int)((u32 *)0x800849B0u) + ((iVar5 << 0x10) >> 0xe))));
      iVar5 = iVar5 + 1;
      if ((u32)*puVar3 == (int)param_2) {
        puVar6 = puVar3 + 1;
        iVar5 = 0;
        sVar4 = 0;
        uVar1 = puVar3[1];
        while (uVar1 != 0xffff) {
          iVar5 = iVar5 + 1;
          sVar4 = (short)iVar5;
          uVar1 = *(u16 *)P((iVar5 * 0x10000 >> 0xf) + (int)puVar6);
        }
        iVar5 = 1;
        if (1 < sVar4) {
          do {
            sVar2 = (short)iVar5;
            iVar5 = iVar5 + 1;
            *(u16 *)P(param_1 + (sVar2 + -1) * 2 + 8) = puVar6[sVar2];
          } while (iVar5 * 0x10000 >> 0x10 < (int)sVar4);
        }
        *(u16 *)P(param_1 + 6) = 1;
        return (int)(short)*puVar6;
      }
    } while (*(int *)P((int)((u32 *)0x800849B0u) + (iVar5 * 0x10000 >> 0xe)) != 0);
  }
  return 0;
}

/* PS1 0x8001A774 */
int func_8001A774(short param_1)
{
  return (int)*(short *)P(((u8 *)0x800BC328u) + param_1 * 0x38);
}

/* PS1 0x8001A7A4 */
u8 func_8001A7A4(short param_1)
{
  return (((u8 *)0x800BC32Eu))[param_1 * 0x38];
}

/* PS1 0x8001A7D4 */
int func_8001A7D4(u16 *param_1,u16 param_2)
{
  u16 uVar1;
  short sVar2;
  int iVar3;
  uVar1 = param_1[3];
  if (((short)param_1[3] < 6) &&
     (param_1[3] = uVar1 + 1, (int)((u32)(u16)(uVar1 + 1) << 0x10) < 0)) {
    param_2 = 0;
  }
  uVar1 = *param_1;
  *param_1 = param_2;
  param_1[1] = uVar1;
  param_1[2] = param_2 & ~uVar1;
  if ((param_1[1] != param_2) && (param_2 != 0)) {
    iVar3 = 3;
    if (5 < (short)param_1[3]) {
      param_1[4] = 0;
    }
    do {
      sVar2 = (short)iVar3;
      iVar3 = iVar3 + -1;
      param_1[sVar2 + 4] = param_1[sVar2 + 3];
    } while (0 < iVar3 * 0x10000);
    param_1[3] = 0;
    param_1[4] = *param_1;
  }
  return (int)(short)param_2;
}

/* PS1 0x8001A890 */
u16 func_8001A890(u32 param_1)
{
  func_8001A3D4();
  return *(u16 *)P(((u8 *)0x800BC328u) + ((int)param_1 >> 4) * 0x38 + (param_1 & 3) * 0xe);
}

/* PS1 0x8001A8E8 */
void func_8001A8E8(void)
{
  if ((*(char *)0x800BC32Fu) == '\0') {
    (*(u8 *)0x80010047u) = (*(u8 *)0x80010047u) & 0xfe;
    return;
  }
  (*(u8 *)0x80010047u) = (*(u8 *)0x80010047u) | 1;
  return;
}

/* PS1 0x8001A924 */
int func_8001A924(u16 param_1)
{
  int iVar1;
  u16 uVar2;
  int iVar3;
  iVar3 = 0;
  iVar1 = (int)(*(short *)0x8009539Eu) << 3;
  uVar2 = param_1;
  do {
    if ((param_1 & (u8)(((u8 *)0x80011210u))[iVar3]) == 0) {
      uVar2 = uVar2 & ~(u16)(u8)(((u8 *)0x80011210u))[iVar1];
    }
    else {
      uVar2 = uVar2 | (u8)(((u8 *)0x80011210u))[iVar1];
    }
    iVar3 = iVar3 + 1;
    iVar1 = iVar1 + 1;
  } while (iVar3 < 8);
  return (int)(short)uVar2;
}

/* PS1 0x8001AA34 */
void func_8001AA34(u32 param_1,u8 param_2,u8 param_3)
{
  int iVar1;
  iVar1 = ((int)param_1 >> 4) * 0x38 + (param_1 & 3) * 0xe;
  if ((*(char *)0x8001005Du) == '\0') {
    (((u8 *)0x800BC328u))[iVar1 + 8] = 0;
    (((u8 *)0x800BC328u))[iVar1 + 9] = 0;
    return;
  }
  (((u8 *)0x800BC328u))[iVar1 + 8] = param_2;
  (((u8 *)0x800BC328u))[iVar1 + 9] = param_3;
  return;
}

/* PS1 0x8001AA94 */
void func_8001AA94(u32 param_1,u32 param_2,u32 param_3,u32 param_4)
{
  (*(u32 *)0x800BC39Cu) = 0;
  (*(u32 *)0x800BC398u) = param_2;
  (*(u32 *)0x800BC3A0u) = param_3;
  (*(u32 *)0x800BC3A4u) = param_4;
  return;
}

/* PS1 0x8001AAB0 */
void func_8001AAB0(short param_1,u16 *param_2,u16 *param_3)
{
  *param_2 = *(u16 *)P(((u8 *)0x800BC32Au) + param_1 * 0x38);
  *param_3 = *(u16 *)P(((u8 *)0x800BC32Cu) + param_1 * 0x38);
  return;
}

/* PS1 0x8001AAEC */
int func_8001AAEC(short param_1)
{
  int iVar1;
  int iVar2;
  if (((int *)P(P(*(u32 *)0x800953A4u))) != (int *)P(0x0)) {
    iVar2 = 0;
    if (0 < (*((int *)P(P(*(u32 *)0x800953A4u))))) {
      iVar1 = 0;
      do {
        iVar1 = *(int *)P((int)((int *)P(P(*(u32 *)0x800953A4u))) + (iVar1 >> 0xe) + 4);
        iVar2 = iVar2 + 1;
        if (*(short *)P(iVar1 + 6) == param_1) {
          return iVar1;
        }
        iVar1 = iVar2 * 0x10000;
      } while (iVar2 * 0x10000 >> 0x10 < (*((int *)P(P(*(u32 *)0x800953A4u)))));
    }
  }
  if (((int *)P(P(*(u32 *)0x800953A8u))) != (int *)P(0x0)) {
    iVar2 = 0;
    if (0 < (*((int *)P(P(*(u32 *)0x800953A8u))))) {
      iVar1 = 0;
      do {
        iVar1 = *(int *)P((int)((int *)P(P(*(u32 *)0x800953A8u))) + (iVar1 >> 0xe) + 4);
        iVar2 = iVar2 + 1;
        if (*(short *)P(iVar1 + 6) == param_1) {
          return iVar1;
        }
        iVar1 = iVar2 * 0x10000;
      } while (iVar2 * 0x10000 >> 0x10 < (*((int *)P(P(*(u32 *)0x800953A8u)))));
    }
  }
  if (((int *)P(P(*(u32 *)0x800953ACu))) != (int *)P(0x0)) {
    iVar2 = 0;
    if (0 < (*((int *)P(P(*(u32 *)0x800953ACu))))) {
      iVar1 = 0;
      do {
        iVar1 = *(int *)P((int)((int *)P(P(*(u32 *)0x800953ACu))) + (iVar1 >> 0xe) + 4);
        iVar2 = iVar2 + 1;
        if (*(short *)P(iVar1 + 6) == param_1) {
          return iVar1;
        }
        iVar1 = iVar2 * 0x10000;
      } while (iVar2 * 0x10000 >> 0x10 < (*((int *)P(P(*(u32 *)0x800953ACu)))));
    }
  }
  return 0;
}

/* PS1 0x8001AC34 */
u32 func_8001AC34(short *param_1,short param_2)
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
      psVar8 = ((short *)0x80084CD8u);
      iVar3 = 0;
      sVar5 = (*(short *)0x80084CD8u);
      while ((sVar5 != param_2 && (*(short *)P((int)((short *)0x80084CD8u) + ((iVar3 << 0x10) >> 0xd)) != -1))
            ) {
        sVar5 = *(short *)P((int)((short *)0x80084CD8u) + ((iVar3 + 1) * 0x10000 >> 0xd));
        iVar3 = iVar3 + 1;
      }
      if (*(int *)P((int)((u32 *)0x80084CDCu) + ((iVar3 << 0x10) >> 0xd)) == 0) {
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
    func_8001BC18((int)param_1);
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

/* PS1 0x8001AEAC */
u32 func_8001AEAC(int param_1)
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
        iVar2 = iVar5 + iVar1;
        puVar4 = ((u32 *)P(*(u32 *)P(iVar1 + *(int *)P(*(int *)P(param_1 + 0xc) + 0x68))));
        *(u16 *)P(puVar4 + 0x14) = *((u16 *)P(*(u32 *)P(iVar2 + 0xc)));
        *(u16 *)P((int)puVar4 + 0x52) = *(u16 *)P(*(int *)P(iVar2 + 0xc) + 2);
        *(u16 *)P(puVar4 + 0x15) = *(u16 *)P(*(int *)P(iVar2 + 0xc) + 4);
        Coord_ApplyRotation(puVar4);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 * 0x10000 >> 0x10 < (int)*(short *)P(param_1 + 6));
  }
  *(u16 *)P(param_1 + 4) = 0xfffe;
  *(u16 *)P(param_1 + 2) = 0;
  return 0;
}

/* PS1 0x8001AFFC */
int func_8001AFFC(int param_1)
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
    Coord_ApplyRotation(puVar6);
  }
  iVar2 = 1;
  if (1 < *(short *)P(param_1 + 6)) {
    iVar3 = (int)((u32)uVar1 * -0x10000) >> 0x10;
    do {
      if (((int)*(short *)P(param_1 + 8) >> ((int)(short)iVar2 & 0x1fU) & 1U) != 0) {
        iVar4 = (short)iVar2 * 4;
        iVar5 = iVar7 + iVar4;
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
        Coord_ApplyRotation(puVar6);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 * 0x10000 >> 0x10 < (int)*(short *)P(param_1 + 6));
  }
  return (int)*(short *)P(param_1 + 2);
}

/* PS1 0x8001B3D4 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_8001B3D4(int param_1)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  u32 *puVar5;
  if (*(short *)P(*(int *)P(param_1 + 0x10) + 4) == 0) {
    uVar2 = func_8001AEAC(param_1);
    iVar4 = (int)(short)uVar2;
  }
  else {
    sVar1 = *(short *)P(param_1 + 2);
    *(short *)P(param_1 + 2) = sVar1 + 1;
    if ((*(u16 *)P(param_1 + 8) & 1) != 0) {
      puVar5 = (u32 *)P(*((u32 *)P(*(u32 *)P(*(int *)P(param_1 + 0xc) + 0x68))));
      func_8001B748(&FRAME(short, 0),((int *)P(*(u32 *)P(param_1 + 0x18))),sVar1);
      puVar5[6] = (int)FRAME(short, 0);
      puVar5[8] = (int)FRAME(short, 4);
      puVar5[7] = (int)*(short *)P(*(int *)P(param_1 + 0xc) + 0x56) * (int)FRAME(short, 2) >> 0xc;
      func_8001B748((short *)P(puVar5 + 0x14),(int *)P(*(int *)P(param_1 + 0x18) + 0x18),sVar1);
      Coord_ApplyRotation(puVar5);
    }
    iVar4 = 1;
    if (1 < *(short *)P(param_1 + 6)) {
      do {
        uVar3 = (u32)(short)iVar4;
        if (((int)*(short *)P(param_1 + 8) >> (uVar3 & 0x1f) & 1U) != 0) {
          puVar5 = ((u32 *)P(*(u32 *)P(uVar3 * 4 + *(int *)P(*(int *)P(param_1 + 0xc) + 0x68))));
          func_8001B748((short *)P(puVar5 + 0x14),
                       (int *)P(*(int *)P(param_1 + 0x18) + uVar3 * 0x18 + 0x18),sVar1);
          Coord_ApplyRotation(puVar5);
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 * 0x10000 >> 0x10 < (int)*(short *)P(param_1 + 6));
    }
    iVar4 = 0;
    if ((int)*(short *)P(*(int *)P(param_1 + 0x10) + 4) < (int)*(short *)P(param_1 + 2)) {
      *(u16 *)P(param_1 + 2) = 0;
    }
    else {
      iVar4 = (int)*(short *)P(param_1 + 2);
    }
  }
  return iVar4;
}

/* PS1 0x8001B598 */
void func_8001B598(int *param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  short *psVar5;
  short *psVar6;
  short *psVar7;
  psVar4 = (short *)P(*param_1);
  psVar5 = psVar4;
  if (psVar4[3] != 0) {
    psVar5 = psVar4 + -4;
  }
  psVar6 = (short *)P(param_1[1]);
  psVar7 = psVar6;
  if (psVar6[3] < *(short *)P((int)param_1 + 0xe)) {
    psVar7 = psVar6 + 4;
  }
  iVar3 = (int)(((u32)(u16)psVar6[3] - (u32)(u16)psVar4[3]) * 0x1000000) >> 0x10;
  iVar2 = (int)psVar6[3] - (int)psVar5[3];
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  iVar1 = (int)psVar7[3] - (int)psVar4[3];
  if (iVar1 == 0) {
    trap(0x1c00);
  }
  if ((iVar1 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  iVar2 = (int)(short)(iVar3 / iVar2);
  *(short *)P(param_1 + 2) = (short)((u32)(iVar2 * ((int)*psVar6 - (int)*psVar5)) >> 8);
  *(short *)P((int)param_1 + 10) =
       (short)((u32)(iVar2 * ((int)*(short *)P(param_1[1] + 2) - (int)psVar5[1])) >> 8);
  *(short *)P(param_1 + 3) =
       (short)((u32)(iVar2 * ((int)*(short *)P(param_1[1] + 4) - (int)psVar5[2])) >> 8);
  iVar2 = (int)(short)(iVar3 / iVar1);
  *(short *)P(param_1 + 4) = (short)((u32)(iVar2 * ((int)*psVar7 - (int)*(short *)P(*param_1))) >> 8);
  *(short *)P((int)param_1 + 0x12) =
       (short)((u32)(iVar2 * ((int)psVar7[1] - (int)*(short *)P(*param_1 + 2))) >> 8);
  *(short *)P(param_1 + 5) =
       (short)((u32)(iVar2 * ((int)psVar7[2] - (int)*(short *)P(*param_1 + 4))) >> 8);
  return;
}

/* PS1 0x8001B748 */
void func_8001B748(short *param_1,int *param_2,short param_3)
{
  int iVar1;
  int iVar2;
  iVar1 = param_2[1];
  if (*(short *)P(param_2[1] + 6) < param_3) {
    do {
      iVar2 = iVar1;
      param_2[1] = iVar2 + 8;
      iVar1 = iVar2 + 8;
    } while (*(short *)P(iVar2 + 0xe) < param_3);
    *param_2 = iVar2;
  }
  else {
    iVar1 = *param_2;
    if (*(short *)P(*param_2 + 6) <= param_3) goto LAB_8001b7f8;
    do {
      iVar2 = iVar1;
      *param_2 = iVar2 + -8;
      iVar1 = iVar2 + -8;
    } while (param_3 < *(short *)P(iVar2 + -2));
    param_2[1] = iVar2;
  }
  func_8001B598(param_2);
LAB_8001b7f8:
  iVar2 = ((int)param_3 - (int)*(short *)P(*param_2 + 6)) * 0x20;
  iVar1 = (int)*(short *)P(param_2[1] + 6) - (int)*(short *)P(*param_2 + 6);
  if (iVar1 == 0) {
    trap(0x1c00);
  }
  if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
    trap(0x1800);
  }
  (*(short *)0x80095B44u) = (short)(iVar2 / iVar1);
  if ((int)(*(short *)0x800953B0u) != (int)(*(short *)0x80095B44u)) {
    *(u32 *)0x80095B40u /*=A()*/ = (SVECTOR *)P((*(short *)0x80095B44u) * 8 + -0x7ff7b618);
    (*(short *)0x800953B0u) = (*(short *)0x80095B44u);
  }
  func_8001BD08(param_1,param_2,((SVECTOR *)P(P(*(u32 *)0x80095B40u))));
  return;
}

/* PS1 0x8001B898 */
int * func_8001B898(int *param_1)
{
  int iVar1;
  int iVar2;
  u8 *pbVar3;
  int iVar4;
  if (param_1 == (int *)P(0x0)) {
    Fatal("func_8001B898");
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
  *(u32 *)0x800953A0u /*=A()*/ = param_1;
  return param_1;
}

/* PS1 0x8001B988 */
short * func_8001B988(short *param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  iVar4 = 0;
  sVar1 = *param_1;
  while (sVar1 != -1) {
    iVar3 = (iVar4 << 0x10) >> 0xd;
    iVar2 = func_8001AAEC(*(short *)P((int)param_1 + iVar3 + 2));
    iVar4 = iVar4 + 1;
    *(int *)P((int)param_1 + iVar3 + 4) = iVar2;
    sVar1 = *(short *)P((iVar4 * 0x10000 >> 0xd) + (int)param_1);
  }
  return param_1;
}

/* PS1 0x8001BA14 */
u32 * func_8001BA14(u32 param_1,u32 param_2)
{
  u32 *puVar1;
  u32 *puVar2;
  puVar1 = Mem_Alloc(0x1c);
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
  puVar2 = Mem_Alloc((*(short *)P((int)puVar1 + 6) + 1) * 0x18);
  puVar1[6] = (u32)puVar2;
  return puVar1;
}

/* PS1 0x8001BAB0 */
void func_8001BAB0(int param_1)
{
  if (param_1 != 0) {
    Mem_Free(P(*(int *)P(param_1 + 0x18)));
    Mem_Free(P(param_1));
  }
  return;
}

/* PS1 0x8001BAE8 */
int func_8001BAE8(int param_1,short param_2)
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

/* PS1 0x8001BB5C */
int func_8001BB5C(int param_1,short param_2)
{
  short sVar1;
  u32 uVar2;
  if (*(short *)P(param_1 + 4) < 0) {
    return 0;
  }
  if (param_2 == 0) {
    sVar1 = *(short *)P(param_1 + 2) + 1;
    *(short *)P(param_1 + 2) = sVar1;
    if (sVar1 <= *(short *)P(*(int *)P(param_1 + 0x10) + 4)) goto LAB_8001bc04;
    sVar1 = *(short *)P(param_1 + 4);
    *(u16 *)P(param_1 + 2) = 0;
  }
  else {
    if (*(short *)P(param_1 + 2) < 0) {
      func_8001AFFC(param_1);
      goto LAB_8001bc04;
    }
    uVar2 = func_8001B3D4(param_1);
    if ((uVar2 & 0xffff) != 0) goto LAB_8001bc04;
    sVar1 = *(short *)P(param_1 + 4);
  }
  *(short *)P(param_1 + 4) = sVar1 + 1;
LAB_8001bc04:
  return (int)*(short *)P(param_1 + 2);
}

/* PS1 0x8001BC18 */
void func_8001BC18(int param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  piVar5 = ((int *)P(*(u32 *)P(param_1 + 0x18)));
  sVar1 = *(short *)P(*(int *)P(param_1 + 0x10) + 4);
  iVar3 = *(int *)P(*(int *)P(param_1 + 0x10) + 8);
  *piVar5 = iVar3;
  *(short *)P((int)piVar5 + 0xe) = sVar1;
  if (sVar1 != 0) {
    piVar5[1] = iVar3 + 8;
    func_8001B598(piVar5);
  }
  iVar3 = 0;
  if (0 < *(short *)P(param_1 + 6)) {
    iVar2 = 0;
    do {
      iVar4 = *(int *)P(*(int *)P(param_1 + 0x10) + (iVar2 >> 0x10) * 4 + 0xc);
      piVar5 = (int *)P(*(int *)P(param_1 + 0x18) + (iVar2 >> 0x10) * 0x18 + 0x18);
      *(short *)P((int)piVar5 + 0xe) = sVar1;
      *piVar5 = iVar4;
      if (sVar1 != 0) {
        piVar5[1] = iVar4 + 8;
        func_8001B598(piVar5);
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar3 * 0x10000;
    } while (iVar3 * 0x10000 >> 0x10 < (int)*(short *)P(param_1 + 6));
  }
  return;
}

/* PS1 0x8001BDE4 */
void func_8001BDE4(int param_1)
{
  int iVar1;
  u32 uVar2;
  (*(u16 *)0x80095B52u) = *(u16 *)P(param_1 + 0x10);
  (*(int *)0x80095B4Cu) = param_1;
  iVar1 = func_8001A544(param_1 + 0x10);
  (*(u16 *)0x80095B50u) = (u16)iVar1;
  (*(short *)0x80095B66u) = -1;
  (*(u32 *)0x80095B54u) = *(u32 *)P((*(int *)0x80095B4Cu) + 0x38);
  *(u32 *)0x80095B60u /*=A()*/ = ((u16 *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x5c)));
  (*(u32 *)0x80095B58u) = *(u32 *)P((*(int *)0x80095B4Cu) + 0x3c);
  (*(int *)0x80095B5Cu) = (*(int *)0x80095B4Cu) + 0x40;
  (*(u16 *)0x80095B64u) = (*((u16 *)P(P(*(u32 *)0x80095B60u))));
  if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x4000) == 0) {
    uVar2 = func_8001C254();
    if ((uVar2 & 0xffff) == 0) {
      if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x28) & 4) != 0) {
        func_8001BF08();
      }
    }
    else {
      func_8001C474();
    }
  }
  else {
    func_8001CC80();
  }
  if (((*(u16 *)0x80095B52u) & 4) != 0) {
    (*(u16 *)0x80095B52u) = (*(u16 *)0x80095B52u) & 0xfff;
  }
  PSX_CALL(int, (), ((((u32 *)0x80084C68u))[*(short *)P((*(int *)0x80095B4Cu) + 2)]))();
  if ((*(short *)0x80095B66u) != -1) {
    func_80026CF8();
  }
  return;
}

/* PS1 0x8001BF08 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_8001BF08(void)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  int *piVar2;
  u32 uVar3;
  int iVar4;
  u32 uVar5;
  u32 uVar6;
  int iVar7;
  piVar2 = ((int *)P(P(*(u32 *)0x80095B54u)));
  uVar3 = 0;
  if (*(int *)P((*(int *)0x80095B4Cu) + 0x24) < 1) {
    if (((*(u16 *)P((*(int *)0x80095B4Cu) + 0x28) & 4) == 0) ||
       (sVar1 = *(short *)P((*(int *)0x80095B4Cu) + 2), sVar1 == 4)) {
      uVar3 = 0;
    }
    else {
      if (sVar1 != 3) {
        if (sVar1 == 0x11) {
          if ((*(short *)0x80095B64u) == 0x1108) {
            return 1;
          }
          if (*(short *)P((*(int *)0x80095B60u) + 4) == -1) {
            return 0;
          }
        }
        if ((*(short *)P((*(int *)0x80095B4Cu) + 2) != 0xb) &&
           (iVar7 = (int)*(short *)P(*((int *)P(*(u32 *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68))) + 0x58),
           -1 < iVar7)) {
          (*((int *)P(P(*(u32 *)0x80095B54u)))) = (((u32 *)0x800B9D64u))[iVar7 * 0x1e];
          piVar2[2] = (((u32 *)0x800B9D6Cu))[iVar7 * 0x1e];
        }
        FRAME(u32, 4) = *(u32 *)P((*(int *)0x80095B4Cu) + 0x20);
        iVar7 = 0;
        do {
          iVar4 = rand();
          FRAME(int, 0) = (int)*(short *)P((*(int *)0x80095B4Cu) + 0xc);
          if (FRAME(int, 0) == 0) {
            trap(0x1c00);
          }
          if ((FRAME(int, 0) == -1) && (iVar4 == -0x80000000)) {
            trap(0x1800);
          }
          FRAME(int, 0) = ((*((int *)P(P(*(u32 *)0x80095B54u)))) + (iVar4 % FRAME(int, 0)) * 2) - FRAME(int, 0);
          iVar4 = rand();
          FRAME(int, 8) = (int)*(short *)P((*(int *)0x80095B4Cu) + 0xc);
          if (FRAME(int, 8) == 0) {
            trap(0x1c00);
          }
          if ((FRAME(int, 8) == -1) && (iVar4 == -0x80000000)) {
            trap(0x1800);
          }
          FRAME(int, 8) = (((int *)P(P(*(u32 *)0x80095B54u)))[2] + (iVar4 % FRAME(int, 8)) * 2) - FRAME(int, 8);
          uVar5 = rand();
          uVar6 = rand();
          func_800388E8(&FRAME(int, 0),(short)((uVar5 & 7) << 0xc),(short)((uVar6 & 7) << 0xc),6);
          iVar7 = iVar7 + 1;
        } while (iVar7 * 0x10000 >> 0x10 < 0x14);
        func_80026E54(3);
        if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
          func_80030D0C(8);
        }
        (*(u16 *)0x80095668u) = 0;
        func_80026BE0((*(int *)0x80095B4Cu),1);
        iVar7 = func_8001BAE8((*(int *)0x80095B60u),0x300);
        if ((iVar7 << 0x10 < 0) || (*(short *)P((*(int *)0x80095B4Cu) + 8) == 0)) {
          (*(short *)0x80095B64u) = 0x1108;
          (*(short *)0x80095B66u) = 1;
          func_8004EFE4((*(int *)0x80095B4Cu),8);
          iVar7 = (*(int *)0x80095B4Cu);
          *(u16 *)P((*(int *)0x80095B4Cu) + 8) = 0;
          func_800499CC(iVar7);
        }
        else {
          (*(short *)0x80095B64u) = 0x300;
          (*(short *)0x80095B66u) = 1;
        }
        iVar7 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar4 = 0;
          do {
            iVar7 = iVar7 + 1;
            if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar4 >> 0xd)) == (*(int *)0x80095B4Cu)) goto LAB_8001c228;
            iVar4 = iVar7 * 0x10000;
          } while (iVar7 * 0x10000 >> 0x10 < 5);
        }
        func_80026A3C((*(int *)0x80095B4Cu),(int)(*(short *)0x80095B64u),(*(short *)0x80095B66u));
        (*(short *)0x80095B66u) = -1;
LAB_8001c228:
        func_8004EFE4((*(int *)0x80095B4Cu),0x16);
        func_8002EEBC();
      }
      uVar3 = 1;
    }
  }
  return uVar3;
}

