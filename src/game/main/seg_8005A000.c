/* MAIN.EXE 0x8005A000-0x8005C000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8005A668 */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 * func_8005A668(int param_1,char *param_2)
{
  u8 __frame[8416] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *puVar1;
  s32 *rslt;
  u32 in_a3 = 0;  /*CHECK register input*/
  char *pcVar2;
  if (param_1 == 0) {
    sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x800959E4u),((u8 *)P(P(*(u32 *)0x8009537Cu))),param_2);
    puVar1 = func_80018640(FRAME_ARR(char, 200, 0));
    return puVar1;
  }
  pcVar2 = (char *)P(0x0);
  puVar1 = Mem_Alloc(0x2000);
  MemCardAccept(0);
  rslt = &FRAME(int, 8396);
  MemCardSync(0,&FRAME(s32, 8392),rslt);
  if ((FRAME(int, 8396) == 0) || (FRAME(int, 8396) == 3)) {
    sprintf(FRAME_ARR(char, 200, 0),((char *)0x800959ECu),((u8 *)P(P(*(u32 *)0x800959E0u))),(*(int *)0x80095774u),param_2);
    in_a3 = 0;
    MemCardReadFile(0,FRAME_ARR(char, 200, 0),FRAME_ARR(u32, 128, 200),0,0x2000);
    rslt = &FRAME(int, 8396);
    MemCardSync(0,&FRAME(s32, 8392),rslt);
    if (FRAME(int, 8396) == 0) {
      rslt = (s32 *)P(0x1e00);
      memcpy((u8 *)P(puVar1),FRAME_ARR(u8, 7680, 712),0x1e00);
      goto LAB_8005a778;
    }
    pcVar2 = ((char *)0x80013820u /* "file read error" */);
  }
  else {
    pcVar2 = ((char *)0x800137E4u /* "card error %d" */);
  }
  Mem_Free(P((int)puVar1));
  puVar1 = (u32 *)P(0x0);
LAB_8005a778:
  if (pcVar2 == (char *)P(0x0)) {
    return puVar1;
  }
  AdtPrintf(pcVar2,FRAME(int, 8396),rslt,in_a3);
  return puVar1;
}

