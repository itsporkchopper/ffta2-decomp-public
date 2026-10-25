#!/usr/bin/env python3
"""Report matched functions and code bytes per module.

A function counts as matched when its source file is registered as complete
in the module's delinks.txt (the full build proves it byte-identical).
"""
from __future__ import annotations
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import load_symbols, matched_functions  # noqa: E402


def main() -> int:
    if sys.argv[1:]:
        print(__doc__ or "progress.py takes no arguments", file=sys.stderr)
        return 2
    syms = load_symbols()
    done = matched_functions()
    rows = {}
    for s in syms.values():
        if s.kind != "function":
            continue
        r = rows.setdefault(s.module, [0, 0, 0, 0])
        r[0] += 1
        r[2] += s.size
        if s.name in done:
            r[1] += 1
            r[3] += s.size
    tot = [sum(r[i] for r in rows.values()) for i in range(4)]
    print(f"{'module':<8} {'funcs':>13} {'bytes':>22}")
    for mod in sorted(rows, key=lambda m: (m != "main", m)):
        f, fm, b, bm = rows[mod]
        print(f"{mod:<8} {fm:>5}/{f:<5} {fm / f * 100 if f else 0:5.1f}%  {bm:>8}/{b:<8} {bm / b * 100 if b else 0:5.1f}%")
    f, fm, b, bm = tot
    print(f"{'total':<8} {fm:>5}/{f:<5} {fm / f * 100:5.1f}%  {bm:>8}/{b:<8} {bm / b * 100:5.1f}%")
    return 0


if __name__ == "__main__":
    sys.exit(main())
