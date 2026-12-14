/* MAIN.EXE 0x8002E000-0x80030000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8002E078 */
int func_8002E078(void)
{
  int iVar1;
  u32 uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  u32 uVar6;
  uVar6 = 0;
  if (*(short *)P((*(int *)0x8009567Cu) + 2) != 7) {
    if (*(short *)P((*(int *)0x8009567Cu) + 2) == 9) {
      return 0;
    }
    if (*((short *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))) == 0x500) {
      iVar1 = rand();
      iVar4 = (*(short *)0x80095678u) + 1;
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar1 == -0x80000000)) {
        trap(0x1800);
      }
      return (u32)(iVar1 % iVar4 != 0) << 0xe;
    }
    if (*(char *)P((*(int *)0x8009567Cu) + 0x88) == '\0') {
      uVar6 = func_8002B384(3000);
      if (((uVar6 & 0xffff) == 0) || (((*(u16 *)0x8009568Cu) & 0x4000) != 0)) {
        *(u8 *)P((*(int *)0x8009567Cu) + 0x88) = 1;
      }
      iVar3 = uVar6 << 0x10;
      if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) != 0) goto LAB_8002e50c;
      iVar1 = rand();
      iVar3 = uVar6 << 0x10;
      if (iVar1 != (iVar1 / 5) * 5) goto LAB_8002e50c;
      uVar6 = 0x1040;
    }
    else if (((((short *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))))[1] & 0xfU) == 0) {
      if (5000 < (*(int *)0x80095680u)) {
        *(u8 *)P((*(int *)0x8009567Cu) + 0x88) = 0;
        iVar1 = (*(int *)0x8009567Cu);
        *(u32 *)P((*(int *)0x8009567Cu) + 0x84) = 0;
        *(u32 *)P(iVar1 + 0x80) = 0;
        func_8002D3B4();
        return 0;
      }
      if (((*(u16 *)0x8009568Cu) & 0x400) != 0) {
        *(u8 *)P((*(int *)0x8009567Cu) + 0x88) = 0;
      }
      if ((*(short *)0x80095684u) < 0x12d) {
        if ((*(short *)0x80095684u) < -300) {
          uVar6 = 0xffff8000;
        }
      }
      else {
        uVar6 = 0x2000;
      }
      if ((*(int *)0x80095680u) - 0xbb9U < 999) {
        iVar1 = rand();
        iVar4 = (*(short *)0x80095678u) + 1;
        if (iVar4 == 0) {
          trap(0x1c00);
        }
        if ((iVar4 == -1) && (iVar1 == -0x80000000)) {
          trap(0x1800);
        }
        if (iVar1 % iVar4 == 0) {
          (*(int *)0x8009566Cu) = (*(int *)0x80095358u) + (*(short *)0x80095678u) * 10;
          return (int)(short)((u16)uVar6 | 0x80);
        }
      }
      iVar4 = (int)(*(short *)0x80095684u);
      iVar1 = iVar4;
      if (iVar4 < 0) {
        iVar1 = -iVar4;
      }
      if ((iVar1 < 0x3e9) && (2999 < (*(int *)0x80095680u))) {
        iVar3 = uVar6 << 0x10;
        if ((*(int *)0x80095680u) < 0xfa1) goto LAB_8002e50c;
        if (iVar1 < 0x32) {
          sVar5 = 0x21;
code_r0x8002e4e4:
          iVar1 = (*(int *)0x8009567Cu) + 0x10;
        }
        else {
          if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) != 0) {
            uVar6 = uVar6 | 0x1000;
            goto LAB_8002e508;
          }
          if (iVar4 < 0x33) {
            iVar1 = (*(int *)0x8009567Cu) + 0x10;
            if (-0x33 < iVar4) {
              uVar2 = rand();
              if ((uVar2 & 1) == 0) {
                func_8002D3B4();
              }
              else {
                uVar6 = rand();
                sVar5 = 1;
                if ((uVar6 & 1) != 0) goto code_r0x8002e4e4;
                uVar6 = 0xc0;
              }
              goto LAB_8002e508;
            }
            sVar5 = 3;
          }
          else {
            iVar1 = (*(int *)0x8009567Cu) + 0x10;
            sVar5 = 4;
          }
        }
        uVar6 = func_8001A668(iVar1,sVar5);
      }
      else if ((*(int *)0x80095680u) < 1000) {
        uVar6 = rand();
        iVar3 = 0xa00000;
        if ((uVar6 & 1) == 0) goto LAB_8002e50c;
        uVar6 = 0x4040;
      }
      else {
        uVar6 = rand();
        iVar3 = 0x20800000;
        if ((uVar6 & 1) == 0) goto LAB_8002e50c;
        uVar6 = 0xffff8080;
      }
    }
    else {
      iVar3 = (u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x10) << 0x10;
      if (2999 < (*(int *)0x80095680u)) goto LAB_8002e50c;
      iVar1 = (int)(*(short *)0x80095684u);
      if (iVar1 < 0) {
        iVar1 = -iVar1;
      }
      if (iVar1 < 500) {
        uVar6 = 0x4000;
      }
      else {
        iVar3 = (u32)*(u16 *)P((*(int *)0x8009567Cu) + 0x10) << 0x10;
        if (iVar1 < 0x5dd) goto LAB_8002e50c;
        uVar6 = 0x1000;
      }
    }