/* PS1 0x8005A7A8 */
/*CHECK 11 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8005A7A8(int param_1)
{
  u8 __frame[1296] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *pbVar1;
  u32 uVar2;
  u8 *pbVar3;
  char *param0;
  int iVar4;
  u8 *local_510;
  u8 *local_508;
  u8 *local_500;
  u8 *local_4f0;
  u8 *local_4e8;
  param0 = FRAME_ARR(char, 1104, 168);
  pbVar3 = ((u8 *)0x80011EB0u);
  local_510 = ((u8 *)P(P(*(u32 *)0x80013830u)));
  FRAME(u32, 4) = (*(u32 *)0x80013834u);
  local_508 = ((u8 *)P(P(*(u32 *)0x80013838u)));
  FRAME(u32, 12) = (*(u32 *)0x8001383Cu);
  local_500 = ((u8 *)P(P(*(u32 *)0x80013840u)));
  FRAME(u32, 20) = (*(u32 *)0x80013844u);
  FRAME(u32, 24) = (*(u32 *)0x80013848u);
  FRAME(u32, 28) = (*(u32 *)0x8001384Cu);
  local_4f0 = ((u8 *)P(P(*(u32 *)0x8001385Cu)));
  FRAME(u32, 36) = (*(u32 *)0x80013860u);
  local_4e8 = ((u8 *)P(P(*(u32 *)0x80013864u)));
  FRAME(u32, 44) = (*(u32 *)0x80013868u);
  FRAME(u32, 48) = (*(u32 *)0x8001386Cu);
  FRAME(u32, 52) = (*(u32 *)0x80013870u);
  for (iVar4 = 0; iVar4 < 0xb; iVar4 = iVar4 + 1) {
    uVar2 = (u32)*pbVar3;
    pbVar1 = pbVar3 + 4;
    pbVar3 = pbVar3 + 0x1c;
    sprintf(param0,((char *)0x80095A14u),uVar2,((char *)P(*(u32 *)P(pbVar1))));
    FRAME_ARR(int, 28, 56)[uVar2 * 2] = (int)param0;
    param0 = param0 + 100;
    FRAME_ARR(int, 28, 56)[uVar2 * 2 + 1] = iVar4;
  }
  FRAME_ARR(int, 28, 56)[iVar4 * 2] = (int)((u8 *)0x80095A1Cu);
  FRAME_ARR(int, 28, 56)[iVar4 * 2 + 1] = 0xb;
  FRAME_ARR(int, 28, 56)[(iVar4 + 1) * 2] = 0;
  do {
    iVar4 = func_8005E240(-0x7ffec78c,(int *)P(&local_510),0);
    *(char *)P(param_1 + 0x5e) = (char)iVar4;
    iVar4 = func_8005E240(-0x7ffec77c,(int *)P(&local_4f0),0);
    *(char *)P(param_1 + 4) = (char)iVar4;
    uVar2 = func_8005E240(-0x7ffec76c,FRAME_ARR(int, 28, 56),0);
    *(char *)P(param_1 + 5) = (char)uVar2;
  } while (10 < (uVar2 & 0xff));
  return;
}

/* PS1 0x8005A948 */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8005A948(void)
{
  u8 __frame[7360] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *ppuVar1;  /* was T**: elements are PS1 addresses */
  int iVar2;
  int iVar3;
  u32 *ppuVar4;  /* was T**: elements are PS1 addresses */
  int *piVar5;
  int *piVar6;
  u32 uVar7;
  u32 *puVar8;
  u32 *puVar9;
  u32 *puVar10;
  u8 *puVar11;
  u8 *puVar12;
  u32 uVar13;
  u8 *puVar14;
  u32 uVar15;
  char *pcVar16;
  u32 *puVar17;
  ppuVar1 = ((u32 *)0x80013968u);
  piVar6 = FRAME_ARR(int, 38, 0);
  do {
    piVar5 = piVar6;
    ppuVar4 = ppuVar1;
    puVar11 = ppuVar4[1];
    puVar12 = ppuVar4[2];
    puVar14 = ppuVar4[3];
    *piVar5 = (int)*ppuVar4;
    piVar5[1] = (int)puVar11;
    piVar5[2] = (int)puVar12;
    piVar5[3] = (int)puVar14;
    ppuVar1 = ppuVar4 + 4;
    piVar6 = piVar5 + 4;
  } while (ppuVar4 + 4 != (u32 *)P((int *)0x800139F8u) /*CHECK was (u8 **)*/);
  puVar11 = ppuVar4[5];
  piVar5[4] = (*(int *)0x800139F8u);
  piVar5[5] = (int)puVar11;
  ppuVar1 = ((u32 *)0x80013A00u);
  piVar6 = FRAME_ARR(int, 10, 152);
  do {
    piVar5 = piVar6;
    ppuVar4 = ppuVar1;
    puVar11 = ppuVar4[1];
    puVar12 = ppuVar4[2];
    puVar14 = ppuVar4[3];
    *piVar5 = (int)*ppuVar4;
    piVar5[1] = (int)puVar11;
    piVar5[2] = (int)puVar12;
    piVar5[3] = (int)puVar14;
    ppuVar1 = ppuVar4 + 4;
    piVar6 = piVar5 + 4;
  } while (ppuVar4 + 4 != (u32 *)P((int *)0x80013A20u) /*CHECK was (u8 **)*/);
  puVar11 = ppuVar4[5];
  piVar5[4] = (*(int *)0x80013A20u);
  piVar5[5] = (int)puVar11;
  piVar6 = FRAME_ARR(int, 36, 192);
  ppuVar1 = ((u32 *)0x80013ADCu);
  do {
    puVar11 = ppuVar1[1];
    puVar12 = ppuVar1[2];
    puVar14 = ppuVar1[3];
    *piVar6 = (int)*ppuVar1;
    piVar6[1] = (int)puVar11;
    piVar6[2] = (int)puVar12;
    piVar6[3] = (int)puVar14;
    ppuVar1 = ppuVar1 + 4;
    piVar6 = piVar6 + 4;
  } while (ppuVar1 != (u32 *)P((char *)0x80013B6Cu /* "file option" */) /*CHECK was (u8 **)*/);
  iVar2 = func_8005E240(-0x7ffec494,FRAME_ARR(int, 38, 0),0);
  uVar7 = (u32)(short)iVar2;
  if (uVar7 == 0xffffffff) {
    return;
  }
  if (0xc < uVar7) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar7) {
  case 0:
    iVar2 = func_8005E240(-0x7ffec470,FRAME_ARR(int, 10, 152),3);
    if (iVar2 != -1) {
      pcVar16 = (char *)P(func_8005E240(-0x7ffec464,FRAME_ARR(int, 36, 192),0x10));
      if (pcVar16 != (char *)P(0xffffffff)) {
        func_8003C02C((u8 *)P(FRAME_ARR(u32, 264, 336)),5000);
        func_8003C644(FRAME_ARR(u32, 500, 5336),2000);
        func_8005A140(iVar2,pcVar16,(u8 *)P(FRAME_ARR(u32, 264, 336)),7000);
      }
    }
    break;
  case 1:
    iVar2 = func_8005E240(-0x7ffec488,FRAME_ARR(int, 10, 152),3);
    if (iVar2 == -1) {
      return;
    }
    iVar3 = func_8005E240(-0x7ffec47c,FRAME_ARR(int, 36, 192),0x10);
    if (iVar3 == -1) {
      return;
    }
    func_8003C28C((u8)iVar2);
    goto LAB_8005ad60;
  case 2:
    func_8004E600();
    break;
  case 3:
    (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) ^ 1;
    break;
  case 4:
    puVar17 = ((u32 *)0x80013BA8u);
    puVar9 = FRAME_ARR(u32, 264, 336);
    do {
      puVar10 = puVar9;
      puVar8 = puVar17;
      uVar7 = puVar8[1];
      uVar13 = puVar8[2];
      uVar15 = puVar8[3];
      *puVar10 = *puVar8;
      puVar10[1] = uVar7;
      puVar10[2] = uVar13;
      puVar10[3] = uVar15;
      puVar17 = puVar8 + 4;
      puVar9 = puVar10 + 4;
    } while (puVar8 + 4 != ((u32 *)0x80013BC8u));
    uVar7 = puVar8[5];
    uVar13 = puVar8[6];
    puVar10[4] = (*(u32 *)0x80013BC8u);
    puVar10[5] = uVar7;
    puVar10[6] = uVar13;
    func_8004DFBC(FRAME_ARR(u32, 264, 336)[(*(int *)0x80095774u)],1);
    break;
  case 5:
    func_8004EBE8();
    break;
  case 6:
    func_8004DB78();
    break;
  case 7:
    func_80050104();
    break;
  case 8:
    func_800501B4();
    break;
  case 9:
    uVar7 = 0;
    pcVar16 = FRAME_ARR(char, 3944, 1392);
    puVar17 = FRAME_ARR(u32, 264, 336);
    do {
      sprintf(pcVar16,((u8 *)0x800959C4u),uVar7);
      *puVar17 = (u32)pcVar16;
      puVar17[1] = uVar7;
      puVar17 = puVar17 + 2;
      uVar7 = uVar7 + 1;
      pcVar16 = pcVar16 + 5;
    } while ((int)uVar7 < 0x83);
    FRAME_ARR(u32, 264, 336)[uVar7 * 2] = 0;
    uVar7 = func_8005E240(-0x7ffec75c,(int *)P(FRAME_ARR(u32, 264, 336)),0);
    func_8004E74C(uVar7);
    break;
  case 10:
    (*(u16 *)0x80095678u) = 3;
    (*(u8 *)0x80010058u) = 0;
    break;
  case 0xb:
    (*(u16 *)0x80095678u) = 1;
    (*(u8 *)0x80010058u) = 1;
    break;
  case 0xc:
    ppuVar1 = ((u32 *)0x80013BD4u);
    puVar17 = FRAME_ARR(u32, 264, 336);
    do {
      puVar9 = puVar17;
      ppuVar4 = ppuVar1;
      puVar11 = ppuVar4[1];
      puVar12 = ppuVar4[2];
      puVar14 = ppuVar4[3];
      *puVar9 = (u32)*ppuVar4;
      puVar9[1] = (u32)puVar11;
      puVar9[2] = (u32)puVar12;
      puVar9[3] = (u32)puVar14;
      ppuVar1 = ppuVar4 + 4;
      puVar17 = puVar9 + 4;
    } while (ppuVar4 + 4 != (u32 *)P((u32 *)0x80013BF4u) /*CHECK was (u8 **)*/);
    puVar11 = ppuVar4[5];
    puVar9[4] = (*(u32 *)0x80013BF4u);
    puVar9[5] = (u32)puVar11;
    uVar7 = func_8005E240(-0x7ffec404,(int *)P(FRAME_ARR(u32, 264, 336)),0);
    if ((int)uVar7 < 0) {
      return;
    }
    (*(u8 *)0x80010006u) = (u8)uVar7;
    (*(u32 *)0x80095AC8u) = (*(u32 *)0x80095AC8u) & 0xfffffff7;
    func_8003C200(uVar7 & 0xff);
LAB_8005ad60:
    func_8003BBA4(0);
  }
  return;
}

