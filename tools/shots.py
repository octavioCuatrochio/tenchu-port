#!/usr/bin/env python3
"""shots.py <seconds> <frames,...> [pad script] : run the port offscreen, convert the screenshots,
make sheet.png (4 per row) in the scratch dir given by $SHOTDIR (default: cwd)."""
import os, sys, glob, subprocess, struct, zlib
secs, frames = sys.argv[1], sys.argv[2]
pad = sys.argv[3] if len(sys.argv) > 3 else ""
d = os.environ.get("SHOTDIR", os.getcwd())
for f in glob.glob(d + "/tenchu_shot_*"): os.remove(f)
env = dict(os.environ, TENCHU_SHOT=frames, SDL_VIDEODRIVER="offscreen")
if pad: env["TENCHU_PAD"] = pad
exe = os.path.expanduser("~/tenchu/pc/build/tenchu")
disc = os.path.expanduser("~/tenchu/Tenchu - Stealth Assassins (USA).bin")
with open(d + "/run.txt", "wb") as log:
    try: subprocess.run([exe, disc], cwd=d, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=float(secs))
    except subprocess.TimeoutExpired: pass
for l in open(d + "/run.txt", errors="replace"):
    if any(k in l for k in ("UNIMPL", "CRASH", "EXEC", "Fatal")): print(l.rstrip())
shots = sorted(glob.glob(d + "/tenchu_shot_*.ppm"), key=lambda f: int(f.split("_")[-1][:-4]))
def load(f):
    data = open(f, "rb").read(); p = data.split(b"\n", 3); w, h = map(int, p[1].split()); return w, h, p[3]
def png(path, W, H, px):
    rows = b"".join(b"\0" + bytes(px[y * W * 3:(y + 1) * W * 3]) for y in range(H))
    ch = lambda t, x: struct.pack(">I", len(x)) + t + x + struct.pack(">I", zlib.crc32(t + x) & 0xffffffff)
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n" + ch(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0)) + ch(b"IDAT", zlib.compress(rows, 6)) + ch(b"IEND", b""))
imgs = []
for f in shots:
    w, h, px = load(f); png(f[:-4] + ".png", w, h, px)
    tw, th = w // 2, h // 2
    t = bytearray(tw * th * 3)
    for y in range(th):
        row = px[(y * 2) * w * 3:(y * 2 + 1) * w * 3]
        t[y * tw * 3:(y + 1) * tw * 3] = b"".join(row[x * 6:x * 6 + 3] for x in range(tw))
    imgs.append((tw, th, t))
if imgs:
    cols = min(3, len(imgs)); tw, th = imgs[0][0], imgs[0][1]; rows = (len(imgs) + cols - 1) // cols
    W, H = cols * tw, rows * th; sheet = bytearray(W * H * 3)
    for i, (_, _, t) in enumerate(imgs):
        cx, cy = (i % cols) * tw, (i // cols) * th
        for y in range(th): sheet[((cy + y) * W + cx) * 3:((cy + y) * W + cx + tw) * 3] = t[y * tw * 3:(y + 1) * tw * 3]
    png(d + "/sheet.png", W, H, sheet)
print("shots:", [os.path.basename(f)[12:-4] for f in shots])
