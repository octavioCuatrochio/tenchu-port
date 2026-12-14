/* MAIN.EXE functions that hold a draw-distance limit, moved here from their seg files (tools/regen_all.py would
 * redraft them) for the port's draw distance option (src/port/drawdist.c, TENCHU_DRAWDIST):
 *   0x4E2 (OT index / z = SZ/16 far limit) -> DD_OTZ_FAR, 0x4E1 (sprite/line OT clamp) -> DD_OTZ_LAST,
 *   0x4E3 -> DD_OTZ_FAR + 1; the OT skip link 0x7FE and the packet buffers follow the OT size / buffers.
 * Widescreen: the "on screen" tests of models (|sx| > 0xF0) allow dd_wide() more pixels each side.
 * Everything else is the g2c draft as it was. With TENCHU_DRAWDIST=1 these are the PS1 values.
 * func_8003B3E4 (the stage renderer) is rewritten below. */
#include "common.h"
#include "gen/main_globals.h"
#include "port/drawdist.h"

/* RotTransPers for the sprite / line drawers below: projected under wide depth (PsyX_GTE_WideZ), so a sprite
 * past the GTE's 16-bit range is placed at its true screen position; the returned OTZ stays the console's
 * (saturated: such sprites sort at SZ 65535). Game logic does not read these results. */
#define DD_RTP(...) ({ DD_WIDEZ_BEGIN int dd_r_ = RotTransPers(__VA_ARGS__); DD_WIDEZ_END dd_r_; })

/* from seg_80016000.c */
/* PS1 0x80016660 */
void func_80016660(short param_1)
{
  int iVar1;
  int iVar2;
  u32 uVar3;
  if (getenv("TENCHU_DDLOG")) {   /* port debug: packet bytes this frame (all of them, not only every 30th) */
    static u32 peak;
    u32 used = A(GsGetWorkBase()) - dd_packet_base((short)(*(u16 *)0x8009534Cu));
    if (used < 0x01000000u && used > peak) { peak = used; fprintf(stderr, "DDLOG packet peak %u bytes\n", peak); }
  }
  if (((*(int *)0x80095358u) == ((*(int *)0x80095358u) / 0x1e) * 0x1e) && ((*(short *)0x8009535Cu) == 0)) {
    iVar1 = GsGetWorkBase();
    (*(u32 *)0x80095360u) = iVar1 - dd_packet_base((short)(*(u16 *)0x8009534Cu));   /* packet bytes used */
    if (0x10000 < (*(u32 *)0x80095360u)) {
      (*(u32 *)0x80095360u) = 0x10000;
    }
  }
  if ((*(short *)0x8009535Cu) == 1) {
    uVar3 = (u32)(*(u16 *)0x8009534Cu);
    param_1 = param_1 << 1;
    (*(short *)0x8009535Cu) = 0;
    (*(u16 *)0x8009534Cu) = (u16)(1 - uVar3);
    *(u32 *)0x80095B08u /*=A()*/ = (GsOT *)P(((u32 *)0x80095C70u) + ((int)((1 - uVar3) * 0x10000) >> 0x10) * 5);
  }
  else if ((*(short *)0x8009535Cu) < 2) {
    if (((*(short *)0x8009535Cu) == 0) && (iVar1 = VSync(1), param_1 * -0xf0 + -10 < iVar1)) {
      (*(short *)0x8009535Cu) = 1;
      return;
    }
  }
  else if ((*(short *)0x8009535Cu) == 2) {
    (*(short *)0x8009535Cu) = 0;
  }
  /* skip the OT entries past the far limit: the last-but-one tag (0x7FE) gets the link of entry 0x4E2 */
  ((GsOT_TAG *)P(((GsOT *)P(P(*(u32 *)0x80095B08u)))->org))[(1 << ((GsOT *)P(P(*(u32 *)0x80095B08u)))->length) - 2] = ((GsOT_TAG *)P(((GsOT *)P(P(*(u32 *)0x80095B08u)))->org))[DD_OTZ_FAR];
  iVar1 = (int)param_1;
  if (iVar1 < 1) {
    DrawSync(0);
    VSync(-iVar1);
  }
  else {
    iVar2 = VSync(-1);
    if (iVar2 - (*(int *)0x80095364u) < iVar1) {
      VSync(iVar1);
    }
    (*(int *)0x80095364u) = VSync(-1);
    ResetGraph(1);
  }
  GsSwapDispBuff();
  GsSortClear((*(u8 *)0x800B5CD0u),(*(u8 *)0x800B5CD1u),(*(u8 *)0x800B5CD2u),((GsOT *)P(P(*(u32 *)0x80095B08u))));
  GsDrawOt(P((int)((GsOT *)P(P(*(u32 *)0x80095B08u)))));
  return;
}

/* from seg_80016000.c */
/* PS1 0x80016878 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80016878(GsCOORDINATE2 *param_1)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  s32 lVar2;
  int iVar3;
  GsGetLs(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  uVar1 = param_1[1].coord.m[1][0];
  iVar3 = -1;
  if ((uVar1 & 1) != 0) goto LAB_80016990;
  if ((uVar1 & 2) == 0) {
    lVar2 = RotTransPers((SVECTOR *)P(param_1[1].coord.m[1] + 1),(s32 *)P(&FRAME(short, 32)),(s32 *)P(0x0),
                         (s32 *)P(0x0));
    if (((uVar1 & 4) == 0) || (lVar2 >> 2 != 0)) {
      if ((uVar1 & 8) == 0) {
LAB_8001692c:
        if (((uVar1 & 0x10) != 0) && (iVar3 = -1, DD_OTZ_FAR < lVar2 >> 2)) goto LAB_80016990;
        goto LAB_8001693c;
      }
      iVar3 = (int)FRAME(short, 32);
      if (iVar3 < 0) {
        iVar3 = -iVar3;
      }
      if (iVar3 < 0xf1 + dd_wide()) {
        iVar3 = (int)FRAME(short, 34);
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        if (iVar3 < 0xb5) goto LAB_8001692c;
      }
    }
  }
  else {
LAB_8001693c:
    lVar2 = RotTransPers((SVECTOR *)P((u32 *)0x80095350u),(s32 *)P(0x0),(s32 *)P(0x0),(s32 *)P(0x0));
    iVar3 = lVar2 >> 2;
    if (iVar3 < (DD_OTZ_FAR + 1)) {
      if (iVar3 < 300) {
        (*(u32 *)0x8005B38Cu) = 0;
      }
      else {
        (*(u32 *)0x8005B38Cu) = 0x20;
      }
      goto LAB_80016990;
    }
  }
  iVar3 = -1;
LAB_80016990:
  if (iVar3 != -1) {
    func_8005B3A0((int)(param_1[1].coord.m[2] + 2),(*(int *)0x80095B08u),0);
  }
  return iVar3 != -1;
}

/* from seg_80016000.c */
/* PS1 0x80016CBC */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_80016CBC(GsCOORDINATE2 *param_1,int param_2)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  int iVar2;
  s32 lVar3;
  int iVar4;
  GsCOORDINATE2 *m;
  if ((*(short *)0x8009535Cu) == 1) {
    return 1;
  }
  if (param_2 < 0) goto LAB_80016e04;
  GsGetLs(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  uVar1 = param_1[1].coord.m[1][0];
  iVar2 = -1;
  if ((uVar1 & 1) == 0) {
    if ((uVar1 & 2) == 0) {
      lVar3 = RotTransPers((SVECTOR *)P(param_1[1].coord.m[1] + 1),(s32 *)P(&FRAME(short, 40)),(s32 *)P(0x0),
                           (s32 *)P(0x0));
      if (((uVar1 & 4) == 0) || (iVar2 = -1, lVar3 >> 2 != 0)) {
        if ((uVar1 & 8) == 0) {
LAB_80016d94:
          if (((uVar1 & 0x10) == 0) || (iVar2 = -1, lVar3 >> 2 < (DD_OTZ_FAR + 1))) goto LAB_80016da4;
        }
        else {
          iVar4 = (int)FRAME(short, 40);
          if (iVar4 < 0) {
            iVar4 = -iVar4;
          }
          iVar2 = -1;
          if (iVar4 < 0xf1 + dd_wide()) {
            iVar2 = (int)FRAME(short, 42);
            if (iVar2 < 0) {
              iVar2 = -iVar2;
            }
            if (iVar2 < 0xb5) goto LAB_80016d94;
            goto LAB_80016dcc;
          }
        }
      }
    }
    else {
LAB_80016da4:
      lVar3 = RotTransPers((SVECTOR *)P((u32 *)0x80095350u),(s32 *)P(0x0),(s32 *)P(0x0),(s32 *)P(0x0));
      iVar2 = lVar3 >> 2;
      if (iVar2 < (DD_OTZ_FAR + 1)) {
        if (iVar2 < 300) {
          (*(u32 *)0x8005B38Cu) = 0;
        }
        else {
          (*(u32 *)0x8005B38Cu) = 0x20;
        }
      }
      else {
LAB_80016dcc:
        iVar2 = -1;
      }
    }
  }
  if (iVar2 + param_2 < 0) {
    return 0;
  }
LAB_80016e04:
  iVar2 = 0;
  if (0 < param_1[1].coord.m[2][2]) {
    iVar4 = 0;
    do {
      m = ((GsCOORDINATE2 *)P(*(u32 *)P((iVar4 >> 0xe) + param_1[1].coord.t[0])));
      if ((m[1].coord.m[1][0] & 1U) == 0) {
        GsGetLs(m,&FRAME(MATRIX, 0));
        GsSetLsMatrix(&FRAME(MATRIX, 0));
        func_8005B3A0((int)(m[1].coord.m[2] + 2),(*(int *)0x80095B08u),param_2);
      }
      iVar2 = iVar2 + 1;
      iVar4 = iVar2 * 0x10000;
    } while (iVar2 * 0x10000 >> 0x10 < (int)param_1[1].coord.m[2][2]);
  }
  return 1;
}

/* from seg_80016000.c */
/* PS1 0x80017218 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 func_80017218(GsCOORDINATE2 *param_1)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  GsOT *ot;
  short sVar2;
  s32 lVar3;
  int iVar4;
  int iVar5;
  u32 uVar6;
  s32 *sxy;
  GsGetLs(param_1,&FRAME(MATRIX, 0));
  GsSetLsMatrix(&FRAME(MATRIX, 0));
  uVar1 = param_1[1].coord.m[1][0];
  sxy = param_1[1].coord.t + 1;
  if ((uVar1 & 1) == 0) {
    if ((uVar1 & 2) == 0) {
      lVar3 = RotTransPers((SVECTOR *)P(param_1[1].coord.m[1] + 1),(s32 *)P(&FRAME(short, 32)),(s32 *)P(0x0),
                           (s32 *)P(0x0));
      if (((uVar1 & 4) != 0) && (iVar4 = -1, lVar3 >> 2 == 0)) goto LAB_80017344;
      if ((uVar1 & 8) != 0) {
        iVar5 = (int)FRAME(short, 32);
        if (iVar5 < 0) {
          iVar5 = -iVar5;
        }
        iVar4 = -1;
        if (0xf0 + dd_wide() < iVar5) goto LAB_80017344;
        iVar4 = (int)FRAME(short, 34);
        if (iVar4 < 0) {
          iVar4 = -iVar4;
        }
        if (0xb4 < iVar4) goto LAB_8001730c;
      }
      if (((uVar1 & 0x10) != 0) && (iVar4 = -1, DD_OTZ_FAR < lVar3 >> 2)) goto LAB_80017344;
    }
    lVar3 = RotTransPers((SVECTOR *)P((u32 *)0x80095350u),sxy,(s32 *)P(0x0),(s32 *)P(0x0));
    iVar4 = lVar3 >> 2;
    if (iVar4 < (DD_OTZ_FAR + 1)) {
      if (sxy == (s32 *)P(0x0)) {
        if (iVar4 < 300) {
          (*(u32 *)0x8005B38Cu) = 0;
        }
        else {
          (*(u32 *)0x8005B38Cu) = 0x20;
        }
      }
      goto LAB_80017344;
    }
  }
LAB_8001730c:
  iVar4 = -1;
LAB_80017344:
  ot = ((GsOT *)P(P(*(u32 *)0x80095B08u)));
  iVar4 = iVar4 + -5;
  if (iVar4 < 1) {
    uVar6 = 0;
  }
  else {
    iVar5 = (*(int *)P(param_1[1].coord.m[2] + 2) >> 2) * 300;
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && (iVar5 == -0x80000000)) {
      trap(0x1800);
    }
    sVar2 = (short)(iVar5 / iVar4);
    *(short *)P((u8 *)P(&param_1[1].workm) + 0x12) = sVar2;
    param_1[1].workm.m[2][2] = sVar2;
    GsSortSprite((GsSPRITE *)P(param_1[1].coord.t),ot,(u16)iVar4);
    uVar6 = 1;
  }
  return uVar6;
}

/* from seg_80016000.c */
/* PS1 0x80017804 */
void func_80017804(void)
{
  u32 uVar1;
  uVar1 = (u32)(*(u16 *)0x8009534Cu);
  (*(u16 *)0x8009534Cu) = (u16)(1 - uVar1);
  GsSetWorkBase(dd_packet_base(1 - uVar1));   /* 0x80095C98 + (1 - uVar1) * 0x10000 on the PS1 */
  *(u32 *)0x80095B08u /*=A()*/ = (GsOT *)P(((u32 *)0x80095C70u) + (short)(*(u16 *)0x8009534Cu) * 5);
  GsClearOt(0,0,((GsOT *)P(P(*(u32 *)0x80095B08u))));
  (*(int *)0x80095358u) = (*(int *)0x80095358u) + 1;
  return;
}

