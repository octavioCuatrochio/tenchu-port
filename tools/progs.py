"""The game's PS1 programs and where their inputs live. Every tool picks one with the TENCHU_PROG environment
variable or a "--prog <name>" argument (removed from sys.argv by prog()); the default is main.

All three programs load at 0x80011000, so their symbols collide: each program's generated code has its own
src/game/<prog>, src/gen/<prog>_* and function table. MAIN keeps plain func_XXXXXXXX names (its history);
the others name game functions <prefix>XXXXXXXX (menu_80016924) and give real names in names_<prog>.txt.
"""
import os, sys

HOME = os.path.expanduser("~")

PROGS = {
    "main": dict(
        exe="MAIN.EXE", proj=f"{HOME}/tenchu/project", text="main_text",
        game_text=(0x80015760, 0x8005E548),            # game code; the Sony libraries follow
        bss=(0x80095B08, 0x800CB7B0),                  # from the PsyQ start-up clear loop (start.s)
        names="names.txt", prefix="func_", extraout_zero=True),
    "menu": dict(
        exe="MENU.EXE", proj=f"{HOME}/tenchu/project-menu", text="menu_text",
        game_text=(0x800132A0, 0x800263F8),
        bss=(0x80059810, 0x8009D5E8),
        names="names_menu.txt", prefix="menu_", extraout_zero=True),
    "ending": dict(
        exe="ENDING.EXE", proj=f"{HOME}/tenchu/project-ending", text="ending_text",
        game_text=(0x80013160, 0x8001D1E8),
        bss=(0x8004F198, 0x8008F940),
        names="names_ending.txt", prefix="ending_", extraout_zero=True),
    "slus": dict(                                  # the disc's boot EXE: logo movies, then MENU
        exe="SLUS_007.06", exe_path=f"{HOME}/tenchu/disc/SLUS_007.06",
        proj=f"{HOME}/tenchu/project-slus", text="slus_text",
        game_text=(0x80012C60, 0x8001A4E4),
        bss=(0x8004C330, 0x8008D450),
        names="names_slus.txt", prefix="slus_", extraout_zero=True),
}

# extraout_zero: g2c initialises Ghidra's "extraout_var" (the upper bytes of a callee's return register,
# CONCAT31(extraout_var, boolResult)) to 0, which bool / u16 returns leave there, and "unaff_<reg>" locals
# (a callee-saved register read before it is set) to 0 with a CHECK note. Not set for MAIN, to keep MAIN's
# output unchanged: its drafts leave both uninitialised (54 extraout_var and 67 unaff_ uses in g2c output).

def prog():
    """the selected program's name: --prog <name> (consumed) or $TENCHU_PROG, default main"""
    p = os.environ.get("TENCHU_PROG", "main")
    if "--prog" in sys.argv:
        k = sys.argv.index("--prog"); p = sys.argv[k + 1]; del sys.argv[k:k + 2]
        os.environ["TENCHU_PROG"] = p          # inherited by the tools this one runs
    if p not in PROGS: sys.exit(f"unknown program {p!r} (one of {', '.join(PROGS)})")
    return p

def config(p=None):
    p = p or prog()
    c = dict(PROGS[p]); c["name"] = p
    return c
