#!/usr/bin/env python3
"""Everything needed to port one function:  show.py <func_XXXXXXXX | 0xADDR | name> [--asm]

Prints Ghidra's decompilation (with Sony / names.txt / func_ / D_ names substituted and the
64-bit MIPS noise cleaned up), what it calls and whether those are ported, and optionally the asm.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progs   # TENCHU_PROG=main|menu|ending or --prog (default main)
PROG = progs.config(); FPREFIX = PROG["prefix"]

HOME = os.path.expanduser("~")
PROJ = PROG["proj"]; PC = f"{HOME}/tenchu/pc"
GHIDRA_C = f"{HOME}/decomp/out/{PROG['exe']}.full.c"   # ghidra_psx_ldr project: knows gp, PsyQ types and names
ASM = f"{PROJ}/asm/nonmatchings/{PROG['text']}"

names = {}
for ln in open(f"{PROJ}/symbol_addrs.txt"):
    m = re.match(r"(\w+) = 0x([0-9A-F]+);", ln)
    if m: names[int(m.group(2), 16)] = m.group(1)
for ln in open(f"{PC}/{PROG['names']}") if os.path.exists(f"{PC}/{PROG['names']}") else []:
    t = ln.split("#")[0].split()
    if len(t) >= 2: names[int(t[0], 16)] = t[1]

def name_of(addr, kind="func"):
    return names.get(addr, f"{FPREFIX if kind == 'func' else 'D_'}{addr:08X}")

arg = sys.argv[1]
if arg.startswith("0x"): addr = int(arg, 16)
elif re.fullmatch(r"func_[0-9A-Fa-f]{8}", arg): addr = int(arg[5:], 16)
elif re.fullmatch(rf"{FPREFIX}[0-9A-Fa-f]{{8}}", arg): addr = int(arg[-8:], 16)
else: addr = next(a for a, n in names.items() if n == arg)
fname = name_of(addr)

# Ghidra C for this function
src = open(GHIDRA_C).read()
m = re.search(rf"^// ---- FUN_{addr:08x} @.*?(?=^// ---- |\Z)", src, re.M | re.S)
if not m:
    m = re.search(rf"^// ---- \w+ @ {addr:08x} ----.*?(?=^// ---- |\Z)", src, re.M | re.S)
code = m.group(0) if m else "(no Ghidra output for this address)"
code = re.sub(r"\bFUN_([0-9a-f]{8})\b", lambda m: name_of(int(m.group(1), 16)), code)
code = re.sub(r"\b(?:PTR_)?(?:DAT|PTR_DAT|_DAT|uRam|sRam|bRam|cRam)_?([0-9a-f]{8})\b",
              lambda m: name_of(int(m.group(1), 16), "data"), code)
code = re.sub(r"0xffffffff(8[0-9a-f]{7})\b", lambda m: name_of(int(m.group(1), 16), "data"), code)
code = re.sub(r"0xffffffff([0-9a-f]{8})\b", lambda m: str(int(m.group(1), 16) - (1 << 32)), code)
code = code.replace("ulonglong", "u32").replace("longlong", "s32").replace("undefined8", "u32")
print(code.rstrip())

# callees and their status
asm = open(f"{ASM}/{fname if os.path.exists(f'{ASM}/{fname}.s') else f'func_{addr:08X}'}.s").read()
ported = set()
fh = f"{PC}/src/gen/{PROG['name']}_funcs.h"
if os.path.exists(fh):
    sec = open(fh).read().split("/* not ported yet")[0]
    ported = set(re.findall(r"(\w+)\(", sec))
callees = []
for c in dict.fromkeys(re.findall(r"\bjal\s+(\w+)", asm)):
    a = int(c[5:], 16) if c.startswith("func_") else None
    n = name_of(a) if a else c
    state = "ported" if n in ported else ("Sony lib" if not c.startswith("func_") or a >= PROG["game_text"][1] else "todo")
    callees.append(f"{n} [{state}]")
print("\n/* calls: " + (", ".join(callees) or "nothing") + " */")
if "--asm" in sys.argv:
    print("\n" + "\n".join(re.sub(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]+ \*/", r"\1", l)
                           for l in asm.splitlines() if "/*" in l or l.strip().endswith(":")))
