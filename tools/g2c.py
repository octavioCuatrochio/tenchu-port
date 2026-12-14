#!/usr/bin/env python3
"""Draft the port of game functions from Ghidra's decompilation:  g2c.py <func|0xADDR|name>... [-o file.c]

The PS1 RAM model (see src/port/psxmem.c) makes most of Ghidra's C valid as it is; this rewrites the rest:
  - Ghidra types -> port types (undefined4 -> u32, uint -> u32 ...)
  - every pointer cast "(T *)E" -> "(T *)P(E)": PS1 addresses held in signed ints must be zero-extended
  - pointers stored in memory are 4 bytes: "*(T **)E" reads become "(T *)P(*(u32 *)P(E))",
    writes store A(value); "T **" variables become "u32 *"
  - globals get the type Ghidra used in this function (from <program>.globals.tsv)
  - rodata strings shown as literals -> their PS1 address, so the game can store them
  - code addresses used as values -> ADDR_<name>; calls through "code *" -> PSX_CALL
Anything it cannot settle is marked /*CHECK ...*/ for review. The result still needs reading.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progs   # which program: TENCHU_PROG=main|menu|ending or --prog (default main)
PROG = progs.config()

HOME = os.path.expanduser("~")
PROJ = PROG["proj"]; PC = f"{HOME}/tenchu/pc"
OUT = f"{HOME}/decomp/out"
X = PROG["exe"]
GHIDRA_C = f"{OUT}/{X}.full.c" if os.path.exists(f"{OUT}/{X}.full.c") else f"{OUT}/{X}.c"
GLOBALS = f"{OUT}/{X}.globals.tsv"
JTABLES = {}   # table address -> targets in index order (from the splat asm, as applied in Ghidra)
try:
    for _l in open(f"{OUT}/{X}.jumptables.txt"):
        _w = _l.split()
        if len(_w) > 3 and not _l.startswith("#"): JTABLES[int(_w[2], 16)] = [int(x, 16) for x in _w[3:]]
except OSError: pass
EXE = PROG.get("exe_path", f"{HOME}/tenchu/disc/TENCHU/{X}")
IMAGE = 0x80011000
GAME_TEXT_START, GAME_TEXT_END = PROG["game_text"]
FPREFIX = PROG["prefix"]   # unnamed game functions: func_XXXXXXXX (MAIN), menu_XXXXXXXX ...

# ---------------------------------------------------------------- names and types
names, sony, ntypes = {}, set(), {}
for ln in open(f"{PROJ}/symbol_addrs.txt"):
    m = re.match(r"(\w+) = 0x([0-9A-F]+);", ln)
    if m: names[int(m.group(2), 16)] = m.group(1); sony.add(m.group(1))
for ln in open(f"{PC}/{PROG['names']}") if os.path.exists(f"{PC}/{PROG['names']}") else []:
    t = ln.split("#")[0].split()
    if len(t) >= 2:
        names[int(t[0], 16)] = t[1]
        if len(t) >= 3 and t[-1] != "host": ntypes[t[1]] = " ".join(t[2:])
rev = {v: k for k, v in names.items()}

def name_of(addr, kind="func"):
    return names.get(addr, f"{FPREFIX if kind == 'func' else 'D_'}{addr:08X}")

image = open(EXE, "rb").read()[0x800:] if os.path.exists(EXE) else b""

ACCESS = f"{OUT}/{X}.access.tsv"
access = {}   # (func addr, data addr) -> set of access sizes
if os.path.exists(ACCESS):
    for ln in open(ACCESS):
        p = ln.split()
        if len(p) == 3:
            access.setdefault((int(p[0], 16), int(p[1], 16)), set()).add(int(p[2]))
gtypes = {}   # (func addr, name) -> (type, size)
gtypes_any = {}   # name -> [(type, size)] over all functions
if os.path.exists(GLOBALS):
    for ln in open(GLOBALS):
        p = ln.rstrip("\n").split("\t")
        if len(p) in (5, 6):
            if len(p) == 6 and p[5] and p[3].startswith("undefined"):
                p[3] = p[5]     # the symbol has no type; the C text uses the one the decompiler inferred here
            n = p[1]
            if re.fullmatch(r"[0-9a-f]{8}", p[2]) and not n.startswith(("FUN_", "func_")):
                n = name_of(int(p[2], 16), "data") if int(p[2], 16) not in names or True else n
            gtypes[(int(p[0], 16), n)] = (p[3], int(p[4]))
            gtypes_any.setdefault(n, []).append((p[3], int(p[4])))

TYPES = [("undefined8", "u64"), ("undefined4", "u32"), ("undefined3", "u32"), ("undefined2", "u16"), ("undefined1", "u8"),
         ("undefined", "u8"), ("ulonglong", "u64"), ("longlong", "s64"), ("uint", "u32"), ("ushort", "u16"),
         ("uchar", "u8"), ("byte", "u8"), ("sbyte", "s8"), ("ulong", "u32"), ("dword", "u32"), ("word", "u16"),
         ("long", "s32"), ("bool", "int"), ("pointer", "u32")]
def ctype(t):
    for a, b in TYPES: t = re.sub(rf"\b{a}\b", b, t)
    return t

# ---------------------------------------------------------------- expression helpers
def match_paren(s, i):
    """index of the bracket closing s[i]"""
    o = s[i]; c = {"(": ")", "[": "]", "{": "}"}[o]; d = 0; q = None; esc = False
    for j in range(i, len(s)):
        ch = s[j]
        if q:
            if esc: esc = False
            elif ch == "\\": esc = True
            elif ch == q: q = None
            continue
        if ch in "\"'": q = ch
        elif ch == o: d += 1
        elif ch == c:
            d -= 1
            if d == 0: return j
    raise ValueError("unbalanced")

CAST = re.compile(r"\(\s*((?:const\s+)?[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*\s*\*+)\s*\)")
def unary_end(s, i):
    """end (exclusive) of the unary expression starting at s[i] (after a cast)"""
    while i < len(s) and s[i] == " ": i += 1
    if i >= len(s): return i
    if s[i] in "*&-~!" and not s.startswith("->", i):
        return unary_end(s, i + 1)
    if s[i] == "(":
        m = CAST.match(s, i)
        if m and not re.fullmatch(r"\(\s*[A-Za-z_]\w*\s*\)", m.group(0)):
            return unary_end(s, m.end())
        j = match_paren(s, i) + 1
    else:
        m = re.match(r"0x[0-9a-fA-F]+[uUlL]*|\d+[uUlL]*|[A-Za-z_]\w*|\"(?:[^\"\\]|\\.)*\"", s[i:])
        if not m: return i
        j = i + m.end()
    while j < len(s):                       # postfix: [..] (..) -> .
        if s[j] == "[" or s[j] == "(": j = match_paren(s, j) + 1
        elif s.startswith("->", j) or s[j] == ".":
            k = j + (2 if s[j] == "-" else 1)
            m = re.match(r"\s*[A-Za-z_]\w*", s[k:]); j = k + m.end()
        else: break
    return j

def rhs_end(s, i):
    """end of an assignment's right-hand side starting at i (next ';' or ',' or ')' at depth 0)"""
    d = 0; q = None; j = i
    while j < len(s):
        ch = s[j]
        if q:
            if ch == "\\": j += 2; continue
            if ch == q: q = None
        elif ch in "\"'": q = ch
        elif ch in "([{": d += 1
        elif ch in ")]}":
            if d == 0: return j
            d -= 1
        elif ch in ";," and d == 0: return j
        j += 1
    return j

