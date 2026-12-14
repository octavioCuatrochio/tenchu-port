/* MAIN.EXE 0x8001E000-0x80020000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8001E2D4 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8001E2D4(void)
{
  u8 __frame[24] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u16 uVar1;
  u32 *puVar2;
  u32 *puVar3;
  u16 uVar4;
  u16 *puVar5;
  int iVar6;
  u16 *puVar7;
  u32 uVar8;
  short sVar9;
  u32 uVar10;
  if (((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) < 2) &&
     (puVar5 = P(func_80029198(((u16 *)P(P(*(u32 *)0x80095B4Cu))),((u16 *)P(P(*(u32 *)0x80095B4Cu)))[6] + 1000)), puVar7 = ((u16 *)P(P(*(u32 *)0x80095B4Cu))),
     puVar5 != (u16 *)P(0x0))) {
    uVar1 = *puVar5;
    uVar8 = uVar1 & 0xf0;
    if (uVar8 == 0x80) {
LAB_8001e374:
      puVar5 = (u16 *)P(0x0);
    }
    else if (uVar8 < 0x81) {
      if (((uVar1 & 0xf0) == 0) && (2 < (u32)(uVar1 - 7))) goto LAB_8001e374;
    }
    else if ((uVar8 == 0x90) || (uVar8 == 0xa0)) goto LAB_8001e374;
    if ((((puVar5 != (u16 *)P(0x0)) && ((puVar5[2] & 0x43) == 0)) && (puVar5[1] != 0xf)) &&
       (puVar5[1] != 1)) {
      *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x3a) = *(u32 *)P(puVar5 + 0x2c);
      func_800290C8((int)puVar7,&FRAME(short, 0));
      uVar10 = *(u32 *)P(puVar5 + 0x3a);
      *(u32 *)P(puVar5 + 0x3a) = *(u32 *)P(((u16 *)P(P(*(u32 *)0x8009590Cu))) + 0x2c);
      func_800290C8((int)puVar5,FRAME_ARR(short, 3, 2));
      puVar2 = ((u32 *)P(P(*(u32 *)0x80095B54u)));
      *(u32 *)P(puVar5 + 0x3a) = uVar10;
      puVar3 = ((u32 *)P(P(*(u32 *)0x80095B54u)));
      if ((puVar2[1] == *(int *)P(*(int *)P(puVar5 + 0x1c) + 4)) &&
         ((*(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x16) & 0xffff00ff) == 0)) {
        iVar6 = (int)FRAME_ARR(short, 3, 2)[0];
        if (iVar6 < 0) {
          iVar6 = -iVar6;
        }
        if (1000 < iVar6) {
          iVar6 = (int)FRAME(short, 0);
          if (iVar6 < 0) {
            iVar6 = -iVar6;
          }
          (*(short *)0x80095B64u) = 0x714;
          if (iVar6 < 1000) {
            sVar9 = 0x1109;
            goto LAB_8001e4b0;
          }
        }
        iVar6 = (int)FRAME_ARR(short, 3, 2)[0];
        if (iVar6 < 0) {
          iVar6 = -iVar6;
        }
        if (iVar6 < 1000) {
          iVar6 = (int)FRAME(short, 0);
          if (iVar6 < 0) {
            iVar6 = -iVar6;
          }
          (*(short *)0x80095B64u) = 0x715;
          if (iVar6 < 1000) {
            sVar9 = 0x110a;
            goto LAB_8001e4b0;
          }
        }
        (*(short *)0x80095B64u) = 0x716;
        sVar9 = 0x110b;
LAB_8001e4b0:
        if ((*((u16 *)P(P(*(u32 *)0x80095B4Cu)))) == 1) {
          (*(short *)0x80095B64u) = (*(short *)0x80095B64u) + 3;
          sVar9 = sVar9 + 3;
        }
        *(u16 *)P(*(int *)P(puVar5 + 0x1e) + 2) = *(u16 *)P((*(int *)0x80095B58u) + 2);
        *((u32 *)P(*(u32 *)P(puVar5 + 0x1c))) = *puVar3;
        (*(u16 *)0x80095B66u) = 1;
        *(u32 *)P(*(int *)P(puVar5 + 0x1c) + 8) = puVar3[2];
        puVar5[4] = 0;
        if (((puVar5[1] != 0x11) || (*(short *)P(*(int *)P(puVar5 + 0x2e) + 4) != -1)) &&
           (uVar8 = func_8001AC34(((short *)P(*(u32 *)P(puVar5 + 0x2e))),sVar9), (uVar8 & 0xffff) != 0)) {
          puVar5[1] = (short)(char)((u16)sVar9 >> 8);
          func_80028E60((int)puVar5,(u16)*(u8 *)P(*(int *)P(*(int *)P(puVar5 + 0x2e) + 0x10) + 2),
                       (u16)*(u8 *)P(*(int *)P(*(int *)P(puVar5 + 0x2e) + 0x10) + 3));
        }
        func_80019BAC(*((int *)P(*(u32 *)P(*(int *)P(puVar5 + 0x2c) + 0x68))));
        (*(short *)0x80095918u) = (*(short *)0x80095918u) + 1;
        return;
      }
    }
  }
  if (((*(u16 *)0x80095B52u) & 0x4000) == 0) {
    if ((*(short *)0x80095B64u) == 0xb00) {
      iVar6 = func_8001BAE8((*(int *)0x80095B60u),0x70c);
      uVar4 = 0x70c;
      sVar9 = (*(short *)0x80095B64u);
      goto joined_r0x8001e600;
    }
    if ((*(short *)0x80095B64u) == 0x607) {
      if (10 < *(short *)P((*(int *)0x80095B60u) + 2)) {
        return;
      }
      (*(short *)0x80095B64u) = 0x700;
      (*(u16 *)0x80095B66u) = 1;
      iVar6 = func_8001BAE8((*(int *)0x80095B60u),0x70d);
      if (-1 < iVar6 << 0x10) {
        (*(short *)0x80095B64u) = 0x70d;
        (*(u16 *)0x80095B66u) = 1;
      }
      goto LAB_8001e694;
    }
    (*(short *)0x80095B64u) = 0x700;
    if (((((*(u16 *)0x80095B52u) & 0x1000) == 0) && ((*(short *)0x80095B64u) = 0x706, ((*(u16 *)0x80095B52u) & 0x2000) == 0)) &&
       ((*(short *)0x80095B64u) = 0x709, ((*(u16 *)0x80095B52u) & 0x8000) == 0)) {
      (*(short *)0x80095B64u) = 0x700;
    }
  }
  else {
    iVar6 = func_8001BAE8((*(int *)0x80095B60u),0x711);
    uVar4 = 0x711;
    sVar9 = (*(short *)0x80095B64u);
joined_r0x8001e600:
    (*(short *)0x80095B64u) = uVar4;
    if (iVar6 << 0x10 < 0) {
      (*(short *)0x80095B64u) = sVar9;
      return;
    }
  }
  (*(u16 *)0x80095B66u) = 1;
LAB_8001e694:
  if (((u16 *)P(P(*(u32 *)0x80095B4Cu))) == ((u16 *)P(P(*(u32 *)0x8009590Cu)))) {
    puVar7 = P(func_80029198(((u16 *)P(P(*(u32 *)0x80095B4Cu))),3000));
    if (puVar7 == (u16 *)P(0x0)) {
      puVar7 = ((u16 *)P(P(*(u32 *)0x80095B4Cu)));
      puVar7[0x3a] = 0;
      puVar7[0x3b] = 0;
    }
    else {
      *(u32 *)P(((u16 *)P(P(*(u32 *)0x80095B4Cu))) + 0x3a) = *(u32 *)P(puVar7 + 0x2c);
    }
  }
  return;
}

/* PS1 0x8001E6E4 */
u32 func_8001E6E4(int param_1)
{
  short sVar1;
  int iVar2;
  iVar2 = (*(int *)0x80095B4Cu);
  if ((int)*(short *)P((*(int *)0x80095B60u) + 2) < *(short *)P(param_1 + 8) + -3) {
    return 0;
  }
  if (*(short *)P(param_1 + 8) + 3 < (int)*(short *)P((*(int *)0x80095B60u) + 2)) {
    return 0;
  }
  sVar1 = *(short *)P((*(int *)0x80095B4Cu) + 0x8e);
  *(u16 *)P((*(int *)0x80095B4Cu) + 0x16) = 0;
  if (sVar1 == 2) {
    func_80019BAC(*(int *)P(*(int *)P(*(int *)P(iVar2 + 0x58) + 0x68) + 0x20));
    iVar2 = *(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x2c);
  }
  else {
    if (sVar1 < 3) {
      if (sVar1 == 0) goto LAB_8001e804;
    }
    else if (sVar1 == 3) {
      iVar2 = *(int *)P(*(int *)P(*(int *)P(iVar2 + 0x58) + 0x68) + 8);
      goto LAB_8001e7f8;
    }
    func_80019BAC(*(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x34));
    iVar2 = *(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x38);
  }
LAB_8001e7f8:
  func_80019BAC(iVar2);
LAB_8001e804:
  if (*(int *)P((*(int *)0x80095B4Cu) + 0xa4) != 0) {
    func_800384AC(*(int *)P((*(int *)0x80095B4Cu) + 0xa4));
    *(u32 *)P((*(int *)0x80095B4Cu) + 0xa4) = 0;
  }
  if (*(int *)P((*(int *)0x80095B4Cu) + 0xa8) != 0) {
    func_800384AC(*(int *)P((*(int *)0x80095B4Cu) + 0xa8));
    *(u32 *)P((*(int *)0x80095B4Cu) + 0xa8) = 0;
  }
  *(u16 *)P((*(int *)0x80095B60u) + 8) = 0x7fff;
  return 1;
}

