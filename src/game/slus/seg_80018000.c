/* SLUS_007.06 0x80018000-0x8001A000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/slus_globals.h"

/* PS1 0x80018000 */
int slus_80018000(int param_1,u32 param_2)
{
  int iVar1;
  int iVar2;
  u32 uVar3;
  uVar3 = 0;
  if (param_1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = ((int)*(short *)P(param_1 + 2) << 0x14) >> 0x10;
    if (0 < iVar1) {
      iVar2 = 0;
      do {
        if (((int)*(short *)P((iVar2 >> 0x10) * 0x20 + *(int *)P(param_1 + 4) + 0x834) ==
             (int)(param_2 << 0x10) >> 0x14) && ((uVar3 & 0xf) == (param_2 & 0xf))) {
          return iVar2 >> 0x10;
        }
        uVar3 = uVar3 + 1;
        iVar2 = uVar3 * 0x10000;
      } while ((int)(uVar3 * 0x10000) >> 0x10 < iVar1);
    }
    iVar1 = -1;
  }
  return iVar1;
}

/* PS1 0x80018098 */
int slus_80018098(char *param_1)
{
  int iVar1;
  u32 *puVar2;
  int iVar3;
  GsIMAGE GStack_28;
  puVar2 = slus_800155A8(param_1);
  slus_80015110((int)puVar2,&GStack_28);
  slus_80014EE4((int)puVar2);
  iVar3 = slus_80014A18((u16 *)P(&GStack_28),0x140,0xf0);
  iVar1 = (u32)*(u16 *)P(iVar3 + 0x26) * (u32)*(u16 *)P(iVar3 + 0x28);
  while (iVar1 = iVar1 + -1, -1 < iVar1) {
    *(short *)P(iVar1 * 2 + *(int *)P(iVar3 + 0x3c)) = (short)iVar1;
  }
  *(u16 *)P(iVar3 + 0x40) = 2;
  return iVar3;
}

/* PS1 0x8001855C */
void slus_8001855C(void)
{
  slus_80013714();
  slus_80013790(2);
  slus_80013714();
  slus_80013790(2);
  return;
}

/* PS1 0x80018594 */
void slus_80018594(void)
{
  return;
}

/* PS1 0x8001859C */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 slus_8001859C(char *param_1)
{
  u8 __frame[2064] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  u32 *puVar1;
  int fd;
  u32 uVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  u32 *ppcVar6;  /* was T**: elements are PS1 addresses */
  u32 *ppcVar7;  /* was T**: elements are PS1 addresses */
  u32 *puVar8;
  char *apcStack_800 [508];
  fd = PCopen(param_1,0,0);
  if (fd == -1) {
    uVar2 = 0;
  }
  else {
    PCread(fd,FRAME_ARR(char, 16, 0),0x800);
    printf(((char *)0x80011870u /* "xf = %x\n" */),FRAME_ARR(char, 16, 0));
    printf(((char *)0x8001187Cu /* "t_addr = %x, t_size = %x\n" */),apcStack_800[2],apcStack_800[3]);
    PCread(fd,apcStack_800[2],(int)apcStack_800[3]);
    printf(((char *)0x80011898u /* "read ok\n" */));
    ppcVar7 = apcStack_800;
    puVar1 = (u32 *)P(0x80081c88);
    do {
      puVar8 = puVar1;
      ppcVar6 = ppcVar7;
      pcVar3 = ppcVar6[1];
      pcVar4 = ppcVar6[2];
      pcVar5 = ppcVar6[3];
      *puVar8 = *ppcVar6;
      puVar8[1] = pcVar3;
      puVar8[2] = pcVar4;
      puVar8[3] = pcVar5;
      ppcVar7 = ppcVar6 + 4;
      puVar1 = puVar8 + 4;
    } while (ppcVar7 != apcStack_800 + 0xc);
    pcVar3 = ppcVar6[5];
    pcVar4 = ppcVar6[6];
    puVar8[4] = *ppcVar7;
    puVar8[5] = pcVar3;
    puVar8[6] = pcVar4;
    uVar2 = 0x80081c88;
  }
  return uVar2;
}