LAB_8002e508:
    iVar3 = uVar6 << 0x10;
    goto LAB_8002e50c;
  }
  uVar6 = 0;
  if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) ==
      *(short *)P(((u8 *)0x80087328u) + *(short *)P((*(int *)0x8009567Cu) + 0x8c) * 0x10)) {
    if ((*(int *)0x80095680u) < 3000) {
      iVar1 = (int)(*(short *)0x80095684u);
      if (iVar1 < 0) {
        iVar1 = -iVar1;
      }
      if (0x5db < iVar1) goto LAB_8002e0f8;
    }
    else {
LAB_8002e0f8:
      uVar2 = rand();
      uVar6 = 0;
      if ((uVar2 & 1) == 0) goto LAB_8002e140;
    }
    if ((*(short *)0x80095684u) < 0x12d) {
      uVar6 = 0x80;
      if (-0x12d < (*(short *)0x80095684u)) goto LAB_8002e140;
      uVar6 = 0xffff8000;
    }
    else {
      uVar6 = 0x2000;
    }
    uVar6 = uVar6 | 0x80;
  }
LAB_8002e140:
  iVar3 = uVar6 << 0x10;
LAB_8002e50c:
  return iVar3 >> 0x10;
}

/* PS1 0x8002E520 */
int func_8002E520(void)
{
  u16 uVar1;
  u32 uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  int iVar6;
  iVar6 = 0;
  if (*(short *)P((*(int *)0x8009567Cu) + 2) != 7) {
    if (*(short *)P((*(int *)0x8009567Cu) + 2) == 9) {
      return 0;
    }
    if (((*(int *)0x80095680u) < 20000) && ((*(short *)0x80095686u) != -2)) {
      (*(short *)0x80095686u) = 0;
    }
    if ((*(int *)0x80095680u) < 5000) {
      iVar6 = (int)(*(short *)0x80095684u);
      if (iVar6 < 0) {
        iVar6 = -iVar6;
      }
      if (iVar6 < 1000) {
        uVar2 = func_8002B1A4(0,0);
        uVar2 = uVar2 & 0xffffa000;
        if (2000 < (*(int *)0x80095680u) - 1000U) {
          uVar2 = uVar2 | 0x4000;
        }
        iVar3 = (int)(*(short *)0x80095684u);
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        iVar6 = uVar2 << 0x10;
        if ((199 < iVar3) || (iVar6 = uVar2 << 0x10, *((short *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))) != 0x501))
        goto LAB_8002e7f4;
        iVar6 = 0x80;
      }
      else {
        iVar6 = 0x1000;
      }
    }
    else {
      iVar3 = rand();
      iVar4 = (int)(*(short *)0x80095678u) << 2;
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar3 == -0x80000000)) {
        trap(0x1800);
      }
      if (iVar3 % iVar4 == 0) {
        iVar3 = (int)(*(short *)0x80095684u);
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        if ((iVar3 < 200) && (*((short *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))) == 0x501)) {
          iVar6 = 0x80;
        }
      }
      if ((*(int *)0x80095680u) < 0x3a99) {
        if ((*(short *)0x80095684u) < 0xc9) {
          if ((*(short *)0x80095684u) < 0x65) {
            if ((*(short *)0x80095684u) < -200) {
              iVar6 = -0x8000;
            }
            else {
              sVar5 = 3;
              if ((*(short *)0x80095684u) < -100) goto LAB_8002e7d8;
              func_8002D3B4();
            }
          }
          else {
            sVar5 = 4;
LAB_8002e7d8:
            iVar6 = func_8001A668((*(int *)0x8009567Cu) + 0x10,sVar5);
          }
        }
        else {
          iVar6 = 0x2000;
        }
      }
      else {
        iVar6 = func_8002B1A4(0,0);
      }
    }
    iVar6 = iVar6 << 0x10;
LAB_8002e7f4:
    if (iVar6 >> 0x10 == 0x80) {
      *(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2) =
           *(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x3c) + 2) + (*(short *)0x80095684u);
      return 0x80;
    }
    return iVar6 >> 0x10;
  }
  uVar1 = 0;
  if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) !=
      *(short *)P(((u8 *)0x80087328u) + *(short *)P((*(int *)0x8009567Cu) + 0x8c) * 0x10)) goto LAB_8002e5e8;
  if ((*(int *)0x80095680u) < 20000) {
    iVar6 = (int)(*(short *)0x80095684u);
    if (iVar6 < 0) {
      iVar6 = -iVar6;
    }
    if (499 < iVar6) goto LAB_8002e5a0;
  }
  else {
LAB_8002e5a0:
    uVar2 = rand();
    uVar1 = 0;
    if ((uVar2 & 1) == 0) goto LAB_8002e5e8;
  }
  if ((*(short *)0x80095684u) < 0x12d) {
    uVar1 = 0x80;
    if (-0x12d < (*(short *)0x80095684u)) goto LAB_8002e5e8;
    uVar1 = 0x8000;
  }
  else {
    uVar1 = 0x2000;
  }
  uVar1 = uVar1 | 0x80;
LAB_8002e5e8:
  return (int)(short)uVar1;
}

