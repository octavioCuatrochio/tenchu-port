/* SLUS_007.06: main(), start-up and the functions the drafts could not express (hand-ported). */
#include "common.h"
#include "gen/slus_globals.h"

/* PS1 0x800135C8 (ENDING 0x80013ACC): graphics start-up (libgs, 3D view, debug font) */
void slus_800135C8(void)
{
    ResetGraph(3);
    GsInitGraph(0x140, 0xf0, 4, 1, 0);
    GsDefDispBuff(0, 0, 0, 0xf0);
    GsInit3D();
    GsInitCoordinate2(NULL, (GsCOORDINATE2*)0x8004C378u);
    slus_8001394C((u32*)0x8004C378u);
    M16(0x8006C448u) = 0x810c;                          /* GsFOGPARAM */
    M32(0x8006C44Cu) = 0x2f282e0;
    M8(0x8006C452u) = 0;
    M8(0x8006C451u) = 0;
    M8(0x8006C450u) = 0;
    GsSetFogParam((GsFOGPARAM*)0x8006C448u);
    GsSetLightMode(0);
    GsSetAmbient(0x800, 0x800, 0x800);
    GsSetProjection(300);                              /* a0 = 0x12C (Ghidra lost the argument) */
    M32(0x8006C458u) = 0;                               /* GsRVIEW2 */
    M32(0x8006C45Cu) = 0;
    M32(0x8006C460u) = 0xfffffc18;
    M32(0x8006C464u) = 0;
    M32(0x8006C468u) = 0;
    M32(0x8006C46Cu) = 0;
    M32(0x8006C470u) = 0;
    M32(0x8006C474u) = 0x8004C378u;
    GsSetRefView2((GsRVIEW2*)0x8006C458u);
    GsSetNearClip(0);
    slus_80019B88(0x3c0, 0x100);
    slus_80019AFC(-0xa0, -0x68, 0x140, 0xd0, 0, 0x400);
    M32(0x8004C404u) = 0xb;
    M32(0x8004C3F0u) = 0xb;
    M32(0x8004C3F4u) = 0x8006C478u;
    M32(0x8004C408u) = 0x8006E478u;
}

/* PS1 0x80016CD0 (ENDING 0x800171D4): controllers and memory card (as MAIN's InitPadAndMemCard) */
void slus_80016CD0(void)
{
    MemCardInit(0);
    MemCardStart();
    memset((void*)0x80070B98u, 0, 0x44);
    memset((void*)0x80070BE0u, 0, 0x60);
    PadInitDirect((u8*)0x80070B98u, (u8*)0x80070BBAu);
    PadStartCom();
    /* setting kept in the shared block: put controller 1 in analog mode */
    if (M8(0x80010047u) & 1) {
        for (int i = 15; i > 0; i--) VSync(0);
        PadSetMainMode(0, 1, 0);
    }
}

/* PS1 0x80019DC8 (ENDING 0x8001CACC): Acquire's debug message box (AdtPrintf, as MAIN's in src/game/main/adt.c): "%#" prefix: no
 * wait, "%$": short. On the PS1 it draws the text over the screen and, without a prefix, waits for a button.
 * On PC the message goes to stderr. The drafted callers pass up to three PS1 words: %s arguments are PS1
 * addresses. */
void slus_80019DC8(char *fmt, u32 a1, u32 a2, u32 a3)
{
    u32 args[3] = { a1, a2, a3 };
    int n = 0;
    char spec[16];

    if (M32(0x8004C30Cu) == ADDR_slus_80019AE0) fmt = (char*)"*** AdtInit not called ***";
    if (MS32(0x80043C5Cu) == 1) return;                 /* messages disabled */
    if (fmt[0] == '%' && (fmt[1] == '#' || fmt[1] == '$')) fmt += 2;
    fputs("[Adt] ", stderr);
    for (const char* p = fmt; *p; p++) {
        if (*p != '%') { fputc(*p, stderr); continue; }
        const char* q = p + 1;
        while (*q && strchr("-+ #0123456789.lh", *q)) q++;
        if (!*q) break;
        if (*q == '%') { fputc('%', stderr); p = q; continue; }
        int len = (int)(q - p + 1);
        if (len >= (int)sizeof spec) len = sizeof spec - 1;
        memcpy(spec, p, len); spec[len] = 0;
        u32 v = n < 3 ? args[n++] : 0;
        if (*q == 's') fprintf(stderr, spec, v ? (char*)P(v) : "(null)");
        else fprintf(stderr, spec, (int)v);
        p = q;
    }
    fputc('\n', stderr);
}

/* PS1 0x80018694 (ENDING 0x80018D14): read an EXE with CdReadExec and start it with Exec. On PC: psx_exec_program(). */
void Slus_LoadExec(char* path, u32 stack, u32 stackSize)
{
    printf("reading exec %s\n", path);
    psx_exec_program(path, stack, stackSize);
}

/* PS1 0x800183EC: play a 24-bit logo movie until frame `frames`, or (if skippable) a new press of Start or a
 * face button (game pad word, byte-swapped: mask 0x8F0). The first frame's buttons never skip (previous
 * pad starts at 0xFFFF): a button still held from before the movie does not count. */
void slus_800183EC(char *path, int frames, short skippable)
{
    RECT r;
    u16 prev = 0xffff, pad;
    int frame;

    SetDispMask(0);
    GsInitGraph2(0x140, 0xf0, 4, 0, 1);
    SsSetMVol(0x7f, 0x7f);
    r.w = 0x1e0; r.x = 0; r.y = 0; r.h = 0x200;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    slus_8001751C(path, 0, 0, 0x1c0);
    SetDispMask(1);
    for (;;) {
        frame = slus_80017634();
        VSync(0);
        GsSwapDispBuff();
        pad = skippable != 0 ? slus_80017178(0) : 0;
        if (frame >= frames) break;
        if (prev == 0 && (pad & 0x8f0) != 0) break;
        prev = pad;
    }
    SsSetMVol(0, 0);
    slus_800176DC();
    slus_8001855C();
    GsInitGraph2(0x140, 0xf0, 4, 1, 0);
    GsInit3D();
    slus_8001855C();
    SetDispMask(0);
}

/* PS1 0x80018774: SLUS_007.06's main(): the logo movies (Activision, Sony Music Entertainment), then MENU */
void slus_main(void)
{
    RECT r;

    /* __main(): no static constructors */
    M8(0x8001005Au) = 0x7f;                  /* movie volume */
    M8(0x80010048u) = 0;                     /* MENU initialises the shared block (first start) */
    M32(0x8004C30Cu) = ADDR_slus_80017178;
    ResetCallback();
    slus_80016CD0();
    slus_800151AC(2);                        /* data from CD */
    CdInit();
    M8(0x80043B97u) = 1;
    SetDispMask(0);
    slus_800135C8();
    slus_80017D0C();
    r.w = 0x280; r.x = 0; r.y = 0; r.h = 0x200;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    slus_800183EC((char*)"\\TENCHU\\MOVIE\\ACT_US1.STR", 0xd2, 1);
    slus_800183EC((char*)"\\TENCHU\\MOVIE\\SME.STR", 0x127, 1);
    Slus_RunProgram(0x10);
}
