#!/usr/bin/env python3
"""Draft-port every unported game function in an address range:  port_region.py 0xSTART 0xEND [--force] [--prog P]

Writes src/game/<prog>/seg_<START>.c (prog: TENCHU_PROG or --prog, default main) with tools/g2c.py, regenerates src/gen, syntax-checks it, wraps
signed integers converted to pointers in P() (they would be sign-extended), and lists what is left
to fix by hand. An existing seg file gets the functions still unported appended; --force starts it again.
"""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progs
PROGN = progs.prog()
PC = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(PC)

SIGNED = {"int", "short", "char", "s32", "s16", "s8", "long", "signed char"}
CONV = re.compile(r"^(.*?):(\d+):(\d+): (?:error|warning): incompatible integer to pointer conversion "
                  r"(passing|assigning to|initializing|returning) '([^']*)'(?: \(aka '([^']*)'\))?(?: to parameter of type '[^']*'(?: \(aka '[^']*'\))?)?(?: from '([^']*)'(?: \(aka '([^']*)'\))?)?")

TAUT = re.compile(r"^(.*?):(\d+):(\d+): warning: result of comparison of constant (-\d+) with expression of type "
                  r"'(u8|u16)'")

def check(path):
    r = subprocess.run(["tools/cc.sh", "-Wtautological-constant-out-of-range-compare", path], capture_output=True, text=True)
    return r.stderr

def fix_unsigned_compares(path, out):
    """u8/u16 (Ghidra's sign-unknown undefined1/2) compared for equality with a negative constant: on the PS1
    the value was loaded signed. For == and != the same test is the constant's unsigned form (-1 -> 0xFFFF)."""
    lines = open(path).read().split("\n"); n = 0
    for ln in out.splitlines():
        m = TAUT.match(ln)
        if not m or os.path.abspath(m.group(1)) != os.path.abspath(path): continue
        line, col, k, t = int(m.group(2)), int(m.group(3)), int(m.group(4)), m.group(5)
        s = lines[line - 1]; i = col - 1
        mm = re.match(r"(==|!=)\s*(" + re.escape(m.group(4)) + r")\b", s[i:])
        if not mm: continue
        u = k & (0xFF if t == "u8" else 0xFFFF)
        lines[line - 1] = s[:i + mm.start(2)] + f"0x{u:X}" + s[i + mm.end(2):]; n += 1
    if n: open(path, "w").write("\n".join(lines))
    return n

def autofix(path):
    import g2c
    for _ in range(10):
        out = check(path)
        fixes = []
        for ln in out.splitlines():
            m = CONV.match(ln)
            if not m or os.path.abspath(m.group(1)) != os.path.abspath(path): continue
            kind = m.group(4)
            src_t = (m.group(8) or m.group(7) or "") if kind != "passing" else (m.group(6) or m.group(5))
            if src_t.strip() in SIGNED:   # unsigned values zero-extend: those are fine
                fixes.append((int(m.group(2)), int(m.group(3))))
        if not fixes:
            if fix_unsigned_compares(path, out): continue
            return out
        lines = open(path).read().split("\n")
        for line, col in sorted(set(fixes), reverse=True):
            s = lines[line - 1]; i = col - 1
            mm = re.match(r"[-+*/|&^]?=\s*", s[i:])      # clang points at "=" for assignments
            if mm and not s[i:].startswith("=="): i += mm.end()
            end = g2c.rhs_end(s, i)
            lines[line - 1] = s[:i] + "P(" + s[i:end].rstrip() + ")" + s[i:end][len(s[i:end].rstrip()):] + s[end:]
        open(path, "w").write("\n".join(lines))
    return check(path)

def fix_all():
    """apply the comparison fix to every seg file (after a hand edit or a translator change)"""
    import glob
    for f in sorted(glob.glob(f"src/game/{PROGN}/seg_*.c")):
        n = fix_unsigned_compares(f, check(f))
        if n: print(f, n, "comparisons fixed")

def main():
    if sys.argv[1] == "--fix-all": fix_all(); return
    lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
    path = f"src/game/{PROGN}/seg_{lo:08X}.c"
    todo = sorted(int(l.split()[1], 16) for l in open(f"src/gen/{PROGN}_todo.txt"))
    funcs = [a for a in todo if lo <= a < hi]
    if not funcs: print("nothing to port in that range"); return
    if not os.path.exists(path) or "--force" in sys.argv:
        with open(path, "w") as f:
            f.write(f"/* {progs.PROGS[PROGN]['exe']} 0x{lo:08X}-0x{hi:08X}: drafted by tools/g2c.py from Ghidra, then fixed by hand. */\n"
                    f'#include "common.h"\n#include "gen/{PROGN}_globals.h"\n\n')
    else:
        print(f"{path} exists: appending the {len(funcs)} functions still unported")
    subprocess.run([sys.executable, "-I", "tools/g2c.py"] + [f"0x{a:08X}" for a in funcs] + ["-o", path], check=True)
    subprocess.run(["tools/gen.sh"], check=True)
    out = autofix(path)
    errs = [l for l in out.splitlines() if ": error:" in l]
    warn = [l for l in out.splitlines() if (m := CONV.match(l)) and
            ((m.group(8) or m.group(7) or "") if m.group(4) != "passing" else (m.group(6) or m.group(5))).strip() in SIGNED]
    print(f"{path}: {len(funcs)} functions, {len(errs)} errors, {len(warn)} int->pointer warnings left")
    for l in errs + warn: print(l.split("/")[-1])

if __name__ == "__main__":
    main()
