/* MAIN.EXE 0x8004C000-0x8004E000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8004C25C */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 12 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004C25C(int param_1,u32 param_2)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  if (param_2 == 0) {
    *(u8 *)P(param_1 + 0x15) = 0;
    *(u32 *)P(param_1 + 0x1c) = *(u32 *)P(param_1 + 0x1c);
  }
  else if ((3 < param_2) && (((*(u32 *)0x80095358u) & 3) == 0)) {
    memset((u8 *)P(&FRAME(u32, 8)),'\0',8);
    iVar4 = rand();
    FRAME(u32, 8) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 8)) + 2)),(short)iVar4 + (short)(iVar4 / 0x14) * -0x14 + -10);
    iVar4 = rand();
    FRAME(u32, 8) = CONCAT22((short)iVar4 + (short)(iVar4 / 0x32) * -0x32 + 0x32,(u16)FRAME(u32, 8));
    iVar4 = rand();
    FRAME(u32, 0) = (u32)FRAME(u32, 8);
    FRAME(u32, 12) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 12)) + 2)),(short)iVar4 + (short)(iVar4 / 0x14) * -0x14 + -10);
    uVar3 = FRAME(u32, 12);
    psx_usw((u8 *)P(&FRAME(u32, 0)), FRAME(u32, 8));
    psx_usw((u8 *)P(&FRAME(u32, 4)), uVar3);
    FRAME(u32, 4) = (u32)uVar3;
    memset((u8 *)P(&FRAME(int, 32)),'\0',0x10);
    iVar4 = rand();
    FRAME(int, 32) = (*(int *)0x800B5CE4u) + -3000 + iVar4 % 6000;
    iVar4 = rand();
    FRAME(int, 36) = (*(int *)0x800B5CE8u) + -6000 + iVar4 % 3000;
    iVar4 = rand();
    FRAME(int, 24) = (*(int *)0x800B5CECu) + -3000 + iVar4 % 6000;
    FRAME(int, 16) = FRAME(int, 32);
    FRAME(int, 20) = FRAME(int, 36);
    FRAME(u32, 28) = FRAME(u32, 44);
    FRAME(int, 40) = FRAME(int, 24);
    func_800387B4(&FRAME(int, 16),(u16 *)P(&FRAME(u32, 0)),0x1000,0);
  }
  return;
}

/* PS1 0x8004C4C8 */
/*CHECK merged stack arrays: local_58[4->7] */
void func_8004C4C8(u32 param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                 int param_7)
{
  int iVar1;
  int *piVar2;
  u8 *local_58 [7];
  GsIMAGE GStack_38;
  piVar2 = ((u32 *)0x800BE5B0u);
  do {
    if (*piVar2 == 0) {
      *(u8 *)P((int)piVar2 + 0x15) = 0;
      piVar2[1] = param_2;
      piVar2[2] = param_3;
      piVar2[3] = param_4;
      piVar2[6] = param_5;
      piVar2[7] = param_6;
      piVar2[8] = param_7;
      switch(param_1) {
      case 0:
        if (param_5 == 0) {
          *piVar2 = (int)ADDR_func_8004C8FC;
        }
        else {
          *piVar2 = (int)ADDR_func_8004CA60;
        }
        break;
      case 1:
        *piVar2 = (int)ADDR_func_8004BAC4;
        break;
      case 2:
        *piVar2 = (int)ADDR_func_8004BEF8;
        break;
      case 3:
        *piVar2 = (int)ADDR_func_8004C25C;
        break;
      case 4:
        *piVar2 = (int)ADDR_func_8004CC00;
        break;
      case 5:
        local_58[0] = ((u8 *)P(P(*(u32 *)0x800126E8u)));
        local_58[1] = ((u8 *)P(P(*(u32 *)0x800126ECu)));
        local_58[2] = ((u8 *)P(P(*(u32 *)0x800126F0u)));
        local_58[3] = ((u8 *)P(P(*(u32 *)0x800126F4u)));
        local_58[4] = ((u8 *)P(P(*(u32 *)0x800126F8u)));
        local_58[5] = ((u8 *)P(P(*(u32 *)0x800126FCu)));
        local_58[6] = ((u8 *)P(P(*(u32 *)0x80012700u)));
        iVar1 = func_800189C4(((char *)0x80012054u /* "K:\\WORK\\CDIMAGE\\IMAGE\\" */) /*CHECK 4 copies*/,local_58[param_2]);
        func_800180F8(iVar1,&GStack_38);
        func_80017EDC(iVar1);
        func_80031D74((int)&GStack_38,(short)param_3,(short)param_4);
        return;
      case 6:
        *piVar2 = (int)ADDR_func_8004B6DC;
        break;
      case 7:
        *piVar2 = (int)ADDR_func_8004B928;
        break;
      default:
        AdtPrintf(((char *)0x8001271Cu /* "u8 effect %d" */),param_1,param_5,param_6);
        return;
      }
      PSX_CALL(int, (), (*piVar2))(piVar2,0);
      *(u8 *)P(piVar2 + 5) = 1;
      return;
    }
    piVar2 = piVar2 + 9;
  } while ((int)piVar2 < -0x7ff3fe30);
  return;
}

