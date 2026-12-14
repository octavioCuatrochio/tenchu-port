/* MAIN.EXE 0x80056000-0x80058000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80057908 */
void func_80057908(u32 *param_1,u32 param_2,u32 param_3,u32 *param_4)
{
  u32 uVar1;
  int iVar2;
  int *piVar3;
  u16 *puVar4;
  int iVar5;
  int iVar6;
  piVar3 = (int *)P(param_1[2]);
  (*(u32 *)0x800C4170u) = *param_1 >> 3 & 3;
  puVar4 = (u16 *)P(piVar3[4]);
  iVar5 = piVar3[5];
  (*(u32 *)0x800C4174u) = *param_1 >> 5 & 1;
  iVar6 = *piVar3;
  (*(u32 *)0x800C416Cu) = *param_1 >> 6 & 1;
  uVar1 = *param_1;
  (*(u32 *)0x800C4190u) = *param_1 >> 9 & 7;
  param_4[0x22] = param_3;
  param_4[0x24] = param_2;
  (*(u32 *)0x800C418Cu) = uVar1 >> 0x1e & 1;
  param_4[0x25] = 0xffffff60;
  param_4[0x26] = 0xa0;
  param_4[0x27] = 0xffffff88;
  param_4[0x28] = 0x78;
  param_4[0x21] = 0x4a98;
  param_4[0x23] = 15000;
  while ((iVar5 != 0 && (uVar1 = (*(u8 *)P((int)puVar4 + 3) & 0xfd) - 0x21, uVar1 < 0x1d))) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar1) {
    case 0:
    case 8:
      iVar5 = iVar5 - (u32)*puVar4;
      iVar2 = (u32)*puVar4 << 4;
      break;
    default:
      goto override_jmp_80057a0c_case_1;
    case 4:
      *(u32 *)0x800C4180u /*=A()*/ = func_8005855C((int)puVar4,iVar6,((u32 *)P(P(*(u32 *)0x800C4180u))),(u32)*puVar4,(int)param_4);
      iVar5 = iVar5 - (u32)*puVar4;
      iVar2 = (u32)*puVar4 * 0x1c;
      break;
    case 0xc:
      *(u32 *)0x800C4180u /*=A()*/ = func_80058070((int)puVar4,iVar6,((u32 *)P(P(*(u32 *)0x800C4180u))),(u32)*puVar4,param_4);
      iVar5 = iVar5 - (u32)*puVar4;
      iVar2 = (u32)*puVar4 << 5;
      break;
    case 0x10:
      iVar5 = iVar5 - (u32)*puVar4;
      iVar2 = (u32)*puVar4 * 0x18;
      break;
    case 0x14:
      *(u32 *)0x800C4180u /*=A()*/ = func_80058934((int)puVar4,iVar6,((u32 *)P(P(*(u32 *)0x800C4180u))),(u32)*puVar4,(int)param_4);
      iVar5 = iVar5 - (u32)*puVar4;
      iVar2 = (u32)*puVar4 * 0x24;
      break;
    case 0x18:
      iVar5 = iVar5 - (u32)*puVar4;
      iVar2 = (u32)*puVar4 * 0x1c;
      break;
    case 0x1c:
      *(u32 *)0x800C4180u /*=A()*/ = func_80057B84((int)puVar4,iVar6,((u32 *)P(P(*(u32 *)0x800C4180u))),(u32)*puVar4,param_4);
      iVar5 = iVar5 - (u32)*puVar4;
      iVar2 = (u32)*puVar4 * 0x2c;
    }
    puVar4 = (u16 *)P((int)puVar4 + iVar2);
  }
override_jmp_80057a0c_case_1:
  return;
}