/* PS1 0x8001871C */
void Slus_SetRunTarget(int param_1,u32 param_2,u32 param_3)
{
  char cVar1;
  char *pcVar2;
  int iVar3;
  pcVar2 = (char *)P(param_1 + 6);
  (*(u32 *)0x80100000u) = 0xdef0c0de;
  iVar3 = 0;
  cVar1 = *pcVar2;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    (((u8 *)0x80100004u))[iVar3] = cVar1;
    iVar3 = iVar3 + 1;
    cVar1 = *pcVar2;
  }
  (((u8 *)0x80100004u))[iVar3] = 0;
  (*(u32 *)0x80100054u) = param_2;
  (*(u32 *)0x80100058u) = param_3;
  return;
}

/* PS1 0x80018C00 */
void slus_80018C00(char *param_1)
{
  char cVar1;
  cVar1 = *param_1;
  while (cVar1 != '\0') {
    cVar1 = toupper(*param_1);
    *param_1 = cVar1;
    param_1 = param_1 + 1;
    cVar1 = *param_1;
  }
  return;
}

/* PS1 0x80018C54 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 slus_80018C54(int *param_1,char *param_2)
{
  u8 __frame[96] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int bVar1;
  u32 uVar2;
  u32 uVar3;
  CdlFILE *pCVar4;
  u32 extraout_var = 0;  /* upper bytes of the return register */
  int iVar5;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  slus_80019020(param_1);
  uVar2 = strlen(param_2);
  if (uVar2 < 0x4c) {
    strcpy(FRAME_ARR(char, 80, 0),param_2);
    strcat(FRAME_ARR(char, 80, 0),((u8 *)0x8004C2F4u));
    uVar3 = 0;
    pCVar4 = slus_800195E0(FRAME_ARR(char, 80, 0));
    *param_1 = (int)pCVar4;
    if (pCVar4 == (CdlFILE *)P(0x0)) {
      slus_80019DC8(((char *)0x80011908u /* "AfsOpenVolume: %s open err\n" */),FRAME_ARR(char, 80, 0),in_a2,in_a3);
      uVar3 = 1;
    }
    else {
      bVar1 = slus_80018D2C(param_1);
      if (CONCAT31(extraout_var,bVar1) == 0) {
        iVar5 = slus_80018DE8(param_1);
        if (iVar5 == 0) {
          uVar3 = 0;
        }
        else {
          slus_80019DC8(((char *)0x80011940u /* "AfsOpenVolume: Entry error" */),uVar3,in_a2,in_a3);
          uVar3 = 3;
        }
      }
      else {
        slus_80019DC8(((char *)0x80011924u /* "AfsOpenVolume: Header error" */),uVar3,in_a2,in_a3);
        uVar3 = 2;
      }
    }
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}

/* PS1 0x80018D2C */
/*CHECK 9 stack locals placed at their PS1 frame offsets (a local address escapes) */
int slus_80018D2C(u32 *param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  slus_80019724(*param_1,0,0);
  slus_80019A38((CdlLOC *)P(*param_1),FRAME_ARR(char, 12, 0),0x28);
  iVar1 = strcmp(FRAME_ARR(char, 12, 0),((char *)0x8001195Cu /* "AFS_VOL_200" */));
  if (iVar1 == 0) {
    param_1[4] = (u32)FRAME(u8, 12) << 0x18 | (u32)FRAME(u8, 13) << 0x10 | (u32)FRAME(u8, 14) << 8 |
                 (u32)FRAME(u8, 15);
    param_1[1] = 0;
    param_1[2] = (u32)FRAME(u8, 16) << 0x18 | (u32)FRAME(u8, 17) << 0x10 | (u32)FRAME(u8, 18) << 8 |
                 (u32)FRAME(u8, 19);
  }
  return iVar1 != 0;
}

