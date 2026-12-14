/* MENU.EXE as a program the port can run (src/port/pc_main.c switches between programs). */
#include "common.h"
#include "gen/menu_globals.h"

extern const PsxFunc g_menu_functab[];
extern const int g_menu_functab_count;

const PsxProgram g_prog_menu = {
    "MENU", "\\TENCHU\\MENU.EXE;1", MENU_BSS_START, MENU_BSS_END,
    g_menu_functab, &g_menu_functab_count, menu_main,
};