/* from seg_80016000.c */
/* PS1 0x80017950 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80017950(int param_1,s32 *param_2)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  s32 lVar2;
  int iVar3;
  uVar1 = *(u16 *)P(param_1 + 0x5a);
  if ((uVar1 & 1) == 0) {
    if ((uVar1 & 2) == 0) {
      lVar2 = RotTransPers((SVECTOR *)P(param_1 + 0x5c),(s32 *)P(&FRAME(short, 0)),(s32 *)P(0x0),(s32 *)P(0x0));
      if (((uVar1 & 4) != 0) && (lVar2 >> 2 == 0)) {
        return -1;
      }
      if ((uVar1 & 8) != 0) {
        iVar3 = (int)FRAME(short, 0);
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        if (0xf0 + dd_wide() < iVar3) {
          return -1;
        }
        iVar3 = (int)FRAME(short, 2);
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        if (0xb4 < iVar3) {
          return -1;
        }
      }
      if (((uVar1 & 0x10) != 0) && (DD_OTZ_FAR < lVar2 >> 2)) {
        return -1;
      }
    }
    lVar2 = RotTransPers((SVECTOR *)P((u32 *)0x80095350u),param_2,(s32 *)P(0x0),(s32 *)P(0x0));
    iVar3 = lVar2 >> 2;
    if (iVar3 < (DD_OTZ_FAR + 1)) {
      if (param_2 != (s32 *)P(0x0)) {
        return iVar3;
      }
      if (iVar3 < 300) {
        (*(u32 *)0x8005B38Cu) = 0;
        return iVar3;
      }
      (*(u32 *)0x8005B38Cu) = 0x20;
      return iVar3;
    }
  }
  return -1;
}

/* from seg_80030000.c */
/* PS1 0x80031B60 */
void func_80031B60(short param_1,short param_2,int param_3,int param_4)
{
  int iVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  short sVar6;
  GsLINE local_28;
  iVar1 = param_3 >> 2;
  if (iVar1 < 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = DD_OTZ_LAST;
    if (iVar1 < DD_OTZ_FAR) {
      iVar5 = iVar1;
    }
  }
  local_28.r = (u8)((u32)param_4 >> 0x10);
  local_28.attribute = 0;
  local_28.g = (u8)((u32)param_4 >> 8);
  local_28.b = (u8)param_4;
  if (param_4 < 0) {
    sVar6 = param_1 + -0x14;
    sVar4 = param_2 + -0x14;
    sVar2 = param_1 + 0x14;
    sVar3 = param_2 + 0x14;
  }
  else {
    sVar6 = param_1 + -2;
    sVar4 = param_2 + -2;
    sVar2 = param_1 + 2;
    sVar3 = param_2 + 2;
  }
  local_28.x0 = sVar6;
  local_28.y0 = sVar4;
  local_28.x1 = sVar2;
  local_28.y1 = sVar3;
  GsSortLine(&local_28,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar5);
  local_28.x0 = sVar2;
  local_28.y0 = sVar4;
  local_28.x1 = sVar6;
  local_28.y1 = sVar3;
  GsSortLine(&local_28,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar5);
  return;
}

