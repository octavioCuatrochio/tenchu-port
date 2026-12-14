#!/usr/bin/env python3
"""Generate the PC port's glue for one PS1 program from its splat project.

  gen_port.py <splat project dir> <pc dir> <prog>      e.g.  ~/tenchu/project ~/tenchu/pc main

Memory model: PS1 RAM is mapped at its own address (0x80000000, see src/port/psxmem.c) and the program's
EXE image is loaded into it from the disc, exactly as on the PS1. So data needs no conversion: every data
symbol is a macro for its fixed address, and pointers stored by the game are valid native pointers.

Reads   project/asm/data/*.s, project/asm/nonmatchings/*/*.s, project/undefined_syms_auto.txt,
        pc/names.txt, pc/src/game/<prog>/*.c (already-ported code)
Writes  pc/src/gen/<prog>_globals.h  D_xxxxxxxx (and names from names.txt) -> fixed-address lvalues;
                                     ADDR_<function> constants for storing code addresses
        pc/src/gen/<prog>_host.c     variables marked "host" in names.txt (kept in PC memory)
        pc/src/gen/<prog>_functab.c  code address -> C function, for calls through stored code pointers
        pc/src/gen/<prog>_funcs.h    prototypes: ported functions (copied from their definitions) and
                                     unported ones (int name();)
        pc/src/gen/<prog>_stubs.c    a stub for every game function not ported yet: logs UNIMPLEMENTED
        pc/src/gen/<prog>_todo.txt   unported game functions, most-called first

names.txt lines:  0xADDR name [C type, "%s" marks the name] [host]
  "u32 %s", "GsOT %s[2]", "char %s[]" ... the type must have the PS1 layout (pointers stored as u32).
  Without a type the name is a u8[1] at the address: it decays to a pointer (buffers), and
  U8()/S16()/U32()... give the access the original code made.
  host: a PC-only variable (normal C global) instead of the PS1 address.
"""
import os, re, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progs

proj, pc, prog = sys.argv[1], sys.argv[2], sys.argv[3]
PROG = progs.config(prog)
FPREFIX = PROG["prefix"]      # unnamed game functions: func_ (MAIN), menu_ ... (programs share addresses)
out_dir = os.path.join(pc, "src", "gen"); os.makedirs(out_dir, exist_ok=True)
game_dir = os.path.join(pc, "src", "game", prog)

IMAGE_START = 0x80011000                             # EXE load address
BSS_START, BSS_END = PROG["bss"]                     # from the PsyQ start-up clear loop
RAM_START, RAM_END = 0x80000000, 0x80200000          # 2 MB of PS1 RAM, mapped at the same address
GAME_TEXT_END = PROG["game_text"][1]                 # Sony libraries start here (ghidra_psx_ldr)

# ---------------------------------------------------------------- names
names, types, host = {}, {}, set()
np = os.path.join(pc, PROG["names"])
if os.path.exists(np):
    for ln in open(np):
        ln = ln.split("#")[0].split()
        if len(ln) < 2: continue
        a = int(ln[0], 16); names[a] = ln[1]
        if ln[-1] == "host": host.add(a); ln = ln[:-1]
        if len(ln) >= 3:
            t = " ".join(ln[2:]); types[a] = t if "%s" in t else t + " %s"

def sym_addr(s):
    m = re.fullmatch(r"(?:D|func|jtbl)_([0-9A-F]{8})", s)
    return int(m.group(1), 16) if m else None
def nice(s):
    a = sym_addr(s)
    if a is None: a = func_addr.get(s)
    if a is not None and a in names: return names[a]
    if FPREFIX != "func_" and (s.startswith("func_") or s == "main"):   # programs other than MAIN
        return FPREFIX + s[5:] if s.startswith("func_") else FPREFIX + s
    return s

