/* MENU.EXE: dev-kit functions, as retail behaves (no PC file server, no 8 MB dev RAM).
 * The menu's loader (menu_80015BF0) picks the source from the mode set by menu_800157F4: retail passes 2
 * (CD, the Afs volume TENCHU\DATA.VOL); 0 is the PC file server (PCopen/PCread over the dev-kit link),
 * 1 a RAM disk in the dev-kit's extra RAM at 0x80200000-0x807F0000. */
#include "common.h"
#include "gen/menu_globals.h"

/* PS1 0x80015D10: write a file to the PC (debug dumps). Retail: PCcreat fails without the link, so 0. */
u32 menu_80015D10(char *name, int buf, int len)
{
    (void)name; (void)buf; (void)len;
    return 0;
}

/* PS1 0x80015D90: load a file from the PC file server (mode 0, never used by retail).
 * Retail: PCopen fails, so the game shows "LOAD(PC) ERROR" and gets NULL. */
u32 * menu_80015D90(char *name)
{
    S32(D_80059704) += 1;
    fprintf(stderr, "MENU: LOAD(PC) %s: dev-kit file server not available\n", name);
    menu_80025CDC((char*)0x80011114u /* "LOAD(PC) ERROR\n%d[%s]" */, S32(D_80059704), A(name), 0);
    return NULL;
}
