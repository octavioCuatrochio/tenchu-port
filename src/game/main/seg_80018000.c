/* MAIN.EXE 0x80018000-0x8001A000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x800180F8 */
u32 func_800180F8(int param_1,GsIMAGE *param_2)
{
  GsGetTimInfo((u32 *)P(param_1 + 4),param_2);
  return 1;
}

/* PS1 0x80018118 */
u32 func_80018118(int param_1,GsIMAGE *param_2,int param_3)
{
  u32 uVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  if ((param_3 < 0) || (piVar4 = (int *)P(param_1 + 8), *(int *)P(param_1 + 4) <= param_3)) {
    uVar1 = 0;
  }
  else {
    iVar2 = 0;
    piVar3 = piVar4;
    if (0 < param_3) {
      do {
        iVar2 = iVar2 + 1;
        piVar3 = piVar3 + 1;
      } while (iVar2 * 0x10000 >> 0x10 < param_3);
    }
    GsGetTimInfo((u32 *)P((int)piVar4 + *piVar3 + 4),param_2);
    uVar1 = 1;
  }
  return uVar1;
}

/* PS1 0x80018194 */
int func_80018194(short *param_1,u16 param_2,u32 param_3)
{
  u16 uVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  short voll;
  if (param_1 != (short *)P(0x0)) {
    uVar3 = (int)param_3 >> 8;
    uVar2 = (u32)(short)(param_3 >> 8);
    if ((int)uVar2 < 1) {
      if ((int)uVar2 < 0) {
        if ((int)uVar2 < 0) {
          uVar2 = -uVar2;
        }
        uVar3 = (uVar2 & 0x3ff) >> 4;
      }
    }
    else {
      uVar3 = -((uVar3 & 0x3ff) >> 4);
    }
    iVar4 = (*(short *)0x80095368u) + 1;
    iVar4 = iVar4 + ((iVar4 / 6 + (iVar4 >> 0x1f) >> 2) - (iVar4 >> 0x1f)) * -0x18;
    (*(short *)0x80095368u) = (short)iVar4;
    voll = (short)((param_3 & 0x7f) * (u32)(*(u8 *)0x8001005Bu) >> 7);
    uVar1 = SsUtKeyOnV((short)((u32)(iVar4 * 0x10000) >> 0x10),*param_1,(short)param_2 >> 4,
                       param_2 & 0xf,0x24,0,voll,voll);
    if (-1 < (int)((u32)uVar1 << 0x10)) {
      SsUtAutoPan((*(short *)0x80095368u),0x40,(short)((0x40 - uVar3) * 0x10000 >> 0x10),1);
      return (int)(*(short *)0x80095368u);
    }
  }
  return -1;
}

/* PS1 0x800182B0 */
void func_800182B0(void)
{
  SsInit();
  SsSetTickMode(1);
  SsStart();
  SsSetMVol(0x7f,0x7f);
  if ((*(char *)0x80010059u) == '\0') {
    SsSetMono();
  }
  else {
    SsSetStereo();
  }
  return;
}

/* PS1 0x80018318 */
u32 * func_80018318(u32 *param_1)
{
  short sVar1;
  u32 *puVar2;
  u32 *puVar3;
  u32 uVar4;
  if (param_1 == (u32 *)P(0x0)) {
    puVar2 = (u32 *)P(0x0);
  }
  else {
    puVar2 = Mem_Alloc(8);
    sVar1 = SsVabOpenHead((u8 *)P(param_1),-1);
    *(short *)P(puVar2) = sVar1;
    if (sVar1 == -1) {
      Fatal("func_80018318");
    }
    uVar4 = ((int)((u32)*(u16 *)P((int)param_1 + 0x12) << 0x10) >> 7) + 0xa20;
    *(u16 *)P((int)puVar2 + 2) = *(u16 *)P((int)param_1 + 0x12);
    SsVabTransBody((u8 *)P((int)param_1 + uVar4),(short)*puVar2);
    SsVabTransCompleted(1);
    puVar3 = func_80015D68(param_1,uVar4);
    puVar2[1] = (u32)puVar3;
    puVar2 = func_80015F6C(puVar2);
  }
  return puVar2;
}

/* PS1 0x800183D0 */
void func_800183D0(short *param_1)
{
  if (param_1 != (short *)P(0x0)) {
    SsUtAllKeyOff(0);
    SsVabClose(*param_1);
    Mem_Free(P(*(int *)P(param_1 + 2)));
    Mem_Free(P((int)param_1));
  }
  return;
}