/* from seg_80030000.c */
/* PS1 0x80031FA4 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80031FA4(u32 *param_1)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  u32 uVar3;
  u8 uVar4;
  short sVar5;
  u32 uVar6;
  int iVar7;
  int iVar8;
  short *psVar9;
  GsSPRITE *_29;
  u16 uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  u32 uVar14;
  GsSPRITE *_29_00;
  uVar6 = (u32)*(u8 *)P((int)param_1 + 0x26);
  iVar8 = uVar6 * 0x24;
  _29_00 = (GsSPRITE *)P(((u32 *)0x800BC5B0u) + uVar6 * 9);
  _29 = (GsSPRITE *)P(((u32 *)0x800BC640u) + uVar6 * 9);
  bVar2 = *(u8 *)P((int)param_1 + 0x27);
  if (bVar2 == 2) {
    uVar10 = *(u16 *)P(param_1 + 7);
    *(u16 *)P(param_1 + 7) = uVar10 - 1;
    if ((int)((u32)uVar10 << 0x10) < 1) {
      *(u16 *)P(param_1 + 7) = 0x80;
      *(char *)P((int)param_1 + 0x27) = *(char *)P((int)param_1 + 0x27) + '\x01';
    }
  }
  else {
    if (bVar2 < 3) {
      if (bVar2 == 1) {
        iVar13 = rand();
        iVar7 = iVar13;
        if (iVar13 < 0) {
          iVar7 = iVar13 + 0xfff;
        }
        uVar10 = *(u16 *)P(param_1 + 7);
        param_1[5] = param_1[5] + iVar13 + (iVar7 >> 0xc) * -0x1000;
        *(u16 *)P(param_1 + 7) = uVar10 - 1;
        if ((int)((u32)uVar10 << 0x10) < 1) {
          *(char *)P((int)param_1 + 0x27) = *(char *)P((int)param_1 + 0x27) + '\x01';
          iVar7 = rand();
          *(short *)P(param_1 + 7) = (short)iVar7 + (short)(iVar7 / 0x5a) * -0x5a;
        }
        goto LAB_800326c0;
      }
    }
    else if (bVar2 == 3) {
      sVar5 = *(short *)P(param_1 + 9);
      *(u16 *)P(param_1 + 9) = sVar5 - 5U;
      if ((int)((u32)(u16)(sVar5 - 5U) << 0x10) < 1) {
        *(u16 *)P(param_1 + 9) = 0;
        *param_1 = 0;
      }
      _29_00->attribute = 0x50000000;
      iVar7 = param_1[3];
      iVar13 = param_1[5];
      uVar10 = *(u16 *)P(param_1 + 9);
      param_1[3] = iVar7 + *(short *)P(param_1 + 8);
      uVar14 = param_1[6];
      iVar12 = (u32)uVar10 << 0x10;
      func_80038D14((short)param_1[2],(short)(iVar7 + *(short *)P(param_1 + 8)),(short)param_1[4],
                   (s32 *)P(&FRAME(u32, 0)));
      iVar7 = (int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 0));
      if (iVar7 < 0x25) {
        return;
      }
      if (iVar7 == 0) {
        trap(0x1c00);
      }
      if ((iVar7 == -1) && (iVar13 * 300 == -0x80000000)) {
        trap(0x1800);
      }
      sVar5 = (short)((iVar13 * 300) / iVar7) + 1;
      *(short *)P(((u8 *)0x800BC5CEu) + iVar8) = sVar5;
      *(short *)P(((u8 *)0x800BC5CCu) + iVar8) = sVar5;
      *(short *)P(((u8 *)0x800BC65Eu) + iVar8) = sVar5;
      *(short *)P(((u8 *)0x800BC65Cu) + iVar8) = sVar5;
      *(u32 *)P(((u8 *)0x800BC5D0u) + iVar8) = uVar14;
      *(u32 *)P(((u8 *)0x800BC660u) + iVar8) = uVar14;
      *(u16 *)P(((u8 *)0x800BC5B4u) + iVar8) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 0));
      *(u16 *)P(((u8 *)0x800BC644u) + iVar8) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 0));
      *(u16 *)P(((u8 *)0x800BC5B6u) + iVar8) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2));
      *(u16 *)P(((u8 *)0x800BC646u) + iVar8) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2));
      uVar4 = (u8)uVar10;
      (((u8 *)0x800BC5C4u))[iVar8] = uVar4;
      (((u8 *)0x800BC5C5u))[iVar8] = uVar4;
      (((u8 *)0x800BC5C6u))[iVar8] = uVar4;
      uVar4 = (u8)((iVar12 >> 0x10) - (iVar12 >> 0x1f) >> 1);
      (((u8 *)0x800BC654u))[iVar8] = uVar4;
      (((u8 *)0x800BC655u))[iVar8] = uVar4;
      (((u8 *)0x800BC656u))[iVar8] = uVar4;
      iVar8 = ((int)FRAME(u32, 4) << 0x10) >> 0x12;
      if (iVar8 < 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = DD_OTZ_LAST;
        if (iVar8 < DD_OTZ_FAR) {
          iVar7 = iVar8;
        }
      }
      GsSortSprite(_29_00,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar7);
      iVar8 = ((int)FRAME(u32, 4) << 0x10) >> 0x12;
      if (iVar8 < 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = DD_OTZ_LAST;
        if (iVar8 < DD_OTZ_FAR) {
          iVar7 = iVar8;
        }
      }
      uVar10 = (u16)iVar7;
      goto LAB_800327e0;
    }
    iVar12 = param_1[3];
    iVar7 = (int)param_1[2] / 10;
    *(short *)P(param_1 + 8) = *(short *)P(param_1 + 8) + 10;
    psVar9 = (short *)P(param_1[1]);
    iVar13 = (int)param_1[4] / 10;
    if (psVar9 == (short *)P(0x0)) {
LAB_8003234c:
      iVar11 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),param_1[2],iVar12 + -300,param_1[4],0);
      if ((iVar12 <= iVar11) && (*(short *)P((*(int *)0x80095B2Cu) + 0xe) == -1)) {
        param_1[1] = (*(int *)0x80095B2Cu);
      }
    }
    else {
      iVar11 = (int)*psVar9;
      if (((((iVar12 / 10 < iVar11 + -200) || (iVar11 < iVar12 / 10)) || (iVar7 < psVar9[2])) ||
          ((iVar13 < psVar9[3] || (psVar9[4] < iVar7)))) || (psVar9[5] < iVar13)) goto LAB_8003234c;
      if ((psVar9[1] == 0) || (iVar11 = func_80018E9C(psVar9,iVar7,iVar13), iVar11 != -0x80000000)) {
        iVar11 = iVar11 * 10;
      }
    }
    if ((int)param_1[3] < iVar11) {
      uVar10 = *(u16 *)P(param_1 + 7);
      *(u16 *)P(param_1 + 7) = uVar10 - 1;
      if ((int)((u32)uVar10 << 0x10) < 1) {
        *param_1 = 0;
      }
    }
    else {
      *(u16 *)P((int)param_1 + 0x22) = 0;
      *(u16 *)P(param_1 + 8) = 0;
      *(u16 *)P((int)param_1 + 0x1e) = 0;
      if (iVar11 == -0x80000000) {
        iVar13 = rand();
        iVar7 = iVar13;
        if (iVar13 < 0) {
          iVar7 = iVar13 + 7;
        }
        *(short *)P(param_1 + 8) = (short)iVar13 + (short)(iVar7 >> 3) * -8 + 8;
        param_1[6] = 0;
        iVar7 = rand();
        *(char *)P((int)param_1 + 0x26) = *(char *)P((int)param_1 + 0x26) + '\x02';
        param_1[5] = iVar7 % 0x2ab + 0x555;
      }
      else {
        param_1[3] = iVar11;
      }
      *(u8 *)P((int)param_1 + 0x27) = 1;
      iVar7 = rand();
      *(short *)P(param_1 + 7) = (short)iVar7 + (short)(iVar7 / 10) * -10;
      func_8004ED58(param_1 + 2,0x37);
    }
    if (((*(u32 *)0x80095358u) & 1) != 0) {
      memset((u8 *)P(&FRAME(u32, 24)),'\0',0x10);
      iVar7 = rand();
      FRAME(u32, 24) = param_1[2] + -0x50 + iVar7 % 0xa0;
      iVar7 = rand();
      FRAME(u32, 28) = param_1[3] + -0x50 + iVar7 % 0xa0;
      iVar7 = rand();
      FRAME(int, 16) = param_1[4] + -0x50 + iVar7 % 0xa0;
      FRAME(u32, 8) = FRAME(u32, 24);
      FRAME(int, 12) = FRAME(u32, 28);
      FRAME(u32, 20) = FRAME(u32, 36);
      FRAME(int, 32) = FRAME(int, 16);
      memset((u8 *)P(&FRAME(u32, 24)),'\0',8);
      iVar7 = (u32)*(u16 *)P((int)param_1 + 0x1e) << 0x10;
      FRAME(u32, 0) = (u32)
                   CONCAT22((short)(((int)((u32)*(u16 *)P(param_1 + 8) << 0x10) >> 0x10) -
                                    ((int)((u32)*(u16 *)P(param_1 + 8) << 0x10) >> 0x1f) >> 1),
                            (short)((iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1));
      FRAME(u32, 24) = (u32)FRAME(u32, 0);
      iVar7 = (u32)*(u16 *)P((int)param_1 + 0x22) << 0x10;
      FRAME(u32, 28) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 28)) + 2)),(short)((iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1));
      uVar3 = FRAME(u32, 28);
      psx_usw((u8 *)P(&FRAME(u32, 0)), FRAME(u32, 0));
      psx_usw((u8 *)P(&FRAME(u32, 4)), uVar3);
      FRAME(u32, 4) = (u32)uVar3;
      iVar7 = rand();
      func_800389AC(&FRAME(u32, 8),A(&FRAME(u32, 0)),(char)iVar7 + (char)(iVar7 / 10) * -10 + '\n',
                   0x7f1017);
    }
  }
LAB_800326c0:
  param_1[3] = param_1[3] + (int)*(short *)P(param_1 + 8);
  param_1[2] = param_1[2] + (int)*(short *)P((int)param_1 + 0x1e);
  param_1[4] = param_1[4] + (int)*(short *)P((int)param_1 + 0x22);
  *(u32 *)P(((u8 *)0x800BC5D0u) + iVar8) = param_1[6];
  _29_00->attribute = 0;
  (((u8 *)0x800BC5C4u))[iVar8] = *(u8 *)P(param_1 + 9);
  (((u8 *)0x800BC5C5u))[iVar8] = *(u8 *)P(param_1 + 9);
  (((u8 *)0x800BC5C6u))[iVar8] = *(u8 *)P(param_1 + 9);
  iVar13 = param_1[5];
  func_80038D14((short)param_1[2],(short)param_1[3],(short)param_1[4],(s32 *)P(&FRAME(u32, 0)));
  iVar7 = (int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 0));
  if (iVar7 < 0x25) {
    return;
  }
  if (iVar7 == 0) {
    trap(0x1c00);
  }
  if ((iVar7 == -1) && (iVar13 * 300 == -0x80000000)) {
    trap(0x1800);
  }
  sVar5 = (short)((iVar13 * 300) / iVar7) + 1;
  *(short *)P(((u8 *)0x800BC5CEu) + iVar8) = sVar5;
  *(short *)P(((u8 *)0x800BC5CCu) + iVar8) = sVar5;
  *(u16 *)P(((u8 *)0x800BC5B4u) + iVar8) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 0));
  *(u16 *)P(((u8 *)0x800BC5B6u) + iVar8) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2));
  iVar8 = ((int)FRAME(u32, 4) << 0x10) >> 0x12;
  if (iVar8 < 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = DD_OTZ_LAST;
    if (iVar8 < DD_OTZ_FAR) {
      iVar7 = iVar8;
    }
  }
  uVar10 = (u16)iVar7;
  _29 = _29_00;
LAB_800327e0:
  GsSortSprite(_29,((GsOT *)P(P(*(u32 *)0x80095B08u))),uVar10);
  return;
}

/* from seg_80032000.c */
/* PS1 0x80033564 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80033564(u32 *param_1)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 bVar1;
  short sVar2;
  int iVar3;
  s32 lVar4;
  u32 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  u32 uVar10;
  uVar5 = (u32)*(u8 *)P((int)param_1 + 0x26);
  uVar10 = ((u32)*(u8 *)P((int)param_1 + 0x25) << 0xc) / uVar5;
  if (uVar5 == 0) {
    trap(0x1c00);
  }
  if ((uVar5 == 0xffffffff) && (*(u8 *)P((int)param_1 + 0x25) == 0x80000)) {
    trap(0x1800);
  }
  bVar1 = *(u8 *)P(param_1 + 9);
  iVar6 = (u32)bVar1 * 0x24;
  *(int *)P(((u8 *)0x800BC720u) + iVar6) = (int)*(short *)P(param_1 + 8) << 0xc;
  iVar9 = 0x1000 - uVar10;
  iVar7 = *(short *)P(param_1 + 7) * iVar9;
  *(short *)P(param_1 + 8) = *(short *)P(param_1 + 8) + *(short *)P((int)param_1 + 0x22);
  if (iVar7 < 0) {
    iVar7 = iVar7 + 0xfff;
  }
  iVar3 = (int)*(short *)P((int)param_1 + 0x1e) * uVar10;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  iVar8 = (u32)*(u8 *)P((int)param_1 + 0x16) * iVar9;
  if (iVar8 < 0) {
    iVar8 = iVar8 + 0xfff;
  }
  (((u8 *)0x800BC714u))[iVar6] =
       (char)(iVar8 >> 0xc) + (char)((int)(*(u8 *)P((int)param_1 + 0x1a) * uVar10) >> 0xc);
  iVar8 = (u32)*(u8 *)P((int)param_1 + 0x15) * iVar9;
  if (iVar8 < 0) {
    iVar8 = iVar8 + 0xfff;
  }
  (((u8 *)0x800BC715u))[iVar6] =
       (char)(iVar8 >> 0xc) + (char)((int)(*(u8 *)P((int)param_1 + 0x19) * uVar10) >> 0xc);
  iVar9 = (u32)*(u8 *)P(param_1 + 5) * iVar9;
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  (((u8 *)0x800BC716u))[iVar6] =
       (char)(iVar9 >> 0xc) + (char)((int)(*(u8 *)P(param_1 + 6) * uVar10) >> 0xc);
  if ((GsCOORDINATE2 *)P(param_1[4]) == (GsCOORDINATE2 *)P(0x0)) {
    func_80038D14((short)param_1[1],(short)param_1[2],(short)param_1[3],(s32 *)P(&FRAME(u16, 0)));
  }
  else {
    (*(short *)SPAD(0x1F800020u)) = (short)param_1[1];
    (*(short *)SPAD(0x1F800022u)) = (short)param_1[2];
    (*(short *)SPAD(0x1F800024u)) = (short)param_1[3];
    GsGetLs((GsCOORDINATE2 *)P(param_1[4]),(MATRIX *)P((u32 *)SPAD(0x1F800000u)));
    GsSetLsMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
    lVar4 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800020u)),(s32 *)P(&FRAME(u16, 0)),(s32 *)P((u8 *)SPAD(0x1F800028u)),
                         (s32 *)P((u8 *)SPAD(0x1F80002Cu)));
    FRAME(u16, 4) = (u16)lVar4;
  }
  iVar9 = (int)(short)FRAME(u16, 4);
  if (0x24 < iVar9) {
    iVar7 = ((iVar7 >> 0xc) + (iVar3 >> 0xc)) * 300;
    if (iVar9 == 0) {
      trap(0x1c00);
    }
    if ((iVar9 == -1) && (iVar7 == -0x80000000)) {
      trap(0x1800);
    }
    sVar2 = (short)(iVar7 / iVar9) + 1;
    *(short *)P(((u8 *)0x800BC71Eu) + iVar6) = sVar2;
    *(short *)P(((u8 *)0x800BC71Cu) + iVar6) = sVar2;
    *(u16 *)P(((u8 *)0x800BC704u) + iVar6) = FRAME(u16, 0);
    *(u16 *)P(((u8 *)0x800BC706u) + iVar6) = FRAME(u16, 2);
    iVar7 = (int)((u32)FRAME(u16, 4) << 0x10) >> 0x12;
    if (iVar7 < 0) {
      iVar9 = 0;
    }
    else {
      iVar9 = DD_OTZ_LAST;
      if (iVar7 < DD_OTZ_FAR) {
        iVar9 = iVar7;
      }
    }
    GsSortSprite((GsSPRITE *)P(((u32 *)0x800BC700u) + (u32)bVar1 * 9),((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar9);
  }
  if (*(u8 *)P((int)param_1 + 0x26) <= *(u8 *)P((int)param_1 + 0x25)) {
    *param_1 = 0;
  }
  *(char *)P((int)param_1 + 0x25) = *(char *)P((int)param_1 + 0x25) + '\x01';
  return;
}

/* from seg_80032000.c */
/* PS1 0x800339D0 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800339D0(u32 *param_1)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  s32 lVar2;
  int iVar3;
  int iVar4;
  if (*(char *)P(param_1 + 8) == '\0') {
    if (*(char *)P((int)param_1 + 0x1f) == '\0') {
      *param_1 = 0;
    }
    else {
      param_1[1] = param_1[1] + (int)*(short *)P(param_1 + 5);
      param_1[2] = param_1[2] + (int)*(short *)P((int)param_1 + 0x16);
      param_1[3] = param_1[3] + (int)*(short *)P(param_1 + 6);
      *(short *)P((int)param_1 + 0x16) = *(short *)P((int)param_1 + 0x16) + 1;
    }
  }
  *(char *)P((int)param_1 + 0x1f) = *(char *)P((int)param_1 + 0x1f) + -1;
  (*(u32 *)SPAD(0x1F800014u)) = 0;
  (*(u32 *)SPAD(0x1F800018u)) = 0;
  (*(u32 *)SPAD(0x1F80001Cu)) = 0;
  (*(short *)SPAD(0x1F800020u)) = (short)param_1[1] - (*(short *)0x800B5CD8u);
  (*(short *)SPAD(0x1F800022u)) = (short)param_1[2] - (*(short *)0x800B5CDCu);
  (*(short *)SPAD(0x1F800024u)) = (short)param_1[3] - (*(short *)0x800B5CE0u);
  SetTransMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
  SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
  lVar2 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800020u)),(s32 *)P(&FRAME(short, 0)),(s32 *)P((u8 *)SPAD(0x1F800028u)),
                       (s32 *)P((u8 *)SPAD(0x1F80002Cu)));
  FRAME(u16, 4) = (u16)lVar2;
  iVar3 = (lVar2 << 0x10) >> 0x10;
  if (0x24 < iVar3) {
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    (*(short *)0x800BC7D8u) = FRAME(short, 0);
    (*(short *)0x800BC7DAu) = FRAME(short, 2);
    (*(short *)0x800BC7DEu) = FRAME(short, 2);
    (*(short *)0x800BC7E0u) = FRAME(short, 0);
    sVar1 = (short)(900 / iVar3) + 1;
    (*(short *)0x800BC7DCu) = FRAME(short, 0) + sVar1;
    (*(short *)0x800BC7E2u) = FRAME(short, 2) + sVar1;
    (*(u8 *)0x800BC7D4u) = *(u8 *)P(param_1 + 7);
    (*(u8 *)0x800BC7D5u) = *(u8 *)P((int)param_1 + 0x1d);
    (*(u8 *)0x800BC7D6u) = *(u8 *)P((int)param_1 + 0x1e);
    iVar3 = (lVar2 << 0x10) >> 0x12;
    if (iVar3 < 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = DD_OTZ_LAST;
      if (iVar3 < DD_OTZ_FAR) {
        iVar4 = iVar3;
      }
    }
    (*(short *)0x800BC7E4u) = (*(short *)0x800BC7DCu);
    (*(short *)0x800BC7E6u) = (*(short *)0x800BC7E2u);
    GsSortPoly(((u8 *)0x800BC7D0u),((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar4);
  }
  return;
}

/* from seg_80034000.c */
/* PS1 0x80034038 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 11 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80034038(u32 *param_1)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  s32 lVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  int iVar7;
  (*(u32 *)SPAD(0x1F800014u)) = 0;
  (*(u32 *)SPAD(0x1F800018u)) = 0;
  (*(u32 *)SPAD(0x1F80001Cu)) = 0;
  (*(short *)SPAD(0x1F800020u)) = (short)param_1[1] - (*(short *)0x800B5CD8u);
  (*(short *)SPAD(0x1F800022u)) = (short)param_1[2] - (*(short *)0x800B5CDCu);
  (*(short *)SPAD(0x1F800024u)) = (short)param_1[3] - (*(short *)0x800B5CE0u);
  SetTransMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
  SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
  lVar3 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800020u)),(s32 *)P(&FRAME(u16, 0)),(s32 *)P((u8 *)SPAD(0x1F800028u)),
                       (s32 *)P((u8 *)SPAD(0x1F80002Cu)));
  FRAME(u16, 4) = (u16)lVar3;
  iVar6 = (int)(short)FRAME(u16, 4);
  if (iVar6 < 0x25) {
    return;
  }
  (*(u16 *)0x800BC6D4u) = FRAME(u16, 0);
  (*(u16 *)0x800BC6D6u) = FRAME(u16, 2);
  if (iVar6 == 0) {
    trap(0x1c00);
  }
  if ((iVar6 == -1) && (*(short *)P(param_1 + 4) * 300 == -0x80000000)) {
    trap(0x1800);
  }
  iVar7 = (*(short *)P(param_1 + 4) * 300) / iVar6 + 1;
  (*(u16 *)0x800BC6ECu) = (u16)iVar7;
  iVar4 = *(short *)P((int)param_1 + 0x12) * 300;
  if (iVar6 == 0) {
    trap(0x1c00);
  }
  if ((iVar6 == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  iVar6 = iVar4 / iVar6 + 1;
  (*(short *)0x800BC6EEu) = (short)iVar6;
  bVar2 = *(u8 *)P((int)param_1 + 0x16);
  if (bVar2 != 1) {
    if (1 < bVar2) {
      if (bVar2 == 2) {
        uVar5 = (u32)*(u8 *)P(param_1 + 5);
        iVar6 = (iVar6 * 0x10000 >> 0x10) * (uVar5 - *(u8 *)P((int)param_1 + 0x15));
        if (uVar5 == 0) {
          trap(0x1c00);
        }
        if ((uVar5 == 0xffffffff) && (iVar6 == -0x80000000)) {
          trap(0x1800);
        }
        iVar7 = iVar7 * 0x10000;
        (*(u16 *)0x800BC6ECu) = (u16)((iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1);
        (*(short *)0x800BC6EEu) = (short)(iVar6 / (int)uVar5);
        bVar2 = *(char *)P((int)param_1 + 0x15) + 1;
        *(u8 *)P((int)param_1 + 0x15) = bVar2;
        if (*(u8 *)P(param_1 + 5) <= bVar2) {
          *param_1 = 0;
        }
      }
      goto LAB_800343b4;
    }
    if (bVar2 != 0) goto LAB_800343b4;
    *(u8 *)P((int)param_1 + 0x15) = 0;
    *(char *)P((int)param_1 + 0x16) = *(char *)P((int)param_1 + 0x16) + '\x01';
    memset((void *)P(&FRAME(u32, 24)),'\0',0x10);
    FRAME(int, 8) = param_1[1];
    FRAME(u32, 12) = param_1[2];
    FRAME(u32, 28) = (u32)FRAME(u32, 12);
    FRAME(u32, 16) = param_1[3];
    FRAME(u32, 32) = FRAME(u32, 16);
    FRAME(u32, 20) = FRAME(u32, 36);
    psx_usw((u8 *)P(&FRAME(u32, 24)), (*(u32 *)0x80095700u));
    FRAME(u32, 24) = (u32)(*(u32 *)0x80095700u);
    psx_usw((u8 *)P(&FRAME(u32, 28)), (*(u32 *)0x80095704u));
    FRAME(u32, 28) = (u32)(*(u32 *)0x80095704u);
    func_80034914(&FRAME(int, 8),(u32 *)P(&FRAME(u32, 24)),100,6,0x1e,0x9098a0);
  }
  iVar6 = (int)(*(short *)0x800BC6EEu) * (u32)*(u8 *)P((int)param_1 + 0x15);
  uVar5 = (u32)*(u8 *)P(param_1 + 5);
  if (uVar5 == 0) {
    trap(0x1c00);
  }
  if ((uVar5 == 0xffffffff) && (iVar6 == -0x80000000)) {
    trap(0x1800);
  }
  (*(short *)0x800BC6EEu) = (short)(iVar6 / (int)uVar5);
  bVar2 = *(char *)P((int)param_1 + 0x15) + 1;
  *(u8 *)P((int)param_1 + 0x15) = bVar2;
  if (*(u8 *)P(param_1 + 5) <= bVar2) {
    *(u8 *)P((int)param_1 + 0x15) = 0;
    *(char *)P((int)param_1 + 0x16) = *(char *)P((int)param_1 + 0x16) + '\x01';
  }
LAB_800343b4:
  iVar6 = (int)((u32)FRAME(u16, 4) << 0x10) >> 0x12;
  if (iVar6 < 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = DD_OTZ_LAST;
    if (iVar6 < DD_OTZ_FAR) {
      iVar4 = iVar6;
    }
  }
  GsSortSprite((GsSPRITE *)P((u32 *)0x800BC6D0u),((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar4);
  return;
}

/* from seg_80034000.c */
/* PS1 0x80034410 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80034410(u32 *param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  int iVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  iVar5 = (*(int *)0x800B5CECu);
  iVar3 = (*(int *)0x800B5CE4u);
  iVar9 = param_1[1] + (int)*(short *)P(param_1 + 7);
  iVar8 = param_1[3] + (int)*(short *)P(param_1 + 8);
  iVar7 = param_1[2] + (int)*(short *)P((int)param_1 + 0x1e);
  if ((int)param_1[4] < iVar7) {
LAB_800345b4:
    *param_1 = 0;
  }
  else {
    uVar4 = iVar7 - (*(int *)0x800B5CE8u);
    uVar6 = iVar9 - (*(int *)0x800B5CE4u);
    if (3000 < (int)uVar4) {
      iVar7 = (*(int *)0x800B5CE8u) + (uVar4 % 6000 - 3000);
    }
    iVar2 = abs(uVar6);
    if (3000 < iVar2) {
      iVar9 = iVar3 + (uVar6 % 6000 - 3000);
    }
    uVar6 = iVar8 - iVar5;
    iVar3 = abs(uVar6);
    if (3000 < iVar3) {
      iVar8 = iVar5 + (uVar6 % 6000 - 3000);
    }
    if (3000 < iVar3 || (3000 < iVar2 || 3000 < (int)uVar4)) {
      iVar3 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),iVar9,param_1[5],iVar8,8);
      if (iVar3 < iVar7) goto LAB_800345b4;
      param_1[4] = iVar3;
    }
    param_1[1] = iVar9;
    param_1[2] = iVar7;
    param_1[3] = iVar8;
    iVar3 = (((u32 *)0x80095B84u))[*(u8 *)P((int)param_1 + 0x22)];
    iVar2 = param_1[6];
    func_80038D14((short)iVar9,(short)iVar7,(short)iVar8,(s32 *)P(&FRAME(u16, 0)));
    iVar5 = (int)(short)FRAME(u16, 4);
    if (0x24 < iVar5) {
      if (iVar5 == 0) {
        trap(0x1c00);
      }
      if ((iVar5 == -1) && (iVar2 * 300 == -0x80000000)) {
        trap(0x1800);
      }
      sVar1 = (short)((iVar2 * 300) / iVar5) + 1;
      *(short *)P(iVar3 + 0x86) = sVar1;
      *(short *)P(iVar3 + 0x84) = sVar1;
      *(u16 *)P(iVar3 + 0x6c) = FRAME(u16, 0);
      *(u16 *)P(iVar3 + 0x6e) = FRAME(u16, 2);
      iVar5 = (int)((u32)FRAME(u16, 4) << 0x10) >> 0x12;
      if (iVar5 < 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = DD_OTZ_LAST;
        if (iVar5 < DD_OTZ_FAR) {
          iVar7 = iVar5;
        }
      }
      GsSortSprite((GsSPRITE *)P(iVar3 + 0x68),((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar7);
    }
  }
  return;
}

/* from seg_80034000.c */
/* PS1 0x800346E8 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800346E8(u32 *param_1)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 uVar1;
  u16 uVar2;
  short sVar3;
  int iVar4;
  s32 lVar5;
  int iVar6;
  int iVar7;
  iVar6 = (int)*(short *)P((int)param_1 + 0x16);
  iVar4 = iVar6;
  if (iVar6 < 0) {
    iVar4 = iVar6 + 3;
  }
  iVar4 = (iVar6 + (iVar4 >> 2) * -4) * 0x10000 >> 0x10;
  iVar6 = iVar4 * 0x24;
  if (*(char *)P(param_1 + 6) == '\0') {
    (((u8 *)0x8008814Au))[iVar6] = 0x80;
    (((u8 *)0x80088149u))[iVar6] = 0x80;
    (((u8 *)0x80088148u))[iVar6] = 0x80;
    uVar2 = *(short *)P((int)param_1 + 0x16) - 1;
    *(u16 *)P((int)param_1 + 0x16) = uVar2;
    if ((int)((u32)uVar2 << 0x10) < 1) {
      *(u16 *)P((int)param_1 + 0x16) = 0x80;
      *(char *)P(param_1 + 6) = *(char *)P(param_1 + 6) + '\x01';
    }
  }
  else if (*(char *)P(param_1 + 6) == '\x01') {
    uVar1 = *(u8 *)P((int)param_1 + 0x16);
    (((u8 *)0x8008814Au))[iVar6] = uVar1;
    (((u8 *)0x80088149u))[iVar6] = uVar1;
    (((u8 *)0x80088148u))[iVar6] = uVar1;
    uVar2 = *(short *)P((int)param_1 + 0x16) - 0x1d;
    *(u16 *)P((int)param_1 + 0x16) = uVar2;
    if ((int)((u32)uVar2 << 0x10) < 1) {
      *param_1 = 0;
    }
  }
  sVar3 = *(short *)P(param_1 + 5);
  if ((GsCOORDINATE2 *)P(param_1[1]) == (GsCOORDINATE2 *)P(0x0)) {
    func_80038D14((short)param_1[2],(short)param_1[3],(short)param_1[4],(s32 *)P(&FRAME(u16, 0)));
  }
  else {
    (*(short *)SPAD(0x1F800020u)) = (short)param_1[2];
    (*(short *)SPAD(0x1F800022u)) = (short)param_1[3];
    (*(short *)SPAD(0x1F800024u)) = (short)param_1[4];
    GsGetLs((GsCOORDINATE2 *)P(param_1[1]),(MATRIX *)P((u32 *)SPAD(0x1F800000u)));
    GsSetLsMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
    lVar5 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800020u)),(s32 *)P(&FRAME(u16, 0)),(s32 *)P((u8 *)SPAD(0x1F800028u)),
                         (s32 *)P((u8 *)SPAD(0x1F80002Cu)));
    FRAME(short, 4) = (short)lVar5;
  }
  iVar7 = (int)FRAME(short, 4);
  if (0x24 < iVar7) {
    if (iVar7 == 0) {
      trap(0x1c00);
    }
    if ((iVar7 == -1) && (sVar3 * 300 == -0x80000000)) {
      trap(0x1800);
    }
    sVar3 = (short)((sVar3 * 300) / iVar7) + 1;
    *(short *)P(((u8 *)0x80088152u) + iVar6) = sVar3;
    *(short *)P(((u8 *)0x80088150u) + iVar6) = sVar3;
    *(u16 *)P(((u8 *)0x80088138u) + iVar6) = FRAME(u16, 0);
    *(u16 *)P(((u8 *)0x8008813Au) + iVar6) = FRAME(u16, 2);
    iVar6 = FRAME(short, 4) + -0x32 >> 2;
    if (iVar6 < 0) {
      iVar7 = 0;
    }
    else {
      iVar7 = DD_OTZ_LAST;
      if (iVar6 < DD_OTZ_FAR) {
        iVar7 = iVar6;
      }
    }
    GsSortSprite((GsSPRITE *)P(((u32 *)0x80088134u) + iVar4 * 9),((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar7);
  }
  return;
}

/* from seg_80034000.c */
/* PS1 0x80034C80 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80034C80(u32 *param_1)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u8 bVar2;
  u32 *puVar3;
  u32 uVar4;
  u8 uVar5;
  short sVar6;
  u32 uVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  short *psVar11;
  int *piVar12;
  GsSPRITE *_29;
  u16 uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  u32 uVar17;
  GsSPRITE *_29_00;
  uVar7 = (u32)*(u8 *)P((int)param_1 + 0x26);
  iVar9 = uVar7 * 0x24;
  _29_00 = (GsSPRITE *)P(((u32 *)0x800BC5B0u) + uVar7 * 9);
  _29 = (GsSPRITE *)P(((u32 *)0x800BC640u) + uVar7 * 9);
  bVar2 = *(u8 *)P((int)param_1 + 0x27);
  if (bVar2 == 2) {
    uVar13 = *(u16 *)P(param_1 + 7);
    *(u16 *)P(param_1 + 7) = uVar13 - 1;
    if ((int)((u32)uVar13 << 0x10) < 1) {
      *(u16 *)P(param_1 + 7) = 0x80;
      *(char *)P((int)param_1 + 0x27) = *(char *)P((int)param_1 + 0x27) + '\x01';
    }
  }
  else {
    if (bVar2 < 3) {
      if (bVar2 == 1) {
        iVar14 = rand();
        iVar8 = iVar14;
        if (iVar14 < 0) {
          iVar8 = iVar14 + 0xfff;
        }
        uVar13 = *(u16 *)P(param_1 + 7);
        param_1[5] = param_1[5] + iVar14 + (iVar8 >> 0xc) * -0x1000;
        *(u16 *)P(param_1 + 7) = uVar13 - 1;
        if ((int)((u32)uVar13 << 0x10) < 1) {
          *(char *)P((int)param_1 + 0x27) = *(char *)P((int)param_1 + 0x27) + '\x01';
          iVar8 = rand();
          *(short *)P(param_1 + 7) = (short)iVar8 + (short)(iVar8 / 0x5a) * -0x5a;
        }
        goto LAB_80035444;
      }
    }
    else if (bVar2 == 3) {
      sVar6 = *(short *)P(param_1 + 9);
      *(u16 *)P(param_1 + 9) = sVar6 - 5U;
      if ((int)((u32)(u16)(sVar6 - 5U) << 0x10) < 1) {
        *(u16 *)P(param_1 + 9) = 0;
        *param_1 = 0;
      }
      _29_00->attribute = 0x50000000;
      iVar8 = param_1[3];
      iVar14 = param_1[5];
      uVar13 = *(u16 *)P(param_1 + 9);
      param_1[3] = iVar8 + *(short *)P(param_1 + 8);
      uVar17 = param_1[6];
      iVar16 = (u32)uVar13 << 0x10;
      func_80038D14((short)param_1[2],(short)(iVar8 + *(short *)P(param_1 + 8)),(short)param_1[4],
                   (s32 *)P(&FRAME(u32, 0)));
      iVar8 = (int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 0));
      if (iVar8 < 0x25) {
        return;
      }
      if (iVar8 == 0) {
        trap(0x1c00);
      }
      if ((iVar8 == -1) && (iVar14 * 300 == -0x80000000)) {
        trap(0x1800);
      }
      sVar6 = (short)((iVar14 * 300) / iVar8) + 1;
      *(short *)P(((u8 *)0x800BC5CEu) + iVar9) = sVar6;
      *(short *)P(((u8 *)0x800BC5CCu) + iVar9) = sVar6;
      *(short *)P(((u8 *)0x800BC65Eu) + iVar9) = sVar6;
      *(short *)P(((u8 *)0x800BC65Cu) + iVar9) = sVar6;
      *(u32 *)P(((u8 *)0x800BC5D0u) + iVar9) = uVar17;
      *(u32 *)P(((u8 *)0x800BC660u) + iVar9) = uVar17;
      *(u16 *)P(((u8 *)0x800BC5B4u) + iVar9) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 0));
      *(u16 *)P(((u8 *)0x800BC644u) + iVar9) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 0));
      *(u16 *)P(((u8 *)0x800BC5B6u) + iVar9) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2));
      *(u16 *)P(((u8 *)0x800BC646u) + iVar9) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2));
      uVar5 = (u8)uVar13;
      (((u8 *)0x800BC5C4u))[iVar9] = uVar5;
      (((u8 *)0x800BC5C5u))[iVar9] = uVar5;
      (((u8 *)0x800BC5C6u))[iVar9] = uVar5;
      uVar5 = (u8)((iVar16 >> 0x10) - (iVar16 >> 0x1f) >> 1);
      (((u8 *)0x800BC654u))[iVar9] = uVar5;
      (((u8 *)0x800BC655u))[iVar9] = uVar5;
      (((u8 *)0x800BC656u))[iVar9] = uVar5;
      iVar9 = ((int)FRAME(u32, 4) << 0x10) >> 0x12;
      if (iVar9 < 0) {
        iVar8 = 0;
      }
      else {
        iVar8 = DD_OTZ_LAST;
        if (iVar9 < DD_OTZ_FAR) {
          iVar8 = iVar9;
        }
      }
      GsSortSprite(_29_00,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar8);
      iVar9 = ((int)FRAME(u32, 4) << 0x10) >> 0x12;
      if (iVar9 < 0) {
        iVar8 = 0;
      }
      else {
        iVar8 = DD_OTZ_LAST;
        if (iVar9 < DD_OTZ_FAR) {
          iVar8 = iVar9;
        }
      }
      uVar13 = (u16)iVar8;
      goto LAB_80035564;
    }
    iVar16 = param_1[3];
    iVar8 = (int)param_1[2] / 10;
    *(short *)P(param_1 + 8) = *(short *)P(param_1 + 8) + 10;
    psVar11 = (short *)P(param_1[1]);
    iVar14 = (int)param_1[4] / 10;
    if (psVar11 == (short *)P(0x0)) {
LAB_80035028:
      iVar15 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),param_1[2],iVar16 + -300,param_1[4],0);
      if ((iVar16 <= iVar15) && (*(short *)P((*(int *)0x80095B2Cu) + 0xe) == -1)) {
        param_1[1] = (*(int *)0x80095B2Cu);
      }
    }
    else {
      iVar15 = (int)*psVar11;
      if (((((iVar16 / 10 < iVar15 + -200) || (iVar15 < iVar16 / 10)) || (iVar8 < psVar11[2])) ||
          ((iVar14 < psVar11[3] || (psVar11[4] < iVar8)))) || (psVar11[5] < iVar14))
      goto LAB_80035028;
      if ((psVar11[1] == 0) || (iVar15 = func_80018E9C(psVar11,iVar8,iVar14), iVar15 != -0x80000000))
      {
        iVar15 = iVar15 * 10;
      }
    }
    if ((int)param_1[3] < iVar15) {
      uVar13 = *(u16 *)P(param_1 + 7);
      *(u16 *)P(param_1 + 7) = uVar13 - 1;
      if ((int)((u32)uVar13 << 0x10) < 1) {
        *param_1 = 0;
      }
    }
    else {
      *(u16 *)P((int)param_1 + 0x22) = 0;
      *(u16 *)P(param_1 + 8) = 0;
      *(u16 *)P((int)param_1 + 0x1e) = 0;
      if (iVar15 == -0x80000000) {
        iVar14 = rand();
        iVar8 = iVar14;
        if (iVar14 < 0) {
          iVar8 = iVar14 + 7;
        }
        *(short *)P(param_1 + 8) = (short)iVar14 + (short)(iVar8 >> 3) * -8 + 8;
        param_1[6] = 0;
        iVar8 = rand();
        *(char *)P((int)param_1 + 0x26) = *(char *)P((int)param_1 + 0x26) + '\x02';
        param_1[5] = iVar8 % 0x2ab + 0x555;
      }
      else {
        param_1[3] = iVar15;
      }
      *(u8 *)P((int)param_1 + 0x27) = 1;
      iVar8 = rand();
      *(short *)P(param_1 + 7) = (short)iVar8 + (short)(iVar8 / 10) * -10;
      func_8004ED58(param_1 + 2,0x37);
    }
    memset((u8 *)P(&FRAME(u32, 24)),'\0',0x10);
    iVar8 = rand();
    FRAME(u32, 24) = param_1[2] + -0x3c + iVar8 % 0x78;
    iVar8 = rand();
    FRAME(u32, 28) = param_1[3] + -0x3c + iVar8 % 0x78;
    iVar8 = rand();
    FRAME(int, 16) = param_1[4] + -0x3c + iVar8 % 0x78;
    FRAME(u32, 8) = FRAME(u32, 24);
    FRAME(int, 12) = FRAME(u32, 28);
    FRAME(int, 20) = FRAME(int, 36);
    FRAME(int, 32) = FRAME(int, 16);
    memset((u8 *)P(&FRAME(u32, 24)),'\0',8);
    iVar14 = 0;
    iVar8 = (u32)*(u16 *)P((int)param_1 + 0x1e) << 0x10;
    FRAME(u32, 0) = (u32)
                 CONCAT22((short)(((int)((u32)*(u16 *)P(param_1 + 8) << 0x10) >> 0x10) -
                                  ((int)((u32)*(u16 *)P(param_1 + 8) << 0x10) >> 0x1f) >> 1),
                          (short)((iVar8 >> 0x10) - (iVar8 >> 0x1f) >> 1));
    FRAME(u32, 24) = (u32)FRAME(u32, 0);
    piVar12 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar8 = (u32)*(u16 *)P((int)param_1 + 0x22) << 0x10;
    FRAME(u32, 28) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 28)) + 2)),(short)((iVar8 >> 0x10) - (iVar8 >> 0x1f) >> 1));
    uVar4 = FRAME(u32, 28);
    psx_usw((u8 *)P(&FRAME(u32, 0)), FRAME(u32, 0));
    psx_usw((u8 *)P(&FRAME(u32, 4)), uVar4);
    FRAME(u32, 4) = (u32)uVar4;
    iVar8 = (*(int *)0x800956ECu);
    do {
      iVar8 = iVar8 + 1;
      piVar12 = piVar12 + 0x13;
      if (199 < iVar8) {
        piVar12 = ((u32 *)0x800881C4u);
        iVar8 = 0;
      }
      iVar14 = iVar14 + 1;
      if (*piVar12 == 0) {
        (*(int *)0x800956ECu) = iVar8 + 1;
        piVar10 = piVar12 + 1;
        if (199 < (*(int *)0x800956ECu)) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_800353dc;
      }
    } while (iVar14 < 200);
    piVar12 = ((u32 *)0x800BC560u);
    piVar10 = ((u32 *)0x800BC564u);
LAB_800353dc:
    piVar12[1] = FRAME(u32, 8);
    piVar12[2] = FRAME(int, 12);
    piVar12[3] = FRAME(int, 16);
    piVar12[4] = FRAME(int, 20);
    uVar7 = (int)piVar12 + 0x17U & 3;
    puVar3 = (u32 *)P(((int)piVar12 + 0x17U) - uVar7);
    *puVar3 = *puVar3 & -1 << ((((uVar7 + 1) * 8)) & 31) | (u32)FRAME(u32, 0) >> ((((3 - uVar7) * 8)) & 31);
    piVar12[5] = (int)FRAME(u32, 0);
    uVar7 = (int)piVar12 + 0x1bU & 3;
    puVar3 = (u32 *)P(((int)piVar12 + 0x1bU) - uVar7);
    *puVar3 = *puVar3 & -1 << ((((uVar7 + 1) * 8)) & 31) | uVar4 >> ((((3 - uVar7) * 8)) & 31);
    piVar12[6] = uVar4;
    *(u8 *)P((int)piVar10 + 0x1b) = 7;
    *(u8 *)P(piVar10 + 6) = 0x7f;
    *(u8 *)P((int)piVar10 + 0x19) = 0x10;
    *(u8 *)P((int)piVar10 + 0x1a) = 0x17;
    *(u8 *)P(piVar10 + 7) = 0;
    *piVar12 = (int)ADDR_func_800339D0;
  }
LAB_80035444:
  param_1[3] = param_1[3] + (int)*(short *)P(param_1 + 8);
  param_1[2] = param_1[2] + (int)*(short *)P((int)param_1 + 0x1e);
  param_1[4] = param_1[4] + (int)*(short *)P((int)param_1 + 0x22);
  *(u32 *)P(((u8 *)0x800BC5D0u) + iVar9) = param_1[6];
  _29_00->attribute = 0;
  (((u8 *)0x800BC5C4u))[iVar9] = *(u8 *)P(param_1 + 9);
  (((u8 *)0x800BC5C5u))[iVar9] = *(u8 *)P(param_1 + 9);
  (((u8 *)0x800BC5C6u))[iVar9] = *(u8 *)P(param_1 + 9);
  iVar14 = param_1[5];
  func_80038D14((short)param_1[2],(short)param_1[3],(short)param_1[4],(s32 *)P(&FRAME(u32, 0)));
  iVar8 = (int)(short)(*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 0));
  if (iVar8 < 0x25) {
    return;
  }
  if (iVar8 == 0) {
    trap(0x1c00);
  }
  if ((iVar8 == -1) && (iVar14 * 300 == -0x80000000)) {
    trap(0x1800);
  }
  sVar6 = (short)((iVar14 * 300) / iVar8) + 1;
  *(short *)P(((u8 *)0x800BC5CEu) + iVar9) = sVar6;
  *(short *)P(((u8 *)0x800BC5CCu) + iVar9) = sVar6;
  *(u16 *)P(((u8 *)0x800BC5B4u) + iVar9) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 0));
  *(u16 *)P(((u8 *)0x800BC5B6u) + iVar9) = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2));
  iVar9 = ((int)FRAME(u32, 4) << 0x10) >> 0x12;
  if (iVar9 < 0) {
    iVar8 = 0;
  }
  else {
    iVar8 = DD_OTZ_LAST;
    if (iVar9 < DD_OTZ_FAR) {
      iVar8 = iVar9;
    }
  }
  uVar13 = (u16)iVar8;
  _29 = _29_00;
LAB_80035564:
  GsSortSprite(_29,((GsOT *)P(P(*(u32 *)0x80095B08u))),uVar13);
  return;
}

/* from seg_80036000.c */
/* PS1 0x80036928 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80036928(int *param_1,int *param_2,int *param_3,int param_4)
{
  u8 __frame[104] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  int bVar3;
  GsCOORDINATE2 *pGVar4;
  s32 lVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  s32 unaff_s7 = 0;  /*CHECK a register the caller left: 0 assumed*/
  s32 unaff_s8 = 0;  /*CHECK a register the caller left: 0 assumed*/
  GsLINE local_48;
  (*(u32 *)SPAD(0x1F800014u)) = 0;
  (*(u32 *)SPAD(0x1F800018u)) = 0;
  (*(u32 *)SPAD(0x1F80001Cu)) = 0;
  (*(short *)SPAD(0x1F800020u)) = (short)*param_1 - (*(short *)0x800B5CD8u);
  (*(short *)SPAD(0x1F800022u)) = (short)param_1[1] - (*(short *)0x800B5CDCu);
  (*(short *)SPAD(0x1F800024u)) = (short)param_1[2] - (*(short *)0x800B5CE0u);
  SetTransMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
  SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
  lVar5 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800020u)),(s32 *)P(&FRAME(u32, 24)),(s32 *)P((u8 *)SPAD(0x1F800028u)),
                       (s32 *)P((u8 *)SPAD(0x1F80002Cu)));
  (*(u16 *)P((u8 *)P(&FRAME(u32, 28)) + 0)) = (short)lVar5;
  local_48.r = 'P';
  local_48.g = 'H';
  bVar3 = false;
  local_48.attribute = 0;
  local_48.b = '8';
  iVar13 = *param_1 - *param_2;
  iVar11 = param_1[1] - param_2[1];
  iVar12 = param_1[2] - param_2[2];
  iVar6 = abs(iVar13);
  if (((0x1000 < iVar6) || (iVar6 = abs(iVar11), 0x1000 < iVar6)) ||
     (iVar6 = abs(iVar12), 0x1000 < iVar6)) {
    bVar3 = true;
  }
  if (bVar3) {
    if (iVar13 < 0) {
      iVar13 = iVar13 + 0xff;
    }
    if (iVar11 < 0) {
      iVar11 = iVar11 + 0xff;
    }
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0xff;
    }
    lVar5 = SquareRoot0((iVar13 >> 8) * (iVar13 >> 8) + (iVar11 >> 8) * (iVar11 >> 8) +
                        (iVar12 >> 8) * (iVar12 >> 8));
    lVar5 = lVar5 << 8;
  }
  else {
    lVar5 = SquareRoot0(iVar13 * iVar13 + iVar11 * iVar11 + iVar12 * iVar12);
  }
  iVar6 = lVar5 / 300;
  if (param_3 == (int *)P(0x0)) {
    FRAME(int, 0) = (*param_2 + *param_1) / 2;
    param_3 = &FRAME(int, 0);
    if (lVar5 < 0) {
      lVar5 = lVar5 + 0x1f;
    }
    FRAME(int, 4) = (param_2[1] + param_1[1]) / 2 + (lVar5 >> 5);
    FRAME(int, 8) = (param_2[2] + param_1[2]) / 2;
  }
  iVar13 = iVar6 * param_4;
  if (iVar13 < 0) {
    iVar13 = iVar13 + 0xfff;
  }
  for (iVar11 = 0; iVar11 < iVar13 >> 0xc; iVar11 = iVar11 + 1) {
    if (iVar6 == 0) {
      trap(0x1c00);
    }
    if ((iVar6 == -1) && (iVar11 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
    iVar7 = 0x1000 - (iVar11 << 0xc) / iVar6;
    iVar12 = iVar7 * iVar7;
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0xfff;
    }
    iVar12 = iVar12 >> 0xc;
    iVar10 = iVar7 * -2 + 0x1000 + iVar12;
    iVar9 = iVar7 * 2 + iVar12 * -2;
    iVar7 = iVar10 * *param_2 + iVar9 * *param_3 + iVar12 * *param_1;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    iVar8 = iVar10 * param_2[1] + iVar9 * param_3[1] + iVar12 * param_1[1];
    FRAME(s32, 56) = iVar7 >> 0xc;
    if (iVar8 < 0) {
      iVar8 = iVar8 + 0xfff;
    }
    iVar12 = iVar10 * param_2[2] + iVar9 * param_3[2] + iVar12 * param_1[2];
    unaff_s8 = iVar8 >> 0xc;
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0xfff;
    }
    (*(u32 *)SPAD(0x1F800014u)) = 0;
    (*(u32 *)SPAD(0x1F800018u)) = 0;
    (*(u32 *)SPAD(0x1F80001Cu)) = 0;
    (*(short *)SPAD(0x1F800020u)) = (short)(iVar7 >> 0xc) - (*(short *)0x800B5CD8u);
    (*(short *)SPAD(0x1F800022u)) = (short)unaff_s8 - (*(short *)0x800B5CDCu);
    unaff_s7 = iVar12 >> 0xc;
    (*(short *)SPAD(0x1F800024u)) = (short)unaff_s7 - (*(short *)0x800B5CE0u);
    SetTransMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
    SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
    lVar5 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800020u)),&FRAME(u32, 16),(s32 *)P((u8 *)SPAD(0x1F800028u)),
                         (s32 *)P((u8 *)SPAD(0x1F80002Cu)));
    FRAME(u32, 20) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 20)) + 2)),(short)lVar5);
    if ((0 < lVar5 << 0x10) && (0 < (short)(*(u16 *)P((u8 *)P(&FRAME(u32, 28)) + 0)))) {
      local_48.y0 = (*(u16 *)P((u8 *)P(&FRAME(u32, 24)) + 2));
      iVar12 = (lVar5 << 0x10) >> 0x12;
      local_48.x0 = (*(u16 *)P((u8 *)P(&FRAME(u32, 24)) + 0));
      local_48.x1 = (short)FRAME(u32, 16);
      local_48.y1 = (*(u16 *)P((u8 *)P(&FRAME(u32, 16)) + 2));
      if (iVar12 < 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = DD_OTZ_LAST;
        if (iVar12 < DD_OTZ_FAR) {
          iVar7 = iVar12;
        }
      }
      GsSortLine(&local_48,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar7);
    }
    psx_usw((u8 *)P(&FRAME(u32, 24)), FRAME(u32, 16));
    FRAME(u32, 24) = (u32)FRAME(u32, 16);
    psx_usw((u8 *)P(&FRAME(u32, 28)), FRAME(u32, 20));
    FRAME(u32, 28) = (u32)FRAME(u32, 20);
  }
  iVar12 = param_2[1];
  iVar11 = *param_2 - *param_1;
  iVar13 = param_2[2] - param_1[2];
  iVar6 = param_1[1];
  FRAME(s32, 52) = ratan2(-iVar11,-iVar13);
  lVar5 = SquareRoot0(iVar11 * iVar11 + iVar13 * iVar13);
  FRAME(s32, 48) = ratan2(iVar12 - iVar6,lVar5);
  pGVar4 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B80u)));
  (((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B80u)))->coord).t[0] = FRAME(s32, 56);
  (pGVar4->coord).t[1] = unaff_s8;
  (pGVar4->coord).t[2] = unaff_s7;
  *(u16 *)P(&pGVar4[1].flg) = (u16)FRAME(s32, 48);
  *(u16 *)P((int)&pGVar4[1].flg + 2) = (u16)FRAME(s32, 52);
  pGVar4[1].coord.m[0][0] = 0;
  Coord_ApplyRotation(&pGVar4->flg);
  func_80016878(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B80u))));
  return;
}

