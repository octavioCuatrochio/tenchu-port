/* MAIN.EXE 0x80030000-0x80032000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80030034 */
/*CHECK 11 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80030034(u32 *param_1,short *param_2,SVECTOR *param_3,int *param_4)
{
  u8 __frame[136] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  s32 lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  lVar1 = func_8002F3F0((*(int *)0x80088044u));
  (*(short *)SPAD(0x1F800040u)) = *param_2 + (short)lVar1;
  (*(short *)SPAD(0x1F800042u)) = param_2[1];
  (*(short *)SPAD(0x1F800044u)) = param_2[2];
  RotMatrixYXZ((SVECTOR *)P((short *)SPAD(0x1F800040u)),(MATRIX *)P((u16 *)SPAD(0x1F800080u)));
  (*(u32 *)SPAD(0x1F800094u)) = *param_1;
  (*(u32 *)SPAD(0x1F800098u)) = param_1[1];
  (*(u32 *)SPAD(0x1F80009Cu)) = param_1[2];
  SetRotMatrix((MATRIX *)P((u16 *)SPAD(0x1F800080u)));
  SetTransMatrix((MATRIX *)P((u16 *)SPAD(0x1F800080u)));
  RotTrans(param_3,&FRAME(VECTOR, 32),FRAME_ARR(s32, 2, 96));
  RotTrans(param_3 + 1,&FRAME(VECTOR, 48),FRAME_ARR(s32, 2, 96));
  RotTrans(param_3 + 2,&FRAME(VECTOR, 64),FRAME_ARR(s32, 2, 96));
  RotTrans(param_3 + 3,&FRAME(VECTOR, 80),FRAME_ARR(s32, 2, 96));
  iVar2 = func_80039430(&FRAME(VECTOR, 64).vx,&FRAME(VECTOR, 80).vx,&FRAME(int, 0),0);
  iVar3 = (FRAME(VECTOR, 48).vx - FRAME(VECTOR, 32).vx) * iVar2;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  iVar4 = (FRAME(VECTOR, 48).vy - FRAME(VECTOR, 32).vy) * iVar2;
  FRAME(int, 12) = (iVar3 >> 0xc) + FRAME(VECTOR, 32).vx;
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xfff;
  }
  iVar3 = (FRAME(VECTOR, 48).vz - FRAME(VECTOR, 32).vz) * iVar2;
  FRAME(int, 16) = (iVar4 >> 0xc) + FRAME(VECTOR, 32).vy;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  FRAME(int, 20) = (iVar3 >> 0xc) + FRAME(VECTOR, 32).vz;
  func_8002F9E4(((int *)0x800B5CD8u),&FRAME(int, 0));
  if ((*(char *)0x80088051u) == '\x01') {
    *param_4 = FRAME(int, 0) - (*(s32 *)0x800B5CD8u);
    param_4[1] = FRAME(int, 4) - (*(s32 *)0x800B5CDCu);
    param_4[2] = FRAME(int, 8) - (*(s32 *)0x800B5CE0u);
    param_4[3] = FRAME(int, 12) - (*(int *)0x800B5CE4u);
    param_4[4] = FRAME(int, 16) - (*(int *)0x800B5CE8u);
    param_4[5] = FRAME(int, 20) - (*(int *)0x800B5CECu);
    (*(char *)0x80088051u) = '\0';
  }
  else {
    func_8002F708(((int *)0x800B5CE4u),&FRAME(int, 12),param_4 + 3,(short *)P((u8 *)0x80088054u));
    func_8002F708((int *)P((int *)0x800B5CD8u),&FRAME(int, 0),param_4,(short *)P((u8 *)0x80088064u));
  }
  return iVar2;
}

/* PS1 0x800302C8 */
/*CHECK 83 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 20 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800302C8(int param_1,int *param_2)
{
  u8 __frame[128] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  u32 uVar6;
  SVECTOR *pSVar7;
  u8 bVar8;
  int iVar9;
  iVar9 = *(int *)P(param_1 + 0x58);
  memset(FRAME_ARR(u8, 8, 16),'\0',0x10);
  FRAME(u32, 0) = *(u32 *)P(*(int *)P(param_1 + 0x58) + 0x18);
  FRAME(u32, 4) = *(int *)P(*(int *)P(param_1 + 0x58) + 0x1c) - 0x60e;
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = FRAME(u32, 4);
  FRAME(u32, 8) = *(u32 *)P(*(int *)P(param_1 + 0x58) + 0x20);
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = FRAME(u32, 8);
  FRAME(u32, 12) = (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4));
  *(u16 *)P(iVar9 + 0x5a) = *(u16 *)P(iVar9 + 0x5a) | 2;
  uVar6 = (int)((*(u16 *)P((*(int *)0x80088044u) + 2) - 3) * 0x10000) >> 0x10;
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = FRAME(u32, 0);
  if (0xd < uVar6) goto override_jmp_800303b4_case_1;
                    /* WARNING: Switch is manually overridden */
  switch(uVar6) {
  case 0:
    (*(int *)0x80088048u) = 8;
    break;
  case 3:
    if (*((short *)P(*(u32 *)P((*(int *)0x80088044u) + 0x5c))) == 0x600) {
      iVar9 = 0xc;
      goto LAB_80030668;
    }
    goto LAB_80030670;
  case 5:
    if (*((short *)P(*(u32 *)P((*(int *)0x80088044u) + 0x5c))) != 0x801) goto LAB_80030670;
    iVar9 = 0xc;
    goto LAB_80030668;
  case 7:
    (*(int *)0x80088048u) = 0x11;
    break;
  case 8:
    (*(int *)0x80088048u) = 0xb;
    break;
  case 9:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x800956D8u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x800956D8u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x800956DCu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x800956DCu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x800956E0u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x800956E0u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x800956E4u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x800956E4u);
    func_800390B8((SVECTOR *)P(FRAME_ARR(u8, 8, 16)),*(short *)P(iVar9 + 0x50),*(short *)P(iVar9 + 0x52),0);
    func_800390B8((SVECTOR *)P(FRAME_ARR(u8, 8, 24)),*(short *)P(iVar9 + 0x50),*(short *)P(iVar9 + 0x52),0);
    iVar3 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*(int *)P(iVar9 + 0x18) + (int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)),
                         *(int *)P(iVar9 + 0x1c),*(int *)P(iVar9 + 0x20) + (int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)),
                         1);
    iVar4 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*(int *)P(iVar9 + 0x18) + (int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)),
                         *(int *)P(iVar9 + 0x1c),*(int *)P(iVar9 + 0x20) + (int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)),
                         1);
    iVar5 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*(int *)P(iVar9 + 0x18) - (int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)),
                         *(int *)P(iVar9 + 0x1c),*(int *)P(iVar9 + 0x20) - (int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)),
                         1);
    iVar9 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*(int *)P(iVar9 + 0x18) - (int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)),
                         *(int *)P(iVar9 + 0x1c),*(int *)P(iVar9 + 0x20) - (int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)),
                         1);
    bVar8 = iVar3 == -0x80000000;
    if (iVar4 == -0x80000000) {
      bVar8 = bVar8 | 2;
    }
    if (iVar9 == -0x80000000) {
      bVar8 = bVar8 | 4;
    }
    if (iVar5 == -0x80000000) {
      bVar8 = bVar8 | 8;
    }
    if (bVar8 == 4) {
      (*(int *)0x80088048u) = 10;
    }
    else if (bVar8 == 8) {
      (*(int *)0x80088048u) = 9;
    }
    else if ((bVar8 & 3) == 1) {
      (*(int *)0x80088048u) = 7;
    }
    else if ((bVar8 & 3) == 2) {
      (*(int *)0x80088048u) = 6;
    }
    else {
      (*(int *)0x80088048u) = 0;
    }
    break;
  case 0xd:
    iVar9 = 0x10;
    if (4 < *((u16 *)P(*(u32 *)P((*(int *)0x80088044u) + 0x5c))) - 0x1005) {
      if (*((u16 *)P(*(u32 *)P((*(int *)0x80088044u) + 0x5c))) != 0x100c) goto LAB_80030670;
      iVar9 = 0x10;
    }
