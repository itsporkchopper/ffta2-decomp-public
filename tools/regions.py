#!/usr/bin/env python3
"""Split one large function into regions so several agents can work on it.

    regions.py split FUNC N [--src FILE] --out DIR
        Cut the function body into N regions of whole statements with about
        the same number of ROM instructions each (inside the dominant loop
        when one holds most of the code; the statements before and after
        that loop become regions N+1... ), and write
        DIR/base.c: the draft with `/* REGION k */ ... /* END REGION k */`
        around each region and an empty `/* DECLS k */ ... /* END DECLS k */`
        pair per region after the top declaration block (where region k
        adds its locals). Comments do not change the compiled code.
    regions.py score FUNC FILE
        For a marked file: per region, our and the ROM's instruction counts
        (size gap) and differing instructions, plus the whole score.
    regions.py splice FUNC BASE k=FILE [k=FILE ...] -o OUT
        OUT = BASE with region k (and DECLS k) taken from FILE, for each k;
        then scores OUT.

Workflow (docs/agent-prompt.md, "Far-big team"): split, give agent k a copy
of base.c and region k; it edits only inside REGION k and DECLS k, scores
with `regions.py score`, and gets region k's instruction count and control
flow to the ROM's. The integrator splices the copies, then one agent does
the whole-function pass (registers, stack, search.py). Instructions are
charged to source lines through the -g line table (match.py lines);
instructions only the ROM has go to the line where they would be inserted.
"""
from __future__ import annotations
import argparse
import contextlib
import io
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import compiler_for, load_symbols, score_detail, source_path  # noqa: E402
import srclines  # noqa: E402

MARK_RE = re.compile(r"/\* (END )?(REGION|DECLS) (\d+) \*/")
DECL_START = re.compile(r"^\s*(?:(?:const|volatile|register|static|unsigned|signed|struct|union|enum)\s+)*"
                        r"[A-Za-z_]\w*[\s*]+[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*(?:[=;,])")


def body_range(lines: list[str], func: str) -> tuple[int, int]:
    """(index of the line after the opening brace, index of the closing brace line)."""
    d = next(i for i, l in enumerate(lines) if re.search(rf"\b{func}\s*\(", l)
             and not l.rstrip().endswith(";") and not l.lstrip().startswith(("extern", "#", "//")))
    b = d
    while "{" not in lines[b]:
        b += 1
    depth = 0
    for e in range(b, len(lines)):
        depth += lines[e].count("{") - lines[e].count("}")
        if depth == 0:
            return b + 1, e
    raise SystemExit("unbalanced braces")


def statements(lines: list[str], lo: int, hi: int) -> tuple[int, list[tuple[int, int]]]:
    """(end of the top declaration block, [(first, last) line of each top-level statement])."""
    depth = 0
    starts = []
    pending = False  # inside a statement that has not ended
    for i in range(lo, hi):
        s = srclines_strip(lines[i])
        if depth == 0 and not pending and s:
            starts.append(i)
        for ch in s:
            depth += ch == "{"
            depth -= ch == "}"
        if depth == 0 and s:
            pending = not (s.endswith(";") or s.endswith("}") or s.endswith(":") or s.startswith("#"))
    spans = [(a, (starts[k + 1] - 1 if k + 1 < len(starts) else hi - 1)) for k, a in enumerate(starts)]
    decl_end = lo
    for a, b in spans:
        if a == b and DECL_START.match(lines[a]) and not re.match(r"\s*return\b", lines[a]):
            decl_end = b + 1
        else:
            break
    return decl_end, [(a, b) for a, b in spans if a >= decl_end]


def srclines_strip(l: str) -> str:
    return re.sub(r"//.*|/\*.*?\*/", "", l).strip()


def per_line(func: str, path: Path, mwcc: str):
    """{source line: [ours count, rom count, differing count]} and the whole score."""
    ok, rows = srclines.aligned(func, path, mwcc)
    sym = load_symbols()[func]
    table, data = srclines.compile_g(func, path, mwcc, sym.mode == "thumb")
    out: dict[int, list[int]] = {}
    for off, eq, o, r in rows:
        if srclines.in_data(data, off):
            continue
        ln = srclines.line_at(table, off) or 0
        c = out.setdefault(ln, [0, 0, 0])
        c[0] += o is not None
        c[1] += r is not None
        c[2] += not eq
    with contextlib.redirect_stdout(io.StringIO()):
        sc, delta = score_detail(func, path, mwcc)
    return out, sc, delta


def inner_block(lines: list[str], a: int, b: int) -> tuple[int, int] | None:
    """(lo, hi) of the statements inside a compound statement spanning a..b
    (`... {` on line a, a lone `}` on line b), or None if it is not that shape
    or an inner line closes past it (`} else {`)."""
    if not srclines_strip(lines[a]).endswith("{") or srclines_strip(lines[b]) != "}" or b - a < 2:
        return None
    depth = 0
    for i in range(a + 1, b):
        for ch in srclines_strip(lines[i]):
            depth += ch == "{"
            depth -= ch == "}"
            if depth < 0:
                return None
    return a + 1, b