/* from seg_80036000.c */
/* PS1 0x80036EF8 */
/*CHECK 2 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
/*CHECK 11 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80036EF8(int *param_1,int *param_2,int param_3,short param_4,short param_5,short param_6)
{
  u8 __frame[128] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  int iVar2;
  int bVar3;
  s32 lVar4;
  int iVar5;
  int iVar6;
  u32 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  GsLINE local_70;
  int *local_30;
  FRAME(int, 48) = param_3 + -1;
  FRAME(short, 64) = param_5;
  FRAME(short, 72) = param_6;
  if (param_3 != 0) {
    (*(u32 *)SPAD(0x1F800014u)) = 0;
    (*(u32 *)SPAD(0x1F800018u)) = 0;
    (*(u32 *)SPAD(0x1F80001Cu)) = 0;
    FRAME(short, 56) = param_4;
    SetTransMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
    SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
    (*(short *)SPAD(0x1F800080u)) = (short)*param_1 - (*(short *)0x800B5CD8u);
    (*(short *)SPAD(0x1F800082u)) = (short)param_1[1] - (*(short *)0x800B5CDCu);
    (*(short *)SPAD(0x1F800084u)) = (short)param_1[2] - (*(short *)0x800B5CE0u);
    lVar4 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800080u)),(s32 *)P(&FRAME(u32, 8)),((u32 *)SPAD(0x1F800000u)),
                         (s32 *)P((u16 *)SPAD(0x1F800010u)));
    (*(u16 *)P((u8 *)P(&FRAME(u32, 12)) + 0)) = (short)lVar4;
    bVar3 = false;
    local_70.attribute = 0x50000000;
    local_70.r = (u8)FRAME(short, 56);
    local_70.g = (u8)FRAME(short, 64);
    local_70.b = (u8)FRAME(short, 72);
    iVar12 = *param_1 - *param_2;
    iVar10 = param_1[1] - param_2[1];
    iVar11 = param_1[2] - param_2[2];
    iVar5 = abs(iVar12);
    if (((0x1000 < iVar5) || (iVar5 = abs(iVar10), 0x1000 < iVar5)) ||
       (iVar5 = abs(iVar11), 0x1000 < iVar5)) {
      bVar3 = true;
    }
    if (bVar3) {
      if (iVar12 < 0) {
        iVar12 = iVar12 + 0xff;
      }
      if (iVar10 < 0) {
        iVar10 = iVar10 + 0xff;
      }
      if (iVar11 < 0) {
        iVar11 = iVar11 + 0xff;
      }
      lVar4 = SquareRoot0((iVar12 >> 8) * (iVar12 >> 8) + (iVar10 >> 8) * (iVar10 >> 8) +
                          (iVar11 >> 8) * (iVar11 >> 8));
      lVar4 = lVar4 << 8;
    }
    else {
      lVar4 = SquareRoot0(iVar12 * iVar12 + iVar10 * iVar10 + iVar11 * iVar11);
    }
    iVar5 = lVar4 / 200;
    iVar12 = 1;
    if (0 < iVar5) {
      local_30 = &FRAME(int, 32);
      for (; iVar12 < iVar5; iVar12 = iVar12 + 1) {
        iVar11 = *param_1;
        iVar10 = (*param_2 - iVar11) * iVar12;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar10 == -0x80000000)) {
          trap(0x1800);
        }
        iVar9 = param_1[1];
        iVar13 = (param_2[1] - iVar9) * iVar12;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar13 == -0x80000000)) {
          trap(0x1800);
        }
        iVar8 = param_1[2];
        iVar2 = (param_2[2] - iVar8) * iVar12;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar2 == -0x80000000)) {
          trap(0x1800);
        }
        iVar6 = rand();
        iVar11 = iVar10 / iVar5 + iVar11 + -0x50 + iVar6 % 0xa0;
        iVar10 = rand();
        iVar13 = iVar13 / iVar5 + iVar9 + -0x50 + iVar10 % 0xa0;
        iVar10 = rand();
        iVar10 = iVar2 / iVar5 + iVar8 + -0x50 + iVar10 % 0xa0;
        uVar7 = rand();
        if ((uVar7 & 2) == 0) {
          memset((u8 *)P(local_30),'\0',0x10);
          FRAME(int, 32) = iVar11;
          FRAME(int, 36) = iVar13;
          FRAME(int, 40) = iVar10;
          func_80036EF8(local_30,param_2,FRAME(int, 48),FRAME(short, 56),FRAME(short, 64),FRAME(short, 72));
        }
        (*(short *)SPAD(0x1F800080u)) = (short)iVar11 - (*(short *)0x800B5CD8u);
        (*(short *)SPAD(0x1F800082u)) = (short)iVar13 - (*(short *)0x800B5CDCu);
        (*(short *)SPAD(0x1F800084u)) = (short)iVar10 - (*(short *)0x800B5CE0u);
        lVar4 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800080u)),&FRAME(u32, 0),((u32 *)SPAD(0x1F800000u)),(s32 *)P((u16 *)SPAD(0x1F800010u)))
        ;
        FRAME(u32, 4) = CONCAT22((*(u16 *)P((u8 *)P(&FRAME(u32, 4)) + 2)),(short)lVar4);
        if ((0 < lVar4 << 0x10) && (0 < (short)(*(u16 *)P((u8 *)P(&FRAME(u32, 12)) + 0)))) {
          local_70.y0 = (*(u16 *)P((u8 *)P(&FRAME(u32, 8)) + 2));
          iVar10 = (lVar4 << 0x10) >> 0x12;
          local_70.x0 = (*(u16 *)P((u8 *)P(&FRAME(u32, 8)) + 0));
          local_70.x1 = (short)FRAME(u32, 0);
          local_70.y1 = (*(u16 *)P((u8 *)P(&FRAME(u32, 0)) + 2));
          if (iVar10 < 0) {
            iVar11 = 0;
          }
          else {
            iVar11 = DD_OTZ_LAST;
            if (iVar10 < DD_OTZ_FAR) {
              iVar11 = iVar10;
            }
          }
          GsSortLine(&local_70,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar11);
        }
        psx_usw((u8 *)P(&FRAME(u32, 8)), FRAME(u32, 0));
        FRAME(u32, 8) = (u32)FRAME(u32, 0);
        psx_usw((u8 *)P(&FRAME(u32, 12)), FRAME(u32, 4));
        FRAME(u32, 12) = (u32)FRAME(u32, 4);
      }
    }
  }
  return;
}

/* from seg_80036000.c */
/* PS1 0x800377E0 */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800377E0(int param_1)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  u16 uVar2;
  GsCOORDINATE2 *pGVar3;
  int iVar4;
  s32 *plVar5;
  s32 lVar6;
  if ((*(short *)P(*(int *)P(param_1 + 0x5c) + 4) < 0) && ((*(u16 *)P(param_1 + 0x28) & 0xc) == 0))
  {
    if (-1 < *(int *)P(param_1 + 0x80)) {
      iVar4 = *(int *)P(param_1 + 0x80) + 0x88;
      if ((*(u16 *)P(param_1 + 0x28) & 0x100) != 0) {
        if (((*(u32 *)0x80095358u) & 0xf) == 0) {
          func_80037460(param_1,0);
          return;
        }
        return;
      }
      *(int *)P(param_1 + 0x80) = iVar4;
      if (0x1000 < iVar4) {
        *(u32 *)P(param_1 + 0x80) = 0x1000;
      }
      plVar5 = (s32 *)P(func_800178D8((GsCOORDINATE2 *)P(*((u32 *)P(*(u32 *)P(*(int *)P(param_1 + 0x58) + 0x68)))),0,0,0));
      pGVar3 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B90u)));
      sVar1 = *(short *)P(*(int *)P(param_1 + 0x58) + 0x56);
      plVar5[1] = *(s32 *)P(*(int *)P(param_1 + 0x58) + 0x1c);
      (pGVar3->coord).t[0] = *plVar5;
      (pGVar3->coord).t[1] = plVar5[1];
      (pGVar3->coord).t[2] = plVar5[2];
      iVar4 = *(int *)P(param_1 + 0x80) * -(int)sVar1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x3ff;
      }
      FRAME(VECTOR, 0).vx = (iVar4 >> 10) - (*(int *)P(param_1 + 0x24) >> 1);
      if (*(char *)P(param_1 + 0x2f) == '\0') {
        *(u16 *)P(&pGVar3[1].flg) = 0;
        *(u16 *)P((int)&pGVar3[1].flg + 2) = 0;
        pGVar3[1].coord.m[0][0] = 0;
      }
      else {
        *(u16 *)P(&pGVar3[1].flg) = 0x100;
        uVar2 = *(u16 *)P(((u8 *)0x800848B8u) + (u32)*(u8 *)P(param_1 + 0x2f) * 2);
        pGVar3[1].coord.m[0][0] = 0;
        *(u16 *)P((int)&pGVar3[1].flg + 2) = uVar2;
      }
      FRAME(VECTOR, 0).vy = FRAME(VECTOR, 0).vx;
      FRAME(VECTOR, 0).vz = FRAME(VECTOR, 0).vx;
      RotMatrixYXZ((SVECTOR *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B90u))) + 1),&((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B90u)))->coord);
      ScaleMatrix(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B90u)))->coord,&FRAME(VECTOR, 0));
      pGVar3 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B90u)));
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B90u)))->flg = 0;
      GsGetLs(pGVar3,&FRAME(MATRIX, 16));
      GsSetLsMatrix(&FRAME(MATRIX, 16));
      lVar6 = RotTransPers((SVECTOR *)P((u32 *)0x80095350u),&FRAME(s32, 48),&FRAME(s32, 56),&FRAME(s32, 60));
      FRAME(u16, 52) = (u16)lVar6;
      if ((lVar6 << 0x10) >> 0x12 < DD_OTZ_FAR) {
        (*(u32 *)0x8005B38Cu) = 0x20;
        func_8005B3A0((int)(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B90u)))[1].coord.m[2] + 2),(*(int *)0x80095B08u),0);
        return;
      }
      return;
    }
  }
  *(u32 *)P(param_1 + 0x80) = 0;
  return;
}