LAB_80030668:
    (*(int *)0x80088048u) = iVar9;
  }
override_jmp_800303b4_case_1:
LAB_80030670:
  if (0xd < (*(int *)0x80088048u) - 4U) {
switchD_8003069c_caseD_5:
    pSVar7 = (SVECTOR *)P((u32 *)0x80088074u);
    goto LAB_80030cd4;
  }
                    /* WARNING: Switch is manually overridden */
  switch((*(int *)0x80088048u) - 4U) {
  case 0:
    iVar9 = *(int *)P(param_1 + 0x58);
    pSVar7 = (SVECTOR *)P(((u8 *)0x80088094u) + (u32)(*(u8 *)0x80088050u) * 0x20);
    goto LAB_80030ce0;
  default:
    goto switchD_8003069c_caseD_5;
  case 2:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x800119FCu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x800119FCu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011A00u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011A00u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011A04u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011A04u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011A08u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011A08u);
    psx_usw((u8 *)P(&FRAME(u32, 48)), (*(u32 *)0x80011A0Cu));
    FRAME(u32, 48) = (u32)(*(u32 *)0x80011A0Cu);
    psx_usw((u8 *)P(&FRAME(u32, 52)), (*(u32 *)0x80011A10u));
    FRAME(u32, 52) = (u32)(*(u32 *)0x80011A10u);
    psx_usw((u8 *)P(&FRAME(u32, 56)), (*(u32 *)0x80011A14u));
    FRAME(u32, 56) = (u32)(*(u32 *)0x80011A14u);
    psx_usw((u8 *)P(&FRAME(u32, 60)), (*(u32 *)0x80011A18u));
    FRAME(u32, 60) = (u32)(*(u32 *)0x80011A18u);
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 32));
    goto LAB_80030cd4;
  case 3:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x80011A1Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x80011A1Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x80011A20u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x80011A20u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x80011A24u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x80011A24u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x80011A28u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x80011A28u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x80011A2Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x80011A2Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011A30u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011A30u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011A34u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011A34u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011A38u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011A38u);
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 16));
    goto LAB_80030cd4;
  case 4:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x80011ABCu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x80011ABCu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x80011AC0u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x80011AC0u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x80011AC4u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x80011AC4u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x80011AC8u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x80011AC8u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x80011ACCu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x80011ACCu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011AD0u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011AD0u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011AD4u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011AD4u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011AD8u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011AD8u);
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 16));
    break;
  case 5:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x80011A3Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x80011A3Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x80011A40u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x80011A40u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x80011A44u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x80011A44u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x80011A48u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x80011A48u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x80011A4Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x80011A4Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011A50u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011A50u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011A54u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011A54u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011A58u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011A58u);
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 16));
    goto LAB_80030cd4;
  case 6:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x80011A5Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x80011A5Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x80011A60u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x80011A60u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x80011A64u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x80011A64u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x80011A68u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x80011A68u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x80011A6Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x80011A6Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011A70u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011A70u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011A74u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011A74u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011A78u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011A78u);
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 16));
LAB_80030cd4:
    iVar9 = *(int *)P(param_1 + 0x58);
