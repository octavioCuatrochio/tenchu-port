/* ENDING.EXE 0x80012000-0x80014000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/ending_globals.h"

/* PS1 0x80013160 */
void ending_80013160(int *param_1,u32 param_2)
{
  int *piVar1;
  int iVar2;
  *(u32 *)0x8004F094u /*=A()*/ = param_1;
  if (param_1 == (int *)P(0x0)) {
    *(u32 *)0x8004F094u /*=A()*/ = ((u32 *)0x800DC000u);
  }
  piVar1 = ((int *)P(P(*(u32 *)0x8004F094u)));
  if (param_2 == 0) {
    iVar2 = 0x47ffe;
  }
  else {
    iVar2 = (param_2 >> 2) - 2;
  }
  (*((int *)P(P(*(u32 *)0x8004F094u)))) = iVar2;
  piVar1[1] = 0;
  return;
}

/* PS1 0x80013164 */
void ending_80013164(int *param_1,u32 param_2)
{
  int *piVar1;
  int iVar2;
  *(u32 *)0x8004F094u /*=A()*/ = param_1;
  if (param_1 == (int *)P(0x0)) {
    *(u32 *)0x8004F094u /*=A()*/ = ((u32 *)0x800DC000u);
  }
  piVar1 = ((int *)P(P(*(u32 *)0x8004F094u)));
  if (param_2 == 0) {
    iVar2 = 0x47ffe;
  }
  else {
    iVar2 = (param_2 >> 2) - 2;
  }
  (*((int *)P(P(*(u32 *)0x8004F094u)))) = iVar2;
  piVar1[1] = 0;
  return;
}

/* PS1 0x800131BC */
int ending_800131BC(void)
{
  u32 uVar1;
  u32 *puVar2;
  u32 uVar3;
  uVar3 = 0;
  for (puVar2 = ((u32 *)P(P(*(u32 *)0x8004F094u))); puVar2 != (u32 *)P(0x0); puVar2 = (u32 *)P(puVar2[1])) {
    uVar1 = *puVar2;
    if (((uVar1 & 0x80000000) == 0) && (uVar3 < uVar1)) {
      uVar3 = uVar1;
    }
  }
  return uVar3 << 2;
}

/* PS1 0x80013208 */
int ending_80013208(void)
{
  u32 *puVar1;
  int iVar2;
  iVar2 = 0;
  for (puVar1 = ((u32 *)P(P(*(u32 *)0x8004F094u))); puVar1 != (u32 *)P(0x0); puVar1 = (u32 *)P(puVar1[1])) {
    if ((*puVar1 & 0x80000000) == 0) {
      iVar2 = iVar2 + *puVar1;
    }
  }
  return iVar2 << 2;
}

/* PS1 0x8001324C */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 * ending_8001324C(u32 param_1)
{
  u8 __frame[1040] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  u32 uVar2;
  u32 *puVar3;
  int iVar4;
  u32 uVar5;
  u32 *puVar6;
  if (((u32 *)P(P(*(u32 *)0x8004F094u))) == (u32 *)P(0x0)) {
    (*(u32 *)0x800DC000u) = 0x47ffe;
    (*(u32 *)0x800DC004u) = 0;
    *(u32 *)0x8004F094u /*=A()*/ = ((u32 *)0x800DC000u);
  }
  if ((param_1 & 3) != 0) {
    param_1 = param_1 + 4;
  }
  uVar5 = param_1 >> 2;
  if (((u32 *)P(P(*(u32 *)0x8004F094u))) != (u32 *)P(0x0)) {
    puVar3 = ((u32 *)P(P(*(u32 *)0x8004F094u)));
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
  for (puVar3 = ((u32 *)P(P(*(u32 *)0x8004F094u))); puVar3 != (u32 *)P(0x0); puVar3 = (u32 *)P(puVar3[1])) {
    uVar2 = *puVar3;
    if (((uVar2 & 0x80000000) == 0) && (uVar1 < uVar2)) {
      uVar1 = uVar2;
    }
  }
  iVar4 = 0;
  for (puVar3 = ((u32 *)P(P(*(u32 *)0x8004F094u))); puVar3 != (u32 *)P(0x0); puVar3 = (u32 *)P(puVar3[1])) {
    if ((*puVar3 & 0x80000000) == 0) {
      iVar4 = iVar4 + *puVar3;
    }
  }
  sprintf(FRAME_ARR(char, 1024, 0),((char *)0x80011000u /* "OUT OF MEMORY\nREQUEST=%d\nFREE=%d(%d)\n" */),uVar5 << 2,uVar1 << 2,iVar4 << 2);
  ending_80013A9C(FRAME_ARR(char, 1024, 0));
  return (u32 *)P(0x0);
}

/* PS1 0x8001341C */
u32 * ending_8001341C(u32 *param_1,u32 param_2)
{
  int *piVar1;
  u32 uVar2;
  u32 uVar3;
  u32 *puVar4;
  u32 uVar5;
  int local_18;
  u32 local_14;
  if (param_1 == (u32 *)P(0x0)) {
    param_1 = ending_8001324C(param_2);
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
        puVar4 = ending_8001324C(uVar5 << 2);
        if (param_1 != (u32 *)P(0x0)) {
          uVar2 = ending_80013780((int)param_1);
          if (uVar5 < uVar2) {
            uVar2 = uVar5;
          }
          memcpy((u8 *)P(puVar4),(u8 *)P(param_1),uVar2);
        }
        ending_80013678((int)param_1);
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
        local_18 = uVar2 - 2;
        local_14 = param_1[-1];
        param_1[-2] = uVar5 | 0x80000000;
        param_1[-1] = (u32)(param_1 + uVar5);
        if ((puVar4 != (u32 *)P(0x0)) && ((~*puVar4 & 0x80000000) != 0)) {
          local_18 = uVar2 + *puVar4;
          local_14 = puVar4[1];
        }
        piVar1 = (int *)P(param_1[-1]);
        *piVar1 = local_18;
        piVar1[1] = local_14;
      }
    }
  }
  return param_1;
}