/* PS1 0x8001841C */
void func_8001841C(void)
{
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
  DRAWENV *pDVar18;
  DRAWENV *pDVar19;
  u32 uVar20;
  DISPENV DStack_e0;
  DRAWENV DStack_c8;
  DRAWENV DStack_68;
  (*(u8 *)0x800B9D1Cu) = (char)(*(char *)0x80095380u) + 8;
  (*(char *)0x80095380u) = (u32)(*(u8 *)0x800B9D1Cu);
  (*(char *)0x800B9D1Eu) = -1 - (*(u8 *)0x800B9D1Cu);
  (*(u8 *)0x800B9D1Du) = (*(u8 *)0x800B9D1Cu);
  (*(u8 *)0x800B9D28u) = (*(u8 *)0x800B9D1Cu);
  (*(char *)0x800B9D29u) = (*(char *)0x800B9D1Eu);
  (*(u8 *)0x800B9D2Au) = (*(u8 *)0x800B9D1Cu);
  (*(char *)0x800B9D34u) = (*(char *)0x800B9D1Eu);
  (*(u8 *)0x800B9D35u) = (*(u8 *)0x800B9D1Cu);
  (*(u8 *)0x800B9D36u) = (*(u8 *)0x800B9D1Cu);
  (*(u8 *)0x800B9D40u) = (*(u8 *)0x800B9D1Cu);
  (*(u8 *)0x800B9D41u) = (*(u8 *)0x800B9D1Cu);
  (*(u8 *)0x800B9D42u) = (*(u8 *)0x800B9D1Cu);
  GetDrawEnv(&DStack_c8);
  GetDispEnv(&DStack_e0);
  pDVar16 = &DStack_c8;
  pDVar17 = &DStack_68;
  do {
    pDVar19 = pDVar17;
    pDVar18 = pDVar16;
    sVar4 = (pDVar18->clip).y;
    sVar5 = (pDVar18->clip).w;
    sVar6 = (pDVar18->clip).h;
    uVar20 = *(u32 *)P(pDVar18->ofs);
    sVar7 = (pDVar18->tw).x;
    sVar8 = (pDVar18->tw).y;
    (pDVar19->clip).x = (pDVar18->clip).x;
    (pDVar19->clip).y = sVar4;
    (pDVar19->clip).w = sVar5;
    (pDVar19->clip).h = sVar6;
    *(u32 *)P(pDVar19->ofs) = uVar20;
    (pDVar19->tw).x = sVar7;
    (pDVar19->tw).y = sVar8;
    pDVar16 = (DRAWENV *)P(&(pDVar18->tw).w);
    pDVar17 = (DRAWENV *)P(&(pDVar19->tw).w);
  } while (pDVar16 != (DRAWENV *)P(DStack_c8.dr_env.code + 0xc));
  sVar4 = (pDVar18->tw).h;
  uVar9 = pDVar18->tpage;
  uVar10 = pDVar18->dtd;
  uVar11 = pDVar18->dfe;
  uVar12 = pDVar18->isbg;
  uVar13 = pDVar18->r0;
  uVar14 = pDVar18->g0;
  uVar15 = pDVar18->b0;
  (pDVar19->tw).w = (pDVar18->tw).w;
  (pDVar19->tw).h = sVar4;
  pDVar19->tpage = uVar9;
  pDVar19->dtd = uVar10;
  pDVar19->dfe = uVar11;
  pDVar19->isbg = uVar12;
  pDVar19->r0 = uVar13;
  pDVar19->g0 = uVar14;
  pDVar19->b0 = uVar15;
  puVar1 = (u8 *)P((int)&DStack_68.clip.y + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 0)) >> ((((3 - uVar2) * 8)) & 31);
  DStack_68.clip.x = DStack_e0.disp.x;
  DStack_68.clip.y = DStack_e0.disp.y;
  puVar1 = (u8 *)P((int)&DStack_68.clip.h + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar3 = (u32 *)P(puVar1 + -uVar2);
  *puVar3 = *puVar3 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 4)) >> ((((3 - uVar2) * 8)) & 31);
  DStack_68.clip.w = DStack_e0.disp.w;
  DStack_68.clip.h = DStack_e0.disp.h;
  DStack_68.ofs[0] = DStack_e0.disp.x;
  DStack_68.ofs[1] = DStack_e0.disp.y;
  PutDrawEnv(&DStack_68);
  DrawPrim(((u8 *)0x800B9D18u));
  PutDrawEnv(&DStack_c8);
  return;
}

/* PS1 0x80018640 */
u32 * func_80018640(char *param_1)
{
  u32 uVar1;
  u32 f;   /* code address */
  u32 *puVar2;
  func_8004EBE8();
  if ((*(int *)0x80095380u) < 0) {
    f = NULL;
  }
  else {
    (*(int *)0x80095380u) = 0;
    f = ADDR_func_8001841C;
  }
  VSyncCallback(PSX_CB(f));
  if ((*(u32 *)0x8009536Cu) == 0xffffffff) {
    (*(u32 *)0x80095370u) = 0;
    (*(u32 *)0x8009536Cu) = 0;
    PCinit();
  }
  uVar1 = (*(u32 *)0x8009536Cu) & 3;
  if (uVar1 == 1) {
    puVar2 = (u32 *)P(func_80018C5C());
  }
  else if (uVar1 < 2) {
    if (uVar1 == 0) {
      puVar2 = func_80018B5C(param_1);
    }
    else {
      puVar2 = (u32 *)P(0x0);
    }
  }
  else if (uVar1 == 2) {
    puVar2 = func_80018C80(param_1);
  }
  else {
    puVar2 = (u32 *)P(0x0);
  }
  func_80018530();
  return puVar2;
}