LAB_80030ce0:
    func_80030034(&FRAME(u32, 0),(short *)P(iVar9 + 0x50),pSVar7,param_2);
    return;
  case 7:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x80011A7Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x80011A7Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x80011A80u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x80011A80u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x80011A84u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x80011A84u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x80011A88u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x80011A88u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x80011A8Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x80011A8Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011A90u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011A90u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011A94u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011A94u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011A98u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011A98u);
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 16));
    break;
  case 8:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x80011A9Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x80011A9Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x80011AA0u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x80011AA0u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x80011AA4u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x80011AA4u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x80011AA8u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x80011AA8u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x80011AACu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x80011AACu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011AB0u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011AB0u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011AB4u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011AB4u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011AB8u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011AB8u);
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 16));
    break;
  case 0xc:
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x80011ADCu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x80011ADCu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x80011AE0u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x80011AE0u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x80011AE4u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x80011AE4u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x80011AE8u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x80011AE8u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x80011AECu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x80011AECu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011AF0u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011AF0u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011AF4u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011AF4u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011AF8u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011AF8u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 64)), (*(u32 *)0x80011AFCu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 64)) + 0)) = (*(u32 *)0x80011AFCu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 64)) + 4, (*(u32 *)0x80011B00u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 64)) + 4)) = (*(u32 *)0x80011B00u);
    psx_usw((u8 *)P(&FRAME(u32, 72)), (*(u32 *)0x80011B04u));
    FRAME(u32, 72) = (u32)(*(u32 *)0x80011B04u);
    psx_usw((u8 *)P(&FRAME(u32, 76)), (*(u32 *)0x80011B08u));
    FRAME(u32, 76) = (u32)(*(u32 *)0x80011B08u);
    psx_usw((u8 *)P(&FRAME(u32, 80)), (*(u32 *)0x80011B0Cu));
    FRAME(u32, 80) = (u32)(*(u32 *)0x80011B0Cu);
    psx_usw((u8 *)P(&FRAME(u32, 84)), (*(u32 *)0x80011B10u));
    FRAME(u32, 84) = (u32)(*(u32 *)0x80011B10u);
    psx_usw((u8 *)P(&FRAME(u32, 88)), (*(u32 *)0x80011B14u));
    FRAME(u32, 88) = (u32)(*(u32 *)0x80011B14u);
    uVar6 = (int)&FRAME(u32, 92) + 3U & 3;
    puVar2 = (u32 *)P(((int)&FRAME(u32, 92) + 3U) - uVar6);
    *puVar2 = *puVar2 & -1 << ((((uVar6 + 1) * 8)) & 31) | (*(u32 *)0x80011B18u) >> ((((3 - uVar6) * 8)) & 31);
    FRAME(u32, 92) = (*(u32 *)0x80011B18u);
    iVar9 = func_80030034(&FRAME(u32, 0),(short *)P(*(int *)P(param_1 + 0x58) + 0x50),(SVECTOR *)P(FRAME_ARR(u8, 8, 16)),
                         param_2);
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 64));
    if (0x800 < iVar9) {
      (*(int *)0x80088048u) = 0;
      return;
    }
    break;
  case 0xd:
    pSVar7 = (SVECTOR *)P(FRAME_ARR(u8, 8, 16));
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)), (*(u32 *)0x80011B1Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 0)) = (*(u32 *)0x80011B1Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4, (*(u32 *)0x80011B20u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 16)) + 4)) = (*(u32 *)0x80011B20u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x80011B24u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x80011B24u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x80011B28u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x80011B28u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)), (*(u32 *)0x80011B2Cu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 0)) = (*(u32 *)0x80011B2Cu);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4, (*(u32 *)0x80011B30u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 32)) + 4)) = (*(u32 *)0x80011B30u);
    psx_usw((u8 *)P(&FRAME(u32, 40)), (*(u32 *)0x80011B34u));
    FRAME(u32, 40) = (u32)(*(u32 *)0x80011B34u);
    psx_usw((u8 *)P(&FRAME(u32, 44)), (*(u32 *)0x80011B38u));
    FRAME(u32, 44) = (u32)(*(u32 *)0x80011B38u);
  }
  func_80030034(&FRAME(u32, 0),(short *)P(*(int *)P(param_1 + 0x58) + 0x50),pSVar7,param_2);
  (*(int *)0x80088048u) = 0;
  return;
}

