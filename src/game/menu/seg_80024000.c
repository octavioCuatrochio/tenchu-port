/* MENU.EXE 0x80024000-0x80026000: drafted by tools/g2c.py from Ghidra, then fixed by hand. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x800241DC */
void menu_800241DC(int *param_1,u16 param_2)
{
  u16 uVar1;
  u16 uVar2;
  u16 uVar3;
  int iVar4;
  int iVar5;
  void *pp;
  int iVar6;
  int iVar7;
  iVar7 = 0;
  iVar5 = *param_1;
  uVar1 = *(u16 *)P(param_1 + 3);
  uVar2 = *(u16 *)P((int)param_1 + 0x12);
  uVar3 = *(u16 *)P(param_1 + 4);
  if (uVar2 != 0) {
    iVar4 = 0;
    do {
      iVar6 = 0;
      if (uVar3 != 0) {
        pp = (void *)P(iVar5 + (u32)uVar1 * (iVar4 >> 0x10) * 0x28);
        do {
          GsSortPoly(pp,((GsOT *)P(P(*(u32 *)0x80059810u))),param_2);
          iVar6 = iVar6 + 1;
          pp = (void *)P((int)pp + 0x28);
        } while (iVar6 * 0x10000 >> 0x10 < (int)(u32)uVar3);
      }
      iVar7 = iVar7 + 1;
      iVar4 = iVar7 * 0x10000;
    } while (iVar7 * 0x10000 >> 0x10 < (int)(u32)uVar2);
  }
  return;
}

/* PS1 0x800242E4 */
void menu_800242E4(int *param_1)
{
  if (param_1 != (int *)P(0x0)) {
    if (*param_1 != 0) {
      menu_800137BC(*param_1);
    }
    menu_800137BC((int)param_1);
  }
  return;
}

/* PS1 0x8002432C */
u16 * menu_8002432C(u8 *param_1,short param_2)
{
  u8 bVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  (*(short *)0x80092738u) = (u16)param_1[4] * 0x14;
  (*(short *)0x8009273Au) = (u16)param_1[3] * 5;
  (*(short *)0x8009273Cu) = (u16)param_1[5] * -0x1e;
  bVar1 = param_1[2];
  sVar4 = 400;
  if (bVar1 != 0) {
    sVar4 = 300;
  }
  if (param_2 == 8) {
    sVar2 = (u16)bVar1 * 0x28;
  }
  else {
    sVar2 = (u16)bVar1 * 0x14;
  }
  (*(short *)0x8009273Eu) = sVar4 - sVar2;
  if ((*(short *)0x8009273Eu) < 0) {
    (*(short *)0x8009273Eu) = 0;
  }
  (*(short *)0x80092740u) = (*(short *)0x8009273Eu) + (*(short *)0x8009273Cu) + (*(short *)0x80092738u) + (*(short *)0x8009273Au);
  iVar3 = (int)(*(short *)0x80092740u);
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  (*(u16 *)0x80092742u) = (u16)(iVar3 / 100);
  if (4 < (iVar3 / 100) * 0x10000 >> 0x10) {
    (*(u16 *)0x80092742u) = 4;
  }
  if ((u32)*param_1 + (u32)param_1[1] == 0) {
    memset((u8 *)P((short *)0x80092738u),'\0',0xc);
  }
  return ((short *)0x80092738u);
}

/* PS1 0x80024490 */
int menu_80024490(u16 param_1,short param_2)
{
  u16 uVar1;
  int iVar2;
  u8 *puVar3;
  u16 *puVar4;
  short *psVar5;
  u16 *puVar6;
  short *psVar7;
  int iVar8;
  u32 *ppuVar9;  /* was T**: elements are PS1 addresses */
  iVar8 = 0xb;
  if (param_2 != 0) {
    puVar6 = ((u16 *)0x8009281Eu);
    puVar4 = ((u16 *)0x8009281Cu);
    do {
      uVar1 = *puVar4;
      puVar4 = puVar4 + -1;
      iVar8 = iVar8 + -1;
      *puVar6 = uVar1;
      puVar6 = puVar6 + -1;
    } while (0 < iVar8);
    (*(u16 *)0x80092808u) = param_1;
    if ((*(u32 *)0x80051008u) != (u8 *)P(0x0)) {
      ppuVar9 = ((u32 *)0x80051008u);
      puVar3 = (*(u32 *)0x80051008u);
      do {
        iVar8 = 0;
        if (*(short *)P(puVar3 + 2) == -1) {
LAB_80024550:
          iVar8 = 0xb;
          puVar6 = ((u16 *)0x8009281Eu);
          puVar4 = ((u16 *)0x8009281Cu);
          do {
            uVar1 = *puVar4;
            puVar4 = puVar4 + -1;
            iVar8 = iVar8 + -1;
            *puVar6 = uVar1;
            puVar6 = puVar6 + -1;
          } while (0 < iVar8);
          (*(u16 *)0x80092808u) = 0;
          return (int)*(short *)P(*ppuVar9);
        }
        psVar7 = ((u16 *)0x80092808u);
        psVar5 = (short *)P(puVar3 + 2);
        do {
          iVar2 = iVar8 << 1;
          if (*psVar5 != *psVar7) goto LAB_8002453c;
          psVar5 = psVar5 + 1;
          psVar7 = psVar7 + 1;
          iVar8 = iVar8 + 1;
        } while (*psVar5 != -1);
        iVar2 = iVar8 * 2;
LAB_8002453c:
        if (*(short *)P(iVar2 + (int)(puVar3 + 2)) == -1) goto LAB_80024550;
        ppuVar9 = ppuVar9 + 1;
        puVar3 = *ppuVar9;
      } while (puVar3 != (u8 *)P(0x0));
    }
  }
  return 0;
}