/* PS1 0x80018724 */
/*CHECK 2 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80018724(void)
{
  u8 __frame[304] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u8 *puVar1;
  u32 uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  u_short uVar8;
  u_char uVar9;
  u_char uVar10;
  u_char uVar11;
  u_char uVar12;
  u_char uVar13;
  u_char uVar14;
  DRAWENV *pDVar15;
  u32 *puVar16;
  DRAWENV *pDVar17;
  u32 uVar18;
  DRAWENV *pDVar19;
  DRAWENV *pDVar20;
  GsIMAGE GStack_150;
  DISPENV DStack_e0;
  DRAWENV DStack_c8;
  DRAWENV DStack_68;
  puVar16 = func_80018640(((char *)0x8001118Cu /* "K:\\WORK\\CDIMAGE\\DEMO\\loading.tim" */));
  func_800180F8((int)puVar16,&GStack_150);
  func_80017EDC((int)puVar16);
  func_8004DD58((u16 *)P(&GStack_150),(int)FRAME_ARR(u8, 40, 0),0xd4,0xde);
  puVar16 = func_80018640(((char *)0x800111B0u /* "K:\\WORK\\CDIMAGE\\DEMO\\load_ten.tim" */));
  func_800180F8((int)puVar16,&GStack_150);
  func_80017EDC((int)puVar16);
  func_8004DD58((u16 *)P(&GStack_150),(int)FRAME_ARR(u8, 40, 40),0xd4,0xc0);
  GetDrawEnv(&DStack_c8);
  GetDispEnv(&DStack_e0);
  pDVar15 = &DStack_68;
  pDVar20 = &DStack_c8;
  do {
    pDVar19 = pDVar20;
    pDVar17 = pDVar15;
    sVar3 = (pDVar19->clip).y;
    sVar4 = (pDVar19->clip).w;
    sVar5 = (pDVar19->clip).h;
    uVar18 = *(u32 *)P(pDVar19->ofs);
    sVar6 = (pDVar19->tw).x;
    sVar7 = (pDVar19->tw).y;
    (pDVar17->clip).x = (pDVar19->clip).x;
    (pDVar17->clip).y = sVar3;
    (pDVar17->clip).w = sVar4;
    (pDVar17->clip).h = sVar5;
    *(u32 *)P(pDVar17->ofs) = uVar18;
    (pDVar17->tw).x = sVar6;
    (pDVar17->tw).y = sVar7;
    pDVar20 = (DRAWENV *)P(&(pDVar19->tw).w);
    pDVar15 = (DRAWENV *)P(&(pDVar17->tw).w);
  } while (pDVar20 != (DRAWENV *)P(DStack_c8.dr_env.code + 0xc));
  sVar3 = (pDVar19->tw).h;
  uVar8 = pDVar19->tpage;
  uVar9 = pDVar19->dtd;
  uVar10 = pDVar19->dfe;
  uVar11 = pDVar19->isbg;
  uVar12 = pDVar19->r0;
  uVar13 = pDVar19->g0;
  uVar14 = pDVar19->b0;
  (pDVar17->tw).w = (pDVar19->tw).w;
  (pDVar17->tw).h = sVar3;
  pDVar17->tpage = uVar8;
  pDVar17->dtd = uVar9;
  pDVar17->dfe = uVar10;
  pDVar17->isbg = uVar11;
  pDVar17->r0 = uVar12;
  pDVar17->g0 = uVar13;
  pDVar17->b0 = uVar14;
  puVar1 = (u8 *)P((int)&DStack_68.clip.y + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar16 = (u32 *)P(puVar1 + -uVar2);
  *puVar16 = *puVar16 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 0)) >> ((((3 - uVar2) * 8)) & 31);
  DStack_68.clip.x = DStack_e0.disp.x;
  DStack_68.clip.y = DStack_e0.disp.y;
  puVar1 = (u8 *)P((int)&DStack_68.clip.h + 1);
  uVar2 = (u32)puVar1 & 3;
  puVar16 = (u32 *)P(puVar1 + -uVar2);
  *puVar16 = *puVar16 & -1 << ((((uVar2 + 1) * 8)) & 31) | (u32)(*(u32 *)P((u8 *)P(&DStack_e0.disp) + 4)) >> ((((3 - uVar2) * 8)) & 31);
  DStack_68.clip.w = DStack_e0.disp.w;
  DStack_68.clip.h = DStack_e0.disp.h;
  DStack_68.ofs[0] = DStack_e0.disp.x;
  DStack_68.ofs[1] = DStack_e0.disp.y;
  PutDrawEnv(&DStack_68);
  DrawPrim(FRAME_ARR(u8, 40, 0));
  DrawPrim(FRAME_ARR(u8, 40, 40));
  DrawSync(0);
  PutDrawEnv(&DStack_c8);
  return;
}

/* PS1 0x800189C4 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 * func_800189C4(char *param_1,char *param_2)
{
  u8 __frame[264] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *puVar1;
  sprintf(FRAME_ARR(char, 256, 0),((u8 *)0x80095384u),param_1,param_2);
  puVar1 = func_80018640(FRAME_ARR(char, 256, 0));
  return puVar1;
}

/* PS1 0x80018A78 */
void func_80018A78(int param_1,u32 param_2,u32 param_3)
{
  func_8001A8E8();
  func_8004EBE8();
  SsEnd();
  SsQuit();
  ResetGraph(3);
  PadStopCom();
  MemCardStop();
  MemCardEnd();
  StopCallback();
  func_8005CC64(param_1,param_2,param_3);
  CdInit();
  func_8005CBA8(((char *)0x800111D4u /* "\\TENCHU\\RUN.EXE;1" */),((u8 *)0x801FFFF0u),0);
  return;
}

/* PS1 0x80018B24 */
void func_80018B24(void)
{
  u16 *puVar1;
  puVar1 = (u16 *)P(func_8004E430(0x2c));
  func_8004DE78(puVar1,-0x7ff462e8,0xd6,0xd9);
  (*(u32 *)0x80095380u) = 0;
  return;
}

/* PS1 0x80018C5C */
u32 func_80018C5C(void)
{
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  AdtPrintf(((char *)0x8001113Cu /* "*** memory load is disabled now ***" */),in_a1,in_a2,in_a3);
  return 0;
}

/* PS1 0x80018C80 */
u32 * func_80018C80(char *param_1)
{
  u32 uVar1;
  int *piVar2;
  u32 uVar3;
  u32 *puVar4;
  u32 in_a3 = 0;  /*CHECK register input*/
  (*(int *)0x80095370u) = (*(int *)0x80095370u) + 1;
  uVar1 = func_8005DF3C(0);
  piVar2 = AfsOpen(P(-0x7ff46308),param_1);
  if (piVar2 == (int *)P(0x0)) {
    func_8005DF3C(uVar1);
    AdtPrintf(((char *)0x80011174u /* "LOAD(CD) ERROR\n%d[%s]" */),(*(int *)0x80095370u),param_1,in_a3);
    puVar4 = (u32 *)P(0x0);
  }
  else {
    if (((*(u32 *)0x8009536Cu) & 4) != 0) {
      AdtPrintf(((char *)0x80011160u /* "%$LOAD(CD)\n%d[%s]" */),(*(int *)0x80095370u),param_1,in_a3);
    }
    uVar3 = AfsFileSize(((u8 *)0x800B9CF8u),P((int)piVar2));
    puVar4 = ((u32 *)P(P(*(u32 *)0x80095374u)));
    if (((u32 *)P(P(*(u32 *)0x80095374u))) == (u32 *)P(0x0)) {
      puVar4 = Mem_Alloc(uVar3);
    }
    else {
      *(u32 *)0x80095374u /*=A()*/ = (u32 *)P(0x0);
    }
    AfsRead((u32 *)P((u8 *)0x800B9CF8u),P((int)piVar2),(u8 *)P(puVar4),uVar3);
    AfsClose(piVar2);
    func_8005DF3C(uVar1);
  }
  return puVar4;
}

/* PS1 0x80018D98 */
void func_80018D98(void)
{
  u32 f;   /* code address */
  if ((*(int *)0x80095380u) < 0) {
    f = NULL;
  }
  else {
    (*(int *)0x80095380u) = 0;
    f = ADDR_func_8001841C;
  }
  VSyncCallback(PSX_CB(f));
  return;
}

