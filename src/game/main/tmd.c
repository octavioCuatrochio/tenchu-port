/* The game's hand-written TMD renderer (MAIN.EXE 0x8005B3A0-0x8005CBA4), as C in src/psyq/libgs_tmd.c
 * (TenchuSortTMD: same z formulas, near/far tests, depth cueing and primitive order). */
#include "common.h"
#include "gen/main_globals.h"
#include "port/drawdist.h"

/* PS1 0x8005B3A0: sorts a GsDOBJ2 into the OT at otofs, with packets from GsOUT_PACKET_P.
 * The depth-cue table offset and the near/far limits are g_fogFlag, g_fogDist1 and g_fogDist0.
 * Port: the far limit and the view-x window are multiplied by the draw distance (src/port/drawdist.c); the
 * near limit (g_fogDist1) is not a distance limit and stays. The view-x window also widens with the widescreen
 * extension (tan of the half field of view * (160 + E) / 160). */
void func_8005B3A0(int obj, int ot, int otofs)
{
    GsSetWorkBase(TenchuSortTMD((GsDOBJ2*)P(obj), (GsOT*)P(ot), otofs, GsGetWorkBase(),
                                g_fogFlag, g_fogDist1, dd_scale(g_fogDist0),
                                dd_scale(0x2000) * (160 + dd_wide()) / 160));
}

/* PS1 0x80055E78, called after a stage is loaded: MAIN's version of libgs's GsSortObject4 jump-table set-up
 * (table at 0x800C4198). Lit primitive slots get libgs's dmy* functions (they print once and draw nothing),
 * unlit ones GsTMDfastN* / GsTMDfastTN*, and the divided (GsDIVn attribute) unlit slots GsA4div*, the
 * "active" divide renderers, with their parameters: OTZ limit 0x25A (0x8008D470), screen box 0x200 x 0x200
 * (0x8008D474/6). Our libgs renders by primitive type itself, so the table is not written; GsSetA4div selects
 * the GsA4div behaviour. */
void func_80055E78(void)
{
    *(u32*)0x8008D470u = 0x25a;
    *(u16*)0x8008D474u = 0x200;
    *(u16*)0x8008D476u = 0x200;
    GsSetA4div(1, *(s32*)0x8008D470u, *(u16*)0x8008D474u, *(u16*)0x8008D476u);
}

/* The 16 primitive renderers func_8005B3A0 picks from its table at 0x80013E44 (registers in, registers out:
 * no C signature). TenchuSortTMD contains them; nothing else calls them. */
static void tmd_helper(const char* name)
{
    fprintf(stderr, "%s: a TMD primitive renderer of func_8005B3A0 called from elsewhere\n", name);
    abort();
}
void func_8005B448(void) { tmd_helper("func_8005B448"); }
void func_8005B570(void) { tmd_helper("func_8005B570"); }
void func_8005B6C8(void) { tmd_helper("func_8005B6C8"); }
void func_8005B810(void) { tmd_helper("func_8005B810"); }
void func_8005B998(void) { tmd_helper("func_8005B998"); }
void func_8005BAD8(void) { tmd_helper("func_8005BAD8"); }
void func_8005BC48(void) { tmd_helper("func_8005BC48"); }
void func_8005BDB4(void) { tmd_helper("func_8005BDB4"); }
void func_8005BF60(void) { tmd_helper("func_8005BF60"); }
void func_8005C0A4(void) { tmd_helper("func_8005C0A4"); }
void func_8005C218(void) { tmd_helper("func_8005C218"); }
void func_8005C390(void) { tmd_helper("func_8005C390"); }
void func_8005C548(void) { tmd_helper("func_8005C548"); }
void func_8005C6A4(void) { tmd_helper("func_8005C6A4"); }
void func_8005C830(void) { tmd_helper("func_8005C830"); }
void func_8005C9CC(void) { tmd_helper("func_8005C9CC"); }