/* PS1 0x80018DE8 */
u32 slus_80018DE8(u32 *param_1)
{
  u32 uVar1;
  u32 *puVar2;
  u32 *puVar3;
  char *pcVar4;
  u32 *in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  u8 *puVar5;
  u32 *puVar6;
  u32 *puVar7;
  u32 uVar8;
  if (param_1[4] == 0) {
    slus_80019DC8(((char *)0x8001196Cu /* "AfsGetEntry: empty index" */),in_a1,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    puVar2 = slus_80012D48(param_1[4] * 0x24);
    if (puVar2 == (u32 *)P(0x0)) {
      slus_80019DC8(((char *)0x80011988u /* "AfsGetEnty: memory not enough!" */),in_a1,in_a2,in_a3);
      slus_80013174(0);
      uVar1 = 1;
    }
    else {
      puVar3 = slus_80012D48(param_1[4] * 0x24);
      uVar1 = 0;
      if (puVar3 == (u32 *)P(0x0)) {
        pcVar4 = ((char *)0x800119A8u /* "AfsGetEntry: memory not enough!" */);
LAB_80018ea0:
        slus_80019DC8(pcVar4,in_a1,uVar1,in_a3);
        uVar1 = 1;
      }
      else {
        uVar8 = 0;
        slus_80019724(*param_1,param_1[2],0);
        slus_80019A38((CdlLOC *)P(*param_1),(u8 *)P(puVar3),param_1[4] * 0x24);
        uVar1 = 0;
        if (param_1[4] != 0) {
          puVar5 = (u8 *)P((int)puVar3 + 1);
          puVar6 = puVar2;
          puVar7 = puVar3;
          do {
            in_a1 = puVar7 + 4;
            uVar1 = 0x13;
            *(u16 *)P(puVar6) = CONCAT11(puVar5[1],puVar5[2]);
            puVar6[1] = (u32)(u8)puVar5[3] << 0x18 | (u32)(u8)puVar5[4] << 0x10 |
                        (u32)(u8)puVar5[5] << 8 | (u32)(u8)puVar5[6];
            puVar6[2] = (u32)(u8)puVar5[0xb] << 0x18 | (u32)(u8)puVar5[0xc] << 0x10 |
                        (u32)(u8)puVar5[0xd] << 8 | (u32)(u8)puVar5[0xe];
            in_a3 = (u32)(u8)puVar5[9] << 8;
            puVar6[3] = (u32)(u8)puVar5[7] << 0x18 | (u32)(u8)puVar5[8] << 0x10 | in_a3 |
                        (u32)(u8)puVar5[10];
            strncpy((char *)P(puVar6 + 4),(char *)P(in_a1),0x13);
            *(u8 *)P((int)puVar6 + 0x23) = 0;
            if (CONCAT11((char)*puVar7,*puVar5) != 0x4958) {
              pcVar4 = ((char *)0x800119C8u /* "Illigal index data\n" */);
              goto LAB_80018ea0;
            }
            puVar5 = puVar5 + 0x24;
            puVar7 = puVar7 + 9;
            *(u8 *)P((int)puVar6 + 0x23) = 0;
            uVar8 = uVar8 + 1;
            puVar6 = puVar6 + 9;
          } while (uVar8 < (u32)param_1[4]);
          uVar1 = param_1[4];
        }
        param_1[3] = puVar2;
        param_1[5] = uVar1;
        slus_80013174((int)puVar3);
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}

/* PS1 0x80019020 */
void slus_80019020(u32 *param_1)
{
  u32 *puVar1;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  *param_1 = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[3] = 0;
  puVar1 = slus_80012D48(0x3c);
  param_1[6] = puVar1;
  if (puVar1 == (u32 *)P(0x0)) {
    slus_80019DC8(((char *)0x800119DCu /* "AfsInit: not enough memory!" */),in_a1,in_a2,in_a3);
  }
  else {
    memset((u8 *)P(puVar1),'\0',0x3c);
  }
  return;
}

/* PS1 0x80019088 */
int * slus_80019088(int param_1,char *param_2)
{
  int iVar1;
  u32 uVar2;
  char *pcVar3;
  int *piVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  uVar5 = 1;
  iVar1 = slus_80019320(param_1,param_2,1);
  uVar2 = 0;
  if (iVar1 == 0) {
    pcVar3 = ((char *)0x800119F8u /* "AfsOpen: %s not found\n" */);
  }
  else {
    piVar4 = ((int *)P(*(u32 *)P(param_1 + 0x18)));
    do {
      uVar2 = uVar2 + 1;
      if (*piVar4 == 0) {
        piVar4[2] = iVar1;
        piVar4[1] = 0;
        *piVar4 = 1;
        return piVar4;
      }
      piVar4 = piVar4 + 6;
    } while (uVar2 < 5);
    pcVar3 = ((char *)0x80011A10u /* "AfsOpen: no more handle\n[%s]" */);
  }
  slus_80019DC8(pcVar3,param_2,uVar5,in_a3);
  return (int *)P(0x0);
}

/* PS1 0x80019128 */
u32 slus_80019128(u32 *param_1)
{
  u32 uVar1;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_1 == (u32 *)P(0x0)) {
    slus_80019DC8(((char *)0x80011A30u /* "AfsClose: invalid handle" */),in_a1,in_a2,in_a3);
    uVar1 = 0xffffffff;
  }
  else {
    *param_1 = 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* PS1 0x80019160 */
u32 slus_80019160(u32 param_1,int param_2)
{
  u32 uVar1;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_2 == 0) {
    slus_80019DC8(((char *)0x80011A4Cu /* "AfsFileSize: invalid handle" */),0,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    uVar1 = *(u32 *)P(*(int *)P(param_2 + 8) + 8);
  }
  return uVar1;
}

/* PS1 0x800191A0 */
int slus_800191A0(u32 *param_1,int param_2,u8 *param_3,int param_4)
{
  u32 uVar1;
  if (param_2 == 0) {
    slus_80019DC8(((char *)0x80011A68u /* "AfsRead: invalid handle" */),0,param_3,param_4);
    param_4 = 0;
  }
  else {
    slus_80019724(*param_1,*(int *)P(*(int *)P(param_2 + 8) + 4) + *(int *)P(param_2 + 4),0);
    uVar1 = *(u32 *)P(*(int *)P(param_2 + 8) + 8);
    if ((uVar1 < (u32)(param_4 + *(int *)P(param_2 + 4))) &&
       (param_4 = uVar1 - *(int *)P(param_2 + 4), param_4 == 0)) {
      param_4 = 0;
    }
    else {
      slus_80019A38((CdlLOC *)P(*param_1),param_3,param_4);
      *(int *)P(param_2 + 4) = *(int *)P(param_2 + 4) + param_4;
    }
  }
  return param_4;
}

/* PS1 0x80019268 */
u32 slus_80019268(int param_1,char *param_2,u16 param_3)
{
  int iVar1;
  int iVar2;
  u32 uVar3;
  uVar3 = 0;
  if (*(int *)P(param_1 + 0x10) != 0) {
    iVar2 = 0;
    do {
      iVar1 = strncmp(param_2,(char *)P(*(int *)P(param_1 + 0xc) + iVar2 + 0x10),0x14);
      if ((iVar1 == 0) && ((param_3 & *(u16 *)P(iVar2 + *(int *)P(param_1 + 0xc))) != 0)) {
        return uVar3;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x24;
    } while (uVar3 < *(u32 *)P(param_1 + 0x10));
  }
  return 0xffffffff;
}

/* PS1 0x80019320 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int slus_80019320(int param_1,char *param_2,u16 param_3)
{
  u8 __frame[440] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  strncpy(FRAME_ARR(char, 199, 0),param_2,199);
  pcVar3 = FRAME_ARR(char, 199, 0);
  FRAME(u8, 199) = 0;
  if (FRAME_ARR(char, 199, 0)[0] != '\0') {
    do {
      cVar1 = toupper(*pcVar3);
      *pcVar3 = cVar1;
      pcVar3 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
  }
  iVar6 = 0;
  if (FRAME_ARR(char, 199, 0)[0] != '\0') {
    pcVar3 = FRAME_ARR(char, 199, 0);
    do {
      uVar5 = 0;
      if (*pcVar3 == '\\') {
        *pcVar3 = '\0';
        if (*(int *)P(param_1 + 0x10) != 0) {
          iVar4 = 0;
          do {
            iVar2 = strncmp(FRAME_ARR(char, 199, 0),(char *)P(*(int *)P(param_1 + 0xc) + iVar4 + 0x10),0x14);
            if ((iVar2 == 0) && ((*(u16 *)P(iVar4 + *(int *)P(param_1 + 0xc)) & 2) != 0))
            goto LAB_80019434;
            uVar5 = uVar5 + 1;
            iVar4 = iVar4 + 0x24;
          } while (uVar5 < *(u32 *)P(param_1 + 0x10));
        }
        uVar5 = 0xffffffff;
LAB_80019434:
        if ((int)uVar5 < 0) goto LAB_80019504;
        strcpy(FRAME_ARR(char, 200, 200),FRAME_ARR(char, 199, 0) + iVar6 + 1);
        sprintf(FRAME_ARR(char, 199, 0),((char *)0x80011A80u /* "@%d_%.195s" */),uVar5,FRAME_ARR(char, 200, 200));
        iVar6 = 0;
      }
      else {
        iVar6 = iVar6 + 1;
      }
      pcVar3 = FRAME_ARR(char, 199, 0) + iVar6;
    } while (FRAME_ARR(char, 199, 0)[iVar6] != '\0');
  }
  uVar5 = 0;
  if (*(int *)P(param_1 + 0x10) != 0) {
    iVar6 = 0;
    do {
      iVar4 = strncmp(FRAME_ARR(char, 199, 0),(char *)P(*(int *)P(param_1 + 0xc) + iVar6 + 0x10),0x14);
      if ((iVar4 == 0) && ((param_3 & *(u16 *)P(iVar6 + *(int *)P(param_1 + 0xc))) != 0))
      goto LAB_800194fc;
      uVar5 = uVar5 + 1;
      iVar6 = iVar6 + 0x24;
    } while (uVar5 < *(u32 *)P(param_1 + 0x10));
  }
  uVar5 = 0xffffffff;
LAB_800194fc:
  if ((int)uVar5 < 0) {
LAB_80019504:
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)P(param_1 + 0xc) + uVar5 * 0x24;
  }
  return iVar6;
}