/* PS1 0x8002E838 */
int func_8002E838(void)
{
  u8 bVar1;
  int iVar2;
  u32 uVar3;
  if ((*(short *)P((*(int *)0x8009567Cu) + 2) == 7) || (*(short *)P((*(int *)0x8009567Cu) + 2) == 9)) {
    *(u8 *)P((*(int *)0x8009567Cu) + 0x88) = 0;
    return 0;
  }
  if ((*(int *)0x80095680u) < 2000) {
    iVar2 = (int)(*(short *)0x80095684u);
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (iVar2 < 200) {
      return 0x80;
    }
  }
  *(char *)P((*(int *)0x8009567Cu) + 0x88) = *(char *)P((*(int *)0x8009567Cu) + 0x88) + '\x01';
  uVar3 = func_8002B1A4(0,0);
  bVar1 = *(u8 *)P((*(int *)0x8009567Cu) + 0x88);
  if (bVar1 < 0x1e) {
    uVar3 = 0x1000;
  }
  else {
    if (bVar1 == 0x1e) {
      func_8004EFE4((*(int *)0x8009567Cu),0xc);
      iVar2 = uVar3 << 0x10;
      goto LAB_8002e908;
    }
    iVar2 = uVar3 << 0x10;
    if (0x59 < bVar1) goto LAB_8002e908;
    uVar3 = uVar3 & 0xa000;
  }
  iVar2 = uVar3 << 0x10;
LAB_8002e908:
  return iVar2 >> 0x10;
}

/* PS1 0x8002E91C */
int func_8002E91C(void)
{
  u16 uVar1;
  u16 *puVar2;
  int iVar3;
  u16 uVar4;
  puVar2 = ((u16 *)P(P(*(u32 *)0x8009567Cu)));
  uVar4 = (*(u16 *)0x8009568Cu) & 0xffec;
  uVar1 = (*((u16 *)P(P(*(u32 *)0x8009567Cu))));
  puVar2[0x42] = 0;
  puVar2[0x43] = 0;
  puVar2[0x40] = 0;
  puVar2[0x41] = 0;
  if ((uVar1 & 0xf0) == 0x80) {
    if ((((u32)((*(u16 *)0x80095686u) - 1) < 2) &&
        ((*(u16 *)0x8009568Cu) = uVar4 | 2, *(short *)P(*(int *)P(puVar2 + 0x2e) + 2) == 0)) &&
       (iVar3 = rand(), iVar3 == (iVar3 / 0x3c) * 0x3c)) {
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x8009567Cu))),0xd);
    }
  }
  else {
    if ((*(int *)0x80095670u) == 0) {
      if PSX_CALL(int, (), ((puVar2 + 0x36))) {
        iVar3 = func_8002B1A4(0,0);
        iVar3 = (int)(short)((u16)iVar3 & 0xa000);
        if (iVar3 != 0) {
          return iVar3;
        }
      }
      if ((*(u16 *)0x80095686u) == 1) {
        (*(u16 *)0x8009568Cu) = uVar4 | 2;
        return 0;
      }
      if (1 < (short)(*(u16 *)0x80095686u)) {
        if ((*(u16 *)0x80095686u) == 2) {
          (*(u16 *)0x8009568Cu) = uVar4 | 1;
          func_80026A3C((int)((u16 *)P(P(*(u32 *)0x8009567Cu))),0x80f,1);
          return 0;
        }
        return 0;
      }
      if (-1 < (short)(*(u16 *)0x80095686u)) {
        return 0;
      }
      if ((short)(*(u16 *)0x80095686u) < -2) {
        return 0;
      }
      (*(u16 *)0x8009568Cu) = uVar4;
      func_80026A3C((int)((u16 *)P(P(*(u32 *)0x8009567Cu))),0x80f,1);
      func_8004EFE4((int)((u16 *)P(P(*(u32 *)0x8009567Cu))),0xe);
      return 0;
    }
    if ((*(u16 *)0x80095686u) == 1) {
      (*(u16 *)0x8009568Cu) = uVar4 | 2;
    }
  }
  iVar3 = func_8002B1A4(0,0);
  return (int)(short)((u16)iVar3 & 0xa000);
}

/* PS1 0x8002EAF0 */
int func_8002EAF0(void)
{
  int iVar1;
  s32 lVar2;
  int iVar3;
  int iVar4;
  if ((*(short *)0x80095686u) == 1) {
    (*(u16 *)0x8009568Cu) = (*(u16 *)0x8009568Cu) & 0xfffc | 2;
    return 0;
  }
  if ((*(int *)P((*(int *)0x8009567Cu) + 0x80) == 0) && (*(int *)P((*(int *)0x8009567Cu) + 0x84) == 0)) {
    if (0x5a < *(u8 *)P((*(int *)0x8009567Cu) + 0x8a)) {
      iVar1 = func_8002E91C();
      iVar1 = iVar1 << 0x10;
      goto LAB_8002ec58;
    }
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) + 1;
    if ((int)*(short *)P((*(int *)0x8009567Cu) + 6) < (int)(*(short *)0x80095684u)) {
      iVar3 = 0x2000;
    }
    else {
      iVar1 = 0;
      if (-(int)*(short *)P((*(int *)0x8009567Cu) + 6) <= (int)(*(short *)0x80095684u)) goto LAB_8002ec58;
      iVar3 = -0x8000;
    }
  }
  else {
    *(char *)P((*(int *)0x8009567Cu) + 0x8b) = *(char *)P((*(int *)0x8009567Cu) + 0x8b) + '\x01';
    iVar1 = *(int *)P((*(int *)0x8009567Cu) + 0x80) - *((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar4 = *(int *)P((*(int *)0x8009567Cu) + 0x84) - (((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38))))[2];
    iVar3 = func_8002B1A4(iVar1,iVar4);
    lVar2 = SquareRoot0(iVar1 * iVar1 + iVar4 * iVar4);
    iVar4 = (*(int *)0x8009567Cu);
    if ((999 < lVar2) && (iVar1 = iVar3 << 0x10, *(char *)P((*(int *)0x8009567Cu) + 0x8b) != '\0'))
    goto LAB_8002ec58;
    *(u32 *)P((*(int *)0x8009567Cu) + 0x84) = 0;
    *(u32 *)P(iVar4 + 0x80) = 0;
    *(u8 *)P(iVar4 + 0x8a) = 0;
  }
  iVar1 = iVar3 << 0x10;
LAB_8002ec58:
  return iVar1 >> 0x10;
}

