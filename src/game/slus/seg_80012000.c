/* SLUS_007.06 0x80012000-0x80014000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/slus_globals.h"

/* PS1 0x80012C60 */
void slus_80012C60(int *param_1,u32 param_2)
{
  int *piVar1;
  int iVar2;
  *(u32 *)0x8004C288u /*=A()*/ = param_1;
  if (param_1 == (int *)P(0x0)) {
    *(u32 *)0x8004C288u /*=A()*/ = ((u32 *)0x800DC000u);
  }
  piVar1 = ((int *)P(P(*(u32 *)0x8004C288u)));
  if (param_2 == 0) {
    iVar2 = 0x47ffe;
  }
  else {
    iVar2 = (param_2 >> 2) - 2;
  }
  (*((int *)P(P(*(u32 *)0x8004C288u)))) = iVar2;
  piVar1[1] = 0;
  return;
}

/* PS1 0x80012CB8 */
int slus_80012CB8(void)
{
  u32 uVar1;
  u32 *puVar2;
  u32 uVar3;
  uVar3 = 0;
  for (puVar2 = ((u32 *)P(P(*(u32 *)0x8004C288u))); puVar2 != (u32 *)P(0x0); puVar2 = (u32 *)P(puVar2[1])) {
    uVar1 = *puVar2;
    if (((uVar1 & 0x80000000) == 0) && (uVar3 < uVar1)) {
      uVar3 = uVar1;
    }
  }
  return uVar3 << 2;
}

/* PS1 0x80012D04 */
int slus_80012D04(void)
{
  u32 *puVar1;
  int iVar2;
  iVar2 = 0;
  for (puVar1 = ((u32 *)P(P(*(u32 *)0x8004C288u))); puVar1 != (u32 *)P(0x0); puVar1 = (u32 *)P(puVar1[1])) {
    if ((*puVar1 & 0x80000000) == 0) {
      iVar2 = iVar2 + *puVar1;
    }
  }
  return iVar2 << 2;
}

/* PS1 0x80012D48 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 * slus_80012D48(u32 param_1)
{
  u8 __frame[1040] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  u32 uVar2;
  u32 *puVar3;
  int iVar4;
  u32 uVar5;
  u32 *puVar6;
  if (((u32 *)P(P(*(u32 *)0x8004C288u))) == (u32 *)P(0x0)) {
    (*(u32 *)0x800DC000u) = 0x47ffe;
    (*(u32 *)0x800DC004u) = 0;
    *(u32 *)0x8004C288u /*=A()*/ = ((u32 *)0x800DC000u);
  }
  if ((param_1 & 3) != 0) {
    param_1 = param_1 + 4;
  }
  uVar5 = param_1 >> 2;
  if (((u32 *)P(P(*(u32 *)0x8004C288u))) != (u32 *)P(0x0)) {
    puVar3 = ((u32 *)P(P(*(u32 *)0x8004C288u)));
    do {
      uVar1 = *puVar3;
      if (((uVar1 & 0x80000000) == 0) && (uVar5 <= uVar1)) {
        if (uVar1 - uVar5 < 0x13) {
          *puVar3 = uVar1 | 0x80000000;
          puVar6 = puVar3 + 2;
        }
        else {
          uVar1 = *puVar3;
          uVar2 = puVar3[1];
          puVar6 = puVar3 + uVar5 + 2;
          *puVar3 = uVar5 | 0x80000000;
          puVar3[1] = (u32)puVar6;
          *puVar6 = (uVar1 - uVar5) - 2;
          puVar6[1] = uVar2;
          puVar6 = puVar3 + 2;
        }
        break;
      }
      puVar3 = (u32 *)P(puVar3[1]);
      puVar6 = (u32 *)P(0x0);
    } while (puVar3 != (u32 *)P(0x0));
    if (puVar6 != (u32 *)P(0x0)) {
      return puVar6;
    }
  }
  uVar1 = 0;
  for (puVar3 = ((u32 *)P(P(*(u32 *)0x8004C288u))); puVar3 != (u32 *)P(0x0); puVar3 = (u32 *)P(puVar3[1])) {
    uVar2 = *puVar3;
    if (((uVar2 & 0x80000000) == 0) && (uVar1 < uVar2)) {
      uVar1 = uVar2;
    }
  }
  iVar4 = 0;
  for (puVar3 = ((u32 *)P(P(*(u32 *)0x8004C288u))); puVar3 != (u32 *)P(0x0); puVar3 = (u32 *)P(puVar3[1])) {
    if ((*puVar3 & 0x80000000) == 0) {
      iVar4 = iVar4 + *puVar3;
    }
  }
  sprintf(FRAME_ARR(char, 1024, 0),((char *)0x80011000u /* "OUT OF MEMORY\nREQUEST=%d\nFREE=%d(%d)\n" */),uVar5 << 2,uVar1 << 2,iVar4 << 2);
  slus_80013598(FRAME_ARR(char, 1024, 0));
  return (u32 *)P(0x0);
}

