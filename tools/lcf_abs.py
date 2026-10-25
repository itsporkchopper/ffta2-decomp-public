#!/usr/bin/env python3
"""Define absolute symbols in the generated LCF.

    lcf_abs.py LCF SYMS

SYMS lists one `abs_XXXXXXXX` name per line (written by configure.py from the
registered sources). Each becomes `abs_XXXXXXXX = 0xXXXXXXXX;` at the top of
SECTIONS. Sources use them to reproduce literal-pool words that hold a bare
constant with no relocation: `extern char abs_0000000b[]; f((s32)abs_0000000b);`
compiles to `ldr r0, =abs_0000000b`, which links to the word 0xb.
"""
from __future__ import annotations
import sys
from pathlib import Path


def main() -> int:
    lcf, syms = Path(sys.argv[1]), Path(sys.argv[2])
    names = [s for s in syms.read_text().split() if s]
    text = lcf.read_text()
    lines = [l for l in text.splitlines() if not l.strip().startswith("abs_")]
    out = []
    for l in lines:
        out.append(l)
        if l.strip() == "SECTIONS {":
            out.extend(f"    {n} = 0x{n[4:]};" for n in names)
    lcf.write_text("\n".join(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