/* PS1 0x80018DD4 */
int func_80018DD4(int param_1)
{
  short *psVar1;
  int iVar2;
  if (param_1 == 0) {
    Fatal("func_80018DD4");
  }
  iVar2 = 0;
  (*(u32 *)0x80095B2Cu) = 0;
  if (*(int *)P(param_1 + 4) != 0) {
    do {
      psVar1 = (short *)P(((iVar2 << 0x10) >> 0xc) + param_1);
      *(int *)P(psVar1 + 2) = *(int *)P(psVar1 + 2) + param_1;
      *psVar1 = *psVar1 + 2;
      if (psVar1[1] < 0) {
        *((int *)P(*(u32 *)P(psVar1 + 2))) = *((int *)P(*(u32 *)P(psVar1 + 2))) + param_1;
      }
      iVar2 = iVar2 + 1;
    } while (*(int *)P((iVar2 * 0x10000 >> 0xc) + param_1 + 4) != 0);
    (*(u32 *)0x80095B2Cu) = *(u32 *)P(param_1 + 4);
  }
  (*(int *)0x8009538Cu) = param_1;
  (*(int *)0x80095B30u) = param_1;
  return param_1;
}

/* PS1 0x80018E9C */
int func_80018E9C(short *param_1,int param_2,int param_3)
{
  int iVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  iVar5 = (int)((param_3 - (u32)(u16)param_1[3]) * 0x10000) >> 0x10;
  iVar3 = iVar5 << 2;
  iVar7 = (int)((((u32)(u16)param_1[5] - (u32)(u16)param_1[3]) + 1) * 0x10000) >> 0x10;
  if (iVar7 == 0) {
    trap(0x1c00);
  }
  if ((iVar7 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  iVar4 = (int)((param_2 - (u32)(u16)param_1[2]) * 0x10000) >> 0x10;
  iVar1 = iVar4 << 2;
  iVar6 = (int)((((u32)(u16)param_1[4] - (u32)(u16)param_1[2]) + 1) * 0x10000) >> 0x10;
  if (iVar6 == 0) {
    trap(0x1c00);
  }
  if ((iVar6 == -1) && (iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  if (((u32)(u16)param_1[7] & 1 << ((iVar3 / iVar7) * 4 + iVar1 / iVar6 & 0x1fU)) == 0) {
    return -0x80000000;
  }
  sVar2 = *param_1;
  if (((int)param_1[6] & 0xc000U) == 0x4000) {
    iVar4 = iVar4 * param_1[1];
    sVar8 = (short)(iVar4 / iVar6);
    if (iVar6 == 0) {
      trap(0x1c00);
    }
    if ((iVar6 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
  }
  else {
    if (((int)param_1[6] & 0xc000U) != 0x8000) goto LAB_80019030;
    iVar5 = iVar5 * param_1[1];
    sVar8 = (short)(iVar5 / iVar7);
    if (iVar7 == 0) {
      trap(0x1c00);
    }
    if ((iVar7 == -1) && (iVar5 == -0x80000000)) {
      trap(0x1800);
    }
  }
  sVar2 = sVar2 + sVar8;
LAB_80019030:
  return (int)sVar2;
}

/* PS1 0x80019040 */
int func_80019040(short *param_1,int param_2,int param_3,int param_4,u32 param_5)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  u32 *puVar5;
  short *psVar6;
  int iVar7;
  int *piVar8;
  short *psVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  psVar6 = ((short *)P(P(*(u32 *)0x80095B30u)));
  iVar1 = param_2 / 10;
  (*(u16 *)0x80095B1Cu) = 0x81;
  iVar13 = param_4 / 10;
  iVar12 = param_3 / 10;
  iVar10 = -0x80000000;
  if ((param_5 & 1) != 0) {
    iVar12 = iVar12 + -0x96;
  }
  if (((((iVar12 == (*(int *)0x80095B18u)) && ((param_5 & 0x10) != 0)) && (((short *)P(P(*(u32 *)0x80095B2Cu)))[2] <= iVar1)) &&
      ((iVar1 <= ((short *)P(P(*(u32 *)0x80095B2Cu)))[4] && (((short *)P(P(*(u32 *)0x80095B2Cu)))[3] <= iVar13)))) && (iVar13 <= ((short *)P(P(*(u32 *)0x80095B2Cu)))[5])) {
    iVar10 = func_80018E9C(((short *)P(P(*(u32 *)0x80095B2Cu))),iVar1,iVar13);
  }
  for (; (psVar6 != param_1 && (iVar12 < *psVar6)); psVar6 = psVar6 + -8) {
  }
  (*(int *)0x80095B18u) = iVar12;
  if (*(int *)P(psVar6 + 2) != 0) {
    do {
      psVar9 = psVar6;
      if (iVar12 <= *psVar6) break;
      psVar9 = psVar6 + 8;
      piVar8 = (int *)P(psVar6 + 10);
      psVar6 = psVar9;
    } while (*piVar8 != 0);
    if (*(int *)P(psVar9 + 2) != 0) {
      piVar8 = (int *)P(psVar9 + 2);
      do {
        if (iVar10 != -0x80000000) goto LAB_80019434;
        iVar2 = (int)(short)piVar8[1];
        if (iVar2 <= iVar1) {
          if (iVar1 <= (short)piVar8[2]) {
            iVar4 = (int)*(short *)P((int)piVar8 + 6);
            if (iVar4 <= iVar13) {
              if (iVar13 <= *(short *)P((int)piVar8 + 10)) {
                iVar11 = (int)*(short *)P((int)piVar8 + -2);
                puVar5 = (u32 *)P(*piVar8);
                iVar7 = 0;
                if (iVar11 < 0) {
                  iVar7 = (iVar1 - iVar2) * 4;
                  iVar2 = (short)piVar8[2] - iVar2;
                  if (iVar2 == 0) {
                    trap(0x1c00);
                  }
                  if ((iVar2 == -1) && (iVar7 == -0x80000000)) {
                    trap(0x1800);
                  }
                  iVar3 = (iVar13 - iVar4) * 4;
                  iVar4 = *(short *)P((int)piVar8 + 10) - iVar4;
                  if (iVar4 == 0) {
                    trap(0x1c00);
                  }
                  if ((iVar4 == -1) && (iVar3 == -0x80000000)) {
                    trap(0x1800);
                  }
                  iVar7 = (int)*(short *)P((int)puVar5 +
                                         ((iVar7 / iVar2 << 0x10) >> 0xf) +
                                         ((iVar3 / iVar4 << 0x10) >> 0xd) + 4);
                  if (iVar7 == -1) goto LAB_80019418;
                  puVar5 = (u32 *)P(*puVar5);
                  iVar11 = -iVar11;
                }
                if (iVar7 < iVar11) {
                  psVar6 = (short *)P(puVar5 + iVar7 * 4);
                  do {
                    if (iVar13 < psVar6[3]) break;
                    if (((psVar6[2] <= iVar1) && (iVar1 <= psVar6[4])) && (iVar13 <= psVar6[5])) {
                      *(u32 *)0x80095B2Cu /*=A()*/ = psVar6;
                      *(u32 *)0x80095B30u /*=A()*/ = psVar9;
                      if ((param_5 & 8) != 0) {
                        if (psVar6[7] == -1) {
                          iVar10 = (int)*psVar6;
                        }
                        else {
                          iVar10 = func_80018E9C(psVar6,iVar1,iVar13);
                        }
                        (*(u16 *)0x80095B1Cu) = ((short *)P(P(*(u32 *)0x80095B2Cu)))[6];
                        break;
                      }
                      iVar2 = func_80018E9C(psVar6,iVar1,iVar13);
                      if (((iVar10 == -0x80000000) || (iVar2 < iVar10)) && (iVar12 <= iVar2)) {
                        (*(u16 *)0x80095B1Cu) = ((short *)P(P(*(u32 *)0x80095B2Cu)))[6];
                        iVar10 = iVar2;
                        if (((*(u16 *)0x80095B1Cu) & 0x2000) != 0) break;
                      }
                    }
                    iVar7 = iVar7 + 1;
                    psVar6 = psVar6 + 8;
                  } while (iVar7 < iVar11);
                }
              }
            }
          }
        }
LAB_80019418:
        piVar8 = piVar8 + 4;
        psVar9 = psVar9 + 8;
      } while (*piVar8 != 0);
    }
  }
  iVar1 = -0x80000000;
  if (iVar10 != -0x80000000) {
LAB_80019434:
    iVar1 = -0x80000000;
    if (((*(u16 *)0x80095B1Cu) & 2) == 0) {
      iVar13 = iVar10 * 10 - param_3;
      if ((iVar13 < -1000) && ((param_5 & 4) == 0)) {
        iVar1 = -0x80000000;
      }
      else {
        iVar1 = iVar10 * 10;
        if ((param_5 & 2) != 0) {
          iVar1 = iVar13;
        }
      }
    }
  }
  return iVar1;
}

/* PS1 0x800194D0 */
int func_800194D0(short *param_1,int *param_2,int *param_3,int param_4,u16 param_5)
{
  u16 uVar1;
  int iVar2;
  int iVar3;
  u8 bVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  iVar8 = *param_3;
  iVar6 = param_3[1];
  iVar7 = param_3[2];
  iVar2 = func_80019040(param_1,iVar8,iVar6,iVar7,(int)(short)(param_5 & 0xffef));
  iVar3 = (*(int *)0x80095B30u);
  iVar5 = (*(int *)0x80095B2Cu);
  uVar1 = (*(u16 *)0x80095B1Cu);
  *param_2 = iVar2;
  *(u16 *)P(param_2 + 2) = uVar1;
  param_2[4] = iVar5;
  param_2[5] = iVar3;
  if (iVar2 == -0x80000000) {
    param_2[1] = 0;
    if ((param_5 & 4) == 0) {
      *(u16 *)P(param_2 + 2) = 2;
      *(u8 *)P((int)param_2 + 0xf) = 0xf;
      *(u8 *)P((int)param_2 + 0xe) = 0xf;
      *(u8 *)P(param_2 + 3) = 0xf;
      return -0x80000000;
    }
  }
  else {
    param_2[1] = iVar2 - param_3[1];
  }
  iVar5 = 0;
  bVar4 = 1;
  *(u8 *)P((int)param_2 + 0xf) = 0;
  *(u8 *)P((int)param_2 + 0xe) = 0;
  *(u8 *)P(param_2 + 3) = 0;
  do {
    iVar3 = (iVar5 << 0x10) >> 0xe;
    iVar3 = func_80019040(param_1,iVar8 + *(short *)P((int)((u16 *)0x80084918u) + iVar3) * param_4,iVar6,
                         iVar7 + *(short *)P((int)((u16 *)0x8008491Au) + iVar3) * param_4,
                         (int)(short)param_5);
    if ((iVar3 == -0x80000000) ||
       (((iVar3 - iVar6 < -500 && ((param_5 & 4) == 0)) &&
        (((*(u16 *)P(param_2 + 2) | (*(u16 *)0x80095B1Cu)) & 0xc000) == 0)))) {
      *(u8 *)P(param_2 + 3) = bVar4 | *(u8 *)P(param_2 + 3);
    }
    else if (*param_2 < iVar3) {
      *(u8 *)P((int)param_2 + 0xe) = bVar4 | *(u8 *)P((int)param_2 + 0xe);
    }
    else if (iVar3 < *param_2) {
      *(u8 *)P((int)param_2 + 0xf) = bVar4 | *(u8 *)P((int)param_2 + 0xf);
    }
    iVar5 = iVar5 + 1;
    bVar4 = bVar4 << 1;
  } while (iVar5 * 0x10000 >> 0x10 < 4);
  return *param_2;
}

/* PS1 0x800196F4 */
u32 * func_800196F4(short *param_1,int *param_2,short *param_3,u16 param_4)
{
  int iVar1;
  int iVar2;
  (*(int *)0x800B9D50u) = *param_2;
  (*(int *)0x800B9D54u) = param_2[1];
  (*(int *)0x800B9D58u) = param_2[2];
  (*(int *)0x800B9D5Cu) = param_2[3];
  if ((int)((u32)param_4 << 0x10) < 1) {
    param_4 = 100;
  }
  do {
    iVar1 = func_80019040(param_1,(*(int *)0x800B9D50u),(*(int *)0x800B9D54u),(*(int *)0x800B9D58u),0);
    if (iVar1 == -0x80000000) {
      (*(int *)0x800B9D58u) = (*(int *)0x800B9D58u) - param_3[2];
      (*(int *)0x800B9D54u) = (*(int *)0x800B9D54u) - param_3[1];
      (*(int *)0x800B9D50u) = (*(int *)0x800B9D50u) - *param_3;
      return ((int *)0x800B9D50u);
    }
    if (((short *)P(P(*(u32 *)0x80095B30u))) == param_1) {
      iVar2 = -1000000;
    }
    else {
      iVar2 = ((short *)P(P(*(u32 *)0x80095B30u)))[-8] * 10;
    }
    do {
      (*(int *)0x800B9D50u) = (*(int *)0x800B9D50u) + *param_3;
      (*(int *)0x800B9D54u) = (*(int *)0x800B9D54u) + param_3[1];
      param_4 = param_4 - 1;
      (*(int *)0x800B9D58u) = (*(int *)0x800B9D58u) + param_3[2];
      if (param_4 == 0) {
        return (u32 *)P(0x0);
      }
    } while ((((*(short *)P((*(int *)0x80095B2Cu) + 4) * 10 <= (*(int *)0x800B9D50u)) &&
              ((*(int *)0x800B9D50u) <= *(short *)P((*(int *)0x80095B2Cu) + 8) * 10)) && (iVar1 <= (*(int *)0x800B9D54u))) &&
            ((((*(int *)0x800B9D54u) <= iVar2 && (*(short *)P((*(int *)0x80095B2Cu) + 6) * 10 <= (*(int *)0x800B9D58u))) &&
             ((*(int *)0x800B9D58u) <= *(short *)P((*(int *)0x80095B2Cu) + 10) * 10))));
  } while( true );
}

/* PS1 0x80019938 */
void func_80019938(void)
{
  u32 uVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  iVar9 = 0;
  do {
    iVar7 = (int)(short)iVar9;
    iVar8 = iVar7 * 0x78;
    (((u32 *)0x800B9D60u))[iVar7 * 0x1e] = 0;
    (((u32 *)0x800B9D84u))[iVar7 * 0x1e] = 0;
    uVar4 = (*(u32 *)0x800848B0u);
    uVar3 = (*(u32 *)0x800848ACu);
    (((u32 *)0x800B9D64u))[iVar7 * 0x1e] = (*(u32 *)0x800848A8u);
    (((u32 *)0x800B9D68u))[iVar7 * 0x1e] = uVar3;
    (((u32 *)0x800B9D6Cu))[iVar7 * 0x1e] = uVar4;
    (((u32 *)0x800B9D70u))[iVar7 * 0x1e] = (*(u32 *)0x800848B4u);
    uVar6 = (*(u32 *)0x80095354u);
    uVar5 = (*(u32 *)0x80095350u);
    uVar1 = iVar8 + 0x800b9d77U & 3;
    puVar2 = (u32 *)P((iVar8 + 0x800b9d77U) - uVar1);
    *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | (*(u32 *)0x80095350u) >> ((((3 - uVar1) * 8)) & 31);
    *(u32 *)P(((u16 *)0x800B9D74u) + iVar7 * 0x3c) = uVar5;
    uVar1 = iVar8 + 0x800b9d7bU & 3;
    puVar2 = (u32 *)P((iVar8 + 0x800b9d7bU) - uVar1);
    *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar1) * 8)) & 31);
    *(u32 *)P(((u16 *)0x800B9D78u) + iVar7 * 0x3c) = uVar6;
    uVar6 = (*(u32 *)0x80095354u);
    uVar5 = (*(u32 *)0x80095350u);
    uVar1 = iVar8 + 0x800b9d7fU & 3;
    puVar2 = (u32 *)P((iVar8 + 0x800b9d7fU) - uVar1);
    *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | (*(u32 *)0x80095350u) >> ((((3 - uVar1) * 8)) & 31);
    *(u32 *)P(((u16 *)0x800B9D7Cu) + iVar7 * 0x3c) = uVar5;
    uVar1 = iVar8 + 0x800b9d83U & 3;
    puVar2 = (u32 *)P((iVar8 + 0x800b9d83U) - uVar1);
    *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar1) * 8)) & 31);
    *(u32 *)P(((u16 *)0x800B9D80u) + iVar7 * 0x3c) = uVar6;
    memset(((u8 *)0x800B9D88u) + iVar8,'\0',0x50);
    iVar9 = iVar9 + 1;
  } while (iVar9 * 0x10000 >> 0x10 < 0x50);
  (*(u32 *)0x80095B28u) = 0;
  (*(s32 *)0x80095B20u) = (*(u32 *)0x80095350u);
  (*(s32 *)0x80095B24u) = (*(u32 *)0x80095354u);
  (*(u16 *)0x80095394u) = 0;
  return;
}