/* PS1 0x800245B4 */
void menu_800245B4(void)
{
  int iVar1;
  GsIMAGE GStack_28;
  iVar1 = menu_80015CD8(((char *)0x8001211Cu /* "K:\\WORK\\CDIMAGE\\IMAGE\\" */),((char *)0x80012134u /* "font.tim" */));
  menu_80015758(iVar1,&GStack_28);
  menu_8001552C(iVar1);
  menu_80024608(&GStack_28.pmode);
  return;
}

/* PS1 0x80024608 */
void menu_80024608(u32 *param_1)
{
  (*(u32 *)0x80092820u) = *param_1;
  (*(u32 *)0x80092824u) = param_1[1];
  (*(u32 *)0x80092828u) = param_1[2];
  (*(u32 *)0x8009282Cu) = param_1[3];
  (*(u32 *)0x80092830u) = param_1[4];
  (*(u32 *)0x80092834u) = param_1[5];
  (*(u32 *)0x80092838u) = param_1[6];
  return;
}

/* PS1 0x80024654 */
int menu_80024654(u8 *param_1)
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
    iVar4 = iVar4 + (u32)*(u8 *)P(uVar3 + 0x80051068);
    bVar1 = *param_1;
  }
  return iVar4;
}

/* PS1 0x800246C8 */
void menu_800246C8(void *param_1,int param_2,int param_3,u8 *param_4)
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
      menu_800247B8(param_1,(short)iVar5,(short)param_3,(u32)*param_4);
      uVar4 = (u32)*param_4;
      if (uVar4 == 0x92) {
        uVar4 = 0x27;
      }
      bVar2 = 0xbf < uVar4;
      if (0x1f < uVar4) {
        uVar4 = uVar4 - 0x20;
      }
      pbVar3 = (u8 *)P(uVar4 + 0x80051068);
      if (bVar2) {
        pbVar3 = (u8 *)P(uVar4 + 0x80051028);
      }
      iVar5 = iVar5 + (u32)*pbVar3;
    }
    param_4 = param_4 + 1;
    bVar1 = *param_4;
  }
  return;
}

/* PS1 0x8002493C */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 menu_8002493C(char *param_1)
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
    printf(((char *)0x80012140u /* "xf = %x\n" */),FRAME_ARR(char, 16, 0));
    printf(((char *)0x8001214Cu /* "t_addr = %x, t_size = %x\n" */),apcStack_800[2],apcStack_800[3]);
    PCread(fd,apcStack_800[2],(int)apcStack_800[3]);
    printf(((char *)0x80012168u /* "read ok\n" */));
    ppcVar7 = apcStack_800;
    puVar1 = (u32 *)P(0x80092840);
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
    uVar2 = 0x80092840;
  }
  return uVar2;
}

/* PS1 0x80024ABC */
void Menu_SetRunTarget(int param_1,u32 param_2,u32 param_3)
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

/* PS1 0x80024B14 */
void menu_80024B14(char *param_1)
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

