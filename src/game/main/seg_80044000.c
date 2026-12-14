/* MAIN.EXE 0x80044000-0x80046000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x800441E0 */
/*CHECK 4 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 19 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800441E0(u32 *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[128] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  u32 uVar3;
  int bVar4;
  u32 *puVar5;
  int iVar6;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 extraout_var_00 = 0;  /* upper bytes of the return register */
  int iVar7;
  char cVar8;
  GsCOORDINATE2 *pGVar9;
  u32 *puVar10;
  u32 uVar11;
  u32 uVar12;
  u32 uVar13;
  u32 uVar14;
  int *piVar15;
  GsCOORDINATE2 *pGVar16;
  pGVar16 = (GsCOORDINATE2 *)P(param_1[1]);
  if (*(char *)P(param_1 + 0x15) == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else {
    func_8003CF90((int)param_1,param_1 + 8);
    if (*(char *)P((int)param_1 + 0x2a) == '\x01') {
      if ((u32)(param_1[3]) != (u32)(0x0)) {
        *(u8 *)P(param_1 + 0x15) = 0xff;
        PSX_CALL(int, (), (param_1[3]))(param_1);
        func_80019BAC(param_1[4]);
        if (*(u8 *)P(param_1 + 0x15) != 0) {
          AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                       (u32)*(u8 *)P(param_1 + 0x15),param_4);
        }
        *param_1 = 0;
        param_1[3] = 0;
      }
    }
    else {
      Coord_ApplyRotation((u32 *)P(param_1[4]));
      puVar5 = (u32 *)P(param_1[4]);
      puVar10 = puVar5 + 0x14;
      pGVar9 = pGVar16;
      do {
        uVar12 = puVar5[1];
        uVar13 = puVar5[2];
        uVar14 = puVar5[3];
        pGVar9->flg = *puVar5;
        *(u32 *)P((pGVar9->coord).m[0]) = uVar12;
        *(u32 *)P((pGVar9->coord).m[0] + 2) = uVar13;
        *(u32 *)P((pGVar9->coord).m[1] + 1) = uVar14;
        puVar5 = puVar5 + 4;
        pGVar9 = (GsCOORDINATE2 *)P((pGVar9->coord).m + 2);
      } while (puVar5 != puVar10);
      func_80017218(pGVar16);
      memset((void *)P(&FRAME(u32, 16)),'\0',0x10);
      iVar6 = rand();
      FRAME(u32, 16) = (u32)(*(int *)P(param_1[4] + 0x18) + -0x19 + iVar6 % 0x32);
      iVar6 = rand();
      FRAME(u32, 20) = (u32)(*(int *)P(param_1[4] + 0x1c) + -0x19 + iVar6 % 0x32);
      iVar6 = rand();
      FRAME(int, 24) = *(int *)P(param_1[4] + 0x20) + -0x19 + iVar6 % 0x32;
      FRAME(u32, 0) = FRAME(u32, 16);
      FRAME(u32, 4) = FRAME(u32, 20);
      FRAME(int, 8) = FRAME(int, 24);
      FRAME(s32, 12) = FRAME(u32, 28);
      psx_usw((u8 *)P(&FRAME(u32, 16)), (*(u32 *)0x800957A8u));
      FRAME(u32, 16) = (u32)(*(u32 *)0x800957A8u);
      psx_usw((u8 *)P(&FRAME(u32, 20)), (*(u32 *)0x800957ACu));
      FRAME(u32, 20) = (u32)(*(u32 *)0x800957ACu);
      iVar6 = rand();
      uVar11 = 0xffff00;
      func_800389AC((u32 *)P(&FRAME(u32, 0)),A(&FRAME(u32, 16)),(char)iVar6 + (char)(iVar6 / 0x14) * -0x14,
                   0xffff00);
      cVar8 = *(char *)P(param_1 + 0xb) + -1;
      *(char *)P(param_1 + 0xb) = cVar8;
      bVar2 = *(u8 *)P(param_1 + 0x15);
      if (bVar2 == 1) {
        psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x80095790u));
        FRAME(u32, 0) = (u32)(*(u32 *)0x80095790u);
        psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x80095794u));
        FRAME(u32, 4) = (u32)(*(u32 *)0x80095794u);
        memset((u8 *)P(&FRAME(int, 24)),'\0',0x10);
        FRAME(int, 8) = *(int *)P(param_1[4] + 0x18);
        FRAME(s32, 12) = *(u32 *)P(param_1[4] + 0x1c);
        FRAME(u32, 16) = *(u32 *)P(param_1[4] + 0x20);
        FRAME(u32, 20) = (u32)FRAME(s32, 36);
        FRAME(int, 24) = FRAME(int, 8);
        FRAME(u32, 28) = FRAME(s32, 12);
        FRAME(u32, 32) = (u32)FRAME(u32, 16);
        func_80035D84(&FRAME(int, 8),(u16 *)P(&FRAME(u32, 0)));
        FRAME(u32, 0) = (u32)0x78004b;
        (*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 0)) = 0x4b;
        func_80036038(&FRAME(int, 8),(u16 *)P(&FRAME(u32, 0)),8);
        FRAME(u32, 0) = (u32)0xff380000;
        FRAME(u32, 4) = (u32)((u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 2)) << 0x10);
        func_80032D10(&FRAME(int, 8),(short *)P(&FRAME(u32, 0)),0x14,6);
        func_8004ED58(&FRAME(int, 8),0x25);
        func_80019BAC(param_1[4]);
        iVar6 = func_80019A74(param_1[4]);
        iVar6 = (int)(short)iVar6;
        (((u16 *)0x800B9D74u))[iVar6 * 0x3c] = 0;
        (((u16 *)0x800B9D78u))[iVar6 * 0x3c] = 0;
        (((u16 *)0x800B9D76u))[iVar6 * 0x3c] = 0;
        (((u16 *)0x800B9D80u))[iVar6 * 0x3c] = 0x5dc;
        (((u16 *)0x800B9D7Eu))[iVar6 * 0x3c] = 0x5dc;
        (((u16 *)0x800B9D7Cu))[iVar6 * 0x3c] = 0x5dc;
        (((u32 *)0x800B9D84u))[iVar6 * 0x1e] = 1;
        *(u16 *)P(((u8 *)0x800B9D82u) + iVar6 * 0x78) = 1;
        *(u16 *)P(param_1 + 7) = 0x5dc;
        *(u16 *)P((int)param_1 + 0x1e) = 0;
        param_1[5] = 1;
        param_1[6] = 0;
        *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
        *(u8 *)P(param_1 + 0xb) = 3;
        func_8002EEBC();
      }
      else if (bVar2 < 2) {
        if (bVar2 == 0) {
          if (cVar8 == '\0') {
            iVar6 = rand();
            if (iVar6 % 10 < 2) {
              memset((u8 *)P(&FRAME(u32, 32)),'\0',0x14);
              FRAME(u32, 0) = (u32)param_1[2];
              FRAME(u32, 4) = (u32)(pGVar16->coord).t[0];
              FRAME(int, 8) = (pGVar16->coord).t[1];
              FRAME(s32, 12) = (pGVar16->coord).t[2];
              FRAME(u32, 16) = (u32)FRAME(u32, 48);
              FRAME(u32, 32) = (u32)FRAME(u32, 0);
              FRAME(s32, 36) = (s32)FRAME(u32, 4);
              FRAME(s32, 40) = FRAME(int, 8);
              FRAME(s32, 44) = FRAME(s32, 12);
              if ((u32)(param_1[3]) != (u32)(0x0)) {
                *(u8 *)P(param_1 + 0x15) = 0xff;
                PSX_CALL(int, (), (param_1[3]))(param_1);
                func_80019BAC(param_1[4]);
                if (*(u8 *)P(param_1 + 0x15) != 0) {
                  AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                               (u32)*(u8 *)P(param_1 + 0x15),uVar11);
                }
                *param_1 = 0;
                param_1[3] = 0;
              }
              FRAME_ARR(u32, 3, 56)[0] = (u32)FRAME(u32, 0);
              FRAME_ARR(u32, 3, 56)[1] = 1;
              FRAME_ARR(u32, 3, 56)[2] = (u32)FRAME(u32, 4);
              FRAME(int, 68) = FRAME(int, 8);
              FRAME(u32, 80) = 0;
              FRAME(u32, 84) = 0;
              FRAME(u32, 88) = 0;
              FRAME(int, 72) = FRAME(s32, 12);
              FRAME(int, 68) = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),A(&FRAME(u32, 4)),FRAME(int, 8),FRAME(s32, 12),0);
              func_8003DE34(FRAME_ARR(u32, 3, 56));
              func_80033024((int *)P(&FRAME(u32, 4)),0,0xff9c,0,10);
              return;
            }
          }
          else {
            if (cVar8 == -0x74) {
              func_80019BAC(param_1[4]);
              iVar6 = func_80019A74(param_1[4]);
              iVar6 = (int)(short)iVar6;
              (((u16 *)0x800B9D74u))[iVar6 * 0x3c] = 0;
              (((u16 *)0x800B9D78u))[iVar6 * 0x3c] = 0;
              (((u16 *)0x800B9D76u))[iVar6 * 0x3c] = 0;
              (((u16 *)0x800B9D80u))[iVar6 * 0x3c] = 500;
              (((u16 *)0x800B9D7Eu))[iVar6 * 0x3c] = 500;
              (((u16 *)0x800B9D7Cu))[iVar6 * 0x3c] = 500;
              (((u32 *)0x800B9D84u))[iVar6 * 0x1e] = 1;
              *(u16 *)P(((u8 *)0x800B9D82u) + iVar6 * 0x78) = 8;
              *(u16 *)P(param_1 + 7) = 500;
              *(u16 *)P((int)param_1 + 0x1e) = 0;
              param_1[5] = 8;
              param_1[6] = 0;
            }
            if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
              iVar6 = -1;
            }
            else {
              iVar6 = func_80019FE8(param_1[4],0xffff);
              iVar6 = (int)(short)iVar6;
            }
            if (iVar6 == -1) {
              return;
            }
            bVar4 = func_80028E10((((u32 *)0x800B9D84u))[iVar6 * 0x1e]);
            if ((CONCAT31(extraout_var,bVar4) == 0) &&
               (*(short *)P(((u8 *)0x800B9D82u) + iVar6 * 0x78) != 1)) {
              return;
            }
          }
          *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
        }
      }
      else if (bVar2 == 2) {
        if ((cVar8 == '\0') && ((u32)(param_1[3]) != (u32)(0x0))) {
          *(u8 *)P(param_1 + 0x15) = 0xff;
          PSX_CALL(int, (), (param_1[3]))(param_1);
          func_80019BAC(param_1[4]);
          if (*(u8 *)P(param_1 + 0x15) != 0) {
            AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],
                         (u32)*(u8 *)P(param_1 + 0x15),uVar11);
          }
          *param_1 = 0;
          param_1[3] = 0;
        }
        if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
          iVar6 = -1;
        }
        else {
          iVar6 = func_80019FE8(param_1[4],0xffff);
          iVar6 = (int)(short)iVar6;
        }
        if (iVar6 != -1) {
          iVar6 = (((u32 *)0x800B9D84u))[iVar6 * 0x1e];
          bVar4 = func_80028E10(iVar6);
          if (CONCAT31(extraout_var_00,bVar4) != 0) {
            piVar15 = ((int *)P(*(u32 *)P(*(int *)P(iVar6 + 0x58) + 0x68)));
            if (0 < *(short *)P(*(int *)P(iVar6 + 0x58) + 100)) {
              iVar7 = rand();
              iVar6 = (int)*(short *)P(*(int *)P(iVar6 + 0x58) + 100);
              if (iVar6 == 0) {
                trap(0x1c00);
              }
              if ((iVar6 == -1) && (iVar7 == -0x80000000)) {
                trap(0x1800);
              }
              piVar15 = piVar15 + iVar7 % iVar6;
            }
            iVar7 = *piVar15;
            memset((void *)P(&FRAME(u32, 16)),'\0',0x10);
            iVar6 = rand();
            FRAME(u32, 16) = (u32)(iVar6 % 200 - 100);
            iVar6 = rand();
            FRAME(u32, 20) = (u32)(iVar6 % 200 + -100);
            iVar6 = rand();
            FRAME(int, 8) = iVar6 % 200 + -100;
            FRAME(u32, 0) = FRAME(u32, 16);
            FRAME(u32, 4) = FRAME(u32, 20);
            FRAME(s32, 12) = FRAME(u32, 28);
            FRAME(int, 24) = FRAME(int, 8);
            func_800386F0((int *)P(&FRAME(u32, 0)),0x3000,0x78,iVar7);
          }
        }
      }
    }
  }
  return;
}

