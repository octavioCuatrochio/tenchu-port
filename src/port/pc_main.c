#include <stdio.h>
/* PC entry point: maps PS1 memory, sets up PsyCross (window, audio, input, your disc image), then runs the
 * game's programs on the game thread: SLUS_007.06 first (the disc's boot EXE: the Activision / SME logo
 * movies), then whichever program the game switches to (SLUS -> MENU <-> MAIN, ENDING).
 *
 * TENCHU_BOOT=menu skips the boot EXE and starts with MENU.EXE (MENU's main() initialises the shared block
 * 0x80010000 itself when its stamp 0x19980722 is missing, so SLUS leaves nothing MENU needs);
 * TENCHU_BOOT=main starts with MAIN.EXE instead (mission from the shared block: the first one when empty;
 * TENCHU_STAGE / TENCHU_CHAR pick the stage index and character);
 * TENCHU_BOOT=ending starts with ENDING.EXE, with a made-up shared block (see boot_ending_block). */
#include "common.h"
#include "gen/main_funcs.h"
#include "gen/main_globals.h"
#include <setjmp.h>
#include <unistd.h>

extern void PsyX_CDFS_Init(const char* imageFileName, int track, int sectorSize);
extern const PsxFunc g_main_functab[];
extern const int g_main_functab_count;

const PsxProgram g_prog_main = {
    "MAIN", "\\TENCHU\\MAIN.EXE;1", MAIN_BSS_START, MAIN_BSS_END,
    g_main_functab, &g_main_functab_count, tenchu_main,
};

static const PsxProgram* const s_programs[] = { &g_prog_slus, &g_prog_menu, &g_prog_main, &g_prog_ending };

static int s_argc;
static char** s_argv;
static int s_result;

/* Load a program as the PS1 does: copy the EXE image (code bytes the PC never executes, and data) to
 * 0x80011000, clear its BSS (PsyQ start-up code); 0x80010000-0x80010FFF, the block shared between programs,
 * is below the image and kept. Then calls through code addresses use this program's function table. */
static int load_program(const PsxProgram* p)
{
    /* Sony's libraries are part of each EXE on the PS1, so a new program starts with fresh library state.
     * Ours persist on the PC: drop what the previous program left (its sound banks in SPU RAM). */
    for (short vab = 0; vab < 16; vab++) SsVabClose(vab);
    { extern void GsResetLibrary(void); GsResetLibrary(); }   /* libgs globals (projection, matrices, ...) */
    CdInit();
    if (psx_load_exe(p->exe) != 0) return -1;
    memset(P(p->bssStart), 0, p->bssEnd - p->bssStart);
    psx_set_functab(p->functab, *p->functabCount);
    /* widescreen (TENCHU_WIDE) in the game itself; the menus, movies and ending keep the PS1's 4:3 */
    { extern void PsyX_SetWidescreen(int on); PsyX_SetWidescreen(p == &g_prog_main); }
    return 0;
}

/* ------------------------------------------------------------------ switching programs */

static jmp_buf s_switch;                    /* the dispatcher in game(), at the bottom of the game thread */
static const PsxProgram* s_next;

/* The game switches programs by asking RUN.EXE (a small loader) to load the next one: it writes 0xDEF0C0DE
 * and the target's name ("\TENCHU\MAIN.EXE;1") at 0x80100000, shuts the libraries down (game code: SsQuit,
 * ResetGraph(3), PadStopCom, MemCardStop/End, StopCallback) and execs RUN.EXE with the stack at 0x801FFFF0.
 * On PC: find the target and start its main() on a fresh game-thread stack, by jumping back to the
 * dispatcher (no C stack is kept from the program that called this). */
void psx_exec_program(const char* discPath, u32 stackAddr, u32 stackSize)
{
    char target[80];
    (void)stackAddr; (void)stackSize;

    snprintf(target, sizeof target, "%s", discPath);
    if (strstr(target, "RUN.EXE") && M32(0x80100000u) == 0xDEF0C0DEu)
        snprintf(target, sizeof target, "%s", (const char*)0x80100004u);
    for (size_t i = 0; i < sizeof s_programs / sizeof s_programs[0]; i++) {
        char exe[16];
        snprintf(exe, sizeof exe, "\\%s.EXE", s_programs[i]->name);
        if (strstr(target, exe)) {
            fprintf(stderr, "EXEC %s: switching to %s\n", discPath, s_programs[i]->name);
            fflush(NULL);
            s_next = s_programs[i];
            longjmp(s_switch, 1);
        }
    }
    fprintf(stderr, "EXEC %s (%s): switching to this program is not ported yet; stopping\n", discPath, target);
    /* not exit(): the atexit handlers would tear down PsyCross (GL, audio) under its running threads */
    fflush(NULL);
    _exit(0);
}