/* PS1 0x80030D0C */
/*CHECK 7 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80030D0C(int param_1)
{
  u8 __frame[120] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  int iVar2;
  s32 lVar3;
  int iVar4;
  short *psVar5;
  u32 *puVar6;
  switch(param_1) {
  case 0:
    if ((*(u16 *)P((*(int *)0x80088044u) + 0x10) & 4) == 0) {
      (*(int *)0x80088048u) = param_1;
    }
    else {
      func_80030D0C(1);
    }
    break;
  case 1:
  case 3:
    if (((*(int *)0x80088048u) != 1) && ((*(int *)0x80088048u) != 0xd)) {
      func_80038DB0((int *)P((u16 *)0x800B5CD8u),((u32 *)0x800B5CE4u),&FRAME(s32, 68),FRAME_ARR(int, 2, 72));
      FRAME_ARR(int, 2, 72)[0] = FRAME_ARR(int, 2, 72)[0] - *(short *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x52);
      iVar2 = FRAME_ARR(int, 2, 72)[0] + 0x2800;
      iVar4 = iVar2;
      if (iVar2 < 0) {
        iVar4 = FRAME_ARR(int, 2, 72)[0] + 0x37ff;
      }
      (*(u16 *)P((u8 *)P(&FRAME_ARR(int, 2, 72)[0]) + 0)) = (short)iVar2 + (short)(iVar4 >> 0xc) * -0x1000 + -0x800;
      (*(u16 *)0x8008804Cu) = 0;
      (*(short *)0x8008804Eu) = (short)FRAME_ARR(int, 2, 72)[0];
    }
    goto LAB_80030fc0;
  default:
    (*(int *)0x80088048u) = param_1;
    break;
  case 4:
    iVar2 = rand();
    iVar4 = iVar2;
    if (iVar2 < 0) {
      iVar4 = iVar2 + 3;
    }
    (*(u8 *)0x80088050u) = (char)iVar2 + (char)(iVar4 >> 2) * -4;
    iVar4 = 0;
    bVar1 = true;
    while (bVar1) {
      (*(u8 *)0x80088050u) = (*(u8 *)0x80088050u) + 1;
      if (3 < (*(u8 *)0x80088050u)) {
        (*(u8 *)0x80088050u) = 0;
      }
      iVar2 = (u32)(*(u8 *)0x80088050u) * 0x20;
      puVar6 = ((u32 *)P(*(u32 *)P((*(int *)0x80088044u) + 0x38)));
      psVar5 = ((short *)P(*(u32 *)P((*(int *)0x80088044u) + 0x3c)));
      lVar3 = func_8002F3F0((*(int *)0x80088044u));
      (*(short *)SPAD(0x1F800040u)) = *psVar5 + (short)lVar3;
      (*(short *)SPAD(0x1F800042u)) = psVar5[1];
      (*(short *)SPAD(0x1F800044u)) = psVar5[2];
      RotMatrixYXZ((SVECTOR *)P((short *)SPAD(0x1F800040u)),(MATRIX *)P((u16 *)SPAD(0x1F800080u)));
      (*(u32 *)SPAD(0x1F800094u)) = *puVar6;
      (*(u32 *)SPAD(0x1F800098u)) = puVar6[1];
      (*(u32 *)SPAD(0x1F80009Cu)) = puVar6[2];
      SetRotMatrix((MATRIX *)P((u16 *)SPAD(0x1F800080u)));
      SetTransMatrix((MATRIX *)P((u16 *)SPAD(0x1F800080u)));
      RotTrans((SVECTOR *)P(((u8 *)0x80088094u) + iVar2),&FRAME(VECTOR, 0),&FRAME(s32, 64));
      RotTrans((SVECTOR *)P(((u8 *)0x8008809Cu) + iVar2),&FRAME(VECTOR, 16),&FRAME(s32, 64));
      RotTrans((SVECTOR *)P(((u8 *)0x800880A4u) + iVar2),&FRAME(VECTOR, 32),&FRAME(s32, 64));
      RotTrans((SVECTOR *)P(((u8 *)0x800880ACu) + iVar2),&FRAME(VECTOR, 48),&FRAME(s32, 64));
      iVar2 = func_80039430(&FRAME(VECTOR, 32).vx,&FRAME(VECTOR, 48).vx,(int *)P(0x0),0);
      iVar4 = iVar4 + 1;
      if (0x7ff < iVar2) {
        (*(int *)0x80088048u) = param_1;
        (*(u8 *)0x80088051u) = 1;
        return;
      }
      bVar1 = iVar4 < 4;
    }
    (*(u8 *)0x80088050u) = 0;
    break;
  case 0xf:
    (*(u16 *)0x8008804Cu) = 0;
    (*(short *)0x8008804Eu) = 0;
LAB_80030fc0:
    (*(int *)0x80088048u) = 1;
    (*(u8 *)0x80088050u) = (u8)param_1;
  }
  return;
}

/* PS1 0x800312C4 */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800312C4(int param_1,int *param_2)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
  int iVar5;
  iVar5 = *(int *)P(param_1 + 0x58);
  func_8001AAB0(0,&FRAME(u16, 24),FRAME_ARR(u16, 3, 26));
  if ((*(char *)0x80088050u) == '\x03') {
    FRAME(u16, 24) = (u16)(((int)((u32)FRAME(u16, 24) << 0x10) >> 0x10) -
                        ((int)((u32)FRAME(u16, 24) << 0x10) >> 0x1f) >> 1);
    FRAME_ARR(u16, 3, 26)[0] = (u16)(((int)((u32)FRAME_ARR(u16, 3, 26)[0] << 0x10) >> 0x10) -
                           ((int)((u32)FRAME_ARR(u16, 3, 26)[0] << 0x10) >> 0x1f) >> 1);
  }
  else if ((*(u16 *)P((*(int *)0x80088044u) + 0x10) & 4) == 0) {
    func_80030D0C(0);
  }
  uVar3 = (u32)(*(u16 *)0x8008804Cu);
  (*(short *)0x8008804Eu) = (*(short *)0x8008804Eu) + FRAME(u16, 24);
  (*(u16 *)0x8008804Cu) = (u16)(uVar3 - FRAME_ARR(u16, 3, 26)[0]);
  iVar4 = (int)((uVar3 - FRAME_ARR(u16, 3, 26)[0]) * 0x10000) >> 0x10;
  if (iVar4 < 0x38f) {
    sVar1 = -0x38e;
    if (iVar4 < -0x38e) goto LAB_800313bc;
  }
  else {
    sVar1 = 0x38e;
LAB_800313bc:
    (*(u16 *)0x8008804Cu) = sVar1;
  }
  if ((*(short *)0x8008804Eu) < 0x401) {
    sVar1 = -0x400;
    if (-0x401 < (*(short *)0x8008804Eu)) goto LAB_800313f0;
  }
  else {
    sVar1 = 0x400;
  }
  (*(short *)0x8008804Eu) = sVar1;
