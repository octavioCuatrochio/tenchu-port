/* Weak stand-ins for programs left out of a build dir (CMake TENCHU_SKIP_PROGS): the real
 * definitions in src/game/<prog>/program.c override them. A switch to a missing program stops. */
#include "common.h"
#include <stdio.h>
#include <stdlib.h>

static void missing_program(void)
{
    fprintf(stderr, "program switch: this program is not in this build (TENCHU_SKIP_PROGS); stopping\n");
    fflush(NULL);
    _Exit(0);
}
static const int s_none = 0;
__attribute__((weak)) const PsxProgram g_prog_menu = { "MENU", "\\TENCHU\\MENU.EXE;1", 0, 0, NULL, &s_none, missing_program };
__attribute__((weak)) const PsxProgram g_prog_ending = { "ENDING", "\\TENCHU\\ENDING.EXE;1", 0, 0, NULL, &s_none, missing_program };