/* PS1 0x8004C6DC */
void func_8004C6DC(void)
{
  int iVar1;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar2;
  int iVar3;
  if ((*(char *)0x800958F0u) == '\0') {
    AdtPrintf(((char *)0x80012730u /* "misc not initialized" */),in_a1,in_a2,in_a3);
  }
  else {
    if ((*(int *)0x80095358u) == ((*(int *)0x80095358u) / 10) * 10) {
      iVar3 = 0;
      puVar2 = ((u32 *)0x800BE5B0u);
      do {
        if ((u32)(*puVar2) != (u32)(0x0)) {
          iVar1 = (*(int *)0x800B5CE4u) - puVar2[1];
          if (iVar1 < 0) {
            iVar1 = -iVar1;
          }
          if (iVar1 < 15000) {
            iVar1 = (*(int *)0x800B5CE8u) - puVar2[2];
            if (iVar1 < 0) {
              iVar1 = -iVar1;
            }
            if (iVar1 < 15000) {
              iVar1 = (*(int *)0x800B5CECu) - puVar2[3];
              if (iVar1 < 0) {
                iVar1 = -iVar1;
              }
              if (iVar1 < 15000) {
                if (*(char *)P(puVar2 + 5) != '\0') {
                  PSX_CALL(int, (), (*puVar2))(puVar2,3);
                  *(u8 *)P(puVar2 + 5) = 0;
                }
                goto LAB_8004c828;
              }
            }
          }
          if (*(char *)P(puVar2 + 5) == '\0') {
            PSX_CALL(int, (), (*puVar2))(puVar2,2);
            *(u8 *)P(puVar2 + 5) = 1;
          }
        }
LAB_8004c828:
        iVar3 = iVar3 + 1;
        puVar2 = puVar2 + 9;
      } while (iVar3 < 200);
    }
    (*(u32 *)0x8005B38Cu) = 0x20;
    iVar3 = 0;
    puVar2 = ((u32 *)0x800BE5B0u);
    do {
      if (((u32)(*puVar2) != (u32)(0x0)) && (*(char *)P(puVar2 + 5) == '\0')) {
        PSX_CALL(int, (), (*puVar2))(puVar2,4);
      }
      iVar3 = iVar3 + 1;
      puVar2 = puVar2 + 9;
    } while (iVar3 < 200);
  }
  return;
}

/* PS1 0x8004C8A0 */
void func_8004C8A0(void)
{
  u32 *puVar1;
  int iVar2;
  iVar2 = 0;
  puVar1 = ((u32 *)0x800BE5B0u);
  do {
    if ((u32)(*puVar1) != (u32)(0x0)) {
      PSX_CALL(int, (), (*puVar1))(puVar1,1);
      *puVar1 = 0;
    }
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 9;
  } while (iVar2 < 200);
  return;
}

/* PS1 0x8004C8FC */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004C8FC(int param_1,u32 param_2)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  int iVar3;
  if (param_2 == 0) {
    *(u8 *)P(param_1 + 0x15) = 0;
    *(u32 *)P(param_1 + 0x10) = 10;
  }
  else if (((3 < param_2) && (*(char *)P(param_1 + 0x15) == '\0')) &&
          (iVar3 = *(int *)P(param_1 + 0x10) + -1, *(int *)P(param_1 + 0x10) = iVar3, iVar3 < 1)) {
    psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x800958F4u));
    FRAME(u32, 0) = (u32)(*(u32 *)0x800958F4u);
    psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x800958F8u));
    FRAME(u32, 4) = (u32)(*(u32 *)0x800958F8u);
    FRAME(int, 8) = *(int *)P(param_1 + 4);
    FRAME(u32, 12) = *(u32 *)P(param_1 + 8);
    FRAME(u32, 16) = *(u32 *)P(param_1 + 0xc);
    func_80035D84(&FRAME(int, 8),(u16 *)P(&FRAME(u32, 0)));
    FRAME(u32, 0) = (u32)0xb4004b;
    (*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 0)) = 0x4b;
    func_80036038(&FRAME(int, 8),(u16 *)P(&FRAME(u32, 0)),10);
    FRAME(u32, 0) = (u32)0xff380000;
    FRAME(u32, 4) = (u32)((u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 2)) << 0x10);
    func_80032D10(&FRAME(int, 8),(short *)P(&FRAME(u32, 0)),0x14,6);
    iVar3 = rand();
    *(int *)P(param_1 + 0x10) = iVar3 % 0x96;
    func_8004ED58(&FRAME(int, 8),0x28);
  }
  return;
}