/* PS1 0x80012F18 */
u32 * slus_80012F18(u32 *param_1,u32 param_2)
{
  int *piVar1;
  u32 uVar2;
  u32 uVar3;
  u32 *puVar4;
  u32 uVar5;
  int iStack_18;
  u32 uStack_14;
  if (param_1 == (u32 *)P(0x0)) {
    param_1 = slus_80012D48(param_2);
  }
  else {
    if ((param_2 & 3) != 0) {
      param_2 = param_2 + 4;
    }
    uVar5 = param_2 >> 2;
    uVar2 = param_1[-2];
    puVar4 = (u32 *)P(param_1[-1]);
    if (uVar2 < uVar5) {
      if (((puVar4 == (u32 *)P(0x0)) || ((int)*puVar4 < 0)) ||
         (uVar2 = uVar2 & 0x7fffffff, uVar2 + *puVar4 + 2 < uVar5)) {
        puVar4 = slus_80012D48(uVar5 << 2);
        if (param_1 != (u32 *)P(0x0)) {
          uVar2 = slus_8001327C((int)param_1);
          if (uVar5 < uVar2) {
            uVar2 = uVar5;
          }
          memcpy((u8 *)P(puVar4),(u8 *)P(param_1),uVar2);
        }
        slus_80013174((int)param_1);
        param_1 = puVar4;
      }
      else {
        param_1[-2] = uVar2;
        uVar3 = (uVar2 + *puVar4) - uVar5;
        if (0x10 < uVar3) {
          uVar2 = puVar4[1];
          param_1[-2] = uVar5 | 0x80000000;
          param_1[-1] = (u32)(param_1 + uVar5);
          param_1[uVar5] = uVar3;
          param_1[uVar5 + 1] = uVar2;
          return param_1;
        }
        param_1[-2] = uVar2 + *puVar4 + 2 | 0x80000000;
        param_1[-1] = puVar4[1];
      }
    }
    else {
      param_1[-2] = uVar2 & 0x7fffffff;
      uVar2 = (uVar2 & 0x7fffffff) - uVar5;
      if (0x12 < uVar2) {
        iStack_18 = uVar2 - 2;
        uStack_14 = param_1[-1];
        param_1[-2] = uVar5 | 0x80000000;
        param_1[-1] = (u32)(param_1 + uVar5);
        if ((puVar4 != (u32 *)P(0x0)) && ((~*puVar4 & 0x80000000) != 0)) {
          iStack_18 = uVar2 + *puVar4;
          uStack_14 = puVar4[1];
        }
        piVar1 = (int *)P(param_1[-1]);
        *piVar1 = iStack_18;
        piVar1[1] = uStack_14;
      }
    }
  }
  return param_1;
}

/* PS1 0x80013120 */
u32 * slus_80013120(u32 param_1,u8 param_2)
{
  u32 *puVar1;
  puVar1 = slus_80012D48(param_1);
  memset((u8 *)P(puVar1),param_2,param_1);
  return puVar1;
}