/* from seg_80036000.c */
/* PS1 0x800379E8 */
/*CHECK 6 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800379E8(int param_1)
{
  u8 __frame[80] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  u16 uVar2;
  GsCOORDINATE2 *pGVar3;
  s32 *plVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  s32 lVar8;
  int iVar9;
  sVar1 = *(short *)P(*(int *)P(param_1 + 0x58) + 0x56);
  plVar4 = (s32 *)P(func_800178D8((GsCOORDINATE2 *)P(*((u32 *)P(*(u32 *)P(*(int *)P(param_1 + 0x58) + 0x68)))),
                                0,0,0));
  if ((*(int *)P(param_1 + 0x20) < plVar4[1]) || (*(int *)P(param_1 + 0x20) == -0x80000000)) {
    *(u16 *)P(param_1 + 0x28) = *(u16 *)P(param_1 + 0x28) | 8;
  }
  plVar4[1] = *(s32 *)P(param_1 + 0x20);
  pGVar3 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B8Cu)));
  if ((*(u16 *)P(param_1 + 0x28) & 8) == 0) {
    if ((*(u16 *)P(param_1 + 0x28) & 0x100) == 0) {
      (((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B8Cu)))->coord).t[0] = *plVar4;
      (pGVar3->coord).t[1] = plVar4[1];
      (pGVar3->coord).t[2] = plVar4[2];
      FRAME(VECTOR, 0).vx = sVar1 * -4 - (*(int *)P(param_1 + 0x24) >> 1);
      if (*(char *)P(param_1 + 0x2f) == '\0') {
        *(u16 *)P(&pGVar3[1].flg) = 0;
        *(u16 *)P((int)&pGVar3[1].flg + 2) = 0;
        pGVar3[1].coord.m[0][0] = 0;
      }
      else {
        *(u16 *)P(&pGVar3[1].flg) = 0x100;
        uVar2 = *(u16 *)P(((u8 *)0x800848B8u) + (u32)*(u8 *)P(param_1 + 0x2f) * 2);
        pGVar3[1].coord.m[0][0] = 0;
        *(u16 *)P((int)&pGVar3[1].flg + 2) = uVar2;
      }
      FRAME(VECTOR, 0).vy = FRAME(VECTOR, 0).vx;
      FRAME(VECTOR, 0).vz = FRAME(VECTOR, 0).vx;
      RotMatrixYXZ((SVECTOR *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B8Cu))) + 1),&((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B8Cu)))->coord);
      ScaleMatrix(&((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B8Cu)))->coord,&FRAME(VECTOR, 0));
      pGVar3 = ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B8Cu)));
      ((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B8Cu)))->flg = 0;
      GsGetLs(pGVar3,&FRAME(MATRIX, 16));
      GsSetLsMatrix(&FRAME(MATRIX, 16));
      lVar8 = RotTransPers((SVECTOR *)P((u32 *)0x80095350u),&FRAME(s32, 48),&FRAME(s32, 56),&FRAME(s32, 60));
      FRAME(u16, 52) = (u16)lVar8;
      if ((lVar8 << 0x10) >> 0x12 < DD_OTZ_FAR) {
        GsSortObject4((GsDOBJ2 *)P(((GsCOORDINATE2 *)P(P(*(u32 *)0x80095B8Cu)))[1].coord.m[2] + 2),((GsOT *)P(P(*(u32 *)0x80095B08u))),2,((u32 *)SPAD(0x1F800000u)));
      }
    }
    else if (*(int *)P(param_1 + 0x24) == 0) {
      if (((*(u32 *)0x80095358u) & 0x3f) == 1) {
        func_80037460(param_1,1);
      }
      else if (((*(u32 *)0x80095358u) & 0xf) == 0) {
        func_80037460(param_1,0);
      }
    }
  }
  else if ((((*(int *)P(param_1 + 0x40) != 0) || (*((short *)P(*(u32 *)P(param_1 + 0x5c))) == 0x804)) ||
           (*((short *)P(*(u32 *)P(param_1 + 0x5c))) == 0x710)) &&
          ((*(int *)P(param_1 + 0x24) == 0 && (((*(u32 *)0x80095358u) & 1) != 0)))) {
    if (*(short *)P(param_1 + 2) == 3) {
      iVar5 = rand();
      plVar4[1] = plVar4[1] + 100;
      *plVar4 = *plVar4 + -300 + iVar5 % 600;
      iVar6 = rand();
      iVar9 = plVar4[2] + -300;
      iVar5 = (iVar6 / 600) * 0x4b;
    }
    else {
      iVar5 = rand();
      *plVar4 = *plVar4 + -100 + iVar5 % 200;
      iVar6 = rand();
      iVar9 = plVar4[2] + -100;
      iVar5 = (iVar6 / 200) * 0x19;
    }
    plVar4[2] = iVar9 + iVar6 + iVar5 * -8;
    iVar6 = 0;
    piVar7 = ((u32 *)0x800881C4u) + (*(int *)0x800956ECu) * 0x13;
    iVar5 = (*(int *)0x800956ECu);
    do {
      iVar5 = iVar5 + 1;
      piVar7 = piVar7 + 0x13;
      if (199 < iVar5) {
        piVar7 = ((u32 *)0x800881C4u);
        iVar5 = 0;
      }
      iVar6 = iVar6 + 1;
      if (*piVar7 == 0) {
        (*(int *)0x800956ECu) = iVar5 + 1;
        if (199 < (*(int *)0x800956ECu)) {
          (*(int *)0x800956ECu) = 0;
        }
        goto LAB_80037c74;
      }
    } while (iVar6 < 200);
    piVar7 = ((u32 *)0x800BC560u);
LAB_80037c74:
    piVar7[1] = *plVar4;
    piVar7[2] = plVar4[1];
    lVar8 = plVar4[2];
    *(u16 *)P(piVar7 + 4) = 0x2000;
    *(u16 *)P((int)piVar7 + 0x12) = 0x2000;
    *(u8 *)P(piVar7 + 5) = 4;
    *(u8 *)P((int)piVar7 + 0x16) = 0;
    piVar7[3] = lVar8;
    *piVar7 = (int)ADDR_func_80034038;
  }
  return;
}

/* from seg_80036000.c */
/* PS1 0x80037E48 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
int func_80037E48(u32 *param_1,short param_2)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 uVar1;
  s32 lVar2;
  u32 uVar3;
  u32 *puVar4;
  int iVar5;
  int iVar6;
  u8 uVar7;
  int iVar8;
  int iVar9;
  iVar8 = 0x7f;
  if (param_2 == 0) {
    if (0 < *(short *)P((int)param_1 + 0x16)) {
      *(short *)P((int)param_1 + 0x16) = *(short *)P((int)param_1 + 0x16) + -1;
      goto LAB_80037f68;
    }
  }
  else {
    if ((int)*(short *)P((int)param_1 + 0x16) < *(short *)P(param_1 + 5) + -1) {
      *(short *)P((int)param_1 + 0x16) = *(short *)P((int)param_1 + 0x16) + 1;
    }
    uVar1 = (u32)*(u16 *)P((int)param_1 + 0x16);
    while (uVar1 = uVar1 - 1, 0 < (int)(uVar1 * 0x10000)) {
      iVar6 = (int)(uVar1 * 0x10000) >> 0xe;
      puVar4 = (u32 *)P(iVar6 + param_1[6]);
      *puVar4 = puVar4[-1];
      puVar4 = (u32 *)P(iVar6 + param_1[7]);
      *puVar4 = puVar4[-1];
    }
    GsGetLs((GsCOORDINATE2 *)P(*param_1),&FRAME(MATRIX, 0));
    GsSetLsMatrix(&FRAME(MATRIX, 0));
    DD_RTP((SVECTOR *)P(param_1 + 1),(s32 *)P(param_1[6]),(s32 *)P(0x0),(s32 *)P(0x0));
    DD_RTP((SVECTOR *)P(param_1 + 3),(s32 *)P(param_1[7]),(s32 *)P(0x0),(s32 *)P(0x0));
    lVar2 = DD_RTP((SVECTOR *)P((u32 *)0x80095350u),(s32 *)P(0x0),(s32 *)P(0x0),(s32 *)P(0x0));
    param_1[8] = lVar2;
    if (lVar2 != 0) {
LAB_80037f68:
      param_1[0xb] = *(u32 *)P(param_1[6]);
      iVar9 = 1;
      param_1[0x11] = *(u32 *)P(param_1[7]);
      iVar6 = 0x10000;
      while( true ) {
        iVar6 = iVar6 >> 0x10;
        if (*(short *)P((int)param_1 + 0x16) <= iVar6) break;
        param_1[0xe] = param_1[0xb];
        uVar3 = *(u32 *)P(iVar6 * 4 + param_1[6]);
        param_1[0x14] = param_1[0x11];
        param_1[0xb] = uVar3;
        uVar3 = *(u32 *)P(iVar6 * 4 + param_1[7]);
        uVar7 = (u8)iVar8;
        *(u8 *)P((int)param_1 + 0x36) = uVar7;
        *(u8 *)P((int)param_1 + 0x35) = uVar7;
        *(u8 *)P(param_1 + 0xd) = uVar7;
        *(u8 *)P((int)param_1 + 0x4e) = uVar7;
        *(u8 *)P((int)param_1 + 0x4d) = uVar7;
        *(u8 *)P(param_1 + 0x13) = uVar7;
        param_1[0x11] = uVar3;
        iVar5 = (int)*(short *)P((int)param_1 + 0x16);
        iVar6 = (iVar5 - iVar6) * 0x7f;
        iVar8 = iVar6 / iVar5;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar6 == -0x80000000)) {
          trap(0x1800);
        }
        uVar7 = (u8)iVar8;
        *(u8 *)P((int)param_1 + 0x2a) = uVar7;
        *(u8 *)P((int)param_1 + 0x29) = uVar7;
        *(u8 *)P(param_1 + 10) = uVar7;
        *(u8 *)P((int)param_1 + 0x42) = uVar7;
        *(u8 *)P((int)param_1 + 0x41) = uVar7;
        *(u8 *)P(param_1 + 0x10) = uVar7;
        iVar6 = (int)param_1[8] >> 2;
        if (iVar6 < 0) {
          iVar5 = 0;
        }
        else {
          iVar5 = DD_OTZ_LAST;
          if (iVar6 < DD_OTZ_FAR) {
            iVar5 = iVar6;
          }
        }
        iVar9 = iVar9 + 1;
        GsSortPoly(param_1 + 9,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar5);
        iVar6 = iVar9 * 0x10000;
      }
      return (int)*(short *)P((int)param_1 + 0x16);
    }
  }
  return 0;
}

/* from seg_80038000.c */
/* PS1 0x80039604 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80039604(GsSPRITE *param_1,GsSPRITE *param_2,short param_3,short param_4,short param_5,
                 int param_6,s32 param_7,int param_8)
{
  u8 __frame[32] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  func_80038D14(param_3,param_4,param_5,(s32 *)P(&FRAME(short, 0)));
  iVar3 = (int)(short)FRAME(u16, 4);
  if (0x24 < iVar3) {
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (param_6 * 300 == -0x80000000)) {
      trap(0x1800);
    }
    sVar2 = (short)((param_6 * 300) / iVar3) + 1;
    param_2->scaley = sVar2;
    param_2->scalex = sVar2;
    param_1->scaley = sVar2;
    param_1->scalex = sVar2;
    param_2->rotate = param_7;
    param_1->rotate = param_7;
    param_2->x = FRAME(short, 0);
    param_1->x = FRAME(short, 0);
    param_2->y = FRAME(short, 2);
    param_1->y = FRAME(short, 2);
    uVar1 = (u8)param_8;
    param_2->r = uVar1;
    param_2->g = uVar1;
    param_2->b = uVar1;
    uVar1 = (u8)(param_8 / 2);
    param_1->r = uVar1;
    param_1->g = uVar1;
    param_1->b = uVar1;
    iVar3 = (int)((u32)FRAME(u16, 4) << 0x10) >> 0x12;
    if (iVar3 < 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = DD_OTZ_LAST;
      if (iVar3 < DD_OTZ_FAR) {
        iVar4 = iVar3;
      }
    }
    GsSortSprite(param_2,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar4);
    iVar3 = (int)((u32)FRAME(u16, 4) << 0x10) >> 0x12;
    if (iVar3 < 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = DD_OTZ_LAST;
      if (iVar3 < DD_OTZ_FAR) {
        iVar4 = iVar3;
      }
    }
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar4);
  }
  return;
}

/* from seg_80038000.c */
/* PS1 0x8003979C */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8003979C(GsSPRITE *param_1,short param_2,short param_3,short param_4,int param_5,
                 GsCOORDINATE2 *param_6,short param_7)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  s32 lVar2;
  int iVar3;
  int iVar4;
  if (param_6 == (GsCOORDINATE2 *)P(0x0)) {
    func_80038D14(param_2,param_3,param_4,(s32 *)P(&FRAME(short, 0)));
  }
  else {
    (*(short *)SPAD(0x1F800020u)) = param_2;
    (*(short *)SPAD(0x1F800022u)) = param_3;
    (*(short *)SPAD(0x1F800024u)) = param_4;
    GsGetLs(param_6,(MATRIX *)P((u32 *)SPAD(0x1F800000u)));
    GsSetLsMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
    lVar2 = DD_RTP((SVECTOR *)P((short *)SPAD(0x1F800020u)),(s32 *)P(&FRAME(short, 0)),(s32 *)P((u8 *)SPAD(0x1F800028u)),
                         (s32 *)P((u8 *)SPAD(0x1F80002Cu)));
    FRAME(short, 4) = (short)lVar2;
  }
  iVar3 = (int)FRAME(short, 4);
  if (0x24 < iVar3) {
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (param_5 * 300 == -0x80000000)) {
      trap(0x1800);
    }
    sVar1 = (short)((param_5 * 300) / iVar3) + 1;
    param_1->scaley = sVar1;
    param_1->scalex = sVar1;
    param_1->x = FRAME(short, 0);
    param_1->y = FRAME(short, 2);
    iVar3 = (int)FRAME(short, 4) + (int)param_7 >> 2;
    if (iVar3 < 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = DD_OTZ_LAST;
      if (iVar3 < DD_OTZ_FAR) {
        iVar4 = iVar3;
      }
    }
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar4);
  }
  return;
}