/* PS1 0x8005AD88 */
/*CHECK 6 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8005AD88(void)
{
  u8 __frame[120] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 *ppuVar2;  /* was T**: elements are PS1 addresses */
  u32 uVar3;
  u16 *puVar4;
  u32 *puVar5;
  char *pcVar6;
  u8 *puVar7;
  u8 *puVar8;
  u32 uVar9;
  u8 *puVar10;
  u32 uVar11;
  u8 *puVar12;
  puVar5 = FRAME_ARR(u32, 20, 0);
  ppuVar2 = ((u32 *)0x80013C38u);
  do {
    puVar7 = *ppuVar2;
    puVar8 = ppuVar2[1];
    puVar10 = ppuVar2[2];
    puVar12 = ppuVar2[3];
    *puVar5 = (u32)puVar7;
    puVar5[1] = (u32)puVar8;
    puVar5[2] = (u32)puVar10;
    puVar5[3] = (u32)puVar12;
    ppuVar2 = ppuVar2 + 4;
    puVar5 = puVar5 + 4;
  } while (ppuVar2 != (u32 *)P((char *)0x80013C88u /* "stage option" */) /*CHECK was (u8 **)*/);
  uVar3 = func_8005E240(-0x7ffec378,(int *)P(FRAME_ARR(u32, 20, 0)),0);
  if (5 < uVar3) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar3) {
  case 0:
    func_80051FAC();
    goto switchD_8005ae08_default;
  case 1:
    func_8005A7A8(-0x7fff0000);
    func_8004E7BC(0x11);
    goto switchD_8005ae08_default;
  case 2:
    func_8004DBE8(FRAME_ARR(u8, 4, 80));
    puVar4 = func_8004DA18(FRAME_ARR(u8, 4, 80),(u16)(*(u8 *)0x80010005u));
    FRAME(u32, 96) = psx_ulw((void *)P(puVar4));
    uVar9 = psx_ulw((void *)P((puVar4 + 2)));
    uVar11 = psx_ulw((void *)P((puVar4 + 4)));
    psx_usw((u8 *)P(&FRAME(u32, 96)), FRAME(u32, 96));
    psx_usw((u8 *)P(&FRAME(u32, 100)), uVar9);
    FRAME(u32, 100) = (u32)uVar9;
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 104)), uVar11);
    if (((*(u32 *)0x80095AC8u) & 8) == 0) {
      pcVar6 = ((u8 *)0x800959B8u);
    }
    else {
      pcVar6 = ((char *)0x80013D10u /* "(by rnd.)" */);
    }
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 104)) + 0)) = uVar11;
    AdtPrintf(((char *)0x80013C98u /* "layout no      %3d%s\nundet. kill(s) %3d\ndet. kill(s)   %3d\nspotted        %3d\ninnocents      %3d\nscore          %3d\n" */)
                 ,(*(u8 *)0x80010006u) + 1,pcVar6,(u32)FRAME(u8, 84));
    goto switchD_8005ae08_default;
  case 3:
    (*(u8 *)0x8001005Eu) = 0;
    break;
  case 4:
    (*(u8 *)0x8001005Eu) = 1;
    break;
  case 5:
    (*(u8 *)0x8001005Eu) = 2;
  }
  func_80050104();
