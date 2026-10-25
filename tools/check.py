#!/usr/bin/env python3
"""Compare a built ROM against the original by SHA-1; on mismatch, report the
first differing offset and which ROM region covers it."""
from __future__ import annotations
import hashlib
import struct
import sys

EXPECTED_SHA1 = "7ec7646c527be6af87e3c7ab0ed454f952842001"


def regions(rom: bytes):
    u32 = lambda o: struct.unpack_from("<I", rom, o)[0]
    out = [("header", 0, 0x4000), ("arm9", u32(0x20), u32(0x20) + u32(0x2C)),
           ("arm7", u32(0x30), u32(0x30) + u32(0x3C))]
    fat = u32(0x48)
    for i in range(u32(0x54) // 32):
        ovl = struct.unpack_from("<8I", rom, u32(0x50) + i * 32)
        start, end = struct.unpack_from("<II", rom, fat + ovl[6] * 8)
        out.append((f"ov{ovl[0]:03d}", start, end))
    return out


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: check.py <rom.nds>", file=sys.stderr)
        return 2
    rom = open(sys.argv[1], "rb").read()
    digest = hashlib.sha1(rom).hexdigest()
    if digest == EXPECTED_SHA1:
        print(f"OK {sys.argv[1]} {digest}")
        return 0
    print(f"MISMATCH {sys.argv[1]} {digest} (expected {EXPECTED_SHA1})")
    try:
        base = open("baserom.nds", "rb").read()
    except FileNotFoundError:
        return 1
    n = min(len(rom), len(base))
    first = next((i for i in range(n) if rom[i] != base[i]), n)
    where = next((name for name, s, e in regions(base) if s <= first < e), "other")
    print(f"first difference at 0x{first:x} ({where}); sizes {len(rom)} vs {len(base)}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