/* PS1 0x8004CA60 */
/*CHECK 4 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004CA60(int param_1,u32 param_2)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  int iVar3;
  if (param_2 == 0) {
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else if ((3 < param_2) && (*(char *)P(param_1 + 0x15) == '\0')) {
    iVar3 = *(int *)P(param_1 + 4);
    if (*(int *)P(param_1 + 0x1c) << 1 < 1) {
      FRAME(int, 0) = -*(int *)P(param_1 + 0x1c);
    }
    else {
      iVar1 = rand();
      iVar2 = *(int *)P(param_1 + 0x1c) << 1;
      if (iVar2 == 0) {
        trap(0x1c00);
      }
      if ((iVar2 == -1) && (iVar1 == -0x80000000)) {
        trap(0x1800);
      }
      FRAME(int, 0) = iVar1 % iVar2 - *(int *)P(param_1 + 0x1c);
    }
    FRAME(int, 0) = iVar3 + FRAME(int, 0);
    FRAME(int, 4) = *(int *)P(param_1 + 8);
    iVar3 = *(int *)P(param_1 + 0xc);
    if (*(int *)P(param_1 + 0x20) << 1 < 1) {
      FRAME(int, 8) = -*(int *)P(param_1 + 0x20);
    }
    else {
      iVar1 = rand();
      iVar2 = *(int *)P(param_1 + 0x20) << 1;
      if (iVar2 == 0) {
        trap(0x1c00);
      }
      if ((iVar2 == -1) && (iVar1 == -0x80000000)) {
        trap(0x1800);
      }
      FRAME(int, 8) = iVar1 % iVar2 - *(int *)P(param_1 + 0x20);
    }
    FRAME(int, 8) = iVar3 + FRAME(int, 8);
    if (((*(u32 *)0x80095358u) & 1) == 0) {
      FRAME_ARR(short, 4, 16)[0] = 0;
      FRAME_ARR(short, 4, 16)[1] = 0xfe70;
      FRAME_ARR(short, 4, 16)[2] = 0;
      FRAME(int, 4) = FRAME(int, 4) + 2000;
      func_80032D10(&FRAME(int, 0),FRAME_ARR(short, 4, 16),1,1);
      FRAME(int, 4) = FRAME(int, 4) + -2000;
      func_800388E8(&FRAME(int, 0),0x4000,0x2000,10);
    }
  }
  return;
}

/* PS1 0x8004CC00 */
void func_8004CC00(int param_1,u32 param_2)
{
  char cVar1;
  int iVar2;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  GsCOORDINATE2 *pGVar3;
  if (param_2 == 0) {
    iVar2 = *(int *)P(param_1 + 0x18);
    if (1 < iVar2) {
      AdtPrintf(((char *)0x80012688u /* "unknown sprite type" */),0,in_a2,in_a3);
      iVar2 = 0;
    }
    *(u8 *)P(param_1 + 0x15) = 0;
    *(char *)P(param_1 + 0x18) = (char)iVar2;
  }
  else if (3 < param_2) {
    pGVar3 = (GsCOORDINATE2 *)P((((u32 *)0x8008C810u))[(u32)*(u8 *)P(param_1 + 0x18) * 2]);
    iVar2 = rand();
    cVar1 = (char)iVar2 + (char)(iVar2 / 0x3c) * -0x3c + 'b';
    *(char *)P(pGVar3[1].workm.m[1] + 1) = cVar1;
    *(char *)P((int)pGVar3[1].workm.m[1] + 3) = cVar1;
    *(char *)P(pGVar3[1].workm.m[1] + 2) = cVar1;
    (pGVar3->coord).t[0] = *(s32 *)P(param_1 + 4);
    (pGVar3->coord).t[1] = *(s32 *)P(param_1 + 8);
    (pGVar3->coord).t[2] = *(s32 *)P(param_1 + 0xc);
    Coord_ApplyRotation((u32 *)P(pGVar3));
    func_80017218(pGVar3);
  }
  return;
}