/* PS1 0x80044AFC */
int func_80044AFC(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 uVar6;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar7;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar7 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80044bc8;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar7);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *puVar7 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_80044bc8:
  if (puVar7 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar7 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_800441E0;
    (((u8 *)0x800BD85Cu))[iVar3] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar5;
    *(u32 *)P(iVar4 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    iVar4 = (((u32 *)0x800BD810u))[iVar1 * 0x16];
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    *(u32 *)P(iVar3 + -0x7ff427f4) = (((u32 *)0x8008C700u))[iVar4];
    uVar5 = param_1[7];
    uVar6 = param_1[8];
    *(short *)P(iVar3 + -0x7ff427d4) = (short)param_1[6];
    *(short *)P(iVar3 + -0x7ff427d2) = (short)uVar5;
    *(short *)P(iVar3 + -0x7ff427d0) = (short)uVar6;
    *(u32 *)P(iVar3 + -0x7ff427d8) = 0;
    *(u8 *)P(iVar3 + -0x7ff427ce) = 0;
    *(u8 *)P(iVar3 + -0x7ff427cc) = 0x96;
  }
  return puVar7 != (u32 *)P(0x0);
}

/* PS1 0x80044CA8 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 11 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80044CA8(int *param_1,u32 param_2,u32 param_3,int param_4)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u8 uVar3;
  u8 bVar4;
  int bVar5;
  u32 *puVar6;
  int iVar7;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 pcVar8;   /* code address */
  u32 *puVar9;
  GsCOORDINATE2 *pGVar10;
  short *psVar11;
  u32 *puVar12;
  u32 uVar13;
  u32 uVar14;
  u32 uVar15;
  u16 *puVar16;
  GsCOORDINATE2 *pGVar17;
  pGVar17 = (GsCOORDINATE2 *)P(param_1[1]);
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar4 = *(u8 *)P(param_1 + 0x15);
  if (bVar4 == 1) {
    psVar11 = ((short *)P(*(u32 *)P(*param_1 + 0x5c)));
    if (*psVar11 == 0xf02) {
      if (psVar11[1] == 3) {
        puVar6 = (u32 *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P(*param_1 + 0x58) + 0x68) + 0x38)))
                              ,0,0,0));
        *(u8 *)P(param_1 + 10) = 0;
        *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
        *(u32 *)P(param_1[4] + 0x18) = *puVar6;
        *(u32 *)P(param_1[4] + 0x1c) = puVar6[1];
        *(u32 *)P(param_1[4] + 0x20) = puVar6[2];
        func_80019BAC(param_1[4]);
        iVar7 = func_80019A74(param_1[4]);
        iVar7 = (int)(short)iVar7;
        (((u16 *)0x800B9D74u))[iVar7 * 0x3c] = 0;
        (((u16 *)0x800B9D78u))[iVar7 * 0x3c] = 0;
        (((u16 *)0x800B9D76u))[iVar7 * 0x3c] = 0;
        (((u16 *)0x800B9D80u))[iVar7 * 0x3c] = 1000;
        (((u16 *)0x800B9D7Eu))[iVar7 * 0x3c] = 1000;
        (((u16 *)0x800B9D7Cu))[iVar7 * 0x3c] = 1000;
        (((u32 *)0x800B9D84u))[iVar7 * 0x1e] = 1;
        *(u16 *)P(((u8 *)0x800B9D82u) + iVar7 * 0x78) = 8;
        *(u16 *)P(param_1 + 7) = 1000;
        *(u16 *)P((int)param_1 + 0x1e) = 0;
        param_1[5] = 8;
        param_1[6] = 0;
        return;
      }
      return;
    }
