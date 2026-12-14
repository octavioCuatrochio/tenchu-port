/* MAIN.EXE 0x8003A000-0x8003C000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8003A178 */
/*CHECK 18 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_8003A178(short *param_1)
{
  u8 __frame[384] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short *psVar1;
  u16 *puVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  short sVar7;
  u16 uVar8;
  short *psVar9;
  int iVar10;
  u32 uVar11;
  u32 uVar12;
  int iVar13;
  u16 *puVar14;
  u32 uVar15;
  u32 uVar16;
  int *piVar17;
  int iVar18;
  int in_a3 = 0;  /*CHECK register input*/
  int iVar19;
  u32 uVar20;
  GsCOORDINATE2 *pGVar21;
  int iVar22;
  int iVar23;
  u32 *local_40;
  short *local_3c;
  FRAME(int, 316) = 0;
  local_3c = param_1;
  if (param_1 == (short *)P(0x0)) {
    Fatal("func_8003A178");
  }
  memset(((u8 *)0x8008BD30u),'\0',0x800);
  iVar22 = 0;
  FRAME(u32, 328) = func_800164B0((int)param_1);
  iVar23 = 0;
  FRAME(u32, 328) = FRAME(u32, 328) >> 5;
  if (FRAME(u32, 328) != 0) {
    psVar9 = param_1;
    do {
      if (*psVar9 == 2) {
        iVar22 = iVar22 + 1;
      }
      iVar23 = iVar23 + 1;
      psVar9 = psVar9 + 0x10;
    } while (iVar23 < (int)FRAME(u32, 328));
  }
  func_8001A158((*(int *)0x8009538Cu));
  (*(int *)0x8009538Cu) = 0;
  func_8004C8A0();
  func_80049900();
  iVar23 = (*(int *)0x80095720u);
  if ((*(int *)0x80095720u) != 0) {
    iVar19 = 0;
    if (0 < *(short *)P((*(int *)0x80095720u) + 0x5c)) {
      do {
        iVar10 = iVar19 * 4;
        iVar19 = iVar19 + 1;
        func_80017D48(*(int *)P(iVar10 + *(int *)P(iVar23 + 0x60)));
      } while (iVar19 < *(short *)P(iVar23 + 0x5c));
    }
    Mem_Free(P(*(int *)P(iVar23 + 0x60)));
    Mem_Free(P(*(int *)P(iVar23 + 100)));
    Mem_Free(P(iVar23));
  }
  iVar23 = (*(int *)0x80095724u);
  if ((*(int *)0x80095724u) != 0) {
    iVar19 = 0;
    if (0 < *(short *)P((*(int *)0x80095724u) + 0x5c)) {
      do {
        iVar10 = iVar19 * 4;
        iVar19 = iVar19 + 1;
        func_80017D48(*(int *)P(iVar10 + *(int *)P(iVar23 + 0x60)));
      } while (iVar19 < *(short *)P(iVar23 + 0x5c));
    }
    Mem_Free(P(*(int *)P(iVar23 + 0x60)));
    Mem_Free(P(*(int *)P(iVar23 + 100)));
    Mem_Free(P(iVar23));
  }
  iVar23 = func_800189C4(((u8 *)P(P(*(u32 *)0x8009537Cu))),((char *)0x80095728u));
  func_80017F08(iVar23);
  iVar23 = func_800189C4(((char *)0x80012054u /* "K:\\WORK\\CDIMAGE\\IMAGE\\" */) /*CHECK 4 copies*/,((char *)0x8001206Cu /* "COMMON.TPD" */));
  func_80017F08(iVar23);
  local_40 = Mem_Alloc(0x6b800);
  iVar23 = func_800189C4(((u8 *)P(P(*(u32 *)0x8009537Cu))),((char *)0x80012078u /* "OBJECTS.MAD" */));
  (*(int *)0x80095724u) = func_80039D9C(iVar23,(GsCOORDINATE2 *)P((u8 *)0x80095BF8u));
  if (0 < (*(int *)0x8008BD2Cu)) {
    iVar23 = 0;
    if (0 < (*(int *)0x8008BD28u)) {
      iVar19 = 0;
      do {
        uVar12 = *(u32 *)P(iVar19 + (int)((u32 *)P(P(*(u32 *)0x8008BD24u))) + 4);
        if ((uVar12 & 0xff000000) == 0x80000000) {
          func_80017D48(uVar12);
        }
        iVar23 = iVar23 + 1;
        iVar19 = iVar19 + 0xc;
      } while (iVar23 < (*(int *)0x8008BD28u));
    }
    Mem_Free(P((int)((u32 *)P(P(*(u32 *)0x8008BD24u)))));
  }
  (*(int *)0x8008BD2Cu) = iVar22 + 500;
  *(u32 *)0x8008BD24u /*=A()*/ = Mem_Alloc((iVar22 + 500) * 0xc);
  iVar22 = 0;
  (*(int *)0x8008BD28u) = 0;
  psVar9 = local_3c;