/* PS1 0x8004CCFC */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004CCFC(void)
{
  u8 __frame[184] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int *piVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u16 *puVar6;
  u16 uVar7;
  int iVar8;
  short sVar9;
  int iVar10;
  u32 *puVar11;
  short *psVar12;
  short *psVar13;
  psVar13 = ((short *)0x8008C820u);
  if ((*(short *)0x8008C820u) != -1) {
    psVar12 = ((u16 *)0x8008C82Cu);
    do {
      if ((int)*psVar13 == (*(int *)0x80095774u) + 1) {
        uVar7 = psVar12[-5];
        if (psVar12[-5] == -2) {
          uVar7 = 5;
          if ((*((u16 *)P(P(*(u32 *)0x8009590Cu)))) == 0) {
            uVar7 = 6;
          }
        }
        else if ((psVar12[-5] == -1) && (uVar7 = 2, (*((u16 *)P(P(*(u32 *)0x8009590Cu)))) == 0)) {
          uVar7 = 3;
        }
        iVar10 = 0;
        sVar9 = 0;
        if (0 < (*(short *)0x800953CCu)) {
          iVar1 = 0;
          do {
            sVar9 = (short)iVar10;
            iVar10 = iVar10 + 1;
            if (*((u16 *)P(*(u32 *)P((int)((u32 *)0x800BC410u) + (iVar1 >> 0xe)))) == uVar7) break;
            iVar1 = iVar10 * 0x10000;
            sVar9 = (short)iVar10;
          } while (iVar10 * 0x10000 >> 0x10 < (int)(*(short *)0x800953CCu));
        }
        if ((int)sVar9 == (int)(*(short *)0x800953CCu)) {
          iVar10 = func_80029954(uVar7,0,0,0,0);
        }
        else {
          iVar10 = (((u32 *)0x800BC410u))[sVar9];
        }
        sVar9 = psVar12[-4];
        *(int *)P(iVar10 + 0x78) = sVar9 * 1000;
        *((int *)P(*(u32 *)P(iVar10 + 0x38))) = sVar9 * 1000;
        sVar9 = psVar12[-2];
        *(int *)P(iVar10 + 0x7c) = sVar9 * 1000;
        *(int *)P(*(int *)P(iVar10 + 0x38) + 8) = sVar9 * 1000;
        *(int *)P(*(int *)P(iVar10 + 0x38) + 4) = psVar12[-3] * 1000;
        piVar2 = ((int *)P(*(u32 *)P(iVar10 + 0x38)));
        iVar1 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*piVar2,piVar2[1] + -1000,piVar2[2],0);
        if (iVar1 < *(int *)P(*(int *)P(iVar10 + 0x38) + 4)) {
          *(int *)P(*(int *)P(iVar10 + 0x38) + 4) = iVar1;
        }
        *(short *)P(*(int *)P(iVar10 + 0x3c) + 2) = psVar12[-1];
        Coord_ApplyRotation(((u32 *)P(*(u32 *)P(iVar10 + 0x58))));
        func_8002EE04(iVar10,(int)*psVar12);
        uVar4 = *(u32 *)P(((u16 *)P(P(*(u32 *)0x8009590Cu))) + 0x2c);
        *(u16 *)P(iVar10 + 4) = *(u16 *)P(iVar10 + 4) & 0xfffb | 0x82;
        *(u16 *)P(iVar10 + 8) = 0xffff;
        *(u32 *)P(iVar10 + 0x74) = uVar4;
      }
      psVar13 = psVar13 + 7;
      psVar12 = psVar12 + 7;
    } while (*psVar13 != -1);
  }
  iVar1 = 0;
  iVar5 = (int)(*(short *)0x800953CCu);
  iVar10 = 0;
  if (0 < iVar5) {
    iVar3 = 0;
    iVar8 = iVar10;
    do {
      puVar11 = (u32 *)P((int)((u32 *)0x800BC410u) + (iVar3 >> 0xe));
      puVar6 = (u16 *)P(*puVar11);
      iVar10 = iVar8;
      if ((puVar6 != (u16 *)P(0x0)) && ((*puVar6 & 0xf0) == 0)) {
        iVar10 = iVar8 + 1;
        *(u32 *)P((int)FRAME_ARR(int, 40, 0) + ((iVar8 << 0x10) >> 0xe)) = A(puVar6);
        *puVar11 = 0;
      }
      iVar1 = iVar1 + 1;
      iVar3 = iVar1 * 0x10000;
      iVar8 = iVar10;
    } while (iVar1 * 0x10000 >> 0x10 < iVar5);
    iVar5 = (int)(*(short *)0x800953CCu);
  }
  iVar1 = 0;
  if (0 < iVar5) {
    iVar3 = 0;
    iVar8 = iVar10;
    do {
      puVar11 = (u32 *)P((int)((u32 *)0x800BC410u) + (iVar3 >> 0xe));
      puVar6 = (u16 *)P(*puVar11);
      iVar10 = iVar8;
      if ((puVar6 != (u16 *)P(0x0)) && ((*puVar6 & 0xf0) == 0x80)) {
        iVar10 = iVar8 + 1;
        *(u32 *)P((int)FRAME_ARR(int, 40, 0) + ((iVar8 << 0x10) >> 0xe)) = A(puVar6);
        *puVar11 = 0;
      }
      iVar1 = iVar1 + 1;
      iVar3 = iVar1 * 0x10000;
      iVar8 = iVar10;
    } while (iVar1 * 0x10000 >> 0x10 < iVar5);
  }
  iVar1 = 0;
  if (0 < (*(short *)0x800953CCu)) {
    iVar5 = 0;
    do {
      iVar5 = *(int *)P((int)((u32 *)0x800BC410u) + (iVar5 >> 0xe));
      iVar8 = iVar10;
      if (iVar5 != 0) {
        iVar8 = iVar10 + 1;
        *(int *)P((int)FRAME_ARR(int, 40, 0) + ((iVar10 << 0x10) >> 0xe)) = iVar5;
      }
      iVar1 = iVar1 + 1;
      iVar5 = iVar1 * 0x10000;
      iVar10 = iVar8;
    } while (iVar1 * 0x10000 >> 0x10 < (int)(*(short *)0x800953CCu));
  }
  iVar10 = (int)(*(short *)0x800953CCu);
  iVar1 = 0;
  if (0 < iVar10) {
    do {
      iVar5 = iVar1 << 0x10;
      iVar1 = iVar1 + 1;
      iVar5 = iVar5 >> 0xe;
      *(u32 *)P((int)((u32 *)0x800BC410u) + iVar5) = *(u32 *)P((int)FRAME_ARR(int, 40, 0) + iVar5);
    } while (iVar1 * 0x10000 >> 0x10 < iVar10);
  }
  (*(short *)0x80095924u) = 0;
  (*(short *)0x80095922u) = 0;
  (*(short *)0x80095920u) = 0;
  iVar10 = 0;
  if (0 < (*(short *)0x800953CCu)) {
    iVar1 = 0;
    do {
      puVar6 = ((u16 *)P(*(u32 *)P((int)((u32 *)0x800BC410u) + (iVar1 >> 0xe))));
      if (((-1 < (short)puVar6[5]) && (puVar6 != ((u16 *)P(P(*(u32 *)0x8009590Cu))))) && (*puVar6 != 0xa9)) {
        if ((*puVar6 & 0xf0) == 0x80) {
          (*(short *)0x80095920u) = (*(short *)0x80095920u) + 1;
        }
        else if ((*puVar6 & 0xf0) == 0x90) {
          (*(short *)0x80095924u) = (*(short *)0x80095924u) + 1;
          goto LAB_8004d1fc;
        }
        (*(short *)0x80095922u) = (*(short *)0x80095922u) + 1;
      }
LAB_8004d1fc:
      iVar10 = iVar10 + 1;
      iVar1 = iVar10 * 0x10000;
    } while (iVar10 * 0x10000 >> 0x10 < (int)(*(short *)0x800953CCu));
  }
  if ((*(int *)0x80095774u) < 2) goto LAB_8004d280;
  if (3 < (*(int *)0x80095774u)) {
    if ((*(int *)0x80095774u) != 10) goto LAB_8004d280;
    (*(short *)0x80095920u) = (*(short *)0x80095920u) + -1;
    (*(short *)0x80095922u) = (*(short *)0x80095922u) + -1;
    if ((*((u16 *)P(P(*(u32 *)0x8009590Cu)))) == 1) goto LAB_8004d280;
  }
  (*(short *)0x80095920u) = (*(short *)0x80095920u) + -1;
  (*(short *)0x80095922u) = (*(short *)0x80095922u) + -1;
LAB_8004d280:
  (*(u32 *)0x80095358u) = 0;
  (*(u32 *)0x80095910u) = 0;
  (*(u16 *)0x80095668u) = 0;
  (*(u32 *)0x8009566Cu) = 0;
  (*(u16 *)0x8009591Eu) = 0;
  (*(u16 *)0x8009591Cu) = 0;
  (*(u16 *)0x8009591Au) = 0;
  (*(u16 *)0x80095918u) = 0;
  if ((*(int *)0x80095914u) != 0) {
    func_8004D8A8(0,0);
    (*(u32 *)0x80095BD4u) = 0;
  }
  return;
}

