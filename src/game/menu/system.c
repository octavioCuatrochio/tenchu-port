/* MENU.EXE: main(), start-up and the functions the drafts could not express (hand-ported). */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x80014360 (__builtin_delete, C++ operator delete): the menu heap's free */
static void menu_builtin_delete(int p)
{
    if (p != 0) menu_800137BC(p);
}

/* PS1 0x80013C10: graphics start-up (libgs, 3D view, debug font) */
void menu_80013C10(void)
{
    ResetGraph(3);
    GsInitGraph(0x140, 0xf0, 4, 1, 0);
    GsDefDispBuff(0, 0, 0, 0xf0);
    GsInit3D();
    GsInitCoordinate2(NULL, (GsCOORDINATE2*)0x800599C0u);
    menu_80013F94((u32*)0x800599C0u);
    M16(0x80079A90u) = 0x810c;                          /* GsFOGPARAM */
    M32(0x80079A94u) = 0x2f282e0;
    M8(0x80079A9Au) = 0;
    M8(0x80079A99u) = 0;
    M8(0x80079A98u) = 0;
    GsSetFogParam((GsFOGPARAM*)0x80079A90u);
    GsSetLightMode(0);
    GsSetAmbient(0x800, 0x800, 0x800);
    GsSetProjection(300);                              /* a0 = 0x12C (Ghidra lost the argument) */
    M32(0x80079AA0u) = 0;                               /* GsRVIEW2 */
    M32(0x80079AA4u) = 0;
    M32(0x80079AA8u) = 0xfffffc18;
    M32(0x80079AACu) = 0;
    M32(0x80079AB0u) = 0;
    M32(0x80079AB4u) = 0;
    M32(0x80079AB8u) = 0;
    M32(0x80079ABCu) = 0x800599C0u;
    GsSetRefView2((GsRVIEW2*)0x80079AA0u);
    GsSetNearClip(0);
    menu_80025A9C(0x3c0, 0x100);
    menu_80025A10(-0xa0, -0x68, 0x140, 0xd0, 0, 0x400);
    M32(0x80059A4Cu) = 0xb;
    M32(0x80059A38u) = 0xb;
    M32(0x80059A3Cu) = 0x80079AC0u;
    M32(0x80059A50u) = 0x8007BAC0u;
}

/* PS1 0x80017318: controllers and memory card (as MAIN's InitPadAndMemCard) */
void menu_80017318(void)
{
    MemCardInit(0);
    MemCardStart();
    memset((void*)0x8007E1E0u, 0, 0x44);
    memset((void*)0x8007E228u, 0, 0x60);
    PadInitDirect((u8*)0x8007E1E0u, (u8*)0x8007E202u);
    PadStartCom();
    /* setting kept in the shared block: put controller 1 in analog mode */
    if (M8(0x80010047u) & 1) {
        for (int i = 15; i > 0; i--) VSync(0);
        PadSetMainMode(0, 1, 0);
    }
}

/* PS1 0x80018AEC: fade in (step per frame), hold `frames` frames or until a button, fade out.
 * The screen is drawn each frame by the code address kept at 0x8005983C. */
void menu_80018AEC(int step, int frames)
{
    u16 pad, prev = 0xffff;
    u32 state = 0;
    int level = 0x80, held = 0;

    SetDispMask(1);
    for (;;) {
        menu_80013D5C();
        PSX_CALL(void, (int), M32(0x8005983Cu))(0);
        menu_8001894C((u16)level);
        if (state == 1) {
            if (frames < ++held) state = 2;
        } else if (state == 0) {
            level -= step;
            if (level < 1) { level = 0; state = 1; held = 0; }
        } else if (state == 2) {
            level += step;
            if (0x7f < level) { level = 0x80; state = 3; held = 0; }
        }
        menu_80013DD8(0);
        pad = menu_8001778C(0);
        if (state != 2 && prev == 0 && (pad & 0x8f0) != 0) state = 2;
        prev = pad;
        if (state == 3) {
            menu_80018DB8();
            SetDispMask(0);
            return;
        }
    }
}