/* PS1 0x80013174 */
void slus_80013174(int param_1)
{
  int *piVar1;
  u32 *puVar2;
  int *piVar3;
  u32 uVar4;
  if (param_1 != 0) {
    if (-1 < *(int *)P(param_1 + -8)) {
      slus_80013598(((char *)0x80011028u /* "DOUBLE MEMORY RELEASE" */));
    }
    uVar4 = *(u32 *)P(param_1 + -8) & 0x7fffffff;
    *(u32 *)P(param_1 + -8) = uVar4;
    puVar2 = ((u32 *)P(*(u32 *)P(param_1 + -4)));
    if (puVar2 != (u32 *)P(0x0)) {
      if ((~*puVar2 & 0x80000000) != 0) {
        *(u32 *)P(param_1 + -8) = uVar4 + 2 + *puVar2;
        *(u32 *)P(param_1 + -4) = puVar2[1];
      }
    }
    piVar3 = ((int *)P(P(*(u32 *)0x8004C288u)));
    if (((int *)P(P(*(u32 *)0x8004C288u))) != (int *)P(0x0)) {
      do {
        piVar1 = (int *)P(piVar3[1]);
        if (piVar1 == (int *)P(param_1 + -8)) break;
        piVar3 = piVar1;
      } while (piVar1 != (int *)P(0x0));
      if ((piVar3 != (int *)P(0x0)) && (-1 < *piVar3)) {
        *piVar3 = *piVar3 + 2 + *(int *)P(param_1 + -8);
        piVar3[1] = *(int *)P(param_1 + -4);
      }
    }
  }
  return;
}

/* PS1 0x8001327C */
int slus_8001327C(int param_1)
{
  return *(int *)P(param_1 + -8) << 2;
}

/* PS1 0x80013288 */
u32 * slus_80013288(u32 *param_1)
{
  u32 *puVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 *puVar4;
  u32 *puVar5;
  u32 uVar6;
  u32 uStack_28;
  u32 *puStack_24;
  puVar5 = param_1 + -2;
  uVar6 = param_1[-2] << 2;
  puVar1 = slus_80012D48(uVar6);
  if (puVar1 != (u32 *)P(0x0)) {
    if (puVar1 < param_1) {
      memcpy((u8 *)P(puVar1),(u8 *)P(param_1),uVar6);
      if (param_1 != (u32 *)P(0x0)) {
        uVar6 = param_1[-2];
        if (-1 < (int)uVar6) {
          slus_80013598(((char *)0x80011028u /* "DOUBLE MEMORY RELEASE" */));
          uVar6 = param_1[-2];
        }
        param_1[-2] = uVar6 & 0x7fffffff;
        puVar4 = (u32 *)P(param_1[-1]);
        if (puVar4 != (u32 *)P(0x0)) {
          if ((~*puVar4 & 0x80000000) != 0) {
            param_1[-2] = (uVar6 & 0x7fffffff) + 2 + *puVar4;
            param_1[-1] = puVar4[1];
          }
        }
        puVar4 = ((u32 *)P(P(*(u32 *)0x8004C288u)));
        if (((u32 *)P(P(*(u32 *)0x8004C288u))) == (u32 *)P(0x0)) {
          return puVar1;
        }
        do {
          puVar2 = (u32 *)P(puVar4[1]);
          if (puVar2 == puVar5) break;
          puVar4 = puVar2;
        } while (puVar2 != (u32 *)P(0x0));
        if (puVar4 == (u32 *)P(0x0)) {
          return puVar1;
        }
        if ((int)*puVar4 < 0) {
          return puVar1;
        }
        *puVar4 = *puVar4 + 2 + *puVar5;
        puVar4[1] = param_1[-1];
      }
      return puVar1;
    }
    if (puVar1 != (u32 *)P(0x0)) {
      uVar3 = puVar1[-2];
      if (-1 < (int)uVar3) {
        slus_80013598(((char *)0x80011028u /* "DOUBLE MEMORY RELEASE" */));
        uVar3 = puVar1[-2];
      }
      puVar1[-2] = uVar3 & 0x7fffffff;
      puVar4 = (u32 *)P(puVar1[-1]);
      if (puVar4 != (u32 *)P(0x0)) {
        if ((~*puVar4 & 0x80000000) != 0) {
          puVar1[-2] = (uVar3 & 0x7fffffff) + 2 + *puVar4;
          puVar1[-1] = puVar4[1];
        }
      }
      puVar4 = ((u32 *)P(P(*(u32 *)0x8004C288u)));
      if (((u32 *)P(P(*(u32 *)0x8004C288u))) != (u32 *)P(0x0)) {
        do {
          puVar2 = (u32 *)P(puVar4[1]);
          if (puVar2 == puVar1 + -2) break;
          puVar4 = puVar2;
        } while (puVar2 != (u32 *)P(0x0));
        if ((puVar4 != (u32 *)P(0x0)) && (-1 < (int)*puVar4)) {
          *puVar4 = *puVar4 + 2 + puVar1[-2];
          puVar4[1] = puVar1[-1];
        }
      }
    }
  }
  puVar1 = ((u32 *)P(P(*(u32 *)0x8004C288u)));
  if (((u32 *)P(P(*(u32 *)0x8004C288u))) != (u32 *)P(0x0)) {
    do {
      puVar4 = (u32 *)P(puVar1[1]);
      if (puVar4 == puVar5) break;
      puVar1 = puVar4;
    } while (puVar4 != (u32 *)P(0x0));
    if (puVar1 != (u32 *)P(0x0)) {
      uStack_28 = *puVar1;
      if (-1 < (int)uStack_28) {
        puStack_24 = (u32 *)P(param_1[-1]);
        puVar4 = puVar1 + *puVar5 + 2;
        *puVar1 = *puVar5;
        puVar1[1] = (u32)puVar4;
        memcpy((u8 *)P(puVar1 + 2),(u8 *)P(param_1),uVar6);
        if ((puStack_24 != (u32 *)P(0x0)) && ((~*puStack_24 & 0x80000000) != 0)) {
          uStack_28 = uStack_28 + 2 + *puStack_24;
          puStack_24 = (u32 *)P(puStack_24[1]);
        }
        *puVar4 = uStack_28;
        puVar4[1] = (u32)puStack_24;
        param_1 = puVar1 + 2;
      }
    }
  }
  return param_1;
}