LAB_800313f0:
  iVar4 = rsin((int)*(short *)P(iVar5 + 0x52));
  iVar2 = rcos((int)*(short *)P(iVar5 + 0x52));
  FRAME(SVECTOR, 0).vz = 0x4b0;
  FRAME(SVECTOR, 0).vx = 0;
  FRAME(SVECTOR, 0).vy = 0;
  func_800390B8(&FRAME(SVECTOR, 0),*(short *)P(iVar5 + 0x50) + (*(u16 *)0x8008804Cu),
               *(short *)P(iVar5 + 0x52) + (*(short *)0x8008804Eu),*(short *)P(iVar5 + 0x54));
  FRAME(int, 8) = *(int *)P(iVar5 + 0x18);
  FRAME(int, 12) = *(int *)P(iVar5 + 0x1c) + -0x60e;
  FRAME(int, 16) = *(int *)P(iVar5 + 0x20);
  func_8002FC98(&FRAME(int, 8),1000);
  FRAME(int, 8) = FRAME(int, 8) - iVar4 / 6;
  iVar5 = (int)FRAME(SVECTOR, 0).vy;
  FRAME(int, 16) = FRAME(int, 16) - iVar2 / 6;
  if (iVar5 < 1) {
    if (iVar5 < 0) {
      iVar5 = iVar5 + 3;
    }
    iVar5 = iVar5 >> 2;
  }
  else {
    iVar5 = -iVar5;
  }
  iVar4 = (FRAME(int, 8) - FRAME(SVECTOR, 0).vx) - (*(int *)0x800B5CE4u);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 3;
  }
  param_2[3] = iVar4 >> 2;
  iVar4 = ((FRAME(int, 12) + iVar5) - (int)FRAME(SVECTOR, 0).vy) - (*(int *)0x800B5CE8u);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 3;
  }
  param_2[4] = iVar4 >> 2;
  iVar4 = (FRAME(int, 16) - FRAME(SVECTOR, 0).vz) - (*(int *)0x800B5CECu);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 3;
  }
  param_2[5] = iVar4 >> 2;
  iVar4 = (FRAME(int, 8) + FRAME(SVECTOR, 0).vx) - (*(s32 *)0x800B5CD8u);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 7;
  }
  *param_2 = iVar4 >> 3;
  iVar5 = (FRAME(int, 12) + iVar5 + (int)FRAME(SVECTOR, 0).vy) - (*(s32 *)0x800B5CDCu);
  if (iVar5 < 0) {
    iVar5 = iVar5 + 7;
  }
  param_2[1] = iVar5 >> 3;
  iVar5 = (FRAME(int, 16) + FRAME(SVECTOR, 0).vz) - (*(s32 *)0x800B5CE0u);
  if (iVar5 < 0) {
    iVar5 = iVar5 + 7;
  }
  param_2[2] = iVar5 >> 3;
  return;
}