/* PS1 0x80019A74 */
int func_80019A74(int param_1)
{
  u32 uVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  iVar9 = (int)*(short *)P(param_1 + 0x58);
  if (iVar9 == -1) {
    if (0x4f < (*(short *)0x80095394u)) {
      Fatal("func_80019A74");
    }
    sVar7 = (*(short *)0x80095394u);
    iVar9 = (int)(*(short *)0x80095394u);
    iVar8 = iVar9 * 0x78;
    (*(short *)0x80095394u) = (*(short *)0x80095394u) + 1;
    (((u32 *)0x800B9D60u))[iVar9 * 0x1e] = param_1;
    (((u32 *)0x800B9D84u))[iVar9 * 0x1e] = 0;
    uVar4 = (*(u32 *)0x800848B0u);
    uVar3 = (*(u32 *)0x800848ACu);
    (((u32 *)0x800B9D64u))[iVar9 * 0x1e] = (*(u32 *)0x800848A8u);
    (((u32 *)0x800B9D68u))[iVar9 * 0x1e] = uVar3;
    (((u32 *)0x800B9D6Cu))[iVar9 * 0x1e] = uVar4;
    (((u32 *)0x800B9D70u))[iVar9 * 0x1e] = (*(u32 *)0x800848B4u);
    uVar6 = (*(u32 *)0x80095354u);
    uVar5 = (*(u32 *)0x80095350u);
    uVar1 = iVar8 + 0x800b9d77U & 3;
    puVar2 = (u32 *)P((iVar8 + 0x800b9d77U) - uVar1);
    *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | (*(u32 *)0x80095350u) >> ((((3 - uVar1) * 8)) & 31);
    *(u32 *)P(((u16 *)0x800B9D74u) + iVar9 * 0x3c) = uVar5;
    uVar1 = iVar8 + 0x800b9d7bU & 3;
    puVar2 = (u32 *)P((iVar8 + 0x800b9d7bU) - uVar1);
    *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar1) * 8)) & 31);
    *(u32 *)P(((u16 *)0x800B9D78u) + iVar9 * 0x3c) = uVar6;
    uVar6 = (*(u32 *)0x80095354u);
    uVar5 = (*(u32 *)0x80095350u);
    uVar1 = iVar8 + 0x800b9d7fU & 3;
    puVar2 = (u32 *)P((iVar8 + 0x800b9d7fU) - uVar1);
    *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | (*(u32 *)0x80095350u) >> ((((3 - uVar1) * 8)) & 31);
    *(u32 *)P(((u16 *)0x800B9D7Cu) + iVar9 * 0x3c) = uVar5;
    uVar1 = iVar8 + 0x800b9d83U & 3;
    puVar2 = (u32 *)P((iVar8 + 0x800b9d83U) - uVar1);
    *puVar2 = *puVar2 & -1 << ((((uVar1 + 1) * 8)) & 31) | uVar6 >> ((((3 - uVar1) * 8)) & 31);
    *(u32 *)P(((u16 *)0x800B9D80u) + iVar9 * 0x3c) = uVar6;
    memset(((u8 *)0x800B9D88u) + iVar8,'\0',0x50);
    *(short *)P(param_1 + 0x58) = sVar7;
    *(u16 *)P(param_1 + 0x5a) = *(u16 *)P(param_1 + 0x5a) & 0x7fff | 0x4000;
  }
  return iVar9;
}