/* PS1 0x8001E888 */
void func_8001E888(int param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short local_28;
  short local_26;
  short local_24;
  if (((int)*(short *)P(param_1 + 0x5a) & 0x8000U) != 0) {
    do {
      iVar2 = func_80019FE8(param_1,0xffff);
      iVar4 = (int)(short)iVar2;
      if (iVar4 < 0) {
        return;
      }
    } while (((*(u16 *)P(((u8 *)0x800B9D82u) + iVar4 * 0x78) & 1) == 0) ||
            ((((u32 *)0x800B9D84u))[iVar4 * 0x1e] == (*(int *)0x80095B4Cu)));
    func_80028E60((*(int *)0x80095B4Cu),-0x1e,0);
    if ((((u32 *)0x800B9D84u))[iVar4 * 0x1e] != 1) {
      func_80028E60((((u32 *)0x800B9D84u))[iVar4 * 0x1e],-0x1e,0);
    }
    sVar1 = *(short *)P(param_1 + 0x58);
    iVar4 = 0;
    do {
      iVar3 = rand();
      local_28 = (short)iVar3 + (short)(iVar3 / 100) * -100 + -0x32;
      iVar3 = rand();
      local_26 = (short)iVar3 + (short)(iVar3 / 100) * -100 + -0x32;
      iVar3 = rand();
      local_24 = (short)iVar3 + (short)(iVar3 / 100) * -100 + -0x32;
      iVar3 = rand();
      func_800389AC(((u32 *)0x800B9D64u) + sVar1 * 0x1e,(u32)&local_28,
                   (char)iVar3 + (char)(iVar3 / 0x14) * -0x14 + '\x14',0x7fff);
      iVar4 = iVar4 + 1;
    } while (iVar4 * 0x10000 >> 0x10 < 10);
    *(u16 *)P(param_1 + 0x5a) = *(u16 *)P(param_1 + 0x5a) & 0xbfff;
    iVar4 = (*(int *)0x80095B4Cu);
    *(short *)P((*(int *)0x80095B60u) + 4) = -1 - *(short *)P(((u8 *)0x80087322u) + ((iVar2 << 0x10) >> 0xc)) / 3;
    func_8004EFE4(iVar4,0x36);
    if ((*(int *)0x8009590Cu) == (*(int *)0x80095B4Cu)) {
      func_8001AA94(0,0xff,10,0);
    }
  }
  return;
}

/* PS1 0x8001EB0C */
void func_8001EB0C(int param_1)
{
  short sVar1;
  int iVar2;
  int *piVar3;
  sVar1 = *(short *)P((*(int *)0x80095B60u) + 2);
  if (sVar1 == 1) {
    func_8004EFE4((*(int *)0x80095B4Cu),2);
  }
  else {
    iVar2 = (param_1 << 0x10) >> 0xe;
    if ((*(short *)P(((u8 *)0x800953BCu) + iVar2) <= sVar1) && (sVar1 < *(short *)P(((u8 *)0x800953BEu) + iVar2)))
    {
      func_80017DEC(((u32 *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x9c))),0);
      func_80017D04(((GsCOORDINATE2 *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x9c))));
    }
  }
  if (*(short *)P((*(int *)0x80095B60u) + 2) == *(short *)P(((u8 *)0x800953BEu) + ((param_1 << 0x10) >> 0xe))) {
    piVar3 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x34))),0,0,0));
    func_8002703C(0x15,piVar3);
    func_8004EFE4((*(int *)0x80095B4Cu),3);
  }
  return;
}

