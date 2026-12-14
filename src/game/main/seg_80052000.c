/* MAIN.EXE 0x80052000-0x80054000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x800535E0 */
/*CHECK 6 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 11 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800535E0(void)
{
  u8 __frame[376] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  u16 uVar3;
  int bVar4;
  char cVar5;
  u8 uVar6;
  u16 uVar7;
  short sVar8;
  short sVar9;
  u16 *puVar10;
  u32 *puVar11;
  int iVar12;
  u32 uVar13;
  u32 in_t0;
  u32 in_t1;
  u32 uVar14;
  u32 in_t2;
  u32 uVar15;
  int iVar16;
  GsSPRITE *pGVar17;
  int iVar18;
  u16 uStackY_f423e;
  u32 auStackY_f423c [249893];
  GsSPRITE local_1a0;
  GsSPRITE local_158 [5];
  GsSPRITE local_a0 [2];
  GsIMAGE GStack_58;
  GsBG *local_34;
  FRAME(u16, 320) = 0;
  func_8004DBE8(&FRAME(u8, 0));
  iVar18 = 0;
  puVar10 = func_8004DA18(&FRAME(u8, 0),(u16)(*(u8 *)0x80010005u));
  FRAME(u32, 16) = psx_ulw((void *)P(puVar10));
  uVar14 = psx_ulw((void *)P((puVar10 + 2)));
  uVar15 = psx_ulw((void *)P((puVar10 + 4)));
  psx_usw((u8 *)P(&FRAME(u32, 16)), FRAME(u32, 16));
  psx_usw((u8 *)P(&FRAME(u32, 20)), uVar14);
  FRAME(u32, 20) = (u32)uVar14;
  psx_usw((u8 *)P(&FRAME_ARR(u8, 8, 24)), uVar15);
  (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) = uVar15;
  puVar11 = func_80018640(((char *)0x80012FC0u /* "K:\\WORK\\CDIMAGE\\DEMO\\number.tim" */));
  func_800180F8((int)puVar11,&GStack_58);
  func_8004DC40((u16 *)P(&GStack_58),&local_1a0.attribute);
  local_1a0.attribute = local_1a0.attribute | 0x50000000;
  local_1a0.x = -0x8c;
  local_1a0.y = -0x28;
  local_1a0.r = 0x80;
  local_1a0.g = 0x80;
  local_1a0.b = 0x80;
  local_1a0.mx = 0;
  local_1a0.my = 0;
  func_80017EDC((int)puVar11);
  local_1a0.w = 0xc;
  puVar11 = func_80018640(((char *)0x80013024u /* "K:\\WORK\\CDIMAGE\\DEMO\\Ranks.Arc" */));
  do {
    iVar16 = (int)(short)iVar18;
    iVar12 = func_8004E38C((short *)P(puVar11),iVar16);
    pGVar17 = local_158 + iVar16;
    func_800180F8(iVar12,&GStack_58);
    func_8004DC40((u16 *)P(&GStack_58),&pGVar17->attribute);
    uVar13 = pGVar17->attribute;
    local_158[iVar16].x = -0xa0;
    local_158[iVar16].y = -0x78;
    uVar3 = local_158[iVar16].w;
    local_158[iVar16].r = 0x80;
    local_158[iVar16].g = 0x80;
    local_158[iVar16].b = 0x80;
    local_158[iVar16].mx = uVar3 >> 1;
    pGVar17->attribute = uVar13 | 0x50000000;
    local_158[iVar16].my = local_158[iVar16].h >> 1;
    local_158[iVar16].mx = 0;
    local_158[iVar16].my = 0;
    func_80017F34(iVar12);
    iVar18 = iVar18 + 1;
  } while (iVar18 * 0x10000 >> 0x10 < 5);
  iVar18 = 0;
  do {
    iVar16 = (int)(short)iVar18;
    iVar12 = func_8004E38C((short *)P(puVar11),iVar16 + 5);
    func_800180F8(iVar12,&GStack_58);
    func_8004DC40((u16 *)P(&GStack_58),&local_a0[iVar16].attribute);
    local_a0[iVar16].x = -0xa0;
    local_a0[iVar16].y = -0x78;
    uVar3 = local_a0[iVar16].w;
    uVar7 = local_a0[iVar16].h;
    local_a0[iVar16].r = 0x80;
    local_a0[iVar16].g = 0x80;
    local_a0[iVar16].b = 0x80;
    local_a0[iVar16].mx = uVar3 >> 1;
    local_a0[iVar16].my = uVar7 >> 1;
    local_a0[iVar16].mx = 0;
    local_a0[iVar16].my = 0;
    func_80017F34(iVar12);
    iVar18 = iVar18 + 1;
  } while (iVar18 * 0x10000 >> 0x10 < 2);
  Mem_Free(P((int)puVar11));
  puVar11 = func_80018640(((char *)0x80013044u /* "K:\\WORK\\CDIMAGE\\DEMO\\training.tim" */));
  local_34 = (GsBG *)P(func_8004E6AC((int)puVar11));
  Mem_Free(P((int)puVar11));
  iVar12 = 0;
  iVar18 = 0;
  do {
    iVar18 = iVar18 >> 0x10;
    if ((((u32 *)0x80010458u))[iVar18] == 0) {
      (((u32 *)0x80010458u))[iVar18] = 0x1a5c2;
      (((u8 *)0x8001044Cu))[iVar18] = 0;
      (((u8 *)0x80010451u))[iVar18] = 0;
    }
    iVar12 = iVar12 + 1;
    iVar18 = iVar12 * 0x10000;
  } while (iVar12 * 0x10000 >> 0x10 < 5);
  iVar12 = 0;
  FRAME(int, 328) = -1;
  iVar18 = 0;
  do {
    iVar18 = iVar18 >> 0x10;
    if (((short)(u16)(u8)(((u8 *)0x80010451u))[iVar18] < (short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 2))) ||
       (((*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 2)) == (u16)(u8)(((u8 *)0x80010451u))[iVar18] &&
        (FRAME(int, 8) < (int)(((u32 *)0x80010458u))[iVar18])))) {
      FRAME(int, 328) = iVar18;
      break;
    }
    iVar12 = iVar12 + 1;
    iVar18 = iVar12 * 0x10000;
  } while (iVar12 * 0x10000 >> 0x10 < 5);
  if (-1 < FRAME(int, 328)) {
    iVar18 = 4;
    if (FRAME(int, 328) < 4) {
      iVar12 = 0x40000;
      do {
        iVar12 = iVar12 >> 0x10;
        (((u32 *)0x80010458u))[iVar12] = (((u32 *)0x80010458u))[iVar12 + -1];
        (((u8 *)0x8001044Cu))[iVar12] = *(u8 *)P((int)((u32 *)0x80010448u) + iVar12 + 3);
        iVar18 = iVar18 + -1;
        (((u8 *)0x80010451u))[iVar12] = (((u8 *)0x80010450u))[iVar12];
        iVar12 = iVar18 * 0x10000;
      } while (FRAME(int, 328) < iVar18 * 0x10000 >> 0x10);
    }
    (((u32 *)0x80010458u))[FRAME(int, 328)] = FRAME(int, 8);
    (((u8 *)0x8001044Cu))[FRAME(int, 328)] = (*(u8 *)0x80010004u);
    (((u8 *)0x80010451u))[FRAME(int, 328)] = FRAME_ARR(u8, 8, 24)[2];
  }
  func_8004DFBC(10,1);
  while( true ) {
    uVar7 = func_8001A890(0);
    uVar3 = uVar7 & (uVar7 ^ FRAME(u16, 320));
    FRAME(u16, 320) = uVar7;
    if ((uVar3 & 0x40) != 0) break;
    bVar4 = true;
    if ((uVar3 & 0x800) != 0) goto LAB_8005468c;
    func_80017804();
    func_80017E48(local_34);
    func_8005029C(&local_1a0,FRAME(int, 8),0x46,-0x65,1);
    uVar6 = local_1a0.u;
    uVar13 = (u32)FRAME(u8, 4);
    local_1a0.x = 0x16;
    local_1a0.y = -0x47;
    if ((int)uVar13 < 0) {
      uVar13 = -uVar13;
      bVar4 = true;
    }
    else {
      bVar4 = false;
    }
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    if (bVar4) {
      local_1a0.u = uVar6 + (char)local_1a0.w * '\n';
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    }
    local_1a0.x = 0x1f;
    local_1a0.u = uVar6 + (char)local_1a0.w * '\f';
    GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    local_1a0.x = 0x2f;
    local_1a0.y = -0x47;
    uVar13 = (u32)FRAME(u8, 1) - (u32)FRAME(u8, 0);
    if ((int)uVar13 < 0) {
      uVar13 = -uVar13;
      bVar4 = true;
    }
    else {
      bVar4 = false;
    }
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    if (bVar4) {
      local_1a0.u = uVar6 + (char)local_1a0.w * '\n';
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    }
    uVar13 = (u32)FRAME(u32, 16) & 0xffff;
    local_1a0.x = 0x66;
    local_1a0.y = -0x47;
    if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 0)) < 0) {
      uVar13 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 0));
      bVar4 = true;
    }
    else {
      bVar4 = false;
    }
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    if (bVar4) {
      local_1a0.u = uVar6 + (char)local_1a0.w * '\n';
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    }
    uVar13 = (u32)FRAME(u8, 3);
    local_1a0.x = 0x16;
    local_1a0.y = -0x35;
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    local_1a0.x = 0x1f;
    local_1a0.u = uVar6 + (char)local_1a0.w * '\f';
    GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    uVar13 = (u32)FRAME(u8, 1);
    local_1a0.x = 0x2f;
    local_1a0.y = -0x35;
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    uVar13 = (u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 2));
    local_1a0.x = 0x66;
    local_1a0.y = -0x35;
    bVar4 = false;
    if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 2)) < 0) {
      uVar13 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 2));
      bVar4 = true;
    }
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    if (bVar4) {
      local_1a0.u = uVar6 + (char)local_1a0.w * '\n';
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    }
    uVar13 = (u32)FRAME(u8, 2);
    local_1a0.x = 0x23;
    local_1a0.y = -0x23;
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    uVar13 = (u32)(u16)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 2));
    local_1a0.x = 0x66;
    local_1a0.y = -0x23;
    bVar4 = false;
    if ((short)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 2)) < 0) {
      uVar13 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 2));
      bVar4 = true;
    }
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    if (bVar4) {
      local_1a0.u = uVar6 + (char)local_1a0.w * '\n';
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    }
    uVar13 = (*(u32 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) & 0xffff;
    local_1a0.x = 0x66;
    local_1a0.y = -0xf;
    bVar4 = false;
    if ((short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0)) < 0) {
      uVar13 = -(int)(short)(*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 0));
      bVar4 = true;
    }
    do {
      sVar8 = (short)uVar13;
      uVar13 = (int)sVar8 / 10;
      local_1a0.u = uVar6 + (char)((u32)(((int)sVar8 % 10) * 0x10000) >> 0x10) * (char)local_1a0.w;
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      local_1a0.x = local_1a0.x + -0xc;
    } while ((uVar13 & 0xffff) != 0);
    if (bVar4) {
      local_1a0.u = uVar6 + (char)local_1a0.w * '\n';
      GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
    }
    local_1a0.u = uVar6;
    if ((*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 2)) == 4) {
      iVar12 = (*(int *)0x80095358u) * 0x1000;
      iVar18 = (((u32 *)0x8008C700u))[*(short *)P(((u8 *)0x8008CA54u) + (u32)(*(u8 *)0x80010005u) * 2)];
      *(u16 *)P(iVar18 + 0x6c) = 0x8a;
      *(u16 *)P(iVar18 + 0x6e) = 0xfff2;
      *(u16 *)P(iVar18 + 0x84) = 0x1000;
      *(u16 *)P(iVar18 + 0x86) = 0x1000;
      iVar12 = rcos(iVar12 / 0x5a);
      iVar12 = iVar12 * 0x50;
      if (iVar12 < 0) {
        iVar12 = iVar12 + 0xfff;
      }
      cVar5 = (char)(iVar12 >> 0xc) + '\x7f';
      *(char *)P(iVar18 + 0x7e) = cVar5;
      *(char *)P(iVar18 + 0x7d) = cVar5;
      *(char *)P(iVar18 + 0x7c) = cVar5;
      GsSortSprite((GsSPRITE *)P(iVar18 + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
    }
    uVar13 = 1;
    iVar18 = 0;
    do {
      uVar6 = local_1a0.u;
      sVar8 = (short)iVar18;
      local_1a0.x = -0x8f;
      local_1a0.y = sVar8 * 0x16 + 0x18;
      if ((short)uVar13 < 0) {
        uVar13 = -(int)(short)uVar13;
        bVar4 = true;
      }
      else {
        bVar4 = false;
      }
      do {
        sVar9 = (short)uVar13;
        uVar13 = (int)sVar9 / 10;
        local_1a0.u = uVar6 + (char)((u32)(((int)sVar9 % 10) * 0x10000) >> 0x10) *
                              (char)local_1a0.w;
        GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
        local_1a0.x = local_1a0.x + -0xc;
      } while ((uVar13 & 0xffff) != 0);
      if (bVar4) {
        local_1a0.u = uVar6 + (char)local_1a0.w * '\n';
        GsSortSprite(&local_1a0,((GsOT *)P(P(*(u32 *)0x80095B08u))),0);
      }
      iVar12 = (int)sVar8;
      local_1a0.u = uVar6;
      func_8005029C(&local_1a0,(((u32 *)0x80010458u))[iVar12],0x79,sVar8 * 0x16 + 0x18,1);
      bVar2 = (((u8 *)0x8001044Cu))[iVar12];
      local_a0[bVar2].x = -0x79;
      local_a0[bVar2].y = sVar8 * 0x16 + 0x16;
      uVar6 = 0x80;
      if (iVar12 == FRAME(int, 328)) {
        iVar12 = rsin(((*(int *)0x80095358u) * 0x1000) / 0x5a);
        iVar12 = iVar12 * 0x3c;
        if (iVar12 < 0) {
          iVar12 = iVar12 + 0xfff;
        }
        uVar6 = (char)(iVar12 >> 0xc) + 'd';
      }
      local_a0[bVar2].b = uVar6;
      local_a0[bVar2].g = uVar6;
      local_a0[bVar2].r = uVar6;
      GsSortSprite(local_a0 + bVar2,((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
      bVar2 = (((u8 *)0x80010451u))[sVar8];
      local_158[bVar2].b = '\x7f';
      local_158[bVar2].g = '\x7f';
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
      local_158[bVar2].r = '\x7f';
      local_158[bVar2].scaley = 0xb33;
      local_158[bVar2].scalex = 0xb33;
      local_158[bVar2].x = -0x2f;
      local_158[bVar2].y = sVar8 * 0x16 + 0x16;
      GsSortSprite(local_158 + bVar2,((GsOT *)P(P(*(u32 *)0x80095B08u))),1);
      iVar12 = iVar18 + 1;
      uVar13 = iVar18 + 2;
      iVar18 = iVar12;
    } while (iVar12 * 0x10000 >> 0x10 < 3);
    (*(u16 *)0x8009535Cu) = 2;
    func_80016660(0);
  }
  bVar4 = false;
LAB_8005468c:
  if ((*(u16 *)P((u8 *)P(&FRAME_ARR(u8, 8, 24)) + 2)) == 4) {
    iVar18 = (int)*(short *)P(((u8 *)0x8008CA54u) + (u32)(*(u8 *)0x80010005u) * 2) + (u32)(*(u8 *)0x80010004u) * 0x20;
    if (*(char *)P((int)((u32 *)0x8001040Cu) + iVar18) == -2) {
      *(u8 *)P((int)((u32 *)0x8001040Cu) + iVar18) = 1;
    }
    if ((((u8 *)0x80010027u))[*(short *)P(((u8 *)0x8008CA54u) + (u32)(*(u8 *)0x80010005u) * 2)] == 0xFE) {
      (((u8 *)0x80010027u))[*(short *)P(((u8 *)0x8008CA54u) + (u32)(*(u8 *)0x80010005u) * 2)] = 1;
    }
  }
  func_800380C0(0x20,2,8,8,8);
  func_80038334();
  if ((*(char *)0x8001005Cu) != '\0') {
    iVar18 = func_800189C4(((char *)0x80012054u /* "K:\\WORK\\CDIMAGE\\IMAGE\\" */) /*CHECK 4 copies*/,((char *)0x80013080u /* "font.tim" */) /*CHECK 2 copies*/);
    func_80017EDC(iVar18);
    func_800501C4();
  }
  func_80017E8C((int)local_34);
  if (bVar4) {
    iVar18 = 0x11;
  }
  else {
    (*(u8 *)0x80010006u) = 0xff;
    iVar18 = 0x10;
  }
  func_8004E7BC(iVar18);
  return;
}