/* PS1 0x8004D2E4 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_8004D2E4(void)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  int bVar2;
  int bVar3;
  u32 uVar4;
  int iVar5;
  u32 uVar6;
  u8 *pbVar7;
  u16 *puVar8;
  u32 uVar9;
  u16 uVar10;
  int *piVar11;
  int *piVar12;
  u8 *pbVar13;
  short *psVar14;
  int iVar15;
  bVar3 = false;
  if (((short *)P(P(*(u32 *)0x8009590Cu)))[1] == 0x11) {
    if ((*(short *)P(*(int *)P(((short *)P(P(*(u32 *)0x8009590Cu))) + 0x2e) + 4) != 0) ||
       (iVar5 = 0, 0x1d < *(short *)P(*(int *)P(((short *)P(P(*(u32 *)0x8009590Cu))) + 0x2e) + 2))) {
      if (((*(int *)0x80095BD0u) == 0) && ((*(int *)0x80095BD4u) == 0)) {
        if (*(short *)P(*(int *)P(((short *)P(P(*(u32 *)0x8009590Cu))) + 0x2e) + 4) != 0) {
          (*(int *)0x80095910u) = (*(int *)0x80095910u) + 1;
        }
        iVar5 = 0;
        if (-1 < (*(int *)0x80095910u)) {
          iVar5 = -1;
        }
      }
      else {
        func_8004D8A8(0,2);
        func_8004D8A8(1,3);
        ((short *)P(P(*(u32 *)0x8009590Cu)))[1] = 1;
        uVar6 = func_8004D2E4();
        iVar5 = -1;
        if ((uVar6 & 0xffff) == 0) {
          (*(int *)0x80095910u) = -100;
          (*(int *)0x80095BD4u) = 0;
          (*(int *)0x80095BD0u) = 0;
          if ((*(int *)0x80088048u) != 0xe) {
            func_80030D0C(4);
          }
          iVar5 = 0;
          (*(u16 *)0x80095668u) = 0xffff;
          ((short *)P(P(*(u32 *)0x8009590Cu)))[1] = 0x11;
        }
      }
    }
  }
  else {
    iVar15 = 0;
    (*(int *)0x80095910u) = (*(int *)0x80095910u) + 1;
    iVar5 = 0;
    do {
      pbVar13 = ((u8 *)P(*(u32 *)P((int)((int *)0x80095BD0u) + (iVar5 >> 0xe))));
      if ((pbVar13 == (u8 *)P(0x0)) || ((1 < (u32)(*pbVar13 - 2) && (((short *)P(P(*(u32 *)0x8009590Cu)))[4] == 0))))
      goto LAB_8004d868;
      psVar14 = ((short *)P(*(u32 *)P((int)((u32 *)0x80095BD8u) + (iVar5 >> 0xe))));
      if (8 < pbVar13[5]) goto switchD_8004d4d4_default;
                    /* WARNING: Switch is manually overridden */
      switch(pbVar13[5]) {
      case 0:
switchD_8004d4d4_caseD_0:
        bVar3 = true;
        break;
      case 1:
        if ((u32)(*pbVar13 - 2) < 2) {
          psVar14 = ((short *)P(P(*(u32 *)0x8009590Cu)));
        }
        piVar11 = ((int *)P(*(u32 *)P(psVar14 + 0x1c)));
        iVar5 = (*piVar11 / 1000) * 0x10000 >> 0x10;
        if ((((*(short *)P(pbVar13 + 8) <= iVar5) && (iVar5 <= *(short *)P(pbVar13 + 10))) &&
            (iVar5 = (piVar11[2] / 1000) * 0x10000 >> 0x10, *(short *)P(pbVar13 + 0x10) <= iVar5)) &&
           (((iVar5 <= *(short *)P(pbVar13 + 0x12) &&
             (iVar5 = (piVar11[1] / 1000) * 0x10000 >> 0x10, *(short *)P(pbVar13 + 0xc) <= iVar5)) &&
            (iVar5 <= *(short *)P(pbVar13 + 0xe))))) goto switchD_8004d4d4_caseD_0;
        break;
      case 2:
        uVar9 = (u32)*(u16 *)P(pbVar13 + 6);
        uVar6 = (u32)(psVar14[2] & *(u16 *)P(pbVar13 + 6));
        goto code_r0x8004d62c;
      case 3:
        if (((short *)P(P(*(u32 *)0x8009590Cu)))[1] != 7) {
          sVar1 = psVar14[1];
          goto LAB_8004d624;
        }
        break;
      case 4:
        sVar1 = *((short *)P(*(u32 *)P(psVar14 + 0x2e)));
LAB_8004d624:
        uVar9 = (u32)sVar1;
        uVar6 = (u32)*(short *)P(pbVar13 + 6);
code_r0x8004d62c:
        if (uVar9 == uVar6) {
          bVar3 = true;
        }
        break;
      case 5:
        bVar2 = *(short *)P(pbVar13 + 6) < psVar14[4];
LAB_8004d6f4:
        if (!bVar2) {
          bVar3 = true;
        }
        break;
      case 6:
        piVar12 = ((int *)P(*(u32 *)P(psVar14 + 0x1c)));
        piVar11 = ((int *)P(*(u32 *)P(((short *)P(P(*(u32 *)0x8009590Cu))) + 0x1c)));
        iVar5 = piVar11[1] - piVar12[1];
        if (iVar5 < 0) {
          iVar5 = -iVar5;
        }
        if (iVar5 < 0x7d1) {
          iVar5 = *piVar11 - *piVar12;
          if (iVar5 < 0) {
            iVar5 = -iVar5;
          }
          if (iVar5 < 0x7d1) {
            iVar5 = piVar11[2] - piVar12[2];
            if (iVar5 < 0) {
              iVar5 = -iVar5;
            }
            if (iVar5 < 0x7d1) {
              bVar3 = true;
            }
          }
        }
        break;
      case 7:
        if (-1 < *(short *)P(pbVar13 + 6)) {
          bVar2 = (*(int *)0x80095910u) < *(short *)P(pbVar13 + 6);
          goto LAB_8004d6f4;
        }
        break;
      case 8:
        bVar3 = true;
        func_8004E74C((int)*(short *)P(pbVar13 + 6));
      }