/* PS1 0x80019BAC */
void func_80019BAC(int param_1)
{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  short sVar5;
  int *piVar6;
  u16 uVar7;
  int iVar8;
  int iVar9;
  if (*(short *)P(param_1 + 0x58) != -1) {
    uVar7 = 0;
    if (0 < (*(short *)0x80095394u)) {
      iVar2 = 0;
      do {
        sVar5 = (*(short *)0x80095394u) + -1;
        if ((((u32 *)0x800B9D60u))[(iVar2 >> 0x10) * 0x1e] == param_1) {
          piVar4 = ((u32 *)0x800B9D60u) + sVar5 * 0x1e;
          piVar1 = ((u32 *)0x800B9D60u) + (iVar2 >> 0x10) * 0x1e;
          (*(short *)0x80095394u) = sVar5;
          do {
            piVar6 = piVar1;
            piVar3 = piVar4;
            iVar2 = piVar3[1];
            iVar8 = piVar3[2];
            iVar9 = piVar3[3];
            *piVar6 = *piVar3;
            piVar6[1] = iVar2;
            piVar6[2] = iVar8;
            piVar6[3] = iVar9;
            piVar4 = piVar3 + 4;
            piVar1 = piVar6 + 4;
          } while (piVar4 != (int *)P(sVar5 * 0x78 + -0x7ff46230));
          iVar2 = piVar3[5];
          piVar6[4] = *piVar4;
          piVar6[5] = iVar2;
          *(u16 *)P((((u32 *)0x800B9D60u))[(short)uVar7 * 0x1e] + 0x58) = uVar7;
        }
        else {
          uVar7 = uVar7 + 1;
        }
        iVar2 = (u32)uVar7 << 0x10;
      } while ((short)uVar7 < (*(short *)0x80095394u));
    }
    *(u16 *)P(param_1 + 0x58) = 0xffff;
    *(u16 *)P(param_1 + 0x5a) = *(u16 *)P(param_1 + 0x5a) & 0x3fff;
  }
  return;
}