/* PS1 0x8002EC70 */
int func_8002EC70(void)
{
  int iVar1;
  s32 lVar2;
  int iVar3;
  int iVar4;
  if ((*(short *)0x80095686u) == 1) {
    (*(u16 *)0x8009568Cu) = (*(u16 *)0x8009568Cu) & 0xfffc | 2;
    return 0;
  }
  if ((*(int *)P((*(int *)0x8009567Cu) + 0x80) == 0) && (*(int *)P((*(int *)0x8009567Cu) + 0x84) == 0)) {
    if (0x5a < *(u8 *)P((*(int *)0x8009567Cu) + 0x8a)) {
      iVar1 = func_8002E91C();
      iVar1 = iVar1 << 0x10;
      goto LAB_8002edec;
    }
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) + 1;
    iVar3 = 0x1000;
    if (*(u8 *)P((*(int *)0x8009567Cu) + 0x8a) < 0x1e) {
      if ((int)*(short *)P((*(int *)0x8009567Cu) + 6) < (int)(*(short *)0x80095684u)) {
        iVar3 = 0x3000;
      }
      else {
        iVar1 = 0x10000000;
        if (-(int)*(short *)P((*(int *)0x8009567Cu) + 6) <= (int)(*(short *)0x80095684u)) goto LAB_8002edec;
        iVar3 = -0x7000;
      }
    }
  }
  else {
    *(char *)P((*(int *)0x8009567Cu) + 0x8b) = *(char *)P((*(int *)0x8009567Cu) + 0x8b) + '\x01';
    iVar1 = *(int *)P((*(int *)0x8009567Cu) + 0x80) - *((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38)));
    iVar4 = *(int *)P((*(int *)0x8009567Cu) + 0x84) - (((int *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x38))))[2];
    iVar3 = func_8002B1A4(iVar1,iVar4);
    lVar2 = SquareRoot0(iVar1 * iVar1 + iVar4 * iVar4);
    iVar4 = (*(int *)0x8009567Cu);
    if ((999 < lVar2) && (iVar1 = iVar3 << 0x10, *(char *)P((*(int *)0x8009567Cu) + 0x8b) != '\0'))
    goto LAB_8002edec;
    *(u32 *)P((*(int *)0x8009567Cu) + 0x84) = 0;
    *(u32 *)P(iVar4 + 0x80) = 0;
    *(u8 *)P(iVar4 + 0x8a) = 0;
  }
  iVar1 = iVar3 << 0x10;
LAB_8002edec:
  return iVar1 >> 0x10;
}

/* PS1 0x8002EE04 */
void func_8002EE04(int param_1,u32 param_2)
{
  int iVar1;
  iVar1 = param_2 << 0x10;
  *(u32 *)P(param_1 + 0x60) = A((((u32 *)0x80087ED8u))[param_2 & 0xf]);
  *(u32 *)P(param_1 + 100) = *(u32 *)P((int)((u32 *)0x80087F00u) + (iVar1 >> 0x12 & 0x3cU))
  ;
  *(u32 *)P(param_1 + 0x68) =
       *(u32 *)P((int)((u32 *)0x80087F18u) + (iVar1 >> 0x16 & 0x3cU));
  iVar1 = iVar1 >> 0x10;
  *(u32 *)P(param_1 + 0x6c) = A((((u32 *)0x80087F40u))[(param_2 & 0xffff) >> 0xc]);
  if (((iVar1 == 0) || (iVar1 == 0x1111)) || (iVar1 == 0x2222)) {
    *(u16 *)P(param_1 + 4) = *(u16 *)P(param_1 + 4) & 0xfffb;
    return;
  }
  *(u16 *)P(param_1 + 4) = *(u16 *)P(param_1 + 4) | 4;
  return;
}

/* PS1 0x8002EEBC */
void func_8002EEBC(void)
{
  (*(u32 *)0x80095670u) = 600;
  if ((*(short *)0x80095678u) != 1) {
    (*(u32 *)0x80095670u) = 300;
  }
  return;
}

/* PS1 0x8002EEDC */
u32 func_8002EEDC(void)
{
  return 0;
}

/* PS1 0x8002EEE4 */
int func_8002EEE4(void)
{
  int iVar1;
  u32 uVar2;
  u32 uVar3;
  u16 uVar4;
  iVar1 = func_8001A774(0);
  uVar2 = func_8001A924((u16)iVar1);
  uVar4 = (u16)uVar2;
  uVar3 = uVar2 & 8;
  if (((uVar2 & 0x100) != 0) && (uVar3 = uVar2 & 8, ((*(u32 *)0x80095AC8u) & 1) != 0)) {
    uVar4 = 0;
    uVar3 = 0;
  }
  if (uVar3 != 0) {
    uVar4 = uVar4 & 0xfff7 | 0x20;
  }
  return (int)(short)uVar4;
}