LAB_80045278:
    pcVar8 = (u32)(param_1[3]);
    if (pcVar8 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
LAB_80045290:
    PSX_CALL(int, (), pcVar8)(param_1);
    func_80019BAC(param_1[4]);
    if (*(u8 *)P(param_1 + 0x15) != 0) {
      AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15),
                   param_4);
    }
    *param_1 = 0;
    param_1[3] = 0;
  }
  else {
    if (bVar4 < 2) {
      if (bVar4 == 0) {
        func_80026A3C(*param_1,0xf02,1);
        func_8004ED58((int *)P(*(int *)P(*param_1 + 0x58) + 0x18),0x26);
        *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
        return;
      }
    }
    else if (bVar4 == 2) {
      iVar7 = rsin((u32)*(u8 *)P(param_1 + 10) * 0x88);
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0x3f;
      }
      *(int *)P(param_1[4] + 0x18) = *(int *)P(param_1[4] + 0x18) + (int)(short)param_1[8];
      *(int *)P(param_1[4] + 0x1c) =
           *(int *)P(param_1[4] + 0x1c) + (int)*(short *)P((int)param_1 + 0x22);
      *(int *)P(param_1[4] + 0x20) = *(int *)P(param_1[4] + 0x20) + (int)(short)param_1[9];
      iVar7 = (iVar7 >> 6) + 0x80;
      uVar3 = (u8)iVar7;
      *(u8 *)P(pGVar17[1].workm.m[1] + 1) = uVar3;
      *(u8 *)P((int)pGVar17[1].workm.m[1] + 3) = uVar3;
      *(u8 *)P(pGVar17[1].workm.m[1] + 2) = uVar3;
      bVar4 = *(u8 *)P(param_1 + 10);
      *(int *)P(pGVar17[1].coord.m[2] + 2) = iVar7 * 2 + 0x4000;
      pGVar17[1].workm.t[0] = (u32)bVar4 * 0x2d000;
      func_80033BE4((int *)P(param_1[4] + 0x18),300,10,2,10,0x6e6e6e);
      bVar4 = (char)param_1[10] + 1;
      *(u8 *)P(param_1 + 10) = bVar4;
      if (100 < bVar4) {
        *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
      }
      if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
        iVar7 = -1;
      }
      else {
        iVar7 = func_80019FE8(param_1[4],0xffff);
        iVar7 = (int)(short)iVar7;
      }
      if (iVar7 != -1) {
        puVar16 = (u16 *)P((((u32 *)0x800B9D84u))[iVar7 * 0x1e]);
        bVar5 = func_80028E10((int)puVar16);
        if ((CONCAT31(extraout_var,bVar5) != 0) && (puVar16 != (u16 *)P(*param_1))) {
          if (0 < *(short *)P(*(int *)P(puVar16 + 0x2c) + 100)) {
            rand();
          }
          memset((void *)P(&FRAME(u32, 0)),'\0',0x10);
          iVar7 = rand();
          FRAME(u32, 0) = (u32)(iVar7 % 200 + -100);
          iVar7 = rand();
          FRAME(u32, 4) = (u32)(iVar7 % 200 + -100);
          iVar7 = rand();
          FRAME(int, 8) = iVar7 % 200 + -100;
          func_8004ED58((int *)P(param_1[4] + 0x18),0x23);
          psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x800957B0u));
          FRAME(u32, 0) = (u32)(*(u32 *)0x800957B0u);
          psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x800957B4u));
          FRAME(u32, 4) = (u32)(*(u32 *)0x800957B4u);
          memset((u8 *)P(&FRAME(int, 32)),'\0',0x10);
          FRAME(int, 16) = *(int *)P(*(int *)P(puVar16 + 0x2c) + 0x18);
          FRAME(u32, 20) = *(u32 *)P(*(int *)P(puVar16 + 0x2c) + 0x1c);
          FRAME(u32, 24) = *(u32 *)P(*(int *)P(puVar16 + 0x2c) + 0x20);
          FRAME(u32, 28) = FRAME(u32, 44);
          param_4 = 0x1e;
          FRAME(int, 32) = FRAME(int, 16);
          FRAME(u32, 36) = FRAME(u32, 20);
          FRAME(u32, 40) = FRAME(u32, 24);
          func_80032D10(&FRAME(int, 16),(short *)P(&FRAME(u32, 0)),10,0x1e);
          if ((0 < (short)puVar16[4]) && (*((short *)P(*(u32 *)P(puVar16 + 0x2e))) != 0x100)) {
            if (((*puVar16 & 0xf0) != 0x80) && (puVar16[4] != 0xffff)) {
              func_8002A31C((int)puVar16,0);
              func_80026A3C((int)puVar16,0x80f,1);
              *(u32 *)P(puVar16 + 0x30) = A(ADDR_func_8002F024);
              puVar16[2] = puVar16[2] & 0xfffc;
            }
            func_80026A3C((int)puVar16,0x100,1);
            func_8004EFE4((int)puVar16,6);
          }
          pcVar8 = (u32)(param_1[3]);
          if (pcVar8 == (u32)(0x0)) {
            return;
          }
          *(u8 *)P(param_1 + 0x15) = 0xff;
          goto LAB_80045290;
        }
      }
      iVar7 = param_1[4];
      param_4 = *(int *)P(iVar7 + 0x20);
      iVar7 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*(int *)P(iVar7 + 0x18),*(int *)P(iVar7 + 0x1c),param_4,0);
      if (iVar7 == -0x80000000) {
        pcVar8 = (u32)(param_1[3]);
        if (pcVar8 == (u32)(0x0)) {
          return;
        }
        *(u8 *)P(param_1 + 0x15) = 0xff;
        goto LAB_80045290;
      }
    }
    else if (bVar4 == 3) goto LAB_80045278;
    Coord_ApplyRotation((u32 *)P(param_1[4]));
    puVar9 = (u32 *)P(param_1[4]);
    puVar12 = puVar9 + 0x14;
    pGVar10 = pGVar17;
    do {
      uVar14 = puVar9[1];
      uVar15 = puVar9[2];
      uVar13 = puVar9[3];
      pGVar10->flg = *puVar9;
      *(u32 *)P((pGVar10->coord).m[0]) = uVar14;
      *(u32 *)P((pGVar10->coord).m[0] + 2) = uVar15;
      *(u32 *)P((pGVar10->coord).m[1] + 1) = uVar13;
      puVar9 = puVar9 + 4;
      pGVar10 = (GsCOORDINATE2 *)P((pGVar10->coord).m + 2);
    } while (puVar9 != puVar12);
    func_80017218(pGVar17);
  }
  return;
}

