/* MAIN.EXE 0x80014000-0x80016000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80015760 */
u32 func_80015760(void)
{
  u32 uVar1;
  int iVar2;
  int iVar3;
  if ((((*(u8 *)0x80010004u) & 0xfe) != 0) || (uVar1 = 1, 10 < (*(u8 *)0x80010005u))) {
    memset((u8 *)P((u32 *)0x80010000u),'\0',0x46c);
    iVar3 = 0x1f;
    iVar2 = -0x7ffeffe1;
    (*(u32 *)0x80010000u) = 0x19980722;
    (*(u8 *)0x80010058u) = 0;
    (*(char *)0x80010059u) = '\x01';
    (*(u8 *)0x8001005Au) = 0x7f;
    (*(u8 *)0x8001005Bu) = 0x7f;
    (*(u8 *)0x8001005Cu) = 0;
    (*(u8 *)0x8001005Du) = 1;
    (*(u8 *)0x80010061u) = 1;
    (*(u8 *)0x80010060u) = 1;
    do {
      *(u8 *)P(iVar2 + 0x40c) = 0xfe;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + -1;
    } while (-1 < iVar3);
    (*(u32 *)0x80010410u) = CONCAT22((*(u16 *)P((u8 *)P((u32 *)0x80010410u) + 2)),0x101);
    (*(u32 *)0x8001040Cu) = 0x20606ff;
    (*(u32 *)0x80010410u) = CONCAT13(3,(u32)(*(u32 *)0x80010410u));
    (*(u32 *)0x80010414u) = CONCAT31((*(u8 *)P((u8 *)P((u32 *)0x80010414u) + 1)),5);
    (*(u32 *)0x8001042Cu) = 0x20606ff;
    (*(u32 *)0x80010430u) = (*(u32 *)0x80010410u);
    (*(u32 *)0x80010434u) = (*(u32 *)0x80010414u);
    (*(u32 *)0x80010438u) = (*(u32 *)0x80010418u);
    (*(u32 *)0x8001043Cu) = (*(u32 *)0x8001041Cu);
    (*(u32 *)0x80010440u) = (*(u32 *)0x80010420u);
    (*(u32 *)0x80010444u) = (*(u32 *)0x80010424u);
    (*(u32 *)0x80010448u) = (*(u32 *)0x80010428u);
    (*(u8 *)0x80010008u) = 10;
    (*(u8 *)0x80010007u) = 0xff;
    (*(u8 *)0x80010009u) = 5;
    (*(u8 *)0x8001000Au) = 2;
    (*(u8 *)0x80010006u) = 0xff;
    if ((*(char *)0x80010059u) == '\0') {
      SsSetMono();
    }
    else {
      SsSetStereo();
    }
    func_8005A7A8(-0x7fff0000);
    (*(u8 *)0x8001005Fu) = 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* PS1 0x8001576C */
u32 func_8001576C(void)
{
  u32 uVar1;
  int iVar2;
  int iVar3;
  if ((((*(u8 *)0x80010004u) & 0xfe) != 0) || (uVar1 = 1, 10 < (*(u8 *)0x80010005u))) {
    memset((u8 *)P((u32 *)0x80010000u),'\0',0x46c);
    iVar3 = 0x1f;
    iVar2 = -0x7ffeffe1;
    (*(u32 *)0x80010000u) = 0x19980722;
    (*(u8 *)0x80010058u) = 0;
    (*(char *)0x80010059u) = '\x01';
    (*(u8 *)0x8001005Au) = 0x7f;
    (*(u8 *)0x8001005Bu) = 0x7f;
    (*(u8 *)0x8001005Cu) = 0;
    (*(u8 *)0x8001005Du) = 1;
    (*(u8 *)0x80010061u) = 1;
    (*(u8 *)0x80010060u) = 1;
    do {
      *(u8 *)P(iVar2 + 0x40c) = 0xfe;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + -1;
    } while (-1 < iVar3);
    (*(u32 *)0x80010410u) = CONCAT22((*(u16 *)P((u8 *)P((u32 *)0x80010410u) + 2)),0x101);
    (*(u32 *)0x8001040Cu) = 0x20606ff;
    (*(u32 *)0x80010410u) = CONCAT13(3,(u32)(*(u32 *)0x80010410u));
    (*(u32 *)0x80010414u) = CONCAT31((*(u8 *)P((u8 *)P((u32 *)0x80010414u) + 1)),5);
    (*(u32 *)0x8001042Cu) = 0x20606ff;
    (*(u32 *)0x80010430u) = (*(u32 *)0x80010410u);
    (*(u32 *)0x80010434u) = (*(u32 *)0x80010414u);
    (*(u32 *)0x80010438u) = (*(u32 *)0x80010418u);
    (*(u32 *)0x8001043Cu) = (*(u32 *)0x8001041Cu);
    (*(u32 *)0x80010440u) = (*(u32 *)0x80010420u);
    (*(u32 *)0x80010444u) = (*(u32 *)0x80010424u);
    (*(u32 *)0x80010448u) = (*(u32 *)0x80010428u);
    (*(u8 *)0x80010008u) = 10;
    (*(u8 *)0x80010007u) = 0xff;
    (*(u8 *)0x80010009u) = 5;
    (*(u8 *)0x8001000Au) = 2;
    (*(u8 *)0x80010006u) = 0xff;
    if ((*(char *)0x80010059u) == '\0') {
      SsSetMono();
    }
    else {
      SsSetStereo();
    }
    func_8005A7A8(-0x7fff0000);
    (*(u8 *)0x8001005Fu) = 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* PS1 0x80015B10 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80015B10(void)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  puVar1 = (u8 *)P((int)&FRAME(RECT, 0).y + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x80095340u) >> ((((3 - uVar2) * 8)) & 31);
  (*(u32 *)P((u8 *)P(&FRAME(RECT, 0)) + 0)) = (*(u32 *)0x80095340u);
  puVar1 = (u8 *)P((int)&FRAME(RECT, 0).h + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x80095344u) >> ((((3 - uVar2) * 8)) & 31);
  (*(u32 *)P((u8 *)P(&FRAME(RECT, 0)) + 4)) = (*(u32 *)0x80095344u);
  puVar3 = Mem_Alloc(0x20000);
  StoreImage2(&FRAME(RECT, 0),puVar3);
  func_8005505C();
  func_80050D08();
  LoadImage2(&FRAME(RECT, 0),puVar3);
  Mem_Free(P((int)puVar3));
  return;
}

/* PS1 0x80015D68 */
u32 * func_80015D68(u32 *param_1,u32 param_2)
{
  int *piVar1;
  u32 uVar2;
  u32 uVar3;
  u32 *puVar4;
  u32 uVar5;
  int local_18;
  u32 local_14;
  if (param_1 == (u32 *)P(0x0)) {
    param_1 = Mem_Alloc(param_2);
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
        puVar4 = Mem_Alloc(uVar5 << 2);
        if (param_1 != (u32 *)P(0x0)) {
          uVar2 = func_800164B0((int)param_1);
          if (uVar5 < uVar2) {
            uVar2 = uVar5;
          }
          memcpy((u8 *)P(puVar4),(u8 *)P(param_1),uVar2);
        }
        Mem_Free(P((int)param_1));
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

/* PS1 0x80015F6C */
u32 * func_80015F6C(u32 *param_1)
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
  puVar1 = Mem_Alloc(uVar6);
  if (puVar1 != (u32 *)P(0x0)) {
    if (puVar1 < param_1) {
      memcpy((u8 *)P(puVar1),(u8 *)P(param_1),uVar6);
      if (param_1 != (u32 *)P(0x0)) {
        uVar6 = param_1[-2];
        if (-1 < (int)uVar6) {
          Fatal("func_80015F6C");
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
        puVar4 = ((u32 *)P(P(*(u32 *)0x80095348u)));
        if (((u32 *)P(P(*(u32 *)0x80095348u))) == (u32 *)P(0x0)) {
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
        Fatal("func_80015F6C");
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
      puVar4 = ((u32 *)P(P(*(u32 *)0x80095348u)));
      if (((u32 *)P(P(*(u32 *)0x80095348u))) != (u32 *)P(0x0)) {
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
  puVar1 = ((u32 *)P(P(*(u32 *)0x80095348u)));
  if (((u32 *)P(P(*(u32 *)0x80095348u))) != (u32 *)P(0x0)) {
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

