/* MAIN.EXE: main()  (PS1 0x800158DC) */
#include "common.h"
#include "gen/main_funcs.h"
#include "gen/main_globals.h"
void dd_draw_far_characters(void);

void tenchu_main(void)
{
    s16 result;

    /* __main(): PsyQ runs the static constructors listed at 0x80011000 (.ctors); MAIN.EXE has one,
     * func_80031620, which fills the camera offset tables (0x80088074...) */
    func_80031620();
    { extern void psx_watch_init(void); psx_watch_init(); }   /* debugging: TENCHU_WATCH */
    g_adtPadRead = ADDR_func_8001A890;
    ResetCallback();
    InitPadAndMemCard();
    InitFileSystem(2);          /* data from CD */
    U8(D_8008C983) = 1;
    U32(D_80095AC8) = 0;
    InitGraphics();
    func_80018B24();
    while (S16(D_800953CC) != 0) {
        func_80028ADC(PTR(D_800BC410));
    }
    func_80019938();
    func_800317D8();
    func_8003C96C();
    func_80049B90();
    func_8004B574();
    func_800182B0();
    func_8004B3D0();
    func_8001576C();

    /* settings handed over from MENU.EXE in the shared block */
    S16(D_8009539E) = U8(D_8001005F);
    func_800399F4(U8(D_80010005), U8(D_80010004));

    /* debugging: TENCHU_FORCE_END=frame:result (1 = mission complete, -1 = game over) makes the mission
     * check report that result once, at that presented frame, to test the end-of-mission program flow */
    const char* forceEnd = getenv("TENCHU_FORCE_END");
    int forceFrame = forceEnd ? atoi(forceEnd) : 0;
    int forceResult = forceEnd && strchr(forceEnd, ':') ? atoi(strchr(forceEnd, ':') + 1) : 0;
    extern int g_tenchuFrame;

    for (;;) {
        func_8001A3D4();
        result = func_8004D2E4();
        if (forceResult != 0 && g_tenchuFrame >= forceFrame) {
            fprintf(stderr, "TENCHU_FORCE_END: mission result %d at frame %d\n", forceResult, g_tenchuFrame);
            result = (s16)forceResult;
            forceResult = 0;
        }
        if ((U32(D_80095AC8) & 1) == 0) {
            if (result == 1) {
                func_80051FAC();
            } else if (result == -1) {
                func_800547D4();
            }
        }
        func_80019CB8();
        func_80017804();
        func_8003104C();
        func_80028BD8();
        func_8003AE24();
        func_8003B3E4();
        func_80039210();
        func_8004952C();
        func_8004ADE8();
        func_8004C6DC();
        func_80028C9C();
        dd_draw_far_characters();   /* port: switched-off characters inside the longer draw distance */

        /* debug: show heap usage while the 0x100 button bit is held */
        if ((func_8001A774(0) & 0x100) != 0 && S16(D_8009535C) == 0) {
            FntPrint(s_fmtFreeMemory, Mem_GetFreeTotal(), Mem_GetLargestFree());
        }
        if (S16(D_8009535C) != 1 && (U32(D_80095AC8) & 1) != 0) {
            FntFlush(-1);
        }
        func_80016660(-2);
    }
}