/* PS1 0x80013598 */
void slus_80013598(u32 param_1)
{
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  slus_80019DC8(((char *)0x80011040u /* "*** SYSTEM OUT ***\n\n%s" */),param_1,in_a2,in_a3);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* PS1 0x80013714 */
void slus_80013714(void)
{
  u32 uVar1;
  uVar1 = (u32)(*(u16 *)0x8004C28Cu);
  (*(u16 *)0x8004C28Cu) = (u16)(1 - uVar1);
  GsSetWorkBase((1 - uVar1) * 0x10000 + -0x7ffb3be8);
  *(u32 *)0x8004C330u /*=A()*/ = (GsOT *)P(((u32 *)0x8004C3F0u) + (short)(*(u16 *)0x8004C28Cu) * 5);
  GsClearOt(0,0,((GsOT *)P(P(*(u32 *)0x8004C330u))));
  (*(int *)0x8004C298u) = (*(int *)0x8004C298u) + 1;
  return;
}

/* PS1 0x80013790 */
void slus_80013790(short param_1)
{
  int iVar1;
  u32 uVar2;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar3;
  if ((*(short *)0x8004C29Cu) == 1) {
    uVar2 = (u32)(*(u16 *)0x8004C28Cu);
    param_1 = param_1 << 1;
    (*(short *)0x8004C29Cu) = 0;
    (*(u16 *)0x8004C28Cu) = (u16)(1 - uVar2);
    *(u32 *)0x8004C330u /*=A()*/ = (GsOT *)P(((u32 *)0x8004C3F0u) + ((int)((1 - uVar2) * 0x10000) >> 0x10) * 5);
  }
  else {
    if ((*(short *)0x8004C29Cu) < 2) {
      if ((*(short *)0x8004C29Cu) == 0) {
        iVar3 = VSync(1);
        if (param_1 * -0xf0 + -10 < iVar3) {
          (*(short *)0x8004C29Cu) = 1;
          return;
        }
        goto LAB_8001387c;
      }
    }
    else if ((*(short *)0x8004C29Cu) == 2) {
      (*(short *)0x8004C29Cu) = 0;
      goto LAB_8001387c;
    }
    (*(short *)0x8004C29Cu) = 0;
    slus_80019DC8(((char *)0x80011058u /* "bad skip mode" */),in_a1,in_a2,in_a3);
  }
LAB_8001387c:
  ((GsOT_TAG *)P(((GsOT *)P(P(*(u32 *)0x8004C330u)))->org))[0x7fe] = ((GsOT_TAG *)P(((GsOT *)P(P(*(u32 *)0x8004C330u)))->org))[0x4e2];
  iVar3 = (int)param_1;
  if (iVar3 < 1) {
    DrawSync(0);
    VSync(-iVar3);
  }
  else {
    iVar1 = VSync(-1);
    if (iVar1 - (*(int *)0x8004C2A0u) < iVar3) {
      VSync(iVar3);
    }
    (*(int *)0x8004C2A0u) = VSync(-1);
    ResetGraph(1);
  }
  GsSwapDispBuff();
  GsSortClear((*(u8 *)0x8006C450u),(*(u8 *)0x8006C451u),(*(u8 *)0x8006C452u),((GsOT *)P(P(*(u32 *)0x8004C330u))));
  GsDrawOt(P((int)((GsOT *)P(P(*(u32 *)0x8004C330u)))));
  return;
}

/* PS1 0x8001394C */
void slus_8001394C(u32 *param_1)
{
  RotMatrixYXZ((SVECTOR *)P(param_1 + 0x14),(MATRIX *)P(param_1 + 1));
  *param_1 = 0;
  return;
}

/* PS1 0x80013980 */
void slus_80013980(u32 *param_1)
{
  RotMatrix((SVECTOR *)P(param_1 + 0x14),(MATRIX *)P(param_1 + 1));
  *param_1 = 0;
  return;
}

/* PS1 0x800139B4 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 slus_800139B4(GsCOORDINATE2 *param_1,short param_2,short param_3,short param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  GsGetLw(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  FRAME(SVECTOR, 32).vx = param_2;
  FRAME(SVECTOR, 32).vy = param_3;
  FRAME(SVECTOR, 32).vz = param_4;
  RotTrans(&FRAME(SVECTOR, 32),(VECTOR *)P(0x8004c368),(s32 *)P(0x0));
  return 0x8004c368;
}

/* PS1 0x80013A30 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int slus_80013A30(int param_1,s32 *param_2)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  s32 lVar2;
  int iVar3;
  uVar1 = *(u16 *)P(param_1 + 0x5a);
  if ((uVar1 & 1) == 0) {
    if ((uVar1 & 2) == 0) {
      lVar2 = RotTransPers((SVECTOR *)P(param_1 + 0x5c),(s32 *)P(&FRAME(short, 0)),(s32 *)P(0x0),(s32 *)P(0x0));
      if (((uVar1 & 4) != 0) && (lVar2 >> 2 == 0)) {
        return -1;
      }
      if ((uVar1 & 8) != 0) {
        iVar3 = (int)FRAME(short, 0);
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        if (0xf0 < iVar3) {
          return -1;
        }
        iVar3 = (int)FRAME(short, 2);
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        if (0xb4 < iVar3) goto LAB_80013ae8;
      }
      if (((uVar1 & 0x10) != 0) && (0x4e2 < lVar2 >> 2)) goto LAB_80013ae8;
    }
    lVar2 = RotTransPers((SVECTOR *)P(0x8004c290),param_2,(s32 *)P(0x0),(s32 *)P(0x0));
    iVar3 = -1;
    if (lVar2 >> 2 < 0x4e3) {
      iVar3 = lVar2 >> 2;
    }
  }
  else {
LAB_80013ae8:
    iVar3 = -1;
  }
  return iVar3;
}

/* PS1 0x80013B34 */
void slus_80013B34(int param_1)
{
  GsCOORDINATE2 *base;
  base = (GsCOORDINATE2 *)P(slus_80012D48(0x74));
  if (param_1 != 0) {
    GsMapModelingData((u32 *)P(param_1 + 4));
    GsLinkObject4(P(param_1 + 0xc),(GsDOBJ2 *)P(base[1].coord.m[2] + 2),0);
  }
  base[1].coord.t[0] = (s32)base;
  *(u32 *)P(base[1].coord.m[2] + 2) = 0;
  GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x8004C378u),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  *(u16 *)P(&base[1].flg) = 0;
  *(u16 *)P((int)&base[1].flg + 2) = 0;
  base[1].coord.m[0][0] = 0;
  base[1].coord.m[1][1] = 0;
  base[1].coord.m[1][2] = 0;
  base[1].coord.m[2][0] = 0;
  RotMatrixYXZ((SVECTOR *)P(base + 1),&base->coord);
  base->flg = 0;
  base[1].coord.m[0][2] = -1;
  base[1].coord.m[1][0] = 0;
  return;
}

