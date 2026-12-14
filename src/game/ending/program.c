/* ENDING.EXE as a program the port can run (src/port/pc_main.c switches between programs). */
#include "common.h"
#include "gen/ending_globals.h"

extern const PsxFunc g_ending_functab[];
extern const int g_ending_functab_count;

const PsxProgram g_prog_ending = {
    "ENDING", "\\TENCHU\\ENDING.EXE;1", ENDING_BSS_START, ENDING_BSS_END,
    g_ending_functab, &g_ending_functab_count, ending_main,
};