# ---------------------------------------------------------------- rewriting
def find_string(text):
    raw = text.encode("latin-1") + b"\0"
    hits = [m.start() for m in re.finditer(re.escape(raw), image)]
    hits = [h for h in hits if h == 0 or image[h - 1] == 0 or h % 4 == 0]
    aligned = [h for h in hits if h % 4 == 0]
    hits = aligned or hits
    return IMAGE + hits[0] if len(hits) >= 1 else None, len(hits)

def unescape(s):
    return bytes(s, "latin-1").decode("unicode_escape").encode("latin-1").decode("latin-1")

PS1_SIZE = {"char": 1, "uchar": 1, "byte": 1, "undefined": 1, "undefined1": 1, "u8": 1, "bool": 1,
            "short": 2, "ushort": 2, "undefined2": 2, "u16": 2,
            "int": 4, "uint": 4, "undefined4": 4, "long": 4, "ulong": 4, "u32": 4}

def merge_split_arrays(code):
    """A stack array indexed with a variable, followed in the frame by locals of the same type: Ghidra split
    one array (it names stack variables by frame offset: local_58[4] of 4-byte elements then local_48,
    local_44...). The PC compiler places locals anywhere, so they are merged back into the array."""
    head = code.split("{", 1)
    if len(head) < 2: return code, []
    body = head[1]
    decls = {}
    for m in re.finditer(r"^\s+([\w ]+?)\s*(\*?)\s*(\w+?_([0-9a-f]+))\s*(?:\[(\d+)\])?;\s*$", body, re.M):
        t, star, name, off, n = m.group(1).strip(), m.group(2), m.group(3), int(m.group(4), 16), m.group(5)
        size = 4 if star else PS1_SIZE.get(t)
        if size: decls[name] = (t + (" *" if star else ""), off, size, int(n) if n else None, m)
    merged = []
    for name, (t, off, size, n, m) in sorted(decls.items(), key=lambda kv: -kv[1][1]):
        if n is None or name not in decls: continue
        if not re.search(rf"\b{name}\s*\[\s*[A-Za-z_(]", body): continue   # only constant indexes
        k = n; nxt = off - n * size; absorbed = []
        while True:
            cand = [x for x, d in decls.items() if d[1] == nxt and d[0] == t and d[3] is None]
            if not cand: break
            absorbed.append((cand[0], k)); k += 1; nxt -= size
        if not absorbed: continue
        for x, idx in absorbed:
            body = re.sub(rf"^\s+[\w ]+?\s*\*?\s*{x}\s*;\s*\n", "", body, count=1, flags=re.M)
            body = re.sub(rf"&{x}\b", f"&{name}[{idx}]", body)
            body = re.sub(rf"\b{x}\b", f"{name}[{idx}]", body)
            decls.pop(x)
        body = re.sub(rf"(\b{name}\s*\[){n}(\];)", rf"\g<1>{k}\2", body, count=1)
        merged.append(f"{name}[{n}->{k}]")
    return head[0] + "{" + body, merged