/* from seg_80038000.c */
/* PS1 0x800398FC */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_800398FC(GsSPRITE *param_1,short param_2,short param_3,short param_4,int param_5)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  int iVar2;
  int iVar3;
  func_80038D14(param_2,param_3,param_4,(s32 *)P(&FRAME(short, 0)));
  iVar2 = (int)(short)FRAME(u16, 4);
  if (0x24 < iVar2) {
    if (iVar2 == 0) {
      trap(0x1c00);
    }
    if ((iVar2 == -1) && (param_5 * 300 == -0x80000000)) {
      trap(0x1800);
    }
    sVar1 = (short)((param_5 * 300) / iVar2) + 1;
    param_1->scaley = sVar1;
    param_1->scalex = sVar1;
    param_1->x = FRAME(short, 0);
    param_1->y = FRAME(short, 2);
    iVar2 = (int)((u32)FRAME(u16, 4) << 0x10) >> 0x12;
    if (iVar2 < 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = DD_OTZ_LAST;
      if (iVar2 < DD_OTZ_FAR) {
        iVar3 = iVar2;
      }
    }
    GsSortSprite(param_1,((GsOT *)P(P(*(u32 *)0x80095B08u))),(u16)iVar3);
  }
  return;
}


/* PS1 0x8003B3E4: draw the stage. The map is hashed in an 8x8x8 table of cell lists (0x8008BD30, cells of
 * 16000 units, index (x&7)<<8 | (y&7)<<5 | (z&7)<<2); the cells around the eye (x, z +-2, y +-1) that pass
 * func_8003AC1C (radius 0x2BC1) have their models culled the same way, and the visible ones are put in 153
 * depth buckets ((view z - r) >> 8) - 11 (100 model slots). Bucket 0 (near) is drawn with GsSortObject4
 * (shift 2) into a window of the OT starting at entry 0x37, the rest front to back with func_8005B3A0 until
 * the frame's packets grow past 0x6400 bytes. Rewritten from the g2c draft (seg_8003A000.c) for the draw
 * distance option: the cell window, slot and bucket counts and the packet budget follow the far limit. Past 8
 * cells per axis the hash repeats cells (the PS1 window never does), so each hash entry is walked once if any
 * of its cells in the window is in view; models are tested by their own position. The PS1 wrote past its 100
 * slots after printing "ModelSlot Overflow"; here slots past the array are dropped. */
