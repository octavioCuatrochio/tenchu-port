/* MAIN.EXE 0x80058000-0x8005A000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80058D0C */
u32 func_80058D0C(int param_1)
{
  short sVar1;
  int iVar2;
  u32 uVar3;
  func_80059150(0);
  uVar3 = (int)(((*(u16 *)0x80095986u) - 10) * 0x10000) >> 0x10;
  if (0x3e < uVar3) {
override_jmp_80058d58_case_3:
    uVar3 = func_80058FF0((short *)P((u16 *)0x80095986u),((short *)0x80095988u));
    if ((uVar3 & 0xffff) == 0) {
      (*(short *)0x80095988u) = 0;
      func_80059150(1);
      if ((short)(*(u16 *)0x80095986u) < 0) {
        (*(u16 *)0x80095986u) = 3;
        return 1;
      }
      (*(u16 *)0x80095986u) = 3;
      return 0xffffffff;
    }
    goto LAB_80058fc0;
  }
                    /* WARNING: Switch is manually overridden */
  switch(uVar3) {
  case 0:
    (*(short *)0x80095988u) = 0x18;
    break;
  case 1:
  case 0xb:
    (*(u16 *)0x80095986u) = 0xffff;
    break;
  default:
    goto override_jmp_80058d58_case_3;
  case 10:
    (*(short *)0x80095988u) = 0x19;
    break;
  case 0x1e:
    (*(u16 *)0x80095986u) = 0x2b;
    break;
  case 0x21:
    iVar2 = func_80055840(((u8 *)P(P(*(u32 *)0x80095970u))));
    if ((short)iVar2 == 0) {
      (*(u16 *)0x80095986u) = 0x3c;
      break;
    }
    if ((short)iVar2 == 5) {
      (*(u16 *)0x80095986u) = 0x32;
      break;
    }
  case 2:
  case 0xc:
  case 0x1d:
    (*(u16 *)0x80095986u) = 0;
    break;
  case 0x28:
    (*(short *)0x80095988u) = 7;
  case 0x1f:
  case 0x20:
  case 0x29:
  case 0x2a:
  case 0x35:
  case 0x36:
    (*(u16 *)0x80095986u) = (*(u16 *)0x80095986u) + 1;
    break;
  case 0x2b:
    func_8005545C(0,((u8 *)P(P(*(u32 *)0x80095970u))),(u8 *)P((u32 *)0x80010000u),0x800,0);
    iVar2 = func_8005545C(0,((u8 *)P(P(*(u32 *)0x80095970u))),(u8 *)P((u32 *)0x80010000u),0x800,1);
    if ((short)iVar2 == 0) {
LAB_80058f18:
      (*(u16 *)0x80095986u) = 0x36;
      break;
    }
    if ((short)iVar2 == 7) {
      (*(u16 *)0x80095986u) = 0x46;
      break;
    }
    goto LAB_80058f28;
  case 0x2c:
    if ((*(char *)0x8001005Cu) == '\0') {
      (*(short *)0x80095988u) = 9;
      break;
    }
    goto LAB_80058e6c;
  case 0x2d:
LAB_80058e6c:
    (*(u16 *)0x80095986u) = 99;
    break;
  case 0x2e:
    (*(short *)0x80095988u) = 0xe;
    break;
  case 0x2f:
  case 0x34:
    (*(u16 *)0x80095986u) = 0x5a;
    break;
  case 0x32:
    (*(short *)0x80095988u) = 0xf;
    break;
  case 0x33:
    (*(short *)0x80095988u) = 7;
    (*(u16 *)0x80095986u) = 0x3f;
    break;
  case 0x37:
    func_8005545C(0,((u8 *)P(P(*(u32 *)0x80095970u))),(u8 *)P((u32 *)0x80010000u),0x800,0);
    uVar3 = func_8005545C(0,((u8 *)P(P(*(u32 *)0x80095970u))),(u8 *)P((u32 *)0x80010000u),0x800,1);
    if ((uVar3 & 0xffff) == 0) goto LAB_80058f18;
LAB_80058f28:
    (*(u16 *)0x80095986u) = 0x38;
    break;
  case 0x3c:
    (*(short *)0x80095988u) = 0x1a;
  }
LAB_80058fc0:
  sVar1 = func_80059538((int)(*(short *)0x80095988u),param_1);
  (*(u16 *)0x80095986u) = (*(u16 *)0x80095986u) + sVar1;
  return 0;
}