STRUCT_SIZE = {"SVECTOR": 8, "VECTOR": 16, "MATRIX": 32, "CVECTOR": 4, "DVECTOR": 4, "RECT": 8,
               "undefined8": 8, "longlong": 8, "ulonglong": 8}

def frame_overlay(code):
    """A stack array whose address escapes (passed as a pointer, memset/copied, cast) can be one PS1 object that
    Ghidra split into several frame-offset locals (local_70[8], local_68[8], auStack_60... for an SVECTOR[4]).
    Then every offset-named non-pointer local is placed in one byte frame at its PS1 offset, so the PC layout
    is the PS1 one. Pointer locals stay host variables (8 bytes on the PC)."""
    head = code.split("{", 1)
    if len(head) < 2: return code, 0
    body = head[1]
    decls = {}
    blobs = set()      # undefined1[4] arrays made words: where Ghidra's C lets the array decay, it is the address
    for m in re.finditer(r"^[ \t]+([A-Za-z_][\w ]*?)\s+(\w*?(?:local|Stack)_([0-9a-f]+))\s*(?:\[(\d+)\])?;[ \t]*\n", body, re.M):
        t, name, off, n = m.group(1).strip(), m.group(2), int(m.group(3), 16), m.group(4)
        if "*" in t or t.startswith(("const ", "static ")): continue
        size = PS1_SIZE.get(t) or STRUCT_SIZE.get(t)
        if not size: continue
        total = size * (int(n) if n else 1)
        if total > off or off > 0x4000: continue   # beyond any real frame: Ghidra's phantom arrays
        if n == "4" and size == 1 and re.search(rf"(?<![\w.]){name}\s*=[^=]", body):
            t, n = "u32", None                  # a 4-byte blob assigned whole: a word
            blobs.add(name)
        decls[name] = (t, off, n, total, m.group(0))
    arrays = [x for x, d in decls.items() if d[2]]
    escapes = [x for x in arrays if re.search(rf"(?<![\w.])&?{x}\b(?!\s*\[)", body.replace(decls[x][4], ""))]
    # a scalar whose address is passed to a call: the callee may write a whole struct (SVECTOR from 3 shorts)
    escapes += [x for x, d in decls.items() if not d[2] and re.search(rf"[(,]\s*(?:\([\w ]+\*\)\s*)?&{x}\b(?!\s*[\[.])", body)]
    # a 4-byte blob made a word, used where Ghidra's C lets the array decay (argument, pointer cast, x + k)
    escapes += [x for x in blobs if re.search(rf"[(,]\s*(?:\([\w ]+\)\s*)?{x}\s*[,)]|\([\w ]+\*\)\s*{x}\b|(?<![\w.&]){x}\s*\+\s*[\w(]", body.replace(decls[x][4], ""))]
    if not escapes: return code, 0
    frame = (max(d[1] for d in decls.values()) + 7) & ~7
    for name, (t, off, n, total, line) in decls.items():
        body = body.replace(line, "", 1)
        o = frame - off
        ref = f"FRAME_ARR({t}, {n}, {o})" if n else f"FRAME({t}, {o})"
        if name in blobs:
            adr = f"&FRAME(u32, {o})"
            # "(T *)x": the array's address
            body = re.sub(rf"\(([\w ]+\*)\)\s*{name}\b(?!\s*\[)", lambda _m: f"({_m.group(1)}){adr}", body)
            # the value stored by an unaligned store (unaligned_access ran before): the word itself
            body = re.sub(rf"(psx_usw\([^;]*?,\s*)(?:\((?:u?int|uint)\)\s*)?{name}(\s*\);)", rf"\g<1>{ref}\2", body)
            # "f(..., (uint)x, ...)": an integer argument, the decayed array: its PS1 address
            body = re.sub(rf"(?<=[(,])(\s*)\((?:u?int|uint|long|ulong|undefined4)\)\s*{name}(?=\s*[,)])(?!\s*\)\s*(?:>>|<<|&|\||\+|-|\*|/))",
                          lambda _m: f"{_m.group(1)}A({adr})", body)
            # "f(..., x, ...)": a pointer argument
            body = re.sub(rf"(?<=[(,])(\s*){name}(?=\s*[,)])(?!\s*\)\s*(?:>>|<<|&|\||\+|-|\*|/))",
                          lambda _m: f"{_m.group(1)}(void *){adr}", body)
            # "x + k": pointer arithmetic on the array
            body = re.sub(rf"(?<![\w.)\]&]){name}(\s*\+\s*)(?=[\w(-])", lambda _m: f"((u8 *){adr}){_m.group(1)}", body)
        body = re.sub(rf"(?<![\w.]){name}\b", lambda _m: ref, body)
    body = f"\n  u8 __frame[{frame}] __attribute__((aligned(8)));   /* PS1 stack frame layout */" + body
    return head[0] + "{" + body, len(decls)