/* PS1 0x800192BC: title screen models: load (0) or release (else) */
void menu_800192BC(short release)
{
    GsIMAGE tim;
    int i, model;
    u32* objs = (u32*)0x8008F310u;          /* 4 GsCOORDINATE2* (menu_8001417C objects) */
    u32* sprites = (u32*)0x80059858u;       /* 2 sprite objects (menu_80014CFC) */

    if (release == 0) {
        M32(0x80079AB4u) = 0;
        M32(0x80079AB0u) = 0;
        M32(0x80079AACu) = 0;
        M32(0x80079AA4u) = 0;
        M32(0x80079AA0u) = 0;
        M32(0x80079AA8u) = 0xfffffc18;
        GsSetRefView2((GsRVIEW2*)0x80079AA0u);
        model = menu_800167AC((short*)P(M32(0x80059844u)), 2);
        menu_8001558C(model);
        model = menu_800167AC((short*)P(M32(0x80059844u)), 4);
        objs[0] = A(menu_8001417C(model));
        u32* o = P(objs[0]);
        o[0x19] |= 0x40000000;
        o[8] = 3000;
        o[7] = 0x244;
        menu_80013F94(o);
        model = menu_800167AC((short*)P(M32(0x80059844u)), 3);
        menu_8001558C(model);
        model = menu_800167AC((short*)P(M32(0x80059844u)), 5);
        for (i = 1; i < 4; i++) {
            u32 obj = A(menu_8001417C(model));
            objs[i] = obj;
            M32(obj + 100) |= 0x40000000;
            M32(obj + 0x20) = 0xc1c;
            MS32(obj + 0x1c) = (i - 2) * 10 + 0x24e;
            menu_80013F94(P(obj));
        }
        model = menu_800167AC((short*)P(M32(0x80059840u)), 8);
        menu_80015758(model, &tim);
        menu_8001558C(model);
        sprites[0] = A(menu_80014CFC(NULL, (u16*)&tim));
        ((GsCOORDINATE2*)P(sprites[0]))[1].coord.t[0] |= 0x60000000;
        model = menu_800167AC((short*)P(M32(0x80059840u)), 9);
        menu_80015758(model, &tim);
        menu_8001558C(model);
        sprites[1] = A(menu_80014CFC(NULL, (u16*)&tim));
        ((GsCOORDINATE2*)P(sprites[1]))[1].coord.t[0] |= 0x50000000;
    } else {
        for (i = 0; i < 4; i++) menu_builtin_delete((int)objs[i]);
        for (i = 0; i < 2; i++) menu_800137BC((int)sprites[i]);
    }
}

/* PS1 0x800247B8: one character of the menu font as a textured quad (code page: 0x20-0xBF, 0xC0-0xFF
 * accented letters drawn a little higher) */
void menu_800247B8(void* ot, short x, short y, u32 ch)
{
    u32 q[7];                                /* the glyph template at 0x80092820, PS1 layout */
    u8* p = P(A(GsGetWorkBase()));
    GsSetWorkBase((PACKET*)(p + 0x34));
    u32 c = ch & 0xff, k = c;
    short dy;

    if (c == 0x92) k = 0x27;                 /* right quote -> apostrophe */
    int high = 0xbf < k;
    if (0x1f < k) k -= 0x20;
    if (high) k -= 0x40;
    memcpy(q, (void*)0x80092820u, sizeof q);
    u16 col = (u16)k;
    if ((int)k < 0) k += 0xf;
    q[2] = 0x100003;
    q[1] = CONCAT22((s16)(q[1] >> 16) + (short)((int)k >> 4) * 0x10, (s16)q[1] + (col & 0xf) * 3);
    if (0x1f < c - 0xc0 || (dy = -4, c == 199)) {
        if (c - 0xe0 < 0x20) dy = c == 0xe7 ? 3 : -2;
        else dy = 0;
    }
    menu_80016664((u16*)q, (int)A(p), x, (short)(y + dy));
    AddPrim(ot, p);
}