/* PS1 0x80019CB8 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
void func_80019CB8(void)
{
  u8 __frame[56] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  GsCOORDINATE2 *p_Var5;
  int iVar6;
  int iVar7;
  GsCOORDINATE2 *m;
  int iVar8;
  iVar8 = 0;
  if (0 < (short)(*(u16 *)0x80095394u)) {
    iVar3 = 0;
    do {
      iVar3 = iVar3 >> 0x10;
      m = (GsCOORDINATE2 *)P((((u32 *)0x800B9D60u))[iVar3 * 0x1e]);
      if ((m[1].coord.m[1][0] & 0x4000U) != 0) {
        memset(((u8 *)0x800B9D88u) + iVar3 * 0x78,'\0',0x50);
        (((u16 *)0x800B9D7Au))[iVar3 * 0x3c] = 0;
        p_Var5 = m->super;
        m[1].coord.m[1][0] = m[1].coord.m[1][0] & 0x7fff;
        if (p_Var5 == (GsCOORDINATE2 *)P((u8 *)0x80095BF8u)) {
          sVar1 = (((u16 *)0x800B9D76u))[iVar3 * 0x3c];
          (((u32 *)0x800B9D64u))[iVar3 * 0x1e] =
               (m->coord).t[0] + (int)(short)(((u16 *)0x800B9D74u))[iVar3 * 0x3c];
          sVar2 = (((u16 *)0x800B9D78u))[iVar3 * 0x3c];
          (((u32 *)0x800B9D68u))[iVar3 * 0x1e] = (m->coord).t[1] + (int)sVar1;
          (((u32 *)0x800B9D6Cu))[iVar3 * 0x1e] = (m->coord).t[2] + (int)sVar2;
        }
        else {
          GsGetLw(m,&FRAME(MATRIX, 0));
          GsSetLsMatrix(&FRAME(MATRIX, 0));
          RotTrans((SVECTOR *)P(((u16 *)0x800B9D74u) + iVar3 * 0x3c),
                   (VECTOR *)P(((u32 *)0x800B9D64u) + iVar3 * 0x1e),(s32 *)P(0x0));
        }
      }
      iVar8 = iVar8 + 1;
      iVar3 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < (int)(short)(*(u16 *)0x80095394u));
  }
  iVar8 = 0;
  if (0 < (short)(*(u16 *)0x80095394u)) {
    iVar3 = 0;
    do {
      iVar3 = iVar3 >> 0x10;
      iVar4 = iVar8 + 1;
      if (((*(u16 *)P((((u32 *)0x800B9D60u))[iVar3 * 0x1e] + 0x5a) & 0x4000) != 0) &&
         (iVar4 * 0x10000 < (int)((u32)(*(u16 *)0x80095394u) << 0x10))) {
        do {
          iVar7 = iVar4 * 0x10000 >> 0x10;
          if ((*(u16 *)P((((u32 *)0x800B9D60u))[iVar7 * 0x1e] + 0x5a) & 0x4000) != 0) {
            iVar6 = (((u32 *)0x800B9D68u))[iVar7 * 0x1e] - (((u32 *)0x800B9D68u))[iVar3 * 0x1e];
            if (iVar6 < 0) {
              iVar6 = -iVar6;
            }
            if (iVar6 <= (int)(short)(((u16 *)0x800B9D7Eu))[iVar3 * 0x3c] +
                         (int)(short)(((u16 *)0x800B9D7Eu))[iVar7 * 0x3c]) {
              iVar6 = (((u32 *)0x800B9D6Cu))[iVar7 * 0x1e] - (((u32 *)0x800B9D6Cu))[iVar3 * 0x1e];
              if (iVar6 < 0) {
                iVar6 = -iVar6;
              }
              if (iVar6 <= (int)(short)(((u16 *)0x800B9D80u))[iVar3 * 0x3c] +
                           (int)(short)(((u16 *)0x800B9D80u))[iVar7 * 0x3c]) {
                iVar6 = (((u32 *)0x800B9D64u))[iVar7 * 0x1e] - (((u32 *)0x800B9D64u))[iVar3 * 0x1e];
                if (iVar6 < 0) {
                  iVar6 = -iVar6;
                }
                if (iVar6 <= (int)(short)(((u16 *)0x800B9D7Cu))[iVar3 * 0x3c] +
                             (int)(short)(((u16 *)0x800B9D7Cu))[iVar7 * 0x3c]) {
                  (((u8 *)0x800B9D88u))[iVar7 + iVar3 * 0x78] = (((u8 *)0x800B9D82u))[iVar7 * 0x78] | 0x80;
                  (((u8 *)0x800B9D88u))[iVar3 + iVar7 * 0x78] = (((u8 *)0x800B9D82u))[iVar3 * 0x78] | 0x80;
                  iVar6 = (((u32 *)0x800B9D60u))[iVar3 * 0x1e];
                  *(u16 *)P(iVar6 + 0x5a) = *(u16 *)P(iVar6 + 0x5a) | 0x8000;
                  iVar6 = (((u32 *)0x800B9D60u))[iVar7 * 0x1e];
                  *(u16 *)P(iVar6 + 0x5a) = *(u16 *)P(iVar6 + 0x5a) | 0x8000;
                  (((u16 *)0x800B9D7Au))[iVar3 * 0x3c] = (((u16 *)0x800B9D7Au))[iVar3 * 0x3c] + 1;
                  (((u16 *)0x800B9D7Au))[iVar7 * 0x3c] = (((u16 *)0x800B9D7Au))[iVar7 * 0x3c] + 1;
                }
              }
            }
          }
          iVar4 = iVar4 + 1;
        } while (iVar4 * 0x10000 >> 0x10 < (int)(short)(*(u16 *)0x80095394u));
      }
      iVar8 = iVar8 + 1;
      iVar3 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < (int)(short)(*(u16 *)0x80095394u));
  }
  return;
}

/* PS1 0x80019FE8 */
int func_80019FE8(int param_1,u16 param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  iVar2 = (int)*(short *)P(param_1 + 0x58);
  if (iVar2 == -1) {
    return -1;
  }
  if ((*(u16 *)P(param_1 + 0x5a) & 0x4000) != 0) {
    iVar4 = 0;
    if ((int)((u32)param_2 << 0x10) < 0) {
      iVar3 = 0;
      if ((*(short *)0x80095394u) < 1) {
        return -1;
      }
      iVar1 = 0;
      do {
        param_2 = (u16)iVar3;
        if ((((u8 *)0x800B9D88u))[(iVar1 >> 0x10) + iVar2 * 0x78] != 0) {
          iVar4 = iVar4 + 1;
          if ((int)(short)(((u16 *)0x800B9D7Au))[iVar2 * 0x3c] < iVar4 * 0x10000 >> 0x10) {
            return -1;
          }
          if (((((u8 *)0x800B9D88u))[(iVar1 >> 0x10) + iVar2 * 0x78] & 0x40) == 0) break;
        }
        iVar3 = iVar3 + 1;
        param_2 = (u16)iVar3;
        iVar1 = iVar3 * 0x10000;
      } while (iVar3 * 0x10000 >> 0x10 < (int)(*(short *)0x80095394u));
    }
    iVar2 = (int)(short)param_2;
    if (iVar2 < (*(short *)0x80095394u)) {
      iVar3 = (int)*(short *)P(param_1 + 0x58);
      iVar4 = iVar2 + iVar3 * 0x78;
      if ((((u8 *)0x800B9D88u))[iVar4] != 0) {
        (((u8 *)0x800B9D88u))[iVar4] = (((u8 *)0x800B9D88u))[iVar4] | 0x40;
        (*(short *)0x80095B20u) = *(short *)P(((u32 *)0x800B9D64u) + iVar2 * 0x1e) -
                       *(short *)P(((u32 *)0x800B9D64u) + iVar3 * 0x1e);
        (*(u32 *)0x80095B28u) = (((u32 *)0x800B9D60u))[iVar2 * 0x1e];
        (*(short *)0x80095B22u) = *(short *)P(((u32 *)0x800B9D68u) + iVar2 * 0x1e) -
                       *(short *)P(((u32 *)0x800B9D68u) + iVar3 * 0x1e);
        (*(short *)0x80095B24u) = *(short *)P(((u32 *)0x800B9D6Cu) + iVar2 * 0x1e) -
                       *(short *)P(((u32 *)0x800B9D6Cu) + iVar3 * 0x1e);
        return iVar2;
      }
    }
  }
  return -1;
}