def unaligned_access(code):
    """Ghidra's emulation of lwl/lwr and swl pairs it could not combine (the compiler scheduled them apart):
    rewritten as plain unaligned accesses. Stack blobs (undefined1 x[4]) are addressed with &x."""
    arrays = set(re.findall(r"^\s+\w[\w ]*?\s+(\w+)\s*\[\d+\];", code, re.M))
    def addr(e, k=0):
        e = e.strip()
        while True:
            m = re.fullmatch(r"\((?:int|uint)\)\s*(.+)", e)
            if not m: break
            e = m.group(1).strip()
        if e in arrays: return f"(u8 *)&{e}" + (f" + {k}" if k else "")
        return f"(void *)({e}" + (f" + {k}" if k else "") + ")"
    n = 0
    # load: uA = E + 3U & 3; uB = (uint)E & 3; L = [cast] (( *(int *)(..) << (3 - uA) * 8 | R & 0xffffffffU >> (uA + 1) * 8)
    #        & -1 << (4 - uB) * 8 | *(uint *)(..) >> uB * 8);
    LOAD = re.compile(
        r"^([ \t]*)(\w+) = [^;\n]*? \+ (?:0x[0-9a-f]+|\d+)U & 3;\n"
        r"[ \t]*(\w+) = ([^;\n]+?) & 3;\n"
        r"[ \t]*([^;=\n]+?) =\s*(\([^()]*\[\d+\]\)|\(\w+\))?\s*"
        r"\(?\s*\(\*\(int \*\)\([^;]*?\) << \(3 - \2\) \* 8 \|\s*[^;]*? & 0xffffffffU >> \(\2 \+ 1\) \* 8\)"
        r"\s*& -1 << \(4 - \3\) \* 8 \|\s*\*\(uint \*\)\([^;]*?\) >> \3 \* 8\)?;", re.M)
    def load(m):
        nonlocal n; n += 1
        cast = m.group(6) or ""
        if "[" in cast: cast = ""
        return f"{m.group(1)}{m.group(5).strip()} = {cast}psx_ulw({addr(m.group(4))});"
    code = LOAD.sub(load, code)
    # swl: p = E + K; u = (uint)p & 3; *(uint *)(p + -u) = *(uint *)(p + -u) & -1 << (u + 1) * 8 | V >> (3 - u) * 8;
    STORE = re.compile(
        r"^([ \t]*)(\w+) = (\w+) \+ (0x[0-9a-f]+|\d+);\n"
        r"[ \t]*(\w+) = \(uint\)\2 & 3;\n"
        r"[ \t]*\*\(uint \*\)\(\2 \+ -\5\) =\s*\*\(uint \*\)\(\2 \+ -\5\) & -1 << \(\5 \+ 1\) \* 8 \|\s*([^;]+?) >> \(3 - \5\) \* 8;", re.M)
    def store(m):
        nonlocal n; n += 1
        k = int(m.group(4), 0) - 3
        return f"{m.group(1)}psx_usw({addr(m.group(3), k)}, {m.group(6).strip()});"
    code = STORE.sub(store, code)
    return code, n

