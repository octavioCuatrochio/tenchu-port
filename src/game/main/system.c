/* MAIN.EXE: start-up of controllers and memory card */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x8001A994 */
void InitPadAndMemCard(void)
{
    MemCardInit(0);
    MemCardStart();
    memset(g_padRecvBuf, 0, 0x44);
    memset(D_800BC328, 0, 0x70);
    PadInitDirect((u8*)g_padRecvBuf, (u8*)g_padRecvBuf + 0x22);
    PadStartCom();

    /* setting carried over from the menu (shared block): put controller 1 in analog mode */
    if (U8(D_80010047) & 1) {
        for (int i = 15; i > 0; i--) VSync(0);
        PadSetMainMode(0, 1, 0);
    }
}

/* PS1 0x80018868: where game data comes from.
 * mode & 3: 2 = CD-ROM (retail, the only one on PC); 1 = dev-kit 8 MB RAM disk ("ACQUREMEMORYDISK"
 * at 0x807F0000); 0 = dev-kit PC file server. */
void InitFileSystem(u32 mode)
{
    S32(g_fsMode) = mode;
    S32(D_80095370) = 0;
    switch (mode & 3) {
    case 2:
        CdInit();
        Cd_InitHandles();
        AfsOpenVolume(&g_dataVolume, "TENCHU\\DATA");
        break;
    default:
        fprintf(stderr, "InitFileSystem: dev-kit mode %u is not supported on PC\n", mode & 3);
        break;
    }
}

/* PS1 0x8005CBA8: load another program of the game (MENU / MAIN / ENDING) and run it.
 * The PS1 reads the EXE with CdReadExec, gives it a stack (stackAddr, stackSize) and calls Exec; the
 * shared block at 0x80010000 carries the state across. On PC the switch goes through psx_exec_program(). */
void func_8005CBA8(char* path, u32 stackAddr, u32 stackSize)
{
    printf("reading exec %s\n", path);
    psx_exec_program(path, stackAddr, stackSize);
}