LAB_8003a440:
  if ((int)FRAME(u32, 328) <= iVar22) {
    sprintf(FRAME_ARR(char, 256, 0),((char *)0x80095740u));
    iVar23 = 0;
    Mem_Free(P((int)local_40));
    iVar22 = 0;
    local_40 = (u32 *)P(func_800189C4(((u8 *)P(P(*(u32 *)0x8009537Cu))),FRAME_ARR(char, 256, 0)));
    FRAME(int, 332) = (int)local_40 + 8;
    (*(int *)0x80095720u) = func_80039D9C((int)local_40,(GsCOORDINATE2 *)P((u8 *)0x80095BF8u));
    while( true ) {
      iVar19 = (*(int *)0x80095720u);
      if (*(short *)P((*(int *)0x80095720u) + 0x5c) <= iVar23) break;
      iVar10 = *(int *)P(iVar22 + *(int *)P((*(int *)0x80095720u) + 0x60));
      sVar7 = *(short *)P(iVar23 * 0x10 + FRAME(int, 332));
      *(int *)P(iVar10 + 0x18) = *(int *)P(iVar10 + 0x18) * 10;
      iVar10 = *(int *)P(iVar22 + *(int *)P(iVar19 + 0x60));
      *(int *)P(iVar10 + 0x1c) = *(int *)P(iVar10 + 0x1c) * 10;
      iVar10 = *(int *)P(iVar22 + *(int *)P(iVar19 + 0x60));
      *(int *)P(iVar10 + 0x20) = *(int *)P(iVar10 + 0x20) * 10;
      iVar10 = (*(int *)0x80095720u);
      iVar13 = *(int *)P(*(int *)P(iVar22 + *(int *)P(iVar19 + 0x60)) + 0x18);
      iVar18 = sVar7 * -0xe;
      if (iVar13 < 0) {
        uVar12 = iVar13 / 16000 - 1;
      }
      else {
        uVar12 = iVar13 / 16000;
      }
      iVar13 = *(int *)P(*(int *)P(iVar22 + *(int *)P((*(int *)0x80095720u) + 0x60)) + 0x1c);
      if (iVar13 < 0) {
        uVar11 = iVar13 / 16000 - 1;
      }
      else {
        uVar11 = iVar13 / 16000;
      }
      iVar13 = *(int *)P(*(int *)P(iVar22 + *(int *)P((*(int *)0x80095720u) + 0x60)) + 0x20);
      if (iVar13 < 0) {
        uVar15 = iVar13 / 16000 - 1;
      }
      else {
        uVar15 = iVar13 / 16000;
      }
      iVar13 = *(int *)P(iVar22 + *(int *)P((*(int *)0x80095720u) + 0x60));
      *(u32 *)P(iVar13 + 0x50) = *(u32 *)P(iVar13 + 0x50) | 0x400;
      uVar16 = 0;
      FRAME(int, 336) = iVar18;
      func_80017DEC(((u32 *)P(*(u32 *)P(iVar22 + *(int *)P(iVar10 + 0x60)))),0);
      uVar20 = *(u32 *)P(iVar22 + *(int *)P((*(int *)0x80095720u) + 0x60));
      if ((*(int *)0x8008BD2Cu) <= (*(int *)0x8008BD28u)) {
        AdtPrintf(((char *)0x80012028u /* "ModelSlot Overflow" */),uVar16,iVar18,iVar19);
      }
      ((u32 *)P(P(*(u32 *)0x8008BD24u)))[(*(int *)0x8008BD28u) * 3 + 1] = uVar20;
      ((u32 *)P(P(*(u32 *)0x8008BD24u)))[(*(int *)0x8008BD28u) * 3] =
           *(u32 *)P(((u8 *)0x8008BD30u) + (uVar15 & 7) * 4 + (uVar12 & 7) * 0x100 + (uVar11 & 7) * 0x20);
      *(u16 *)P(((u32 *)P(P(*(u32 *)0x8008BD24u))) + (*(int *)0x8008BD28u) * 3 + 2) = (u16)FRAME(int, 336);
      *(u16 *)P((int)((u32 *)P(P(*(u32 *)0x8008BD24u))) + (*(int *)0x8008BD28u) * 0xc + 10) = 0;
      iVar22 = iVar22 + 4;
      *(u32 *)P(((u8 *)0x8008BD30u) + (uVar15 & 7) * 4 + (uVar12 & 7) * 0x100 + (uVar11 & 7) * 0x20) = A(((u32 *)P(*(u32 *)0x8008BD24u)) + (*(int *)0x8008BD28u) * 3);
      iVar23 = iVar23 + 1;
      (*(int *)0x8008BD28u) = (*(int *)0x8008BD28u) + 1;
    }
    Mem_Free(P((int)param_1));
    func_80055E78();
    return 0xffffffff;
  }
  if (0xb < (u32)(int)*psVar9) goto switchD_8003a47c_caseD_1;
                    /* WARNING: Switch is manually overridden */
  switch((int)*psVar9) {
  case 0:
    sprintf(FRAME_ARR(char, 256, 0),((char *)0x80095730u),(char *)P(psVar9 + 2));
    func_8001A158((*(int *)0x8009538Cu));
    iVar23 = func_800189C4(((u8 *)P(P(*(u32 *)0x8009537Cu))),FRAME_ARR(char, 256, 0));
    (*(int *)0x8009538Cu) = func_80018DD4(iVar23);
    if ((*(int *)0x80095774u) != 4) break;
    iVar23 = func_800189C4(((u8 *)P(P(*(u32 *)0x8009537Cu))),((char *)0x80012084u /* "BALMER.ACM" */));
    (*(u32 *)0x80095390u) = func_8001A194(iVar23);
    goto LAB_8003a878;
  case 2:
    if ((char)psVar9[2] == '\0') {
      pGVar21 = func_80017D6C(*(int *)P(local_3c + psVar9[1] * 0x10 + 2));
    }
    else {
      pGVar21 = ((GsCOORDINATE2 *)P(*(u32 *)P(FRAME(int, 316) * 4 + *(int *)P((*(int *)0x80095724u) + 0x60))));
      FRAME(int, 316) = FRAME(int, 316) + 1;
      *(u32 *)P(psVar9 + 2) = A(pGVar21);
    }
    (pGVar21->coord).t[0] = *(s32 *)P(psVar9 + 8);
    (pGVar21->coord).t[1] = *(s32 *)P(psVar9 + 10);
    (pGVar21->coord).t[2] = *(s32 *)P(psVar9 + 0xc);
    func_80017DEC(&pGVar21->flg,psVar9[0xe]);
    iVar23 = *(int *)P(psVar9 + 8);
    if (iVar23 < 0) {
      uVar12 = iVar23 / 16000 - 1;
    }
    else {
      uVar12 = iVar23 / 16000;
    }
    iVar23 = *(int *)P(psVar9 + 10);
    if (iVar23 < 0) {
      uVar11 = iVar23 / 16000 - 1;
    }
    else {
      uVar11 = iVar23 / 16000;
    }
    iVar23 = *(int *)P(psVar9 + 0xc);
    if (iVar23 < 0) {
      uVar15 = iVar23 / 16000 - 1;
    }
    else {
      uVar15 = iVar23 / 16000;
    }
    puVar14 = &FRAME(u16, 256);
    piVar17 = &FRAME(int, 312);
    func_80039FD4(((u32 *)P(*(u32 *)P(pGVar21[1].coord.m[0] + 2))),puVar14,piVar17);
    uVar8 = FRAME(u16, 258);
    iVar23 = FRAME(int, 312) / 2;
    if ((*(int *)0x8008BD2Cu) <= (*(int *)0x8008BD28u)) {
      AdtPrintf(((char *)0x80012028u /* "ModelSlot Overflow" */),puVar14,piVar17,in_a3);
    }
    ((u32 *)P(P(*(u32 *)0x8008BD24u)))[(*(int *)0x8008BD28u) * 3 + 1] = (u32)pGVar21;
    ((u32 *)P(P(*(u32 *)0x8008BD24u)))[(*(int *)0x8008BD28u) * 3] =
         *(u32 *)P(((u8 *)0x8008BD30u) + (uVar15 & 7) * 4 + (uVar12 & 7) * 0x100 + (uVar11 & 7) * 0x20);
    *(short *)P(((u32 *)P(P(*(u32 *)0x8008BD24u))) + (*(int *)0x8008BD28u) * 3 + 2) = (short)iVar23;
    *(u16 *)P((int)((u32 *)P(P(*(u32 *)0x8008BD24u))) + (*(int *)0x8008BD28u) * 0xc + 10) = uVar8;
    *(u32 *)P(((u8 *)0x8008BD30u) + (uVar15 & 7) * 4 + (uVar12 & 7) * 0x100 + (uVar11 & 7) * 0x20) = A(((u32 *)P(*(u32 *)0x8008BD24u)) + (*(int *)0x8008BD28u) * 3);
    (*(int *)0x8008BD28u) = (*(int *)0x8008BD28u) + 1;
    break;
  case 3:
    psVar1 = psVar9 + 0xe;
    puVar2 = (u16 *)P(psVar9 + 1);
    piVar17 = (int *)P(psVar9 + 8);
    piVar3 = (int *)P(psVar9 + 10);
    in_a3 = *(int *)P(psVar9 + 0xc);
    psVar9 = psVar9 + 0x10;
    func_80029954(*puVar2,*piVar17,*piVar3,in_a3,(short)*(u32 *)P(psVar1));
    iVar22 = iVar22 + 1;
    goto LAB_8003a440;
  case 4:
    memset((u8 *)P(&FRAME(int, 288)),'\0',0x14);
    FRAME(int, 264) = (int)psVar9[1];
    FRAME(u32, 268) = *(u32 *)P(psVar9 + 8);
    FRAME(u32, 272) = *(u32 *)P(psVar9 + 10);
    FRAME(u32, 276) = *(u32 *)P(psVar9 + 0xc);
    FRAME(u32, 280) = FRAME(u32, 304);
    FRAME(int, 288) = FRAME(int, 264);
    FRAME(u32, 292) = FRAME(u32, 268);
    FRAME(u32, 296) = FRAME(u32, 272);
    FRAME(u32, 300) = FRAME(u32, 276);
    func_800496EC(&FRAME(int, 264));
    break;
  case 5:
    sprintf(FRAME_ARR(char, 256, 0),((char *)0x80095738u),(char *)P(psVar9 + 2));
    iVar23 = func_800189C4(((char *)0x80012054u /* "K:\\WORK\\CDIMAGE\\IMAGE\\" */) /*CHECK 4 copies*/,FRAME_ARR(char, 256, 0));
    func_80017EDC(iVar23);
    goto LAB_8003a878;
  case 0xb:
    goto switchD_8003a47c_caseD_b;
  }