/* PS1 0x80058FF0 */
u32 func_80058FF0(short *param_1,u16 *param_2)
{
  short sVar1;
  int iVar2;
  u32 uVar3;
  short sVar4;
  u16 uVar5;
  sVar4 = *param_1;
  uVar5 = *param_2;
  if (0x5c < (u32)(int)sVar4) {
LAB_80059138:
    return 0;
  }
                    /* WARNING: Switch is manually overridden */
  switch((int)sVar4) {
  case 0:
    uVar5 = 0x10;
  case 1:
  case 2:
  case 0x21:
  case 0x22:
    sVar4 = sVar4 + 1;
    break;
  case 3:
    iVar2 = func_80055808();
    sVar1 = (short)iVar2;
    if (sVar1 == 2) {
      sVar4 = 0x14;
    }
    else if (sVar1 < 3) {
      sVar4 = 0x28;
      if (sVar1 == 1) {
        sVar4 = 10;
      }
    }
    else {
      sVar4 = 0x28;
      if (sVar1 == 4) {
        (*(u16 *)0x80095984u) = 0;
        sVar4 = 0x1e;
      }
    }
    break;
  default:
    goto LAB_80059138;
  case 10:
    uVar5 = 0x12;
    break;
  case 0xb:
  case 0x15:
    sVar4 = -1;
    break;
  case 0x14:
    uVar5 = 2;
    break;
  case 0x1e:
    uVar5 = 3;
    break;
  case 0x1f:
    uVar5 = 10;
    sVar4 = 0x21;
    break;
  case 0x20:
    sVar4 = 0x5a;
    break;
  case 0x23:
    uVar3 = func_80055928();
    sVar4 = 0x24;
    if ((uVar3 & 0xffff) == 0) {
      sVar4 = 0x26;
    }
    break;
  case 0x24:
    uVar5 = 0xc;
    break;
  case 0x25:
    sVar4 = 0;
    break;
  case 0x26:
    uVar5 = 0xb;
    break;
  case 0x5a:
    uVar5 = 0x14;
  }
  *param_1 = sVar4;
  *param_2 = uVar5;
  return 0xffffffff;
}