/* PS1 0x80013BE8 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int slus_80013BE8(GsCOORDINATE2 *param_1)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  s32 lVar2;
  int iVar3;
  GsGetLs(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  uVar1 = param_1[1].coord.m[1][0];
  if ((uVar1 & 1) == 0) {
    if ((uVar1 & 2) == 0) {
      lVar2 = RotTransPers((SVECTOR *)P(param_1[1].coord.m[1] + 1),(s32 *)P(&FRAME(short, 32)),(s32 *)P(0x0),
                           (s32 *)P(0x0));
      if (((uVar1 & 4) == 0) || (lVar2 >> 2 != 0)) {
        if ((uVar1 & 8) == 0) {
LAB_80013c9c:
          if (((uVar1 & 0x10) == 0) || (lVar2 >> 2 < 0x4e3)) goto LAB_80013cac;
        }
        else {
          iVar3 = (int)FRAME(short, 32);
          if (iVar3 < 0) {
            iVar3 = -iVar3;
          }
          if (iVar3 < 0xf1) {
            iVar3 = (int)FRAME(short, 34);
            if (iVar3 < 0) {
              iVar3 = -iVar3;
            }
            if (iVar3 < 0xb5) goto LAB_80013c9c;
          }
        }
      }
    }
    else {
LAB_80013cac:
      lVar2 = RotTransPers((SVECTOR *)P(0x8004c290),(s32 *)P(0x0),(s32 *)P(0x0),(s32 *)P(0x0));
      iVar3 = lVar2 >> 2;
      if (iVar3 < 0x4e3) goto LAB_80013cdc;
    }
  }
  iVar3 = -1;
LAB_80013cdc:
  if (iVar3 != -1) {
    GsSortObject4((GsDOBJ2 *)P(param_1[1].coord.m[2] + 2),((GsOT *)P(P(*(u32 *)0x8004C330u))),2,(u_long *)P(SPAD(0x1F800000u)));
  }
  return iVar3 != -1;
}

/* PS1 0x80013D3C */
GsCOORDINATE2 * slus_80013D3C(int param_1)
{
  GsCOORDINATE2 *base;
  base = (GsCOORDINATE2 *)P(slus_80012D48(0x74));
  base[1].coord.t[0] = (s32)base;
  *(u32 *)P(base[1].coord.m[2] + 2) = 0;
  GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x8004C378u),base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  *(u16 *)P(&base[1].flg) = 0;
  *(u16 *)P((int)&base[1].flg + 2) = 0;
  base[1].coord.m[0][0] = 0;
  base[1].coord.m[1][1] = 0;
  base[1].coord.m[1][2] = 0;
  base[1].coord.m[2][0] = 0;
  RotMatrixYXZ((SVECTOR *)P(base + 1),&base->coord);
  base->flg = 0;
  base[1].coord.m[0][2] = -1;
  base[1].coord.m[1][0] = 0;
  if (param_1 != 0) {
    base[1].coord.t[1] = *(s32 *)P(param_1 + 0x6c);
  }
  return base;
}