switchD_8003a47c_caseD_1:
LAB_8003a878:
  psVar9 = psVar9 + 0x10;
  iVar22 = iVar22 + 1;
  goto LAB_8003a440;
switchD_8003a47c_caseD_b:
  piVar17 = (int *)P(psVar9 + 10);
  piVar3 = (int *)P(psVar9 + 0xc);
  piVar4 = (int *)P(psVar9 + 0xe);
  psVar1 = psVar9 + 2;
  piVar5 = (int *)P(psVar9 + 4);
  piVar6 = (int *)P(psVar9 + 6);
  in_a3 = *(int *)P(psVar9 + 8);
  psVar9 = psVar9 + 0x10;
  func_8004C4C8(*(u32 *)P(psVar1),*piVar5,*piVar6,in_a3,*piVar17,*piVar3,*piVar4);
  iVar22 = iVar22 + 1;
  goto LAB_8003a440;
}

/* PS1 0x8003AE24 */
/*CHECK 12 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003AE24(void)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u16 *puVar2;
  short sVar3;
  u16 uVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  u16 *puVar8;
  int iVar9;
  u16 *puVar10;
  short sVar11;
  puVar2 = ((u16 *)P(P(*(u32 *)0x80088044u)));
  piVar5 = ((int *)P(*(u32 *)P(((u16 *)P(P(*(u32 *)0x80088044u))) + 0x1c)));
  FRAME(int, 0) = *piVar5;
  FRAME(int, 4) = piVar5[1];
  FRAME(int, 8) = piVar5[2];
  FRAME(int, 12) = piVar5[3];
  if (((*(int *)0x80095358u) != ((*(int *)0x80095358u) / 0x1e) * 0x1e) || ((*(short *)0x8009535Cu) != 0)) {
LAB_8003b3c4:
    return;
  }
  iVar7 = (0xec78 - (*(int *)0x80095360u)) / 5000 + -1;
  (*(short *)0x80095B98u) = (short)iVar7;
  sVar3 = (*(short *)0x80095B98u);
  if (iVar7 * 0x10000 >> 0x10 < 2) {
    sVar3 = (*(short *)0x80095B9Cu) + -1;
  }
  if (sVar3 < 7) {
    if (sVar3 < 3) {
      sVar3 = 3;
    }
  }
  else {
    sVar3 = 6;
  }
  sVar11 = 0;
  (*(short *)0x80095B9Au) = 0;
  (*(short *)0x80095B9Cu) = sVar3;
LAB_8003af50:
  do {
    if ((int)(*(short *)0x800953CCu) <= (int)sVar11) goto LAB_8003b3c4;
    puVar10 = (u16 *)P((((u32 *)0x800BC410u))[sVar11]);
    if (puVar10 != puVar2) {
      iVar7 = func_80038E5C(((int *)P(*(u32 *)P(puVar10 + 0x1c))),&FRAME(int, 0));
      if (iVar7 < 0x4269) {
        if ((((*puVar10 & 0xf0) == 0x80) || (*puVar10 == 0xa9)) || ((*(int *)0x80095774u) == 8)) {
LAB_8003b048:
          bVar1 = true;
        }
        else if ((*(short *)0x800953CEu) < (*(short *)0x80095B9Cu)) {
          bVar1 = true;
          if ((*(short *)0x80095B9Cu) <= (*(short *)0x80095B9Au)) {
            bVar1 = iVar7 < 13000;
          }
        }
        else {
          if (12999 < iVar7) goto LAB_8003b018;
          if (((puVar10[2] & 0x80) == 0) && ((*(short *)0x80095B9Au) < (*(short *)0x80095B9Cu))) goto LAB_8003b048;
          iVar6 = 0;
          sVar3 = 0;
          puVar8 = ((u16 *)P(P(*(u32 *)0x800BC4B0u)));
          while (puVar8 != puVar10) {
            sVar3 = (short)iVar6;
            iVar6 = iVar6 + 1;
            if ((*(short *)0x800953CEu) <= sVar3) break;
            sVar3 = (short)iVar6;
            puVar8 = ((u16 *)P(*(u32 *)P((int)((u32 *)0x800BC4B0u) + (iVar6 * 0x10000 >> 0xe))));
          }
          bVar1 = sVar3 != (*(short *)0x800953CEu);
        }
      }
      else {
LAB_8003b018:
        bVar1 = false;
      }
      if (!bVar1) {
        if (((puVar10[2] & 0x80) == 0) && (uVar4 = *puVar10, uVar4 != 0x84)) {
          if (((uVar4 == 0x87) && ((*(int *)0x80095774u) - 6U < 2)) || (uVar4 == 0x83)) {
            iVar7 = 0;
            if ((*(short *)0x8008C820u) != -1) {
              iVar9 = (*(int *)0x80095774u) + 1;
              iVar6 = 0;
              do {
                iVar6 = iVar6 >> 0x10;
                if (((((short *)0x8008C820u))[iVar6 * 7] == iVar9) &&
                   ((((u16 *)0x8008C822u))[iVar6 * 7] == *puVar10)) {
                  *(int *)P(*(int *)P(puVar10 + 0x2c) + 0x18) =
                       (short)(((u16 *)0x8008C824u))[iVar6 * 7] * 1000;
                  *(int *)P(*(int *)P(puVar10 + 0x2c) + 0x1c) =
                       (short)(((u16 *)0x8008C826u))[iVar6 * 7] * 1000;
                  *(int *)P(*(int *)P(puVar10 + 0x2c) + 0x20) =
                       (short)(((u16 *)0x8008C828u))[iVar6 * 7] * 1000;
                }
                iVar7 = iVar7 + 1;
                iVar6 = iVar7 * 0x10000;
              } while ((((short *)0x8008C820u))[(iVar7 * 0x10000 >> 0x10) * 7] != -1);
            }
            if ((*puVar10 == 0x83) && (puVar10[4] == 0)) {
              puVar10[4] = 1;
            }
          }
          else if ((puVar10[1] != 0x11) && ((puVar10[2] & 0x20) == 0)) {
            memset((u8 *)P(&FRAME(int, 32)),'\0',0x10);
            FRAME(int, 16) = *(int *)P(puVar10 + 0x3c);
            FRAME(int, 20) = *(int *)P(*(int *)P(puVar10 + 0x1c) + 4) + -0x5dc;
            FRAME(int, 24) = *(int *)P(puVar10 + 0x3e);
            FRAME(u32, 28) = FRAME(u32, 44);
            FRAME(int, 32) = FRAME(int, 16);
            FRAME(int, 36) = FRAME(int, 20);
            FRAME(int, 40) = FRAME(int, 24);
            iVar7 = func_80038E5C(&FRAME(int, 16),&FRAME(int, 0));
            if ((17000 < iVar7) &&
               (iVar7 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),FRAME(int, 16),FRAME(int, 20),FRAME(int, 24),1),
               iVar7 != -0x80000000)) {
              *(int *)P(*(int *)P(puVar10 + 0x2c) + 0x18) = FRAME(int, 16);
              *(int *)P(*(int *)P(puVar10 + 0x2c) + 0x1c) = iVar7;
              *(int *)P(*(int *)P(puVar10 + 0x2c) + 0x20) = FRAME(int, 24);
            }
          }
          puVar10[2] = puVar10[2] | 0x80;
          iVar7 = *((int *)P(*(u32 *)P(*(int *)P(puVar10 + 0x2c) + 0x68)));
          uVar4 = *(u16 *)P(iVar7 + 0x5a) & 0xbfff;
          goto LAB_8003b3b8;
        }
      }
      else {
        if ((puVar10[2] & 0x80) == 0) {
          (*(short *)0x80095B9Au) = (*(short *)0x80095B9Au) + 1;
          sVar11 = sVar11 + 1;
          goto LAB_8003af50;
        }
        if (((*(short *)0x80095B9Au) < (*(short *)0x80095B9Cu)) && (13000 < iVar7)) {
          puVar10[2] = puVar10[2] & 0xff7f;
          (*(short *)0x80095B9Au) = (*(short *)0x80095B9Au) + 1;
          iVar7 = *((int *)P(*(u32 *)P(*(int *)P(puVar10 + 0x2c) + 0x68)));
          uVar4 = *(u16 *)P(iVar7 + 0x5a) | 0x4000;
LAB_8003b3b8:
          *(u16 *)P(iVar7 + 0x5a) = uVar4;
        }
      }
    }
    sVar11 = sVar11 + 1;
  } while( true );
}

/* PS1 0x8003BA00 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_8003BA00(void)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  s32 lVar6;
  short *psVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  iVar10 = -1;
  iVar9 = 2000;
  iVar8 = *(int *)P((*(int *)0x80088044u) + 0x58);
  psVar7 = ((u16 *)0x800BC7E8u);
  iVar13 = *(int *)P(iVar8 + 0x18);
  iVar12 = *(int *)P(iVar8 + 0x1c);
  iVar11 = *(int *)P(iVar8 + 0x20);
  for (iVar8 = 0; iVar8 < 0x1e; iVar8 = iVar8 + 1) {
    if ((*psVar7 != -1) &&
       (iVar3 = *(int *)P(psVar7 + 4) - iVar13, iVar4 = *(int *)P(psVar7 + 6) - iVar12,
       iVar5 = *(int *)P(psVar7 + 8) - iVar11,
       lVar6 = SquareRoot0(iVar3 * iVar3 + iVar4 * iVar4 + iVar5 * iVar5), lVar6 < iVar9)) {
      iVar9 = lVar6;
      iVar10 = iVar8;
    }
    psVar7 = psVar7 + 0x44;
  }
  if (iVar10 != -1) {
    psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x8009576Cu));
    FRAME(u32, 0) = (u32)(*(u32 *)0x8009576Cu);
    psx_usw((u8 *)P(&FRAME(u32, 4)), (*(u32 *)0x80095770u));
    FRAME(u32, 4) = (u32)(*(u32 *)0x80095770u);
    memset((u8 *)P(&FRAME(int, 24)),'\0',0x10);
    FRAME(int, 8) = (((u32 *)0x800BC7F0u))[iVar10 * 0x22];
    FRAME(u32, 12) = (((u32 *)0x800BC7F4u))[iVar10 * 0x22];
    FRAME(u32, 16) = (((u32 *)0x800BC7F8u))[iVar10 * 0x22];
    FRAME(u32, 20) = FRAME(u32, 36);
    FRAME(int, 24) = FRAME(int, 8);
    FRAME(u32, 28) = FRAME(u32, 12);
    FRAME(u32, 32) = FRAME(u32, 16);
    func_80035D84(&FRAME(int, 8),(u16 *)P(&FRAME(u32, 0)));
  }
  return iVar10;
}

/* PS1 0x8003BBA4 */
/*CHECK 8 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003BBA4(int param_1)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  u32 *puVar2;
  u32 uVar3;
  int iVar4;
  u32 *puVar5;
  u32 uVar6;
  u16 *puVar7;
  int iVar8;
  int iVar9;
  func_80039268();
  while (iVar8 = (*(int *)0x800BC414u), iVar9 = 0, 1 < (*(short *)0x800953CCu)) {
    if (((*(u32 *)0x80095AC8u) & 2) != 0) {
      memset((u8 *)P(&FRAME(int, 16)),'\0',0x10);
      FRAME(int, 0) = *(int *)P(*(int *)P(iVar8 + 0x58) + 0x18);
      FRAME(int, 4) = *(int *)P(*(int *)P(iVar8 + 0x58) + 0x1c) + -0x4b0;
      FRAME(u32, 8) = *(u32 *)P(*(int *)P(iVar8 + 0x58) + 0x20);
      FRAME(u32, 12) = FRAME(u32, 28);
      FRAME(int, 16) = FRAME(int, 0);
      FRAME(int, 20) = FRAME(int, 4);
      FRAME(u32, 24) = FRAME(u32, 8);
      func_80033BE4(&FRAME(int, 0),600,0x14,10,10,0xffff00);
    }
    iVar9 = *(int *)P(iVar8 + 0x70);
    if (iVar9 != 0) {
      Mem_Free(P(*(int *)P(iVar9 + 4)));
      Mem_Free(P(iVar9));
    }
    func_80028ADC(iVar8);
  }
  iVar8 = 0;
  for (; iVar9 < 0x1e; iVar9 = iVar9 + 1) {
    puVar7 = (u16 *)P((int)((u16 *)0x800BC7E8u) + iVar8);
    if (*puVar7 != 0xffff) {
      iVar1 = func_80029954(*puVar7,*(int *)P((int)((u32 *)0x800BC7F0u) + iVar8),
                           *(int *)P((int)((u32 *)0x800BC7F4u) + iVar8),*(int *)P((int)((u32 *)0x800BC7F8u) + iVar8)
                           ,0);
      *(u16 *)P(*(int *)P(iVar1 + 0x58) + 0x52) = *(u16 *)P((int)((u16 *)0x800BC7FCu) + iVar8);
      uVar6 = *(u32 *)P((*(int *)0x80088044u) + 0x58);
      *(u16 *)P(iVar1 + 4) = *(u16 *)P(iVar1 + 4) | 0x80;
      *(u32 *)P(iVar1 + 0x74) = uVar6;
      iVar4 = *((int *)P(*(u32 *)P(*(int *)P(iVar1 + 0x58) + 0x68)));
      *(u16 *)P(iVar4 + 0x5a) = *(u16 *)P(iVar4 + 0x5a) & 0xbfff;
      if (param_1 == 1) {
        func_8002EE04(iVar1,(int)*(short *)P((int)((u16 *)0x800BC7EAu) + iVar8));
        if (*(short *)P((int)((u16 *)0x800BC7ECu) + iVar8) != 0) {
          puVar2 = Mem_Alloc((*(short *)P((int)((u16 *)0x800BC7ECu) + iVar8) + 1) * 0xc);
          iVar4 = 0;
          if (0 < *(short *)P((int)((u16 *)0x800BC7ECu) + iVar8)) {
            puVar5 = puVar2;
            do {
              iVar4 = iVar4 + 1;
              *puVar5 = *(u32 *)P(puVar7 + 0xc);
              uVar3 = *(u32 *)P(puVar7 + 0x10);
              puVar7 = puVar7 + 8;
              *(u16 *)P(puVar5 + 2) = 0x5dc;
              *(u16 *)P((int)puVar5 + 10) = 0;
              puVar5[1] = uVar3;
              puVar5 = puVar5 + 3;
            } while (iVar4 < *(short *)P((int)((u16 *)0x800BC7ECu) + iVar8));
          }
          *(u16 *)P((int)puVar2 + iVar4 * 0xc + 10) = 0xffff;
          func_80029304(iVar1,puVar2);
        }
        if (*(int *)P(iVar1 + 0x70) != 0) {
          *(u16 *)P(iVar1 + 4) = *(u16 *)P(iVar1 + 4) | 8;
        }
      }
      if (((*(u32 *)0x80095AC8u) & 2) != 0) {
        memset((u8 *)P(&FRAME(int, 16)),'\0',0x10);
        FRAME(int, 0) = *(int *)P(*(int *)P(iVar1 + 0x58) + 0x18);
        FRAME(int, 4) = *(int *)P(*(int *)P(iVar1 + 0x58) + 0x1c) + -0x4b0;
        FRAME(u32, 8) = *(u32 *)P(*(int *)P(iVar1 + 0x58) + 0x20);
        FRAME(u32, 12) = FRAME(u32, 28);
        FRAME(int, 16) = FRAME(int, 0);
        FRAME(int, 20) = FRAME(int, 4);
        FRAME(u32, 24) = FRAME(u32, 8);
        func_80033BE4(&FRAME(int, 0),400,0,0x14,0xf,0xffffff);
      }
    }
    iVar8 = iVar8 + 0x88;
  }
  (*(u32 *)0x80095670u) = 0;
  return;
}

/* PS1 0x8003BEE4 */
/*CHECK 1 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003BEE4(u32 param_1,int param_2,u32 param_3,u32 param_4)
{
  u8 __frame[40] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  if (param_1 < 0x1e) {
    if ((short)(((u16 *)0x800BC7ECu))[param_1 * 0x44] < 7) {
      *(int *)P(((u16 *)0x800BC7E8u) + param_1 * 0x44 + (short)(((u16 *)0x800BC7ECu))[param_1 * 0x44] * 8 + 0xc) =
           param_2;
      *(u32 *)P(((u16 *)0x800BC7E8u) + param_1 * 0x44 + (short)(((u16 *)0x800BC7ECu))[param_1 * 0x44] * 8 + 0xe) = param_3
      ;
      *(u32 *)P(((u16 *)0x800BC7E8u) + param_1 * 0x44 + (short)(((u16 *)0x800BC7ECu))[param_1 * 0x44] * 8 + 0x10) =
           param_4;
      (((u16 *)0x800BC7ECu))[param_1 * 0x44] = (((u16 *)0x800BC7ECu))[param_1 * 0x44] + 1;
      memset((u8 *)P(&FRAME(int, 0)),'\0',0x10);
      psx_usw((u8 *)P(&FRAME(u32, 16)), (*(u32 *)0x8009576Cu));
      FRAME(u32, 16) = (u32)(*(u32 *)0x8009576Cu);
      uVar2 = (int)&FRAME(u32, 20) + 3U & 3;
      puVar3 = (u32 *)P(((int)&FRAME(u32, 20) + 3U) - uVar2);
      *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (*(u32 *)0x80095770u) >> ((((3 - uVar2) * 8)) & 31);
      FRAME(u32, 20) = (*(u32 *)0x80095770u);
      FRAME(int, 0) = param_2;
      FRAME(u32, 4) = param_3;
      FRAME(u32, 8) = param_4;
      func_80035D84(&FRAME(int, 0),(u16 *)P(&FRAME(u32, 16)));
    }
  }
  return;
}

/* PS1 0x8003BFD4 */
void func_8003BFD4(u32 param_1)
{
  if (param_1 < 0x1e) {
    (((u16 *)0x800BC7ECu))[param_1 * 0x44] = 0;
  }
  return;
}

