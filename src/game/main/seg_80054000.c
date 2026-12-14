/* MAIN.EXE 0x80054000-0x80056000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x800547D4 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800547D4(void)
{
  u8 __frame[96] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *puVar1;
  GsCOORDINATE2 *pGVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  u16 uVar6;
  u32 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  GsIMAGE GStack_148;
  GsSPRITE local_128;
  GsSPRITE local_100;
  GsSPRITE local_d8;
  GsSPRITE local_b0;
  GsSPRITE local_88;
  GsIMAGE GStack_58;
  GsBG *local_34;
  u32 *local_30;
  iVar10 = 1;
  iVar8 = 0x80;
  iVar9 = 0;
  FRAME(u16, 40) = 0;
  func_800293D8(0,-1);
  func_8001AA94(0,0,0,0);
  iVar4 = 0;
  do {
    iVar5 = iVar4 + 1;
    (((u8 *)0x80010027u))[iVar4] = *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar4 + (u32)(*(u8 *)0x80010004u) * 0x20)
    ;
    iVar4 = iVar5;
  } while (iVar5 < 0x14);
  func_800380C0(0x20,2,8,8,8);
  func_80038334();
  FRAME(RECT, 0).w = 0x400;
  FRAME(RECT, 0).x = 0;
  FRAME(RECT, 0).y = 0;
  FRAME(RECT, 0).h = 0x200;
  ClearImage(&FRAME(RECT, 0),'\0','\0','\0');
  DrawSync(0);
  puVar1 = func_80018640(((char *)0x800130A4u /* "K:\\WORK\\CDIMAGE\\DEMO\\start\\fadeio.tim" */));
  func_800180F8((int)puVar1,&GStack_148);
  func_80017EDC((int)puVar1);
  pGVar2 = func_80017048((u32 *)P(0x0),(u16 *)P(&GStack_148));
  pGVar2[1].coord.t[0] = pGVar2[1].coord.t[0] | 0x60000000;
  psVar3 = (short *)P(func_800189C4(((char *)0x80012F84u /* "K:\\WORK\\CDIMAGE\\DEMO\\" */),
                                 (((u32 *)0x8008CC40u))[(*(u8 *)0x80010004u)]));
  iVar4 = func_8004E38C(psVar3,0);
  local_34 = (GsBG *)P(func_8004E6AC(iVar4));
  local_30 = func_80018640(((char *)0x800130CCu /* "K:\\WORK\\CDIMAGE\\DEMO\\Gover.Arc" */));
  iVar4 = func_8004E38C((short *)P(local_30),0);
  func_800180F8(iVar4,&GStack_58);
  func_8004DC40((u16 *)P(&GStack_58),&local_128.attribute);
  local_128.y = -0x28;
  local_128.x = 0;
  local_128.r = 0x80;
  local_128.g = 0x80;
  local_128.b = 0x80;
  local_128.attribute = local_128.attribute | 0x50000000;
  local_128.my = local_128.h >> 1;
  local_128.mx = local_128.w >> 1;
  func_80017F34(iVar4);
  iVar4 = func_8004E38C((short *)P(local_30),1);
  func_800180F8(iVar4,&GStack_58);
  func_8004DC40((u16 *)P(&GStack_58),&local_88.attribute);
  local_88.y = 0x5f;
  local_88.x = 0;
  local_88.r = 0x80;
  local_88.g = 0x80;
  local_88.b = 0x80;
  local_88.mx = local_88.w >> 1;
  local_88.my = local_88.h >> 1;
  func_80017F34(iVar4);
  iVar4 = func_8004E38C(psVar3,1);
  func_800180F8(iVar4,&GStack_58);
  func_8004DC40((u16 *)P(&GStack_58),&local_100.attribute);
  local_100.x = 0;
  local_100.y = 0;
  local_100.r = 0;
  local_100.g = 0;
  local_100.b = 0;
  local_100.attribute = local_100.attribute | 0x50000000;
  local_100.my = local_100.h >> 1;
  local_100.mx = local_100.w >> 1;
  func_80017F34(iVar4);
  iVar4 = func_8004E38C(psVar3,2);
  func_800180F8(iVar4,&GStack_58);
  func_8004DC40((u16 *)P(&GStack_58),&local_d8.attribute);
  local_d8.y = 0x14;
  local_d8.x = 0;
  local_d8.r = 0;
  local_d8.g = 0;
  local_d8.b = 0;
  local_d8.attribute = local_d8.attribute | 0x50000000;
  local_d8.mx = local_d8.w >> 1;
  local_d8.my = local_d8.h >> 1;
  func_80017F34(iVar4);
  iVar4 = func_8004E38C(psVar3,3);
  func_800180F8(iVar4,&GStack_58);
  func_8004DC40((u16 *)P(&GStack_58),&local_b0.attribute);
  local_b0.y = 0x28;
  local_b0.x = 0;
  local_b0.r = 0;
  local_b0.g = 0;
  local_b0.b = 0;
  local_b0.attribute = local_b0.attribute | 0x50000000;
  local_b0.mx = local_b0.w >> 1;
  local_b0.my = local_b0.h >> 1;
  func_80017F34(iVar4);
  DrawSync(0);
  VSync(0);
  func_8004DFBC(9,0);
  do {
    func_80017804();
    func_80017E48(local_34);
    uVar6 = FRAME(u16, 40);
    if (4 < iVar10 - 1U) goto switchD_80054bc0_default;
                    /* WARNING: Switch is manually overridden */
    switch(iVar10 - 1U) {
    case 0:
      iVar8 = iVar8 + -2;
      if (iVar8 * 0x10000 < 1) {
        iVar10 = 2;
        iVar8 = 0;
        FRAME(RECT, 0).x = 0x280;
        FRAME(RECT, 0).y = 0x168;
        FRAME(RECT, 0).w = 0x100;
        (*(int *)0x80095358u) = 0;
        FRAME(RECT, 0).h = 0x28;
      }
      uVar6 = (u16)iVar8;
      goto LAB_80054fec;
    case 1:
      FRAME(u16, 40) = func_8001A890(0);
      uVar6 = FRAME(u16, 40) & (FRAME(u16, 40) ^ uVar6);
      if (((uVar6 & 0x40) == 0) || (0x23a < (*(int *)0x80095358u))) {
        if (0x4b < (*(int *)0x80095358u)) {
          iVar9 = iVar9 + 1;
          if (0x7f < iVar9) {
            iVar9 = 0x80;
          }
          local_128.r = (u8)iVar9;
          local_128.g = local_128.r;
          local_128.b = local_128.r;
          GsSortSprite(&local_128,((GsOT *)P(P(*(u32 *)0x80095B08u))),10);
        }
        if (0x118 < (*(int *)0x80095358u)) {
          uVar7 = 0xffffff80;
          if (local_100.b + 1 < 0x80) {
            uVar7 = local_100.b + 1;
          }
          local_100.r = (u8)uVar7;
          local_100.g = local_100.r;
          local_100.b = local_100.r;
          GsSortSprite(&local_100,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
        }
        if (0x15e < (*(int *)0x80095358u)) {
          uVar7 = 0xffffff80;
          if (local_d8.b + 1 < 0x80) {
            uVar7 = local_d8.b + 1;
          }
          local_d8.r = (u8)uVar7;
          local_d8.g = local_d8.r;
          local_d8.b = local_d8.r;
          GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
        }
        if (0x1a4 < (*(int *)0x80095358u)) {
          uVar7 = 0xffffff80;
          if (local_b0.b + 1 < 0x80) {
            uVar7 = local_b0.b + 1;
          }
          local_b0.r = (u8)uVar7;
          local_b0.g = local_b0.r;
          local_b0.b = local_b0.r;
          GsSortSprite(&local_b0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
        }
        if (0x23a < (*(int *)0x80095358u)) goto LAB_80054ec4;
      }
      else {
        iVar10 = 3;
        local_128.b = 0x80;
        local_128.g = 0x80;
        local_128.r = 0x80;
        local_100.b = 0x80;
        local_100.g = 0x80;
        local_100.r = 0x80;
        local_d8.b = 0x80;
        local_d8.g = 0x80;
        local_d8.r = 0x80;
        local_b0.b = 0x80;
        local_b0.g = 0x80;
        local_b0.r = 0x80;
        GsSortSprite(&local_128,((GsOT *)P(P(*(u32 *)0x80095B08u))),10);
        GsSortSprite(&local_100,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
        GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
        GsSortSprite(&local_b0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
        GsSortSprite(&local_88,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
      }
      break;
    case 2:
      FRAME(u16, 40) = func_8001A890(0);
      uVar6 = FRAME(u16, 40) & (FRAME(u16, 40) ^ uVar6);
      GsSortSprite(&local_128,((GsOT *)P(P(*(u32 *)0x80095B08u))),10);
      GsSortSprite(&local_100,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
      GsSortSprite(&local_d8,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
      GsSortSprite(&local_b0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
LAB_80054ec4:
      GsSortSprite(&local_88,((GsOT *)P(P(*(u32 *)0x80095B08u))),0x50);
      if ((uVar6 & 0x40) != 0) {
        iVar10 = 4;
      }
      if (((uVar6 & 0x800) != 0) || (0xa8b < (*(int *)0x80095358u))) {
        iVar10 = 5;
      }
      break;
    case 3:
      iVar4 = (iVar8 + 4) * 0x10000 >> 0x10;
      if (0x7f < iVar4) {
        (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) | 1;
        Mem_Free(P((int)psVar3));
        Mem_Free(P((int)local_30));
        Mem_Free(P((int)pGVar2));
        func_80017E8C((int)local_34);
        iVar5 = 0x11;
LAB_80054fdc:
        func_8004E7BC(iVar5);
      }
      goto LAB_80054fe8;
    case 4:
      iVar4 = (iVar8 + 4) * 0x10000 >> 0x10;
      if (0x7f < iVar4) {
        (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) & 0xfe;
        Mem_Free(P((int)psVar3));
        Mem_Free(P((int)local_30));
        Mem_Free(P((int)pGVar2));
        func_80017E8C((int)local_34);
        iVar5 = 0x10;
        (*(u8 *)0x80010006u) = 0xff;
        goto LAB_80054fdc;
      }
LAB_80054fe8:
      uVar6 = (u16)iVar4;
      iVar8 = iVar8 + 4;
LAB_80054fec:
      func_80055330((int)pGVar2,uVar6);
    }
switchD_80054bc0_default:
    (*(u16 *)0x8009535Cu) = 2;
    func_80016660(0);
  } while( true );
}

/* PS1 0x8005505C */
void func_8005505C(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  (*(u8 *)0x80010007u) = 0xff;
  iVar3 = 1;
  iVar1 = 0x10000;
  do {
    (((u8 *)0x80010007u))[iVar1 >> 0x10] = 0;
    iVar3 = iVar3 + 1;
    iVar2 = iVar3 * 0x10000 >> 0x10;
    iVar1 = iVar3 * 0x10000;
  } while (iVar2 < 9);
  while (iVar2 < 0x14) {
    (((u8 *)0x80010007u))[iVar3 * 0x10000 >> 0x10] = 0xfe;
    iVar3 = iVar3 + 1;
    iVar2 = iVar3 * 0x10000 >> 0x10;
  }
  return;
}

/* PS1 0x800550E0 */
void func_800550E0(void)
{
  int iVar1;
  int iVar2;
  iVar1 = 0;
  do {
    iVar2 = iVar1 + 1;
    (((u8 *)0x80010027u))[iVar1] = *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar1 + (u32)(*(u8 *)0x80010004u) * 0x20)
    ;
    iVar1 = iVar2;
  } while (iVar2 < 0x14);
  return;
}

/* PS1 0x8005511C */
void func_8005511C(void)
{
  short sVar1;
  int iVar2;
  iVar2 = 0;
  do {
    sVar1 = (short)iVar2;
    iVar2 = iVar2 + 1;
    *(u8 *)P((int)((u32 *)0x8001040Cu) + (int)sVar1 + (u32)(*(u8 *)0x80010004u) * 0x20) =
         (((u8 *)0x80010027u))[sVar1];
  } while (iVar2 * 0x10000 >> 0x10 < 0x14);
  func_800380C0(0x20,2,8,8,8);
  func_80038334();
  (*(u8 *)0x80010006u) = 0xff;
  (*(u8 *)0x80010048u) = (*(u8 *)0x80010048u) & 0xfe;
  func_8004E7BC(0x10);
  return;
}

/* PS1 0x800551BC */
void func_800551BC(GsSPRITE *param_1,u32 param_2,short param_3,short param_4)
{
  u8 uVar1;
  int bVar2;
  short sVar3;
  param_1->x = param_3;
  param_1->y = param_4;
  if ((short)param_2 < 0) {
    param_2 = -(int)(short)param_2;
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  do {
    sVar3 = (short)param_2;
    param_2 = (int)sVar3 / 10;
    uVar1 = param_1->u;
    param_1->u = uVar1 + (char)((u32)(((int)sVar3 % 10) * 0x10000) >> 0x10) * (char)param_1->w;
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    param_1->u = uVar1;
    param_1->x = param_1->x + -0xc;
  } while ((param_2 & 0xffff) != 0);
  if (bVar2) {
    param_1->u = uVar1 + (char)param_1->w * '\n';
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    param_1->u = uVar1;
  }
  return;
}

/* PS1 0x800552D8 */
void func_800552D8(int param_1)
{
  u8 bVar1;
  int iVar2;
  u16 *puVar3;
  int iVar4;
  iVar4 = 0;
  puVar3 = ((u16 *)0x8008CB14u);
  do {
    iVar2 = param_1 + *(int *)P(puVar3 + 2) + (u32)*(u8 *)P(param_1 + 4) * 0x20;
    bVar1 = *(u8 *)P(iVar2 + 0x40c);
    if ((bVar1 != 0xfe) && (*(u8 *)P(puVar3 + 4) < bVar1)) {
      *(u8 *)P(iVar2 + 0x40c) = *(u8 *)P(puVar3 + 4);
    }
    iVar4 = iVar4 + 1;
    puVar3 = puVar3 + 6;
  } while (iVar4 < 0x13);
  return;
}

/* PS1 0x80055330 */
void func_80055330(int param_1,u16 param_2)
{
  u8 uVar1;
  short sVar2;
  u32 uVar3;
  int iVar4;
  u32 uVar5;
  uVar5 = *(u32 *)P(param_1 + 0x68) & 0x8fffffff;
  *(u32 *)P(param_1 + 0x68) = uVar5;
  uVar3 = 0x50000000;
  if (0 < (int)((u32)param_2 << 0x10)) {
    uVar3 = 0x60000000;
  }
  *(u32 *)P(param_1 + 0x68) = uVar5 | uVar3;
  iVar4 = (int)(short)param_2;
  if (iVar4 < 0) {
    iVar4 = -iVar4;
  }
  uVar1 = (u8)iVar4;
  *(u8 *)P(param_1 + 0x7e) = uVar1;
  *(u8 *)P(param_1 + 0x7d) = uVar1;
  *(u8 *)P(param_1 + 0x7c) = uVar1;
  *(u16 *)P(param_1 + 0x6e) = 0xff88;
  if (-0x79 < (int)(*(u16 *)P(param_1 + 0x72) + 0x78)) {
    do {
      *(u16 *)P(param_1 + 0x6c) = 0xff60;
      do {
        GsSortSprite((GsSPRITE *)P(param_1 + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
        sVar2 = *(short *)P(param_1 + 0x6c) + *(short *)P(param_1 + 0x70);
        *(short *)P(param_1 + 0x6c) = sVar2;
      } while (sVar2 < 0xa1);
      sVar2 = *(short *)P(param_1 + 0x6e) + *(u16 *)P(param_1 + 0x72);
      *(short *)P(param_1 + 0x6e) = sVar2;
    } while ((int)sVar2 <= (int)(*(u16 *)P(param_1 + 0x72) + 0x78));
  }
  return;
}

/* PS1 0x8005545C */
/*CHECK 19 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 21 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_8005545C(u32 param_1,char *param_2,u8 *param_3,int param_4,short param_5)
{
  u8 __frame[8440] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  u32 *puVar6;
  u32 *puVar7;
  u32 in_t0;
  u32 uVar8;
  u32 in_t1;
  u32 uVar9;
  u32 uVar10;
  u32 in_t2;
  u32 uVar11;
  u32 in_t3;
  u32 uVar12;
  u32 uVar13;
  FRAME(u8, 200) = 0x53;
  FRAME(u8, 201) = 0x43;
  FRAME(u8, 202) = 0x13;
  FRAME(u8, 203) = 1;
  sprintf(FRAME_ARR(char, 64, 204),((u8 *)0x800131A0u),'\0');
  memset(FRAME_ARR(u8, 28, 268),'\0',0x1c);
  uVar3 = func_8004E530(0x16);
  uVar4 = func_8004E530(0x17);
  uVar5 = func_8004E530(0x18);
  puVar7 = FRAME_ARR(u32, 32, 328);
  puVar6 = (u32 *)P(uVar3 + 0x40);
  uVar10 = uVar3 + 0x17 & 3;
  uVar13 = uVar3 + 0x14 & 3;
  FRAME(u32, 296) = (u32)
                 ((*(int *)P((uVar3 + 0x17) - uVar10) << ((((3 - uVar10) * 8)) & 31) |
                  in_t0 & 0xffffffffU >> ((((uVar10 + 1) * 8)) & 31)) & -1 << ((((4 - uVar13) * 8)) & 31) |
                 *(u32 *)P((uVar3 + 0x14) - uVar13) >> uVar13 * 8);
  uVar10 = uVar3 + 0x1b & 3;
  uVar13 = uVar3 + 0x18 & 3;
  uVar9 = (*(int *)P((uVar3 + 0x1b) - uVar10) << ((((3 - uVar10) * 8)) & 31) |
          in_t1 & 0xffffffffU >> ((((uVar10 + 1) * 8)) & 31)) & -1 << ((((4 - uVar13) * 8)) & 31) |
          *(u32 *)P((uVar3 + 0x18) - uVar13) >> uVar13 * 8;
  uVar10 = uVar3 + 0x1f & 3;
  uVar13 = uVar3 + 0x1c & 3;
  uVar11 = (*(int *)P((uVar3 + 0x1f) - uVar10) << ((((3 - uVar10) * 8)) & 31) |
           in_t2 & 0xffffffffU >> ((((uVar10 + 1) * 8)) & 31)) & -1 << ((((4 - uVar13) * 8)) & 31) |
           *(u32 *)P((uVar3 + 0x1c) - uVar13) >> uVar13 * 8;
  uVar10 = uVar3 + 0x23 & 3;
  uVar13 = uVar3 + 0x20 & 3;
  uVar12 = (*(int *)P((uVar3 + 0x23) - uVar10) << ((((3 - uVar10) * 8)) & 31) |
           in_t3 & 0xffffffffU >> ((((uVar10 + 1) * 8)) & 31)) & -1 << ((((4 - uVar13) * 8)) & 31) |
           *(u32 *)P((uVar3 + 0x20) - uVar13) >> uVar13 * 8;
  puVar1 = ((u8 *)P(&FRAME(u32, 296))) + 3;
  uVar10 = (u32)puVar1 & 3;
  *(u32 *)P(puVar1 + -uVar10) =
       *(u32 *)P(puVar1 + -uVar10) & -1 << ((((uVar10 + 1) * 8)) & 31) | (u32)FRAME(u32, 296) >> ((((3 - uVar10) * 8)) & 31)
  ;
  psx_usw((u8 *)P(&FRAME(u32, 300)), uVar9);
  FRAME(u32, 300) = (u32)uVar9;
  psx_usw((u8 *)P(&FRAME(u32, 304)), uVar11);
  FRAME(u32, 304) = (u32)uVar11;
  psx_usw((u8 *)P(&FRAME(u32, 308)), uVar12);
  FRAME(u32, 308) = (u32)uVar12;
  uVar10 = uVar3 + 0x27 & 3;
  uVar13 = uVar3 + 0x24 & 3;
  uVar8 = (*(int *)P((uVar3 + 0x27) - uVar10) << ((((3 - uVar10) * 8)) & 31) |
          (u32)FRAME(u32, 296) & 0xffffffffU >> ((((uVar10 + 1) * 8)) & 31)) & -1 << ((((4 - uVar13) * 8)) & 31) |
          *(u32 *)P((uVar3 + 0x24) - uVar13) >> uVar13 * 8;
  uVar10 = uVar3 + 0x2b & 3;
  uVar13 = uVar3 + 0x28 & 3;
  uVar9 = (*(int *)P((uVar3 + 0x2b) - uVar10) << ((((3 - uVar10) * 8)) & 31) |
          uVar9 & 0xffffffffU >> ((((uVar10 + 1) * 8)) & 31)) & -1 << ((((4 - uVar13) * 8)) & 31) |
          *(u32 *)P((uVar3 + 0x28) - uVar13) >> uVar13 * 8;
  uVar10 = uVar3 + 0x2f & 3;
  uVar13 = uVar3 + 0x2c & 3;
  uVar11 = (*(int *)P((uVar3 + 0x2f) - uVar10) << ((((3 - uVar10) * 8)) & 31) |
           uVar11 & 0xffffffffU >> ((((uVar10 + 1) * 8)) & 31)) & -1 << ((((4 - uVar13) * 8)) & 31) |
           *(u32 *)P((uVar3 + 0x2c) - uVar13) >> uVar13 * 8;
  uVar10 = uVar3 + 0x33 & 3;
  uVar13 = uVar3 + 0x30 & 3;
  uVar13 = (*(int *)P((uVar3 + 0x33) - uVar10) << ((((3 - uVar10) * 8)) & 31) |
           uVar12 & 0xffffffffU >> ((((uVar10 + 1) * 8)) & 31)) & -1 << ((((4 - uVar13) * 8)) & 31) |
           *(u32 *)P((uVar3 + 0x30) - uVar13) >> uVar13 * 8;
  psx_usw((u8 *)P(&FRAME(u32, 312)), uVar8);
  FRAME(u32, 312) = (u32)uVar8;
  psx_usw((u8 *)P(&FRAME(u32, 316)), uVar9);
  FRAME(u32, 316) = (u32)uVar9;
  psx_usw((u8 *)P(&FRAME(u32, 320)), uVar11);
  FRAME(u32, 320) = (u32)uVar11;
  psx_usw((u8 *)P(&FRAME(u32, 324)), uVar13);
  FRAME(u32, 324) = (u32)uVar13;
  if (((u32)puVar6 & 3) == 0) {
    do {
      uVar8 = *puVar6;
      uVar9 = puVar6[1];
      uVar11 = puVar6[2];
      uVar13 = puVar6[3];
      *puVar7 = uVar8;
      puVar7[1] = uVar9;
      puVar7[2] = uVar11;
      puVar7[3] = uVar13;
      puVar6 = puVar6 + 4;
      puVar7 = puVar7 + 4;
    } while (puVar6 != (u32 *)P(uVar3 + 0xc0));
  }
  else {
    do {
      uVar8 = psx_ulw((void *)P(puVar6));
      uVar9 = psx_ulw((void *)P((puVar6 + 1)));
      uVar11 = psx_ulw((void *)P((puVar6 + 2)));
      uVar13 = psx_ulw((void *)P((puVar6 + 3)));
      uVar10 = (int)puVar7 + 3U & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 3U) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar8 >> ((((3 - uVar10) * 8)) & 31);
      *puVar7 = uVar8;
      uVar10 = (int)puVar7 + 7U & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 7U) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar9 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[1] = uVar9;
      uVar10 = (int)puVar7 + 0xbU & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 0xbU) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar11 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[2] = uVar11;
      uVar10 = (int)puVar7 + 0xfU & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 0xfU) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar13 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[3] = uVar13;
      puVar6 = puVar6 + 4;
      puVar7 = puVar7 + 4;
    } while (puVar6 != (u32 *)P(uVar3 + 0xc0));
  }
  puVar7 = FRAME_ARR(u32, 32, 456);
  puVar6 = (u32 *)P(uVar4 + 0x40);
  if (((u32)puVar6 & 3) == 0) {
    do {
      uVar8 = *puVar6;
      uVar9 = puVar6[1];
      uVar11 = puVar6[2];
      uVar13 = puVar6[3];
      *puVar7 = uVar8;
      puVar7[1] = uVar9;
      puVar7[2] = uVar11;
      puVar7[3] = uVar13;
      puVar6 = puVar6 + 4;
      puVar7 = puVar7 + 4;
    } while (puVar6 != (u32 *)P(uVar4 + 0xc0));
  }
  else {
    do {
      uVar8 = psx_ulw((void *)P(puVar6));
      uVar9 = psx_ulw((void *)P((puVar6 + 1)));
      uVar11 = psx_ulw((void *)P((puVar6 + 2)));
      uVar13 = psx_ulw((void *)P((puVar6 + 3)));
      uVar10 = (int)puVar7 + 3U & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 3U) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar8 >> ((((3 - uVar10) * 8)) & 31);
      *puVar7 = uVar8;
      uVar10 = (int)puVar7 + 7U & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 7U) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar9 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[1] = uVar9;
      uVar10 = (int)puVar7 + 0xbU & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 0xbU) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar11 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[2] = uVar11;
      uVar10 = (int)puVar7 + 0xfU & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 0xfU) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar13 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[3] = uVar13;
      puVar6 = puVar6 + 4;
      puVar7 = puVar7 + 4;
    } while (puVar6 != (u32 *)P(uVar4 + 0xc0));
  }
  puVar7 = FRAME_ARR(u32, 32, 584);
  puVar6 = (u32 *)P(uVar5 + 0x40);
  if (((u32)puVar6 & 3) == 0) {
    do {
      uVar10 = puVar6[1];
      uVar13 = puVar6[2];
      uVar3 = puVar6[3];
      *puVar7 = *puVar6;
      puVar7[1] = uVar10;
      puVar7[2] = uVar13;
      puVar7[3] = uVar3;
      puVar6 = puVar6 + 4;
      puVar7 = puVar7 + 4;
    } while (puVar6 != (u32 *)P(uVar5 + 0xc0));
  }
  else {
    do {
      uVar8 = psx_ulw((void *)P(puVar6));
      uVar9 = psx_ulw((void *)P((puVar6 + 1)));
      uVar11 = psx_ulw((void *)P((puVar6 + 2)));
      uVar13 = psx_ulw((void *)P((puVar6 + 3)));
      uVar10 = (int)puVar7 + 3U & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 3U) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar8 >> ((((3 - uVar10) * 8)) & 31);
      *puVar7 = uVar8;
      uVar10 = (int)puVar7 + 7U & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 7U) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar9 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[1] = uVar9;
      uVar10 = (int)puVar7 + 0xbU & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 0xbU) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar11 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[2] = uVar11;
      uVar10 = (int)puVar7 + 0xfU & 3;
      puVar2 = (u32 *)P(((int)puVar7 + 0xfU) - uVar10);
      *puVar2 = *puVar2 & -1 << ((((uVar10 + 1) * 8)) & 31) | uVar13 >> ((((3 - uVar10) * 8)) & 31);
      puVar7[3] = uVar13;
      puVar6 = puVar6 + 4;
      puVar7 = puVar7 + 4;
    } while (puVar6 != (u32 *)P(uVar5 + 0xc0));
  }
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x80095960u),((u8 *)P(P(*(u32 *)0x8009595Cu))),param_2);
  FRAME(s32, 8396) = MemCardCreateFile(0,FRAME_ARR(char, 200, 0),1);
  if (((FRAME(s32, 8396) == 0) || (FRAME(s32, 8396) == 6)) && (param_5 != 0)) {
    memcpy(FRAME_ARR(u8, 7680, 712),param_3,param_4);
    FRAME(s32, 8396) = MemCardWriteFile(0,FRAME_ARR(char, 200, 0),(u32 *)P(&FRAME(u8, 200)),0,0x2000);
    MemCardSync(0,&FRAME(s32, 8392),&FRAME(s32, 8396));
  }
  return (int)(short)FRAME(s32, 8396);
}

/* PS1 0x80055808 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80055808(void)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  FRAME(s32, 4) = MemCardAccept(0);
  MemCardSync(0,&FRAME(s32, 0),&FRAME(s32, 4));
  return (int)(short)FRAME(s32, 4);
}

/* PS1 0x80055840 */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80055840(char *param_1)
{
  u8 __frame[224] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  FRAME(s32, 204) = MemCardAccept(0);
  MemCardSync(0,&FRAME(s32, 200),&FRAME(s32, 204));
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x80095960u),((u8 *)P(P(*(u32 *)0x8009595Cu))),param_1);
  FRAME(int, 212) = MemCardOpen(0,FRAME_ARR(char, 200, 0),1);
  MemCardSync(0,&FRAME(s32, 208),&FRAME(int, 212));
  if (FRAME(int, 212) == 0) {
    MemCardClose();
  }
  return (int)(short)FRAME(int, 212);
}

/* PS1 0x800558D4 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_800558D4(u32 param_1)
{
  u8 __frame[216] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x80095960u),((u8 *)P(P(*(u32 *)0x8009595Cu))),param_1);
  FRAME(s32, 204) = MemCardDeleteFile(0,FRAME_ARR(char, 200, 0));
  MemCardSync(0,&FRAME(s32, 200),&FRAME(s32, 204));
  return (int)(short)FRAME(s32, 204);
}

/* PS1 0x80055928 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80055928(void)
{
  u8 __frame[16] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  FRAME(s32, 4) = MemCardFormat(0);
  MemCardSync(0,&FRAME(s32, 0),&FRAME(s32, 4));
  return (int)(short)FRAME(s32, 4);
}

/* PS1 0x80055960 */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80055960(u32 param_1,u32 param_2)
{
  u8 __frame[8424] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  u32 *puVar2;
  u32 *puVar3;
  u32 *puVar4;
  u32 *puVar5;
  u32 *puVar6;
  u32 uVar7;
  u32 uVar8;
  u32 uVar9;
  puVar3 = Mem_Alloc(0x2000);
  FRAME(s32, 8396) = MemCardAccept(0);
  MemCardSync(0,&FRAME(s32, 8392),&FRAME(s32, 8396));
  sprintf(FRAME_ARR(char, 200, 0),((u8 *)0x80095960u),((u8 *)P(P(*(u32 *)0x8009595Cu))),param_2);
  FRAME(s32, 8396) = MemCardReadFile(0,FRAME_ARR(char, 200, 0),FRAME_ARR(u32, 128, 200),0,0x2000);
  MemCardSync(0,&FRAME(s32, 8392),&FRAME(s32, 8396));
  if (FRAME(s32, 8396) == 0) {
    puVar5 = FRAME_ARR(u32, 1920, 712);
    puVar2 = ((u32 *)0x80010000u);
    do {
      puVar6 = puVar2;
      puVar4 = puVar5;
      uVar7 = puVar4[1];
      uVar8 = puVar4[2];
      uVar9 = puVar4[3];
      *puVar6 = *puVar4;
      puVar6[1] = uVar7;
      puVar6[2] = uVar8;
      puVar6[3] = uVar9;
      puVar5 = puVar4 + 4;
      puVar2 = puVar6 + 4;
    } while (puVar5 != FRAME_ARR(u32, 1920, 712) + 0x118);
    uVar7 = *puVar5;
    uVar8 = puVar4[5];
    uVar9 = puVar4[6];
    uVar1 = (int)puVar6 + 0x13U & 3;
    puVar5 = (u32 *)P(((int)puVar6 + 0x13U) - uVar1);
    *puVar5 = *puVar5 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar7 >> ((((3 - uVar1) * 8)) & 31);
    puVar6[4] = uVar7;
    uVar7 = (int)puVar6 + 0x17U & 3;
    puVar5 = (u32 *)P(((int)puVar6 + 0x17U) - uVar7);
    *puVar5 = *puVar5 & -1 << ((((uVar7 + 1) * 8)) & 31) | uVar8 >> ((((3 - uVar7) * 8)) & 31);
    puVar6[5] = uVar8;
    uVar7 = (int)puVar6 + 0x1bU & 3;
    puVar5 = (u32 *)P(((int)puVar6 + 0x1bU) - uVar7);
    *puVar5 = *puVar5 & -1 << ((((uVar7 + 1) * 8)) & 31) | uVar9 >> ((((3 - uVar7) * 8)) & 31);
    puVar6[6] = uVar9;
  }
  else {
    Mem_Free(P((int)puVar3));
    puVar3 = (u32 *)P(0x0);
  }
  Mem_Free(P((int)puVar3));
  return (int)(short)FRAME(s32, 8396);
}

/* PS1 0x80055AF8 */
void func_80055AF8(u32 *param_1)
{
  (*(u32 *)0x800C0940u) = *param_1;
  (*(u32 *)0x800C0944u) = param_1[1];
  (*(u32 *)0x800C0948u) = param_1[2];
  (*(u32 *)0x800C094Cu) = param_1[3];
  (*(u32 *)0x800C0950u) = param_1[4];
  (*(u32 *)0x800C0954u) = param_1[5];
  (*(u32 *)0x800C0958u) = param_1[6];
  return;
}

/* PS1 0x80055B44 */
void func_80055B44(void)
{
  int iVar1;
  GsIMAGE GStack_28;
  iVar1 = func_800189C4(((char *)0x80012054u /* "K:\\WORK\\CDIMAGE\\IMAGE\\" */) /*CHECK 4 copies*/,((char *)0x80013080u /* "font.tim" */) /*CHECK 2 copies*/);
  func_800180F8(iVar1,&GStack_28);
  func_80017EDC(iVar1);
  func_80055AF8(&GStack_28.pmode);
  return;
}

/* PS1 0x80055B94 */
int func_80055B94(u8 *param_1)
{
  u8 bVar1;
  int bVar2;
  u32 uVar3;
  int iVar4;
  iVar4 = 0;
  bVar1 = *param_1;
  while (bVar1 != 0) {
    uVar3 = (u32)*param_1;
    if (uVar3 == 0x92) {
      uVar3 = 0x27;
    }
    bVar2 = 0xbf < uVar3;
    if (0x1f < uVar3) {
      uVar3 = uVar3 - 0x20;
    }
    if (bVar2) {
      uVar3 = uVar3 - 0x40;
    }
    param_1 = param_1 + 1;
    iVar4 = iVar4 + (u32)*(u8 *)P(uVar3 + 0x8008cc48);
    bVar1 = *param_1;
  }
  return iVar4;
}

/* PS1 0x80055C08 */
void func_80055C08(void *param_1,int param_2,int param_3,u8 *param_4)
{
  u8 bVar1;
  int bVar2;
  u8 *pbVar3;
  u32 uVar4;
  int iVar5;
  bVar1 = *param_4;
  iVar5 = param_2;
  while (bVar1 != 0) {
    if (bVar1 == 10) {
      param_3 = param_3 + 0x10;
      iVar5 = param_2;
    }
    else {
      func_80055CF4(param_1,(short)iVar5,(short)param_3,(u32)*param_4);
      uVar4 = (u32)*param_4;
      if (uVar4 == 0x92) {
        uVar4 = 0x27;
      }
      bVar2 = 0xbf < uVar4;
      if (0x1f < uVar4) {
        uVar4 = uVar4 - 0x20;
      }
      pbVar3 = (u8 *)P(uVar4 + 0x8008cc48);
      if (bVar2) {
        pbVar3 = (u8 *)P(uVar4 + 0x8008cc08);
      }
      iVar5 = iVar5 + (u32)*pbVar3;
    }
    param_4 = param_4 + 1;
    bVar1 = *param_4;
  }
  return;
}