/* PS1 0x80022358: MENU.EXE's main() */
void menu_main(void)
{
    RECT r;
    short sel;
    int ret, demo = -2;
    char* movie;
    int frames;

    /* __main(): MENU.EXE has no static constructors */
    if (M8(0x80010048u) == 0 || MS32(0x80010000u) != 0x19980722) {
        menu_80020FD8();                     /* first start: initialise the shared block */
    }
    M32(0x800597ECu) = ADDR_menu_8001778C;
    ResetCallback();
    menu_80017318();
    menu_800157F4(2);                        /* data from CD */
    CdInit();
    M8(0x8004EDABu) = 1;
    menu_80018338();
    SetDispMask(0);
    menu_80013C10();
    r.w = 0x280; r.x = 0; r.y = 0; r.h = 0x200;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    menu_80013D5C();
    menu_8001894C(0x80);
    menu_80013DD8(0);
    menu_800187F8(0, 9);
    if (M8(0x80010048u) == 0) {
        demo = -1;
        menu_80022680();                     /* first start only */
    }
    M8(0x80010048u) |= 2;
    for (;;) {
        VSync(2);
        /* attract mode: the opening and the demo movies in turn (none when coming back from a mission) */
        demo = ((short)demo + 1) % 9;
        movie = NULL; frames = 0x1bd;
        switch ((demo + 1) & 0xffff) {
        case 1: case 4: case 7: movie = (char*)0x80011FF8u; frames = 0x72b; break;   /* OPEN06.STR */
        case 2: case 6: movie = (char*)0x80012014u; break;                           /* DEMO1.STR */
        case 3: case 8: movie = (char*)0x8001202Cu; break;                           /* DEMO2.STR */
        case 5: movie = (char*)0x80012044u; break;                                   /* DEMO3.STR */
        default: break;
        }
        if (movie) menu_80018C60(movie, frames);
        for (;;) {
            sel = (short)menu_80018DF8();    /* title menu */
            if (sel == -1) break;            /* idle: next movie */
            if (sel == 0) {                  /* start: mission select, then briefing / items */
                while ((ret = menu_8001AA98(), (short)ret != -1)) {
                    M8(0x80010004u) = (u8)ret;
                    ret = menu_80022B64();
                    if ((short)ret != -1) Menu_RunProgram(0x11);
                }
            } else if (sel == 1) {           /* training */
                ret = menu_8001AA98();
                if ((short)ret != -1) {
                    M8(0x80010004u) = (u8)ret;
                    M8(0x80010006u) = 0;
                    M8(0x80010005u) = M8(0x80050F9Cu);
                    menu_80022708(0xe);
                    menu_80022910((char*)0x8001205Cu, 0xf7, 0);   /* TRAINING.STR */
                    Menu_RunProgram(0x11);
                }
            } else if (sel == 2) {
                menu_8001B3B8();             /* options */
            }
        }
    }
}

/* PS1 0x80024A34: read an EXE with CdReadExec and start it with Exec (stack, stack size).
 * On PC the program switch goes through psx_exec_program() (src/port/pc_main.c), as in MAIN. */
void Menu_LoadExec(char* path, u32 stack, u32 stackSize)
{
    printf("reading exec %s\n", path);
    psx_exec_program(path, stack, stackSize);
}

/* PS1 0x80025CDC: Acquire's debug message box (AdtPrintf, as MAIN's in src/game/main/adt.c): "%#" prefix: no
 * wait, "%$": short. On the PS1 it draws the text over the screen and, without a prefix, waits for a button.
 * On PC the message goes to stderr. The drafted callers pass up to three PS1 words: %s arguments are PS1
 * addresses. */
void menu_80025CDC(char *fmt, u32 a1, u32 a2, u32 a3)
{
    u32 args[3] = { a1, a2, a3 };
    int n = 0;
    char spec[16];

    if (M32(0x800597ECu) == ADDR_menu_800259F4) fmt = (char*)"*** AdtInit not called ***";
    if (MS32(0x80051168u) == 1) return;                 /* messages disabled */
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
