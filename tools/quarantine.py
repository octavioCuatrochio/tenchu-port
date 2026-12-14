#!/usr/bin/env python3
"""Move every function of src/game/main/seg_*.c that does not compile to src/game/main/pending/<seg>.c.txt,
so it stays a stub until it is ported by hand. Usage: quarantine.py [--prog P] [files...]
(prog: TENCHU_PROG or --prog, default main: src/game/<prog>/...)"""
import os, re, subprocess, sys, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progs
PROGN = progs.prog()
PC = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(PC)
files = sys.argv[1:] or sorted(glob.glob(f"src/game/{PROGN}/seg_*.c"))
os.makedirs(f"src/game/{PROGN}/pending", exist_ok=True)
for path in files:
    out = subprocess.run(["tools/cc.sh", path], capture_output=True, text=True).stderr
    bad_lines = {int(m.group(1)) for m in re.finditer(rf"{re.escape(os.path.basename(path))}:(\d+):\d+: error", out)}
    if not bad_lines: continue
    text = open(path).read()
    blocks = re.split(r"(?m)^(?=/\* PS1 0x[0-9A-F]{8})", text)
    keep, moved, line = [], [], 1
    for b in blocks:
        n = b.count("\n")
        if b.startswith("/* PS1 0x") and any(line <= l < line + n for l in bad_lines): moved.append(b)
        else: keep.append(b)
        line += n
    open(path, "w").write("".join(keep))
    pend = f"src/game/{PROGN}/pending/{os.path.basename(path)}.txt"
    with open(pend, "a") as f: f.write("".join(moved))
    print(f"{path}: {len(moved)} functions moved to {pend}")