/* PS1 0x8002EF50 */
int func_8002EF50(void)
{
  int iVar1;
  iVar1 = func_8001A774(1);
  return (int)(short)iVar1;
}

/* PS1 0x8002EF74 */
int func_8002EF74(void)
{
  u8 bVar1;
  int iVar2;
  short sVar3;
  sVar3 = 0;
  if ((*(u8 *)P((*(int *)0x8009567Cu) + 0x8a) & 0x7f) == 0) {
    sVar3 = -0x8000;
    if (*(char *)P((*(int *)0x8009567Cu) + 0x89) != '\0') {
      sVar3 = 0x2000;
    }
    bVar1 = *(u8 *)P((*(int *)0x8009567Cu) + 0x8b);
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = bVar1 + 1;
    if (10 < bVar1) {
      iVar2 = rand();
      *(u8 *)P((*(int *)0x8009567Cu) + 0x89) = (u8)iVar2 & 1;
      *(u8 *)P((*(int *)0x8009567Cu) + 0x8b) = 0;
      *(char *)P((*(int *)0x8009567Cu) + 0x8a) = *(char *)P((*(int *)0x8009567Cu) + 0x8a) + '\x01';
    }
  }
  else {
    *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) = *(u8 *)P((*(int *)0x8009567Cu) + 0x8a) + 1;
  }
  return (int)sVar3;
}

/* PS1 0x8002F024 */
int func_8002F024(void)
{
  int iVar1;
  u16 uVar2;
  uVar2 = 0;
  if (*((short *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))) == 0x100) {
    (*(u16 *)0x80095686u) = 0xffff;
  }
  else if ((((short *)P(*(u32 *)P((*(int *)0x8009567Cu) + 0x5c))))[1] == 0) {
    uVar2 = 0x1001;
  }
  if (((*(int *)0x80095670u) != 0) || (((int)(*(short *)0x8009568Cu) & 0x8000U) != 0)) {
    iVar1 = func_8002B1A4(0,0);
    uVar2 = (u16)iVar1 & 0xa000;
  }
  return (int)(short)uVar2;
}

/* PS1 0x8002F0B0 */
int func_8002F0B0(void)
{
  int iVar1;
  iVar1 = func_8002B1A4(0,0);
  return (int)(short)((u16)iVar1 & 0xa000);
}

/* PS1 0x8002F148 */
int func_8002F148(int param_1,short param_2)
{
  u32 uVar1;
  int iVar2;
  if (*(short *)P(*(int *)P((*(int *)0x8009567Cu) + 0x5c) + 2) !=
      *(short *)P(((u8 *)0x80087328u) + *(short *)P((*(int *)0x8009567Cu) + 0x8c) * 0x10)) {
    return 0;
  }
  if ((*(int *)0x80095680u) < param_1) {
    iVar2 = (int)(*(short *)0x80095684u);
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (param_2 <= iVar2) goto LAB_8002f1c4;
  }
  else {
LAB_8002f1c4:
    uVar1 = rand();
    iVar2 = 0;
    if ((uVar1 & 1) == 0) goto LAB_8002f208;
  }
  if ((*(short *)0x80095684u) < 0x12d) {
    uVar1 = 0x80;
    if ((*(short *)0x80095684u) < -300) {
      uVar1 = 0xffff8000;
      goto LAB_8002f200;
    }
  }
  else {
    uVar1 = 0x2000;
LAB_8002f200:
    uVar1 = uVar1 | 0x80;
  }
  iVar2 = uVar1 << 0x10;
LAB_8002f208:
  return iVar2 >> 0x10;
}