def convert(addr):
    src = open(GHIDRA_C).read()
    m = re.search(rf"^// ---- \w+ @ {addr:08x} ----\n(.*?)(?=^// ---- |\Z)", src, re.M | re.S)
    if not m: return f"/* {name_of(addr)}: no Ghidra output for {addr:08X} */\n"
    code = m.group(1).strip()
    notes = []

    # names (as tools/show.py)
    # "_DAT_X": an access whose size differs from the data defined at X: its size from the p-code
    def sized(m):
        a = int(m.group(1), 16)
        sz = access.get((addr, a), set())
        if len(sz) != 1 or next(iter(sz)) not in (1, 2, 4): return m.group(0)
        n = next(iter(sz))
        # a word is signed as Ghidra prints it (it adds (uint) casts where the code is unsigned)
        return f"(*({'s32' if n == 4 else 'u' + str(8 * n)} *)0x{a:08X}u)"
    code = re.sub(r"(?<!\w)_DAT_([0-9a-f]{8})\b", sized, code)
    code = re.sub(r"\bthunk_FUN_80074274\b", "memcmp", code)     # jumps into memcmp's loop
    code = re.sub(r"\bFUN_([0-9a-f]{8})\b", lambda m: name_of(int(m.group(1), 16)), code)
    code = re.sub(r"\b(?:PTR_)?(?:DAT|PTR_DAT|_DAT|PTR_FUN|PTR_LAB|[a-z]{1,3}Ram)_?([0-9a-f]{8})(?:_\d+)?\b",
                  lambda m: name_of(int(m.group(1), 16), "data"), code)
    code = re.sub(r"\b(?:PTR_)?s_\w*?_([0-9a-f]{8})\b", lambda m: name_of(int(m.group(1), 16), "data"), code)
    code = re.sub(r"\b_?UNK_([0-9a-f]{8})\b", lambda m: name_of(int(m.group(1), 16), "data"), code)
    code = re.sub(r"0xffffffff(8[0-9a-f]{7})\b", lambda m: f"0x{m.group(1).upper()}u", code)
    code = re.sub(r"\bfunc_([0-9A-Fa-f]{8})\b", lambda m: name_of(int(m.group(1), 16)), code)
    code = re.sub(r"(?m)^/\*.*?\*/\n", "", code)                     # "Possible ..." comments
    code = code.replace("_GsCOORDINATE2", "GsCOORDINATE2")
    code, nu = unaligned_access(code)
    # "switch(table[i] & 0xfffffffe) { case 0xTARGET: ..." (Ghidra switching on the loaded code address):
    # back to a switch on the index, with the indexes of each target as its case labels
    for m in list(re.finditer(r"switch\(\(u?int\)\(&switchD_\w+::switchdataD_([0-9a-f]{8})\)\[", code)):
        tbl = JTABLES.get(int(m.group(1), 16))
        st = code.find(m.group(0))
        if tbl is None or st < 0: continue
        br = match_paren(code, st + m.group(0).rfind("["))
        idx = code[st + len(m.group(0)):br]
        close = match_paren(code, st + len("switch"))
        code = code[:st] + f"switch({idx})" + code[close + 1:]
        for tgt in set(tbl):
            labels = " ".join(f"case {k}:" for k, t in enumerate(tbl) if t == tgt)
            code = re.sub(rf"\bcase 0x{tgt:x}:", labels, code)
    # byte-lane shifts left over from lwl/lwr/swl/swr emulation: MIPS variable shifts use the low 5 bits of
    # the count (a shift by 32 is undefined in C)
    code = re.sub(r"(<<|>>) \(([^()]+)\) \* 8\b", r"\1 ((((\2) * 8)) & 31)", code)

    if nu: notes.append(f"{nu} unaligned lwl/lwr/swl sequences -> psx_ulw/psx_usw")
    code = re.sub(r"\)[ \t]*\n\s*\[", ")[", code)          # "(&N)\n   [i]": one postfix expression
    # Ghidra wraps long expressions right after a cast: join them, the cast rewrites need the operand
    code = re.sub(r"(\(\s*(?:const\s+)?[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*\s*\*+\s*\))[ \t]*\n\s*", r"\1", code)
    code, merged = merge_split_arrays(code)
    if merged: notes.append("merged stack arrays: " + ", ".join(merged))

    # Ghidra partial fields first, while the base is still a plain name:
    # "X.field_0xNN" (an undefined byte) and "X._O_S_" (S bytes at offset O)
    def field(m):
        amp, base, op, off, size = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)
        obj = f"(*{base})" if op == "->" else base
        if amp: return f"((u8 *)&{obj} + {off})"
        return f"(*(u8 *)((u8 *)&{obj} + {off}))"
    code = re.sub(r"(&)?((?:\w+|\([^()]*\))(?:\[[^\]]*\])*(?:\.\w+(?:\[[^\]]*\])*)*)(\.|->)(?:field_(0x[0-9a-f]+)|_(\d+)_\d+_)",
                  lambda m: field(m) if m.group(4) else field_o(m), code)
    code, nframe = frame_overlay(code)
    if nframe: notes.append(f"{nframe} stack locals placed at their PS1 frame offsets (a local address escapes)")

    # FntPrint: Ghidra recovers no arguments (varargs); it only prints debug text
    code = re.sub(r"(?m)^(\s*)FntPrint\(\);", r"\1/* FntPrint(...): debug text, arguments not recovered */", code)

    # registers read without being set: stray a1-a3 passed on to printf-like calls
    code = re.sub(r"(?m)^(\s*)(\w+ \*?)(in_(?:a[0-3]|v[01]));", r"\1\2\3 = 0;  /*CHECK register input*/", code)

    if PROG.get("extraout_zero"):   # upper bytes of a callee's return register: 0 after bool / u16 returns
        code = re.sub(r"(?m)^(\s*)(\w+ )(extraout_var\w*);", r"\1\2\3 = 0;  /* upper bytes of the return register */", code)
        code = re.sub(r"(?m)^(\s*)(\w+ )(unaff_\w+);", r"\1\2\3 = 0;  /*CHECK a register the caller left: 0 assumed*/", code)

    # 4-byte blobs typed "undefined [4]": used as one value
    for v in re.findall(r"(?m)^\s*undefined1?\s+(\w+)\s*\[4\];", code):
        if re.search(rf"\b{v}\s*=[^=]|=\s*{v}\s*;|\({v}\)|,{v}\)", code):
            code = re.sub(rf"(?m)^(\s*)undefined1?\s+{v}\s*\[4\];", rf"\1u32 {v};", code)
    code = re.sub(r"\(undefined1?\s*\[4\]\)", "(u32)", code)
    code = re.sub(r"\*\(undefined1?\s*\(\*\)\s*\[4\]\)", "*(u32 *)", code)

    # code pointers: variables hold PS1 code addresses, calls go through PSX_CALL
    code = re.sub(r"(?m)^(\s*)code \*(\w+);", r"\1u32 \2;   /* code address */", code)
    for v in re.findall(r"(?m)^\s*u32 (\w+);   /\* code address \*/", code):
        code = re.sub(rf"\(\*{v}\)\(", f"PSX_CALL(int, (), {v})(", code)
    code = re.sub(r"\(f \*\)0x0\b", "NULL", code)
    code = re.sub(r"\(f \*\)", "(void *)", code)
    while True:
        m = re.search(r"\(\*\*?\(code \*\*?\)", code)
        if not m: break
        two = code[m.start() + 1:m.start() + 3] == "**"
        e_end = unary_end(code, m.end())
        expr = code[m.end():e_end].strip()
        close = code.index(")", e_end)
        target = f"*(u32 *)({expr})" if two else f"({expr})"
        code = code[:m.start()] + f"PSX_CALL(int, (), {target})" + code[close + 1:]
    code = re.sub(r"(?m)^\s*\n", "", code)

    # globals: the type Ghidra gave them in this function
    gl = {n: t for (f, n), t in gtypes.items() if f == addr}
    # no type here (Ghidra left it undefined in this function): the one other functions use, a pointer type
    # when this code dereferences or indexes it
    for n, ts in gtypes_any.items():
        if n in gl or not re.search(rf"\b{n}\b", code): continue
        ptrs = [t for t in ts if t[0].rstrip().endswith("*")]
        if ptrs and re.search(rf"\*\s*{n}\b|\b{n}\s*\[|\(\s*{n}\s*\+", code):
            gl[n] = max(set(ptrs), key=ptrs.count)
        elif not ptrs and ts:
            gl[n] = max(set(ts), key=ts.count)
    for n in list(gl):
        a = rev.get(n) or (int(n[2:], 16) if re.fullmatch(r"D_[0-9A-F]{8}", n) else None)
        if a is None: continue
        t, size = gl[n]
        if size == 4 and not t.rstrip().endswith("*") and \
                re.search(rf"\b{n}\s*(?:\[|->)|(?<![\w)\]])\*\s*{n}\b(?!\s*\()", code):
            pt = stale_pointer_type(a)      # the export kept a type Ghidra later changed to a pointer
            if pt:
                t = pt; gl[n] = (t, size); notes.append(f"{n}: used as a pointer, typed {t}")
        if t in ("string", "TerminatedCString", "unicode", "char[]") or t.startswith(("string", "char[")):
            code = re.sub(rf"&{n}\b|\b{n}\b", f"((char *)0x{a:08X}u)", code)
            continue
        t = ctype(t)
        am = re.fullmatch(r"(.+?)\s*\[(\d+)\]", t)
        if am:      # array: the name decays to a pointer to its first element
            el = am.group(1)
            if el.rstrip().endswith("*") or el.strip().startswith("code"): el = "u32"   # PS1 addresses: 4 bytes
            code = re.sub(rf"&{n}\b(?!\s*(?:->|\.|\[))", f"(({el} (*)[{am.group(2)}])0x{a:08X}u)", code)
            code = re.sub(rf"\b{n}\b", f"(({el} *)0x{a:08X}u)", code)
            continue
        slot = "u32" if t.rstrip().endswith("*") or t.strip().startswith("code") else t   # pointer slots: 4 bytes
        code = re.sub(rf"&{n}\b(?!\s*(?:->|\.|\[))", f"(({slot} *)0x{a:08X}u)", code)
        if t.rstrip().endswith("*"):     # pointer stored in RAM: 4 bytes
            # writes "N = v" store the address; reads convert it
            code = re.sub(rf"(?<![\w*])\b{n}\b(?=\s*=[^=])", f"*(u32 *)0x{a:08X}u /*ptr*/", code)
            # "*N": the value it points at
            code = re.sub(rf"(?<![\w*)\]])\*\s*{n}\b(?!\s*\()", f"(*(({t})P(*(u32 *)0x{a:08X}u)))", code)
            code = re.sub(rf"(?<![\w*])\b{n}\b", f"(({t})P(*(u32 *)0x{a:08X}u))", code)
            code = code.replace(f"*(u32 *)0x{a:08X}u /*ptr*/", f"*(u32 *)0x{a:08X}u /*=A()*/")
        elif t.startswith("code"):
            code = re.sub(rf"\b{n}\b", f"(*(u32 *)0x{a:08X}u)", code)
        else:
            code = re.sub(rf"\b{n}\b", f"(*({t} *)0x{a:08X}u)", code)

    # string literals -> PS1 addresses
    def lit(m):
        s = unescape(m.group(1))
        a, n = find_string(s)
        if a is None: return m.group(0) + " /*CHECK string not in image: host copy*/"
        return f"((char *)0x{a:08X}u /* \"{m.group(1)}\" */)" + (f" /*CHECK {n} copies*/" if n > 1 else "")
    code = re.sub(r'"((?:[^"\\]|\\.)*)"', lit, code)

    code = ctype(code)

    # "T **name" declarations -> u32 *name (pointer slots are 4 bytes)
    pp = re.findall(r"^\s*(?:const\s+)?\w+\s*\*\*+\s*(\w+);", code, re.M)
    code = re.sub(r"^(\s*)(?:const\s+)?\w+\s*\*\*+(\s*\w+;)", r"\1u32 *\2  /* was T**: elements are PS1 addresses */", code, flags=re.M)
    sig_pp = re.findall(r"\w+\s*\*\*+\s*(param_\d+)", code.split("{", 1)[0])
    if sig_pp:
        code = re.sub(r"\w+\s*\*\*+\s*(param_\d+)", r"u32 *\1", code, count=len(sig_pp))
        pp += sig_pp

    # "*(T **)E" loads/stores and "(T *)E" casts
    out = []; i = 0
    while True:
        m = CAST.search(code, i)
        if not m: out.append(code[i:]); break
        start, castend = m.start(), m.end()
        t = m.group(1).strip()
        e_end = unary_end(code, castend)
        expr = code[castend:e_end].strip()
        if not expr or re.fullmatch(r"\(\s*[A-Za-z_]\w*\s*\)", m.group(0)):
            out.append(code[i:castend]); i = castend; continue
        stars = t.count("*"); base = t.rstrip("* ").strip()
        before = code[:start].rstrip()
        deref = start > 0 and before.endswith("*") and not re.search(r"[\w)\]]\s*\*$", before)
        double = before.endswith("**") and not re.search(r"[\w)\]]\s*\*\*$", before)
        inner = rewrite_expr(expr)
        if base == "code" and stars == 1:
            out.append(code[i:start] + f"(u32)({inner})"); i = e_end; continue
        if stars >= 2 and deref:
            pre = code[i:start].rstrip()[:-1]
            rest = code[e_end:]
            mw = re.match(r"\s*=(?!=)", rest)
            if mw and not double:
                rend = rhs_end(code, e_end + mw.end())
                rhs = code[e_end + mw.end():rend].strip()
                out.append(pre + f"*(u32 *){wrapP(inner)} = A({rhs})"); i = rend; continue
            elem = base + " " + "*" * (stars - 1)
            out.append(pre + f"(({elem})P(*(u32 *){wrapP(inner)}))"); i = e_end; continue
        if stars >= 2:
            out.append(code[i:start] + f"(u32 *){wrapP(inner)} /*CHECK was ({t})*/"); i = e_end; continue
        out.append(code[i:start] + f"({t}){wrapP(inner)}"); i = e_end
    code = "".join(out)

    # libgs structures keep PS1 addresses (GsPTR) where Ghidra has pointers: "X->org[i]" -> "((GsOT_TAG *)P(X->org))[i]"
    PTRF = {"org": "GsOT_TAG", "tag": "GsOT_TAG"}
    for fld, t in PTRF.items():
        while True:
            m = re.search(rf"(->|\.){fld}\b(?=\s*\[)", code)
            if not m: break
            st = left_start(code, m.start())
            code = code[:st] + f"(({t} *)P({code[st:m.end()]}))" + code[m.end():]

    # calls through code pointers
    code = re.sub(r"\(\*\(u32\)\(", "PSX_CALL(int, (), (", code)

    # functions used as values -> code addresses
    for n in set(re.findall(r"\b(func_[0-9A-F]{8}|[A-Za-z][A-Za-z0-9_]+)\b(?!\s*\()", code)):
        fa = rev.get(n) if n in rev else (int(n[5:], 16) if re.fullmatch(r"func_[0-9A-F]{8}", n) else
                                          int(n[-8:], 16) if re.fullmatch(rf"{FPREFIX}[0-9A-F]{{8}}", n) else None)
        if fa is not None and fa < GAME_TEXT_END and fa >= GAME_TEXT_START and n not in sony and \
                not re.search(rf"\b{n}\s*\(", code.split("{", 1)[0]):
            code = re.sub(rf"(?<![\w.>]){n}\b(?!\s*\()", f"ADDR_{n}", code)

    # Sony APIs that take a callback get the PC function for the game's code address
    for api in ("VSyncCallback", "DrawSyncCallback", "CdSyncCallback", "CdReadyCallback", "CdReadCallback",
                "InterruptCallback", "DMACallback", "SpuSetTransferCallback", "SpuSetIRQCallback"):
        for m in reversed(list(re.finditer(rf"\b{api}\(", code))):
            st = m.end(); en = rhs_end(code, st)
            arg = code[st:en].strip()
            if arg in ("NULL", "0", "(void *)0x0") or arg.startswith("PSX_CB("): continue
            code = code[:st] + f"PSX_CB({arg})" + code[en:]

    # "x - K < N" with x an unsigned narrow value: Ghidra keeps it unsigned (the MIPS code does addiu + sltiu),
    # C would promote x to a signed int (0 - 1 < 3 is then true)
    narrow = set(re.findall(r"\b(?:u8|u16|u_char|u_short)\s*\*?\s*(\w+)\s*(?:\[\d+\])?\s*[;,)]", code))
    names = "|".join(sorted(map(re.escape, narrow), key=len, reverse=True)) or "(?!x)x"
    operand = (rf"(?:\*\s*(?:{names})\b|\b(?:{names})\s*\[[^\[\]]*\]|\b(?:{names})\b(?!\s*\[)"
               r"|\(\*\((?:u8|u16) \*\)0x[0-9A-F]{8}u\)|\*\((?:u8|u16) \*\)P\([^()]*(?:\([^()]*\)[^()]*)*\))")
    code = re.sub(rf"(?<![\w\])])({operand})\s*-\s*(0x[0-9a-fA-F]+|\d+)U?\s*(<=|>=|<|>)(?!<|>)",
                  r"(u32)(\1 - \2) \3", code)
    code = re.sub(rf"(?<![\w\])])(0x[0-9a-fA-F]+|\d+)U?\s*(<=|>=|<|>)\s*({operand})\s*-\s*(0x[0-9a-fA-F]+|\d+)U?(?=\s*(?:\)|&&|\|\||;|\?))",
                  r"\1 \2 (u32)(\3 - \4)", code)

    # signature: port name
    fname = name_of(addr)
    code = re.sub(r"\bFatal\(\)", f'Fatal("{fname}")', code)   # the PS1 ignores the message; Ghidra drops it
    code = re.sub(r"^(.*?)\b\w+\s*\(", lambda m: f"{m.group(1)}{fname}(", code, count=1, flags=re.S)
    # scratchpad literals: mapped elsewhere on the PC (SPAD() in common.h)
    code = re.sub(r"(?<![\w])0x1[Ff]80([0-9A-Fa-f]{4})[uU]?\b", lambda m: f"SPAD(0x1F80{m.group(1).upper()}u)", code)
    hdr = f"/* PS1 0x{addr:08X} */" + ("".join(f"\n/*CHECK {n} */" for n in notes))
    return hdr + "\n" + code + "\n"

