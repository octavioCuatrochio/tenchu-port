#!/usr/bin/env python3
"""Redraft every MAIN.EXE region (or another program's: TENCHU_PROG / --prog menu) from Ghidra (tools/port_region.py), set aside the functions that do not
compile (tools/quarantine.py), regenerate src/gen and build. Only for regions with no hand edits:
hand-ported functions belong in the named files (main.c, system.c, ...), which this never touches."""
import glob, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progs
PROGN = progs.prog(); LO, HI = progs.PROGS[PROGN]["game_text"]
PC = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(PC)
for f in glob.glob(f"src/game/{PROGN}/seg_*.c") + glob.glob(f"src/game/{PROGN}/pending/*.txt"):
    os.remove(f)
subprocess.run(["tools/gen.sh"], check=True, stdout=subprocess.DEVNULL)
for lo in range(LO & ~0x1FFF, HI, 0x2000):
    r = subprocess.run([sys.executable, "-I", "tools/port_region.py", f"0x{lo:08X}", f"0x{lo + 0x2000:08X}"],
                       capture_output=True, text=True)
    line = [l for l in r.stdout.splitlines() if "functions," in l]
    if r.returncode: print(r.stdout[-2000:], r.stderr[-2000:])
    if line: print(line[0])
subprocess.run([sys.executable, "-I", "tools/quarantine.py"], check=True)
subprocess.run(["tools/gen.sh"], check=True)
b = subprocess.run(["cmake", "--build", "build", "-j3"], capture_output=True, text=True)
errs = [l for l in (b.stdout + b.stderr).splitlines() if "error" in l]
print("build:", "OK" if b.returncode == 0 else "FAILED"); print("\n".join(errs[:30]))