/* PS1 0x80013DE0 */
void slus_80013DE0(int param_1,GsCOORDINATE2 *param_2)
{
  short sVar1;
  u16 uVar2;
  GsCOORDINATE2 *base;
  u32 *puVar3;
  int iVar4;
  GsCOORDINATE2 *pGVar5;
  GsCOORDINATE2 *super;
  int iVar6;
  int iVar7;
  int iVar8;
  if (param_1 == 0) {
    slus_80013598(((u8 *)0x80011068u));
  }
  base = (GsCOORDINATE2 *)P(slus_80012D48(0x6c));
  uVar2 = *(u16 *)P(param_1 + 4);
  iVar6 = param_1 + 8;
  iVar8 = 0;
  base[1].coord.m[2][2] = uVar2;
  puVar3 = slus_80012D48((int)((u32)uVar2 << 0x10) >> 0xe);
  base[1].coord.t[0] = (s32)puVar3;
  if (0 < base[1].coord.m[2][2]) {
    iVar4 = 0;
    do {
      iVar7 = iVar6 + *(int *)P((iVar4 >> 0x10) * 0x10 + iVar6 + 0xc);
      pGVar5 = (GsCOORDINATE2 *)P(slus_80012D48(0x74));
      if (iVar7 != 0) {
        GsMapModelingData((u32 *)P(iVar7 + 4));
        GsLinkObject4(P(iVar7 + 0xc),(GsDOBJ2 *)P(pGVar5[1].coord.m[2] + 2),0);
      }
      pGVar5[1].coord.t[0] = (s32)pGVar5;
      *(u32 *)P(pGVar5[1].coord.m[2] + 2) = 0;
      GsInitCoordinate2((GsCOORDINATE2 *)P((u8 *)0x8004C378u),pGVar5);
      (pGVar5->coord).t[0] = 0;
      (pGVar5->coord).t[1] = 0;
      (pGVar5->coord).t[2] = 0;
      *(u16 *)P(&pGVar5[1].flg) = 0;
      *(u16 *)P((int)&pGVar5[1].flg + 2) = 0;
      pGVar5[1].coord.m[0][0] = 0;
      pGVar5[1].coord.m[1][1] = 0;
      pGVar5[1].coord.m[1][2] = 0;
      pGVar5[1].coord.m[2][0] = 0;
      RotMatrixYXZ((SVECTOR *)P(pGVar5 + 1),&pGVar5->coord);
      iVar8 = iVar8 + 1;
      pGVar5[1].coord.m[0][2] = -1;
      pGVar5->flg = 0;
      pGVar5[1].coord.m[1][0] = 0;
      *(u32 *)P((iVar4 >> 0x10) * 4 + base[1].coord.t[0]) = A(pGVar5);
      iVar4 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < (int)base[1].coord.m[2][2]);
  }
  if (param_2 == (GsCOORDINATE2 *)P(0x0)) {
    param_2 = (GsCOORDINATE2 *)P((u8 *)0x8004C378u);
  }
  GsInitCoordinate2(param_2,base);
  (base->coord).t[0] = 0;
  (base->coord).t[1] = 0;
  (base->coord).t[2] = 0;
  *(u16 *)P(&base[1].flg) = 0;
  *(u16 *)P((int)&base[1].flg + 2) = 0;
  base[1].coord.m[0][0] = 0;
  base[1].coord.m[1][1] = 0;
  base[1].coord.m[1][2] = 0;
  base[1].coord.m[2][0] = 0;
  RotMatrixYXZ((SVECTOR *)P(base + 1),&base->coord);
  iVar8 = 0;
  uVar2 = base[1].coord.m[2][2];
  sVar1 = base[1].coord.m[2][2];
  base->flg = 0;
  base[1].coord.m[0][2] = -1;
  base[1].coord.m[1][0] = 0;
  if (0 < sVar1) {
    iVar4 = 0;
    do {
      sVar1 = *(short *)P((iVar4 >> 0x10) * 0x10 + iVar6);
      pGVar5 = ((GsCOORDINATE2 *)P(*(u32 *)P((iVar4 >> 0x10) * 4 + base[1].coord.t[0])));
      if ((-1 < sVar1) && (iVar4 = 0, 0 < (int)((u32)uVar2 << 0x10))) {
        iVar7 = 0;
        do {
          iVar4 = iVar4 + 1;
          if (sVar1 == *(short *)P((iVar7 >> 0x10) * 0x10 + iVar6 + 2)) {
            super = ((GsCOORDINATE2 *)P(*(u32 *)P((iVar7 >> 0x10) * 4 + base[1].coord.t[0])));
            goto LAB_8001402c;
          }
          iVar7 = iVar4 * 0x10000;
        } while (iVar4 * 0x10000 >> 0x10 < (int)base[1].coord.m[2][2]);
      }
      super = base;
LAB_8001402c:
      GsInitCoordinate2(super,pGVar5);
      iVar4 = ((iVar8 << 0x10) >> 0xc) + iVar6;
      (pGVar5->coord).t[0] = (int)*(short *)P(iVar4 + 4);
      (pGVar5->coord).t[1] = (int)*(short *)P(iVar4 + 6);
      (pGVar5->coord).t[2] = (int)*(short *)P(iVar4 + 8);
      RotMatrixYXZ((SVECTOR *)P(pGVar5 + 1),&pGVar5->coord);
      iVar8 = iVar8 + 1;
      pGVar5->flg = 0;
      uVar2 = base[1].coord.m[2][2];
      iVar4 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < (int)base[1].coord.m[2][2]);
  }
  base[1].coord.m[0][1] = *(short *)P(*(int *)P(base[1].coord.t[0]) + 0x1c);
  return;
}

