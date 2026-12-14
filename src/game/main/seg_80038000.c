/* MAIN.EXE 0x80038000-0x8003A000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80038260 */
void func_80038260(void *param_1,u8 param_2,u8 param_3,u8 param_4)
{
  void *p;
  p = (void *)P(GsGetWorkBase());
  GsSetWorkBase(P((int)p + 0xc0));
  *(u8 *)P((int)p + 0xb) = 5;
                    /* Possible PsyQ macro: setPolyF4() + setSemiTrans(polyF4, 1) */
  *(u8 *)P((int)p + 0xf) = 0x2a;
  *(u8 *)P((int)p + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  *(u32 *)P((int)p + 4) = 0xe1000240;
  *(u16 *)P((int)p + 0x12) = 0xff88;
  *(u16 *)P((int)p + 0x16) = 0xff88;
  *(u16 *)P((int)p + 0x10) = 0xff60;
  *(u16 *)P((int)p + 0x14) = 0xa0;
  *(u16 *)P((int)p + 0x18) = 0xff60;
  *(u16 *)P((int)p + 0x1a) = 0x78;
  *(u16 *)P((int)p + 0x1c) = 0xa0;
  *(u16 *)P((int)p + 0x1e) = 0x78;
  *(u8 *)P((int)p + 0xc) = param_2;
  *(u8 *)P((int)p + 0xd) = param_3;
  *(u8 *)P((int)p + 0xe) = param_4;
  AddPrim(param_1,(void *)P((int)p + 8));
  AddPrim(param_1,p);
  return;
}

/* PS1 0x80038334 */
void func_80038334(void)
{
  ClearImage((RECT *)P((u8 *)0x80095710u),'\0','\0','\0');
  return;
}

/* PS1 0x80038364 */
void func_80038364(void *param_1)
{
  DrawPrim((void *)P((int)param_1 + 8));
  DrawPrim(param_1);
  return;
}

/* PS1 0x80038394 */
void func_80038394(void *param_1,void *param_2)
{
  AddPrim(param_1,(void *)P((int)param_2 + 8));
  AddPrim(param_1,param_2);
  return;
}

/* PS1 0x800383D4 */
void func_800383D4(int param_1,u32 param_2)
{
  *(u8 *)P(param_1 + 0xb) = 8;
  *(u8 *)P(param_1 + 0xf) = 0x3a;
  *(u8 *)P(param_1 + 3) = 1;
  *(u32 *)P(param_1 + 4) = (param_2 & 3) << 5 | 0xe1000200;
  return;
}

/* PS1 0x80038408 */
void func_80038408(void *param_1)
{
  DrawPrim((void *)P((int)param_1 + 8));
  DrawPrim(param_1);
  return;
}

/* PS1 0x80038438 */
void func_80038438(void *param_1,void *param_2)
{
  AddPrim(param_1,(void *)P((int)param_2 + 8));
  AddPrim(param_1,param_2);
  return;
}

/* PS1 0x80038478 */
void func_80038478(int param_1,u32 param_2)
{
  *(u8 *)P(param_1 + 0xb) = 5;
                    /* Possible PsyQ macro: setPolyF4() + setSemiTrans(polyF4, 1) */
  *(u8 *)P(param_1 + 0xf) = 0x2a;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  *(u8 *)P(param_1 + 3) = 1;
  *(u32 *)P(param_1 + 4) = (param_2 & 3) << 5 | 0xe1000200;
  return;
}

/* PS1 0x800384AC */
void func_800384AC(int param_1)
{
  if (param_1 != 0) {
    Mem_Free(P(*(int *)P(param_1 + 0x18)));
    Mem_Free(P(*(int *)P(param_1 + 0x1c)));
    Mem_Free(P(param_1));
  }
  return;
}

/* PS1 0x800384F0 */
u32 * func_800384F0(u32 param_1,u16 param_2)
{
  u32 uVar1;
  u32 uVar2;
  u32 uVar3;
  u16 *puVar4;
  u32 *puVar5;
  u32 *puVar6;
  u32 uVar7;
  puVar4 = ((u16 *)P(P(*(u32 *)0x80095B94u)));
  puVar5 = Mem_Alloc(0x58);
  uVar7 = (int)((u32)param_2 << 0x10) >> 0xe;
  *puVar5 = param_1;
  uVar3 = (*(u32 *)0x80095354u);
  uVar2 = (*(u32 *)0x80095350u);
  uVar1 = (int)puVar5 + 7U & 3;
  puVar6 = (u32 *)P(((int)puVar5 + 7U) - uVar1);
  *puVar6 = *puVar6 & -1 << ((((uVar1 + 1) * 8)) & 31) | (*(u32 *)0x80095350u) >> ((((3 - uVar1) * 8)) & 31);
  uVar1 = (u32)(puVar5 + 1) & 3;
  puVar6 = (u32 *)P((int)(puVar5 + 1) - uVar1);
  *puVar6 = *puVar6 & 0xffffffffU >> ((((4 - uVar1) * 8)) & 31) | uVar2 << uVar1 * 8;
  uVar1 = (int)puVar5 + 0xbU & 3;
  puVar6 = (u32 *)P(((int)puVar5 + 0xbU) - uVar1);
  *puVar6 = *puVar6 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar3 >> ((((3 - uVar1) * 8)) & 31);
  uVar1 = (u32)(puVar5 + 2) & 3;
  puVar6 = (u32 *)P((int)(puVar5 + 2) - uVar1);
  *puVar6 = *puVar6 & 0xffffffffU >> ((((4 - uVar1) * 8)) & 31) | uVar3 << uVar1 * 8;
  uVar3 = (*(u32 *)0x80095354u);
  uVar2 = (*(u32 *)0x80095350u);
  uVar1 = (int)puVar5 + 0xfU & 3;
  puVar6 = (u32 *)P(((int)puVar5 + 0xfU) - uVar1);
  *puVar6 = *puVar6 & -1 << ((((uVar1 + 1) * 8)) & 31) | (*(u32 *)0x80095350u) >> ((((3 - uVar1) * 8)) & 31);
  uVar1 = (u32)(puVar5 + 3) & 3;
  puVar6 = (u32 *)P((int)(puVar5 + 3) - uVar1);
  *puVar6 = *puVar6 & 0xffffffffU >> ((((4 - uVar1) * 8)) & 31) | uVar2 << uVar1 * 8;
  uVar1 = (int)puVar5 + 0x13U & 3;
  puVar6 = (u32 *)P(((int)puVar5 + 0x13U) - uVar1);
  *puVar6 = *puVar6 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar3 >> ((((3 - uVar1) * 8)) & 31);
  uVar1 = (u32)(puVar5 + 4) & 3;
  puVar6 = (u32 *)P((int)(puVar5 + 4) - uVar1);
  *puVar6 = *puVar6 & 0xffffffffU >> ((((4 - uVar1) * 8)) & 31) | uVar3 << uVar1 * 8;
  *(u16 *)P((int)puVar5 + 0x16) = 0;
  *(u16 *)P(puVar5 + 5) = param_2;
  puVar6 = Mem_Alloc(uVar7);
  puVar5[6] = (u32)puVar6;
  puVar6 = Mem_Alloc(uVar7);
  puVar5[7] = (u32)puVar6;
  puVar5[8] = 0;
  func_8004DE78(puVar4,(int)(puVar5 + 9),0,0);
  SetSemiTrans(P((int)(puVar5 + 9)),1);
  return puVar5;
}

/* PS1 0x800385EC */
void func_800385EC(int *param_1,int *param_2,short param_3,short param_4,short param_5)
{
  func_80036EF8(param_1,param_2,1,param_3,param_4,param_5);
  return;
}

/* PS1 0x80038630 */
void func_80038630(u8 param_1,u8 param_2,u8 param_3,int param_4)
{
  int *piVar1;
  int iVar2;
  int iVar3;
  iVar3 = 0;
  piVar1 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar2 = (*(int *)0x800956ECu);
  while( true ) {
    iVar2 = iVar2 + 1;
    piVar1 = piVar1 + 0x13;
    if (199 < iVar2) {
      piVar1 = ((u32 *)0x800881C4u);
      iVar2 = 0;
    }
    if (*piVar1 == 0) break;
    iVar3 = iVar3 + 1;
    if (199 < iVar3) {
      piVar1 = ((u32 *)0x800BC560u);
LAB_800386b8:
      *(u8 *)P(piVar1 + 1) = param_1;
      *(u8 *)P((int)piVar1 + 5) = param_2;
      *(u8 *)P((int)piVar1 + 6) = param_3;
      *(u8 *)P(piVar1 + 5) = 0;
      iVar2 = (*(int *)0x80095358u);
      piVar1[2] = param_4;
      piVar1[3] = iVar2;
      piVar1[4] = iVar2 + 5;
      *piVar1 = (int)ADDR_func_800358D8;
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar2 + 1;
  if (199 < iVar2 + 1) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_800386b8;
}

/* PS1 0x800386F0 */
void func_800386F0(int *param_1,u16 param_2,u16 param_3,int param_4)
{
  int *piVar1;
  int iVar2;
  int iVar3;
  iVar3 = 0;
  piVar1 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar2 = (*(int *)0x800956ECu);
  while( true ) {
    iVar2 = iVar2 + 1;
    piVar1 = piVar1 + 0x13;
    if (199 < iVar2) {
      piVar1 = ((u32 *)0x800881C4u);
      iVar2 = 0;
    }
    if (*piVar1 == 0) break;
    iVar3 = iVar3 + 1;
    if (199 < iVar3) {
      piVar1 = ((u32 *)0x800BC560u);
LAB_80038774:
      piVar1[2] = *param_1;
      piVar1[3] = param_1[1];
      iVar2 = param_1[2];
      *(u8 *)P(piVar1 + 6) = 0;
      *(u16 *)P(piVar1 + 5) = param_2;
      *(u16 *)P((int)piVar1 + 0x16) = param_3;
      piVar1[4] = iVar2;
      piVar1[1] = param_4;
      *piVar1 = (int)ADDR_func_800346E8;
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar2 + 1;
  if (199 < iVar2 + 1) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_80038774;
}

/* PS1 0x800387B4 */
void func_800387B4(int *param_1,u16 *param_2,int param_3,u8 param_4)
{
  u16 uVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  iVar4 = 0;
  piVar5 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar3 = (*(int *)0x800956ECu);
  while( true ) {
    iVar3 = iVar3 + 1;
    piVar5 = piVar5 + 0x13;
    if (199 < iVar3) {
      piVar5 = ((u32 *)0x800881C4u);
      iVar3 = 0;
    }
    iVar4 = iVar4 + 1;
    if (*piVar5 == 0) break;
    if (199 < iVar4) {
      piVar5 = ((u32 *)0x800BC560u);
LAB_80038848:
      piVar5[1] = *param_1;
      piVar5[2] = param_1[1];
      piVar5[3] = param_1[2];
      *(u16 *)P(piVar5 + 7) = *param_2;
      *(u16 *)P((int)piVar5 + 0x1e) = param_2[1];
      uVar1 = param_2[2];
      *(u8 *)P((int)piVar5 + 0x22) = param_4;
      psVar2 = ((short *)P(P(*(u32 *)0x8009538Cu)));
      piVar5[6] = param_3;
      piVar5[5] = piVar5[2] + -8000;
      *(u16 *)P(piVar5 + 8) = uVar1;
      iVar3 = func_80019040(psVar2,piVar5[1],piVar5[5],piVar5[3],8);
      piVar5[4] = iVar3;
      *piVar5 = (int)ADDR_func_80034410;
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar3 + 1;
  if (199 < (*(int *)0x800956ECu)) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_80038848;
}

/* PS1 0x800388E8 */
void func_800388E8(int *param_1,u16 param_2,u16 param_3,u8 param_4)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  iVar3 = 0;
  piVar2 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar1 = (*(int *)0x800956ECu);
  while( true ) {
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 0x13;
    if (199 < iVar1) {
      piVar2 = ((u32 *)0x800881C4u);
      iVar1 = 0;
    }
    if (*piVar2 == 0) break;
    iVar3 = iVar3 + 1;
    if (199 < iVar3) {
      piVar2 = ((u32 *)0x800BC560u);
LAB_8003896c:
      piVar2[1] = *param_1;
      piVar2[2] = param_1[1];
      iVar1 = param_1[2];
      *(u8 *)P((int)piVar2 + 0x16) = 0;
      *(u16 *)P(piVar2 + 4) = param_2;
      *(u16 *)P((int)piVar2 + 0x12) = param_3;
      *(u8 *)P(piVar2 + 5) = param_4;
      piVar2[3] = iVar1;
      *piVar2 = (int)ADDR_func_80034038;
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar1 + 1;
  if (199 < iVar1 + 1) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_8003896c;
}

/* PS1 0x80038AA0 */
void func_80038AA0(int *param_1,int param_2,u16 param_3,u16 param_4,int param_5,
                 int param_6,u16 param_7,u16 param_8,u8 param_9,
                 u8 param_10)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  iVar3 = 0;
  piVar2 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar1 = (*(int *)0x800956ECu);
  while( true ) {
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 0x13;
    if (199 < iVar1) {
      piVar2 = ((u32 *)0x800881C4u);
      iVar1 = 0;
    }
    if (*piVar2 == 0) break;
    iVar3 = iVar3 + 1;
    if (199 < iVar3) {
      piVar2 = ((u32 *)0x800BC560u);
LAB_80038b3c:
      *piVar2 = (int)ADDR_func_80033564;
      piVar2[1] = *param_1;
      piVar2[2] = param_1[1];
      iVar1 = param_1[2];
      piVar2[4] = param_2;
      *(u16 *)P(piVar2 + 8) = param_7;
      *(u16 *)P((int)piVar2 + 0x22) = param_8;
      piVar2[5] = param_5;
      *(u16 *)P(piVar2 + 7) = param_3;
      *(u16 *)P((int)piVar2 + 0x1e) = param_4;
      *(u8 *)P((int)piVar2 + 0x26) = param_9;
      *(u8 *)P((int)piVar2 + 0x25) = 0;
      *(u8 *)P(piVar2 + 9) = param_10;
      piVar2[3] = iVar1;
      piVar2[6] = param_6;
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar1 + 1;
  if (199 < iVar1 + 1) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_80038b3c;
}

/* PS1 0x80038B98 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80038B98(short param_1,short param_2,short param_3,int param_4)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  s32 lVar1;
  (*(u32 *)SPAD(0x1F800014u)) = 0;
  (*(u32 *)SPAD(0x1F800018u)) = 0;
  (*(u32 *)SPAD(0x1F80001Cu)) = 0;
  (*(short *)SPAD(0x1F800020u)) = param_1 - (*(short *)0x800B5CD8u);
  (*(short *)SPAD(0x1F800022u)) = param_2 - (*(short *)0x800B5CDCu);
  (*(short *)SPAD(0x1F800024u)) = param_3 - (*(short *)0x800B5CE0u);
  SetTransMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
  SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
  lVar1 = RotTransPers((SVECTOR *)P((short *)SPAD(0x1F800020u)),(s32 *)P(&FRAME(short, 0)),(s32 *)P((u8 *)SPAD(0x1F800028u)),
                       (s32 *)P((u8 *)SPAD(0x1F80002Cu)));
  FRAME(short, 4) = (short)lVar1;
  func_80031B60(FRAME(short, 0),FRAME(short, 2),FRAME(short, 4) + -5,param_4);
  return;
}

/* PS1 0x80038C64 */
void func_80038C64(short param_1,short param_2,short param_3,s32 *param_4)
{
  s32 lVar1;
  (*(short *)SPAD(0x1F800080u)) = param_1 - (*(short *)0x800B5CD8u);
  (*(short *)SPAD(0x1F800082u)) = param_2 - (*(short *)0x800B5CDCu);
  (*(short *)SPAD(0x1F800084u)) = param_3 - (*(short *)0x800B5CE0u);
  lVar1 = RotTransPers((SVECTOR *)P((short *)SPAD(0x1F800080u)),param_4,((u32 *)SPAD(0x1F800000u)),(s32 *)P((u16 *)SPAD(0x1F800010u)));
  *(short *)P(param_4 + 1) = (short)lVar1;
  return;
}

/* PS1 0x80038CD8 */
void func_80038CD8(void)
{
  (*(u32 *)SPAD(0x1F800014u)) = 0;
  (*(u32 *)SPAD(0x1F800018u)) = 0;
  (*(u32 *)SPAD(0x1F80001Cu)) = 0;
  SetTransMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
  SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
  return;
}

/* PS1 0x80038D14 */
void func_80038D14(short param_1,short param_2,short param_3,s32 *param_4)
{
  s32 lVar1;
  (*(u32 *)SPAD(0x1F800014u)) = 0;
  (*(u32 *)SPAD(0x1F800018u)) = 0;
  (*(u32 *)SPAD(0x1F80001Cu)) = 0;
  (*(short *)SPAD(0x1F800020u)) = param_1 - (*(short *)0x800B5CD8u);
  (*(short *)SPAD(0x1F800022u)) = param_2 - (*(short *)0x800B5CDCu);
  (*(short *)SPAD(0x1F800024u)) = param_3 - (*(short *)0x800B5CE0u);
  SetTransMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
  SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
  lVar1 = RotTransPers((SVECTOR *)P((short *)SPAD(0x1F800020u)),param_4,(s32 *)P((u8 *)SPAD(0x1F800028u)),(s32 *)P((u8 *)SPAD(0x1F80002Cu)))
  ;
  *(short *)P(param_4 + 1) = (short)lVar1;
  return;
}

/* PS1 0x80038DB0 */
void func_80038DB0(int *param_1,int *param_2,s32 *param_3,s32 *param_4)
{
  int iVar1;
  s32 lVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  iVar5 = param_2[1];
  iVar4 = *param_2 - *param_1;
  iVar3 = param_2[2] - param_1[2];
  iVar1 = param_1[1];
  lVar2 = ratan2(-iVar4,-iVar3);
  *param_4 = lVar2;
  lVar2 = SquareRoot0(iVar4 * iVar4 + iVar3 * iVar3);
  lVar2 = ratan2(iVar5 - iVar1,lVar2);
  *param_3 = lVar2;
  return;
}

/* PS1 0x80038E5C */
int func_80038E5C(int *param_1,int *param_2)
{
  int bVar1;
  int iVar2;
  s32 lVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  bVar1 = false;
  iVar6 = *param_1 - *param_2;
  iVar4 = param_1[1] - param_2[1];
  iVar5 = param_1[2] - param_2[2];
  iVar2 = abs(iVar6);
  if (((0x1000 < iVar2) || (iVar2 = abs(iVar4), 0x1000 < iVar2)) ||
     (iVar2 = abs(iVar5), 0x1000 < iVar2)) {
    bVar1 = true;
  }
  if (bVar1) {
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0xff;
    }
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xff;
    }
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0xff;
    }
    lVar3 = SquareRoot0((iVar6 >> 8) * (iVar6 >> 8) + (iVar4 >> 8) * (iVar4 >> 8) +
                        (iVar5 >> 8) * (iVar5 >> 8));
    iVar2 = lVar3 << 8;
  }
  else {
    iVar2 = SquareRoot0(iVar6 * iVar6 + iVar4 * iVar4 + iVar5 * iVar5);
  }
  return iVar2;
}

/* PS1 0x80038F98 */
int func_80038F98(int param_1,int param_2,int param_3)
{
  int bVar1;
  int iVar2;
  s32 lVar3;
  bVar1 = false;
  iVar2 = abs(param_1);
  if (((0x1000 < iVar2) || (iVar2 = abs(param_2), 0x1000 < iVar2)) ||
     (iVar2 = abs(param_3), 0x1000 < iVar2)) {
    bVar1 = true;
  }
  if (bVar1) {
    if (param_1 < 0) {
      param_1 = param_1 + 0xff;
    }
    if (param_2 < 0) {
      param_2 = param_2 + 0xff;
    }
    if (param_3 < 0) {
      param_3 = param_3 + 0xff;
    }
    lVar3 = SquareRoot0((param_1 >> 8) * (param_1 >> 8) + (param_2 >> 8) * (param_2 >> 8) +
                        (param_3 >> 8) * (param_3 >> 8));
    iVar2 = lVar3 << 8;
  }
  else {
    iVar2 = SquareRoot0(param_1 * param_1 + param_2 * param_2 + param_3 * param_3);
  }
  return iVar2;
}

/* PS1 0x800390B8 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800390B8(SVECTOR *param_1,short param_2,short param_3,short param_4)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  memset((u8 *)P(&FRAME(SVECTOR, 32)),'\0',8);
  FRAME(SVECTOR, 32).vx = param_2;
  FRAME(SVECTOR, 32).vy = param_3;
  FRAME(SVECTOR, 32).vz = param_4;
  RotMatrixYXZ(&FRAME(SVECTOR, 32),&FRAME(MATRIX, 0));
  ApplyMatrixSV(&FRAME(MATRIX, 0),param_1,&FRAME(SVECTOR, 40));
  param_1->vx = FRAME(SVECTOR, 40).vx;
  param_1->vy = FRAME(SVECTOR, 40).vy;
  param_1->vz = FRAME(SVECTOR, 40).vz;
  return;
}

/* PS1 0x80039164 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80039164(VECTOR *param_1,short param_2,short param_3,short param_4)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  memset((u8 *)P(&FRAME(SVECTOR, 32)),'\0',8);
  FRAME(SVECTOR, 32).vx = param_2;
  FRAME(SVECTOR, 32).vy = param_3;
  FRAME(SVECTOR, 32).vz = param_4;
  RotMatrixYXZ(&FRAME(SVECTOR, 32),&FRAME(MATRIX, 0));
  ApplyMatrixLV(&FRAME(MATRIX, 0),param_1,&FRAME(VECTOR, 40));
  param_1->vx = FRAME(VECTOR, 40).vx;
  param_1->vy = FRAME(VECTOR, 40).vy;
  param_1->vz = FRAME(VECTOR, 40).vz;
  return;
}

/* PS1 0x80039210 */
void func_80039210(void)
{
  u32 *puVar1;
  int iVar2;
  iVar2 = 0;
  puVar1 = ((u32 *)0x800881C4u);
  do {
    if ((u32)(*puVar1) != (u32)(0x0)) {
      PSX_CALL(int, (), (*puVar1))(puVar1);
    }
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 0x13;
  } while (iVar2 < 200);
  return;
}

/* PS1 0x80039268 */
void func_80039268(void)
{
  u32 *puVar1;
  int iVar2;
  iVar2 = 0;
  puVar1 = ((u32 *)0x800881C4u);
  do {
    if ((u32)(*puVar1) != ADDR_func_80031C64) {
      *puVar1 = 0;
    }
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 0x13;
  } while (iVar2 < 200);
  return;
}

/* PS1 0x800392A8 */
int func_800392A8(int *param_1,int param_2,int param_3,int param_4,short param_5)
{
  int iVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  iVar2 = param_2 / 10;
  psVar3 = (short *)P(*param_1);
  iVar1 = param_4 / 10;
  if (psVar3 != (short *)P(0x0)) {
    iVar4 = (int)*psVar3;
    if (((((iVar4 + -200 <= param_3 / 10) && (param_3 / 10 <= iVar4)) && (psVar3[2] <= iVar2)) &&
        ((psVar3[3] <= iVar1 && (iVar2 <= psVar3[4])))) && (iVar1 <= psVar3[5])) {
      if ((psVar3[1] == 0) || (iVar4 = func_80018E9C(psVar3,iVar2,iVar1), iVar4 != -0x80000000)) {
        return iVar4 * 10;
      }
      return -0x80000000;
    }
  }
  iVar2 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),param_2,param_3 + -300,param_4,(int)param_5);
  if ((param_3 <= iVar2) && (*(short *)P((*(int *)0x80095B2Cu) + 0xe) == -1)) {
    *param_1 = (*(int *)0x80095B2Cu);
  }
  return iVar2;
}

/* PS1 0x80039430 */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80039430(int *param_1,int *param_2,int *param_3,short param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  FRAME(int, 4) = *param_1;
  FRAME(int, 12) = *param_2 - FRAME(int, 4);
  FRAME(int, 8) = param_1[1];
  FRAME(int, 16) = param_2[1] - FRAME(int, 8);
  iVar8 = param_1[2];
  FRAME(int, 20) = param_2[2] - iVar8;
  iVar1 = func_80038F98(FRAME(int, 12),FRAME(int, 16),FRAME(int, 20));
  if (iVar1 == 0) {
    trap(0x1c00);
  }
  FRAME(int, 0) = 0;
  iVar7 = iVar8;
  iVar9 = FRAME(int, 8);
  iVar10 = FRAME(int, 4);
  for (iVar6 = 0x1f4000 / iVar1; iVar6 < 0x1000; iVar6 = iVar6 + 0x1f4000 / iVar1) {
    iVar2 = FRAME(int, 12) * iVar6;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xfff;
    }
    iVar3 = FRAME(int, 16) * iVar6;
    iVar2 = FRAME(int, 4) + (iVar2 >> 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    iVar4 = FRAME(int, 20) * iVar6;
    iVar3 = FRAME(int, 8) + (iVar3 >> 0xc);
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xfff;
    }
    iVar5 = iVar8 + (iVar4 >> 0xc);
    iVar4 = func_800392A8(&FRAME(int, 0),iVar2,iVar3,iVar5,param_4);
    if (iVar4 < iVar3) break;
    iVar7 = iVar5;
    iVar9 = iVar3;
    iVar10 = iVar2;
  }
  if (param_3 != (int *)P(0x0)) {
    *param_3 = iVar10;
    param_3[1] = iVar9;
    param_3[2] = iVar7;
  }
  return iVar6;
}

/* PS1 0x800399F4 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800399F4(u32 param_1,u16 param_2)
{
  u8 __frame[104] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  int iVar2;
  u16 *puVar3;
  GsBG *pGVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar9;
  if (param_1 < 0xb) {
    SetDepthCue(0xffff810c,0x2f282e0);
    (*(u32 *)0x8005B384u) = 0x4e2;
    while (iVar2 = (*(int *)0x800BC410u), 0 < (*(short *)0x800953CCu)) {
      func_8003C0CC(*(int *)P((*(int *)0x800BC410u) + 0x70));
      func_80028ADC(iVar2);
    }
    iVar9 = param_1 * 0x1c;
    *(u32 *)0x8009537Cu /*=A()*/ = (((u32 *)0x80011EB8u))[param_1 * 7];
    sVar8 = (short)((param_1 + 1) * 0x10000 >> 0x10);
    (*(u32 *)0x80095774u) = param_1;
    func_8004EF58(param_2,sVar8);
    func_80015B10();
    iVar2 = func_800189C4(((u8 *)P(P(*(u32 *)0x8009537Cu))),((char *)0x80011FF8u /* "title.tim" */));
    puVar3 = (u16 *)P(func_8004E430(0x2d));
    func_8004DD58(puVar3,(int)FRAME_ARR(u8, 72, 0),0x34,0x43);
    pGVar4 = (GsBG *)P(func_8004E6AC(iVar2));
    Mem_Free(P(iVar2));
    func_80038334();
    func_80017804();
    GsSortPoly(FRAME_ARR(u8, 72, 0),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    func_80017E48(pGVar4);
    (*(u16 *)0x8009535Cu) = 2;
    func_80016660(0);
    func_80017804();
    (*(u16 *)0x8009535Cu) = 2;
    func_80016660(0);
    func_80017E8C((int)pGVar4);
    func_800293D8(param_2,sVar8);
    psVar5 = (short *)P(func_800189C4(((u8 *)P(P(*(u32 *)0x8009537Cu))),((char *)0x80012004u /* "STAGE.CON" */)));
    func_8003A178(psVar5);
    func_80055B44();
    func_8004E600();
    func_8004B330(param_1);
    iVar6 = func_80029954(param_2,0,0,0,0);
    func_8002EE04(iVar6,0x1111);
    *(u32 *)P(*(int *)P(iVar6 + 0x58) + 0x18) = *(u32 *)P(((u8 *)0x80011EBCu) + iVar9);
    *(u32 *)P(*(int *)P(iVar6 + 0x58) + 0x1c) = *(u32 *)P(((u8 *)0x80011EC0u) + iVar9);
    *(u32 *)P(*(int *)P(iVar6 + 0x58) + 0x20) = *(u32 *)P(((u8 *)0x80011EC4u) + iVar9);
    *(u16 *)P(*(int *)P(iVar6 + 0x58) + 0x50) = 0;
    iVar7 = 0;
    *(u16 *)P(*(int *)P(iVar6 + 0x58) + 0x52) = *(u16 *)P(((u8 *)0x80011EC8u) + iVar9);
    *(u16 *)P(*(int *)P(iVar6 + 0x58) + 0x54) = 0;
    iVar2 = iVar6;
    (*(int *)0x80088044u) = iVar6;
    do {
      puVar1 = ((u8 *)0x80010007u) + iVar7;
      iVar7 = iVar7 + 1;
      *(u8 *)P(iVar2 + 0xb4) = *puVar1;
      iVar2 = iVar6 + iVar7;
    } while (iVar7 < 0x14);
    func_8003CAB0(param_2,param_1);
    if ((*(u8 *)0x80010006u) < 3) {
      (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) & 0xfffffff7;
    }
    else {
      iVar2 = rand();
      (*(u8 *)0x80010006u) = (char)iVar2 + (char)(iVar2 / 3) * -3;
      (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) | 8;
    }
    func_8003C200((u32)(*(u8 *)0x80010006u));
    func_8003BBA4(1);
    iVar2 = param_1 * 0x1c;
    (*(s32 *)0x800B5CD8u) = *(u32 *)P(((u8 *)0x80011EBCu) + iVar2);
    (*(int *)0x800B5CE8u) = *(int *)P(((u8 *)0x80011EC0u) + iVar2);
    (*(s32 *)0x800B5CE0u) = *(u32 *)P(((u8 *)0x80011EC4u) + iVar2);
    (*(s32 *)0x800B5CDCu) = (*(int *)0x800B5CE8u) + -10000;
    (*(u32 *)0x800B5CE4u) = (*(s32 *)0x800B5CD8u);
    (*(u32 *)0x800B5CECu) = (*(s32 *)0x800B5CE0u);
    func_80017804();
    func_80050104();
    func_8004DB78();
    func_8001A3D4();
    func_80016660(0);
  }
  else {
    AdtPrintf(((char *)0x80011FE4u /* "illigal stage id %d" */),param_1,in_a2,in_a3);
  }
  return;
}

/* PS1 0x80039D9C */
GsCOORDINATE2 * func_80039D9C(int param_1,GsCOORDINATE2 *param_2)
{
  GsCOORDINATE2 *base;
  u32 *puVar1;
  u32 uVar2;
  int iVar3;
  GsCOORDINATE2 *super;
  int iVar4;
  int iVar5;
  int iVar6;
  GsCOORDINATE2 *base_00;
  short sVar7;
  u16 uVar8;
  if (param_1 == 0) {
    Fatal("func_80039D9C");
  }
  base = (GsCOORDINATE2 *)P(Mem_Alloc(0x68));
  *(int *)P(base[1].coord.m[2] + 2) = param_1;
  uVar8 = *(u16 *)P(param_1 + 4);
  iVar5 = param_1 + 8;
  sVar7 = 0;
  base[1].coord.m[1][1] = uVar8;
  puVar1 = Mem_Alloc((int)((u32)uVar8 << 0x10) >> 0xe);
  *(u32 *)P(base[1].coord.m[2]) = A(puVar1);
  while( true ) {
    iVar6 = (int)sVar7;
    if (base[1].coord.m[1][1] <= iVar6) break;
    sVar7 = sVar7 + 1;
    uVar2 = func_80017C74(iVar5 + *(int *)P(iVar6 * 0x10 + iVar5 + 0xc));
    *(u32 *)P(iVar6 * 4 + *(int *)P(base[1].coord.m[2])) = uVar2 | 0xa0000000;
  }
  if (param_2 == (GsCOORDINATE2 *)P(0x0)) {
    param_2 = (GsCOORDINATE2 *)P((u8 *)0x80095BF8u);
  }
  GsInitCoordinate2(param_2,base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  *(u16 *)P(&base[1].flg) = 0;
  *(u16 *)P((int)&base[1].flg + 2) = 0;
  base[1].coord.m[0][0] = 0;
  Coord_ApplyRotation((u32 *)P(base));
  uVar8 = 0;
  base[1].coord.m[0][2] = -1;
  base[1].coord.m[1][0] = 0;
  do {
    iVar4 = (int)base[1].coord.m[1][1];
    iVar6 = (int)(short)uVar8;
    if (iVar4 <= iVar6) {
      base[1].coord.m[0][1] = *(short *)P(*((int *)P(*(u32 *)P(base[1].coord.m[2]))) + 0x1c);
      return base;
    }
    sVar7 = *(short *)P(iVar6 * 0x10 + iVar5);
    base_00 = ((GsCOORDINATE2 *)P(*(u32 *)P(iVar6 * 4 + *(int *)P(base[1].coord.m[2]))));
    super = base;
    if ((-1 < sVar7) && (iVar6 = 0, 0 < iVar4)) {
      iVar3 = 0;
      do {
        iVar6 = iVar6 + 1;
        if (sVar7 == *(short *)P((iVar3 >> 0x10) * 0x10 + iVar5 + 2)) {
          super = ((GsCOORDINATE2 *)P(*(u32 *)P((iVar3 >> 0x10) * 4 + *(int *)P(base[1].coord.m[2]))));
          break;
        }
        iVar3 = iVar6 * 0x10000;
      } while (iVar6 * 0x10000 >> 0x10 < iVar4);
    }
    GsInitCoordinate2(super,base_00);
    iVar6 = ((int)((u32)uVar8 << 0x10) >> 0xc) + iVar5;
    (base_00->coord).t[0] = (int)*(short *)P(iVar6 + 4);
    (base_00->coord).t[1] = (int)*(short *)P(iVar6 + 6);
    (base_00->coord).t[2] = (int)*(short *)P(iVar6 + 8);
    func_80017DEC(&base_00->flg,0);
    uVar8 = uVar8 + 1;
    base_00[1].flg = base_00[1].flg | 0x400;
  } while( true );
}

/* PS1 0x80039FD4 */
void func_80039FD4(u32 *param_1,u16 *param_2,int *param_3)
{
  int iVar1;
  u16 *puVar2;
  int iVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  u32 uVar7;
  u32 uVar8;
  u32 uVar9;
  u32 uVar10;
  u32 uVar11;
  uVar10 = 0;
  uVar11 = 0;
  uVar5 = 0;
  uVar6 = 0;
  uVar8 = 0;
  uVar4 = 0;
  puVar2 = (u16 *)P(*param_1);
  iVar3 = 0;
  uVar7 = uVar6;
  uVar9 = uVar8;
  if (0 < (int)param_1[1]) {
    do {
      uVar6 = (u32)*puVar2;
      if (((short)*puVar2 <= (short)uVar7) && (uVar6 = uVar7, (short)*puVar2 < (short)uVar10)) {
        uVar10 = (u32)*puVar2;
      }
      uVar8 = (u32)puVar2[1];
      if (((short)puVar2[1] <= (short)uVar9) && (uVar8 = uVar9, (short)puVar2[1] < (short)uVar11)) {
        uVar11 = (u32)puVar2[1];
      }
      if ((short)uVar4 < (short)puVar2[2]) {
        uVar4 = (u32)puVar2[2];
      }
      else if ((short)puVar2[2] < (short)uVar5) {
        uVar5 = (u32)puVar2[2];
      }
      iVar3 = iVar3 + 1;
      puVar2 = puVar2 + 4;
      uVar7 = uVar6;
      uVar9 = uVar8;
    } while (iVar3 < (int)param_1[1]);
  }
  *param_2 = (short)(((int)(short)uVar6 + (int)(short)uVar10) / 2);
  param_2[1] = (short)(((int)(short)uVar8 + (int)(short)uVar11) / 2);
  param_2[2] = (short)(((int)(short)uVar4 + (int)(short)uVar5) / 2);
  iVar3 = uVar4 - uVar5;
  if ((int)((uVar4 - uVar5) * 0x10000) < (int)((uVar8 - uVar11) * 0x10000)) {
    iVar3 = uVar8 - uVar11;
  }
  iVar1 = iVar3 << 0x10;
  if (iVar3 << 0x10 < (int)((uVar6 - uVar10) * 0x10000)) {
    iVar1 = (uVar6 - uVar10) * 0x10000;
  }
  *param_3 = (iVar1 >> 0x10) - (iVar1 >> 0x1f) >> 1;
  return;
}

