#!/usr/bin/env python3
"""ppm2png.py in.ppm out.png [scale]  (no PIL needed)"""
import sys, zlib, struct
def main():
    data = open(sys.argv[1], "rb").read()
    parts = data.split(b"\n", 3)
    w, h = map(int, parts[1].split()); px = parts[3]
    rows = b"".join(b"\0" + px[y * w * 3:(y + 1) * w * 3] for y in range(h))
    def chunk(t, d): return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xffffffff)
    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)) + \
          chunk(b"IDAT", zlib.compress(rows, 6)) + chunk(b"IEND", b"")
    open(sys.argv[2], "wb").write(png)
main()