_rettypes = None
def stale_pointer_type(a):
    """A global the globals export typed as a 4-byte value while the decompilation uses it as a pointer (seen in
    MENU.EXE's export, never in MAIN's): its pointer type from what Ghidra assigns to it, a cast "(T *)" or a call
    whose return type is a pointer. None if nothing says."""
    global _rettypes
    src = open(GHIDRA_C).read()
    if _rettypes is None:
        _rettypes = {}
        for m in re.finditer(r"^// ---- \w+ @ ([0-9a-f]{8}) ----\n\s*(?:/\*.*?\*/\s*)*([^\n(]*?)\b\w+\s*\(", src, re.M | re.S):
            _rettypes[int(m.group(1), 16)] = m.group(2).strip()
    d = f"DAT_{a:08x}"
    for m in re.finditer(rf"\b{d}\s*=\s*\(([\w ]+\*)\)", src):
        return m.group(1).strip()
    for m in re.finditer(rf"\b{d}\s*=\s*FUN_([0-9a-f]{{8}})\(", src):
        rt = _rettypes.get(int(m.group(1), 16), "")
        if rt.endswith("*"): return rt
    return None

def field_o(m):
    """X._O_S_: S bytes at offset O"""
    amp, base, op = m.group(1), m.group(2), m.group(3)
    mm = re.search(r"_(\d+)_(\d+)_$", m.group(0))
    off, size = int(mm.group(1)), int(mm.group(2))
    obj = f"(*{base})" if op == "->" else base
    t = {1: "u8", 2: "u16", 4: "u32"}.get(size, "u8")
    return f"(({t} *)((u8 *)&{obj} + {off}))" if amp else f"(*({t} *)((u8 *)&{obj} + {off}))"

