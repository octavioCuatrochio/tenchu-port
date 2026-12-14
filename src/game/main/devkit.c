/* Development-kit functions: they use the PsyQ host file server (PCopen/PCcreat...), which exists only on a
 * development PS1 attached to a PC. A retail console has none, and neither has this port: these keep the
 * retail behaviour (the host file server fails) without translating the dev-only code. */
#include "common.h"
#include "gen/main_globals.h"

/* PS1 0x800189FC: writes a buffer to a new host file. Returns 1 on success, 0 otherwise. */
u32 func_800189FC(char* path, int buf, u32 size)
{
    (void)path; (void)buf; (void)size;
    return 0;                                         /* PCcreat fails on a retail console */
}

/* PS1 0x80018B5C: loads a file from the host (file system mode "PC"). Returns the buffer or NULL. */
u32* func_80018B5C(char* path)
{
    S32(D_80095370) += 1;                             /* load counter, shown in the error */
    AdtPrintf((char*)P(0x80011060u) /* "LOAD(PC) ERROR\n%d[%s]" */, S32(D_80095370), path, 0);
    return NULL;
}

/* PS1 0x8005A140: dumps data to a host file (debug). Nothing to do without a host. */
void func_8005A140(int a, char* name, u8* buf, u32 size)
{
    (void)a; (void)name; (void)buf; (void)size;
}
