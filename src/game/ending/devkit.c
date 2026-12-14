/* ENDING.EXE: dev-kit functions, as retail behaves (no PC file server, no 8 MB dev RAM).
 * The loader (ending_80015AAC) picks the source from the mode set by ending_800156B0: retail passes 2
 * (CD, the Afs volume TENCHU\DATA.VOL); 0 is the PC file server (PCopen/PCread over the dev-kit link),
 * 1 a RAM disk in the dev-kit's extra RAM at 0x80200000-0x807F0000. */
#include "common.h"
#include "gen/ending_globals.h"

/* PS1 0x80015BCC (MENU 0x80015D10): write a file to the PC (debug dumps). Retail: PCcreat fails without the link, so 0. */
u32 ending_80015BCC(char *name, int buf, int len)
{
    (void)name; (void)buf; (void)len;
    return 0;
}

/* PS1 0x80015C4C (MENU 0x80015D90): load a file from the PC file server (mode 0, never used by retail).
 * Retail: PCopen fails, so the game shows "LOAD(PC) ERROR" and gets NULL. */
u32 * ending_80015C4C(char *name)
{
    MS32(0x8004F0B4u) += 1;
    fprintf(stderr, "ENDING: LOAD(PC) %s: dev-kit file server not available\n", name);
    ending_8001CACC((char*)0x80011114u /* "LOAD(PC) ERROR\n%d[%s]" */, MS32(0x8004F0B4u), A(name), 0);
    return NULL;
}
