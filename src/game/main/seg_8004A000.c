/* MAIN.EXE 0x8004A000-0x8004C000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8004A14C */
u32 func_8004A14C(void)
{
  u32 *puVar1;
  short sVar2;
  int iVar3;
  iVar3 = 0;
  sVar2 = -0x8c;
  puVar1 = ((u32 *)0x800BE520u);
  do {
    if (0 < (int)puVar1[3]) {
      func_80049F30(sVar2,-0x5a,puVar1[1],puVar1[2],puVar1[4]);
      puVar1[3] = puVar1[3] + -1;
    }
    sVar2 = sVar2 + 0x3c;
    iVar3 = iVar3 + 1;
    puVar1 = puVar1 + 5;
  } while (iVar3 < 5);
  return 0;
}

/* PS1 0x8004A1DC */
void func_8004A1DC(void)
{
  u32 uVar1;
  char cVar2;
  int iVar3;
  GsOT *ot;
  u32 uVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  sVar6 = 0x8c;
  (*(u16 *)0x800957CAu) = 0xffff;
  iVar7 = 0;
  for (iVar5 = 0; cVar2 = (*(char *)0x800BE43Eu), iVar5 < 0x19; iVar5 = iVar5 + 1) {
    uVar4 = (u32)*(u8 *)P((*(int *)0x80088044u) + iVar5 + 0xb4);
    if (uVar4 != 0) {
      if (uVar4 != 0xff) {
        (*(u16 *)0x800BE438u) = 4;
        (*(short *)0x800BE434u) = sVar6 + 0x16;
        (*(u16 *)0x800BE436u) = 100;
        do {
          uVar1 = (int)uVar4 / 10;
          (*(char *)0x800BE43Eu) = cVar2 + ((char)uVar4 + (char)uVar1 * -10) * '\x04';
          GsSortSprite((GsSPRITE *)P((u8 *)0x800BE430u),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
          (*(short *)0x800BE434u) = (*(short *)0x800BE434u) + -6;
          uVar4 = uVar1;
        } while (uVar1 != 0);
      }
      ot = ((GsOT *)P(P(*(u32 *)0x80095B08u)));
      (*(char *)0x800BE43Eu) = cVar2;
      if ((*(short *)0x800957CCu) == iVar5) {
        (*(u16 *)0x800BE406u) = 0x5c;
        (*(u16 *)0x800BE41Cu) = 0x1000;
        (*(u16 *)0x800BE41Eu) = 0x1000;
        (*(int *)0x800BE420u) = (*(int *)0x800BE420u) + -0x6000;
        (*(short *)0x800BE404u) = sVar6;
        GsSortSprite((GsSPRITE *)P((u32 *)0x800BE400u),((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
        ot = ((GsOT *)P(P(*(u32 *)0x80095B08u)));
        iVar3 = *(int *)P((int)((u32 *)0x8008C700u) + iVar7);
        (*(u16 *)0x800957CAu) = (u16)iVar5;
        *(short *)P(iVar3 + 0x6c) = sVar6;
        *(u16 *)P(iVar3 + 0x6e) = 0x5c;
        *(u16 *)P(iVar3 + 0x84) = 0x1000;
        *(u16 *)P(iVar3 + 0x86) = 0x1000;
      }
      else {
        iVar3 = *(int *)P((int)((u32 *)0x8008C700u) + iVar7);
        *(short *)P(iVar3 + 0x6c) = sVar6;
        *(u16 *)P(iVar3 + 0x6e) = 0x5c;
        *(u16 *)P(iVar3 + 0x84) = 0xaaa;
        *(u16 *)P(iVar3 + 0x86) = 0xaaa;
      }
      sVar6 = sVar6 + -0x14;
      GsSortSprite((GsSPRITE *)P(iVar3 + 0x68),ot,0);
    }
    iVar7 = iVar7 + 4;
  }
  return;
}

/* PS1 0x8004A3D4 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004A3D4(void)
{
  u8 __frame[216] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *ppuVar3;  /* was T**: elements are PS1 addresses */
  int *piVar4;
  u32 *ppuVar5;  /* was T**: elements are PS1 addresses */
  int iVar6;
  int iVar7;
  int *piVar8;
  u8 *puVar9;
  u8 *puVar10;
  u8 *puVar11;
  int iVar12;
  int iVar13;
  ppuVar3 = ((u32 *)0x80012358u);
  piVar4 = FRAME_ARR(int, 6, 0);
  do {
    piVar8 = piVar4;
    ppuVar5 = ppuVar3;
    puVar9 = ppuVar5[1];
    puVar10 = ppuVar5[2];
    puVar11 = ppuVar5[3];
    *piVar8 = (int)*ppuVar5;
    piVar8[1] = (int)puVar9;
    piVar8[2] = (int)puVar10;
    piVar8[3] = (int)puVar11;
    ppuVar3 = ppuVar5 + 4;
    piVar4 = piVar8 + 4;
  } while (ppuVar5 + 4 != (u32 *)P((int *)0x80012418u) /*CHECK was (u8 **)*/);
  puVar9 = ppuVar5[5];
  piVar8[4] = (*(int *)0x80012418u);
  piVar8[5] = (int)puVar9;
  iVar6 = func_8005E240(-0x7ffedbe0,FRAME_ARR(int, 6, 0),0);
  memset((u8 *)P(FRAME_ARR(int, 6, 0)),'\0',0x14);
  FRAME_ARR(int, 6, 0)[0] = iVar6;
  iVar6 = rsin((int)*(short *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x52));
  iVar6 = iVar6 * 1000;
  iVar7 = *(int *)P((*(int *)0x80088044u) + 0x58);
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0xfff;
  }
  iVar12 = *(int *)P(iVar7 + 0x1c);
  iVar13 = *(int *)P(iVar7 + 0x18) - (iVar6 >> 0xc);
  iVar6 = rcos((int)*(short *)P(iVar7 + 0x52));
  iVar6 = iVar6 * 1000;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0xfff;
  }
  iVar6 = *(int *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x20) - (iVar6 >> 0xc);
  FRAME_ARR(int, 6, 0)[2] = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),iVar13,iVar12,iVar6,1);
  if (FRAME_ARR(int, 6, 0)[2] != -0x80000000) {
    FRAME_ARR(int, 6, 0)[1] = iVar13;
    FRAME_ARR(int, 6, 0)[3] = iVar6;
    func_800496EC(FRAME_ARR(int, 6, 0));
    psx_usw((u8 *)P(&FRAME(u32, 24)), (*(u32 *)0x80095834u));
    FRAME(u32, 24) = (u32)(*(u32 *)0x80095834u);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 172, 28)), (*(u32 *)0x80095838u));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 172, 28)) + 0)) = (*(u32 *)0x80095838u);
    func_80032D10(FRAME_ARR(int, 6, 0) + 1,(short *)P(&FRAME(u32, 24)),3,10);
  }
  return;
}