/* PS1 0x80045340 */
int func_80045340(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar6;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar6 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_8004540c;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar6);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *puVar6 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_8004540c:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_80044CA8;
    (((u8 *)0x800BD85Cu))[iVar3] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar5;
    *(u32 *)P(iVar4 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    uVar5 = (*(u32 *)0x80095718u);
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    *(u32 *)P(iVar3 + -0x7ff427f4) = uVar5;
    *(u16 *)P(iVar3 + -0x7ff427d8) = *(u16 *)P(param_1 + 6);
    *(u16 *)P(iVar3 + -0x7ff427d6) = *(u16 *)P(param_1 + 7);
    *(u16 *)P(iVar3 + -0x7ff427d4) = *(u16 *)P(param_1 + 8);
  }
  return puVar6 != (u32 *)P(0x0);
}

/* PS1 0x800454D0 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800454D0(int *param_1)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  int iVar2;
  u32 uVar3;
  int *piVar4;
  bVar1 = *(u8 *)P(param_1 + 0x15);
  piVar4 = param_1 + 8;
  if (bVar1 == 0xff) {
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else {
    if (bVar1 == 1) {
      func_8003C36C(*param_1,(short *)P(param_1 + 0xc),piVar4,&FRAME(int, 0));
      *(int *)P(param_1[4] + 0x18) = FRAME(int, 0);
      *(u32 *)P(param_1[4] + 0x1c) = FRAME(u32, 4);
      *(u32 *)P(param_1[4] + 0x20) = FRAME(u32, 8);
      func_80019BAC(param_1[4]);
      iVar2 = func_80019A74(param_1[4]);
      iVar2 = (int)(short)iVar2;
      (((u16 *)0x800B9D74u))[iVar2 * 0x3c] = 0;
      (((u16 *)0x800B9D78u))[iVar2 * 0x3c] = 0;
      (((u16 *)0x800B9D76u))[iVar2 * 0x3c] = 0;
      (((u16 *)0x800B9D80u))[iVar2 * 0x3c] = 100;
      (((u16 *)0x800B9D7Eu))[iVar2 * 0x3c] = 100;
      (((u16 *)0x800B9D7Cu))[iVar2 * 0x3c] = 100;
      (((u32 *)0x800B9D84u))[iVar2 * 0x1e] = 1;
      *(u16 *)P(((u8 *)0x800B9D82u) + iVar2 * 0x78) = 1;
      *(u16 *)P(param_1 + 7) = 100;
      *(u16 *)P((int)param_1 + 0x1e) = 0;
      param_1[5] = 1;
      param_1[6] = 0;
      *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
    }
    else if (bVar1 < 2) {
      if (bVar1 == 0) {
        *(u8 *)P(param_1 + 0xe) = 0xf;
        *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
        if (*param_1 == (*(int *)0x80088044u)) {
          func_8004ED58((int *)P(0x0),0x39);
        }
      }
    }
    else if ((bVar1 == 2) && ((*(u32 *)0x80095358u) == ((int)(*(u32 *)0x80095358u) / 3) * 3)) {
      *(u8 *)P(param_1 + 0x15) = 1;
    }
    uVar3 = 100;
    func_800385EC(piVar4,(int *)P(param_1[4] + 0x18),100,100,200);
    if (((*(u32 *)0x80095358u) & 3) == 0) {
      uVar3 = 10;
      func_80033BE4((int *)P(param_1[4] + 0x18),200,0x14,10,0x14,0xffff78);
      func_80033868(piVar4,0x4000,1);
    }
    iVar2 = param_1[0xe];
    *(char *)P(param_1 + 0xe) = (char)iVar2 + -1;
    if (((char)iVar2 == '\0') && ((u32)(param_1[3]) != (u32)(0x0))) {
      *(u8 *)P(param_1 + 0x15) = 0xff;
      PSX_CALL(int, (), (param_1[3]))(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,uVar3);
      }
      *param_1 = 0;
      param_1[3] = 0;
    }
  }
  return;
}

/* PS1 0x80045758 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80045758(u32 *param_1)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 *puVar6;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar6 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    iVar4 = iVar4 + 1;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80045828;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar6);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *puVar6 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_80045828:
  if (puVar6 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar6 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_800454D0;
    (((u8 *)0x800BD85Cu))[iVar3] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar5;
    *(u32 *)P(iVar4 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    iVar4 = (((u32 *)0x800BD810u))[iVar1 * 0x16];
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    *(u32 *)P(iVar3 + -0x7ff427f4) = (((u32 *)0x8008C700u))[iVar4];
    *(u32 *)P(iVar3 + -0x7ff427d8) = param_1[2];
    *(u32 *)P(iVar3 + -0x7ff427d4) = param_1[3];
    *(u32 *)P(iVar3 + -0x7ff427d0) = param_1[4];
    func_80038DB0(param_1 + 2,param_1 + 6,(s32 *)P(FRAME_ARR(u16, 2, 0)),(s32 *)P(FRAME_ARR(u16, 2, 4)));
    *(u16 *)P(iVar3 + -0x7ff427c4) = 0;
    *(u16 *)P(iVar3 + -0x7ff427c8) = FRAME_ARR(u16, 2, 0)[0];
    *(u16 *)P(iVar3 + -0x7ff427c6) = FRAME_ARR(u16, 2, 4)[0];
  }
  return puVar6 != (u32 *)P(0x0);
}

/* PS1 0x80045928 */
/*CHECK 4 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 7 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80045928(int *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  u32 uVar3;
  int iVar4;
  int iVar5;
  u16 uVar6;
  if ((char)param_1[0x15] == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar2 = *(u8 *)P(param_1 + 0x15);
  if (bVar2 == 1) {
    func_80038DB0((int *)P(param_1[4] + 0x18),param_1 + 8,&FRAME(s32, 32),&FRAME(s32, 36));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 0)) + 4)) = (u32)(u16)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 0)) + 6)) << 0x10;
    iVar4 = func_8003C36C(*param_1,(short *)P(FRAME_ARR(u8, 8, 0)),(int *)P(param_1[4] + 0x18),&FRAME(int, 8));
    *(int *)P(param_1[4] + 0x18) = FRAME(int, 8);
    *(u32 *)P(param_1[4] + 0x1c) = FRAME(u32, 12);
    *(u32 *)P(param_1[4] + 0x20) = FRAME(u32, 16);
    func_80019BAC(param_1[4]);
    iVar5 = func_80019A74(param_1[4]);
    iVar5 = (int)(short)iVar5;
    (((u16 *)0x800B9D74u))[iVar5 * 0x3c] = 0;
    (((u16 *)0x800B9D78u))[iVar5 * 0x3c] = 0;
    (((u16 *)0x800B9D76u))[iVar5 * 0x3c] = 0;
    (((u16 *)0x800B9D80u))[iVar5 * 0x3c] = 100;
    (((u16 *)0x800B9D7Eu))[iVar5 * 0x3c] = 100;
    (((u16 *)0x800B9D7Cu))[iVar5 * 0x3c] = 100;
    (((u32 *)0x800B9D84u))[iVar5 * 0x1e] = 1;
    *(u16 *)P(((u8 *)0x800B9D82u) + iVar5 * 0x78) = 1;
    *(u16 *)P(param_1 + 7) = 100;
    *(u16 *)P((int)param_1 + 0x1e) = 0;
    param_1[5] = 1;
    param_1[6] = 0;
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), (*(u32 *)0x800957C0u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = (*(u32 *)0x800957C0u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4, (*(u32 *)0x800957C4u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 4)) = (*(u32 *)0x800957C4u);
    func_800390B8((SVECTOR *)P(FRAME_ARR(u8, 8, 24)),*(short *)P(*(int *)P(*param_1 + 0x58) + 0x50),
                 *(short *)P(*(int *)P(*param_1 + 0x58) + 0x52),0);
    if (iVar4 == 0) {
      func_80033868(&FRAME(int, 8),0x4000,0);
      func_80034914(&FRAME(int, 8),(u32 *)P(FRAME_ARR(u8, 8, 24)),100,0xf,10,0xffff00);
      uVar6 = 0x35;
    }
    else {
      func_80033868(&FRAME(int, 8),0x6000,0);
      func_80034914(&FRAME(int, 8),(u32 *)P(FRAME_ARR(u8, 8, 24)),100,0xf,10,0xff0000);
      uVar6 = 0x34;
    }
    func_8004ED58(&FRAME(int, 8),uVar6);
  }
  else {
    if (1 < bVar2) {
      if (bVar2 != 2) {
        return;
      }
      if ((u32)(param_1[3]) == (u32)(0x0)) {
        return;
      }
      *(u8 *)P(param_1 + 0x15) = 0xff;
      PSX_CALL(int, (), (param_1[3]))(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,param_4);
      }
      *param_1 = 0;
      param_1[3] = 0;
      return;
    }
    if (bVar2 != 0) {
      return;
    }
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 0)), (*(u32 *)0x800957B8u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 0)) + 0)) = (*(u32 *)0x800957B8u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 0)) + 4, (*(u32 *)0x800957BCu));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 0)) + 4)) = (*(u32 *)0x800957BCu);
    func_800390B8((SVECTOR *)P(FRAME_ARR(u8, 8, 0)),*(short *)P(*(int *)P(*param_1 + 0x58) + 0x50),
                 *(short *)P(*(int *)P(*param_1 + 0x58) + 0x52),0);
    func_80033868((int *)P(param_1[4] + 0x18),0x2000,0);
    func_80033BE4((int *)P(param_1[4] + 0x18),100,10,10,10,0x7f7f7f);
  }
  *(char *)P(param_1 + 0x15) = (char)param_1[0x15] + '\x01';
  return;
}

/* PS1 0x80045C54 */
void func_80045C54(u32 *param_1)
{
  int iVar1;
  u32 pcVar2;   /* code address */
  int iVar3;
  int iVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 uVar6;
  u32 uVar7;
  u32 *puVar8;
  iVar4 = 0;
  do {
    (*(int *)0x8009577Cu) = (*(int *)0x8009577Cu) + 1;
    if (0x1d < (*(int *)0x8009577Cu)) {
      (*(int *)0x8009577Cu) = 0;
    }
    iVar1 = (*(int *)0x8009577Cu);
    iVar3 = (*(int *)0x8009577Cu) * 0x58;
    puVar8 = ((u32 *)0x800BD808u) + (*(int *)0x8009577Cu) * 0x16;
    if ((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16] == 0) goto LAB_80045d1c;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x1d);
  pcVar2 = (u32)((((u32 *)0x800BD814u))[(*(int *)0x8009577Cu) * 0x16]);
  (((u8 *)0x800BD85Cu))[iVar3] = 0xff;
  PSX_CALL(int, (), pcVar2)(puVar8);
  func_80019BAC((((u32 *)0x800BD818u))[iVar1 * 0x16]);
  if ((u8)(((u8 *)0x800BD85Cu))[iVar3] != 0) {
    AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),(((u32 *)0x800BD810u))[iVar1 * 0x16],
                 (u32)(u8)(((u8 *)0x800BD85Cu))[iVar3],in_a3);
  }
  *puVar8 = 0;
  (((u32 *)0x800BD814u))[iVar1 * 0x16] = 0;
