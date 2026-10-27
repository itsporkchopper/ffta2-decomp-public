#!/usr/bin/env python3
"""Try one search.py mutation on every unmatched draft and list what it
improves.

    trial.py MUTATION [-j JOBS] [--funcs FILE] [--out DIR]
    trial.py --list

MUTATION is one of the names --list prints (each is one of search.py's
mutate-mode generators). For every unmatched function with a draft in
src/, every variant the mutation makes is scored with match.py; the best
one per function is kept in DIR (default build/trial/MUTATION/FUNC.c) and
printed when it beats the draft:

    FUNC  draft-score  best-score  what changed  variants

Nothing in src/ is touched: read and check a variant before copying it.
Cross-draft trials of single mutations found func_ov000_01ffd46c (const
extern), func_ov008_02137bdc (fold) and several smaller gains
(docs/research/mwcc-regalloc.md). Before handing a variant on, check that
the draft on main is still the one the trial read and that the function
is not in a claimed batch (claim.py list). -j 2 by default (agents share the
machine); runs at nice 10 like search.py.
"""
from __future__ import annotations
import argparse
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, asm_functions, load_symbols, matched_functions, source_path  # noqa: E402
import search  # noqa: E402

MUTATIONS = {
    "const": ("_const_externs", "`const` on extern data the function only reads"),
    "size": ("_sized_externs", "a size for unsized extern arrays (gap to the next symbol)"),
    "fold": ("_fold_assignments", "`A = E; f(E)` folded to `f(A = E)`"),
    "postinc": ("_split_postinc", "`x[j++] = v;` -> `x[j] = v; j++;`"),
    "inline": ("_inline_locals", "inline a once-assigned side-effect-free local into all its uses"),
    "reassoc": ("_reassoc", "regroup address arithmetic in one pointer type's element units"),
    "toptest": ("_top_test_loops", "while/for loops rewritten to test at the top and end with a goto"),
    "swap": ("_swaps", "exchange two adjacent independent whole statements"),
    "commute": ("_commutes", "`a OP b` -> `b OP a` (+ * & | ^ == !=) for whole simple expressions"),
}


def score(func: str, path: Path) -> int | None:
    r = subprocess.run([sys.executable, str(ROOT / "tools/match.py"), "score", func, str(path)],
                       capture_output=True, text=True, cwd=ROOT)
    try:
        return int(r.stdout.strip().splitlines()[-1])
    except (ValueError, IndexError):
        return None


def variants(func: str, text: str, method: str) -> list:
    src = search.Source(text, func)
    if not src.body_ok:
        return []
    s = search.Search.__new__(search.Search)
    s.func, s.asr, s.freeze, s.type_params = func, False, set(), False
    return getattr(s, method)(text.split("\n"), src)


def one(func: str, method: str, out: Path):
    sym = load_symbols()[func]
    path = source_path(sym)
    if not path.exists():
        return None
    vs = variants(func, path.read_text(), method)
    if not vs:
        return None
    base = score(func, path)
    if base is None:
        return None
    best = (base, "", None)
    tmp = out / f"{func}.tmp.c"
    for t, desc in vs:
        tmp.write_text(t)
        sc = score(func, tmp)
        if sc is not None and sc < best[0]:
            best = (sc, desc, t)
    if tmp.exists():
        tmp.unlink()
    if best[2] is not None:
        (out / f"{func}.c").write_text(best[2])
    return func, base, best[0], best[1], len(vs)


def main(argv) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("mutation", nargs="?")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=2)
    ap.add_argument("--funcs", help="file with one function name per line (default: every unmatched draft)")
    ap.add_argument("--out")
    a = ap.parse_args(argv)
    if a.list or not a.mutation:
        for k, (_, d) in MUTATIONS.items():
            print(f"{k:8} {d}")
        return 0
    if a.mutation not in MUTATIONS:
        sys.exit(f"unknown mutation {a.mutation}; trial.py --list")
    method = MUTATIONS[a.mutation][0]
    out = Path(a.out) if a.out else ROOT / "build/trial" / a.mutation
    out.mkdir(parents=True, exist_ok=True)
    if a.funcs:
        asm = asm_functions()
        funcs = [l.split()[0] for l in Path(a.funcs).read_text().splitlines() if l.strip() and l.split()[0] not in asm]
    else:
        done = matched_functions() | asm_functions()
        funcs = sorted(n for n, s in load_symbols().items()
                       if s.kind == "function" and n not in done and source_path(s).exists())
    better = 0
    with ThreadPoolExecutor(a.jobs) as ex:
        for r in ex.map(lambda f: one(f, method, out), funcs):
            if r and r[2] < r[1]:
                better += 1
                print(*r, sep="\t", flush=True)
    print(f"{better} improved; variants in {out}")
    return 0


if __name__ == "__main__":
    try:
        os.nice(int(os.environ.get("FFTA2_NICE", "10")))
    except OSError:
        pass
    sys.exit(main(sys.argv[1:]))