/* PS1 0x8002F3F0 */
s32 func_8002F3F0(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  s32 lVar5;
  u16 *puVar6;
  if (*(int *)P(param_1 + 0x30) == 0) {
    return 0;
  }
  iVar1 = rsin((int)*(short *)P(*(int *)P(param_1 + 0x3c) + 2));
  iVar1 = -iVar1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xf;
  }
  iVar2 = rcos((int)*(short *)P(*(int *)P(param_1 + 0x3c) + 2));
  iVar2 = -iVar2;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xf;
  }
  puVar6 = ((u16 *)P(*(u32 *)P(param_1 + 0x30)));
  iVar3 = (u32)puVar6[4] - (u32)puVar6[2];
  if (((int)(short)puVar6[6] & 0xc000U) == 0x4000) {
    iVar4 = ((int)((*((int *)P(*(u32 *)P(param_1 + 0x38))) / 10 - (u32)puVar6[2]) * 0x10000) >> 0x10) *
            (int)(short)puVar6[1];
LAB_8002f528:
    iVar3 = (iVar3 + 1) * 0x10000 >> 0x10;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    iVar3 = (int)(((u32)*puVar6 + iVar4 / iVar3) * 0x10000) >> 0x10;
  }
  else {
    if (((int)(short)puVar6[6] & 0xc000U) == 0x8000) {
      iVar4 = ((int)(((((int *)P(*(u32 *)P(param_1 + 0x38))))[2] / 10 - (u32)puVar6[3]) * 0x10000) >> 0x10) *
              (int)(short)puVar6[1];
      iVar3 = (u32)puVar6[5] - (u32)puVar6[3];
      goto LAB_8002f528;
    }
    iVar3 = (int)(short)*puVar6;
  }
  if (iVar3 * 10 == -0x80000000) {
    return 0;
  }
  puVar6 = ((u16 *)P(*(u32 *)P(param_1 + 0x30)));
  iVar4 = (u32)puVar6[4] - (u32)puVar6[2];
  if (((int)(short)puVar6[6] & 0xc000U) == 0x4000) {
    iVar1 = ((int)(((*((int *)P(*(u32 *)P(param_1 + 0x38))) + (iVar1 >> 4)) / 10 - (u32)puVar6[2]) * 0x10000)
            >> 0x10) * (int)(short)puVar6[1];
  }
  else {
    if (((int)(short)puVar6[6] & 0xc000U) != 0x8000) {
      iVar1 = (int)(short)*puVar6;
      goto LAB_8002f69c;
    }
    iVar1 = ((int)((((((int *)P(*(u32 *)P(param_1 + 0x38))))[2] + (iVar2 >> 4)) / 10 - (u32)puVar6[3]) *
                  0x10000) >> 0x10) * (int)(short)puVar6[1];
    iVar4 = (u32)puVar6[5] - (u32)puVar6[3];
  }
  iVar2 = (iVar4 + 1) * 0x10000 >> 0x10;
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  iVar1 = (int)(((u32)*puVar6 + iVar1 / iVar2) * 0x10000) >> 0x10;
LAB_8002f69c:
  if (iVar1 * 10 == -0x80000000) {
    return 0;
  }
  iVar1 = iVar1 * 10 + iVar3 * -10;
  if (iVar1 < -699) {
    return 0;
  }
  lVar5 = ratan2(iVar1,0x100);
  if (lVar5 < 0x156) {
    if (-0x156 < lVar5) {
      return lVar5;
    }
    lVar5 = -0x155;
  }
  else {
    lVar5 = 0x155;
  }
  return lVar5;
}

/* PS1 0x8002F708 */
void func_8002F708(int *param_1,int *param_2,int *param_3,short *param_4)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  short sVar7;
  short sVar8;
  iVar6 = *param_2 - *param_1;
  iVar4 = param_2[1];
  iVar1 = param_1[1];
  iVar5 = param_2[2];
  iVar2 = param_1[2];
  iVar3 = func_80038F98(iVar6,iVar4 - iVar1,iVar5 - iVar2);
  if (iVar3 == 0) {
    *param_3 = 0;
    param_3[1] = 0;
    param_3[2] = 0;
  }
  else {
    sVar8 = (short)(iVar4 - iVar1);
    sVar7 = (short)(iVar5 - iVar2);
    iVar1 = iVar6 * 0x10000 >> 0x10;
    iVar5 = iVar3 >> ((int)*param_4 & 0x1fU);
    iVar4 = iVar1 * param_4[3] + (int)sVar8 * (int)param_4[4] + (int)sVar7 * (int)param_4[5];
    iVar1 = func_80038F98(iVar1,(int)sVar8,(int)sVar7);
    iVar2 = func_80038F98((int)param_4[3],(int)param_4[4],(int)param_4[5]);
    iVar1 = iVar1 * iVar2;
    if (0x7fffe < iVar4) {
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0xfff;
      }
      iVar4 = iVar4 >> 0xc;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      iVar1 = iVar1 >> 0xc;
    }
    if (iVar1 == 0) {
      iVar2 = 0;
    }
    else {
      iVar2 = (iVar4 << 0xc) / iVar1;
      if (iVar1 == 0) {
        trap(0x1c00);
      }
      if ((iVar1 == -1) && (iVar4 << 0xc == -0x80000000)) {
        trap(0x1800);
      }
    }
    iVar1 = (int)param_4[2] * (iVar2 + 0x1000);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x1fff;
    }
    iVar1 = (iVar1 >> 0xd) + (int)param_4[1];
    if (iVar5 < iVar1) {
      iVar1 = iVar5;
    }
    param_4[2] = (short)iVar1;
    iVar2 = (short)iVar6 * iVar1;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    *param_3 = iVar2 / iVar3;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (sVar8 * iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    param_3[1] = (sVar8 * iVar1) / iVar3;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (sVar7 * iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    param_3[2] = (sVar7 * iVar1) / iVar3;
    param_4[3] = (short)iVar6;
    param_4[4] = sVar8;
    param_4[5] = sVar7;
  }
  return;
}