/* PS1 0x80024B68 */
/*CHECK 1 stack locals placed at their PS1 frame offsets (a local address escapes) */
u32 menu_80024B68(int *param_1,char *param_2)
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
  menu_80024F34(param_1);
  uVar2 = strlen(param_2);
  if (uVar2 < 0x4c) {
    strcpy(FRAME_ARR(char, 80, 0),param_2);
    strcat(FRAME_ARR(char, 80, 0),((u8 *)0x800597D4u));
    uVar3 = 0;
    pCVar4 = menu_800254F4(FRAME_ARR(char, 80, 0));
    *param_1 = (int)pCVar4;
    if (pCVar4 == (CdlFILE *)P(0x0)) {
      menu_80025CDC(((char *)0x80012180u /* "AfsOpenVolume: %s open err\n" */),FRAME_ARR(char, 80, 0),in_a2,in_a3);
      uVar3 = 1;
    }
    else {
      bVar1 = menu_80024C40(param_1);
      if (CONCAT31(extraout_var,bVar1) == 0) {
        iVar5 = menu_80024CFC(param_1);
        if (iVar5 == 0) {
          uVar3 = 0;
        }
        else {
          menu_80025CDC(((char *)0x800121B8u /* "AfsOpenVolume: Entry error" */),uVar3,in_a2,in_a3);
          uVar3 = 3;
        }
      }
      else {
        menu_80025CDC(((char *)0x8001219Cu /* "AfsOpenVolume: Header error" */),uVar3,in_a2,in_a3);
        uVar3 = 2;
      }
    }
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}

/* PS1 0x80024C40 */
/*CHECK 9 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80024C40(u32 *param_1)
{
  u8 __frame[48] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  menu_80025638(*param_1,0,0);
  menu_8002594C((CdlLOC *)P(*param_1),FRAME_ARR(char, 12, 0),0x28);
  iVar1 = strcmp(FRAME_ARR(char, 12, 0),((char *)0x800121D4u /* "AFS_VOL_200" */));
  if (iVar1 == 0) {
    param_1[4] = (u32)FRAME(u8, 12) << 0x18 | (u32)FRAME(u8, 13) << 0x10 | (u32)FRAME(u8, 14) << 8 |
                 (u32)FRAME(u8, 15);
    param_1[1] = 0;
    param_1[2] = (u32)FRAME(u8, 16) << 0x18 | (u32)FRAME(u8, 17) << 0x10 | (u32)FRAME(u8, 18) << 8 |
                 (u32)FRAME(u8, 19);
  }
  return iVar1 != 0;
}