def split(func: str, n: int, src: Path | None, outdir: Path) -> int:
    path = src or source_path(load_symbols()[func])
    lines = path.read_text().split("\n")
    lo, hi = body_range(lines, func)
    decl_end, spans = statements(lines, lo, hi)
    counts, sc, delta = per_line(func, path, compiler_for(func))

    def weigh(sp):
        return [sum(counts.get(ln + 1, [0, 0, 0])[1] for ln in range(a, b + 1)) for a, b in sp]

    weight = weigh(spans)
    sides = []  # sibling statements before/after each block descended into
    # Descend into a compound statement holding most of the code (a big loop),
    # so the regions divide its body; its header and closing brace stay
    # outside, and the statements around it become extra regions.
    while True:
        total = sum(weight) or 1
        k = max(range(len(spans)), key=lambda j: weight[j]) if spans else 0
        blk = inner_block(lines, *spans[k]) if spans and weight[k] > 0.6 * total else None
        if blk is None:
            break
        _, inner = statements(lines, *blk)
        if len(inner) < n:
            break
        if k > 0:
            sides.append((spans[0][0], spans[k - 1][1]))
        if k + 1 < len(spans):
            sides.append((spans[k + 1][0], spans[-1][1]))
        spans = inner
        weight = weigh(spans)
    if len(spans) < n:
        raise SystemExit(f"only {len(spans)} statements to divide; use fewer regions")
    total = sum(weight) or 1
    groups, cur, acc = [], [], 0
    for k, (sp, w) in enumerate(zip(spans, weight)):
        cur.append(sp)
        acc += w
        left = len(spans) - k - 1
        if (acc >= total * (len(groups) + 1) / n and len(groups) < n - 1 and left >= n - 1 - len(groups)) \
                or left == 0:
            groups.append((cur[0][0], cur[-1][1]))
            cur = []
    groups += sorted(sides)
    ind = "    "
    out = []
    for i, l in enumerate(lines):
        if i == decl_end:
            for k in range(1, len(groups) + 1):
                out += [f"{ind}/* DECLS {k} */", f"{ind}/* END DECLS {k} */"]
        for k, (a, b) in enumerate(groups, 1):
            if i == a:
                out.append(f"{ind}/* REGION {k} */")
        out.append(l)
        for k, (a, b) in enumerate(groups, 1):
            if i == b:
                out.append(f"{ind}/* END REGION {k} */")
    outdir.mkdir(parents=True, exist_ok=True)
    base = outdir / "base.c"
    base.write_text("\n".join(out))
    print(f"{func}: {len(groups)} region(s) over {len(spans)} top-level statements; wrote {base}")
    return score(func, base)


def regions_of(lines: list[str]) -> dict[str, tuple[int, int]]:
    """{'REGION k' or 'DECLS k': (begin marker index, end marker index)}."""
    begin, out = {}, {}
    for i, l in enumerate(lines):
        for m in MARK_RE.finditer(l):
            key = f"{m.group(2)} {m.group(3)}"
            if m.group(1):
                if key in begin:
                    out[key] = (begin[key], i)
            else:
                begin[key] = i
    return out


def score(func: str, path: Path) -> int:
    lines = path.read_text().split("\n")
    regs = {k: v for k, v in regions_of(lines).items() if k.startswith("REGION")}
    counts, sc, delta = per_line(func, path, compiler_for(func))
    print(f"{'region':<10} {'lines':>11} {'ours':>6} {'rom':>6} {'gap':>5} {'differ':>7}")
    seen = set()
    for key in sorted(regs, key=lambda k: int(k.split()[1])):
        a, b = regs[key]
        o = r = d = 0
        for ln in range(a + 2, b + 1):  # 1-based lines strictly between the markers
            c = counts.get(ln)
            if c:
                o, r, d = o + c[0], r + c[1], d + c[2]
                seen.add(ln)
        print(f"{key.lower():<10} {a + 2:>5}-{b:<5} {o:>6} {r:>6} {o - r:>+5} {d:>7}")
    o = sum(c[0] for ln, c in counts.items() if ln not in seen)
    r = sum(c[1] for ln, c in counts.items() if ln not in seen)
    d = sum(c[2] for ln, c in counts.items() if ln not in seen)
    print(f"{'outside':<10} {'':>11} {o:>6} {r:>6} {o - r:>+5} {d:>7}")
    print(f"score {sc}, size {delta:+d} bytes")
    return 0 if sc == 0 else 1


def splice(func: str, base: Path, parts: list[str], out: Path) -> int:
    text = base.read_text().split("\n")
    for part in parts:
        k, _, f = part.partition("=")
        if not k.isdigit() or not f:
            raise SystemExit(f"bad part {part!r}: expected k=FILE")
        other = Path(f).read_text().split("\n")
        for kind in ("DECLS", "REGION"):
            key = f"{kind} {k}"
            mine, theirs = regions_of(text).get(key), regions_of(other).get(key)
            if mine is None or theirs is None:
                raise SystemExit(f"{key} markers missing in {'base' if mine is None else f}")
            text = text[:mine[0] + 1] + other[theirs[0] + 1:theirs[1]] + text[mine[1]:]
    out.write_text("\n".join(text))
    print(f"wrote {out}")
    return score(func, out)


def main(argv: list[str]) -> int:
    if argv[:1] == ["split"]:
        ap = argparse.ArgumentParser(prog="regions.py split")
        ap.add_argument("func")
        ap.add_argument("n", type=int)
        ap.add_argument("--src")
        ap.add_argument("--out", required=True)
        a = ap.parse_args(argv[1:])
        return split(a.func, a.n, Path(a.src) if a.src else None, Path(a.out))
    if argv[:1] == ["score"] and len(argv) == 3:
        return score(argv[1], Path(argv[2]))
    if argv[:1] == ["splice"] and "-o" in argv:
        i = argv.index("-o")
        return splice(argv[1], Path(argv[2]), argv[3:i], Path(argv[i + 1]))
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