/* PS1 0x8002F9E4 */
/*CHECK 5 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8002F9E4(u32 param_1,int *param_2)
{
  u8 __frame[88] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  u8 bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  func_80038DB0(param_2,param_2 + 3,(s32 *)P(FRAME_ARR(u16, 2, 48)),(s32 *)P(FRAME_ARR(u16, 2, 52)));
  (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800004u)) + 0)) = 0;
  (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800000u)) + 0)) = FRAME_ARR(u16, 2, 48)[0];
  (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800000u)) + 2)) = FRAME_ARR(u16, 2, 52)[0];
  RotMatrixYXZ((SVECTOR *)P((u16 *)SPAD(0x1F800000u)),(MATRIX *)P((u16 *)SPAD(0x1F800040u)));
  SetRotMatrix((MATRIX *)P((u16 *)SPAD(0x1F800040u)));
  ApplyRotMatrix((SVECTOR *)P((u8 *)0x800956A4u),&FRAME(VECTOR, 0));
  ApplyRotMatrix((SVECTOR *)P((u8 *)0x800956ACu),&FRAME(VECTOR, 16));
  iVar1 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*param_2 + FRAME(VECTOR, 16).vx,param_2[1] + FRAME(VECTOR, 16).vy,
                       param_2[2] + FRAME(VECTOR, 16).vz,0);
  iVar2 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*param_2 + FRAME(VECTOR, 0).vx,param_2[1] + FRAME(VECTOR, 0).vy,
                       param_2[2] + FRAME(VECTOR, 0).vz,0);
  bVar3 = iVar2 <= param_2[1];
  if ((int)bVar3) {
    /* (*(u8 *)0x8007B94Cu)(...): debug text, arguments not recovered */
  }
  if (iVar1 <= param_2[1]) {
    bVar3 = bVar3 | 2;
    /* (*(u8 *)0x8007B94Cu)(...): debug text, arguments not recovered */
  }
  if (bVar3 != 0) {
    FRAME(VECTOR, 32).vx = 0;
    FRAME(VECTOR, 32).vy = 0;
    FRAME(VECTOR, 32).vz = 0;
    if (bVar3 == 1) {
      (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800000u)) + 0)) = 1000;
      (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800000u)) + 2)) = 0;
      (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800004u)) + 0)) = 0;
      ApplyRotMatrix((SVECTOR *)P((u16 *)SPAD(0x1F800000u)),&FRAME(VECTOR, 32));
    }
    if (bVar3 == 2) {
      (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800000u)) + 0)) = 0xfc18;
      (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800000u)) + 2)) = 0;
      (*(u16 *)P((u8 *)P((u16 *)SPAD(0x1F800004u)) + 0)) = 0;
      ApplyRotMatrix((SVECTOR *)P((u16 *)SPAD(0x1F800000u)),&FRAME(VECTOR, 32));
    }
    iVar8 = FRAME(VECTOR, 32).vx - (FRAME(VECTOR, 32).vx >> 0x1f);
    iVar7 = FRAME(VECTOR, 32).vx / 2;
    iVar6 = FRAME(VECTOR, 32).vy - (FRAME(VECTOR, 32).vy >> 0x1f);
    iVar5 = FRAME(VECTOR, 32).vy / 2;
    iVar4 = FRAME(VECTOR, 32).vz - (FRAME(VECTOR, 32).vz >> 0x1f);
    iVar2 = FRAME(VECTOR, 32).vz / 2;
    iVar1 = func_80019040(((short *)P(P(*(u32 *)0x8009538Cu))),*param_2 + FRAME(VECTOR, 32).vx + iVar7,
                         param_2[1] + FRAME(VECTOR, 32).vy + iVar5,param_2[2] + FRAME(VECTOR, 32).vz + iVar2,0);
    if (iVar1 <= param_2[1]) {
      FRAME(VECTOR, 32).vx = iVar7 - (iVar8 >> 0x1f) >> 1;
      FRAME(VECTOR, 32).vy = iVar5 - (iVar6 >> 0x1f) >> 1;
      FRAME(VECTOR, 32).vz = iVar2 - (iVar4 >> 0x1f) >> 1;
      /* (*(u8 *)0x8007B94Cu)(...): debug text, arguments not recovered */
    }
    *param_2 = *param_2 + FRAME(VECTOR, 32).vx;
    param_2[1] = param_2[1] + FRAME(VECTOR, 32).vy;
    param_2[2] = param_2[2] + FRAME(VECTOR, 32).vz;
  }
  return;
}