/* PS1 0x80024CFC */
u32 menu_80024CFC(u32 *param_1)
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
    menu_80025CDC(((char *)0x800121E4u /* "AfsGetEntry: empty index" */),in_a1,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    puVar2 = menu_80013390(param_1[4] * 0x24);
    if (puVar2 == (u32 *)P(0x0)) {
      menu_80025CDC(((char *)0x80012200u /* "AfsGetEnty: memory not enough!" */),in_a1,in_a2,in_a3);
      menu_800137BC(0);
      uVar1 = 1;
    }
    else {
      puVar3 = menu_80013390(param_1[4] * 0x24);
      uVar1 = 0;
      if (puVar3 == (u32 *)P(0x0)) {
        pcVar4 = ((char *)0x80012220u /* "AfsGetEntry: memory not enough!" */);
LAB_80024db4:
        menu_80025CDC(pcVar4,in_a1,uVar1,in_a3);
        uVar1 = 1;
      }
      else {
        uVar8 = 0;
        menu_80025638(*param_1,param_1[2],0);
        menu_8002594C((CdlLOC *)P(*param_1),(u8 *)P(puVar3),param_1[4] * 0x24);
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
              pcVar4 = ((char *)0x80012240u /* "Illigal index data\n" */);
              goto LAB_80024db4;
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
        menu_800137BC((int)puVar3);
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}

/* PS1 0x80024F34 */
void menu_80024F34(u32 *param_1)
{
  u32 *puVar1;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  *param_1 = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[3] = 0;
  puVar1 = menu_80013390(0x3c);
  param_1[6] = puVar1;
  if (puVar1 == (u32 *)P(0x0)) {
    menu_80025CDC(((char *)0x80012254u /* "AfsInit: not enough memory!" */),in_a1,in_a2,in_a3);
  }
  else {
    memset((u8 *)P(puVar1),'\0',0x3c);
  }
  return;
}

/* PS1 0x80024F9C */
int * menu_80024F9C(int param_1,char *param_2)
{
  int iVar1;
  u32 uVar2;
  char *pcVar3;
  int *piVar4;
  u32 uVar5;
  u32 in_a3 = 0;  /*CHECK register input*/
  uVar5 = 1;
  iVar1 = menu_80025234(param_1,param_2,1);
  uVar2 = 0;
  if (iVar1 == 0) {
    pcVar3 = ((char *)0x80012270u /* "AfsOpen: %s not found\n" */);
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
    pcVar3 = ((char *)0x80012288u /* "AfsOpen: no more handle\n[%s]" */);
  }
  menu_80025CDC(pcVar3,param_2,uVar5,in_a3);
  return (int *)P(0x0);
}

/* PS1 0x8002503C */
u32 menu_8002503C(u32 *param_1)
{
  u32 uVar1;
  u32 in_a1 = 0;  /*CHECK register input*/
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_1 == (u32 *)P(0x0)) {
    menu_80025CDC(((char *)0x800122A8u /* "AfsClose: invalid handle" */),in_a1,in_a2,in_a3);
    uVar1 = 0xffffffff;
  }
  else {
    *param_1 = 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* PS1 0x80025074 */
u32 menu_80025074(u32 param_1,int param_2)
{
  u32 uVar1;
  u32 in_a2 = 0;  /*CHECK register input*/
  u32 in_a3 = 0;  /*CHECK register input*/
  if (param_2 == 0) {
    menu_80025CDC(((char *)0x800122C4u /* "AfsFileSize: invalid handle" */),0,in_a2,in_a3);
    uVar1 = 0;
  }
  else {
    uVar1 = *(u32 *)P(*(int *)P(param_2 + 8) + 8);
  }
  return uVar1;
}

/* PS1 0x800250B4 */
int menu_800250B4(u32 *param_1,int param_2,u8 *param_3,int param_4)
{
  u32 uVar1;
  if (param_2 == 0) {
    menu_80025CDC(((char *)0x800122E0u /* "AfsRead: invalid handle" */),0,param_3,param_4);
    param_4 = 0;
  }
  else {
    menu_80025638(*param_1,*(int *)P(*(int *)P(param_2 + 8) + 4) + *(int *)P(param_2 + 4),0);
    uVar1 = *(u32 *)P(*(int *)P(param_2 + 8) + 8);
    if ((uVar1 < (u32)(param_4 + *(int *)P(param_2 + 4))) &&
       (param_4 = uVar1 - *(int *)P(param_2 + 4), param_4 == 0)) {
      param_4 = 0;
    }
    else {
      menu_8002594C((CdlLOC *)P(*param_1),param_3,param_4);
      *(int *)P(param_2 + 4) = *(int *)P(param_2 + 4) + param_4;
    }
  }
  return param_4;
}

/* PS1 0x8002517C */
u32 menu_8002517C(int param_1,char *param_2,u16 param_3)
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

/* PS1 0x80025234 */
/*CHECK 3 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80025234(int param_1,char *param_2,u16 param_3)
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
            goto LAB_80025348;
            uVar5 = uVar5 + 1;
            iVar4 = iVar4 + 0x24;
          } while (uVar5 < *(u32 *)P(param_1 + 0x10));
        }
        uVar5 = 0xffffffff;
LAB_80025348:
        if ((int)uVar5 < 0) goto LAB_80025418;
        strcpy(FRAME_ARR(char, 200, 200),FRAME_ARR(char, 199, 0) + iVar6 + 1);
        sprintf(FRAME_ARR(char, 199, 0),((char *)0x800122F8u /* "@%d_%.195s" */),uVar5,FRAME_ARR(char, 200, 200));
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
      goto LAB_80025410;
      uVar5 = uVar5 + 1;
      iVar6 = iVar6 + 0x24;
    } while (uVar5 < *(u32 *)P(param_1 + 0x10));
  }
  uVar5 = 0xffffffff;
LAB_80025410:
  if ((int)uVar5 < 0) {
LAB_80025418:
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)P(param_1 + 0xc) + uVar5 * 0x24;
  }
  return iVar6;
}

/* PS1 0x80025468 */
void menu_80025468(void)
{
  int iVar1;
  int iVar2;
  iVar2 = 9;
  iVar1 = -0x7ff6d660;
  do {
    *(u32 *)P(iVar1 + 0x18) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + -0x20;
  } while (-1 < iVar2);
  return;
}

/* PS1 0x80025490 */
void menu_80025490(u_char param_1,u_char *param_2,u_char *param_3)
{
  int iVar1;
  while (iVar1 = CdControlB(param_1,param_2,param_3), iVar1 == 0) {
    VSync(0);
  }
  return;
}

/* PS1 0x80025928 */
void menu_80025928(u8 *param_1,int param_2,int param_3)
{
  menu_8002574C(param_1,param_2,0,param_3 << 0xb);
  return;
}

/* PS1 0x800259F4 */
u32 menu_800259F4(void)
{
  return 0;
}

/* PS1 0x800259FC */
u32 menu_800259FC(u32 param_1)
{
  u32 uVar1;
  uVar1 = (*(u32 *)0x80051168u);
  (*(u32 *)0x80051168u) = param_1;
  return uVar1;
}

