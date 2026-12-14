/* MAIN.EXE: Acquire's debug/message box (Adt). */
#include "common.h"
#include "gen/main_globals.h"
#include <stdarg.h>

/* PS1 0x8005DCCC.  On the PS1 this saves VRAM, draws the text with the debug font and (unless the
 * text starts with "%#" or "%$") waits for a button press before restoring the screen.
 * PC: printed to the console without waiting, until the on-screen version is ported. */
void AdtPrintf(const char* fmt, ...)
{
    va_list ap;
    if (g_adtPadRead == ADDR_func_8005E0A8) fmt = "*** AdtInit not called ***";
    if (S32(g_adtDisabled) == 1) return;
    if (fmt[0] == '%' && (fmt[1] == '#' || fmt[1] == '$')) fmt += 2;
    fputs("[Adt] ", stderr);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}