/* PS1 0x8001EC1C */
/*CHECK 10 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8001EC1C(short param_1)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int *piVar1;
  int iVar2;
  if (*(short *)P((*(int *)0x80095B60u) + 2) == param_1) {
    func_8004EFE4((*(int *)0x80095B4Cu),5);
    FRAME(int, 0) = 0x17;
    FRAME(int, 4) = (*(int *)0x80095B4Cu);
    piVar1 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x34))),0,0,-700));
    FRAME(int, 8) = *piVar1;
    FRAME(int, 12) = piVar1[1];
    FRAME(int, 16) = piVar1[2];
    iVar2 = rand();
    func_80028F94(FRAME_ARR(short, 2, 40),*(short *)P((*(int *)0x80095B58u) + 2),
                 (short)((u32)(((iVar2 % 5) * 1000 + 4000) * 0x10000) >> 0x10),0);
    FRAME(int, 24) = *piVar1 + (int)FRAME_ARR(short, 2, 40)[0];
    FRAME(u32, 28) = *(u32 *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x74) + 0x1c);
    FRAME(int, 32) = piVar1[2] + (int)FRAME(short, 44);
    func_80047EFC(&FRAME(int, 0));
  }
  return;
}

/* PS1 0x8001ED48 */
void func_8001ED48(void)
{
  u16 uVar1;
  u16 uVar2;
  short sVar3;
  int iVar4;
  u32 uVar5;
  sVar3 = (*((short *)P(P(*(u32 *)0x80095B60u))));
  if (sVar3 == 1) {
    if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x10);
    }
    if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
LAB_8001ef20:
      (*(u16 *)0x80095B64u) = 0;
      (*(short *)0x80095B66u) = 1;
    }
    else {
      sVar3 = *(short *)P((*(int *)0x80095B58u) + 2) + *(short *)P((*(int *)0x80095B4Cu) + 6);
LAB_8001ef48:
      *(short *)P((*(int *)0x80095B58u) + 2) = sVar3;
    }
  }
  else if (sVar3 < 2) {
    if (sVar3 == 0) {
      if ((((*(u16 *)0x80095B52u) & 1) != 0) && ((*(int *)0x8009590Cu) != (*(int *)0x80095B4Cu))) {
        uVar2 = 0x102;
        if ((((*(u16 *)0x80095B52u) & 0x4000) == 0) &&
           (((uVar2 = 0x101, ((*(u16 *)0x80095B52u) & 0x2000) == 0 &&
             (uVar2 = 0x106, ((*(u16 *)0x80095B52u) & 0x8000) == 0)) &&
            (uVar2 = 0x100, ((*(u16 *)0x80095B52u) & 0x1000) == 0)))) {
          return;
        }
        (*(u16 *)0x80095B64u) = uVar2;
        (*(short *)0x80095B66u) = 1;
        return;
      }
      uVar2 = 1;
      if ((((*(u16 *)0x80095B52u) & 0x2000) == 0) && (uVar2 = 2, ((*(u16 *)0x80095B52u) & 0x8000) == 0)) {
        if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (iVar4 = rand(), iVar4 == (iVar4 / 100) * 100)) {
          (*(short *)0x80095B66u) = 1;
          uVar5 = rand();
          (*(u16 *)0x80095B64u) = 0x105;
          if ((uVar5 & 1) != 0) {
            (*(u16 *)0x80095B64u) = 0x104;
          }
        }
      }
      else {
        (*(short *)0x80095B66u) = 0;
        (*(u16 *)0x80095B64u) = uVar2;
      }
    }
  }
  else if (sVar3 == 2) {
    if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x10);
    }
    if (((int)(short)(*(u16 *)0x80095B52u) & 0x8000U) != 0) {
      sVar3 = *(short *)P((*(int *)0x80095B58u) + 2) - *(short *)P((*(int *)0x80095B4Cu) + 6);
      goto LAB_8001ef48;
    }
    goto LAB_8001ef20;
  }
  uVar2 = 0x501;
  if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
    if ((*(short *)0x80095B50u) == 0) {
      uVar1 = *(u16 *)P((*(int *)0x80095B4Cu) + 0x14);
      if ((uVar1 & 0x40) != 0) {
        func_8001CA38();
        return;
      }
      if ((uVar1 & 0x10) == 0) {
        uVar2 = 0xb00;
        if (((((*(u16 *)0x80095B52u) & 0x20) == 0) && (uVar2 = 0x200, ((*(u16 *)0x80095B52u) & 0x1000) == 0)) &&
           ((uVar2 = 0x201, ((*(u16 *)0x80095B52u) & 0x4000) == 0 && (uVar2 = 0x80e, (uVar1 & 0x80) == 0))))
        {
          return;
        }
      }
      else {
        uVar5 = (int)(((*(u16 *)0x800957CAu) + 1) * 0x10000) >> 0x10;
        if (0xb < uVar5) {
override_jmp_8001f038_case_4:
          func_800469F4((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x800957CAu));
          return;
        }
                    /* WARNING: Switch is manually overridden */
        switch(uVar5) {
        case 0:
          func_8004ED58(((int *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x38))),0xc);
          return;
        case 1:
          uVar2 = 0x400;
          break;
        case 2:
          uVar2 = 0xe00;
          break;
        case 3:
          uVar2 = 0xf00;
          break;
        case 4:
          goto override_jmp_8001f038_case_4;
        case 5:
          uVar2 = 0xf02;
          break;
        case 6:
          uVar2 = 0xf02;
          break;
        case 7:
          uVar2 = 0xf03;
        }
      }
    }
    else if ((*(short *)0x80095B50u) == 2) {
      uVar2 = 0x203;
    }
    else {
      if ((*(short *)0x80095B50u) < 3) {
        if ((*(short *)0x80095B50u) == 1) {
          (*(u16 *)0x80095B64u) = 0x202;
          (*(short *)0x80095B66u) = (*(short *)0x80095B50u);
          return;
        }
        return;
      }
      if ((*(short *)0x80095B50u) == 3) {
        uVar2 = 0x205;
      }
      else {
        uVar2 = 0x204;
        if ((*(short *)0x80095B50u) != 4) {
          return;
        }
      }
    }
  }
  (*(short *)0x80095B66u) = 1;
  (*(u16 *)0x80095B64u) = uVar2;
  return;
}