switchD_8004d4d4_default:
      uVar4 = (*(u32 *)0x80095358u);
      if (bVar3) {
        bVar3 = false;
        if (((u32)(*pbVar13 - 2) < 2) || (((short *)P(P(*(u32 *)0x8009590Cu)))[4] != 0)) {
          if (pbVar13[1] == 0xff) {
LAB_8004d7d8:
            if ((((*((short *)P(P(*(u32 *)0x8009590Cu)))) == 0) && (pbVar13[5] == 5)) && (*psVar14 == 0x8d)) {
              pbVar13[2] = 100;
            }
            (*(int *)0x80095910u) = 0;
            (*(u32 *)0x80095358u) = uVar4;
            func_8004D8A8(0,(u16)pbVar13[2]);
            func_8004D8A8(1,(u16)pbVar13[3]);
            if ((u32)(*pbVar13 - 1) < 3) {
              return 1;
            }
            iVar5 = func_8004D2E4();
            return (int)(short)iVar5;
          }
          uVar10 = (u16)pbVar13[1];
          pbVar7 = (u8 *)P(0x8);
          if ((uVar10 == 0) && ((*(int *)0x80095774u) == 8)) {
            func_8004DBE8(FRAME_ARR(u8, 16, 0));
            puVar8 = func_8004DA18(pbVar7,(short)(*(int *)0x80095774u));
            uVar10 = 5 - puVar8[5];
          }
          uVar6 = func_8004F06C(uVar10);
          if ((uVar6 & 0xffff) != 0) goto LAB_8004d7d8;
        }
        *(u32 *)P((int)((int *)0x80095BD0u) + ((iVar15 << 0x10) >> 0xe)) = 0;
      }
LAB_8004d868:
      iVar15 = iVar15 + 1;
      iVar5 = iVar15 * 0x10000;
    } while (iVar15 * 0x10000 >> 0x10 < 2);
    iVar5 = 0;
  }
  return iVar5;
}

/* PS1 0x8004D8A8 */
void func_8004D8A8(int param_1,u16 param_2)
{
  short *psVar1;
  int iVar2;
  u8 *pbVar3;
  u32 *puVar4;
  int iVar5;
  int *piVar6;
  iVar2 = (param_1 << 0x10) >> 0xe;
  puVar4 = (u32 *)P((int)((u32 *)0x80095BD0u) + iVar2);
  *puVar4 = 0;
  if ((param_2 != 0xff) && (iVar5 = 0, (*((int *)P(P(*(u32 *)0x80095914u)))) != -1)) {
    piVar6 = (int *)P((int)((u32 *)0x80095BD8u) + iVar2);
    iVar2 = 0;
    do {
      pbVar3 = (u8 *)P(((int *)P(P(*(u32 *)0x80095914u))) + (iVar2 >> 0x10) * 5);
      iVar5 = iVar5 + 1;
      if (*pbVar3 == param_2) {
        *puVar4 = pbVar3;
        if (pbVar3[4] == 0xff) {
          *piVar6 = (*(int *)0x8009590Cu);
        }
        else {
          psVar1 = func_80028DA0((u16)pbVar3[4]);
          *piVar6 = (int)psVar1;
        }
        iVar2 = *piVar6;
        if ((iVar2 != 0) &&
           ((*(short *)P(iVar2 + 2) != 0x11 || (*(short *)P(*(int *)P(iVar2 + 0x5c) + 4) != -1)))) {
          if (1 < (u16)(param_2 - 2)) {
            return;
          }
          if (0 < *(short *)P(*piVar6 + 8)) {
            return;
          }
        }
        *puVar4 = 0;
        return;
      }
      iVar2 = iVar5 * 0x10000;
    } while (((int *)P(P(*(u32 *)0x80095914u)))[(iVar5 * 0x10000 >> 0x10) * 5] != -1);
  }
  return;
}

/* PS1 0x8004DA18 */
u16 * func_8004DA18(u8 *param_1,short param_2)
{
  u8 bVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  (*(short *)0x800C01D0u) = (u16)param_1[4] * 0x14;
  (*(short *)0x800C01D2u) = (u16)param_1[3] * 5;
  (*(short *)0x800C01D4u) = (u16)param_1[5] * -0x1e;
  bVar1 = param_1[2];
  sVar4 = 400;
  if (bVar1 != 0) {
    sVar4 = 300;
  }
  if (param_2 == 8) {
    sVar2 = (u16)bVar1 * 0x28;
  }
  else {
    sVar2 = (u16)bVar1 * 0x14;
  }
  (*(short *)0x800C01D6u) = sVar4 - sVar2;
  if ((*(short *)0x800C01D6u) < 0) {
    (*(short *)0x800C01D6u) = 0;
  }
  (*(short *)0x800C01D8u) = (*(short *)0x800C01D6u) + (*(short *)0x800C01D4u) + (*(short *)0x800C01D0u) + (*(short *)0x800C01D2u);
  iVar3 = (int)(*(short *)0x800C01D8u);
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  (*(u16 *)0x800C01DAu) = (u16)(iVar3 / 100);
  if (4 < (iVar3 / 100) * 0x10000 >> 0x10) {
    (*(u16 *)0x800C01DAu) = 4;
  }
  if ((u32)*param_1 + (u32)param_1[1] == 0) {
    memset((u8 *)P((short *)0x800C01D0u),'\0',0xc);
  }
  return ((short *)0x800C01D0u);
}