/* PS1 0x80031620 */
void func_80031620(void)
{
  (*(u32 *)0x80088074u) = (*(u32 *)0x80011B58u);
  (*(u32 *)0x80088078u) = (*(u32 *)0x80011B5Cu);
  (*(u32 *)0x8008807Cu) = (*(u32 *)0x80011B60u);
  (*(u32 *)0x80088080u) = (*(u32 *)0x80011B64u);
  (*(u32 *)0x80088084u) = (*(u32 *)0x80011B68u);
  (*(u32 *)0x80088088u) = (*(u32 *)0x80011B6Cu);
  (*(u32 *)0x8008808Cu) = (*(u32 *)0x80011B70u);
  (*(u32 *)0x80088090u) = (*(u32 *)0x80011B74u);
  *(u32 *)0x800BC550u /*=A()*/ = ((u8 *)P(P(*(u32 *)0x800956C0u)));
  *(u32 *)0x800BC554u /*=A()*/ = ((u8 *)P(P(*(u32 *)0x800956C0u))) + 8;
  *(u32 *)0x800BC558u /*=A()*/ = ((u8 *)P(P(*(u32 *)0x800956C0u))) + 0x10;
  *(u32 *)0x800BC55Cu /*=A()*/ = ((u8 *)P(P(*(u32 *)0x800956C0u))) + 0x18;
  return;
}