/* PS1 0x8001F0FC */
void func_8001F0FC(void)
{
  short sVar1;
  u16 *puVar2;
  u16 *puVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  uVar5 = (int)(((*((u16 *)P(P(*(u32 *)0x80095B60u)))) - 0x100) * 0x10000) >> 0x10;
  if (uVar5 < 7) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar5) {
    case 0:
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
        sVar1 = *(short *)P((*(int *)0x80095B4Cu) + 0x8e);
        if (sVar1 == 2) {
          func_80019BAC(*(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x20));
          iVar6 = *(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x2c);
LAB_8001f3cc:
          func_80019BAC(iVar6);
        }
        else {
          if (2 < sVar1) {
            if (sVar1 != 3) goto LAB_8001f38c;
            iVar6 = *(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 8);
            goto LAB_8001f3cc;
          }
          if (sVar1 != 0) {
LAB_8001f38c:
            func_80019BAC(*(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x34));
            iVar6 = *(int *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x38);
            goto LAB_8001f3cc;
          }
        }
        if (*(int *)P((*(int *)0x80095B4Cu) + 0xa4) != 0) {
          func_800384AC(*(int *)P((*(int *)0x80095B4Cu) + 0xa4));
          *(u32 *)P((*(int *)0x80095B4Cu) + 0xa4) = 0;
        }
        if (*(int *)P((*(int *)0x80095B4Cu) + 0xa8) != 0) {
          func_800384AC(*(int *)P((*(int *)0x80095B4Cu) + 0xa8));
          *(u32 *)P((*(int *)0x80095B4Cu) + 0xa8) = 0;
        }
        iVar6 = (*(int *)0x80095B4Cu);
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
        if ((*(short *)P(iVar6 + 0x8e) == 0x2a) && (*(int *)P(iVar6 + 0xa0) != 0)) {
          *(u32 *)P(iVar6 + 0x9c) = *(u32 *)P(iVar6 + 0x94);
          *(u32 *)P(iVar6 + 0x94) = *(u32 *)P(iVar6 + 0xa0);
          *(u32 *)P(iVar6 + 0xa0) = 0;
          func_8004EFE4(iVar6,1);
        }
      }
      puVar3 = ((u16 *)P(P(*(u32 *)0x80095B60u)));
      if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (0 < (short)((u16 *)P(P(*(u32 *)0x80095B60u)))[2])) {
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[1] = *(short *)P(*(int *)P(((u16 *)P(P(*(u32 *)0x80095B60u))) + 8) + 4) - 1;
        func_8001BB5C((int)puVar3,1);
        puVar2 = ((u16 *)P(P(*(u32 *)0x80095B5Cu)));
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[2] = 0xffff;
        puVar2[2] = 0;
        *puVar2 = 0;
      }
      if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0xffff) && ((*(short *)0x80095B52u) != 0)) {
        (*(u16 *)0x80095B64u) = 0x100c;
        (*(u16 *)0x80095B66u) = 1;
        iVar6 = 0;
        if ((*(short *)0x800953B8u) != 0) {
          iVar4 = 0;
          do {
            iVar6 = iVar6 + 1;
            if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar4 >> 0xd)) == (*(int *)0x80095B4Cu)) goto LAB_8001f57c;
            iVar4 = iVar6 * 0x10000;
          } while (iVar6 * 0x10000 >> 0x10 < 5);
        }
        func_80026A3C((*(int *)0x80095B4Cu),0x100c,1);
        (*(u16 *)0x80095B66u) = 0xffff;
LAB_8001f57c:
        ((u16 *)P(P(*(u32 *)0x80095B60u)))[1] = 0xfff1;
      }
      break;
    case 1:
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
        return;
      }
      if ((*(short *)0x80095B52u) == 0) {
        return;
      }
      if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
        func_80030D0C(0);
      }
      if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) goto LAB_8001f650;
      (*(u16 *)0x80095B64u) = 0x501;
      goto LAB_8001f658;
    default:
      goto override_jmp_8001f140_case_2;
    case 4:
    case 5:
      if ((*(short *)P((*(int *)0x80095B4Cu) + 8) != *(short *)P((*(int *)0x80095B4Cu) + 10)) ||
         ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 1) != 0)) {
        if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
          func_80030D0C(0);
        }
        if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
          (*(u16 *)0x80095B64u) = 0;
        }
        else {
          (*(u16 *)0x80095B64u) = 0x501;
        }
        (*(u16 *)0x80095B66u) = 1;
      }
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
        func_8004EFE4((*(int *)0x80095B4Cu),0xf);
      }
      else if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
        if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
          func_80030D0C(0);
        }
        if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
          (*(u16 *)0x80095B64u) = 0;
          (*(u16 *)0x80095B66u) = 1;
        }
        else {
          (*(u16 *)0x80095B64u) = 0x501;
          (*(u16 *)0x80095B66u) = 1;
        }
      }
      break;
    case 6:
      if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
        func_8004EFE4((*(int *)0x80095B4Cu),6);
      }
      else if ((((u16 *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
        (*(u16 *)0x80095B64u) = 0x80e;
        (*(u16 *)0x80095B66u) = 1;
      }
    }
  }
  else {
override_jmp_8001f140_case_2:
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[1] != 0) {
      return;
    }
    if (((u16 *)P(P(*(u32 *)0x80095B60u)))[2] == 0) {
      return;
    }
    if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
      func_80030D0C(0);
    }
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
LAB_8001f650:
      (*(u16 *)0x80095B64u) = 0;
    }
    else {
      (*(u16 *)0x80095B64u) = 0x501;
    }
LAB_8001f658:
    (*(u16 *)0x80095B66u) = 1;
  }
  return;
}

/* PS1 0x8001F66C */
void func_8001F66C(void)
{
  u16 uVar1;
  short sVar2;
  u16 uVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  u32 uVar7;
  sVar2 = (*((short *)P(P(*(u32 *)0x80095B60u))));
  if (sVar2 == 0x201) {
    if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x11);
    }
    if (((*(u16 *)0x80095B52u) & 0x4000) == 0) {
      (*(u16 *)0x80095B64u) = 0;
      (*(u16 *)0x80095B66u) = 1;
    }
    if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
      sVar2 = *(short *)P((*(int *)0x80095B58u) + 2) - *(short *)P((*(int *)0x80095B4Cu) + 6);
    }
    else {
      sVar2 = *(short *)P((*(int *)0x80095B58u) + 2) + *(short *)P((*(int *)0x80095B4Cu) + 6);
    }