# ---------------------------------------------------------------- functions and data symbols
fdir = os.path.join(proj, "asm", "nonmatchings", PROG["text"])
all_funcs = sorted(f[:-2] for f in os.listdir(fdir) if f.endswith(".s"))
func_addr = {}
for f in all_funcs:
    m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", open(os.path.join(fdir, f + ".s")).read())
    func_addr[f] = int(m.group(1), 16) if m else 0
game_funcs = [f for f in all_funcs if f.startswith("func_") and func_addr[f] < GAME_TEXT_END] + ["main"]
code_addrs = set(func_addr.values())

syms, calls = set(), collections.Counter()
for f in all_funcs:
    txt = open(os.path.join(fdir, f + ".s")).read()
    syms |= {int(s, 16) for s in re.findall(r"\bD_([0-9A-F]{8})\b", txt)}
    if f in game_funcs:
        for t in re.findall(r"\bjal\s+(\w+)", txt): calls[t] += 1
for fn in os.listdir(os.path.join(proj, "asm", "data")):
    syms |= {int(s, 16) for s in re.findall(r"\bD_([0-9A-F]{8})\b", open(os.path.join(proj, "asm", "data", fn)).read())}
for ln in open(os.path.join(proj, "undefined_syms_auto.txt")):
    m = re.match(r"D_([0-9A-F]{8}) = ", ln)
    if m: syms.add(int(m.group(1), 16))
syms |= {a for a in names if a not in code_addrs}

# ---------------------------------------------------------------- ported code
ported = {}   # name -> prototype text
DEF = re.compile(r"^(?!static\b)([A-Za-z_][\w \t\*]*?[\s\*])(\w+)\s*\(([^;{)]*)\)\s*\{", re.M)
if os.path.isdir(game_dir):
    for fn in sorted(os.listdir(game_dir)):
        if fn.endswith(".c"):
            src = open(os.path.join(game_dir, fn)).read()
            for m in DEF.finditer(src):
                ret, name, args = m.group(1).strip(), m.group(2), " ".join(m.group(3).split())
                if ret in ("else", "return"): continue
                ported[name] = f"{ret} {name}({args or 'void'});"

# ---------------------------------------------------------------- write files
P = prog
hdr, host_c = [], []
for a in sorted(syms):
    raw = f"D_{a:08X}"
    if a in names:
        nm = names[a]; t = types.get(a, "u8 %s[1]")
        if a in host:
            hdr.append(f"extern {t.replace('%s', nm)};")
            host_c.append(f"{t.replace('%s', nm)};")
        elif t.replace(" ", "").endswith("%s[]"):          # unsized array: a pointer to its first element
            hdr.append(f"#define {nm} (({t.replace('%s', '').replace('[]', '').strip()}*)0x{a:08X}u)")
        else:                                             # "T %s[n]" -> *(T (*)[n])addr
            hdr.append(f"#define {nm} (*({t.replace('%s', '(*)')})0x{a:08X}u)")
        hdr.append(f"#define {raw} {nm}")
    elif RAM_START <= a < RAM_END:
        hdr.append(f"#define {raw} (*(u8 (*)[1])0x{a:08X}u)")
    else:
        hdr.append(f"#define {raw} (*(u8*)psx_fixed_address(0x{a:08X}u))  /* outside RAM: hardware, kernel or dev-kit */")

unported = [f for f in game_funcs if nice(f) not in ported and f not in ported]
with open(os.path.join(out_dir, f"{P}_globals.h"), "w") as f:
    f.write(f"/* GENERATED by tools/gen_port.py: do not edit. Rename symbols in names.txt. */\n#pragma once\n"
            f"#include \"common.h\"\n")
    if os.path.exists(os.path.join(game_dir, "port.h")):      # the program's own port declarations
        f.write(f"#include \"game/{P}/port.h\"\n")
    f.write(f"#include \"gen/{P}_funcs.h\"\n\n")
    f.write(f"#define {P.upper()}_IMAGE_START 0x{IMAGE_START:08X}u\n#define {P.upper()}_BSS_START 0x{BSS_START:08X}u\n"
            f"#define {P.upper()}_BSS_END 0x{BSS_END:08X}u\n\n/* data: fixed PS1 addresses */\n")
    f.write("\n".join(hdr) + "\n\n/* code addresses, for storing a function where the game keeps code pointers */\n")
    for fn in game_funcs:
        if func_addr[fn]: f.write(f"#define ADDR_{nice(fn)} 0x{func_addr[fn]:08X}u\n")