/* PS1 0x800316DC */
void func_800316DC(int *param_1,int *param_2,int *param_3)
{
  if ((*(char *)0x80088051u) == '\x01') {
    *param_3 = *param_2 - *param_1;
    param_3[1] = param_2[1] - param_1[1];
    param_3[2] = param_2[2] - param_1[2];
    param_3[3] = param_2[3] - param_1[3];
    param_3[4] = param_2[4] - param_1[4];
    param_3[5] = param_2[5] - param_1[5];
    (*(char *)0x80088051u) = '\0';
  }
  else {
    func_8002F708(param_1 + 3,param_2 + 3,param_3 + 3,(short *)P((u8 *)0x80088054u));
    func_8002F708(param_1,param_2,param_3,(short *)P((u8 *)0x80088064u));
  }
  return;
}

/* PS1 0x80031C64 */
void func_80031C64(int param_1)
{
  u32 uVar1;
  DR_MOVE *p;
  int iVar2;
  int iVar3;
  uVar1 = (int)*(short *)P(param_1 + 0x18) << 4;
  if (uVar1 == 0) {
    trap(0x1c00);
  }
  *(short *)P(param_1 + 4) =
       (short)((u32)((int)*(short *)P(param_1 + 4) + (int)*(short *)P(param_1 + 8)) % uVar1);
  uVar1 = (int)*(short *)P(param_1 + 0x1a) << 4;
  if (uVar1 == 0) {
    trap(0x1c00);
  }
  *(short *)P(param_1 + 6) =
       (short)((u32)((int)*(short *)P(param_1 + 6) + (int)*(short *)P(param_1 + 10)) % uVar1);
  iVar2 = (int)*(short *)P(param_1 + 4);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xf;
  }
  iVar3 = (int)*(short *)P(param_1 + 6);
  *(short *)P(param_1 + 0x14) = *(short *)P(param_1 + 0x10) + (short)(iVar2 >> 4);
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xf;
  }
  *(short *)P(param_1 + 0x16) = *(short *)P(param_1 + 0x12) + (short)(iVar3 >> 4);
  p = (DR_MOVE *)P(GsGetWorkBase());
  GsSetWorkBase(p + 1);
  SetDrawMove(p,(RECT *)P(param_1 + 0x14),(int)*(short *)P(param_1 + 0xc),
              (int)*(short *)P(param_1 + 0xe));
  AddPrim(((void *)P(*(u32 *)P((*(int *)0x80095B08u) + 4))),p);
  return;
}