/* PS1 0x80059150 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_80059150(short param_1)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  u32 uVar2;
  int iVar3;
  u32 *puVar4;
  u8 *pbVar5;
  GsIMAGE GStack_38;
  if (param_1 == 0) {
    uVar2 = 0;
    if (((u_long *)P(P(*(u32 *)0x80095978u))) == (u_long *)P(0x0)) {
      *(u32 *)0x80095978u /*=A()*/ = Mem_Alloc(0x8000);
      FRAME(RECT, 0).x = 0x3c0;
      FRAME(RECT, 0).y = 0x100;
      FRAME(RECT, 0).w = 0x40;
      FRAME(RECT, 0).h = 0x100;
      StoreImage(&FRAME(RECT, 0),((u_long *)P(P(*(u32 *)0x80095978u))));
      DrawSync(0);
      *(u32 *)0x8009597Cu /*=A()*/ = func_80018640((((u32 *)0x8008CD28u))[(*(u8 *)0x8001005Eu)]);
      func_80059538(0,0);
      iVar3 = func_800164B0((int)((u32 *)P(P(*(u32 *)0x8009597Cu))));
      while (iVar3 = iVar3 + -1, -1 < iVar3) {
        pbVar5 = (u8 *)P((int)((u32 *)P(P(*(u32 *)0x8009597Cu))) + iVar3);
        bVar1 = *pbVar5;
        if ((bVar1 < 0x20) || (bVar1 == 0x5c)) {
          *pbVar5 = 0;
        }
        else if (bVar1 == 0x2e) {
          pbVar5[1] = 0;
        }
      }
      puVar4 = func_80018640(((char *)0x800132E8u /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\mcard.tim" */));
      func_800180F8((int)puVar4,&GStack_38);
      func_80017EDC((int)puVar4);
      *(u32 *)0x80095980u /*=A()*/ = func_80017048((u32 *)P(0x0),(u16 *)P(&GStack_38));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80095980u)))[1].coord.t + 6) = 0xffc4;
      puVar4 = func_80018640((((u32 *)0x8008CD34u))[(*(u8 *)0x8001005Eu)]);
      func_800180F8((int)puVar4,&GStack_38);
      func_80017EDC((int)puVar4);
      *(u32 *)0x800C0960u /*=A()*/ = func_80017048((u32 *)P(0x0),(u16 *)P(&GStack_38));
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))[1].coord.t + 10) =
           *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))[1].coord.t + 10) >> 1;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))[1].workm.m[2][1] = GStack_38.ph >> 2;
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))[1].coord.t + 6) = 0x3c;
      *(u32 *)0x800C0964u /*=A()*/ = func_80017048(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))->flg,(u16 *)P(0x0));
      *(char *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0964u)))[1].workm.m[0] + 3) =
           *(char *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0964u)))[1].workm.m[0] + 3) + (char)(GStack_38.ph >> 1);
      *(u32 *)0x800C0968u /*=A()*/ = func_80017048(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))->flg,(u16 *)P(0x0));
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))[1].coord.t[2] >> 1) - 0x14;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))[1].workm.m[2][0] = (u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))[1].coord.t[2] >> 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))[1].coord.t + 1) = 0xffec;
      *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))[1].workm.m[0] + 1) = (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))[1].workm.m[0][1] + '\x14';
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))[1].coord.t[0] | 0x30000000;
      *(u32 *)0x800C096Cu /*=A()*/ = func_80017048(&((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))->flg,(u16 *)P(0x0));
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))[1].coord.t + 2) = ((u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))[1].coord.t[2] >> 1) - 0x14;
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))[1].workm.m[2][0] = (u16)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))[1].coord.t[2] >> 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))[1].coord.t + 1) = 0x1c;
      *(char *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))[1].workm.m[0] + 1) =
           (char)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))[1].workm.m[0][1] + (char)(GStack_38.pw >> 1) * '\x04' + '\x14';
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))[1].coord.t[0] = ((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))[1].coord.t[0] | 0x30000000;
      puVar4 = func_80018640(((char *)0x80013388u /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\xtosel.tim" */));
      func_800180F8((int)puVar4,&GStack_38);
      func_80017EDC((int)puVar4);
      *(u32 *)0x800C0970u /*=A()*/ = func_80017048((u32 *)P(0x0),(u16 *)P(&GStack_38));
      uVar2 = 1;
      *(u16 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0970u)))[1].coord.t + 1) = 2;
      *(u16 *)P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0970u)))[1].coord.t + 6) = 0x5a;
    }
  }
  else {
    FRAME(RECT, 0).x = 0x3c0;
    FRAME(RECT, 0).y = 0x100;
    FRAME(RECT, 0).w = 0x40;
    FRAME(RECT, 0).h = 0x100;
    LoadImage(&FRAME(RECT, 0),((u_long *)P(P(*(u32 *)0x80095978u))));
    DrawSync(0);
    Mem_Free(P((int)((u_long *)P(P(*(u32 *)0x80095978u)))));
    *(u32 *)0x80095978u /*=A()*/ = (u_long *)P(0x0);
    Mem_Free(P((int)((u32 *)P(P(*(u32 *)0x8009597Cu)))));
    Mem_Free(P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x80095980u)))));
    Mem_Free(P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0960u)))));
    Mem_Free(P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0964u)))));
    Mem_Free(P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0968u)))));
    Mem_Free(P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C096Cu)))));
    Mem_Free(P((int)((GsCOORDINATE2 *)P(P(*(u32 *)0x800C0970u)))));
    uVar2 = 0;
  }
  return uVar2;
}