/* ------------------------------------------------------------------ */

static void afs_test(void)      /* file-system check, no window */
{
    PsyX_CDFS_Init(s_argv[1], 0, 0);
    if (load_program(&g_prog_main) != 0) { s_result = 1; return; }
    InitFileSystem(2);
    printf("DATA.VOL: %u entries loaded, heap free %d\n", g_dataVolume.loaded, Mem_GetFreeTotal());
    const char* name = s_argc > 3 ? s_argv[3] : "@4_STAGE10A.CAD";
    AfsFile* f = AfsOpen(&g_dataVolume, name);
    if (!f) { s_result = 1; return; }
    u8 buf[16];
    int n = AfsRead(&g_dataVolume, f, buf, 16);
    printf("%s: size %u, offset %#x, read %d:", name, AfsFileSize(&g_dataVolume, f), ((AfsEntry*)P(f->entry))->offset, n);
    for (int i = 0; i < n; i++) printf(" %02x", buf[i]);
    printf("\n");
    AfsClose(f);
}

/* TENCHU_BOOT=ending: the shared block as after the last mission, for testing ENDING.EXE directly.
 * As MENU's first-start initialisation (menu_80020FD8: stamp, volumes 0x60), then character (+0x04,
 * TENCHU_CHAR, default 0 Rikimaru), stage (+0x05, last mission 9) and plausible mission results
 * (+0x4C..+0x54: the counts and time ENDING shows). */
static void boot_ending_block(void)
{
    const char* ch = getenv("TENCHU_CHAR");
    memset(g_psx_shared, 0, 0x46c);
    M32(0x80010000u) = 0x19980722u;
    M8(0x8001005Au) = 0x60;
    M8(0x8001005Bu) = 0x60;
    M8(0x80010004u) = ch ? (u8)atoi(ch) : 0;
    M8(0x80010005u) = 7;                                /* stage index 7: mission 10, the last (what MAIN leaves) */
    M8(0x80010048u) = 2;                     /* MENU has run */
    M8(0x8001004Cu) = 3;
    M8(0x8001004Du) = 18;
    M8(0x8001004Eu) = 1;
    M8(0x8001004Fu) = 7;
    M8(0x80010050u) = 2;
    M32(0x80010054u) = 20 * 60 * 60;         /* about 20 minutes, in frames */
}

static void game(void)
{
    const char* boot = getenv("TENCHU_BOOT");
#ifdef TENCHU_ANDROID_APP
    PsyX_Initialise("Tenchu", 640, 480, 0);      /* also PsyCross's log file name: no ':' on Android storage */
#else
    {   /* TENCHU_WINDOW=<w>x<h>: the window's size (default 640x480) */
        int ww = 640, wh = 480;
        const char* win = getenv("TENCHU_WINDOW");
        if (win && sscanf(win, "%dx%d", &ww, &wh) != 2) { ww = 640; wh = 480; }
        PsyX_Initialise("Tenchu: Stealth Assassins", ww, wh, 0);
    }
#endif
    PsyX_CDFS_Init(s_argv[1], 0, 0);
    s_next = &g_prog_slus;
    if (boot && strcmp(boot, "menu") == 0) s_next = &g_prog_menu;
    if (boot && strcmp(boot, "main") == 0) {
        s_next = &g_prog_main;
        /* TENCHU_STAGE=n: start MAIN on stage index n (shared block +0x05; 7 is the last mission) */
        if (getenv("TENCHU_STAGE")) M8(0x80010005u) = (u8)atoi(getenv("TENCHU_STAGE"));
        if (getenv("TENCHU_CHAR")) M8(0x80010004u) = (u8)atoi(getenv("TENCHU_CHAR"));
    }
    if (boot && strcmp(boot, "ending") == 0) { s_next = &g_prog_ending; boot_ending_block(); }

    /* dispatcher: psx_exec_program() comes back here with the next program */
    setjmp(s_switch);
    if (load_program(s_next) != 0) { s_result = 1; return; }
    fprintf(stderr, "running %s\n", s_next->name);
    s_next->main();
    PsyX_Shutdown();
}

int main(int argc, char** argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s \"<path>/Tenchu - Stealth Assassins (USA).bin\" [--afs-test [name]]\n"
                        "  TENCHU_BOOT=menu|main|ending: start with MENU.EXE / MAIN.EXE / ENDING.EXE instead of SLUS_007.06\n", argv[0]);
        return 1;
    }
    s_argc = argc; s_argv = argv;
    psx_mem_init();
    psx_run(argc > 2 && strcmp(argv[2], "--afs-test") == 0 ? afs_test : game);
    return s_result;
}