/* PS1 0x8004DB78 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004DB78(void)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  (*(u32 *)0x8009590Cu) = (*(u32 *)0x800BC410u);
  if (((u32 *)P(P(*(u32 *)0x80095914u))) != (u32 *)P(0x0)) {
    Mem_Free(P((int)((u32 *)P(P(*(u32 *)0x80095914u)))));
  }
  sprintf(FRAME_ARR(char, 56, 0),((char *)0x80012768u /* "%sSTAGE%d.ESD" */),((char *)0x80012778u /* "K:\\WORK\\CDIMAGE\\ANIM\\" */) /*CHECK 2 copies*/,(*(int *)0x80095774u) + 1);
  *(u32 *)0x80095914u /*=A()*/ = func_80018640(FRAME_ARR(char, 56, 0));
  func_8004CCFC();
  return;
}

/* PS1 0x8004DBE8 */
void func_8004DBE8(u8 *param_1)
{
  *param_1 = (u8)(*(u8 *)0x80095920u);
  param_1[1] = (u8)(*(u8 *)0x80095922u);
  param_1[2] = (u8)(*(u8 *)0x8009591Au);
  param_1[3] = (u8)(*(u8 *)0x8009591Cu);
  param_1[4] = (u8)(*(u8 *)0x80095918u);
  param_1[5] = (u8)(*(u8 *)0x8009591Eu);
  *(u32 *)P(param_1 + 8) = (*(u32 *)0x80095358u);
  return;
}

/* PS1 0x8004DC40 */
void func_8004DC40(u16 *param_1,u32 *param_2)
{
  u16 uVar1;
  u_short uVar2;
  u32 tp;
  memset((u8 *)P(param_2),'\0',0x24);
  *(u8 *)P((int)param_2 + 0x16) = 0x80;
  *(u8 *)P((int)param_2 + 0x15) = 0x80;
  *(u8 *)P(param_2 + 5) = 0x80;
  *param_2 = 0;
  *(u16 *)P((int)param_2 + 0x1e) = 0x1000;
  *(u16 *)P(param_2 + 7) = 0x1000;
  if (param_1 != (u16 *)P(0x0)) {
    tp = *param_1 & 3;
    *param_2 = *param_2 | tp << 0x18;
    *(u16 *)P(param_2 + 2) = param_1[4] << (2 - tp & 0x1f);
    *(u16 *)P((int)param_2 + 10) = param_1[5];
    uVar2 = GetTPage(tp,0,(int)(short)param_1[2],(int)(short)param_1[3]);
    *(u_short *)P(param_2 + 3) = uVar2;
    *(u8 *)P((int)param_2 + 0xe) =
         (u8)((int)(short)param_1[2] << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
    *(char *)P((int)param_2 + 0xf) = (char)param_1[3];
    *(u16 *)P(param_2 + 4) = param_1[8];
    uVar1 = param_1[9];
    *(u16 *)P((int)param_2 + 0x1a) = *(u16 *)P((int)param_2 + 10) >> 1;
    *(u16 *)P(param_2 + 6) = (u16)param_2[2] >> 1;
    *(u16 *)P((int)param_2 + 0x12) = uVar1;
  }
  return;
}

/* PS1 0x8004DD58 */
void func_8004DD58(u16 *param_1,int param_2,short param_3,short param_4)
{
  u16 uVar1;
  u16 uVar2;
  u16 uVar3;
  u8 bVar4;
  u_short uVar5;
  char cVar6;
  int iVar7;
  char cVar8;
  u32 tp;
  short sVar9;
  short sVar10;
  SetPolyFT4(P(param_2));
  tp = *param_1 & 3;
  uVar5 = GetTPage(tp,1,(int)(short)param_1[2],(int)(short)param_1[3]);
  *(u_short *)P(param_2 + 0x16) = uVar5;
  uVar5 = GetClut((int)(short)param_1[8],(int)(short)param_1[9]);
  *(u_short *)P(param_2 + 0xe) = uVar5;
  uVar1 = param_1[2];
  cVar8 = (char)param_1[3];
  uVar2 = param_1[4];
  uVar3 = param_1[5];
  *(u8 *)P(param_2 + 4) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 5) = 0x7f;
  *(u8 *)P(param_2 + 6) = 0x7f;
  *(short *)P(param_2 + 8) = param_3;
  *(short *)P(param_2 + 10) = param_4;
  *(short *)P(param_2 + 0x12) = param_4;
  *(short *)P(param_2 + 0x18) = param_3;
  bVar4 = (u8)((int)(short)uVar1 << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
  iVar7 = (u32)uVar2 << (2 - tp & 0x1f);
  sVar9 = param_3 + (short)iVar7;
  sVar10 = param_4 + uVar3;
  cVar6 = bVar4 + (char)iVar7;
  *(char *)P(param_2 + 0xd) = cVar8;
  *(char *)P(param_2 + 0x15) = cVar8;
  cVar8 = cVar8 + (char)uVar3;
  *(short *)P(param_2 + 0x10) = sVar9;
  *(short *)P(param_2 + 0x1a) = sVar10;
  *(short *)P(param_2 + 0x20) = sVar9;
  *(short *)P(param_2 + 0x22) = sVar10;
  *(u8 *)P(param_2 + 0xc) = bVar4;
  *(char *)P(param_2 + 0x14) = cVar6;
  *(u8 *)P(param_2 + 0x1c) = bVar4;
  *(char *)P(param_2 + 0x1d) = cVar8;
  *(char *)P(param_2 + 0x24) = cVar6;
  *(char *)P(param_2 + 0x25) = cVar8;
  return;
}

/* PS1 0x8004DE78 */
void func_8004DE78(u16 *param_1,int param_2,short param_3,short param_4)
{
  u16 uVar1;
  u16 uVar2;
  u16 uVar3;
  u8 bVar4;
  u_short uVar5;
  char cVar6;
  int iVar7;
  char cVar8;
  u32 tp;
  short sVar9;
  short sVar10;
  SetPolyGT4(P(param_2));
  tp = *param_1 & 3;
  uVar5 = GetTPage(tp,1,(int)(short)param_1[2],(int)(short)param_1[3]);
  *(u_short *)P(param_2 + 0x1a) = uVar5;
  uVar5 = GetClut((int)(short)param_1[8],(int)(short)param_1[9]);
  *(u_short *)P(param_2 + 0xe) = uVar5;
  uVar1 = param_1[2];
  cVar8 = (char)param_1[3];
  uVar2 = param_1[4];
  uVar3 = param_1[5];
  *(u8 *)P(param_2 + 4) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 5) = 0x7f;
  *(u8 *)P(param_2 + 6) = 0x7f;
  *(u8 *)P(param_2 + 0x10) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 0x11) = 0x7f;
  *(u8 *)P(param_2 + 0x12) = 0x7f;
  *(u8 *)P(param_2 + 0x1c) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 0x1d) = 0x7f;
  *(u8 *)P(param_2 + 0x1e) = 0x7f;
  *(u8 *)P(param_2 + 0x28) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(u8 *)P(param_2 + 0x29) = 0x7f;
  *(u8 *)P(param_2 + 0x2a) = 0x7f;
  *(short *)P(param_2 + 8) = param_3;
  *(short *)P(param_2 + 10) = param_4;
  *(short *)P(param_2 + 0x16) = param_4;
  *(short *)P(param_2 + 0x20) = param_3;
  bVar4 = (u8)((int)(short)uVar1 << (2 - tp & 0x1f)) & (char)(1 << (8 - tp & 0x1f)) - 1U;
  iVar7 = (u32)uVar2 << (2 - tp & 0x1f);
  sVar9 = param_3 + (short)iVar7;
  sVar10 = param_4 + uVar3;
  cVar6 = bVar4 + (char)iVar7;
  *(char *)P(param_2 + 0xd) = cVar8;
  *(char *)P(param_2 + 0x19) = cVar8;
  cVar8 = cVar8 + (char)uVar3;
  *(short *)P(param_2 + 0x14) = sVar9;
  *(short *)P(param_2 + 0x22) = sVar10;
  *(short *)P(param_2 + 0x2c) = sVar9;
  *(short *)P(param_2 + 0x2e) = sVar10;
  *(u8 *)P(param_2 + 0xc) = bVar4;
  *(char *)P(param_2 + 0x18) = cVar6;
  *(u8 *)P(param_2 + 0x24) = bVar4;
  *(char *)P(param_2 + 0x25) = cVar8;
  *(char *)P(param_2 + 0x30) = cVar6;
  *(char *)P(param_2 + 0x31) = cVar8;
  return;
}