LAB_8001f830:
    iVar4 = (*(int *)0x80095B4Cu);
    *(short *)P((*(int *)0x80095B58u) + 2) = sVar2;
    iVar6 = *(int *)P(*(int *)P(iVar4 + 0x5c) + 0x10);
    func_80028E60(iVar4,(u16)*(u8 *)P(iVar6 + 2),(u16)*(u8 *)P(iVar6 + 3));
  }
  else if (sVar2 < 0x202) {
    if (sVar2 == 0x200) {
      if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) ||
         (iVar4 = (u32)*(u16 *)P(*(int *)P(((short *)P(P(*(u32 *)0x80095B60u))) + 8) + 4) << 0x10,
         (int)((short *)P(P(*(u32 *)0x80095B60u)))[1] == (iVar4 >> 0x10) - (iVar4 >> 0x1f) >> 1)) {
        func_8004EFE4((*(int *)0x80095B4Cu),0x11);
      }
      iVar4 = (*(int *)0x80095B4Cu);
      if (((*(u16 *)0x80095B52u) & 0x1000) == 0) {
        (*(u16 *)0x80095B64u) = 0;
        (*(u16 *)0x80095B66u) = 1;
      }
      else if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x400) == 0) {
        if (((*(u16 *)0x80095B52u) & 0xa000) != 0) {
          if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
            sVar2 = *(short *)P((*(int *)0x80095B58u) + 2) - *(short *)P((*(int *)0x80095B4Cu) + 6);
          }
          else {
            sVar2 = *(short *)P((*(int *)0x80095B58u) + 2) + *(short *)P((*(int *)0x80095B4Cu) + 6);
          }
          goto LAB_8001f830;
        }
      }
      else {
        iVar6 = *(int *)P((*(int *)0x80095B54u) + 4);
        uVar7 = *(u32 *)P((*(int *)0x80095B4Cu) + 0x24);
        *(int *)P((*(int *)0x80095B54u) + 4) = iVar6 + -400;
        *(u32 *)P(iVar4 + 0x24) = 1;
        uVar5 = func_8001C474();
        iVar4 = (*(int *)0x80095B4Cu);
        if ((uVar5 & 0xffff) == 0) {
          *(int *)P((*(int *)0x80095B54u) + 4) = iVar6;
          *(u32 *)P(iVar4 + 0x24) = uVar7;
        }
      }
    }
  }
  else if (sVar2 < 0x206) {
    if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x13);
    }
    else if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((short *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
      (*(u16 *)0x80095B64u) = 0;
      (*(u16 *)0x80095B66u) = 1;
    }
  }
  uVar1 = *(u16 *)P((*(int *)0x80095B4Cu) + 0x14);
  if ((uVar1 & 0x40) != 0) {
    func_8001CA38();
    return;
  }
  if ((uVar1 & 0x10) == 0) {
    uVar3 = 0xb00;
    if ((((*(u16 *)0x80095B52u) & 0x20) == 0) && (uVar3 = 0x80e, (uVar1 & 0x80) == 0)) {
      return;
    }
    goto LAB_8001f9a8;
  }
  uVar5 = (int)(((*(u16 *)0x800957CAu) + 1) * 0x10000) >> 0x10;
  if (uVar5 < 0xc) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar5) {
    case 0:
      func_8004ED58(((int *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x38))),0xc);
      return;
    case 1:
      uVar3 = 0x400;
      break;
    case 2:
      uVar3 = 0xe00;
      break;
    case 3:
      uVar3 = 0xf00;
      break;
    case 4:
      goto override_jmp_8001f918_case_4;
    case 5:
      uVar3 = 0xf02;
      break;
    case 6:
      uVar3 = 0xf02;
      break;
    case 7:
      uVar3 = 0xf03;
    }
LAB_8001f9a8:
    (*(u16 *)0x80095B66u) = 1;
    (*(u16 *)0x80095B64u) = uVar3;
  }
  else {
override_jmp_8001f918_case_4:
    func_800469F4((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x800957CAu));
  }
  return;
}