/* PS1 0x80059538 */
short func_80059538(int param_1,int param_2)
{
  char cVar1;
  u8 bVar2;
  u32 uVar3;
  char *pcVar4;
  u8 *pbVar5;
  int iVar6;
  u8 *pbVar7;
  short sVar8;
  int iVar9;
  if (param_1 == 0) {
    (*(int *)0x8009598Cu) = 0;
    return 0;
  }
  if ((*(int *)0x8009598Cu) != param_1) {
    iVar6 = 1;
    iVar9 = 0;
    if (param_1 != 1) {
      pcVar4 = ((char *)P(P(*(u32 *)0x8009597Cu)));
      do {
        cVar1 = *pcVar4;
        while ((cVar1 != '\0' || (pcVar4[1] != '\0'))) {
          pcVar4 = pcVar4 + 1;
          cVar1 = *pcVar4;
          iVar9 = iVar9 + 1;
        }
        pcVar4 = pcVar4 + 2;
        iVar6 = iVar6 + 1;
        iVar9 = iVar9 + 2;
      } while (param_1 != iVar6);
    }
    (*(int *)0x80095990u) = 0;
    *(u32 *)0x80095994u /*=A()*/ = (u8 *)P(((char *)P(P(*(u32 *)0x8009597Cu))) + iVar9);
    (*(int *)0x8009598Cu) = param_1;
    func_8004ED58((int *)P(0x0),0x1f);
  }
  GsSortSprite((GsSPRITE *)P((*(int *)0x80095980u) + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
  iVar6 = 0;
  if ((*((u8 *)P(P(*(u32 *)0x80095994u)))) != 0) {
    pbVar5 = ((u8 *)P(P(*(u32 *)0x80095994u)));
    do {
      bVar2 = *pbVar5;
      while (pbVar5 = pbVar5 + 1, bVar2 == 0) {
        bVar2 = *pbVar5;
        iVar6 = iVar6 + 1;
        if (bVar2 == 0) goto LAB_80059648;
      }
    } while( true );
  }
LAB_80059648:
  iVar6 = (iVar6 * -0xe) / 2;
  bVar2 = (*((u8 *)P(P(*(u32 *)0x80095994u))));
  pbVar5 = ((u8 *)P(P(*(u32 *)0x80095994u)));
  while (bVar2 != 0) {
    pbVar7 = pbVar5;
    if (*pbVar5 != 0) {
      do {
        pbVar7 = pbVar7 + 1;
      } while (*pbVar7 != 0);
    }
    iVar9 = func_80055B94(pbVar5);
    func_80055C08(((GsOT *)P(P(*(u32 *)0x80095B08u)))->org,-(iVar9 / 2),iVar6,pbVar5);
    iVar6 = iVar6 + 0xe;
    pbVar5 = pbVar7 + 1;
    bVar2 = pbVar7[1];
  }
  sVar8 = 0;
  if ((*(int *)0x80095990u) != 0) {
    param_2 = 0;
  }
  if (pbVar5[-2] == 0x2e) {
    GsSortSprite((GsSPRITE *)P((*(int *)0x800C0964u) + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    if (param_2 != 0x40) goto LAB_800598f8;
  }
  else {
    if (pbVar5[-2] != 0x3f) goto LAB_800598f8;
    if (param_1 == 3) {
      if ((*(short *)0x80095984u) == 0) {
        *(u32 *)P((*(int *)0x800C0968u) + 0x68) = *(u32 *)P((*(int *)0x800C0968u) + 0x68) | 0x40000000;
        uVar3 = *(u32 *)P((*(int *)0x800C096Cu) + 0x68) & 0xbfffffff;
      }
      else {
        *(u32 *)P((*(int *)0x800C0968u) + 0x68) = *(u32 *)P((*(int *)0x800C0968u) + 0x68) & 0xbfffffff;
        uVar3 = *(u32 *)P((*(int *)0x800C096Cu) + 0x68) | 0x40000000;
      }
      *(u32 *)P((*(int *)0x800C096Cu) + 0x68) = uVar3;
      GsSortSprite((GsSPRITE *)P((*(int *)0x800C0968u) + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      GsSortSprite((GsSPRITE *)P((*(int *)0x800C096Cu) + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      GsSortSprite((GsSPRITE *)P((*(int *)0x800C0970u) + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      if (param_2 == 0x2000) {
        if ((*(short *)0x80095984u) != 0) {
          func_8004ED58((int *)P(0x0),0x30);
          (*(short *)0x80095984u) = 0;
        }
        goto LAB_800598f8;
      }
      if (0x2000 < param_2) {
        if ((param_2 == 0x8000) && ((*(short *)0x80095984u) != 1)) {
          func_8004ED58((int *)P(0x0),0x30);
          (*(short *)0x80095984u) = 1;
        }
        goto LAB_800598f8;
      }
      if (param_2 != 0x40) goto LAB_800598f8;
      if ((*(short *)0x80095984u) == 0) goto LAB_800598ec;
    }
    else {
      GsSortSprite((GsSPRITE *)P((*(int *)0x800C0960u) + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      if (param_2 != 0x40) {
        if (param_2 != 0x10) goto LAB_800598f8;
LAB_800598ec:
        func_8004ED58((int *)P(0x0),0x31);
        sVar8 = 2;
        goto LAB_800598f8;
      }
    }
  }
  func_8004ED58((int *)P(0x0),0x30);
  sVar8 = 1;
LAB_800598f8:
  if (sVar8 != 0) {
    (*(int *)0x80095990u) = 1;
  }
  return sVar8;
}

/* PS1 0x8005992C */
/*CHECK merged stack arrays: local_280[144->146] */
/*CHECK 4 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8005992C(void)
{
  u8 __frame[2040] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  short sVar2;
  u16 uVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  u32 uVar7;
  u32 *ppuVar8;  /* was T**: elements are PS1 addresses */
  u8 *pbVar9;
  int iVar10;
  int *piVar11;
  u32 *ppuVar12;  /* was T**: elements are PS1 addresses */
  u8 *puVar13;
  char *param0;
  u32 uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  u32 *local_30;  /* was T**: elements are PS1 addresses */
  u8 *local_2c;
  iVar16 = 0;
  sVar4 = 0;
  if ((*(short *)0x80086BD0u) != -1) {
    puVar13 = ((u8 *)0x8008CE30u);
    ppuVar12 = ((u32 *)0x800879B0u);
    iVar17 = 0;
    iVar15 = iVar16;
    do {
      iVar16 = iVar15;
      if (0x45 < iVar15) break;
      if (*((short *)P(*(u32 *)P(puVar13 + ((*(int *)0x80095774u) + 1) * 4))) != -1) {
        iVar6 = 0;
        do {
          iVar10 = *(int *)P(puVar13 + ((*(int *)0x80095774u) + 1) * 4);
          iVar5 = iVar6 + 1;
          if (*(short *)P(((iVar6 << 0x10) >> 0xf) + iVar10) == (((short *)0x80086BD0u))[sVar4 * 0xc]) break;
          iVar6 = iVar5;
        } while (*(short *)P((iVar5 * 0x10000 >> 0xf) + iVar10) != -1);
        if (*(short *)P(((iVar6 << 0x10) >> 0xf) + iVar10) != -1) {
          iVar16 = 0;
          if (*(short *)P(ppuVar12 + 1) != -1) {
            sVar2 = *(short *)P(ppuVar12 + 1);
            ppuVar8 = ppuVar12;
            do {
              if (sVar2 == (((u16 *)0x80086BD2u))[sVar4 * 0xc]) break;
              sVar2 = *(short *)P(ppuVar8 + 4);
              iVar16 = iVar16 + 1;
              ppuVar8 = ppuVar8 + 3;
            } while (sVar2 != -1);
          }
          param0 = FRAME_ARR(char, 1400, 0) + iVar17;
          iVar17 = iVar17 + 0x14;
          local_30 = ppuVar12;
          local_2c = puVar13;
          sprintf(param0,((char *)0x8009599Cu),(((u32 *)0x80086BE0u))[sVar4 * 6],ppuVar12[iVar16 * 3]
                 );
          FRAME_ARR(int, 146, 1400)[iVar15 * 2] = (int)param0;
          iVar16 = iVar15 + 1;
          FRAME_ARR(int, 146, 1400)[iVar15 * 2 + 1] = (int)(((short *)0x80086BD0u))[sVar4 * 0xc];
          ppuVar12 = local_30;
          puVar13 = local_2c;
        }
      }
      sVar4 = sVar4 + 1;
      iVar15 = iVar16;
    } while ((((short *)0x80086BD0u))[sVar4 * 0xc] != -1);
  }
  FRAME_ARR(int, 146, 1400)[iVar16 * 2] = (int)((char *)0x800959A4u);
  FRAME_ARR(int, 146, 1400)[iVar16 * 2 + 1] = -1;
  FRAME_ARR(int, 146, 1400)[(iVar16 + 1) * 2] = 0;
  iVar16 = func_8005E240(-0x7ffec9dc,FRAME_ARR(int, 146, 1400),0);
  uVar3 = (u16)iVar16;
  uVar14 = 0;
  if (uVar3 != 0xffff) {
    iVar16 = 0;
    do {
      iVar17 = 0;
      iVar15 = 0;
      if ((*(u32 *)0x80087F84u) != (u8 *)P(0x0)) {
        piVar11 = FRAME_ARR(int, 146, 1400);
        do {
          if (0x45 < iVar17) break;
          iVar6 = (iVar15 << 0x10) >> 0xd;
          pbVar9 = ((u8 *)P(*(u32 *)P((int)((u32 *)0x80087F84u) + iVar6)));
          if ((int)(short)iVar16 + 0x31U == (u32)*pbVar9) {
            *piVar11 = (int)pbVar9;
            iVar17 = iVar17 + 1;
            piVar11[1] = (int)*(short *)P((int)((u16 *)0x80087F88u) + iVar6);
            piVar11 = piVar11 + 2;
          }
          iVar15 = iVar15 + 1;
        } while (*(int *)P((int)((u32 *)0x80087F84u) + (iVar15 * 0x10000 >> 0xd)) != 0);
      }
      FRAME_ARR(int, 146, 1400)[iVar17 * 2] = 0;
      uVar7 = func_8005E240(-0x7ffec9d0,FRAME_ARR(int, 146, 1400),0);
      uVar14 = uVar14 | uVar7;
      sVar4 = (short)uVar14;
    } while (((sVar4 != 0x1111) && (iVar16 = iVar16 + 1, sVar4 != 0x2222)) &&
            (iVar16 * 0x10000 >> 0x10 < 4));
    iVar16 = *(int *)P((*(int *)0x80088044u) + 0x58);
    iVar17 = *(int *)P(iVar16 + 0x18);
    iVar15 = *(int *)P(iVar16 + 0x1c);
    uVar1 = *(u16 *)P(iVar16 + 0x52);
    iVar16 = *(int *)P(iVar16 + 0x20);
    (*(int *)0x80095998u) = func_8003C104(uVar3,sVar4,iVar17,iVar15,iVar16,uVar1);
    iVar16 = func_80029954(uVar3,iVar17,iVar15,iVar16,0);
    *(u16 *)P(*(int *)P(iVar16 + 0x58) + 0x52) = uVar1;
    *(u32 *)P(iVar16 + 0x74) = *(u32 *)P((*(int *)0x80088044u) + 0x58);
    memset((u8 *)P(&FRAME_ARR(int, 146, 1400)[144]),'\0',0x10);
    FRAME_ARR(int, 146, 1400)[0x8c] = *(int *)P(*(int *)P(iVar16 + 0x58) + 0x18);
    FRAME_ARR(int, 146, 1400)[0x8d] = *(int *)P(*(int *)P(iVar16 + 0x58) + 0x1c) + -0x4b0;
    FRAME_ARR(int, 146, 1400)[0x8e] = *(u32 *)P(*(int *)P(iVar16 + 0x58) + 0x20);
    FRAME_ARR(int, 146, 1400)[0x8f] = FRAME(u32, 1988);
    FRAME_ARR(int, 146, 1400)[144] = FRAME_ARR(int, 146, 1400)[0x8c];
    FRAME_ARR(int, 146, 1400)[145] = FRAME_ARR(int, 146, 1400)[0x8d];
    FRAME(u32, 1984) = FRAME_ARR(int, 146, 1400)[0x8e];
    func_80033BE4(FRAME_ARR(int, 146, 1400) + 0x8c,400,0,0x32,0x1e,0xffffff);
  }
  return;
}

/* PS1 0x80059DAC */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80059DAC(void)
{
  u8 __frame[664] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  char *param0;
  int iVar2;
  int param2;
  int *piVar3;
  if ((*(short *)0x800953CCu) < 0x23) {
    iVar2 = 0;
    if (0 < (*(short *)0x800953CCu)) {
      piVar3 = ((u32 *)0x800BC410u);
      param0 = FRAME_ARR(char, 352, 288);
      param2 = iVar2;
      do {
        sprintf(param0,((u8 *)0x800959C4u),param2);
        FRAME_ARR(int, 72, 0)[param2 * 2] = (int)param0;
        iVar1 = *piVar3;
        piVar3 = piVar3 + 1;
        param0 = param0 + 10;
        iVar2 = param2 + 1;
        FRAME_ARR(int, 72, 0)[param2 * 2 + 1] = iVar1;
        param2 = iVar2;
      } while (iVar2 < (*(short *)0x800953CCu));
    }
    FRAME_ARR(int, 72, 0)[iVar2 * 2] = 0;
    (*(int *)0x80088044u) = func_8005E240(-0x7ffec96c,FRAME_ARR(int, 72, 0),0);
    (*(s32 *)0x800B5CD8u) = *(u32 *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x18);
    (*(int *)0x800B5CE8u) = *(int *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x1c);
    (*(s32 *)0x800B5CE0u) = *(u32 *)P(*(int *)P((*(int *)0x80088044u) + 0x58) + 0x20);
    (*(s32 *)0x800B5CDCu) = (*(int *)0x800B5CE8u) + -5000;
    (*(u32 *)0x800B5CE4u) = (*(s32 *)0x800B5CD8u);
    (*(u32 *)0x800B5CECu) = (*(s32 *)0x800B5CE0u);
  }
  return;
}

/* PS1 0x80059EBC */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80059EBC(void)
{
  u8 __frame[176] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *ppuVar1;  /* was T**: elements are PS1 addresses */
  int *piVar2;
  short sVar3;
  u32 uVar4;
  u32 *ppuVar5;  /* was T**: elements are PS1 addresses */
  int iVar6;
  int *piVar7;
  u32 uVar8;
  u32 in_a3 = 0;  /*CHECK register input*/
  u8 *puVar9;
  u8 *puVar10;
  u8 *puVar11;
  u8 *local_58;
  u8 *local_50;
  ppuVar1 = ((u32 *)0x800136CCu);
  piVar2 = FRAME_ARR(int, 22, 0);
  do {
    piVar7 = piVar2;
    ppuVar5 = ppuVar1;
    puVar9 = ppuVar5[1];
    puVar10 = ppuVar5[2];
    puVar11 = ppuVar5[3];
    *piVar7 = (int)*ppuVar5;
    piVar7[1] = (int)puVar9;
    piVar7[2] = (int)puVar10;
    piVar7[3] = (int)puVar11;
    ppuVar1 = ppuVar5 + 4;
    piVar2 = piVar7 + 4;
  } while (ppuVar5 + 4 != (u32 *)P((int *)0x8001371Cu) /*CHECK was (u8 **)*/);
  puVar9 = ppuVar5[5];
  piVar7[4] = (*(int *)0x8001371Cu);
  piVar7[5] = (int)puVar9;
  local_58 = ((u8 *)P(P(*(u32 *)0x80013724u)));
  FRAME(u32, 92) = (*(u32 *)0x80013728u);
  local_50 = ((u8 *)P(P(*(u32 *)0x8001372Cu)));
  FRAME(u32, 100) = (*(u32 *)0x80013730u);
  FRAME(u32, 104) = (*(u32 *)0x80013734u);
  FRAME(u32, 108) = (*(u32 *)0x80013738u);
  uVar8 = 0;
  uVar4 = func_8005E240(-0x7ffec8c4,FRAME_ARR(int, 22, 0),0);
  if (((uVar4 & 0xffff) != 0xffff) && ((u32)(int)(short)uVar4 < 8)) {
                    /* WARNING: Switch is manually overridden */
    switch((int)(short)uVar4) {
    case 0:
      func_8005992C();
      break;
    case 1:
      func_8003C074();
      break;
    case 2:
      func_8003BBA4(0);
      break;
    case 3:
      func_8003BBA4(1);
      break;
    case 4:
      iVar6 = func_8005E240(-0x7ffec8b0,(int *)P(&local_58),1);
      if (iVar6 == 1) {
        func_8003C190();
      }
      break;
    case 5:
      ppuVar1 = ((u32 *)0x80013648u);
      piVar2 = FRAME_ARR(int, 14, 112);
      do {
        piVar7 = piVar2;
        ppuVar5 = ppuVar1;
        puVar9 = ppuVar5[1];
        puVar10 = ppuVar5[2];
        puVar11 = ppuVar5[3];
        *piVar7 = (int)*ppuVar5;
        piVar7[1] = (int)puVar9;
        piVar7[2] = (int)puVar10;
        piVar7[3] = (int)puVar11;
        ppuVar1 = ppuVar5 + 4;
        piVar2 = piVar7 + 4;
      } while (ppuVar5 + 4 != (u32 *)P((int *)0x80013678u) /*CHECK was (u8 **)*/);
      puVar9 = ppuVar5[5];
      piVar7[4] = (*(int *)0x80013678u);
      piVar7[5] = (int)puVar9;
      iVar6 = func_8005E240(-0x7ffec980,FRAME_ARR(int, 14, 112),0);
      sVar3 = (short)iVar6;
      if (sVar3 != -1) {
        if (sVar3 == 1) {
          iVar6 = *(int *)P((*(int *)0x80088044u) + 0x58);
          func_8003BEE4((*(u32 *)0x80095998u),*(int *)P(iVar6 + 0x18),*(u32 *)P(iVar6 + 0x1c),
                       *(u32 *)P(iVar6 + 0x20));
        }
        else if (sVar3 < 2) {
          if (sVar3 == 0) {
            (*(u32 *)0x80095998u) = func_8003BA00();
          }
        }
        else if (sVar3 == 2) {
          func_8003BFD4((*(u32 *)0x80095998u));
        }
      }
      break;
    case 6:
      AdtPrintf(((char *)0x8001375Cu /* "layout %d enemies" */),(int)(*(short *)0x800953CCu),uVar8,in_a3);
      break;
    case 7:
      func_80059DAC();
    }
  }
  return;
}

