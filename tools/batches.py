#!/usr/bin/env python3
"""Split unmatched functions (size > 4) into batches under build/batches/.

    batches.py [MAX_FUNCS] [MAX_BYTES]
"""
from __future__ import annotations
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, load_symbols, matched_functions  # noqa: E402


def main() -> int:
    max_funcs = int(sys.argv[1]) if len(sys.argv) > 1 else 40
    max_bytes = int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x1800
    syms = load_symbols()
    done = matched_functions()
    by = {}
    for s in syms.values():
        if s.kind == "function" and s.name not in done and s.size > 4:
            by.setdefault(s.module, []).append(s)
    out = ROOT / "build" / "batches"
    out.mkdir(parents=True, exist_ok=True)
    for old in out.glob("*.txt"):
        old.unlink()
    n = 0
    for mod in sorted(by, key=lambda m: (m == "main", m)):
        cur, size = [], 0
        for s in sorted(by[mod], key=lambda s: s.addr):
            cur.append(s)
            size += s.size
            if len(cur) >= max_funcs or size >= max_bytes:
                (out / f"{n:03d}.txt").write_text(
                    "".join(f"{x.name} {x.addr:#010x} size={x.size:#x} {x.mode}\n" for x in cur))
                n, cur, size = n + 1, [], 0
        if cur:
            (out / f"{n:03d}.txt").write_text(
                "".join(f"{x.name} {x.addr:#010x} size={x.size:#x} {x.mode}\n" for x in cur))
            n += 1
    print(f"{n} batches in {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