switchD_8005ae08_default:
  return;
}

/* PS1 0x8005AF30 */
void func_8005AF30(void)
{
  int iVar1;
  u16 uVar2;
  u16 uVar3;
  int iVar4;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  int local_18;
  int local_14;
  int local_10;
  local_18 = *((int *)P(*(u32 *)P((*(int *)0x8009590Cu) + 0x38))) / 1000;
  local_14 = *(int *)P(*(int *)P((*(int *)0x8009590Cu) + 0x38) + 4) / 1000;
  local_10 = *(int *)P(*(int *)P((*(int *)0x8009590Cu) + 0x38) + 8) / 1000;
  func_80016660(-2);
  while( true ) {
    func_80017804();
    /* (*(u8 *)0x8007B94Cu)(...): debug text, arguments not recovered */
    /* (*(u8 *)0x8007B94Cu)(...): debug text, arguments not recovered */
    /* (*(u8 *)0x8007B94Cu)(...): debug text, arguments not recovered */
    /* (*(u8 *)0x8007B94Cu)(...): debug text, arguments not recovered */
    FntFlush(-1);
    func_80016660(-2);
    uVar2 = func_8001A890(0);
    if ((uVar2 & 0x100) != 0) break;
    if ((uVar2 & 0x800) != 0) goto LAB_8005b0ec;
    if ((uVar2 & 0x1000) != 0) {
      local_18 = local_18 + -1;
    }
    if ((uVar2 & 0x4000) != 0) {
      local_18 = local_18 + 1;
    }
    if ((uVar2 & 0x2000) != 0) {
      local_10 = local_10 + -1;
    }
    if ((uVar2 & 0x8000) != 0) {
      local_10 = local_10 + 1;
    }
    if ((uVar2 & 4) != 0) {
      local_14 = local_14 + -1;
    }
    if ((uVar2 & 1) != 0) {
      local_14 = local_14 + 1;
    }
  }
  if ((uVar2 & 0x800) != 0) {
LAB_8005b0ec:
    local_18 = local_18 * 1000;
    local_10 = local_10 * 1000;
    iVar4 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),local_18,local_14 * 1000,local_10,1);
    iVar1 = (*(int *)0x8009590Cu);
    if (iVar4 != -0x80000000) {
      *((int *)P(*(u32 *)P((*(int *)0x8009590Cu) + 0x38))) = local_18;
      (*(s32 *)0x800B5CD8u) = local_18;
      (*(int *)0x800B5CE4u) = local_18;
      *(int *)P(*(int *)P(iVar1 + 0x38) + 4) = iVar4;
      (*(s32 *)0x800B5CDCu) = iVar4;
      (*(int *)0x800B5CE8u) = iVar4;
      *(int *)P(*(int *)P(iVar1 + 0x38) + 8) = local_10;
      (*(s32 *)0x800B5CE0u) = local_10;
      (*(int *)0x800B5CECu) = local_10;
      GsSetRefView2((GsRVIEW2 *)P((int *)0x800B5CD8u));
    }
  }
  do {
    uVar3 = func_8001A890(0);
  } while (CONCAT22(extraout_var,uVar3) != 0);
  func_80017804();
  return;
}