/* PS1 0x80013624 */
u32 * ending_80013624(u32 param_1,u8 param_2)
{
  u32 *puVar1;
  puVar1 = ending_8001324C(param_1);
  memset((u8 *)P(puVar1),param_2,param_1);
  return puVar1;
}

/* PS1 0x80013678 */
void ending_80013678(int param_1)
{
  int *piVar1;
  u32 *puVar2;
  int *piVar3;
  u32 uVar4;
  if (param_1 != 0) {
    if (-1 < *(int *)P(param_1 + -8)) {
      ending_80013A9C(((char *)0x80011028u /* "DOUBLE MEMORY RELEASE" */));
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
    piVar3 = ((int *)P(P(*(u32 *)0x8004F094u)));
    if (((int *)P(P(*(u32 *)0x8004F094u))) != (int *)P(0x0)) {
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

/* PS1 0x80013780 */
int ending_80013780(int param_1)
{
  return *(int *)P(param_1 + -8) << 2;
}

/* PS1 0x8001378C */
u32 * ending_8001378C(u32 *param_1)
{
  u32 *puVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 *puVar4;
  u32 *puVar5;
  u32 uVar6;
  u32 local_28;
  u32 *local_24;
  puVar5 = param_1 + -2;
  uVar6 = param_1[-2] << 2;
  puVar1 = ending_8001324C(uVar6);
  if (puVar1 != (u32 *)P(0x0)) {
    if (puVar1 < param_1) {
      memcpy((u8 *)P(puVar1),(u8 *)P(param_1),uVar6);
      if (param_1 != (u32 *)P(0x0)) {
        uVar6 = param_1[-2];
        if (-1 < (int)uVar6) {
          ending_80013A9C(((char *)0x80011028u /* "DOUBLE MEMORY RELEASE" */));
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
        puVar4 = ((u32 *)P(P(*(u32 *)0x8004F094u)));
        if (((u32 *)P(P(*(u32 *)0x8004F094u))) == (u32 *)P(0x0)) {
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
        ending_80013A9C(((char *)0x80011028u /* "DOUBLE MEMORY RELEASE" */));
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
      puVar4 = ((u32 *)P(P(*(u32 *)0x8004F094u)));
      if (((u32 *)P(P(*(u32 *)0x8004F094u))) != (u32 *)P(0x0)) {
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
  puVar1 = ((u32 *)P(P(*(u32 *)0x8004F094u)));
  if (((u32 *)P(P(*(u32 *)0x8004F094u))) != (u32 *)P(0x0)) {
    do {
      puVar4 = (u32 *)P(puVar1[1]);
      if (puVar4 == puVar5) break;
      puVar1 = puVar4;
    } while (puVar4 != (u32 *)P(0x0));
    if (puVar1 != (u32 *)P(0x0)) {
      local_28 = *puVar1;
      if (-1 < (int)local_28) {
        local_24 = (u32 *)P(param_1[-1]);
        puVar4 = puVar1 + *puVar5 + 2;
        *puVar1 = *puVar5;
        puVar1[1] = (u32)puVar4;
        memcpy((u8 *)P(puVar1 + 2),(u8 *)P(param_1),uVar6);
        if ((local_24 != (u32 *)P(0x0)) && ((~*local_24 & 0x80000000) != 0)) {
          local_28 = local_28 + 2 + *local_24;
          local_24 = (u32 *)P(local_24[1]);
        }
        *puVar4 = local_28;
        puVar4[1] = (u32)local_24;
        param_1 = puVar1 + 2;
      }
    }
  }
  return param_1;
}

/* PS1 0x80013A9C */
void ending_80013A9C(u32 param_1)
{
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  ending_8001CACC(((char *)0x80011040u /* "*** SYSTEM OUT ***\n\n%s" */),param_1,in_a2,in_a3);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* PS1 0x80013C18 */
void ending_80013C18(void)
{
  u32 uVar1;
  uVar1 = (u32)(*(u16 *)0x8004F098u);
  (*(u16 *)0x8004F098u) = (u16)(1 - uVar1);
  GsSetWorkBase((1 - uVar1) * 0x10000 + -0x7ffb0d80);
  *(u32 *)0x8004F198u /*=A()*/ = (GsOT *)P(((u32 *)0x8004F258u) + (short)(*(u16 *)0x8004F098u) * 5);
  GsClearOt(0,0,((GsOT *)P(P(*(u32 *)0x8004F198u))));
  (*(int *)0x8004F0A4u) = (*(int *)0x8004F0A4u) + 1;
  return;
}

/* PS1 0x80013C94 */
void ending_80013C94(short param_1)
{
  int iVar1;
  u32 uVar2;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  int iVar3;
  if ((*(short *)0x8004F0A8u) == 1) {
    uVar2 = (u32)(*(u16 *)0x8004F098u);
    param_1 = param_1 << 1;
    (*(short *)0x8004F0A8u) = 0;
    (*(u16 *)0x8004F098u) = (u16)(1 - uVar2);
    *(u32 *)0x8004F198u /*=A()*/ = (GsOT *)P(((u32 *)0x8004F258u) + ((int)((1 - uVar2) * 0x10000) >> 0x10) * 5);
  }
  else {
    if ((*(short *)0x8004F0A8u) < 2) {
      if ((*(short *)0x8004F0A8u) == 0) {
        iVar3 = VSync(1);
        if (param_1 * -0xf0 + -10 < iVar3) {
          (*(short *)0x8004F0A8u) = 1;
          return;
        }
        goto LAB_80013d80;
      }
    }
    else if ((*(short *)0x8004F0A8u) == 2) {
      (*(short *)0x8004F0A8u) = 0;
      goto LAB_80013d80;
    }
    (*(short *)0x8004F0A8u) = 0;
    ending_8001CACC(((char *)0x80011058u /* "bad skip mode" */),in_a1,in_a2,in_a3);
  }
LAB_80013d80:
  ((GsOT_TAG *)P(((GsOT *)P(P(*(u32 *)0x8004F198u)))->org))[0x7fe] = ((GsOT_TAG *)P(((GsOT *)P(P(*(u32 *)0x8004F198u)))->org))[0x4e2];
  iVar3 = (int)param_1;
  if (iVar3 < 1) {
    DrawSync(0);
    VSync(-iVar3);
  }
  else {
    iVar1 = VSync(-1);
    if (iVar1 - (*(int *)0x8004F0ACu) < iVar3) {
      VSync(iVar3);
    }
    (*(int *)0x8004F0ACu) = VSync(-1);
    ResetGraph(1);
  }
  GsSwapDispBuff();
  GsSortClear((*(u8 *)0x8006F2B8u),(*(u8 *)0x8006F2B9u),(*(u8 *)0x8006F2BAu),((GsOT *)P(P(*(u32 *)0x8004F198u))));
  GsDrawOt(P((int)((GsOT *)P(P(*(u32 *)0x8004F198u)))));
  return;
}

/* PS1 0x80013E50 */
void ending_80013E50(u32 *param_1)
{
  RotMatrixYXZ((SVECTOR *)P(param_1 + 0x14),(MATRIX *)P(param_1 + 1));
  *param_1 = 0;
  return;
}

/* PS1 0x80013E84 */
void ending_80013E84(u32 *param_1)
{
  RotMatrix((SVECTOR *)P(param_1 + 0x14),(MATRIX *)P(param_1 + 1));
  *param_1 = 0;
  return;
}

/* PS1 0x80013EB8 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 ending_80013EB8(GsCOORDINATE2 *param_1,short param_2,short param_3,short param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  GsGetLw(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  FRAME(SVECTOR, 32).vx = param_2;
  FRAME(SVECTOR, 32).vy = param_3;
  FRAME(SVECTOR, 32).vz = param_4;
  RotTrans(&FRAME(SVECTOR, 32),(VECTOR *)P(0x8004f1d0),(s32 *)P(0x0));
  return 0x8004f1d0;
}

/* PS1 0x80013F34 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int ending_80013F34(int param_1,s32 *param_2)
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
        if (0xb4 < iVar3) goto LAB_80013fec;
      }
      if (((uVar1 & 0x10) != 0) && (0x4e2 < lVar2 >> 2)) goto LAB_80013fec;
    }
    lVar2 = RotTransPers((SVECTOR *)P(0x8004f09c),param_2,(s32 *)P(0x0),(s32 *)P(0x0));
    iVar3 = -1;
    if (lVar2 >> 2 < 0x4e3) {
      iVar3 = lVar2 >> 2;
    }
  }
  else {
LAB_80013fec:
    iVar3 = -1;
  }
  return iVar3;
}

