/* MAIN.EXE 0x80050000-0x80052000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x80050044 */
void func_80050044(void)
{
  int iVar1;
  (*(u16 *)0x800C08F6u) = 0x5a;
  (*(u16 *)0x800C08F2u) = 0x5a;
  (*(u16 *)0x800C08FEu) = 0x78;
  (*(u16 *)0x800C08FAu) = 0x78;
  GsSortPoly(((u8 *)0x800C08E8u),((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
  (*(u16 *)0x800C08F6u) = 0xff88;
  (*(u16 *)0x800C08F2u) = 0xff88;
  (*(u16 *)0x800C08FEu) = 0xffa6;
  (*(u16 *)0x800C08FAu) = 0xffa6;
  GsSortPoly(((u8 *)0x800C08E8u),((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
  if ((*(char *)0x800C08A8u) != '\0') {
    iVar1 = func_80055B94((u8 *)P((char *)0x800C08A8u));
    func_80055C08(((GsOT *)P(P(*(u32 *)0x80095B08u)))->org,-(iVar1 / 2),0x5c,(u8 *)P((char *)0x800C08A8u));
  }
  return;
}

/* PS1 0x80050104 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80050104(void)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 param4;
  if (((u32 *)P(P(*(u32 *)0x80095940u))) != (u32 *)P(0x0)) {
    Mem_Free(P((int)((u32 *)P(P(*(u32 *)0x80095940u)))));
  }
  param4 = 'A';
  if ((*(char *)0x80010004u) == '\0') {
    param4 = 'R';
  }
  sprintf(FRAME_ARR(char, 56, 0),((char *)0x80012E20u /* "%sSTAGE%d%c.CAD" */),((char *)0x80012778u /* "K:\\WORK\\CDIMAGE\\ANIM\\" */) /*CHECK 2 copies*/,(*(int *)0x80095774u) + 1,param4);
  *(u32 *)0x80095940u /*=A()*/ = func_80018640(FRAME_ARR(char, 56, 0));
  SetPolyF4(P(-0x7ff3f718));
  (*(u8 *)0x800C08EEu) = 1;
  (*(u8 *)0x800C08EDu) = 1;
  (*(u8 *)0x800C08ECu) = 1;
  (*(u16 *)0x800C08F8u) = 0xff60;
  (*(u16 *)0x800C08F0u) = 0xff60;
  (*(u16 *)0x800C08FCu) = 0xa0;
  (*(u16 *)0x800C08F4u) = 0xa0;
  return;
}

/* PS1 0x800501B4 */
void func_800501B4(void)
{
  return;
}

/* PS1 0x800501BC */
void func_800501BC(void)
{
  return;
}

/* PS1 0x800501C4 */
void func_800501C4(void)
{
  u16 uVar1;
  u16 extraout_var = 0;  /* upper bytes of the return register */
  int iVar2;
  u32 uVar3;
  int iVar4;
  int unaff_s1 = 0;  /*CHECK a register the caller left: 0 assumed*/
  if ((u32)(*(u8 *)0x80010005u) != (int)(*(short *)0x8008C988u)) {
    if ((u8)(((u8 *)0x80010060u))[(*(u8 *)0x80010004u)] < (u8)(((u8 *)0x80011EB0u))[(u32)(*(u8 *)0x80010005u) * 0x1c]) {
      (((u8 *)0x80010060u))[(*(u8 *)0x80010004u)] = (((u8 *)0x80011EB0u))[(u32)(*(u8 *)0x80010005u) * 0x1c];
    }
  }
  do {
    func_80017804();
    uVar1 = func_8001A890(0);
    iVar2 = CONCAT22(extraout_var,uVar1);
    iVar4 = 0;
    if ((unaff_s1 == 0) && (iVar2 != 0)) {
      iVar4 = iVar2;
    }
    uVar3 = func_80058D0C(iVar4);
    (*(u16 *)0x8009535Cu) = 2;
    func_80016660(2);
    unaff_s1 = iVar2;
  } while ((short)uVar3 == 0);
  return;
}

/* PS1 0x8005029C */
void func_8005029C(GsSPRITE *param_1,int param_2,short param_3,short param_4,int param_5)
{
  u8 uVar1;
  int bVar2;
  GsOT *ot;
  short sVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  param_1->y = param_4;
  param_1->x = param_3 + -0x20;
  uVar5 = (param_2 / 0x1e) / 0x3c;
  iVar4 = (int)(uVar5 * 0x10000) >> 0x10;
  bVar2 = false;
  if (iVar4 < 0) {
    uVar5 = -iVar4;
    bVar2 = true;
  }
  do {
    sVar3 = (short)uVar5;
    uVar5 = (int)sVar3 / 10;
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)((u32)(((int)sVar3 % 10) * 0x10000) >> 0x10) * (char)param_1->w;
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    param_1->u = uVar1;
    param_1->x = param_1->x + -0xc;
  } while ((uVar5 & 0xffff) != 0);
  if (bVar2) {
    param_1->u = uVar1 + (char)param_1->w * '\n';
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    param_1->u = uVar1;
  }
  iVar6 = (param_2 / 0x1e) % 0x3c;
  param_1->y = param_4;
  param_1->x = param_3 + -0xc;
  uVar5 = iVar6 / 10;
  iVar4 = (int)(uVar5 * 0x10000) >> 0x10;
  bVar2 = false;
  if (iVar4 < 0) {
    uVar5 = -iVar4;
    bVar2 = true;
  }
  do {
    sVar3 = (short)uVar5;
    uVar5 = (int)sVar3 / 10;
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)((u32)(((int)sVar3 % 10) * 0x10000) >> 0x10) * (char)param_1->w;
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    param_1->u = uVar1;
    param_1->x = param_1->x + -0xc;
  } while ((uVar5 & 0xffff) != 0);
  if (bVar2) {
    param_1->u = uVar1 + (char)param_1->w * '\n';
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    param_1->u = uVar1;
  }
  param_1->x = param_3;
  uVar5 = iVar6 % 10;
  iVar4 = (int)(uVar5 * 0x10000) >> 0x10;
  param_1->y = param_4;
  if (iVar4 < 0) {
    uVar5 = -iVar4;
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  do {
    sVar3 = (short)uVar5;
    uVar5 = (int)sVar3 / 10;
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)((u32)(((int)sVar3 % 10) * 0x10000) >> 0x10) * (char)param_1->w;
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    param_1->u = uVar1;
    param_1->x = param_1->x + -0xc;
  } while ((uVar5 & 0xffff) != 0);
  if (bVar2) {
    param_1->u = uVar1 + (char)param_1->w * '\n';
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    param_1->u = uVar1;
  }
  if (param_5 != 0) {
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)param_1->w * '\v';
    ot = ((GsOT *)P(P(*(u32 *)0x80095B08u)));
    param_1->x = param_3 + -0x16;
    GsSortSprite(param_1,ot,0);
    param_1->u = uVar1;
  }
  return;
}