/* PS1 0x8005B1E4 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8005B1E4(void)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *ppuVar1;  /* was T**: elements are PS1 addresses */
  int *piVar2;
  u32 *ppuVar3;  /* was T**: elements are PS1 addresses */
  int iVar4;
  int *piVar5;
  u8 *puVar6;
  u8 *puVar7;
  u8 *puVar8;
  ppuVar1 = ((u32 *)0x80013D8Cu);
  piVar2 = FRAME_ARR(int, 14, 0);
  do {
    piVar5 = piVar2;
    ppuVar3 = ppuVar1;
    puVar6 = ppuVar3[1];
    puVar7 = ppuVar3[2];
    puVar8 = ppuVar3[3];
    *piVar5 = (int)*ppuVar3;
    piVar5[1] = (int)puVar6;
    piVar5[2] = (int)puVar7;
    piVar5[3] = (int)puVar8;
    ppuVar1 = ppuVar3 + 4;
    piVar2 = piVar5 + 4;
  } while (ppuVar3 + 4 != (u32 *)P((int *)0x80013DBCu) /*CHECK was (u8 **)*/);
  puVar6 = ppuVar3[5];
  piVar5[4] = (*(int *)0x80013DBCu);
  piVar5[5] = (int)puVar6;
  iVar4 = func_8005E240(-0x7ffec23c,FRAME_ARR(int, 14, 0),0);
  if (iVar4 == 1) {
    func_8005AF30();
  }
  else if (iVar4 < 2) {
    if (iVar4 == 0) {
      iVar4 = (*(int *)0x80095774u) * 0x1c;
      *(u32 *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x18) = *(u32 *)P(((u8 *)0x80011EBCu) + iVar4)
      ;
      *(int *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x1c) = *(int *)P(((u8 *)0x80011EC0u) + iVar4) + -10000;
      *(u32 *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x20) = *(u32 *)P(((u8 *)0x80011EC4u) + iVar4)
      ;
      (*(int *)0x80095B30u) = (*(int *)0x8009538Cu);
      (*(u8 *)0x80088051u) = 1;
      *(int *)P((*(int *)0x80088044u) + 0x34) = (*(int *)0x8009538Cu);
      (*(u32 *)0x80095B2Cu) = *(u32 *)P((*(int *)0x80095B30u) + 4);
      *(u32 *)P((*(int *)0x80088044u) + 0x30) = (*(u32 *)0x80095B2Cu);
    }
  }
  else if (iVar4 == 2) {
    func_8003BBA4(1);
    func_8004CCFC();
  }
  else if (iVar4 == 3) {
    *(u16 *)P((*(int *)0x80088044u) + 8) = *(u16 *)P((*(int *)0x80088044u) + 10);
    (*(u16 *)0x80095668u) = 0;
    *(u16 *)P((*(int *)0x80088044u) + 2) = 0;
  }
  return;
}

