#!/usr/bin/env python3
"""List small unmatched functions that agents already tried and that are
close: candidates for a background permuter sweep instead of another agent.

    stragglers.py [MAX_SCORE] [MAX_SIZE]     defaults: 6, 0x400

A function qualifies when it is unmatched and not hand-written asm, smaller
than MAX_SIZE bytes, has a docs/attempts.tsv row (at least one failed
attempt), and its current draft scores 1..MAX_SCORE. Prints
`name score size`, closest first; feed the names to
`python3 tools/permute.py sweep SECS JOBS FUNC...`.
"""
from __future__ import annotations
import contextlib
import io
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, compiler_for, load_symbols, matched_functions, score, source_path  # noqa: E402


def main(argv: list[str]) -> int:
    if len(argv) > 2:
        print(__doc__, file=sys.stderr)
        return 2
    max_score = int(argv[0]) if argv else 6
    max_size = int(argv[1], 0) if len(argv) > 1 else 0x400
    syms = load_symbols()
    done = matched_functions()
    asm = {l.strip() for l in (ROOT / "tools/asm_functions.txt").read_text().splitlines()
           if l.strip() and not l.startswith("#")}
    tried = {l.split("\t", 1)[0] for l in (ROOT / "docs/attempts.tsv").read_text().splitlines()
             if l and not l.startswith("#")}
    rows = []
    for name in sorted(tried):
        s = syms.get(name)
        if s is None or name in done or name in asm or s.size >= max_size or not source_path(s).exists():
            continue
        with contextlib.redirect_stdout(io.StringIO()):
            sc = score(name, None, compiler_for(name))
        if 1 <= sc <= max_score:
            rows.append((sc, s.size, name))
    for sc, size, name in sorted(rows):
        print(f"{name} {sc} {size:#x}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
