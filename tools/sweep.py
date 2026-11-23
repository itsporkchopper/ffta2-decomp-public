#!/usr/bin/env python3
"""Score a draft under every compiler version and under pragma changes.

    sweep.py FUNC [SRC...] [--no-versions] [--no-pragmas] [--all-versions]
                           [--pairs] [-v]

Two cheap checks that each found a match no search did (2026-11-23):
func_ov009_0213456c is 0 under 2.0/sp1p6 in its natural spelling while
its sp1p5-tuned draft scored 10 under every version, and func_020e91e8's
own `opt_dead_code off` was the cause of its last diff. Run this on the
draft AND on the most natural spelling you can write (pass several SRC
files: each gets its own table), before modelling anything.

versions  score of each SRC, as written, under every mwccarm 2.0 release
          in tools/bin/mwccarm (--all-versions: 1.2 and dsi too). A 0
          under another version only counts when the default version does
          not match: the integrator then adds the function to
          tools/compiler_overrides.txt.
pragmas   under the default version and 2.0/sp1p6: the source with no
          opt_* pragma at all ("natural"), with each of its pragmas
          dropped, with each known opt_* pragma added (off), and with each
          of its pragmas replaced by each known one (--pairs: also every
          two added). Prints the base score, the natural score and every
          variant that scores lower than the base (-v: all variants), with
          the size difference in bytes.

Scores are match.py's (0 = match, 99999 = does not compile). Writes only
under build/sweep/FUNC/. A pragma variant is a lead: copy the pragma lines
into the draft, rerun `match.py check`, and check behaviour as usual.
"""
from __future__ import annotations
import argparse
import itertools
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import (MWCC_DEFAULT, ROOT, TOOLS, compile_many, load_symbols,  # noqa: E402
                   score_detail, source_path)
from search import Source, current_pragmas, set_pragmas  # noqa: E402

# Every optimizer switch `#pragma opt_X off` accepts (names from
# docs/research/mwccarm-optimization-level.md and the batch log).
KNOWN = ["opt_strength_reduction", "opt_lifetimes", "opt_propagation",
         "opt_loop_invariants", "opt_common_subs", "opt_dead_code",
         "opt_dead_assignments", "opt_rotateloops", "opt_optimizecontrolflow",
         "opt_optimizenonregaccess", "opt_arithtransformation",
         "opt_pointer_analysis", "opt_rebuildconditionals",
         "opt_removeemptyloops", "opt_removetailrecursions", "opt_reverseloops",
         "opt_transformcounterloops", "opt_unpromotetypes",
         "opt_returnloopdepthinstatementvalue"]
PRAGMA_VERSIONS = [MWCC_DEFAULT, "2.0/sp1p6"]


def versions(all_versions: bool) -> list[str]:
    out = []
    for fam in (["2.0", "1.2", "dsi"] if all_versions else ["2.0"]):
        d = TOOLS / "mwccarm" / fam
        if d.is_dir():
            out += [f"{fam}/{v.name}" for v in sorted(d.iterdir())
                    if (v / "mwccarm.exe").exists()]
    return out


def pragma_variants(text: str, func: str, pairs: bool) -> list[tuple[str, str]]:
    """(label, source text) for each pragma variant of the draft."""
    src = Source(text, func)
    cur = current_pragmas(src.lines, src.def_idx)
    names = [p for p in cur if not p.startswith("optimization_level")]
    level = [p for p in cur if p.startswith("optimization_level")]
    sets = {}

    def put(label: str, offs: list[str]):
        key = tuple(offs)
        if key != tuple(cur) and key not in sets:
            sets[key] = label

    put("natural (no pragmas)", [])
    for p in cur:
        put(f"drop {p}", [q for q in cur if q != p])
    for k in KNOWN:
        if k not in names:
            put(f"add {k}", level + names + [k])
    for p in names:
        for k in KNOWN:
            if k not in names:
                put(f"{p} -> {k}", level + [k if q == p else q for q in names])
    if pairs:
        rest = [k for k in KNOWN if k not in names]
        for a, b in itertools.combinations(rest, 2):
            put(f"add {a} + {b}", level + names + [a, b])
    out = []
    for offs, label in sets.items():
        lines, _ = set_pragmas(list(src.lines), src.def_idx, list(offs))
        out.append((label, "\n".join(lines)))
    return out


def score_texts(func: str, texts: list[str], mwcc: str, outdir: Path) -> list[tuple[int, int]]:
    """(score, size difference) per text, compiled in one compiler process."""
    thumb = load_symbols()[func].mode == "thumb"
    shutil.rmtree(outdir, ignore_errors=True)
    outdir.mkdir(parents=True)
    paths = []
    for i, t in enumerate(texts):
        p = outdir / f"v{i}.c"
        p.write_text(t)
        paths.append(p)
    objs = compile_many(paths, outdir, mwcc, thumb)
    res = []
    for p in paths:
        obj = objs.get(p) or objs.get(p.resolve())
        res.append(score_detail(func, p, mwcc, obj=obj) if obj else (99999, 0))
    return res


def main() -> int:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("func")
    ap.add_argument("src", nargs="*", type=Path)
    ap.add_argument("--no-versions", action="store_true")
    ap.add_argument("--no-pragmas", action="store_true")
    ap.add_argument("--all-versions", action="store_true")
    ap.add_argument("--pairs", action="store_true")
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()
    syms = load_symbols()
    if a.func not in syms:
        sys.exit(f"unknown function {a.func}")
    srcs = [p.resolve() for p in a.src] or [source_path(syms[a.func])]
    for p in srcs:
        if not p.exists():
            sys.exit(f"no source at {p}")
    work = ROOT / "build" / "sweep" / a.func
    best = 99999
    for n, p in enumerate(srcs):
        text = p.read_text()
        print(f"== {p}")
        if not a.no_versions:
            row = []
            for v in versions(a.all_versions):
                s, d = score_texts(a.func, [text], v, work / f"s{n}" / v.replace("/", "_"))[0]
                best = min(best, s)
                row.append(f"{v}={s}" + (f"({d:+d})" if d and s != 99999 else ""))
            print("versions: " + "  ".join(row))
        if a.no_pragmas:
            continue
        try:
            variants = pragma_variants(text, a.func, a.pairs)
        except StopIteration:
            print(f"pragmas: no definition of {a.func} found in {p.name}")
            continue
        for v in PRAGMA_VERSIONS:
            if not (TOOLS / "mwccarm" / v / "mwccarm.exe").exists():
                continue
            res = score_texts(a.func, [text] + [t for _, t in variants], v,
                              work / f"s{n}" / ("p_" + v.replace("/", "_")))
            base = res[0][0]
            rows = sorted(zip(res[1:], variants), key=lambda r: r[0][0])
            best = min([best, base] + [r[0][0] for r in rows])
            print(f"pragmas under {v}: base {base}, {len(rows)} variants")
            for (s, d), (label, _) in rows:
                if a.verbose or s < base or label.startswith("natural"):
                    size = f" size {d:+d}" if d and s != 99999 else ""
                    print(f"  {s:>6}  {label}{size}")
    print(f"best score seen: {best}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