/* PS1 0x8004DFBC */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004DFBC(u32 param_1,short param_2)
{
  u8 __frame[240] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u_char uVar1;
  u_char uVar2;
  int iVar3;
  int iVar4;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  CdlLOC local_28 [2];
  CdlLOC local_20 [2];
  if (param_1 < 0x1f) {
    iVar4 = param_1 * 0xc;
    sprintf(FRAME_ARR(char, 200, 0),((char *)0x80012D90u /* "\\TENCHU\\XA\\%s;1" */),(((u32 *)0x8001289Cu))[param_1 * 3]);
    SsSetMVol(0x7f,0x7f);
    func_8004ECDC((*(u8 *)0x8001005Au),(*(u8 *)0x8001005Au));
    uVar1 = (((u8 *)0x800128A1u))[iVar4];
    uVar2 = (((u8 *)0x800128A2u))[iVar4];
    memset(&local_28[0].minute,'\0',4);
    local_28[0].minute = uVar1;
    local_28[0].second = uVar2;
    iVar3 = CdPosToInt(local_28);
    CdIntToPos(iVar3 * 2 + 0x96,local_28);
    uVar1 = (((u8 *)0x800128A3u))[iVar4];
    uVar2 = (((u8 *)0x800128A4u))[iVar4];
    memset(&local_20[0].minute,'\0',4);
    local_20[0].minute = uVar1;
    local_20[0].second = uVar2;
    iVar3 = CdPosToInt(local_20);
    CdIntToPos(iVar3 * 2 + 0x96,local_20);
    iVar3 = func_8004EA84(FRAME_ARR(char, 200, 0),local_28,local_20,(((u8 *)0x800128A0u))[iVar4],param_2);
    if (iVar3 == 0) {
      AdtPrintf(((char *)0x80012DA0u /* "playmusic fail %s  chan %d  id %d" */),FRAME_ARR(char, 200, 0),(u32)(u8)(((u8 *)0x800128A0u))[iVar4]
                   ,param_1);
    }
  }
  else {
    AdtPrintf(((char *)0x80012D80u /* "bad music no" */),param_1,in_a2,in_a3);
    func_8004EBE8();
  }
  return;
}