with open(os.path.join(out_dir, f"{P}_host.c"), "w") as f:
    f.write(f"/* GENERATED by tools/gen_port.py: PC-only variables (\"host\" in names.txt). */\n"
            f"#include \"common.h\"\n#include \"gen/{P}_globals.h\"\n\n" + "\n".join(host_c) + "\n")
with open(os.path.join(out_dir, f"{P}_functab.c"), "w") as f:
    f.write(f"/* GENERATED by tools/gen_port.py: code address -> function, sorted by address. */\n"
            f"#include \"common.h\"\n#include \"gen/{P}_globals.h\"\n\nconst PsxFunc g_{P}_functab[] = {{\n")
    for fn in sorted(game_funcs, key=lambda x: func_addr[x]):
        if func_addr[fn]: f.write(f"    {{ 0x{func_addr[fn]:08X}u, (PsxFn){nice(fn)}, \"{nice(fn)}\" }},\n")
    f.write(f"}};\nconst int g_{P}_functab_count = sizeof(g_{P}_functab) / sizeof(g_{P}_functab[0]);\n")
with open(os.path.join(out_dir, f"{P}_funcs.h"), "w") as f:
    f.write("/* GENERATED by tools/gen_port.py: do not edit. */\n#pragma once\n\n")
    if FPREFIX != "func_":     # Ghidra/splat names -> this program's names, before any prototype uses them
        f.write("/* original names */\n")
        for fn in game_funcs:
            if nice(fn) != fn and fn.startswith("func_"): f.write(f"#define {fn} {nice(fn)}\n")
        f.write("\n")
    f.write("/* ported */\n")
    for name, proto in sorted(ported.items()): f.write(proto + "\n")
    f.write(f"\n/* not ported yet: stubs in gen/{P}_stubs.c */\n")
    for fn in unported:
        f.write(f"int {nice(fn)}();" + ("" if nice(fn) == fn else f"  /* {fn} */") + "\n")
    if FPREFIX == "func_":
        f.write("\n/* original names */\n")
        for fn in game_funcs:
            if nice(fn) != fn and fn.startswith("func_"): f.write(f"#define {fn} {nice(fn)}\n")
with open(os.path.join(out_dir, f"{P}_stubs.c"), "w") as f:
    f.write(f"/* GENERATED by tools/gen_port.py: one stub per game function not ported yet. */\n")
    f.write(f'#include "common.h"\n#include "gen/{P}_funcs.h"\n\n')
    for fn in unported:
        f.write(f"int {nice(fn)}() {{ UNIMPLEMENTED(\"{nice(fn)}\", {func_addr.get(fn, 0):#x}); return 0; }}\n")
with open(os.path.join(out_dir, f"{P}_todo.txt"), "w") as f:
    for fn in sorted(unported, key=lambda x: (-calls[x], func_addr.get(x, 0))):
        f.write(f"{nice(fn):24s} {func_addr.get(fn,0):08X}  called from {calls[fn]} places\n")
for old in (f"{P}_data.c", f"{P}_layout.h"):
    if os.path.exists(os.path.join(out_dir, old)): os.remove(os.path.join(out_dir, old))
print(f"{P}: {len(game_funcs)} game functions, {len(ported)} ported, {len(unported)} stubbed; "
      f"data symbols: {len(syms)}, {len(host)} host variables")