typedef struct DdSlot { struct DdSlot *next; u32 obj; u16 r, pad; } DdSlot;

static int dd_floor16000(int v) { return v < 0 ? v / 16000 - 1 : v / 16000; }   /* as the game rounds */

void func_8003B3E4(void)
{
    enum { MAXSLOTS = 8192, MAXBUCKETS = 1024 };
    DdSlot slots[MAXSLOTS];
    DdSlot *bucket[MAXBUCKETS];
    GsOT win;
    if ((*(short *)0x8009535Cu) == 1) return;

    const int on = dd_on();
    const int nslots = on ? MAXSLOTS : 100;
    const int nbuckets = on ? MAXBUCKETS : 0x99;
    int nused = 0;
    for (int i = 0; i < nbuckets; i++) bucket[i] = NULL;

    SetRotMatrix((MATRIX *)P((u32 *)0x800C4128u));
    (*(int *)SPAD(0x1F800038u)) = (*(s32 *)0x800B5CD8u);
    (*(int *)SPAD(0x1F80003Cu)) = (*(s32 *)0x800B5CDCu);
    (*(s32 *)SPAD(0x1F800040u)) = (*(s32 *)0x800B5CE0u);
    (*(s32 *)SPAD(0x1F800044u)) = (*(u32 *)0x800B5CE4u);
    (*(u32 *)SPAD(0x1F800048u)) = (*(u32 *)0x800B5CE8u);
    (*(u32 *)SPAD(0x1F80004Cu)) = (*(u32 *)0x800B5CECu);
    (*(u32 *)SPAD(0x1F800050u)) = (*(u32 *)0x800B5CF0u);
    (*(u32 *)SPAD(0x1F800054u)) = (*(u32 *)0x800B5CF4u);

    /* the cell lists to walk: offsets (x&7)<<8 | (y&7)<<5 | (z&7)<<2 into 0x8008BD30 */
    u32 lists[512];
    int nlists = 0;
    if (on) {
        /* every cell the far limit can reach; cells that share a hash entry (8 apart) mark it once, and each
           model is then tested by its own position, so a model is never listed twice */
        const int rx = (dd_scale(17000) + 0x2bc1 + 15999) / 16000, ry = rx < 4 ? rx : 4;
        const int cx = dd_floor16000((*(s32 *)0x800B5CD8u)), cy = dd_floor16000((*(s32 *)0x800B5CDCu)),
                  cz = dd_floor16000((*(s32 *)0x800B5CE0u));
        u8 mark[512];
        memset(mark, 0, sizeof mark);
        for (int x = cx - rx; x <= cx + rx; x++)
            for (int y = cy - ry; y <= cy + ry; y++)
                for (int z = cz - rx; z <= cz + rx; z++) {
                    u32 h = ((u32)x & 7) << 6 | ((u32)y & 7) << 3 | ((u32)z & 7);
                    if (mark[h]) continue;
                    if (!func_8003AC1C(x * 16000 + 8000, y * 16000 + 8000, z * 16000 + 8000, 0x2bc1)) continue;
                    mark[h] = 1;
                    lists[nlists++] = h << 2;
                }
    } else {
        /* the PS1: x, z +-2 and y +-1 around the eye's cell (y and z counted in shorts) */
        const int cx = dd_floor16000((*(s32 *)0x800B5CD8u)), cy = dd_floor16000((*(s32 *)0x800B5CDCu)),
                  cz = dd_floor16000((*(s32 *)0x800B5CE0u));
        for (int x = cx - 2; x <= cx + 2; x++)
            for (short y = (short)(cy - 1); (int)y <= cy + 1; y++)
                for (short z = (short)(cz - 2); (int)z <= cz + 2; z++)
                    if (func_8003AC1C(x * 16000 + 8000, (int)y * 16000 + 8000, (int)z * 16000 + 8000, 0x2bc1))
                        lists[nlists++] = ((u32)(int)z & 7) * 4 + (((u32)(int)y & 7) << 5 | ((u32)x & 7) << 8);
    }
    for (int l = 0; l < nlists; l++) {
        for (int *e = (int *)P(*(u32 *)P(0x8008BD30u + lists[l])); e != (int *)P(0x0); e = (int *)P(*e)) {
            int obj = e[1];
            int r = (int)*(short *)P(e + 2);
            if (!func_8003AC1C(*(int *)P(obj + 0x18), *(int *)P(obj + 0x1c) + (int)*(short *)P((int)e + 10),
                               *(int *)P(obj + 0x20), r)) continue;
            int b = (((*(int *)SPAD(0x1F800008u)) - r) >> 8) - 0xb;
            if (b < 0) b = 0;
            if (b >= nbuckets) b = nbuckets - 1;     /* the PS1's far limit keeps b < 56 */
            if (nused >= nslots) {
                AdtPrintf(((char *)0x80012028u /* "ModelSlot Overflow" */), b * 4, *(int *)P(obj + 0x20), r);
                if (nused >= MAXSLOTS) continue;
            }
            DdSlot *s = &slots[nused++];
            s->next = bucket[b];
            s->obj = (u32)obj;
            s->r = *(u16 *)P(e + 2);
            s->pad = 0;
            bucket[b] = s;
        }
    }

    { static int skip = -1; if (skip < 0) { const char *e = getenv("TENCHU_N3DSKIPSTAGE"); skip = e && *e == '1'; }
      if (skip) goto done; }     /* debugging: no stage at all */
    if (n3d_on()) {
        /* port: native 3D (NATIVE_RENDER.md): every listed model in float, drawn by PsyCross with depth
           before this frame's OT; nothing goes into the OT and there is no packet budget */
        (*(u32 *)0x8005B38Cu) = 0x20;
        n3d_begin();
        static int only = -2;   /* debugging: TENCHU_N3DONLY=0 the nearest bucket only, 1 the others only */
        if (only == -2) { const char *e = getenv("TENCHU_N3DONLY"); only = e ? atoi(e) : -1; }
        for (int b = 0; b < nbuckets; b++)
            for (DdSlot *s = bucket[b]; s; s = s->next)
                if (s->obj != 0 && !(only == 0 && b != 0) && !(only == 1 && b == 0))
                    n3d_object((GsCOORDINATE2 *)P(s->obj), (GsDOBJ2 *)P(s->obj + 0x50), dd_scale(g_fogDist0),
                               b == 0 ? -1 : g_fogDist1);
        u32 *otn = (u32 *)P(*(u32 *)0x80095B08u);
        n3d_end(otn[1], 1u << otn[0]);
        goto done;
    }

    u32 wb0 = A(GsGetWorkBase());
    (*(u32 *)0x8005B38Cu) = 0x20;
    u32 *ot = (u32 *)P(*(u32 *)0x80095B08u);
    win.length = ot[0];
    win.offset = ot[2];
    win.point = ot[3];
    win.tag = ot[4];
    win.org = ot[1] + 0xdc;
    static int cmp = -1;      /* debugging: TENCHU_N3DCMP=1 lists models the console path draws and native 3D not */
    if (cmp < 0) { const char *e = getenv("TENCHU_N3DCMP"); cmp = e && *e == '1'; }
    static int cmpframe;
    if (cmp) { cmpframe++; n3d_begin(); }
#define N3D_CMP(bk, before) \
    if (cmp && cmpframe % 120 == 0) { \
        int st[8], st0[8]; memset(st0, 0, sizeof st0); n3d_last_drawn(st0); \
        n3d_object((GsCOORDINATE2 *)P(s->obj), (GsDOBJ2 *)P(s->obj + 0x50), dd_scale(g_fogDist0), (bk) == 0 ? -1 : g_fogDist1); \
        n3d_last_drawn(st); \
        int old = (int)(A(GsGetWorkBase()) - (before)); \
        float vw[3]; { extern void n3d_view_of(int, int, int, float*); n3d_view_of(*(int *)P(s->obj + 0x18), *(int *)P(s->obj + 0x1c), *(int *)P(s->obj + 0x20), vw); } \
        if (vw[2] > 0 && ((old > 0 && (st[1] - st0[1]) * 44 < old / 2) || (old == 0 && st[1] > st0[1]))) \
            fprintf(stderr, "N3DCMP bucket %d obj %08x at %d %d %d (view %.0f %.0f %.0f) old %d bytes, native drew %d: nearfar %d side %d back %d lit %d\n", (bk), s->obj, \
                *(int *)P(s->obj + 0x18), *(int *)P(s->obj + 0x1c), *(int *)P(s->obj + 0x20), vw[0], vw[1], vw[2], old, st[1] - st0[1], \
                st[3] - st0[3], st[4] - st0[4], st[5] - st0[5], st[2] - st0[2]); \
        n3d_discard(); \
    }
    for (DdSlot *s = bucket[0]; s; s = s->next) {
        if (s->obj == 0) continue;
        u32 before = A(GsGetWorkBase());
        GsGetLs((GsCOORDINATE2 *)P(s->obj), (MATRIX *)P((u32 *)SPAD(0x1F800000u)));
        GsSetLsMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
        GsSortObject4((GsDOBJ2 *)P(s->obj + 0x50), &win, 2, ((u32 *)SPAD(0x1F800000u)));
        N3D_CMP(0, before)
    }
    const u32 budget = dd_stage_budget();
    for (int b = 1; b < nbuckets; b++) {
        for (DdSlot *s = bucket[b]; s; s = s->next) {
            if (s->obj != 0) {
                u32 before = A(GsGetWorkBase());
                GsGetLs((GsCOORDINATE2 *)P(s->obj), (MATRIX *)P((u32 *)SPAD(0x1F800000u)));
                GsSetLsMatrix((MATRIX *)P((u32 *)SPAD(0x1F800000u)));
                func_8005B3A0(s->obj + 0x50, (int)(*(u32 *)0x80095B08u), 0);
                N3D_CMP(b, before)
            }
            if (budget < A(GsGetWorkBase()) - wb0) goto done;
        }
    }
done:
    func_8001A774(0);   /* debug pad read (its stage statistics text is not ported) */
}