/* PS1 0x8001F9C8 */
void func_8001F9C8(void)
{
  int *piVar1;
  short *psVar2;
  short sVar3;
  int iVar4;
  u32 uVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  sVar3 = (*((short *)P(P(*(u32 *)0x80095B60u))));
  if (sVar3 == 0x301) {
    if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      iVar8 = *(int *)P((*(int *)0x80095B4Cu) + 0x58);
      sVar3 = *(short *)P(iVar8 + 100) + -1;
      if (0xc < *(short *)P(iVar8 + 100)) {
        sVar3 = 0xc;
      }
      iVar7 = 7;
      if (6 < sVar3) {
        do {
          iVar4 = iVar7 << 0x10;
          iVar7 = iVar7 + 1;
          iVar4 = *(int *)P((iVar4 >> 0xe) + *(int *)P(iVar8 + 0x68));
          *(u16 *)P(iVar4 + 0x5a) = *(u16 *)P(iVar4 + 0x5a) & 0xfffe;
        } while (iVar7 * 0x10000 >> 0x10 <= (int)sVar3);
      }
      *(u16 *)P(*((int *)P(*(u32 *)P(iVar8 + 0x68))) + 0x5a) =
           *(u16 *)P(*((int *)P(*(u32 *)P(iVar8 + 0x68))) + 0x5a) & 0xfffe;
      func_8004EFE4((*(int *)0x80095B4Cu),0x15);
      return;
    }
    if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] != 0) || (((short *)P(P(*(u32 *)0x80095B60u)))[2] == 0)) {
      if (((short *)P(P(*(u32 *)0x80095B60u)))[1] < 0x29) {
        return;
      }
      func_80028E60((*(int *)0x80095B4Cu),100,0);
      return;
    }
    if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
      func_80030D0C(0);
    }
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
      (*(u16 *)0x80095B64u) = 0;
      (*(u16 *)0x80095B66u) = 1;
      return;
    }
    (*(u16 *)0x80095B64u) = 0x501;
    (*(u16 *)0x80095B66u) = 1;
    return;
  }
  if (sVar3 < 0x302) {
    if (sVar3 == 0x300) {
      uVar5 = func_8001BF08();
      if ((uVar5 & 0xffff) == 0) {
        (*(u16 *)0x80095B64u) = 0x301;
        (*(u16 *)0x80095B66u) = 1;
      }
      else if (((int)(short)(*(u16 *)0x80095B52u) & 0xa000U) == 0) {
        if (((*(u16 *)0x80095B52u) & 0x5000) != 0) {
          (*(u16 *)0x80095B64u) = 0x302;
          (*(u16 *)0x80095B66u) = 0;
          sVar3 = 0x3c;
          if ((((*(u16 *)0x80095B52u) & 0x1000) != 0) ||
             (sVar3 = -0x3c, *(char *)P((*(int *)0x80095B4Cu) + 0x2f) == '\0')) {
            func_80028E60((*(int *)0x80095B4Cu),sVar3,0);
          }
        }
      }
      else {
        if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
          func_8004EFE4((*(int *)0x80095B4Cu),0x15);
        }
        if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
          sVar3 = -*(short *)P((*(int *)0x80095B4Cu) + 6);
        }
        else {
          sVar3 = *(short *)P((*(int *)0x80095B4Cu) + 6);
        }
        *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + sVar3;
      }
    }
  }
  else if (sVar3 == 0x302) {
    if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
      func_8004EFE4((*(int *)0x80095B4Cu),0x15);
    }
    if (((*(u16 *)0x80095B52u) & 0x1000) == 0) {
      if (((*(u16 *)0x80095B52u) & 0x4000) == 0) {
        (*(u16 *)0x80095B64u) = 0x300;
        (*(u16 *)0x80095B66u) = 1;
      }
      else if ((*(char *)P((*(int *)0x80095B4Cu) + 0x2f) == '\0') &&
              (uVar5 = func_8001BF08(), (uVar5 & 0xffff) != 0)) {
        if (((int)(short)(*(u16 *)0x80095B52u) & 0xa000U) != 0) {
          if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
            sVar3 = *(short *)P((*(int *)0x80095B4Cu) + 6);
          }
          else {
            sVar3 = -*(short *)P((*(int *)0x80095B4Cu) + 6);
          }
          sVar3 = *(short *)P((*(int *)0x80095B58u) + 2) + sVar3;
          sVar6 = -0x3c;
          goto LAB_8001fc7c;
        }
      }
      else {
        psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
        piVar1 = ((int *)P(P(*(u32 *)0x80095B54u)));
        (*((int *)P(P(*(u32 *)0x80095B54u)))) = (*((int *)P(P(*(u32 *)0x80095B54u)))) - (int)*D_80095B5C;
        piVar1[2] = piVar1[2] - (int)psVar2[2];
        psVar2[2] = 0;
        *psVar2 = 0;
      }
    }
    else {
      uVar5 = func_8001BF08();
      if ((uVar5 & 0xffff) == 0) {
        (*(u16 *)0x80095B64u) = 0x301;
        (*(u16 *)0x80095B66u) = 1;
      }
      else if (((int)(short)(*(u16 *)0x80095B52u) & 0xa000U) != 0) {
        if (((*(u16 *)0x80095B52u) & 0x2000) == 0) {
          sVar3 = -*(short *)P((*(int *)0x80095B4Cu) + 6);
        }
        else {
          sVar3 = *(short *)P((*(int *)0x80095B4Cu) + 6);
        }
        sVar3 = *(short *)P((*(int *)0x80095B58u) + 2) + sVar3;
        sVar6 = 0x3c;
LAB_8001fc7c:
        iVar8 = (*(int *)0x80095B4Cu);
        *(short *)P((*(int *)0x80095B58u) + 2) = sVar3;
        func_80028E60(iVar8,sVar6,0);
      }
    }
  }
  iVar8 = (*(int *)0x80095B4Cu);
  if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0x10) == 0) {
    return;
  }
  if ((*(u16 *)0x800957CAu) != 0) {
    return;
  }
  ((short *)P(P(*(u32 *)0x80095B60u)))[4] = -2;
  iVar8 = *(int *)P(iVar8 + 0x58);
  sVar3 = *(short *)P(iVar8 + 100) + -1;
  if (0xc < *(short *)P(iVar8 + 100)) {
    sVar3 = 0xc;
  }
  iVar7 = 7;
  if (6 < sVar3) {
    do {
      iVar4 = iVar7 << 0x10;
      iVar7 = iVar7 + 1;
      iVar4 = *(int *)P((iVar4 >> 0xe) + *(int *)P(iVar8 + 0x68));
      *(u16 *)P(iVar4 + 0x5a) = *(u16 *)P(iVar4 + 0x5a) & 0xfffe;
    } while (iVar7 * 0x10000 >> 0x10 <= (int)sVar3);
  }
  *(u16 *)P(*((int *)P(*(u32 *)P(iVar8 + 0x68))) + 0x5a) =
       *(u16 *)P(*((int *)P(*(u32 *)P(iVar8 + 0x68))) + 0x5a) & 0xfffe;
  uVar5 = (int)(((*(u16 *)0x800957CAu) + 1) * 0x10000) >> 0x10;
  if (uVar5 < 0xc) {
                    /* WARNING: Switch is manually overridden */
    switch(uVar5) {
    case 0:
      func_8004ED58(((int *)P(*(u32 *)P((*(int *)0x80095B4Cu) + 0x38))),0xc);
      return;
    case 1:
      (*(u16 *)0x80095B64u) = 0x400;
      break;
    case 2:
      (*(u16 *)0x80095B64u) = 0xe00;
      break;
    case 3:
      (*(u16 *)0x80095B64u) = 0xf00;
      break;
    case 4:
      goto override_jmp_8001ff18_case_4;
    case 5:
      (*(u16 *)0x80095B64u) = 0xf02;
      break;
    case 6:
      (*(u16 *)0x80095B64u) = 0xf02;
      break;
    case 7:
      (*(u16 *)0x80095B64u) = 0xf03;
    }
    (*(u16 *)0x80095B66u) = 1;
  }
  else {
override_jmp_8001ff18_case_4:
    func_800469F4((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x800957CAu));
  }
  return;
}