LAB_80045d1c:
  if (puVar8 != (u32 *)P(0x0)) {
    uVar5 = *param_1;
    *puVar8 = param_1[1];
    iVar4 = (((u32 *)0x800BD818u))[iVar1 * 0x16];
    (((u32 *)0x800BD814u))[iVar1 * 0x16] = ADDR_func_80045928;
    (((u8 *)0x800BD85Cu))[iVar3] = 0;
    (((u32 *)0x800BD810u))[iVar1 * 0x16] = uVar5;
    *(u32 *)P(iVar4 + 0x18) = param_1[2];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x1c) = param_1[3];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x20) = param_1[4];
    *(u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16] + 0x48) = 0;
    Coord_ApplyRotation((u32 *)P((((u32 *)0x800BD818u))[iVar1 * 0x16]));
    (((u16 *)0x800BD824u))[iVar1 * 0x2c] = 0;
    uVar5 = param_1[7];
    uVar6 = param_1[8];
    uVar7 = param_1[9];
    *(u32 *)P(iVar3 + -0x7ff427d8) = param_1[6];
    *(u32 *)P(iVar3 + -0x7ff427d4) = uVar5;
    *(u32 *)P(iVar3 + -0x7ff427d0) = uVar6;
    *(u32 *)P(iVar3 + -0x7ff427cc) = uVar7;
  }
  return;
}

