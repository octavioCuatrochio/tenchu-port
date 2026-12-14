/* SLUS_007.06, the disc's boot EXE, as a program the port can run (src/port/pc_main.c switches between programs). */
#include "common.h"
#include "gen/slus_globals.h"

extern const PsxFunc g_slus_functab[];
extern const int g_slus_functab_count;

const PsxProgram g_prog_slus = {
    "SLUS_007", "\\SLUS_007.06;1", SLUS_BSS_START, SLUS_BSS_END,
    g_slus_functab, &g_slus_functab_count, slus_main,
};