/* PS1 0x80019554 */
void slus_80019554(void)
{
  int iVar1;
  int iVar2;
  iVar2 = 9;
  iVar1 = -0x7ff7d818;
  do {
    *(u32 *)P(iVar1 + 0x18) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + -0x20;
  } while (-1 < iVar2);
  return;
}

/* PS1 0x8001957C */
void slus_8001957C(u_char param_1,u_char *param_2,u_char *param_3)
{
  int iVar1;
  while (iVar1 = CdControlB(param_1,param_2,param_3), iVar1 == 0) {
    VSync(0);
  }
  return;
}

/* PS1 0x800196EC */
u32 slus_800196EC(int param_1)
{
  u32 uVar1;
  if (param_1 == 0) {
    puts(((char *)0x80011AC8u /* "close:invalid handle" */));
    uVar1 = 0xffffffff;
  }
  else {
    *(u32 *)P(param_1 + 0x18) = 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* PS1 0x800197C8 */
u32 slus_800197C8(int param_1)
{
  u32 uVar1;
  if (param_1 == 0) {
    puts(((char *)0x80011AF8u /* "cd_tell:invalid handle" */));
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = *(u32 *)P(param_1 + 0x1c);
  }
  return uVar1;
}

/* PS1 0x80019800 */
u32 slus_80019800(int param_1)
{
  u32 uVar1;
  if (param_1 == 0) {
    puts(((char *)0x80011B10u /* "cd_getsize:invalid handle" */));
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = *(u32 *)P(param_1 + 4);
  }
  return uVar1;
}

/* PS1 0x80019A14 */
void slus_80019A14(u8 *param_1,int param_2,int param_3)
{
  slus_80019838(param_1,param_2,0,param_3 << 0xb);
  return;
}

/* PS1 0x80019AE0 */
u32 slus_80019AE0(void)
{
  return 0;
}

/* PS1 0x80019AE8 */
u32 slus_80019AE8(u32 param_1)
{
  u32 uVar1;
  uVar1 = (*(u32 *)0x80043C5Cu);
  (*(u32 *)0x80043C5Cu) = param_1;
  return uVar1;
}

/* PS1 0x80019AFC */
void slus_80019AFC(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  FntOpen(param_1,param_2,param_3,param_4,param_5,param_6);
  (*(int *)0x80043C3Cu) = param_1;
  (*(int *)0x80043C40u) = param_2;
  (*(int *)0x80043C44u) = param_3;
  (*(int *)0x80043C48u) = param_4;
  (*(int *)0x80043C4Cu) = param_5;
  (*(int *)0x80043C50u) = param_6;
  return;
}

/* PS1 0x80019B88 */
void slus_80019B88(int param_1,int param_2)
{
  FntLoad(param_1,param_2);
  (*(int *)0x80043C54u) = param_1;
  (*(int *)0x80043C58u) = param_2;
  return;
}

/* PS1 0x80019BCC */
void slus_80019BCC(DRAWENV *param_1)
{
  int iVar1;
  u8 uVar2;
  int iVar3;
  DRAWENV DStack_90;
  DISPENV DStack_30;
  SetDispMask(1);
  DrawSync(0);
  param_1[1].tpage = (u_short)(*(int *)0x80043C54u);
  iVar1 = (*(int *)0x80043C58u);
  param_1[1].isbg = '@';
  param_1[1].r0 = '\0';
  param_1[1].g0 = '\0';
  iVar3 = (*(int *)0x80043C58u);
  param_1[1].b0 = '\x01';
  (*(u8 *)P((u8 *)P((int *)0x80043C58u) + 0)) = (u8)iVar1;
  (*(u8 *)P((u8 *)P((int *)0x80043C58u) + 1)) = SUB41(iVar1,1);
  uVar2 = (*(u8 *)P((u8 *)P((int *)0x80043C58u) + 1));
  param_1[1].dtd = (u8)(*(int *)0x80043C58u);
  (*(int *)0x80043C58u) = iVar3;
  param_1[1].dfe = uVar2;
  StoreImage((RECT *)P(&param_1[1].tpage),&param_1[1].dr_env.tag);
  DrawSync(0);
  GetDrawEnv(param_1);
  GetDispEnv((DISPENV *)P(param_1 + 1));
  SetDefDrawEnv(&DStack_90,0,0,0x140,0xf0);
  SetDefDispEnv(&DStack_30,0,0,0x140,0xf0);
  PutDrawEnv(&DStack_90);
  PutDispEnv(&DStack_30);
  FntLoad((*(int *)0x80043C54u),(*(int *)0x80043C58u));
  FntOpen(0x20,0x20,0x100,0xb0,0,0x200);
  *(u8 *)P((int)param_1[0x165].dr_env.code + 0xf) = 5;
                    /* Possible PsyQ macro: setPolyF4() */
  *(u8 *)P((int)param_1[0x165].dr_env.code + 0x13) = 0x28;
  *(u16 *)P(param_1[0x165].dr_env.code + 5) = 0x20;
  *(u16 *)P((int)param_1[0x165].dr_env.code + 0x16) = 0x20;
  *(u16 *)P((int)param_1[0x165].dr_env.code + 0x1a) = 0x20;
  *(u16 *)P(param_1[0x165].dr_env.code + 7) = 0x20;
  *(u16 *)P((int)param_1[0x165].dr_env.code + 0x1e) = 0xd0;
  *(u16 *)P((int)param_1[0x165].dr_env.code + 0x22) = 0xd0;
  *(u8 *)P(param_1[0x165].dr_env.code + 4) = 1;
  *(u8 *)P((int)param_1[0x165].dr_env.code + 0x11) = 1;
  *(u16 *)P(param_1[0x165].dr_env.code + 6) = 0x120;
  *(u16 *)P(param_1[0x165].dr_env.code + 8) = 0x120;
  *(u8 *)P((int)param_1[0x165].dr_env.code + 0x12) = 100;
  return;
}

/* PS1 0x80019D34 */
void slus_80019D34(DRAWENV *param_1)
{
  FntLoad((*(int *)0x80043C54u),(*(int *)0x80043C58u));
  FntOpen((*(int *)0x80043C3Cu),(*(int *)0x80043C40u),(*(int *)0x80043C44u),(*(int *)0x80043C48u),(*(int *)0x80043C4Cu),(*(int *)0x80043C50u));
  LoadImage((RECT *)P(&param_1[1].tpage),&param_1[1].dr_env.tag);
  DrawSync(0);
  PutDrawEnv(param_1);
  PutDispEnv((DISPENV *)P(param_1 + 1));
  return;
}