def left_start(s, i):
    """start of the postfix expression that ends just before s[i] (e.g. before "->field")"""
    j = i
    while True:
        while j > 0 and s[j - 1] == " ": j -= 1
        if j > 0 and s[j - 1] in ")]":
            o = {")": "(", "]": "["}[s[j - 1]]; d = 0; k = j - 1
            while k >= 0:
                if s[k] in ")]": d += 1
                elif s[k] in "([":
                    d -= 1
                    if d == 0: break
                k -= 1
            j = k
            if s[j] == "[": continue            # a[i]: keep going left to a
            m = re.search(r"[A-Za-z_]\w*\s*$", s[:j])   # f(...) call
            if m: j = m.start()
        else:
            m = re.search(r"[A-Za-z_]\w*$", s[:j])
            if m: j = m.start()
        m = re.search(r"(->|\.)\s*$", s[:j])   # a.b->c: continue through member chains
        if m: j = m.start(); continue
        return j

def wrapP(e):
    e = e.strip()
    if re.fullmatch(r"0x[0-9A-Fa-f]{8}u", e): return e
    if e.startswith("(") and match_paren(e, 0) == len(e) - 1: return f"P{e}"
    return f"P({e})"

def rewrite_expr(e):
    """inner expressions get the same cast treatment"""
    if CAST.search(e):
        saved = e
        try:
            return _conv_casts(e)
        except Exception:
            return saved
    return e