/* PS1 0x8004A74C */
void func_8004A74C(u8 *param_1,int param_2)
{
  u32 *ppuVar1;  /* was T**: elements are PS1 addresses */
  u32 *ppuVar2;  /* was T**: elements are PS1 addresses */
  int iVar3;
  u32 *ppuVar4;  /* was T**: elements are PS1 addresses */
  int iVar5;
  u32 *ppuVar6;  /* was T**: elements are PS1 addresses */
  u16 uVar7;
  u8 *puVar8;
  u8 *puVar9;
  u8 *puVar10;
  u8 *local_d8 [50];
  iVar3 = memcmp(param_1,((u8 *)0x8008C634u),param_2 << 1);
  if (iVar3 == 0) {
    func_8004ED58((int *)P(0x0),10);
    ppuVar1 = ((u32 *)0x80012358u);
    ppuVar2 = local_d8;
    do {
      ppuVar6 = ppuVar2;
      ppuVar4 = ppuVar1;
      puVar8 = ppuVar4[1];
      puVar9 = ppuVar4[2];
      puVar10 = ppuVar4[3];
      *ppuVar6 = *ppuVar4;
      ppuVar6[1] = puVar8;
      ppuVar6[2] = puVar9;
      ppuVar6[3] = puVar10;
      ppuVar1 = ppuVar4 + 4;
      ppuVar2 = ppuVar6 + 4;
    } while (ppuVar4 + 4 != (u32 *)P((u32 *)0x80012418u) /*CHECK was (u8 **)*/);
    puVar8 = ppuVar4[5];
    ppuVar6[4] = ((u8 *)P(P(*(u32 *)0x80012418u)));
    ppuVar6[5] = puVar8;
    iVar3 = func_8005E240(-0x7ffedbe0,(int *)P(local_d8),0);
    local_d8[0] = ((u8 *)P(P(*(u32 *)0x8001242Cu)));
    local_d8[1] = (u8 *)P(*(u32 *)0x80012430u);
    local_d8[2] = ((u8 *)P(P(*(u32 *)0x80012434u)));
    local_d8[3] = (u8 *)P(*(u32 *)0x80012438u);
    local_d8[4] = ((u8 *)P(P(*(u32 *)0x8001243Cu)));
    local_d8[5] = (u8 *)P(*(u32 *)0x80012440u);
    local_d8[6] = (u8 *)P(*(u32 *)0x80012444u);
    local_d8[7] = (u8 *)P(*(u32 *)0x80012448u);
    iVar5 = func_8005E240(-0x7ffedbb4,(int *)P(local_d8),0);
    uVar7 = 0x4c;
    *(char *)P((*(int *)0x80088044u) + iVar3 + 0xb4) = *(char *)P((*(int *)0x80088044u) + iVar3 + 0xb4) + (char)iVar5;
  }
  else {
    iVar3 = memcmp(param_1,((u8 *)0x8008C608u),param_2 << 1);
    if (iVar3 != 0) {
      return;
    }
    uVar7 = 10;
    (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) | 2;
  }
  func_8004ED58((int *)P(0x0),uVar7);
  return;
}

