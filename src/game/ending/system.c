/* ENDING.EXE: main(), start-up and the functions the drafts could not express (hand-ported). */
#include "common.h"
#include "gen/ending_globals.h"

/* PS1 0x80013ACC (MENU 0x80013C10): graphics start-up (libgs, 3D view, debug font) */
void ending_80013ACC(void)
{
    ResetGraph(3);
    GsInitGraph(0x140, 0xf0, 4, 1, 0);
    GsDefDispBuff(0, 0, 0, 0xf0);
    GsInit3D();
    GsInitCoordinate2(NULL, (GsCOORDINATE2*)0x8004F1E0u);
    ending_80013E50((u32*)0x8004F1E0u);
    M16(0x8006F2B0u) = 0x810c;                          /* GsFOGPARAM */
    M32(0x8006F2B4u) = 0x2f282e0;
    M8(0x8006F2BAu) = 0;
    M8(0x8006F2B9u) = 0;
    M8(0x8006F2B8u) = 0;
    GsSetFogParam((GsFOGPARAM*)0x8006F2B0u);
    GsSetLightMode(0);
    GsSetAmbient(0x800, 0x800, 0x800);
    GsSetProjection(300);                              /* a0 = 0x12C (Ghidra lost the argument) */
    M32(0x8006F2C0u) = 0;                               /* GsRVIEW2 */
    M32(0x8006F2C4u) = 0;
    M32(0x8006F2C8u) = 0xfffffc18;
    M32(0x8006F2CCu) = 0;
    M32(0x8006F2D0u) = 0;
    M32(0x8006F2D4u) = 0;
    M32(0x8006F2D8u) = 0;
    M32(0x8006F2DCu) = 0x8004F1E0u;
    GsSetRefView2((GsRVIEW2*)0x8006F2C0u);
    GsSetNearClip(0);
    ending_8001C88C(0x3c0, 0x100);
    ending_8001C800(-0xa0, -0x68, 0x140, 0xd0, 0, 0x400);
    M32(0x8004F26Cu) = 0xb;
    M32(0x8004F258u) = 0xb;
    M32(0x8004F25Cu) = 0x8006F2E0u;
    M32(0x8004F270u) = 0x800712E0u;
}

/* PS1 0x800171D4 (MENU 0x80017318): controllers and memory card (as MAIN's InitPadAndMemCard) */
void ending_800171D4(void)
{
    MemCardInit(0);
    MemCardStart();
    memset((void*)0x80073A00u, 0, 0x44);
    memset((void*)0x80073A48u, 0, 0x60);
    PadInitDirect((u8*)0x80073A00u, (u8*)0x80073A22u);
    PadStartCom();
    /* setting kept in the shared block: put controller 1 in analog mode */
    if (M8(0x80010047u) & 1) {
        for (int i = 15; i > 0; i--) VSync(0);
        PadSetMainMode(0, 1, 0);
    }
}

/* PS1 0x80018FF8 (MENU 0x800247B8): one character of the font as a textured quad (code page: 0x20-0xBF, 0xC0-0xFF
 * accented letters drawn a little higher) */
void ending_80018FF8(void* ot, short x, short y, u32 ch)
{
    u32 q[7];                                /* the glyph template at 0x80084B30, PS1 layout */
    u8* p = P(A(GsGetWorkBase()));
    GsSetWorkBase((PACKET*)(p + 0x34));
    u32 c = ch & 0xff, k = c;
    short dy;

    if (c == 0x92) k = 0x27;                 /* right quote -> apostrophe */
    int high = 0xbf < k;
    if (0x1f < k) k -= 0x20;
    if (high) k -= 0x40;
    memcpy(q, (void*)0x80084B30u, sizeof q);
    u16 col = (u16)k;
    if ((int)k < 0) k += 0xf;
    q[2] = 0x100003;
    q[1] = CONCAT22((s16)(q[1] >> 16) + (short)((int)k >> 4) * 0x10, (s16)q[1] + (col & 0xf) * 3);
    if (0x1f < c - 0xc0 || (dy = -4, c == 199)) {
        if (c - 0xe0 < 0x20) dy = c == 0xe7 ? 3 : -2;
        else dy = 0;
    }
    ending_80016520((u16*)q, (int)A(p), x, (short)(y + dy));
    AddPrim(ot, p);
}

