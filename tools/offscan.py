#!/usr/bin/env python3
"""Find the ARM-mode loads of a structure offset in the ROM's code.

    offscan.py OFFSET [--width N]

Scans build/arm9.bin and every build/arm9_ovNNN.bin (base address = the
lowest symbol address of that overlay's symbols.txt) for ARM loads whose
displacement from some base register lands in [OFFSET, OFFSET + N):

  * a direct immediate load: ldr / ldrb (12-bit offset) or ldrh / ldrsh /
    ldrsb (8-bit offset) from [rB, #OFFSET], rB not pc;
  * an `add rA, rB, #K` followed within 7 instructions by such a load from
    [rA, #o] with K + o in range (how mwccarm reaches halfwords past 0xff),
    stopping at a write to rA.

Prints "address kind K+o function module" per hit. The base register is
not resolved: a hit says only that some code loads that displacement, so
the reader decides which structure it is. Thumb code, register-offset
loads and block transfers are not scanned. Used for docs/formats/efx.md
(node +0x224).
"""

import glob
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYM = re.compile(r"(\S+) kind:function\((\w+),size=(0x[0-9a-f]+)\) addr:(0x[0-9a-f]+)")


def rot_imm(w):
    r = ((w >> 8) & 15) * 2
    v = w & 0xff
    return ((v >> r) | (v << (32 - r))) & 0xffffffff if r else v


def load_offset(v):
    """(base register, immediate offset, kind) of an ARM immediate load with
    a positive offset, else None."""
    if v >> 28 == 0xf:
        return None
    if (v & 0x0e500090) == 0x00500090 and (v >> 5) & 3 and (v >> 23) & 1:    # ldrh/ldrsb/ldrsh, P=1 U=1 imm
        if not (v >> 21) & 1 or (v >> 24) & 1:
            return (v >> 16) & 15, ((v >> 8) & 15) << 4 | (v & 15), "h"
    if (v & 0x0e100000) == 0x04100000 and (v >> 23) & 1 and (v >> 24) & 1:    # ldr/ldrb imm, P=1 U=1
        return (v >> 16) & 15, v & 0xfff, "b" if (v >> 22) & 1 else "w"
    return None


def scan(code, base, lo, hi):
    """[(address, kind, displacement)] in CODE loaded at BASE."""
    hits = []
    n = len(code) // 4
    words = struct.unpack_from("<%dI" % n, code)
    for i, w in enumerate(words):
        lo_ = load_offset(w)
        if lo_ and lo_[0] != 15 and lo <= lo_[1] < hi:          # not a pc-relative pool load
            hits.append((base + 4 * i, lo_[2], lo_[1]))
        if (w & 0xfff00000) != 0xe2800000:            # add rd, rn, #imm, always
            continue
        ra, k = (w >> 12) & 15, rot_imm(w)
        if k > hi:
            continue
        for j in range(1, 8):
            if i + j >= n:
                break
            v = words[i + j]
            lv = load_offset(v)
            if lv and lv[0] == ra and lo <= k + lv[1] < hi:
                hits.append((base + 4 * (i + j), "add+" + lv[2], k + lv[1]))
            if (v >> 12) & 15 == ra and (v & 0x0c000000) in (0, 0x04000000):   # rA overwritten
                if not ((v & 0x0c000000) == 0x04000000 and not (v >> 20) & 1):  # a store keeps rA
                    break
    return hits


def modules(root):
    cfg = os.path.join(root, "config", "usa", "arm9")
    out = [(os.path.join(root, "build", "arm9.bin"), 0x02000000, os.path.join(cfg, "symbols.txt"))]
    for sym in sorted(glob.glob(os.path.join(cfg, "overlays", "ov*", "symbols.txt"))):
        name = os.path.basename(os.path.dirname(sym))
        addrs = [int(m.group(4), 16) for m in (SYM.match(l) for l in open(sym)) if m]
        binp = os.path.join(root, "build", "arm9_%s.bin" % name)
        if addrs and os.path.exists(binp):
            out.append((binp, min(addrs), sym))
    return out


def function_at(syms, addr):
    for start, size, name in syms:
        if start <= addr < start + size:
            return name
    return "?"


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    off = int(argv[0], 0)
    width = int(argv[argv.index("--width") + 1]) if "--width" in argv else 1
    for binp, base, sym in modules(ROOT):
        syms = [(int(m.group(4), 16), int(m.group(3), 16), m.group(1)) for m in (SYM.match(l) for l in open(sym)) if m]
        with open(binp, "rb") as f:
            code = f.read()
        for addr, kind, disp in scan(code, base, off, off + width):
            print("0x%08x %-6s 0x%x %s %s" % (addr, kind, disp, function_at(syms, addr), os.path.basename(binp)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
