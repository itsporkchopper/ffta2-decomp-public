#!/usr/bin/env python3
"""Where the unmatched code is and what kind of difference each draft has.

    census.py [-j JOBS] [--out FILE]

Scores and classifies (match.py diff) every unmatched function over 4
bytes that is not hand-written assembly, then prints totals by kind of
difference (no draft, compile error, size, pool, registers, slots,
schedule, mixed) and by size class, in functions and bytes, then by
shape (match.py align: instructions only one side has once registers and
stack slots are ignored): same shape, moved only (scheduling), a few
(at most 8) one-sided instructions, more. Writes one row per function to
FILE (default build/census.tsv): name, module, size, score, size
difference, verdict, per-tag counts, shape (runs, ROM-only, ours-only,
moved). Use it to decide which tool or batch group would move the most
bytes: same-shape drafts need register and slot work (search.py, the
guide's register recipes), the rest a structural fix first. Compiles each
draft four times; -j 2 by default because agents share the machine.
"""
from __future__ import annotations
import argparse
import contextlib
import io
import multiprocessing
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, compiler_for, load_symbols, matched_functions, score_detail, source_path  # noqa: E402


def candidates() -> list:
    syms = load_symbols()
    done = matched_functions()
    asm_list = ROOT / "tools" / "asm_functions.txt"
    asm = {l.split()[0] for l in asm_list.read_text().splitlines() if l.strip() and not l.startswith("#")}
    out = []
    for s in sorted(syms.values(), key=lambda s: (s.module, s.addr)):
        if s.kind != "function" or s.name in done or s.size <= 4 or s.name in asm:
            continue
        if s.module == "main" and s.mode == "thumb" and s.addr < 0x02000800:
            continue  # BIOS stubs
        out.append((s.name, s.module, s.size, str(source_path(s))))
    return out


def classify(item) -> tuple:
    import diffkind
    name, module, size, src = item
    if not Path(src).exists():
        return name, module, size, "", 0, "nodraft", "", ""
    mwcc = compiler_for(name)
    with contextlib.redirect_stdout(io.StringIO()):
        try:
            sc, delta = score_detail(name, None, mwcc)
            r = diffkind.classify(name, None, mwcc)
        except SystemExit:
            return name, module, size, "", 0, "compile-error", "", ""
    v = r["verdict"]
    if sc >= 99999:
        return name, module, size, sc, delta, "compile-error", "", ""
    tags = ",".join(f"{k}:{n}" for k, n in sorted(r.get("tags", {}).items()))
    return name, module, size, sc, delta, v, tags, shape(name, mwcc) if v != "match" else ""


def shape(name: str, mwcc: str) -> str:
    """runs:N,rom:N,ours:N,moved:N from match.py align, or "" if it fails."""
    import align
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            groups, counts = align.analyse(name, None, mwcc)[6:8]
    except (SystemExit, Exception):
        return ""
    side = lambda k: sum(c for (_, s), c in counts.items() if s == k)
    return f"runs:{len(groups)},rom:{side(0)},ours:{side(1)},moved:{side(2)}"


def shape_class(sh: str) -> str:
    if not sh:
        return "unknown"
    d = dict(x.split(":") for x in sh.split(","))
    one_sided = int(d["rom"]) + int(d["ours"])
    if d["runs"] == "0":
        return "same shape"
    if one_sided == 0:
        return "moved only"
    return "1-8 one-sided" if one_sided <= 8 else "more"



def size_class(size: int) -> str:
    return "<0x100" if size < 0x100 else "<0x400" if size < 0x400 else "<0x800" if size < 0x800 else ">=0x800"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-j", "--jobs", type=int, default=2)
    ap.add_argument("--out", default=str(ROOT / "build" / "census.tsv"))
    a = ap.parse_args(argv)
    items = candidates()
    with multiprocessing.get_context("fork").Pool(a.jobs) as pool:
        rows = list(pool.imap(classify, items, chunksize=4))
    Path(a.out).write_text("".join("\t".join(str(x) for x in r) + "\n" for r in rows))
    total_b = sum(r[2] for r in rows)
    by_v: dict = defaultdict(lambda: [0, 0])
    by_vs: dict = defaultdict(lambda: [0, 0])
    by_sh: dict = defaultdict(lambda: [0, 0])
    for name, module, size, sc, delta, v, tags, sh in rows:
        if v not in ("nodraft", "compile-error", "match"):
            by_sh[shape_class(sh)][0] += 1
            by_sh[shape_class(sh)][1] += size
        by_v[v][0] += 1
        by_v[v][1] += size
        by_vs[(v, size_class(size))][0] += 1
        by_vs[(v, size_class(size))][1] += size
    print(f"{len(rows)} unmatched functions, {total_b:#x} bytes ({total_b} bytes)")
    print(f"{'kind':<14} {'funcs':>6} {'bytes':>9} {'share':>6}   by size class (funcs/bytes)")
    classes = ["<0x100", "<0x400", "<0x800", ">=0x800"]
    for v, (n, b) in sorted(by_v.items(), key=lambda x: -x[1][1]):
        per = "  ".join(f"{c} {by_vs[(v, c)][0]}/{by_vs[(v, c)][1]:#x}" for c in classes if by_vs[(v, c)][0])
        print(f"{v:<14} {n:>6} {b:>9} {b / total_b * 100:5.1f}%   {per}")
    print(f"{'shape':<14} {'funcs':>6} {'bytes':>9} {'share':>6}   (match.py align; drafts that compile)")
    for c in ("same shape", "moved only", "1-8 one-sided", "more", "unknown"):
        if c in by_sh:
            n, b = by_sh[c]
            print(f"{c:<14} {n:>6} {b:>9} {b / total_b * 100:5.1f}%")
    print(f"rows: {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