/* Port (draw distance): characters the game has switched off (func_8003AE24: farther than 17000 units from
 * the player, or past its 3-6 active cap) get no AI and are not drawn, so with a longer draw distance enemies
 * popped in at 17000 inside a clear view. Their AI stays off exactly as on the PS1; this only draws them where
 * they stand, with their last pose, out to 17000 x the multiplier. Called after func_80028C9C, outside the
 * draw list the activation logic reads. */
void dd_draw_far_characters(void)
{
    if (!dd_on() || (*(short *)0x8009535Cu) != 0) return;
    const u32 player = *(u32 *)0x80088044u;
    if (player == 0) return;
    const int *pp = (const int *)P(*(u32 *)P(player + 0x38));
    int pos[4] = { pp[0], pp[1], pp[2], pp[3] };
    const int lim = dd_scale(0x4269);
    const u32 light = *(u32 *)0x8005B38Cu;
    for (int i = 0; i < (*(short *)0x800953CCu); i++) {
        const u32 c = ((u32 *)0x800BC410u)[i];
        if (c == 0 || c == player) continue;
        if ((*(u16 *)P(c + 4) & 0x80) == 0) continue;           /* active: drawn by the game */
        /* only living characters: health -1 / flag 0x02 mark scripted helpers and markers the PS1 never shows
           from afar (e.g. a blinking green triangle) */
        if (*(short *)P(c + 8) <= 0 || (*(u16 *)P(c + 4) & 0x02) != 0) continue;
        if (*(u32 *)P(c + 0x58) == 0 || *(u32 *)P(c + 0x38) == 0) continue;
        if (func_80038E5C((int *)P(*(u32 *)P(c + 0x38)), pos) >= lim) continue;
        GsCOORDINATE2 *m = (GsCOORDINATE2 *)P(*(u32 *)P(c + 0x58));
        if (!func_80016CBC(m, 0)) continue;                     /* off screen / past the far limit */
        if (*(u32 *)P(c + 0x94)) func_80017D04((GsCOORDINATE2 *)P(*(u32 *)P(c + 0x94)));
        if (*(u32 *)P(c + 0x98)) func_80017D04((GsCOORDINATE2 *)P(*(u32 *)P(c + 0x98)));
        if (getenv("TENCHU_DDCHARLOG")) {
            extern int g_tenchuFrame;
            fprintf(stderr, "DDCHAR f%d char %08X type %04X kind %04X flags %04X hp %d dist %d\n", g_tenchuFrame, (unsigned)c,
                    *(u16 *)P(c), *(u16 *)P(c + 2), *(u16 *)P(c + 4), *(short *)P(c + 8),
                    func_80038E5C((int *)P(*(u32 *)P(c + 0x38)), pos));
        }
    }
    *(u32 *)0x8005B38Cu = light;
}