/* PS1 0x80025A10 */
void menu_80025A10(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  FntOpen(param_1,param_2,param_3,param_4,param_5,param_6);
  (*(int *)0x80051148u) = param_1;
  (*(int *)0x8005114Cu) = param_2;
  (*(int *)0x80051150u) = param_3;
  (*(int *)0x80051154u) = param_4;
  (*(int *)0x80051158u) = param_5;
  (*(int *)0x8005115Cu) = param_6;
  return;
}

/* PS1 0x80025A9C */
void menu_80025A9C(int param_1,int param_2)
{
  FntLoad(param_1,param_2);
  (*(int *)0x80051160u) = param_1;
  (*(int *)0x80051164u) = param_2;
  return;
}

/* PS1 0x80025AE0 */
void menu_80025AE0(DRAWENV *param_1)
{
  int iVar1;
  u8 uVar2;
  int iVar3;
  DRAWENV DStack_90;
  DISPENV DStack_30;
  SetDispMask(1);
  DrawSync(0);
  param_1[1].tpage = (u_short)(*(int *)0x80051160u);
  iVar1 = (*(int *)0x80051164u);
  param_1[1].isbg = '@';
  param_1[1].r0 = '\0';
  param_1[1].g0 = '\0';
  iVar3 = (*(int *)0x80051164u);
  param_1[1].b0 = '\x01';
  (*(u8 *)P((u8 *)P((int *)0x80051164u) + 0)) = (u8)iVar1;
  (*(u8 *)P((u8 *)P((int *)0x80051164u) + 1)) = SUB41(iVar1,1);
  uVar2 = (*(u8 *)P((u8 *)P((int *)0x80051164u) + 1));
  param_1[1].dtd = (u8)(*(int *)0x80051164u);
  (*(int *)0x80051164u) = iVar3;
  param_1[1].dfe = uVar2;
  StoreImage((RECT *)P(&param_1[1].tpage),&param_1[1].dr_env.tag);
  DrawSync(0);
  GetDrawEnv(param_1);
  GetDispEnv((DISPENV *)P(param_1 + 1));
  SetDefDrawEnv(&DStack_90,0,0,0x140,0xf0);
  SetDefDispEnv(&DStack_30,0,0,0x140,0xf0);
  PutDrawEnv(&DStack_90);
  PutDispEnv(&DStack_30);
  FntLoad((*(int *)0x80051160u),(*(int *)0x80051164u));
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

/* PS1 0x80025C48 */
void menu_80025C48(DRAWENV *param_1)
{
  FntLoad((*(int *)0x80051160u),(*(int *)0x80051164u));
  FntOpen((*(int *)0x80051148u),(*(int *)0x8005114Cu),(*(int *)0x80051150u),(*(int *)0x80051154u),(*(int *)0x80051158u),(*(int *)0x8005115Cu));
  LoadImage((RECT *)P(&param_1[1].tpage),&param_1[1].dr_env.tag);
  DrawSync(0);
  PutDrawEnv(param_1);
  PutDispEnv((DISPENV *)P(param_1 + 1));
  return;
}

/* PS1 0x80025F4C */
/*CHECK 7 stack locals placed at their PS1 frame offsets (a local address escapes) */
int menu_80025F4C(u32 *param_1,char *param_2,u32 param_3,char *param_4)
{
  u8 __frame[64] __attribute__((aligned(8)));   /* PS1 stack frame layout */
  int iVar1;
  int iVar2;
  u32 *puVar3;
  u32 unaff_s0 = 0;  /*CHECK a register the caller left: 0 assumed*/
  iVar1 = strlen(param_4);
  iVar2 = 0;
  if ((u32)(iVar1 << 1) <= param_3) {
    iVar1 = 0;
    puVar3 = FRAME_ARR(u32, 4, 0);
    do {
      iVar1 = iVar1 + 1;
      *puVar3 = *param_1;
      puVar3 = puVar3 + 1;
      param_1 = param_1 + 1;
    } while (iVar1 < 10);
    iVar2 = sprintf(param_2,param_4,FRAME_ARR(u32, 4, 0)[0],FRAME_ARR(u32, 4, 0)[1],FRAME_ARR(u32, 4, 0)[2],FRAME_ARR(u32, 4, 0)[3],FRAME(u32, 16),
                    FRAME(u32, 20),FRAME(u32, 24),FRAME(u32, 28),FRAME(u32, 32),FRAME(u32, 36),unaff_s0);
  }
  return iVar2;
}