/* PS1 0x8002FC98 */
/*CHECK 4 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8002FC98(int *param_1,int param_2)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  u32 uVar2;
  int iVar3;
  func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),FRAME_ARR(int, 3, 0),param_1,param_2,0);
  if (FRAME_ARR(int, 3, 0)[0] == -0x80000000) {
    return;
  }
  if (FRAME(u8, 12) == 0) {
    return;
  }
  func_800194D0(((short *)P(P(*(u32 *)0x8009538Cu))),FRAME_ARR(int, 3, 24),param_1,param_2 / 2,0);
  uVar2 = (u32)FRAME(u8, 36);
  if (uVar2 == 0) {
    uVar2 = (u32)FRAME(u8, 12);
    param_2 = param_2 / 2;
  }
  sVar1 = *(short *)P(((u8 *)0x800848DAu) + uVar2 * 4);
  if (*(short *)P(((u8 *)0x800848D8u) + uVar2 * 4) < 1) {
    if (-1 < *(short *)P(((u8 *)0x800848D8u) + uVar2 * 4)) goto LAB_8002fd78;
    iVar3 = *param_1 - param_2;
  }
  else {
    iVar3 = *param_1 + param_2;
  }
  *param_1 = iVar3;
LAB_8002fd78:
  if (sVar1 < 1) {
    if (-1 < sVar1) {
      return;
    }
    iVar3 = param_1[2] - param_2;
  }
  else {
    iVar3 = param_1[2] + param_2;
  }
  param_1[2] = iVar3;
  return;
}

/* PS1 0x8002FDC0 */
/*CHECK 8 unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw */
void func_8002FDC0(u16 param_1)
{
  u8 *puVar1;
  u8 *puVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  short *psVar7;
  int iVar8;
  (*(u16 *)0x80095B78u) = param_1 & (param_1 ^ (*(u16 *)0x80095B7Au));
  if ((((*(u16 *)0x80095B78u) & 4) != 0) && ((*(short *)0x800956D4u) = (*(short *)0x800956D4u) + 1, 3 < (*(short *)0x800956D4u))) {
    (*(short *)0x800956D4u) = 0;
  }
  psVar7 = (short *)P((((u32 *)0x800BC550u))[(*(short *)0x800956D4u)]);
  (*(u16 *)0x80095B7Au) = param_1;
  if ((param_1 & 0x1000) != 0) {
    psVar7[2] = psVar7[2] + -0x32;
  }
  if (((*(u16 *)0x80095B7Au) & 0x4000) != 0) {
    psVar7[2] = psVar7[2] + 0x32;
  }
  if (((*(u16 *)0x80095B7Au) & 0x10) != 0) {
    psVar7[1] = psVar7[1] + -0x32;
  }
  if (((*(u16 *)0x80095B7Au) & 0x40) != 0) {
    psVar7[1] = psVar7[1] + 0x32;
  }
  if (((*(u16 *)0x80095B7Au) & 0x80) != 0) {
    *psVar7 = *psVar7 + -0x32;
  }
  if (((*(u16 *)0x80095B7Au) & 0x20) != 0) {
    *psVar7 = *psVar7 + 0x32;
  }
  puVar2 = ((u8 *)P(P(*(u32 *)0x800956C0u)));
  uVar6 = (*(u32 *)0x80011B60u);
  uVar5 = (*(u32 *)0x80011B5Cu);
  uVar4 = (*(u32 *)0x80011B58u);
  iVar8 = 0;
  if (((*(u16 *)0x80095B7Au) & 3) == 3) {
    psx_usw((void *)P(((u8 *)P(P(*(u32 *)0x800956C0u)))), (*(u32 *)0x80011B58u));
    uVar3 = (u32)puVar2 & 3;
    *(u32 *)P(puVar2 + -uVar3) =
         *(u32 *)P(puVar2 + -uVar3) & 0xffffffffU >> ((((4 - uVar3) * 8)) & 31) | uVar4 << uVar3 * 8;
    psx_usw((void *)P(puVar2 + 4), uVar5);
    puVar1 = puVar2 + 4;
    uVar4 = (u32)puVar1 & 3;
    *(u32 *)P(puVar1 + -uVar4) =
         *(u32 *)P(puVar1 + -uVar4) & 0xffffffffU >> ((((4 - uVar4) * 8)) & 31) | uVar5 << uVar4 * 8;
    psx_usw((void *)P(puVar2 + 8), uVar6);
    puVar1 = puVar2 + 8;
    uVar4 = (u32)puVar1 & 3;
    *(u32 *)P(puVar1 + -uVar4) =
         *(u32 *)P(puVar1 + -uVar4) & 0xffffffffU >> ((((4 - uVar4) * 8)) & 31) | uVar6 << uVar4 * 8;
    uVar3 = (*(u32 *)0x80011B6Cu);
    uVar6 = (*(u32 *)0x80011B68u);
    uVar5 = (*(u32 *)0x80011B64u);
    psx_usw((void *)P(puVar2 + 12), (*(u32 *)0x80011B64u));
    puVar1 = puVar2 + 0xc;
    uVar4 = (u32)puVar1 & 3;
    *(u32 *)P(puVar1 + -uVar4) =
         *(u32 *)P(puVar1 + -uVar4) & 0xffffffffU >> ((((4 - uVar4) * 8)) & 31) | uVar5 << uVar4 * 8;
    psx_usw((void *)P(puVar2 + 16), uVar6);
    puVar1 = puVar2 + 0x10;
    uVar4 = (u32)puVar1 & 3;
    *(u32 *)P(puVar1 + -uVar4) =
         *(u32 *)P(puVar1 + -uVar4) & 0xffffffffU >> ((((4 - uVar4) * 8)) & 31) | uVar6 << uVar4 * 8;
    psx_usw((void *)P(puVar2 + 20), uVar3);
    puVar1 = puVar2 + 0x14;
    uVar4 = (u32)puVar1 & 3;
    *(u32 *)P(puVar1 + -uVar4) =
         *(u32 *)P(puVar1 + -uVar4) & 0xffffffffU >> ((((4 - uVar4) * 8)) & 31) | uVar3 << uVar4 * 8;
    uVar6 = (*(u32 *)0x80011B74u);
    uVar5 = (*(u32 *)0x80011B70u);
    psx_usw((void *)P(puVar2 + 24), (*(u32 *)0x80011B70u));
    puVar1 = puVar2 + 0x18;
    uVar4 = (u32)puVar1 & 3;
    *(u32 *)P(puVar1 + -uVar4) =
         *(u32 *)P(puVar1 + -uVar4) & 0xffffffffU >> ((((4 - uVar4) * 8)) & 31) | uVar5 << uVar4 * 8;
    psx_usw((void *)P(puVar2 + 28), uVar6);
    puVar2 = puVar2 + 0x1c;
    uVar4 = (u32)puVar2 & 3;
    *(u32 *)P(puVar2 + -uVar4) =
         *(u32 *)P(puVar2 + -uVar4) & 0xffffffffU >> ((((4 - uVar4) * 8)) & 31) | uVar6 << uVar4 * 8;
  }
  do {
    iVar8 = iVar8 + 1;
    /* (*(u8 *)0x8007B94Cu)(...): debug text, arguments not recovered */
  } while (iVar8 < 4);
  return;
}