/* PS1 0x80045DC0 */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80045DC0(u32 *param_1,u32 param_2,u32 param_3,int param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  short sVar2;
  char cVar3;
  int bVar4;
  int iVar5;
  int iVar6;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 pcVar7;   /* code address */
  u32 *puVar8;
  GsCOORDINATE2 *pGVar9;
  u32 *puVar10;
  u32 uVar11;
  u32 uVar12;
  u32 uVar13;
  int *piVar14;
  GsCOORDINATE2 *pGVar15;
  pGVar15 = (GsCOORDINATE2 *)P(param_1[1]);
  if (*(char *)P(param_1 + 0x15) == -1) {
    *(u8 *)P(param_1 + 0x15) = 0;
    return;
  }
  bVar1 = *(u8 *)P(param_1 + 0x15);
  if (bVar1 == 1) {
    iVar6 = (u32)*(u8 *)P(param_1 + 10) * (u32)*(u8 *)P(param_1 + 10);
    *(int *)P(param_1[4] + 0x18) =
         *(int *)P(param_1[4] + 0x18) + (*(short *)P(param_1 + 8) * iVar6) / 100;
    *(int *)P(param_1[4] + 0x1c) =
         *(int *)P(param_1[4] + 0x1c) + (*(short *)P((int)param_1 + 0x22) * iVar6) / 100;
    *(int *)P(param_1[4] + 0x20) =
         *(int *)P(param_1[4] + 0x20) + (*(short *)P(param_1 + 9) * iVar6) / 100;
    iVar5 = rand();
    cVar3 = ((char)iVar5 + (char)(iVar5 / 0x19) * -0x19 + -0x1a) -
            (char)(((u32)*(u8 *)P(param_1 + 10) * 0xe6) / 0x14);
    *(char *)P(pGVar15[1].workm.m[1] + 1) = cVar3;
    *(char *)P((int)pGVar15[1].workm.m[1] + 3) = cVar3;
    *(char *)P(pGVar15[1].workm.m[1] + 2) = cVar3;
    iVar5 = rand();
    sVar2 = pGVar15[1].workm.m[1][1];
    pGVar15[1].workm.t[0] = (iVar5 % 0x168) * 0x1000;
    *(u32 *)P(pGVar15[1].coord.m[2] + 2) = (u32)(iVar6 * 0x1000) / 0x32 + 0x1000;
    *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)))[1].workm.m[1] + 1) = (char)((int)(0xff - (u32)(u8)sVar2) / 3);
    *(char *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)))[1].workm.m[1] + 3) = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)))[1].workm.m[1][1];
    *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)))[1].workm.m[1] + 2) = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)))[1].workm.m[1][1];
    pGVar9 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)));
    ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)))[1].workm.t[0] = pGVar15[1].workm.t[0];
    *(u32 *)P(pGVar9[1].coord.m[2] + 2) = *(u32 *)P(pGVar15[1].coord.m[2] + 2);
    if (*(char *)P(param_1 + 10) == '\n') {
      func_80019BAC(param_1[4]);
      iVar6 = func_80019A74(param_1[4]);
      iVar6 = (int)(short)iVar6;
      (((u16 *)0x800B9D74u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D78u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D76u))[iVar6 * 0x3c] = 0;
      (((u16 *)0x800B9D80u))[iVar6 * 0x3c] = 500;
      (((u16 *)0x800B9D7Eu))[iVar6 * 0x3c] = 500;
      (((u16 *)0x800B9D7Cu))[iVar6 * 0x3c] = 500;
      (((u32 *)0x800B9D84u))[iVar6 * 0x1e] = 1;
      *(u16 *)P(((u8 *)0x800B9D82u) + iVar6 * 0x78) = 1;
      *(u16 *)P(param_1 + 7) = 500;
      *(u16 *)P((int)param_1 + 0x1e) = 0;
      param_1[5] = 1;
      param_1[6] = 0;
    }
    cVar3 = *(char *)P(param_1 + 10);
    *(u8 *)P(param_1 + 10) = cVar3 + 1U;
    if (0x14 < (u8)(cVar3 + 1U)) {
      *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
    }
    if (((int)*(short *)P(param_1[4] + 0x5a) & 0x8000U) == 0) {
      iVar6 = -1;
    }
    else {
      iVar6 = func_80019FE8(param_1[4],0xffff);
      iVar6 = (int)(short)iVar6;
    }
    if (iVar6 != -1) {
      iVar6 = (((u32 *)0x800B9D84u))[iVar6 * 0x1e];
      bVar4 = func_80028E10(iVar6);
      if (CONCAT31(extraout_var,bVar4) != 0) {
        piVar14 = ((int *)P(*(u32 *)P(*(int *)P(iVar6 + 0x58) + 0x68)));
        if (0 < *(short *)P(*(int *)P(iVar6 + 0x58) + 100)) {
          iVar5 = rand();
          iVar6 = (int)*(short *)P(*(int *)P(iVar6 + 0x58) + 100);
          if (iVar6 == 0) {
            trap(0x1c00);
          }
          if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
            trap(0x1800);
          }
          piVar14 = piVar14 + iVar5 % iVar6;
        }
        iVar5 = *piVar14;
        memset((u8 *)P(&FRAME(int, 16)),'\0',0x10);
        iVar6 = rand();
        FRAME(int, 16) = iVar6 % 200 + -100;
        iVar6 = rand();
        FRAME(int, 20) = iVar6 % 200 + -100;
        iVar6 = rand();
        FRAME(int, 8) = iVar6 % 200 + -100;
        FRAME(int, 0) = FRAME(int, 16);
        FRAME(int, 4) = FRAME(int, 20);
        FRAME(u32, 12) = FRAME(u32, 28);
        FRAME(int, 24) = FRAME(int, 8);
        func_800386F0(&FRAME(int, 0),0x3000,0x3c,iVar5);
      }
    }
    iVar6 = param_1[4];
    param_4 = *(int *)P(iVar6 + 0x20);
    iVar6 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*(int *)P(iVar6 + 0x18),*(int *)P(iVar6 + 0x1c),param_4,0);
    if (iVar6 == -0x80000000) {
      pcVar7 = (u32)(param_1[3]);
      if (pcVar7 == (u32)(0x0)) {
        return;
      }
      *(u8 *)P(param_1 + 0x15) = 0xff;
LAB_80046350:
      PSX_CALL(int, (), pcVar7)(param_1);
      func_80019BAC(param_1[4]);
      if (*(u8 *)P(param_1 + 0x15) != 0) {
        AdtPrintf(((char *)0x8001212Cu /* "item dispose fail   id %d  mode %d" */),param_1[2],(u32)*(u8 *)P(param_1 + 0x15)
                     ,param_4);
      }
      *param_1 = 0;
      param_1[3] = 0;
      return;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(u8 *)P(param_1 + 10) = 0;
      *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
      return;
    }
  }
  else if (bVar1 == 2) {
    pcVar7 = (u32)(param_1[3]);
    if (pcVar7 == (u32)(0x0)) {
      return;
    }
    *(u8 *)P(param_1 + 0x15) = 0xff;
    goto LAB_80046350;
  }
  Coord_ApplyRotation((u32 *)P(param_1[4]));
  puVar8 = (u32 *)P(param_1[4]);
  puVar10 = puVar8 + 0x14;
  pGVar9 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u)));
  do {
    uVar12 = puVar8[1];
    uVar13 = puVar8[2];
    uVar11 = puVar8[3];
    pGVar9->flg = *puVar8;
    *(u32 *)P((pGVar9->coord).m[0]) = uVar12;
    *(u32 *)P((pGVar9->coord).m[0] + 2) = uVar13;
    *(u32 *)P((pGVar9->coord).m[1] + 1) = uVar11;
    puVar8 = puVar8 + 4;
    pGVar9 = (GsCOORDINATE2 *)P((pGVar9->coord).m + 2);
  } while (puVar8 != puVar10);
  func_80017218(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095BB8u))));
  puVar10 = (u32 *)P(param_1[4]);
  puVar8 = puVar10 + 0x14;
  pGVar9 = pGVar15;
  do {
    uVar12 = puVar10[1];
    uVar13 = puVar10[2];
    uVar11 = puVar10[3];
    pGVar9->flg = *puVar10;
    *(u32 *)P((pGVar9->coord).m[0]) = uVar12;
    *(u32 *)P((pGVar9->coord).m[0] + 2) = uVar13;
    *(u32 *)P((pGVar9->coord).m[1] + 1) = uVar11;
    puVar10 = puVar10 + 4;
    pGVar9 = (GsCOORDINATE2 *)P((pGVar9->coord).m + 2);
  } while (puVar10 != puVar8);
  func_80017218(pGVar15);
  return;
}