/* PS1 0x8004A8B8 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004A8B8(void)
{
  u8 __frame[112] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 uVar1;
  short sVar2;
  u16 uVar3;
  u32 uVar4;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  u32 uVar5;
  int iVar6;
  u8 *pbVar7;
  u32 uVar8;
  u32 uVar9;
  short sVar10;
  int iVar11;
  u16 auStack_10070 [32768];
  uVar4 = func_8001A774(0);
  iVar11 = 0;
  sVar10 = 0;
  if ((((uVar4 & 0x800) != 0) && (((*(u32 *)0x80095AC8u) & 4) == 0)) ||
     (uVar1 = func_8001A7A4(0), (CONCAT31(extraout_var,uVar1) & 0xffff) == 0)) {
    (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) | 4;
    func_8004ED58((int *)P(0x0),9);
    VSync(0x14);
  }
  if (((*(u32 *)0x80095AC8u) & 4) == 0) {
    return;
  }
  (*(u16 *)0x8009535Cu) = 2;
  SsSetMVol(0,0);
  uVar9 = uVar4;
  do {
    while( true ) {
      func_8001A3D4();
      uVar5 = func_8001A774(0);
      uVar8 = uVar5 & (uVar5 ^ uVar9);
      if ((short)uVar5 == 0x900) {
        func_8005511C();
      }
      sVar2 = (short)uVar8;
      iVar6 = func_80050BE8((short)uVar5,sVar2);
      uVar9 = uVar5;
      if ((short)iVar6 == 0x10) break;
      if ((short)iVar6 == 0x1000) {
        (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) | 2;
        func_8004ED58((int *)P(0x0),10);
        goto LAB_8004aba0;
      }
      if ((uVar8 & 0x800) != 0) goto LAB_8004aaa4;
      if (((uVar8 & 0x100) != 0) && (((*(u32 *)0x80095AC8u) & 2) != 0)) goto LAB_8004aba0;
      if (sVar2 != 0) {
        iVar6 = (int)(short)iVar11;
        if (iVar6 < 0x20) {
          *(short *)P(FRAME_ARR(u8, 72, 0) + iVar6 * 2) = sVar2;
          pbVar7 = FRAME_ARR(u8, 72, 0) + (iVar6 + 1) * 2;
          pbVar7[0] = 0xff;
          pbVar7[1] = 0xff;
          func_8004A74C(FRAME_ARR(u8, 72, 0),((iVar11 + 1) * 0x10000 >> 0x10) + 1);
          iVar11 = iVar11 + 1;
        }
      }
      if ((((*(u32 *)0x80095AC8u) & 2) == 0) || ((uVar4 & 0x800) != 0)) {
        func_8004A584(sVar10);
      }
      VSync(2);
      sVar10 = sVar10 + 1;
    }
  } while (*(short *)P((*(int *)0x80088044u) + 2) == 0x11);
  *(u16 *)P((*(int *)0x80088044u) + 8) = *(u16 *)P((*(int *)0x80088044u) + 10);
  func_80026BB0((*(int *)0x80088044u),3);
  *(u16 *)P((*(int *)0x80088044u) + 2) = 0;
  (*(u16 *)0x80095668u) = 0;
  func_8004EFE4((*(int *)0x80088044u),0x4c);
  (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) & 0xfffffffb;
  *(u16 *)P((*(int *)0x80088044u) + 0x10) = 0x80;
LAB_8004aba0:
  SsSetMVol(0x7f,0x7f);
  return;
LAB_8004aaa4:
  while (uVar3 = func_8001A890(0), (uVar3 & 0x800) != 0) {
    VSync(2);
  }
  func_8004ED58((int *)P(0x0),10);
  (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) & 0xfffffffb;
  goto LAB_8004aba0;
}

/* PS1 0x8004ABD4 */
void func_8004ABD4(void)
{
  int iVar1;
  void *pvVar2;
  int iVar3;
  u8 uVar4;
  pvVar2 = (void *)P(GsGetWorkBase());
  GsSetWorkBase(P((int)pvVar2 + 0x20));
  func_80038478((int)pvVar2,2);
  *(u16 *)P((int)pvVar2 + 0x12) = 0xff88;
  *(u16 *)P((int)pvVar2 + 0x16) = 0xff88;
  *(u16 *)P((int)pvVar2 + 0x1a) = 0x78;
  *(u16 *)P((int)pvVar2 + 0x1e) = 0x78;
  iVar1 = (*(int *)0x80095BC4u);
  *(u16 *)P((int)pvVar2 + 0x10) = 0xff60;
  *(u16 *)P((int)pvVar2 + 0x14) = 0xa0;
  *(u16 *)P((int)pvVar2 + 0x18) = 0xff60;
  iVar3 = -iVar1 + 0xa0;
  *(u16 *)P((int)pvVar2 + 0x1c) = 0xa0;
  if (iVar3 < 0) {
    iVar3 = -iVar1 + 0xa3;
  }
  uVar4 = (u8)(iVar3 >> 2);
  if ((*(u8 *)0x8009585Du) == 1) {
    (*(u8 *)0x800BE504u) = 0x3c;
    (*(u8 *)0x800BE505u) = 0x3c;
    (*(u8 *)0x800BE506u) = 0x3c;
    (*(u16 *)0x800BE50Cu) = 0x1000;
    (*(u16 *)0x800BE50Eu) = 0x1000;
    (*(u16 *)0x800BE4F4u) = (*(int *)0x80095BC4u);
    (*(u16 *)0x800BE4F6u) = (*(u32 *)0x80095BC8u);
    GsSortSprite((GsSPRITE *)P((u8 *)0x800BE4F0u),((GsOT *)P(P(*(u32 *)0x80095B08u))),2);
    (*(u8 *)0x800BE504u) = 0x80;
    (*(u8 *)0x800BE505u) = 0x80;
    (*(u8 *)0x800BE506u) = 0x80;
    *(u8 *)P((int)pvVar2 + 0xc) = uVar4;
    *(u8 *)P((int)pvVar2 + 0xd) = uVar4;
    *(u8 *)P((int)pvVar2 + 0xe) = uVar4;
    (*(int *)0x80095BC4u) = (*(int *)0x80095BC4u) + -0x28;
    if ((*(int *)0x80095BC4u) < 1) {
      (*(u8 *)0x8009585Du) = (*(u8 *)0x8009585Du) + 1;
    }
  }
  else if ((*(u8 *)0x8009585Du) < 2) {
    if ((*(u8 *)0x8009585Du) == 0) {
      (*(int *)0x80095BC4u) = 0xa0;
      (*(u32 *)0x80095BC8u) = 0;
      (*(u8 *)0x8009585Du) = 1;
      *(u8 *)P((int)pvVar2 + 0xc) = 0;
      *(u8 *)P((int)pvVar2 + 0xd) = 0;
      *(u8 *)P((int)pvVar2 + 0xe) = 0;
      func_8004ED58((int *)P(0x0),0x27);
    }
  }
  else if ((*(u8 *)0x8009585Du) == 2) {
    (*(int *)0x80095BC4u) = 0;
    (*(u32 *)0x80095BC8u) = 0;
    *(u8 *)P((int)pvVar2 + 0xc) = uVar4;
    *(u8 *)P((int)pvVar2 + 0xd) = uVar4;
    *(u8 *)P((int)pvVar2 + 0xe) = uVar4;
    func_8003CCF0(*(int *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x18),
                 *(int *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x20),
                 (int *)P((*(int *)0x80095774u) * 0x10 + -0x7ff739b0));
  }
  (*(u16 *)0x800BE50Cu) = 0x1000;
  (*(u16 *)0x800BE50Eu) = 0x1000;
  (*(u16 *)0x800BE4F4u) = (*(int *)0x80095BC4u);
  (*(u16 *)0x800BE4F6u) = (*(u32 *)0x80095BC8u);
  GsSortSprite((GsSPRITE *)P((u8 *)0x800BE4F0u),((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
  func_80038438(((GsOT *)P(P(*(u32 *)0x80095B08u)))->org + 2,pvVar2);
  return;
}

/* PS1 0x8004ADE8 */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004ADE8(void)
{
  u8 __frame[552] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  u16 uVar2;
  u32 *ppuVar3;  /* was T**: elements are PS1 addresses */
  int *piVar4;
  u32 uVar5;
  int iVar6;
  u32 *ppuVar7;  /* was T**: elements are PS1 addresses */
  int iVar8;
  u32 *ppuVar9;  /* was T**: elements are PS1 addresses */
  u32 *ppuVar10;  /* was T**: elements are PS1 addresses */
  int *piVar11;
  u8 *puVar12;
  u8 *puVar13;
  u8 *puVar14;
  u8 *local_1d0 [10];
  u8 *local_1a8;
  u8 *local_1a0;
  uVar1 = *(u16 *)P((*(int *)0x80088044u) + 0x10);
  uVar2 = *(u16 *)P((*(int *)0x80088044u) + 0x14);
  if ((*(char *)0x800957C8u) == '\0') {
    func_80049B90();
  }
  if ((((*(u32 *)0x80095AC8u) & 2) != 0) && (uVar5 = func_8001A774(0), (uVar5 & 0xffff) == 3)) {
    ppuVar3 = ((u32 *)0x800124F8u);
    piVar4 = FRAME_ARR(int, 22, 0);
    do {
      piVar11 = piVar4;
      ppuVar9 = ppuVar3;
      puVar12 = ppuVar9[1];
      puVar13 = ppuVar9[2];
      puVar14 = ppuVar9[3];
      *piVar11 = (int)*ppuVar9;
      piVar11[1] = (int)puVar12;
      piVar11[2] = (int)puVar13;
      piVar11[3] = (int)puVar14;
      ppuVar3 = ppuVar9 + 4;
      piVar4 = piVar11 + 4;
    } while (ppuVar9 + 4 != (u32 *)P((int *)0x80012548u) /*CHECK was (u8 **)*/);
    puVar12 = ppuVar9[5];
    piVar11[4] = (*(int *)0x80012548u);
    piVar11[5] = (int)puVar12;
    (*(u16 *)0x800953CEu) = 0;
    iVar6 = func_8005E240(-0x7ffedab0,FRAME_ARR(int, 22, 0),0);
    if (iVar6 == 3) {
      func_8005A948();
    }
    else if (iVar6 < 4) {
      if (iVar6 == 1) {
        ppuVar3 = ((u32 *)0x80012464u);
        ppuVar9 = local_1d0;
        do {
          ppuVar10 = ppuVar9;
          ppuVar7 = ppuVar3;
          puVar12 = ppuVar7[1];
          puVar13 = ppuVar7[2];
          puVar14 = ppuVar7[3];
          *ppuVar10 = *ppuVar7;
          ppuVar10[1] = puVar12;
          ppuVar10[2] = puVar13;
          ppuVar10[3] = puVar14;
          ppuVar3 = ppuVar7 + 4;
          ppuVar9 = ppuVar10 + 4;
        } while (ppuVar7 + 4 != ((u32 *)0x80012484u));
        puVar12 = ppuVar7[5];
        ppuVar10[4] = ((u8 *)P(P(*(u32 *)0x80012484u)));
        ppuVar10[5] = puVar12;
        local_1a8 = ((u8 *)P(P(*(u32 *)0x8001248Cu)));
        FRAME(u32, 132) = (*(u32 *)0x80012490u);
        local_1a0 = ((u8 *)P(P(*(u32 *)0x80012494u)));
        FRAME(u32, 140) = (*(u32 *)0x80012498u);
        FRAME(u32, 144) = (*(u32 *)0x8001249Cu);
        FRAME(u32, 148) = (*(u32 *)0x800124A0u);
        iVar6 = func_8005E240(-0x7ffedb5c,(int *)P(local_1d0),0);
        if (iVar6 == 0) {
          func_8004A3D4();
        }
        else if ((iVar6 == 1) && (iVar6 = func_8005E240(-0x7ffedb48,(int *)P(&local_1a8),1), iVar6 == 1)
                ) {
          func_80049900();
        }
      }
      else if (iVar6 < 2) {
        if (iVar6 == 0) {
          func_80059EBC();
        }
      }
      else {
        ppuVar3 = ((u32 *)0x80012358u);
        ppuVar9 = local_1d0;
        do {
          ppuVar10 = ppuVar9;
          ppuVar7 = ppuVar3;
          puVar12 = ppuVar7[1];
          puVar13 = ppuVar7[2];
          puVar14 = ppuVar7[3];
          *ppuVar10 = *ppuVar7;
          ppuVar10[1] = puVar12;
          ppuVar10[2] = puVar13;
          ppuVar10[3] = puVar14;
          ppuVar3 = ppuVar7 + 4;
          ppuVar9 = ppuVar10 + 4;
        } while (ppuVar7 + 4 != (u32 *)P((u32 *)0x80012418u) /*CHECK was (u8 **)*/);
        puVar12 = ppuVar7[5];
        ppuVar10[4] = ((u8 *)P(P(*(u32 *)0x80012418u)));
        ppuVar10[5] = puVar12;
        iVar6 = func_8005E240(-0x7ffedbe0,(int *)P(local_1d0),0);
        local_1d0[0] = ((u8 *)P(P(*(u32 *)0x8001242Cu)));
        local_1d0[1] = (u8 *)P(*(u32 *)0x80012430u);
        local_1d0[2] = ((u8 *)P(P(*(u32 *)0x80012434u)));
        local_1d0[3] = (u8 *)P(*(u32 *)0x80012438u);
        local_1d0[4] = ((u8 *)P(P(*(u32 *)0x8001243Cu)));
        local_1d0[5] = (u8 *)P(*(u32 *)0x80012440u);
        local_1d0[6] = (u8 *)P(*(u32 *)0x80012444u);
        local_1d0[7] = (u8 *)P(*(u32 *)0x80012448u);
        iVar8 = func_8005E240(-0x7ffedbb4,(int *)P(local_1d0),0);
        *(char *)P((*(int *)0x80088044u) + iVar6 + 0xb4) =
             *(char *)P((*(int *)0x80088044u) + iVar6 + 0xb4) + (char)iVar8;
      }
    }
    else if (iVar6 == 5) {
      func_8005AD88();
    }
    else if (iVar6 < 5) {
      func_8005B1E4();
    }
    else if (iVar6 == 99) {
      ppuVar3 = ((u32 *)0x80012560u);
      piVar4 = FRAME_ARR(int, 62, 288);
      do {
        piVar11 = piVar4;
        ppuVar9 = ppuVar3;
        puVar12 = ppuVar9[1];
        puVar13 = ppuVar9[2];
        puVar14 = ppuVar9[3];
        *piVar11 = (int)*ppuVar9;
        piVar11[1] = (int)puVar12;
        piVar11[2] = (int)puVar13;
        piVar11[3] = (int)puVar14;
        ppuVar3 = ppuVar9 + 4;
        piVar4 = piVar11 + 4;
      } while (ppuVar9 + 4 != (u32 *)P((int *)0x80012650u) /*CHECK was (u8 **)*/);
      puVar12 = ppuVar9[5];
      piVar11[4] = (*(int *)0x80012650u);
      piVar11[5] = (int)puVar12;
      iVar6 = func_8005E240(-0x7ff6a714,FRAME_ARR(int, 62, 288),0);
      iVar8 = *(int *)P((*(int *)0x80088044u) + 0x58);
      func_8004C4C8(1,*(int *)P(iVar8 + 0x18),*(int *)P(iVar8 + 0x1c),*(int *)P(iVar8 + 0x20),
                   (int)*(short *)P(iVar8 + 0x52),iVar6,0);
    }
  }
  if ((uVar1 & 0x10) == 0) {
    if ((uVar2 & 2) == 0) {
      if ((uVar2 & 1) == 0) goto LAB_8004b27c;
      iVar6 = (int)(*(short *)0x800957CCu);
      do {
        iVar6 = iVar6 + 1;
        if (0x19 < iVar6) {
          iVar6 = 0;
        }
      } while ((*(char *)P((*(int *)0x80088044u) + iVar6 + 0xb4) == '\0') && (iVar6 != (*(short *)0x800957CCu)));
    }
    else {
      iVar6 = (int)(*(short *)0x800957CCu);
      do {
        iVar6 = iVar6 + -1;
        if (iVar6 < 0) {
          iVar6 = 0x19;
        }
      } while ((*(char *)P((*(int *)0x80088044u) + iVar6 + 0xb4) == '\0') && (iVar6 != (*(short *)0x800957CCu)));
    }
    (*(short *)0x800957CCu) = (short)iVar6;
    func_8004ED58((int *)P(0x0),0xb);
  }
LAB_8004b27c:
  if (10 < (*(int *)0x80095358u)) {
    func_8004A8B8();
  }
  func_8004A1DC();
  func_80049F30(-0x94,0x69,(int)*(short *)P((*(int *)0x80088044u) + 8),(int)*(short *)P((*(int *)0x80088044u) + 10),0);
  func_8004A14C();
  func_80049CF0(-0x86,0x5c);
  uVar5 = func_8001A774(0);
  if (((uVar5 & 0x100) == 0) || (((*(u32 *)0x80095AC8u) & 5) != 0)) {
    (*(u8 *)0x8009585Du) = 0;
  }
  else {
    func_8004ABD4();
  }
  return;
}

/* PS1 0x8004B330 */
void func_8004B330(int param_1)
{
  int iVar1;
  int iVar2;
  GsIMAGE GStack_28;
  iVar2 = 4;
  iVar1 = -0x7ff41a90;
  do {
    *(u32 *)P(iVar1 + 0xc) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + -0x14;
  } while (-1 < iVar2);
  if (-1 < param_1) {
    iVar1 = func_800189C4(((u8 *)P(P(*(u32 *)0x8009537Cu))),((char *)0x800124C4u /* "chizu.tim" */));
    func_800180F8(iVar1,&GStack_28);
    func_80017EDC(iVar1);
    func_8004DC40((u16 *)P(&GStack_28),(u32 *)P((u8 *)0x800BE4F0u));
  }
  return;
}

/* PS1 0x8004B3B0 */
void func_8004B3B0(void)
{
  func_8005511C();
  return;
}

/* PS1 0x8004B3D0 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004B3D0(void)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  FRAME(RECT, 0).x = 0x3f0;
  FRAME(RECT, 0).y = 0x1ff;
  FRAME(RECT, 0).w = 0x10;
  FRAME(RECT, 0).h = 1;
  StoreImage2(&FRAME(RECT, 0),(u_long *)P((u8 *)0x800BE590u));
  DrawSync(0);
  return;
}

/* PS1 0x8004B420 */
void func_8004B420(u16 param_1,u16 param_2,u16 param_3,int param_4)
{
  (*(int *)0x800BE420u) = (*(int *)0x800BE420u) + param_4;
  (*(u16 *)0x800BE404u) = param_1;
  (*(u16 *)0x800BE406u) = param_2;
  (*(u16 *)0x800BE41Cu) = param_3;
  (*(u16 *)0x800BE41Eu) = param_3;
  GsSortSprite((GsSPRITE *)P((u32 *)0x800BE400u),((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
  return;
}

/* PS1 0x8004B470 */
void func_8004B470(int param_1,u16 param_2,u16 param_3,u16 param_4)
{
  GsOT *ot;
  int iVar1;
  iVar1 = (((u32 *)0x8008C700u))[param_1];
  *(u16 *)P(iVar1 + 0x6c) = param_2;
  ot = ((GsOT *)P(P(*(u32 *)0x80095B08u)));
  *(u16 *)P(iVar1 + 0x6e) = param_3;
  *(u16 *)P(iVar1 + 0x84) = param_4;
  *(u16 *)P(iVar1 + 0x86) = param_4;
  GsSortSprite((GsSPRITE *)P(iVar1 + 0x68),ot,0);
  return;
}

/* PS1 0x8004B4C4 */
void func_8004B4C4(short param_1,u16 param_2,int param_3)
{
  int iVar1;
  char cVar2;
  cVar2 = (*(char *)0x800BE43Eu);
  (*(u16 *)0x800BE438u) = 4;
  (*(short *)0x800BE434u) = param_1;
  (*(u16 *)0x800BE436u) = param_2;
  do {
    iVar1 = param_3 / 10;
    (*(char *)0x800BE43Eu) = cVar2 + ((char)param_3 + (char)iVar1 * -10) * '\x04';
    GsSortSprite((GsSPRITE *)P((u8 *)0x800BE430u),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    (*(short *)0x800BE434u) = (*(short *)0x800BE434u) + -6;
    param_3 = iVar1;
  } while (iVar1 != 0);
  (*(char *)0x800BE43Eu) = cVar2;
  return;
}

/* PS1 0x8004B574 */
void func_8004B574(void)
{
  u32 *puVar1;
  u32 uVar2;
  int iVar3;
  u16 *puVar4;
  GsCOORDINATE2 *pGVar5;
  int *piVar6;
  u32 *puVar7;
  int iVar8;
  int iVar9;
  iVar8 = 199;
  puVar1 = ((u32 *)0x800C01ACu);
  do {
    *puVar1 = 0;
    iVar8 = iVar8 + -1;
    puVar1 = puVar1 + -9;
  } while (-1 < iVar8);
  iVar8 = 0;
  piVar6 = ((u32 *)0x8008C768u);
  do {
    iVar9 = piVar6[1];
    if (*piVar6 != -1) {
      uVar2 = func_8004E530(*piVar6);
      iVar3 = func_80017A78(uVar2);
      *piVar6 = iVar3;
    }
    if (iVar9 != -1) {
      uVar2 = func_8004E530(iVar9);
      iVar9 = func_80017A78(uVar2);
      piVar6[1] = iVar9;
    }
    iVar8 = iVar8 + 1;
    piVar6 = piVar6 + 3;
  } while (iVar8 < 0xb);
  iVar8 = 0;
  puVar7 = ((u32 *)0x8008C810u);
  do {
    iVar8 = iVar8 + 1;
    puVar4 = (u16 *)P(func_8004E430(*puVar7));
    pGVar5 = func_80017048((u32 *)P(0x0),puVar4);
    *puVar7 = (u32)pGVar5;
    pGVar5[1].coord.t[0] = 0x50000000;
    *(u32 *)P(*puVar7 + 100) = puVar7[1];
    puVar7 = puVar7 + 2;
  } while (iVar8 < 2);
  iVar8 = 0;
  piVar6 = ((u32 *)0x8008C7ECu);
  do {
    iVar9 = piVar6[1];
    if (*piVar6 != -1) {
      uVar2 = func_8004E530(*piVar6);
      iVar3 = func_80017A78(uVar2);
      *piVar6 = iVar3;
    }
    if (iVar9 != -1) {
      uVar2 = func_8004E530(iVar9);
      iVar9 = func_80017A78(uVar2);
      piVar6[1] = iVar9;
    }
    iVar8 = iVar8 + 1;
    piVar6 = piVar6 + 3;
  } while (iVar8 < 3);
  (*(u8 *)0x800958F0u) = 1;
  return;
}

/* PS1 0x8004B6DC */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 14 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004B6DC(int param_1,u32 param_2)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  char cVar2;
  u32 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  psx_usw((u8 *)P(&FRAME(u32, 0)), (*(u32 *)0x800958FCu));
  FRAME(u32, 0) = (u32)(*(u32 *)0x800958FCu);
  psx_usw((u8 *)P(&FRAME_ARR(u8, 12, 4)), (*(u32 *)0x80095900u));
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 12, 4)) + 0)) = (*(u32 *)0x80095900u);
  uVar3 = (*(u32 *)0x80095358u);
  if ((int)(*(u32 *)0x80095358u) < 0) {
    uVar3 = (*(u32 *)0x80095358u) + 3;
  }
  iVar4 = (*(u32 *)0x80095358u) + ((int)uVar3 >> 2) * -4;
  iVar6 = iVar4 * 0x24;
  if (param_2 == 0) {
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else if ((3 < param_2) && (*(char *)P(param_1 + 0x15) == '\0')) {
    iVar5 = rand();
    cVar2 = (char)iVar5 + (char)(iVar5 / 100) * -100 + 'd';
    (((u8 *)0x8008814Au))[iVar6] = cVar2;
    (((u8 *)0x80088149u))[iVar6] = cVar2;
    (((u8 *)0x80088148u))[iVar6] = cVar2;
    func_800398FC((GsSPRITE *)P(((u32 *)0x80088134u) + iVar4 * 9),(short)*(u32 *)P(param_1 + 4),
                 (short)*(u32 *)P(param_1 + 8),(short)*(u32 *)P(param_1 + 0xc),
                 *(int *)P(param_1 + 0x18));
    if (((*(u32 *)0x80095358u) & 0xf) == 0) {
      memset((u8 *)P(&FRAME(int, 32)),'\0',0x10);
      FRAME(int, 16) = *(int *)P(param_1 + 4);
      FRAME(u32, 20) = *(u32 *)P(param_1 + 8);
      FRAME(u32, 24) = *(u32 *)P(param_1 + 0xc);
      FRAME(u32, 28) = FRAME(u32, 44);
      FRAME(int, 32) = FRAME(int, 16);
      FRAME(u32, 36) = FRAME(u32, 20);
      FRAME(u32, 40) = FRAME(u32, 24);
      func_80034914(&FRAME(int, 16),(u32 *)P(&FRAME(u32, 0)),100,10,0x1e,0x64643c);
    }
    if ((*(u32 *)0x80095358u) == ((int)(*(u32 *)0x80095358u) / 0x4f) * 0x4f) {
      memset((u8 *)P(&FRAME(int, 48)),'\0',0x10);
      FRAME(int, 32) = *(int *)P(param_1 + 4);
      FRAME(u32, 36) = *(u32 *)P(param_1 + 8);
      FRAME(u32, 40) = *(u32 *)P(param_1 + 0xc);
      FRAME(u32, 44) = FRAME(u32, 60);
      FRAME(int, 48) = FRAME(int, 32);
      FRAME(u32, 52) = FRAME(u32, 36);
      FRAME(u32, 56) = FRAME(u32, 40);
      func_8004ED58(&FRAME(int, 32),0x47);
    }
  }
  return;
}

/* PS1 0x8004B928 */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004B928(int param_1,u32 param_2)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  if (param_2 == 0) {
    FRAME(u32, 4) = CONCAT22(*(u16 *)P(param_1 + 0x20),*(u16 *)P(param_1 + 0x1c));
    FRAME(u32, 8) = CONCAT31((*(u8 *)P((u8 *)P(&FRAME(u32, 8)) + 1)),*(u8 *)P(param_1 + 0x18));
    *(int *)P(param_1 + 0x18) = (*(int *)0x80095358u);
    *(u32 *)P(param_1 + 0x1c) = FRAME(u32, 4);
    *(u32 *)P(param_1 + 0x20) = FRAME(u32, 8);
    *(u8 *)P(param_1 + 0x15) = 0;
  }
  else if (((3 < param_2) && (*(char *)P(param_1 + 0x15) == '\0')) &&
          (*(int *)P(param_1 + 0x18) <= (*(int *)0x80095358u))) {
    memset((u8 *)P(&FRAME(int, 32)),'\0',0x10);
    FRAME(int, 16) = *(int *)P(param_1 + 4);
    FRAME(u32, 20) = *(u32 *)P(param_1 + 8);
    FRAME(u32, 24) = *(u32 *)P(param_1 + 0xc);
    FRAME(u32, 28) = FRAME(u32, 44);
    FRAME(int, 32) = FRAME(int, 16);
    FRAME(u32, 36) = FRAME(u32, 20);
    FRAME(u32, 40) = FRAME(u32, 24);
    func_8004ED58(&FRAME(int, 16),*(u8 *)P(param_1 + 0x20) + 0x44);
    iVar1 = (int)*(short *)P(param_1 + 0x1c);
    if (0 < *(short *)P(param_1 + 0x1e) - iVar1) {
      iVar1 = rand();
      iVar2 = (int)*(short *)P(param_1 + 0x1e) - (int)*(short *)P(param_1 + 0x1c);
      if (iVar2 == 0) {
        trap(0x1c00);
      }
      if ((iVar2 == -1) && (iVar1 == -0x80000000)) {
        trap(0x1800);
      }
      iVar1 = iVar1 % iVar2 + (int)*(short *)P(param_1 + 0x1c);
    }
    *(int *)P(param_1 + 0x18) = (*(int *)0x80095358u) + iVar1;
  }
  return;
}

/* PS1 0x8004BAC4 */
void func_8004BAC4(int param_1,int param_2)
{
  short sVar1;
  u16 uVar2;
  s32 lVar3;
  int iVar4;
  int iVar5;
  GsCOORDINATE2 *p_Var6;
  int iVar7;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  GsCOORDINATE2 *pGVar8;
  int *piVar9;
  u32 uVar10;
  piVar9 = (int *)P(param_1 + 0x18);
  if (param_2 == 1) {
    func_80019BAC(*(int *)P(param_1 + 0x18));
    func_80017B28(*(int *)P(param_1 + 0x18));
  }
  else if (param_2 == 0) {
    iVar5 = *(int *)P(param_1 + 0x1c);
    uVar10 = *(u32 *)P(param_1 + 0x18);
    if (10 < iVar5) {
      AdtPrintf(((char *)0x80012658u /* "unknown door type %d" */),iVar5,in_a2,in_a3);
      iVar5 = 0;
    }
    *(u8 *)P(param_1 + 0x15) = 0;
    *(u16 *)P(param_1 + 0x1c) = 0;
    *(char *)P(param_1 + 0x20) = (char)iVar5;
    iVar5 = func_80017A78(0);
    *(int *)P(param_1 + 0x18) = iVar5;
    *(u32 *)P(iVar5 + 0x18) = *(u32 *)P(param_1 + 4);
    *(u32 *)P(*(int *)P(param_1 + 0x18) + 0x1c) = *(u32 *)P(param_1 + 8);
    *(u32 *)P(*(int *)P(param_1 + 0x18) + 0x20) = *(u32 *)P(param_1 + 0xc);
    *(u16 *)P(*(int *)P(param_1 + 0x18) + 0x50) = 0;
    *(short *)P(*(int *)P(param_1 + 0x18) + 0x52) = (short)uVar10;
    *(u16 *)P(*(int *)P(param_1 + 0x18) + 0x54) = 0;
    Coord_ApplyRotation(((u32 *)P(*(u32 *)P(param_1 + 0x18))));
  }
  else if (param_2 == 2) {
    func_80019BAC(*(int *)P(param_1 + 0x18));
  }
  else if (param_2 == 3) {
    iVar5 = func_80019A74(*(int *)P(param_1 + 0x18));
    iVar5 = (int)(short)iVar5;
    (((u16 *)0x800B9D74u))[iVar5 * 0x3c] = 0;
    sVar1 = *(short *)P(((u8 *)0x8008C770u) + (u32)*(u8 *)P(param_1 + 0x20) * 0xc);
    (((u16 *)0x800B9D78u))[iVar5 * 0x3c] = 0;
    (((u16 *)0x800B9D76u))[iVar5 * 0x3c] = (short)(-(int)sVar1 / 2);
    sVar1 = *(short *)P(((u8 *)0x8008C770u) + (u32)*(u8 *)P(param_1 + 0x20) * 0xc);
    (((u32 *)0x800B9D84u))[iVar5 * 0x1e] = 2;
    *(u16 *)P(((u8 *)0x800B9D82u) + iVar5 * 0x78) = 8;
    (((u16 *)0x800B9D7Eu))[iVar5 * 0x3c] = sVar1;
    uVar2 = (u16)(((int)sVar1 / 3) * 0x10000 >> 0xf);
    (((u16 *)0x800B9D7Cu))[iVar5 * 0x3c] = uVar2;
    (((u16 *)0x800B9D80u))[iVar5 * 0x3c] = uVar2;
    *(u16 *)P(param_1 + 0x1c) = 0;
  }
  else {
    if (*(char *)P(param_1 + 0x15) == '\0') {
      if (((int)*(short *)P(*piVar9 + 0x5a) & 0x8000U) != 0) {
        iVar5 = func_80019FE8(*piVar9,0xffff);
        iVar5 = (int)(short)iVar5;
        if ((((u32 *)0x800B9D84u))[iVar5 * 0x1e] != 2) {
          lVar3 = ratan2((((u32 *)0x800B9D6Cu))[iVar5 * 0x1e] - *(int *)P(*piVar9 + 0x20),
                         (((u32 *)0x800B9D64u))[iVar5 * 0x1e] - *(int *)P(*piVar9 + 0x18));
          iVar4 = lVar3 + *(short *)P(*piVar9 + 0x52);
          iVar7 = iVar4 + 0x2000;
          iVar5 = iVar7;
          if (iVar7 < 0) {
            iVar5 = iVar4 + 0x2fff;
          }
          uVar2 = 0x40;
          if (0x800 < iVar7 + (iVar5 >> 0xc) * -0x1000) {
            uVar2 = 0xffc0;
          }
          *(u16 *)P(param_1 + 0x1e) = uVar2;
          *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
          if (*(short *)P(param_1 + 0x1c) == 0) {
            func_8004ED58((int *)P(*piVar9 + 0x18),0x40);
          }
        }
      }
    }
    else if (*(char *)P(param_1 + 0x15) == '\x01') {
      iVar5 = (int)*(short *)P(param_1 + 0x1c);
      if (iVar5 < 0) {
        iVar5 = -iVar5;
      }
      if (iVar5 < 0x3c0) {
        *(short *)P(param_1 + 0x1c) = *(short *)P(param_1 + 0x1c) + *(short *)P(param_1 + 0x1e);
      }
      else {
        *(u8 *)P(param_1 + 0x15) = 0;
      }
    }
    iVar5 = (int)*(short *)P(param_1 + 0x1c);
    if (iVar5 < 0) {
      iVar5 = -iVar5;
    }
    pGVar8 = (GsCOORDINATE2 *)P((((u32 *)0x8008C768u))[(u32)*(u8 *)P(param_1 + 0x20) * 3]);
    iVar5 = (int)*(short *)P(((u8 *)0x8008C770u) + (u32)*(u8 *)P(param_1 + 0x20) * 0xc) -
            (*(short *)P(((u8 *)0x8008C770u) + (u32)*(u8 *)P(param_1 + 0x20) * 0xc) * iVar5) / 0x2800;
    if (pGVar8 != (GsCOORDINATE2 *)P(0xffffffff)) {
      p_Var6 = (GsCOORDINATE2 *)P(*piVar9);
      (pGVar8->coord).t[0] = -iVar5;
      (pGVar8->coord).t[1] = 0;
      (pGVar8->coord).t[2] = 0;
      pGVar8->super = p_Var6;
      *(u16 *)P((int)&pGVar8[1].flg + 2) = *(u16 *)P(param_1 + 0x1c);
      Coord_ApplyRotation((u32 *)P(pGVar8));
      func_80016878(pGVar8);
    }
    pGVar8 = (GsCOORDINATE2 *)P((((u32 *)0x8008C76Cu))[(u32)*(u8 *)P(param_1 + 0x20) * 3]);
    if (pGVar8 != (GsCOORDINATE2 *)P(0xffffffff)) {
      p_Var6 = (GsCOORDINATE2 *)P(*piVar9);
      (pGVar8->coord).t[0] = iVar5;
      (pGVar8->coord).t[1] = 0;
      (pGVar8->coord).t[2] = 0;
      pGVar8->super = p_Var6;
      *(short *)P((int)&pGVar8[1].flg + 2) = -*(short *)P(param_1 + 0x1c);
      Coord_ApplyRotation((u32 *)P(pGVar8));
      func_80016878(pGVar8);
    }
  }
  return;
}

/* PS1 0x8004BEF8 */
void func_8004BEF8(int param_1,int param_2)
{
  u8 bVar1;
  short sVar2;
  int iVar3;
  u32 uVar4;
  GsCOORDINATE2 *p_Var5;
  u16 uVar6;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  u32 uVar7;
  GsCOORDINATE2 *pGVar8;
  int *piVar9;
  piVar9 = (int *)P(param_1 + 0x18);
  if (param_2 == 1) {
    func_80019BAC(*(int *)P(param_1 + 0x18));
    func_80017B28(*(int *)P(param_1 + 0x18));
  }
  else if (param_2 == 0) {
    iVar3 = *(int *)P(param_1 + 0x1c);
    uVar7 = *(u32 *)P(param_1 + 0x18);
    if (2 < iVar3) {
      AdtPrintf(((char *)0x80012670u /* "unknown pitfall type %d" */),iVar3,in_a2,in_a3);
      iVar3 = 0;
    }
    *(u8 *)P(param_1 + 0x15) = 0;
    *(u16 *)P(param_1 + 0x1c) = 0;
    *(char *)P(param_1 + 0x1e) = (char)iVar3;
    iVar3 = func_80017A78(0);
    *(int *)P(param_1 + 0x18) = iVar3;
    *(u32 *)P(iVar3 + 0x18) = *(u32 *)P(param_1 + 4);
    *(u32 *)P(*(int *)P(param_1 + 0x18) + 0x1c) = *(u32 *)P(param_1 + 8);
    *(u32 *)P(*(int *)P(param_1 + 0x18) + 0x20) = *(u32 *)P(param_1 + 0xc);
    *(u16 *)P(*(int *)P(param_1 + 0x18) + 0x50) = 0;
    *(short *)P(*(int *)P(param_1 + 0x18) + 0x52) = (short)uVar7;
    *(u16 *)P(*(int *)P(param_1 + 0x18) + 0x54) = 0;
    Coord_ApplyRotation(((u32 *)P(*(u32 *)P(param_1 + 0x18))));
  }
  else if (param_2 == 2) {
    func_80019BAC(*(int *)P(param_1 + 0x18));
  }
  else if (param_2 == 3) {
    sVar2 = *(short *)P(((u8 *)0x8008C7F4u) + (u32)*(u8 *)P(param_1 + 0x1e) * 0xc);
    iVar3 = func_80019A74(*(int *)P(param_1 + 0x18));
    iVar3 = (int)(short)iVar3;
    (((u16 *)0x800B9D74u))[iVar3 * 0x3c] = 0;
    (((u16 *)0x800B9D76u))[iVar3 * 0x3c] = 0;
    (((u16 *)0x800B9D78u))[iVar3 * 0x3c] = 0;
    (((u32 *)0x800B9D84u))[iVar3 * 0x1e] = 2;
    *(u16 *)P(((u8 *)0x800B9D82u) + iVar3 * 0x78) = 8;
    (((u16 *)0x800B9D7Cu))[iVar3 * 0x3c] = sVar2;
    uVar6 = (u16)(((int)sVar2 / 3) * 0x10000 >> 0xf);
    (((u16 *)0x800B9D80u))[iVar3 * 0x3c] = uVar6;
    (((u16 *)0x800B9D7Eu))[iVar3 * 0x3c] = uVar6;
  }
  else {
    bVar1 = *(u8 *)P(param_1 + 0x15);
    if (bVar1 == 1) {
      sVar2 = *(short *)P(param_1 + 0x1c) + 0xaa;
      *(short *)P(param_1 + 0x1c) = sVar2;
      if (0x3ff < sVar2) {
        *(u16 *)P(param_1 + 0x1c) = 0x400;
        *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
      }
    }
    else if ((((bVar1 < 2) && (bVar1 == 0)) && (((int)*(short *)P(*piVar9 + 0x5a) & 0x8000U) != 0))
            && (iVar3 = func_80019FE8(*piVar9,0xffff), (((u32 *)0x800B9D84u))[(short)iVar3 * 0x1e] != 2)) {
      *(char *)P(param_1 + 0x15) = *(char *)P(param_1 + 0x15) + '\x01';
      func_8004ED58((int *)P(*piVar9 + 0x18),0x40);
    }
    uVar4 = (u32)*(u8 *)P(param_1 + 0x1e);
    pGVar8 = (GsCOORDINATE2 *)P((((u32 *)0x8008C7ECu))[uVar4 * 3]);
    sVar2 = *(short *)P(((u8 *)0x8008C7F4u) + uVar4 * 0xc);
    if (pGVar8 != (GsCOORDINATE2 *)P(0xffffffff)) {
      p_Var5 = (GsCOORDINATE2 *)P(*piVar9);
      (pGVar8->coord).t[0] = -(int)sVar2;
      (pGVar8->coord).t[1] = 0;
      (pGVar8->coord).t[2] = 0;
      pGVar8->super = p_Var5;
      pGVar8[1].coord.m[0][0] = *(short *)P(param_1 + 0x1c);
      Coord_ApplyRotation((u32 *)P(pGVar8));
      func_80016878(pGVar8);
      uVar4 = (u32)*(u8 *)P(param_1 + 0x1e);
    }
    pGVar8 = (GsCOORDINATE2 *)P((((u32 *)0x8008C7F0u))[uVar4 * 3]);
    if (pGVar8 != (GsCOORDINATE2 *)P(0xffffffff)) {
      p_Var5 = (GsCOORDINATE2 *)P(*piVar9);
      (pGVar8->coord).t[0] = (int)sVar2;
      (pGVar8->coord).t[1] = 0;
      (pGVar8->coord).t[2] = 0;
      pGVar8->super = p_Var5;
      pGVar8[1].coord.m[0][0] = -*(short *)P(param_1 + 0x1c);
      Coord_ApplyRotation((u32 *)P(pGVar8));
      func_80016878(pGVar8);
    }
  }
  return;
}