/* PS1 0x8001CACC (MENU 0x80025CDC): Acquire's debug message box (AdtPrintf, as MAIN's in src/game/main/adt.c): "%#" prefix: no
 * wait, "%$": short. On the PS1 it draws the text over the screen and, without a prefix, waits for a button.
 * On PC the message goes to stderr. The drafted callers pass up to three PS1 words: %s arguments are PS1
 * addresses. */
void ending_8001CACC(char *fmt, u32 a1, u32 a2, u32 a3)
{
    u32 args[3] = { a1, a2, a3 };
    int n = 0;
    char spec[16];

    if (M32(0x8004F178u) == ADDR_ending_8001C7E4) fmt = (char*)"*** AdtInit not called ***";
    if (MS32(0x80046A68u) == 1) return;                 /* messages disabled */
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

/* PS1 0x80018930 (like MENU 0x80018AEC): fade in (step per frame), hold `frames` frames or until a button,
 * fade out, wait until the buttons are released. The screen is drawn by the code address at 0x8004F1C4. */
void ending_80018930(int step, int frames)
{
    u32 state = 0;
    int level = 0x80, held = 0;

    SetDispMask(1);
    for (;;) {
        ending_80013C18();
        PSX_CALL(void, (int), M32(0x8004F1C4u))(0);
        ending_80018790((u16)level);
        if (state == 1) {
            if (frames < ++held) state = 2;
        } else if (state == 0) {
            level -= step;
            if (level < 1) { level = 0; state = 1; held = 0; }
        } else if (state == 2) {
            level += step;
            if (0x7f < level) { level = 0x80; state = 3; held = 0; }
        }
        ending_80013C94(0);
        if (state != 2 && (ending_8001767C(0) & 0xf0) != 0) state = 2;
        if (state == 3) {
            while (ending_8001767C(0) != 0) {}
            ending_80018BE4();
            SetDispMask(0);
            return;
        }
    }
}

/* PS1 0x8001A75C: ENDING.EXE's main(): the ending of the character's story, credits, then "continue?":
 * yes -> MAIN (next game, shared-block flag 0x48 bit 0), no -> MENU */
void ending_main(void)
{
    RECT r;
    u32 cont = 0;

    /* __main(): ENDING.EXE has no static constructors */
    M32(0x8004F178u) = ADDR_ending_8001767C;
    ResetCallback();
    ending_800171D4();
    ending_800156B0(2);                      /* data from CD */
    CdInit();
    M8(0x800468ABu) = 1;
    SetDispMask(0);
    ending_80018250();
    ending_80013ACC();
    r.w = 0x280; r.x = 0; r.y = 0; r.h = 0x200;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    ending_80018DF4();
    ending_8001917C(0xc);
    ending_8001A908(M8(0x80010004u), 0);     /* the character's ending */
    ending_8001917C(0xd);
    ending_8001A908(2, 1);                   /* credits */
    cont = ending_8001AB90();                /* continue? */
    GsInitGraph2(0x140, 0xf0, 4, 1, 0);
    GsInit3D();
    ending_80018BE4();
    SetDispMask(0);
    if ((cont & 0xffff) == 0) {
        M8(0x80010006u) = 0xff;
        Ending_RunProgram(0x10);
    } else {
        M8(0x80010048u) |= 1;
        Ending_RunProgram(0x11);
    }
}

/* PS1 0x80018D14: read an EXE with CdReadExec and start it with Exec. On PC: psx_exec_program(). */
void Ending_LoadExec(char* path, u32 stack, u32 stackSize)
{
    printf("reading exec %s\n", path);
    psx_exec_program(path, stack, stackSize);
}