/* PS1 0x80031D74 */
void func_80031D74(int param_1,u16 param_2,u16 param_3)
{
  u16 uVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  sVar2 = (*(short *)0x80095B8Au);
  sVar3 = (*(short *)0x80095B88u);
  iVar7 = 0;
  piVar6 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
  iVar5 = (*(int *)0x800956ECu);
  while( true ) {
    iVar5 = iVar5 + 1;
    piVar6 = piVar6 + 0x13;
    if (199 < iVar5) {
      piVar6 = ((u32 *)0x800881C4u);
      iVar5 = 0;
    }
    if (*piVar6 == 0) break;
    iVar7 = iVar7 + 1;
    if (199 < iVar7) {
      piVar6 = ((u32 *)0x800BC560u);
LAB_80031e30:
      *(u16 *)P((int)piVar6 + 6) = 0;
      *(u16 *)P(piVar6 + 1) = 0;
      *(short *)P(piVar6 + 4) = sVar3;
      *(short *)P((int)piVar6 + 0x12) = sVar2;
      uVar1 = *(u16 *)P(param_1 + 4);
      iVar5 = 0;
      *(u16 *)P(piVar6 + 3) = uVar1;
      *(u16 *)P(piVar6 + 5) = uVar1;
      uVar1 = *(u16 *)P(param_1 + 6);
      *(u16 *)P((int)piVar6 + 0xe) = uVar1;
      *(u16 *)P((int)piVar6 + 0x16) = uVar1;
      *(u16 *)P(piVar6 + 6) = *(u16 *)P(param_1 + 8);
      *(u16 *)P((int)piVar6 + 0x1a) = *(u16 *)P(param_1 + 10);
      do {
        iVar4 = 0;
        iVar7 = 0;
        do {
          if ((0xf >> ((short)iVar5 * 2 + (iVar7 >> 0x10) & 0x1fU) & 1U) != 0) {
            MoveImage((RECT *)P(piVar6 + 5),
                      (int)sVar3 + (u32)*(u16 *)P(param_1 + 8) * (iVar7 >> 0x10),
                      (int)sVar2 + (u32)*(u16 *)P(param_1 + 10) * (int)(short)iVar5);
          }
          iVar4 = iVar4 + 1;
          iVar7 = iVar4 * 0x10000;
        } while (iVar4 * 0x10000 >> 0x10 < 2);
        iVar5 = iVar5 + 1;
      } while (iVar5 * 0x10000 >> 0x10 < 2);
      sVar3 = (*(short *)0x80095B8Au) + 0x40;
      (*(short *)0x80095B8Au) = sVar3;
      *(u16 *)P(piVar6 + 2) = param_2;
      *(u16 *)P((int)piVar6 + 10) = param_3;
      *piVar6 = (int)ADDR_func_80031C64;
      if (0x200 < sVar3) {
        (*(short *)0x80095B8Au) = 0x100;
        (*(short *)0x80095B88u) = (*(short *)0x80095B88u) + 0x40;
      }
      return;
    }
  }
  (*(int *)0x800956ECu) = iVar5 + 1;
  if (199 < iVar5 + 1) {
    (*(int *)0x800956ECu) = 0;
  }
  goto LAB_80031e30;
}