/* PS1 0x800506A8 */
void func_800506A8(void)
{
  char cVar1;
  u16 uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  u8 uVar6;
  u32 uVar7;
  int iVar8;
  int unaff_s4 = 0;  /*CHECK a register the caller left: 0 assumed*/
  int iVar9;
  u32 uVar10;
  u32 uVar11;
  int iVar12;
  GsIMAGE GStack_a8;
  GsSPRITE local_88;
  GsIMAGE GStack_60;
  u16 local_40;
  u32 local_38;
  u16 local_34;
  GsBG *local_30;
  uVar10 = 0;
  iVar9 = 0xfe;
  local_34 = 0;
  local_38 = 0xffff6000;
  iVar12 = -8;
  iVar3 = func_800189C4(((char *)0x80012F84u /* "K:\\WORK\\CDIMAGE\\DEMO\\" */),
                       (((u32 *)0x8008C9A0u))[(u32)(*(u8 *)0x80010005u) * 3]);
  local_30 = (GsBG *)P(func_8004E6AC(iVar3));
  Mem_Free(P(iVar3));
  uVar11 = 0xffffff60;
  iVar3 = func_800189C4(((char *)0x80012F84u /* "K:\\WORK\\CDIMAGE\\DEMO\\" */),
                       (((u32 *)0x8008C9A4u))[(u32)(*(u8 *)0x80010005u) * 3]);
  func_800180F8(iVar3,&GStack_60);
  func_8004DC40((u16 *)P(&GStack_60),&local_88.attribute);
  local_88.x = -0xa0;
  local_88.y = -0x78;
  local_88.r = 0x80;
  local_88.g = 0x80;
  local_88.b = 0x80;
  local_88.attribute = local_88.attribute | 0x50000000;
  local_88.mx = 0;
  local_88.my = 0;
  func_800180F8(iVar3,&GStack_a8);
  func_80017EDC(iVar3);
  local_88.w = 0x10;
  local_88.y = -0x5a;
  local_40 = GStack_a8.pw;
  func_80038334();
  uVar7 = (u32)local_40;
  do {
    uVar2 = func_8001A890(0);
    if ((uVar2 & (uVar2 ^ local_34) & 0x840) != 0) {
      iVar12 = 8;
    }
    local_34 = uVar2;
    if ((uVar2 & 0x900) == 0x900) {
      iVar3 = 0;
      do {
        sVar5 = (short)iVar3;
        iVar3 = iVar3 + 1;
        *(u8 *)P((int)((u32 *)0x8001040Cu) + (int)sVar5 + (u32)(*(u8 *)0x80010004u) * 0x20) =
             (((u8 *)0x80010027u))[sVar5];
      } while (iVar3 * 0x10000 >> 0x10 < 0x14);
      func_800380C0(0x20,2,8,8,8);
      func_80038334();
      (*(u8 *)0x80010006u) = 0xff;
      (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) & 0xfe;
      func_8004E7BC(0x10);
    }
    if (0xfe < (short)iVar9) {
      func_80017E8C((int)local_30);
      return;
    }
    func_80017804();
    if (uVar10 == 1) {
      iVar3 = func_8004EC68();
      if (0 < iVar3) {
        uVar10 = 2;
        unaff_s4 = 0;
      }
    }
    else if (uVar10 < 2) {
      if ((uVar10 == 0) && ((short)iVar9 == 0)) {
        uVar10 = 1;
        func_8004DFBC((int)*(short *)P(((u8 *)0x8008C9A8u) + (u32)(*(u8 *)0x80010005u) * 0xc),0);
      }
    }
    else if (uVar10 == 2) {
      sVar5 = (short)unaff_s4;
      unaff_s4 = unaff_s4 + 1;
      if (*(short *)P(((u8 *)0x8008CA24u) + (u32)(*(u8 *)0x80010005u) * 2) < sVar5) {
        uVar10 = 3;
      }
    }
    else if (uVar10 == 3) {
      unaff_s4 = local_40 - 4;
      if (-1 < unaff_s4 * 0x10000) {
        do {
          local_88.u = (u8)(unaff_s4 << 2);
          local_88.tpage = GetTPage(0,0,(int)GStack_a8.px + (int)(short)unaff_s4,0x100);
          iVar3 = uVar11 + (((int)(uVar7 << 0x10) >> 0x10) - (int)(short)unaff_s4) * -8;
          iVar4 = iVar3 * 0x10000;
          iVar8 = iVar4 >> 0x10;
          if (iVar8 < -0xa0) {
LAB_80050a58:
            local_88.b = '\0';
          }
          else {
            cVar1 = (char)((u32)iVar4 >> 0x10);
            if (iVar8 < -0x78) {
              local_88.b = (cVar1 + -0x60) * '\x03';
            }
            else {
              if (0xa0 < iVar8) goto LAB_80050a58;
              if (iVar8 < 0x79) {
                local_88.b = 0x80;
              }
              else {
                local_88.b = (-0x60 - cVar1) * '\x03';
              }
            }
          }
          local_88.x = (short)iVar3 + -8;
          local_88.r = local_88.b;
          local_88.g = local_88.b;
          GsSortSprite(&local_88,((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
          unaff_s4 = unaff_s4 + -4;
          local_88.x = local_88.x + 8;
        } while (-1 < unaff_s4 * 0x10000);
      }
      if ((int)(short)uVar11 == ((int)(uVar7 << 0x10) >> 0xd) + 0x98) {
        iVar12 = 8;
      }
      if (((*(u8 *)0x8008C980u) & 0x60) == 0) {
        iVar12 = 8;
      }
      local_38 = local_38 + (int)*(short *)P(((u8 *)0x8008CA3Cu) + (u32)(*(u8 *)0x80010005u) * 2);
      uVar11 = local_38;
      if ((int)local_38 < 0) {
        uVar11 = local_38 + 0xff;
      }
      uVar11 = uVar11 >> 8;
    }
    func_80017E48(local_30);
    iVar9 = iVar9 + iVar12;
    iVar3 = iVar9 * 0x10000 >> 0x10;
    if (iVar3 < 0) {
      iVar9 = 0;
LAB_80050b6c:
      iVar4 = iVar9 << 0x10;
    }
    else {
      iVar4 = iVar9 * 0x10000;
      if (0xff < iVar3) {
        iVar9 = 0xff;
        goto LAB_80050b6c;
      }
    }
    if (iVar4 != 0) {
      uVar6 = (u8)iVar9;
      func_80038260(((GsOT *)P(P(*(u32 *)0x80095B08u)))->org,uVar6,uVar6,uVar6);
    }
    (*(u16 *)0x8009535Cu) = 2;
    func_80016660(0);
  } while( true );
}

/* PS1 0x80050BE8 */
int func_80050BE8(u16 param_1,short param_2)
{
  int iVar1;
  u8 *puVar2;
  short *psVar3;
  int iVar4;
  short *psVar5;
  u32 *ppuVar6;  /* was T**: elements are PS1 addresses */
  iVar4 = 0xb;
  if (param_2 != 0) {
    do {
      iVar1 = iVar4 + -1;
      (((u16 *)0x800C0928u))[iVar4] = (((u16 *)0x800C0928u))[iVar1];
      iVar4 = iVar1;
    } while (0 < iVar1);
    (*(u16 *)0x800C0928u) = param_1;
    if ((*(u32 *)0x8008CAF4u) != (u8 *)P(0x0)) {
      ppuVar6 = ((u32 *)0x8008CAF4u);
      puVar2 = (*(u32 *)0x8008CAF4u);
      do {
        iVar4 = 0;
        if (*(short *)P(puVar2 + 2) == -1) {
LAB_80050cac:
          iVar4 = 0xb;
          do {
            iVar1 = iVar4 + -1;
            (((u16 *)0x800C0928u))[iVar4] = (((u16 *)0x800C0928u))[iVar1];
            iVar4 = iVar1;
          } while (0 < iVar1);
          (*(u16 *)0x800C0928u) = 0;
          return (int)*(short *)P(*ppuVar6);
        }
        psVar5 = ((u16 *)0x800C0928u);
        psVar3 = (short *)P(puVar2 + 2);
        do {
          iVar1 = iVar4 << 1;
          if (*psVar3 != *psVar5) goto LAB_80050c98;
          psVar3 = psVar3 + 1;
          psVar5 = psVar5 + 1;
          iVar4 = iVar4 + 1;
        } while (*psVar3 != -1);
        iVar1 = iVar4 * 2;
LAB_80050c98:
        if (*(short *)P(iVar1 + (int)(puVar2 + 2)) == -1) goto LAB_80050cac;
        ppuVar6 = ppuVar6 + 1;
        puVar2 = *ppuVar6;
      } while (puVar2 != (u8 *)P(0x0));
    }
  }
  return 0;
}

/* PS1 0x80050D08 */
void func_80050D08(void)
{
  u8 bVar1;
  char cVar2;
  u16 uVar3;
  int bVar4;
  u8 uVar5;
  short sVar6;
  int iVar7;
  u32 *puVar8;
  int iVar9;
  u32 uVar10;
  int iVar11;
  int iVar12;
  u16 *puVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  short *psVar17;
  int iVar18;
  short sVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  GsSPRITE local_c8;
  GsSPRITE local_a0;
  GsIMAGE GStack_78;
  short local_58;
  u16 local_50;
  u16 local_48;
  u16 local_40;
  GsBG *local_38;
  u32 *local_34;
  int local_30;
  iVar22 = 0;
  local_50 = 0xffff;
  local_48 = 0xf;
  local_40 = 0;
  local_30 = -1;
  iVar7 = 0;
  do {
    iVar11 = iVar7 + 1;
    (((u8 *)0x80010027u))[iVar7] = *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar7 + (u32)(*(u8 *)0x80010004u) * 0x20)
    ;
    iVar20 = 0;
    iVar7 = iVar11;
  } while (iVar11 < 0x14);
  iVar7 = 0;
  do {
    (((u8 *)0x80010007u))[iVar7 >> 0x10] = 0;
    iVar20 = iVar20 + 1;
    iVar7 = iVar20 * 0x10000;
  } while (iVar20 * 0x10000 >> 0x10 < 0x14);
  (*(u8 *)0x80010007u) = 0xff;
  if ((((u8 *)0x80011EB0u))[(u32)(*(u8 *)0x80010005u) * 0x1c] == '\0') {
    (*(u8 *)0x80010008u) = 5;
    (*(u8 *)0x80010007u) = 0xff;
    return;
  }
  if (((*(u8 *)0x80010048u) & 1) == 0) {
    func_800506A8();
  }
  puVar8 = func_80018640(((char *)0x80012F9Cu /* "K:\\WORK\\CDIMAGE\\DEMO\\sel_item.tim" */));
  local_38 = (GsBG *)P(func_8004E6AC((int)puVar8));
  Mem_Free(P((int)puVar8));
  puVar8 = func_80018640(((char *)0x80012FC0u /* "K:\\WORK\\CDIMAGE\\DEMO\\number.tim" */));
  func_800180F8((int)puVar8,&GStack_78);
  func_8004DC40((u16 *)P(&GStack_78),&local_c8.attribute);
  iVar7 = 0x1000;
  iVar11 = 1;
  local_58 = 0;
  local_c8.attribute = local_c8.attribute | 0x50000000;
  local_c8.x = -0xa0;
  local_c8.y = -0x78;
  local_c8.r = 0x80;
  local_c8.g = 0x80;
  local_c8.b = 0x80;
  local_c8.mx = 0;
  local_c8.my = 0;
  func_80017EDC((int)puVar8);
  local_c8.w = 0xc;
  local_34 = func_80018640(((char *)0x80012FE0u /* "K:\\WORK\\CDIMAGE\\DEMO\\ItemHelp.arc" */));
  iVar20 = 0;
  puVar13 = ((u16 *)0x8008CB14u);
  do {
    iVar9 = *(int *)P(puVar13 + 2) + (u32)(*(u8 *)0x80010004u) * 0x20;
    bVar1 = *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar9);
    if ((bVar1 != 0xfe) && (*(u8 *)P(puVar13 + 4) < bVar1)) {
      *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar9) = *(u8 *)P(puVar13 + 4);
    }
    iVar20 = iVar20 + 1;
    puVar13 = puVar13 + 6;
  } while (iVar20 < 0x13);
  do {
    rand();
    uVar3 = local_50;
    local_50 = func_8001A890(0);
    uVar3 = local_50 & (local_50 ^ uVar3);
    iVar20 = func_80050BE8(local_50,uVar3);
    uVar10 = (iVar20 + -1) * 0x10000 >> 0x10;
    if (0x1f < uVar10) goto override_jmp_80050fa0_case_2;
                    /* WARNING: Switch is manually overridden */
    switch(uVar10) {
    case 0:
      local_48 = 99;
    default:
override_jmp_80050fa0_case_2:
      break;
    case 1:
      iVar9 = 1;
      iVar20 = 0x10000;
      do {
        iVar20 = (iVar20 >> 0x10) + (u32)(*(u8 *)0x80010004u) * 0x20;
        if (*(char *)P((int)((u32 *)0x8001040Cu) + iVar20) == -2) {
          *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar20) = 1;
        }
        else {
          *(char *)P((int)((u32 *)0x8001040Cu) + iVar20) = *(char *)P((int)((u32 *)0x8001040Cu) + iVar20) + '\x01';
        }
        iVar9 = iVar9 + 1;
        iVar20 = iVar9 * 0x10000;
      } while (iVar9 * 0x10000 >> 0x10 < 9);
      iVar9 = 9;
      iVar20 = 0x90000;
      do {
        iVar20 = (iVar20 >> 0x10) + (u32)(*(u8 *)0x80010004u) * 0x20;
        cVar2 = *(char *)P((int)((u32 *)0x8001040Cu) + iVar20);
        if (cVar2 != -2) {
          *(char *)P((int)((u32 *)0x8001040Cu) + iVar20) = cVar2 + '\x01';
        }
        iVar9 = iVar9 + 1;
        iVar20 = iVar9 * 0x10000;
      } while (iVar9 * 0x10000 >> 0x10 < 0x14);
      iVar20 = 0;
      puVar13 = ((u16 *)0x8008CB14u);
      do {
        iVar9 = *(int *)P(puVar13 + 2) + (u32)(*(u8 *)0x80010004u) * 0x20;
        bVar1 = *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar9);
        if ((bVar1 != 0xfe) && (*(u8 *)P(puVar13 + 4) < bVar1)) {
          *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar9) = *(u8 *)P(puVar13 + 4);
        }
        iVar20 = iVar20 + 1;
        puVar13 = puVar13 + 6;
      } while (iVar20 < 0x13);
      break;
    case 3:
      iVar9 = 9;
      iVar20 = 0x90000;
      do {
        iVar20 = (iVar20 >> 0x10) + (u32)(*(u8 *)0x80010004u) * 0x20;
        iVar9 = iVar9 + 1;
        if (*(char *)P((int)((u32 *)0x8001040Cu) + iVar20) == -2) {
          *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar20) = 1;
        }
        iVar20 = iVar9 * 0x10000;
      } while (iVar9 * 0x10000 >> 0x10 < 0x14);
      break;
    case 7:
      iVar20 = 0;
      do {
        sVar6 = (short)iVar20;
        iVar20 = iVar20 + 1;
        *(u8 *)P((int)((u32 *)0x8001040Cu) + (int)sVar6 + (u32)(*(u8 *)0x80010004u) * 0x20) =
             (((u8 *)0x80010027u))[sVar6];
      } while (iVar20 * 0x10000 >> 0x10 < 0x14);
      func_800380C0(0x20,2,8,8,8);
      func_80038334();
      (*(u8 *)0x80010006u) = 0xff;
      (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) & 0xfe;
      func_8004E7BC(0x10);
      goto override_jmp_80050fa0_case_2;
    case 0x1f:
      if (((*(u8 *)0x80010004u) != 0) &&
         ((((*(char *)0x8001001Au) != '\0' ||
           (*(char *)P((int)((u32 *)0x8001041Cu) + (u32)(*(u8 *)0x80010004u) * 0x20 + 3) == '\x01')) &&
          ((short)iVar11 < 6)))) {
        if ((*(char *)0x8001001Au) == '\0') {
          iVar11 = iVar11 + 1;
          local_40 = local_40 + 1;
        }
        (*(char *)0x8001001Au) = -1;
        *(u8 *)P((int)((u32 *)0x8001041Cu) + (u32)(*(u8 *)0x80010004u) * 0x20 + 3) = 0;
        func_8004ED58((int *)P(0x0),8);
      }
    }
    if (uVar3 == 0x800) {
      func_800380C0(0x20,2,8,8,8);
      func_80038334();
      if ((*(char *)0x80010019u) != '\0') {
        (*(char *)0x80010019u) = -1;
      }
      iVar22 = 0;
      iVar7 = 0;
      do {
        iVar7 = (iVar7 >> 0x10) + (u32)(*(u8 *)0x80010004u) * 0x20;
        iVar22 = iVar22 + 1;
        if (*(char *)P((int)((u32 *)0x8001040Cu) + iVar7) == '\0') {
          *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar7) = 0xfe;
        }
        iVar7 = iVar22 * 0x10000;
      } while (iVar22 * 0x10000 >> 0x10 < 9);
      Mem_Free(P((int)local_34));
      func_80017E8C((int)local_38);
      return;
    }
    iVar9 = 0;
    func_80017804();
    func_80017E48(local_38);
    iVar20 = 0;
    do {
      iVar20 = iVar20 >> 0x10;
      iVar21 = (((u32 *)0x8008CB18u))[iVar20 * 3];
      uVar10 = (u32)*(u8 *)P((int)((u32 *)0x8001040Cu) + iVar21 + (u32)(*(u8 *)0x80010004u) * 0x20);
      if (uVar10 != 0xfe) {
        sVar6 = (((u16 *)0x8008CB14u))[iVar20 * 6];
        sVar19 = (((u16 *)0x8008CB16u))[iVar20 * 6];
        if (uVar10 != 0xff) {
          func_8004B4C4(sVar6 + 0x1a,sVar19 + 8,uVar10);
        }
        func_8004B470(iVar21,sVar6,sVar19,0x1000);
      }
      iVar9 = iVar9 + 1;
      iVar20 = iVar9 * 0x10000;
    } while (iVar9 * 0x10000 >> 0x10 < 0x13);
    func_8004B420((((u16 *)0x8008CB14u))[iVar22 * 6],(((u16 *)0x8008CB16u))[iVar22 * 6],0x1000,-0x3000);
    sVar6 = 0x10;
    if (((uVar3 & 0x4000) == 0) && (sVar6 = 0, (uVar3 & 0x1000) != 0)) {
      sVar6 = -0x10;
    }
    sVar19 = 0x10;
    if (((uVar3 & 0x2000) == 0) && (sVar19 = 0, (uVar3 & 0x8000) != 0)) {
      sVar19 = -0x10;
    }
    iVar21 = (int)sVar19;
    iVar9 = (int)sVar6;
    iVar20 = iVar22;
    if ((iVar21 != 0) || (iVar9 != 0)) {
      iVar18 = 0x7fffffff;
      iVar16 = 0;
      psVar17 = ((u16 *)0x8008CB14u);
      do {
        iVar14 = (int)*psVar17 - ((short)(((u16 *)0x8008CB14u))[iVar22 * 6] + iVar21);
        iVar12 = (int)psVar17[1] - ((short)(((u16 *)0x8008CB16u))[iVar22 * 6] + iVar9);
        iVar15 = iVar14 * iVar14 + iVar12 * iVar12;
        if (iVar15 < iVar18) {
          if (-1 < iVar14 * iVar21) {
            if (-1 < iVar12 * iVar9) {
              if (iVar16 != iVar22) {
                iVar20 = iVar16;
                iVar18 = iVar15;
              }
            }
          }
        }
        iVar16 = iVar16 + 1;
        psVar17 = psVar17 + 6;
      } while (iVar16 < 0x13);
    }
    if (((int)(short)uVar3 & 0xf000U) != 0) {
      func_8004ED58((int *)P(0x0),0xb);
      local_30 = -1;
    }
    if ((int)(short)uVar3 != 0) {
      if (local_50 == 0x40) {
        local_58 = 1;
        iVar22 = (int)*(short *)P(((u32 *)0x8008CB18u) + iVar20 * 3);
        cVar2 = *(char *)P((int)((u32 *)0x8001040Cu) + iVar22 + (u32)(*(u8 *)0x80010004u) * 0x20);
        iVar7 = 0x200;
        if (cVar2 != '\0') {
          uVar3 = 0;
          if (cVar2 == -2) goto LAB_8005158c;
          if ((int)(short)local_40 < (int)(u32)local_48) {
            iVar9 = iVar11 << 0x10;
            if ((((u8 *)0x80010007u))[iVar22] == '\0') {
              iVar11 = iVar11 + 1;
              iVar9 = iVar11 * 0x10000;
            }
            if (iVar9 >> 0x10 < 6) {
              if ((iVar22 != 0x13) || ((*(char *)0x8001001Au) == '\0')) {
                (((u8 *)0x80010007u))[iVar22] = (((u8 *)0x80010007u))[iVar22] + '\x01';
                iVar22 = iVar22 + (u32)(*(u8 *)0x80010004u) * 0x20;
                local_40 = local_40 + 1;
                *(char *)P((int)((u32 *)0x8001040Cu) + iVar22) = *(char *)P((int)((u32 *)0x8001040Cu) + iVar22) + -1
                ;
              }
              func_8004ED58((int *)P(0x0),0xd);
              uVar3 = 0;
              goto LAB_8005158c;
            }
            func_8004ED58((int *)P(0x0),0xc);
            local_30 = 0x14;
            iVar11 = iVar11 + -1;
          }
          else {
            func_8004ED58((int *)P(0x0),0xc);
            local_30 = 0x13;
          }
        }
        uVar3 = 0;
      }
LAB_8005158c:
      if ((uVar3 != 0) && (local_50 == 0x10)) {
        iVar22 = (int)*(short *)P(((u32 *)0x8008CB18u) + iVar20 * 3);
        local_58 = 2;
        cVar2 = (((u8 *)0x80010007u))[iVar22];
        iVar7 = 0x1400;
        if (cVar2 != '\0') {
          if (cVar2 == -1) {
            (((u8 *)0x80010007u))[iVar22] = 0;
            *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar22 + (u32)(*(u8 *)0x80010004u) * 0x20) = 1;
LAB_80051654:
            iVar11 = iVar11 + -1;
          }
          else {
            (((u8 *)0x80010007u))[iVar22] = cVar2 + -1;
            iVar9 = iVar22 + (u32)(*(u8 *)0x80010004u) * 0x20;
            *(char *)P((int)((u32 *)0x8001040Cu) + iVar9) = *(char *)P((int)((u32 *)0x8001040Cu) + iVar9) + '\x01';
            if ((((u8 *)0x80010007u))[iVar22] == '\0') goto LAB_80051654;
          }
          local_40 = local_40 - 1;
          func_8004ED58((int *)P(0x0),0x1f);
        }
        local_30 = -1;
      }
    }
    if ((short)iVar7 < 0x1000) {
      iVar7 = iVar7 + 0xc0;
    }
    if (local_30 == -1) {
      if (*(char *)P((int)((u32 *)0x8001040Cu) + (((u32 *)0x8008CB18u))[iVar20 * 3] + (u32)(*(u8 *)0x80010004u) * 0x20) !=
          -2) {
        local_30 = (((u32 *)0x8008CB18u))[iVar20 * 3] + -1;
      }
      if (local_30 != -1) goto LAB_800516ec;
    }
    else {
LAB_800516ec:
      iVar22 = func_8004E38C((short *)P(local_34),local_30);
      func_800180F8(iVar22,&GStack_78);
      func_8004DC40((u16 *)P(&GStack_78),&local_a0.attribute);
      local_a0.x = -0xa0;
      local_a0.y = -0x78;
      local_a0.r = 0x80;
      local_a0.g = 0x80;
      local_a0.b = 0x80;
      local_a0.attribute = local_a0.attribute | 0x50000000;
      local_a0.mx = 0;
      local_a0.my = 0;
      func_80017F34(iVar22);
      local_a0.x = -0x92;
      local_a0.y = 0x2b;
      GsSortSprite(&local_a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
    }
    iVar22 = iVar7 + 0x10;
    if (local_58 == 1) {
      iVar7 = iVar22;
      if (0x1400 < iVar22 * 0x10000 >> 0x10) {
        local_58 = 0;
      }
    }
    else if (local_58 == 0) {
      iVar7 = iVar7 + -0x10;
      if (iVar7 * 0x10000 >> 0x10 < 0x1000) {
        local_58 = 1;
      }
    }
    else if ((local_58 == 2) && (iVar7 = iVar7 + -0x10, iVar7 * 0x10000 >> 0x10 < 0x1000)) {
      local_58 = 0;
    }
    sVar6 = 0;
    iVar9 = 0;
    iVar22 = 0;
    do {
      uVar10 = (u32)(u8)(((u8 *)0x80010007u))[iVar22 >> 0x10];
      if (uVar10 != 0) {
        if (uVar10 != 0xff) {
          func_8004B4C4(sVar6 * -0x1d + 0xa6,0x66,uVar10);
        }
        func_8004B470(iVar22 >> 0x10,sVar6 * -0x1d + 0x8c,0x5e,0x1000);
        sVar6 = sVar6 + 1;
      }
      uVar5 = local_c8.u;
      iVar9 = iVar9 + 1;
      iVar22 = iVar9 * 0x10000;
    } while (iVar9 * 0x10000 >> 0x10 < 0x14);
    local_c8.x = 0x22;
    uVar10 = (u32)local_48 - (u32)local_40;
    iVar22 = (int)(uVar10 * 0x10000) >> 0x10;
    local_c8.y = -0x34;
    if (iVar22 < 0) {
      uVar10 = -iVar22;
      bVar4 = true;
    }
    else {
      bVar4 = false;
    }
    do {
      sVar6 = (short)uVar10;
      uVar10 = (int)sVar6 / 10;
      local_c8.u = uVar5 + (char)((u32)(((int)sVar6 % 10) * 0x10000) >> 0x10) * (char)local_c8.w;
      GsSortSprite(&local_c8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_c8.x = local_c8.x + -0xc;
    } while ((uVar10 & 0xffff) != 0);
    if (bVar4) {
      local_c8.u = uVar5 + (char)local_c8.w * '\n';
      GsSortSprite(&local_c8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    }
    (*(u16 *)0x8009535Cu) = 2;
    local_c8.u = uVar5;
    func_80016660(0);
    iVar22 = iVar20;
  } while( true );
}

/* PS1 0x80051AD0 */
void func_80051AD0(int param_1,int param_2)
{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  iVar2 = (int)((4 - (u32)*(u16 *)P(param_2 + 10)) * 0x10000) >> 0x10;
  if (iVar2 < 3) {
    if (iVar2 == 2) {
      iVar2 = 1;
      iVar3 = 0x10000;
      do {
        iVar4 = param_1 + (iVar3 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
        if (*(char *)P(iVar4 + 0x40c) == -2) {
          *(u8 *)P(iVar4 + 0x40c) = 0;
        }
        iVar2 = iVar2 + 1;
        iVar3 = param_1 + (iVar3 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
        iVar4 = iVar2 * 0x10000 >> 0x10;
        *(char *)P(iVar3 + 0x40c) = *(char *)P(iVar3 + 0x40c) + '\x01';
        iVar3 = iVar2 * 0x10000;
      } while (iVar4 < 9);
      while (iVar4 < 0x14) {
        iVar3 = param_1 + (iVar2 * 0x10000 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
        cVar1 = *(char *)P(iVar3 + 0x40c);
        if (cVar1 != -2) {
          *(char *)P(iVar3 + 0x40c) = cVar1 + '\x01';
        }
        iVar2 = iVar2 + 1;
        iVar4 = iVar2 * 0x10000 >> 0x10;
      }
    }
    else {
      iVar3 = 1;
      if (iVar2 == 1) {
        iVar2 = 1;
        iVar3 = 0x10000;
        do {
          iVar4 = param_1 + (iVar3 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
          if (*(char *)P(iVar4 + 0x40c) == -2) {
            *(u8 *)P(iVar4 + 0x40c) = 0;
          }
          iVar2 = iVar2 + 1;
          iVar3 = param_1 + (iVar3 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
          iVar4 = iVar2 * 0x10000 >> 0x10;
          *(char *)P(iVar3 + 0x40c) = *(char *)P(iVar3 + 0x40c) + '\x01';
          iVar3 = iVar2 * 0x10000;
        } while (iVar4 < 9);
        while (iVar4 < 0x14) {
          iVar3 = param_1 + (iVar2 * 0x10000 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
          cVar1 = *(char *)P(iVar3 + 0x40c);
          if (cVar1 != -2) {
            *(char *)P(iVar3 + 0x40c) = cVar1 + '\x01';
          }
          iVar2 = iVar2 + 1;
          iVar4 = iVar2 * 0x10000 >> 0x10;
        }
        sVar5 = 5;
        do {
          iVar2 = rand();
          iVar2 = (iVar2 % 0x12 + 1) * 0x10000 >> 0x10;
          if (iVar2 < 9) {
            iVar3 = param_1 + iVar2 + (u32)*(u8 *)P(param_1 + 4) * 0x20;
            if (*(char *)P(iVar3 + 0x40c) == -2) {
              *(u8 *)P(iVar3 + 0x40c) = 0;
            }
            iVar2 = param_1 + iVar2 + (u32)*(u8 *)P(param_1 + 4) * 0x20;
            sVar5 = sVar5 + -1;
            *(char *)P(iVar2 + 0x40c) = *(char *)P(iVar2 + 0x40c) + '\x01';
          }
          else {
            iVar2 = param_1 + iVar2 + (u32)*(u8 *)P(param_1 + 4) * 0x20;
            cVar1 = *(char *)P(iVar2 + 0x40c);
            if (cVar1 != -2) {
              *(char *)P(iVar2 + 0x40c) = cVar1 + '\x01';
              sVar5 = sVar5 + -1;
            }
          }
        } while (sVar5 != 0);
      }
      else {
        iVar2 = 0x10000;
        do {
          iVar4 = param_1 + (iVar2 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
          if (*(char *)P(iVar4 + 0x40c) == -2) {
            *(u8 *)P(iVar4 + 0x40c) = 0;
          }
          iVar3 = iVar3 + 1;
          iVar2 = param_1 + (iVar2 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
          iVar4 = iVar3 * 0x10000 >> 0x10;
          *(char *)P(iVar2 + 0x40c) = *(char *)P(iVar2 + 0x40c) + '\x02';
          iVar2 = iVar3 * 0x10000;
        } while (iVar4 < 9);
        while (iVar4 < 0x14) {
          iVar2 = param_1 + (iVar3 * 0x10000 >> 0x10) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
          cVar1 = *(char *)P(iVar2 + 0x40c);
          if (cVar1 != -2) {
            *(char *)P(iVar2 + 0x40c) = cVar1 + '\x02';
          }
          iVar3 = iVar3 + 1;
          iVar4 = iVar3 * 0x10000 >> 0x10;
        }
        iVar2 = param_1 + (int)*(short *)P(((u8 *)0x8008CA54u) + (u32)*(u8 *)P(param_1 + 5) * 2) +
                          (u32)*(u8 *)P(param_1 + 4) * 0x20;
        if (*(char *)P(iVar2 + 0x40c) == -2) {
          *(u8 *)P(iVar2 + 0x40c) = 1;
        }
      }
    }
  }
  else {
    sVar5 = 5;
    if (iVar2 == 4) {
      sVar5 = 3;
    }
    while (sVar5 != 0) {
      iVar2 = rand();
      iVar2 = (iVar2 % 0x12 + 1) * 0x10000 >> 0x10;
      if (iVar2 < 9) {
        iVar3 = param_1 + iVar2 + (u32)*(u8 *)P(param_1 + 4) * 0x20;
        if (*(char *)P(iVar3 + 0x40c) == -2) {
          *(u8 *)P(iVar3 + 0x40c) = 0;
        }
        iVar2 = param_1 + iVar2 + (u32)*(u8 *)P(param_1 + 4) * 0x20;
        sVar5 = sVar5 + -1;
        *(char *)P(iVar2 + 0x40c) = *(char *)P(iVar2 + 0x40c) + '\x01';
      }
      else {
        iVar2 = param_1 + iVar2 + (u32)*(u8 *)P(param_1 + 4) * 0x20;
        cVar1 = *(char *)P(iVar2 + 0x40c);
        if (cVar1 != -2) {
          *(char *)P(iVar2 + 0x40c) = cVar1 + '\x01';
          sVar5 = sVar5 + -1;
        }
      }
    }
  }
  iVar2 = param_1 + (u32)*(u8 *)P(param_1 + 4) * 0x20;
  if (*(char *)P(iVar2 + 0x41f) != -2) {
    *(u8 *)P(iVar2 + 0x41f) = 1;
  }
  return;
}

/* PS1 0x80051FAC */
/*CHECK 15 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80051FAC(void)
{
  u8 __frame[176] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  int bVar2;
  u16 uVar3;
  u8 uVar4;
  u32 uVar5;
  char cVar6;
  u16 uVar7;
  short sVar8;
  u16 *puVar9;
  int iVar10;
  int iVar11;
  u32 uVar12;
  int iVar13;
  u32 in_t1;
  u32 in_t2;
  u32 uVar14;
  u32 uVar15;
  u32 in_t3;
  u32 uVar16;
  u32 uVar17;
  u32 *puVar18;
  u32 uVar19;
  GsSPRITE local_d8;
  GsSPRITE local_80;
  GsIMAGE GStack_58;
  GsBG *local_34;
  u32 *local_30;
  FRAME(u16, 120) = 0;
  func_800293D8(0,-1);
  func_8001AA94(0,0,0,0);
  func_800380C0(0x20,2,8,8,8);
  uVar19 = 0;
  func_80038334();
  func_8004DBE8((u8 *)P(&FRAME(u32, 0)));
  puVar9 = func_8004DA18((u8 *)P(&FRAME(u32, 0)),(u16)(*(u8 *)0x80010005u));
  FRAME(u32, 16) = psx_ulw((void *)P(puVar9));
  uVar14 = psx_ulw((void *)P((puVar9 + 2)));
  uVar16 = psx_ulw((void *)P((puVar9 + 4)));
  psx_usw((u8 *)P(&FRAME(u32, 16)), FRAME(u32, 16));
  psx_usw((u8 *)P(&FRAME(u32, 20)), uVar14);
  FRAME(u32, 20) = (u32)uVar14;
  psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), uVar16);
  (*(u32 *)0x8001004Cu) = FRAME(u32, 0);
  (*(u32 *)0x80010050u) = FRAME(u32, 4);
  (*(u32 *)0x80010054u) = FRAME(u32, 8);
  puVar18 = (u32 *)P((u32)(*(u8 *)0x80010004u) * 0x1d4 + (u32)(*(u8 *)0x80010005u) * 0x24 + -0x7ffeff9c +
                    (u32)(*(u8 *)0x80010006u) * 0xc);
  uVar14 = FRAME(u32, 0);
  uVar15 = FRAME(u32, 4);
  uVar17 = FRAME(u32, 8);
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = uVar16;
  puVar9 = func_8004DA18((u8 *)P(puVar18),(u16)(*(u8 *)0x80010005u));
  FRAME(u32, 32) = psx_ulw((void *)P(puVar9));
  uVar14 = psx_ulw((void *)P((puVar9 + 2)));
  uVar16 = psx_ulw((void *)P((puVar9 + 4)));
  psx_usw((u8 *)P(&FRAME(u32, 32)), FRAME(u32, 32));
  psx_usw((u8 *)P(&FRAME(u32, 36)), uVar14);
  FRAME(u32, 36) = (u32)uVar14;
  psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 40)), uVar16);
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0)) = uVar16;
  uVar5 = (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0));
  (*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0)) = SUB42(uVar16,0);
  bVar2 = (short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0)) < (short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0));
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0)) = uVar5;
  if (bVar2) {
    *puVar18 = FRAME(u32, 0);
    puVar18[1] = FRAME(u32, 4);
    puVar18[2] = FRAME(u32, 8);
    psx_usw((u8 *)P(&FRAME(u32, 32)), FRAME(u32, 16));
    FRAME(u32, 32) = FRAME(u32, 16);
    psx_usw((u8 *)P(&FRAME(u32, 36)), FRAME(u32, 20));
    FRAME(u32, 36) = FRAME(u32, 20);
    psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 40)), (u32)(*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)));
    (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0)) = (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0));
  }
  if ((((u8 *)0x80011EB0u))[(*(int *)0x80095774u) * 0x1c] == '\0') {
    func_800535E0();
  }
  if ((*(u8 *)0x80010005u) != 7) {
    puVar18 = func_80018640(((char *)0x80012FC0u /* "K:\\WORK\\CDIMAGE\\DEMO\\number.tim" */));
    func_800180F8((int)puVar18,&GStack_58);
    func_8004DC40((u16 *)P(&GStack_58),&local_d8.attribute);
    local_d8.attribute = local_d8.attribute | 0x50000000;
    local_d8.x = -0x8c;
    local_d8.y = -0x28;
    local_d8.r = 0x80;
    local_d8.g = 0x80;
    local_d8.b = 0x80;
    local_d8.mx = 0;
    local_d8.my = 0;
    func_80017EDC((int)puVar18);
    local_d8.w = 0xc;
    puVar18 = func_80018640(((char *)0x80013004u /* "K:\\WORK\\CDIMAGE\\DEMO\\result.tim" */));
    local_34 = (GsBG *)P(func_8004E6AC((int)puVar18));
    Mem_Free(P((int)puVar18));
    local_30 = func_80018640(((char *)0x80013024u /* "K:\\WORK\\CDIMAGE\\DEMO\\Ranks.Arc" */));
    iVar10 = func_8004E38C((short *)P(local_30),(int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 2)));
    func_800180F8(iVar10,&GStack_58);
    func_8004DC40((u16 *)P(&GStack_58),&local_80.attribute);
    local_80.x = -0xa0;
    local_80.y = -0x78;
    local_80.r = 0x80;
    local_80.g = 0x80;
    local_80.b = 0x80;
    local_80.attribute = local_80.attribute | 0x50000000;
    local_80.mx = 0;
    local_80.my = 0;
    func_80017F34(iVar10);
    func_8004DFBC(10,1);
    while( true ) {
      uVar7 = func_8001A890(0);
      uVar3 = uVar7 & (uVar7 ^ FRAME(u16, 120));
      FRAME(u16, 120) = uVar7;
      if ((uVar3 & 0x40) != 0) break;
      if ((uVar3 & 0x10) != 0) {
        uVar19 = 2;
        goto LAB_800532dc;
      }
      uVar19 = 1;
      if ((uVar3 & 0x800) != 0) goto LAB_800532dc;
      func_80017804();
      func_80017E48(local_34);
      func_8005029C(&local_d8,FRAME(u32, 8),0x61,-99,0);
      uVar4 = local_d8.u;
      uVar12 = FRAME(u32, 4) & 0xff;
      local_d8.x = 10;
      local_d8.y = -0x37;
      if ((int)uVar12 < 0) {
        uVar12 = -uVar12;
        bVar2 = true;
      }
      else {
        bVar2 = false;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      local_d8.x = 0x28;
      local_d8.y = -0x37;
      uVar12 = (FRAME(u32, 0) >> 8 & 0xff) - (FRAME(u32, 0) & 0xff);
      if ((int)uVar12 < 0) {
        uVar12 = -uVar12;
        bVar2 = true;
      }
      else {
        bVar2 = false;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = (u32)FRAME(u32, 16) & 0xffff;
      local_d8.x = 0x52;
      local_d8.y = -0x37;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 0)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 0));
        bVar2 = true;
      }
      else {
        bVar2 = false;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = (u32)FRAME(u32, 32) & 0xffff;
      local_d8.x = 0x7f;
      local_d8.y = -0x37;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 32)) + 0)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 32)) + 0));
        bVar2 = true;
      }
      else {
        bVar2 = false;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = FRAME(u32, 0) >> 0x18;
      local_d8.x = 10;
      local_d8.y = -0x1b;
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      uVar12 = FRAME(u32, 0) >> 8 & 0xff;
      local_d8.x = 0x28;
      local_d8.y = -0x1b;
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      uVar12 = (u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 2));
      local_d8.x = 0x52;
      local_d8.y = -0x1b;
      bVar2 = false;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 2)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 2));
        bVar2 = true;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = (u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 32)) + 2));
      local_d8.x = 0x7f;
      local_d8.y = -0x1b;
      bVar2 = false;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 32)) + 2)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 32)) + 2));
        bVar2 = true;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = FRAME(u32, 0) >> 0x10 & 0xff;
      local_d8.x = 0x1c;
      local_d8.y = 3;
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      uVar12 = (u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 2));
      local_d8.x = 0x52;
      local_d8.y = 3;
      bVar2 = false;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 2)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 2));
        bVar2 = true;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = (u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 36)) + 2));
      local_d8.x = 0x7f;
      local_d8.y = 3;
      bVar2 = false;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 36)) + 2)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 36)) + 2));
        bVar2 = true;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = FRAME(u32, 4) >> 8 & 0xff;
      local_d8.x = 0x1c;
      local_d8.y = 0x20;
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      uVar12 = (u32)FRAME(u32, 20) & 0xffff;
      local_d8.x = 0x52;
      local_d8.y = 0x20;
      bVar2 = false;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 0)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 0));
        bVar2 = true;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = (u32)FRAME(u32, 36) & 0xffff;
      local_d8.x = 0x7f;
      local_d8.y = 0x20;
      bVar2 = false;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 36)) + 0)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 36)) + 0));
        bVar2 = true;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) & 0xffff;
      local_d8.x = 0x52;
      local_d8.y = 0x3e;
      bVar2 = false;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0));
        bVar2 = true;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      uVar12 = (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0)) & 0xffff;
      local_d8.x = 0x7f;
      local_d8.y = 0x3e;
      bVar2 = false;
      if ((short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0)) < 0) {
        uVar12 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 40)) + 0));
        bVar2 = true;
      }
      do {
        sVar8 = (short)uVar12;
        uVar12 = (int)sVar8 / 10;
        local_d8.u = uVar4 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_d8.w;
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_d8.x = local_d8.x + -0xc;
      } while ((uVar12 & 0xffff) != 0);
      if (bVar2) {
        local_d8.u = uVar4 + (char)local_d8.w * '\n';
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      local_80.x = -0x19;
      local_80.y = 0x52;
      local_d8.u = uVar4;
      iVar10 = rsin(((*(int *)0x80095358u) * 0x1000) / 0x5a);
      iVar10 = iVar10 * 0x7f;
      if (iVar10 < 0) {
        iVar10 = iVar10 + 0xfff;
      }
      local_80.r = (char)(iVar10 >> 0xc) + '\x7f';
      local_80.g = local_80.r;
      local_80.b = local_80.r;
      GsSortSprite(&local_80,((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
      if ((*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 2)) == 4) {
        iVar13 = (*(int *)0x80095358u) * 0x1000;
        iVar10 = (((u32 *)0x8008C700u))[*(short *)P(((u8 *)0x8008CA54u) + (u32)(*(u8 *)0x80010005u) * 2)];
        *(u16 *)P(iVar10 + 0x6c) = 0xff88;
        *(u16 *)P(iVar10 + 0x6e) = 0x4c;
        *(u16 *)P(iVar10 + 0x84) = 0x1000;
        *(u16 *)P(iVar10 + 0x86) = 0x1000;
        iVar13 = rcos(iVar13 / 0x5a);
        iVar13 = iVar13 * 0x50;
        if (iVar13 < 0) {
          iVar13 = iVar13 + 0xfff;
        }
        cVar6 = (char)(iVar13 >> 0xc) + '\x7f';
        *(char *)P(iVar10 + 0x7e) = cVar6;
        *(char *)P(iVar10 + 0x7d) = cVar6;
        *(char *)P(iVar10 + 0x7c) = cVar6;
        GsSortSprite((GsSPRITE *)P(iVar10 + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
      }
      (*(u16 *)0x8009535Cu) = 2;
      func_80016660(0);
    }
    uVar19 = 0;
LAB_800532dc:
    func_80017E8C((int)local_34);
    Mem_Free(P((int)local_30));
  }
  func_80051AD0(-0x7fff0000,A(&FRAME(u32, 16)));
  func_800380C0(0x20,2,8,8,8);
  func_80038334();
  iVar10 = 1;
  if ((u8)(((u8 *)0x80010060u))[(*(u8 *)0x80010004u)] < (u8)(((u8 *)0x80011EB0u))[(u32)(*(u8 *)0x80010005u) * 0x1c]) {
    (((u8 *)0x80010060u))[(*(u8 *)0x80010004u)] = (((u8 *)0x80011EB0u))[(u32)(*(u8 *)0x80010005u) * 0x1c];
  }
  iVar13 = 0x10000;
  do {
    iVar13 = iVar13 >> 0x10;
    cVar6 = *(char *)P((*(int *)0x80088044u) + iVar13 + 0xb4);
    if (cVar6 == -1) {
      *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar13 + (u32)(*(u8 *)0x80010004u) * 0x20) = 0xff;
    }
    else if (cVar6 != '\0') {
      iVar11 = iVar13 + (u32)(*(u8 *)0x80010004u) * 0x20;
      if (*(char *)P((int)((u32 *)0x8001040Cu) + iVar11) == -2) {
        *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar11) = 0;
      }
      iVar11 = iVar13 + (u32)(*(u8 *)0x80010004u) * 0x20;
      *(char *)P((int)((u32 *)0x8001040Cu) + iVar11) =
           *(char *)P((int)((u32 *)0x8001040Cu) + iVar11) + *(char *)P((*(int *)0x80088044u) + iVar13 + 0xb4);
      iVar13 = iVar13 + (u32)(*(u8 *)0x80010004u) * 0x20;
      if (99 < *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar13)) {
        *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar13) = 99;
      }
    }
    (((u8 *)0x80010007u))[(short)iVar10] = 0;
    iVar10 = iVar10 + 1;
    iVar13 = iVar10 * 0x10000;
  } while (iVar10 * 0x10000 >> 0x10 < 0x14);
  iVar10 = 0;
  do {
    iVar13 = iVar10 + 1;
    (((u8 *)0x80010027u))[iVar10] =
         *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar10 + (u32)(*(u8 *)0x80010004u) * 0x20);
    iVar10 = iVar13;
  } while (iVar13 < 0x14);
  if (((*(char *)0x8001005Cu) != '\0') && ((*(u8 *)0x80010005u) != 7)) {
    func_800501C4();
  }
  if (uVar19 == 1) {
    (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) | 1;
    goto LAB_800535a8;
  }
  if (uVar19 < 2) {
    if (uVar19 != 0) goto LAB_800535a8;
    (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) & 0xfe;
    if ((*(u8 *)0x80010005u) != 7) {
      (*(u8 *)0x80010005u) = *(u8 *)P(((u16 *)0x8008C988u) + (u8)(((u8 *)0x80011EB0u))[(u32)(*(u8 *)0x80010005u) * 0x1c] + 1)
      ;
      (*(u8 *)0x80010006u) = 0xff;
      goto LAB_800535a8;
    }
    iVar10 = 0x12;
  }
  else {
    if (uVar19 != 2) goto LAB_800535a8;
    (*(u8 *)0x80010006u) = 0xff;
    iVar10 = 0x10;
  }
  func_8004E7BC(iVar10);
LAB_800535a8:
  func_8004E7BC(0x11);
  return;
}