def _conv_casts(code):
    out = []; i = 0
    while True:
        m = CAST.search(code, i)
        if not m: out.append(code[i:]); break
        start, castend = m.start(), m.end()
        t = m.group(1).strip()
        e_end = unary_end(code, castend)
        expr = code[castend:e_end].strip()
        if not expr: out.append(code[i:castend]); i = castend; continue
        stars = t.count("*"); base = t.rstrip("* ").strip()
        deref = code[:start].rstrip().endswith("*") and not re.search(r"[\w)\]]\s*\*$", code[:start].rstrip())
        inner = rewrite_expr(expr)
        if stars >= 2 and deref:
            pre = code[i:start].rstrip()[:-1]
            elem = base + " " + "*" * (stars - 1)
            out.append(pre + f"(({elem})P(*(u32 *){wrapP(inner)}))"); i = e_end; continue
        if base == "code": out.append(code[i:start] + f"(u32)({inner})"); i = e_end; continue
        out.append(code[i:start] + f"({t}){wrapP(inner)}"); i = e_end
    return "".join(out)

def resolve(arg):
    if arg.startswith("0x"): return int(arg, 16)
    if re.fullmatch(r"func_[0-9A-Fa-f]{8}", arg): return int(arg[5:], 16)
    if re.fullmatch(rf"{FPREFIX}[0-9A-Fa-f]{{8}}", arg): return int(arg[-8:], 16)
    return rev[arg]

if __name__ == "__main__":
    args = sys.argv[1:]; outp = None
    if "-o" in args: k = args.index("-o"); outp = args[k + 1]; del args[k:k + 2]
    def safe(a):
        try: return convert(resolve(a))
        except Exception as e:
            import traceback; traceback.print_exc()
            return f"/* {a}: g2c failed: {type(e).__name__}: {e} */\n"
    text = "\n".join(safe(a) for a in args)
    if outp: open(outp, "a").write(text + "\n")
    else: print(text)