/* PS1 0x8001FFA4 */
/*CHECK 11 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8001FFA4(void)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short *psVar1;
  short *psVar2;
  int bVar3;
  short sVar4;
  u16 uVar5;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  int iVar6;
  s32 lVar7;
  int *piVar8;
  u16 uVar9;
  int iVar10;
  int iVar11;
  sVar4 = (*((short *)P(P(*(u32 *)0x80095B60u))));
  if (sVar4 == 0x401) {
    if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((short *)P(P(*(u32 *)0x80095B60u)))[2] == 1)) {
      piVar8 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68) + 0x38))),0,0,0));
      ((short *)P(P(*(u32 *)0x80095B60u)))[2] = -1;
      iVar11 = func_80036550(piVar8,((int *)0x80088034u));
      ((short *)P(P(*(u32 *)0x80095B60u)))[1] = (short)iVar11;
    }
    psVar2 = ((short *)P(P(*(u32 *)0x80095B60u)));
    if (((short *)P(P(*(u32 *)0x80095B60u)))[2] != -1) {
      return;
    }
    sVar4 = ((short *)P(P(*(u32 *)0x80095B60u)))[1];
    ((short *)P(P(*(u32 *)0x80095B60u)))[1] = sVar4 - 1U;
    iVar11 = (*(int *)0x80095B4Cu);
    if (-1 < (int)((u32)(u16)(sVar4 - 1U) << 0x10)) {
      return;
    }
    (*(u16 *)0x80095B64u) = 0x402;
    psVar2[4] = -2;
    (*(short *)0x80095B66u) = 1;
    if ((*(u16 *)P(iVar11 + 0x28) & 4) != 0) {
      func_8004EFE4(iVar11,0x15);
    }
    func_8004EFE4((*(int *)0x80095B4Cu),0x18);
    return;
  }
  if (0x401 < sVar4) {
    if (sVar4 != 0x402) {
      return;
    }
    func_80030D0C(0xf);
    FRAME(int, 0) = (*(int *)0x80088034u) - (*((int *)P(P(*(u32 *)0x80095B54u))));
    FRAME(int, 4) = (*(int *)0x80088038u) - ((int *)P(P(*(u32 *)0x80095B54u)))[1];
    FRAME(int, 8) = (*(int *)0x8008803Cu) - ((int *)P(P(*(u32 *)0x80095B54u)))[2];
    lVar7 = SquareRoot0(FRAME(int, 0) * FRAME(int, 0) + FRAME(int, 8) * FRAME(int, 8));
    iVar11 = func_80029060(FRAME(int, 0),FRAME(int, 8),(int)*(short *)P((*(int *)0x80095B58u) + 2));
    *(short *)P(*((int *)P(*(u32 *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68))) + 0x52) = (short)iVar11;
    lVar7 = ratan2(lVar7,-FRAME(int, 4));
    iVar11 = (*(int *)0x80095B4Cu);
    *(short *)P(*((int *)P(*(u32 *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68))) + 0x50) = (short)lVar7;
    Coord_ApplyRotation((u32 *)P(*((u32 *)P(*(u32 *)P(*(int *)P(iVar11 + 0x58) + 0x68)))));
    iVar11 = FRAME(int, 0);
    if (FRAME(int, 0) < 0) {
      iVar11 = -FRAME(int, 0);
    }
    if (iVar11 < 400) {
      iVar11 = FRAME(int, 4);
      if (FRAME(int, 4) < 0) {
        iVar11 = -FRAME(int, 4);
      }
      if (iVar11 < 400) {
        iVar11 = FRAME(int, 8);
        if (FRAME(int, 8) < 0) {
          iVar11 = -FRAME(int, 8);
        }
        if (iVar11 < 400) {
          *(u16 *)P((*(int *)0x80095B4Cu) + 4) = *(u16 *)P((*(int *)0x80095B4Cu) + 4) | 0x400;
        }
      }
    }
    psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    iVar10 = (*(int *)0x80095B58u);
    iVar11 = (*(int *)0x80095B4Cu);
    if (((int)*(short *)P((*(int *)0x80095B4Cu) + 4) & 0xce00U) == 0) {
      iVar10 = FRAME(int, 0);
      if (FRAME(int, 0) < 0) {
        iVar10 = -FRAME(int, 0);
      }
      if (400 < iVar10) goto LAB_80020700;
      iVar10 = FRAME(int, 4);
      if (FRAME(int, 4) < 0) {
        iVar10 = -FRAME(int, 4);
      }
      if (400 < iVar10) goto LAB_80020700;
      iVar10 = FRAME(int, 8);
      if (FRAME(int, 8) < 0) {
        iVar10 = -FRAME(int, 8);
      }
      while (400 < iVar10) {
LAB_80020700:
        do {
          do {
            FRAME(int, 0) = FRAME(int, 0) >> 1;
            FRAME(int, 4) = FRAME(int, 4) >> 1;
            FRAME(int, 8) = FRAME(int, 8) >> 1;
            iVar10 = FRAME(int, 0);
            if (FRAME(int, 0) < 0) {
              iVar10 = -FRAME(int, 0);
            }
          } while (400 < iVar10);
          iVar10 = FRAME(int, 4);
          if (FRAME(int, 4) < 0) {
            iVar10 = -FRAME(int, 4);
          }
        } while (400 < iVar10);
        iVar10 = FRAME(int, 8);
        if (FRAME(int, 8) < 0) {
          iVar10 = -FRAME(int, 8);
        }
      }
      (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = (short)FRAME(int, 0);
      psVar2[1] = (short)FRAME(int, 4);
      psVar2[2] = (short)FRAME(int, 8);
      piVar8 = (int *)P(func_800178D8(((GsCOORDINATE2 *)P(*(u32 *)P(*(int *)P(*(int *)P(iVar11 + 0x58) + 0x68) + 0x38))),0,0,0));
      func_80036928(piVar8,((int *)0x80088034u),(int *)P(0x0),0x1000);
      return;
    }
    sVar4 = *(short *)P((*(int *)0x80095B58u) + 2);
    uVar5 = sVar4 + *(short *)P(*((int *)P(*(u32 *)P(*(int *)P((*(int *)0x80095B4Cu) + 0x58) + 0x68))) + 0x52);
    uVar9 = uVar5 & 0xc00;
    *(u16 *)P((*(int *)0x80095B58u) + 2) = uVar5;
    if ((uVar5 & 0x200) != 0) {
      uVar9 = uVar9 + 0x400;
    }
    *(u16 *)P(iVar10 + 2) = uVar9;
    psVar2 = ((short *)P(P(*(u32 *)0x80095B60u)));
    iVar10 = *((int *)P(*(u32 *)P(*(int *)P(iVar11 + 0x58) + 0x68)));
    (*(u16 *)0x80095B64u) = 0x803;
    (*(short *)0x80095B66u) = 0;
    *(u16 *)P(iVar10 + 0x52) = *(short *)P(iVar10 + 0x52) + (sVar4 - uVar9);
    bVar3 = (*(short *)0x800953B8u) != 0;
    psVar2[4] = 0x7fff;
    if (bVar3) {
      iVar6 = 0;
      iVar10 = 0;
      do {
        iVar6 = iVar6 + 1;
        if (*(int *)P((int)((u32 *)0x800C0900u) + (iVar10 >> 0xd)) == iVar11) goto LAB_8002062c;
        iVar10 = iVar6 * 0x10000;
      } while (iVar6 * 0x10000 >> 0x10 < 5);
    }
    func_80026A3C((*(int *)0x80095B4Cu),(int)(short)(*(u16 *)0x80095B64u),(*(short *)0x80095B66u));
    (*(short *)0x80095B66u) = -1;
LAB_8002062c:
    iVar11 = (*(int *)0x80095B4Cu);
    ((short *)P(P(*(u32 *)0x80095B60u)))[1] = ((short *)P(P(*(u32 *)0x80095B60u)))[1] >> 1;
    psVar2 = ((short *)P(P(*(u32 *)0x80095B5Cu)));
    if (*(char *)P(iVar11 + 0x2c) == '\x0f') {
      psVar1 = ((short *)P(P(*(u32 *)0x80095B5Cu))) + 2;
      (*((short *)P(P(*(u32 *)0x80095B5Cu)))) = (*((short *)P(P(*(u32 *)0x80095B5Cu)))) >> 1;
      psVar2[2] = *psVar1 >> 1;
    }
    else {
      ((short *)P(P(*(u32 *)0x80095B5Cu)))[2] = 0;
      *psVar2 = 0;
    }
    ((short *)P(P(*(u32 *)0x80095B5Cu)))[1] = 0;
    return;
  }
  if (sVar4 != 0x400) {
    return;
  }
  if ((((short *)P(P(*(u32 *)0x80095B60u)))[1] == 0) && (((short *)P(P(*(u32 *)0x80095B60u)))[2] != 0)) {
    ((short *)P(P(*(u32 *)0x80095B60u)))[2] = -1;
  }
  if (((short *)P(P(*(u32 *)0x80095B60u)))[1] == 1) {
    FRAME(int, 16) = 0;
    FRAME(int, 20) = (*(int *)0x80095B4Cu);
    FRAME(int, 24) = (*((int *)P(P(*(u32 *)0x80095B54u))));
    FRAME(int, 28) = (((int *)P(P(*(u32 *)0x80095B54u)))[1] - (int)*(short *)P((*(int *)0x80095B4Cu) + 0xe)) + 300;
    FRAME(int, 32) = ((int *)P(P(*(u32 *)0x80095B54u)))[2];
    FRAME(int, 40) = FRAME(int, 24);
    FRAME(int, 44) = FRAME(int, 28);
    FRAME(int, 48) = FRAME(int, 32);
    func_80047EFC(&FRAME(int, 16));
    func_8004EFE4((*(int *)0x80095B4Cu),0x1e);
    goto LAB_800201f4;
  }
  bVar3 = func_80049768(1,(*(int *)0x80095B4Cu));
  if (CONCAT31(extraout_var,bVar3) == 0) {
    (*(short *)0x80095B66u) = 1;
    (*(u16 *)0x80095B64u) = 0x401;
    if (((*(int *)0x80088034u) - (*((int *)P(P(*(u32 *)0x80095B54u)))) != 0) || ((*(int *)0x8008803Cu) - ((int *)P(P(*(u32 *)0x80095B54u)))[2] != 0)) {
      iVar10 = func_80029060((*(int *)0x80088034u) - (*((int *)P(P(*(u32 *)0x80095B54u)))),(*(int *)0x8008803Cu) - ((int *)P(P(*(u32 *)0x80095B54u)))[2],
                            (int)*(short *)P((*(int *)0x80095B58u) + 2));
      iVar11 = (*(int *)0x80095B4Cu);
      *(short *)P((*(int *)0x80095B58u) + 2) = *(short *)P((*(int *)0x80095B58u) + 2) + (short)iVar10;
      func_8004EFE4(iVar11,0x1f);
      goto LAB_800201f4;
    }
    if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
      func_80030D0C(0);
    }
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) {
LAB_800201ec:
      (*(u16 *)0x80095B64u) = 0;
    }
    else {
      (*(u16 *)0x80095B64u) = 0x501;
    }
  }
  else {
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 0x14) & 0xe0) == 0) goto LAB_800201f4;
    func_80049768(0,(*(int *)0x80095B4Cu));
    if ((*(int *)0x80095B4Cu) == (*(int *)0x8009590Cu)) {
      func_80030D0C(0);
    }
    if ((*(u16 *)P((*(int *)0x80095B4Cu) + 4) & 0x40) == 0) goto LAB_800201ec;
    (*(u16 *)0x80095B64u) = 0x501;
  }
  (*(short *)0x80095B66u) = 1;
LAB_800201f4:
  if (((*(u16 *)P((*(int *)0x80095B4Cu) + 0x28) & 4) != 0) &&
     ((int)((u32)(*(u16 *)0x80095B64u) << 0x10) >> 0x18 != 4)) {
    iVar11 = *(int *)P((*(int *)0x80095B4Cu) + 0x58);
    sVar4 = *(short *)P(iVar11 + 100) + -1;
    if (0xc < *(short *)P(iVar11 + 100)) {
      sVar4 = 0xc;
    }
    iVar10 = 7;
    if (6 < sVar4) {
      do {
        iVar6 = iVar10 << 0x10;
        iVar10 = iVar10 + 1;
        iVar6 = *(int *)P((iVar6 >> 0xe) + *(int *)P(iVar11 + 0x68));
        *(u16 *)P(iVar6 + 0x5a) = *(u16 *)P(iVar6 + 0x5a) | 1;
      } while (iVar10 * 0x10000 >> 0x10 <= (int)sVar4);
    }
    *(u16 *)P(*((int *)P(*(u32 *)P(iVar11 + 0x68))) + 0x5a) =
         *(u16 *)P(*((int *)P(*(u32 *)P(iVar11 + 0x68))) + 0x5a) | 1;
    (*(u16 *)0x80095B64u) = 0x300;
    (*(short *)0x80095B66u) = 1;
    ((short *)P(P(*(u32 *)0x80095B60u)))[4] = 0x7fff;
  }
  return;
}

