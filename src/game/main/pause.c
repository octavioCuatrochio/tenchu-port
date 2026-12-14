/* MAIN.EXE pause screen: functions whose g2c drafts needed hand fixes. */
#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8004A584: pause-screen frame (dim overlay + PAUSE plate), hand-fixed from the g2c draft */
/*CHECK 13 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_8004A584(short param_1)
{
  u8 __frame[72] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  u_short uVar9;
  u_char uVar10;
  u_char uVar11;
  u_char uVar12;
  u_char uVar13;
  u_char uVar14;
  u_char uVar15;
  DRAWENV *pDVar16;
  DRAWENV *pDVar17;
  u16 *puVar18;
  int iVar19;
  u32 uVar20;
  char cVar21;
  DRAWENV *pDVar22;
  DRAWENV *pDVar23;
  DISPENV local_120;
  DRAWENV local_108;
  DRAWENV local_a8;
  if (((*(u32 *)0x80095AC8u) & 1) == 0) {
    GetDrawEnv(&local_108);
    GetDispEnv(&local_120);
    local_a8 = local_108;          /* Ghidra's 16-byte copy loop of the PS1 struct (PsyCross DRAWENV differs) */
    local_a8.clip.x = local_120.disp.x;
    local_a8.clip.y = local_120.disp.y;
    puVar1 = (u8 *)P((int)&local_a8.clip.h + 1);
    uVar2 = (u32)puVar1 & 3;
    puVar3 = (u32 *)P(puVar1 + -uVar2);
    *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&local_120.disp) + 4)) >> ((((3 - uVar2) * 8)) & 31);
    local_a8.clip.w = local_120.disp.w;
    local_a8.clip.h = local_120.disp.h;
    local_a8.ofs[0] = local_120.disp.x;
    local_a8.ofs[1] = local_120.disp.y;
    PutDrawEnv(&local_a8);
    puVar18 = (u16 *)P(func_8004E430(0x3d));
    func_8004DE78(puVar18,(int)FRAME_ARR(u8, 4, 0),puVar18[4] * -2 + 0xa0,0x78 - (puVar18[5] >> 1));
    iVar19 = rsin(param_1 * 0x44);
    iVar19 = iVar19 * 0x7d;
    if (iVar19 < 0) {
      iVar19 = iVar19 + 0xfff;
    }
    cVar21 = (char)(iVar19 >> 0xc) + -0x80;
    iVar19 = rsin(param_1 * 0x44 + 0x200);
    iVar19 = iVar19 * 0x7d;
    if (iVar19 < 0) {
      iVar19 = iVar19 + 0xfff;
    }
    FRAME(char, 4) = (char)(iVar19 >> 0xc) + -0x80;
    FRAME(char, 5) = FRAME(char, 4);
    FRAME(char, 6) = FRAME(char, 4);
    FRAME(char, 16) = FRAME(char, 4);
    FRAME(char, 17) = FRAME(char, 4);
    FRAME(char, 18) = FRAME(char, 4);
    FRAME(char, 28) = cVar21;
    FRAME(char, 29) = cVar21;
    FRAME(char, 30) = cVar21;
    FRAME(char, 40) = cVar21;
    FRAME(char, 41) = cVar21;
    FRAME(char, 42) = cVar21;
    if (getenv("TENCHU_PAUSELOG")) { u32* w=(u32*)FRAME_ARR(u8,4,0); fprintf(stderr,"PAUSE f%d spr %p [%d %d %d %d %d %d] clip %d,%d %dx%d ofs %d,%d pkt",param_1,(void*)puVar18,puVar18[0],puVar18[1],puVar18[2],puVar18[3],puVar18[4],puVar18[5],local_a8.clip.x,local_a8.clip.y,local_a8.clip.w,local_a8.clip.h,local_a8.ofs[0],local_a8.ofs[1]); for(int k=0;k<13;k++) fprintf(stderr," %08X",w[k]); fprintf(stderr,"\n"); }
    DrawPrim(FRAME_ARR(u8, 4, 0));
    PutDrawEnv(&local_108);
  }
  return;
}
