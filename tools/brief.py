"""`match.py brief FUNC`: everything known about one function, in one screen.

Prints the function's info and score, the kind of difference left (and the
guide sections for that kind, with line numbers), the source lines whose
code differs, the instructions only one side has once registers are
ignored (align), variables in the wrong register, its attempts.tsv row,
board posts and guide mentions naming it, the batches in batch-log.md that
mention it, the calls `args` flags as likely hidden arguments, the top
three siblings, whether Ghidra pseudocode is cached and earlier search.py
runs (from any worktree), flagging runs on this exact draft. Start every
function with it; follow up with `asm`, `check`, `args` or `siblings` for
the full output.
"""
from __future__ import annotations
import contextlib
import io
import re
import shutil
from pathlib import Path

from match import MWCC_DEFAULT, ROOT, compiler_for, load_symbols, matched_functions, score_detail, source_path

# diffkind verdict -> guide section titles (prefix match) worth reading first.
SECTIONS = {
    "size": ["Any near miss: first steps", "Wrong register at a call",
             "Callee result left in r0", "Switch and jump-table shape"],
    "pool": ["Literal pool entries", "Constants"],
    "registers": ["Register swap between locals or params", "Register swap under opt_lifetimes off",
                  "Hoisted base or offset"],
    "slots": ["Stack layout and spills", "Register swap under opt_lifetimes off"],
    "schedule": ["Instruction order (scheduling)", "Store order and duplicated stores", "Load/store order across globals",
                 "Loop-init and preheader order"],
    "mixed": ["Any near miss: first steps"],
}


def _grep(path: Path, func: str) -> list[tuple[int, str]]:
    if not path.exists():
        return []
    pat = re.compile(rf"\b{re.escape(func)}\b")
    return [(i, l) for i, l in enumerate(path.read_text().splitlines(), 1) if pat.search(l)]


def _quiet(fn, *a):
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        r = fn(*a)
    return r, buf.getvalue()


def report(func: str, draft: Path | None = None):
    """`draft`: score and analyse this source instead of the function's
    file in src/ (records, board and siblings are still the function's)."""
    import board
    import callargs
    import diffkind
    import siblings
    syms = load_symbols()
    if func not in syms:
        raise SystemExit(f"unknown symbol {func}")
    s = syms[func]
    mwcc = compiler_for(func)
    src = draft or source_path(s)
    try:
        rel = src.resolve().relative_to(ROOT)
    except ValueError:
        rel = src
    print(f"{func}  {s.module} {s.addr:#010x} size={s.size:#x} {s.mode}"
          f"{'' if mwcc == MWCC_DEFAULT else '  compiler ' + mwcc}"
          f"{'  REGISTERED (matched)' if func in matched_functions() else ''}")
    if draft is not None:
        print(f"  (scoring {draft}, not the file in src/)")
    asm_listed = any(l.split() and l.split()[0] == func
                     for l in (ROOT / "tools/asm_functions.txt").read_text().splitlines())
    if asm_listed:
        print("  listed in tools/asm_functions.txt: hand-written assembly, skip it")
        return
    if not src.exists():
        print(f"  draft: none ({rel})")
    else:
        sc, delta = score_detail(func, draft, mwcc)
        r = diffkind.classify(func, draft, mwcc)
        v = r["verdict"]
        print(f"  draft: {rel}  score {sc}" + (f"  size {delta:+#x}" if delta else ""))
        line = f"  diff: {v}"
        if r.get("tags"):
            line += " (" + ", ".join(f"{k} {n}" for k, n in sorted(r["tags"].items())) + ")"
        if r.get("regmap"):
            line += "  ours->ROM " + ", ".join(k for k, _ in r["regmap"].most_common(4))
        print(line)
        guide = (ROOT / "docs/matching-guide.md").read_text().splitlines()
        for want in SECTIONS.get(v, []):
            for i, l in enumerate(guide, 1):
                if l.startswith("### ") and l[4:].startswith(want):
                    print(f"  guide: {l[4:]} (docs/matching-guide.md:{i})")
                    break
        if v != "match":
            import srclines
            try:
                _, by_line, pool, _ = srclines.attribute(func, draft, mwcc)
                lns = sorted(by_line)
                shown = ", ".join(map(str, lns[:12])) + (", ..." if len(lns) > 12 else "")
                n = sum(len(v) for v in by_line.values())
                print(f"  lines: {n} differing instruction(s) on source lines {shown}"
                      + (f", {len(pool)} literal-pool word(s)" if pool else "") + f" (match.py lines {func})")
            except SystemExit:
                pass
        if v in ("size", "schedule", "mixed"):
            import align
            try:
                print(f"  align: {align.summary(func, draft, mwcc)} (match.py align {func})")
            except SystemExit:
                pass
        if v in ("registers", "slots", "schedule", "mixed"):
            import regvars
            try:
                line = regvars.summary(func, mwcc, draft)
                if line:
                    print(f"  regs: {line} (match.py regs {func})")
            except SystemExit:
                pass
        if v in ("registers", "mixed") and shutil.which("clang"):
            import xray
            try:
                line = xray.summary(func, draft)
                if line:
                    print(f"  xray: {line} (xray.py {func}: why, and what-if fixes)")
            except SystemExit:
                pass
        if v in ("schedule", "mixed") and shutil.which("clang"):
            import xray
            try:
                line, resched = xray.sched_brief(func, draft)
                if line:
                    print(f"  sched: {line} (xray.py sched {func})")
                if resched:
                    print(f"  resched: {resched}")
            except SystemExit:
                pass
        if v == "size":
            g = ROOT / "build/ghidra/c" / f"{func}.c"
            print("  size differs: structural; read the asm" + (f" and {g.relative_to(ROOT)}" if g.exists() else ""))

    rows = [l for _, l in _grep(ROOT / "docs/attempts.tsv", func) if l.startswith(func + "\t")]
    for l in rows:
        p = l.split("\t")
        print(f"  attempts: {p[1]} score {p[2]} ({p[3]}) batch {p[4]}: {p[5] if len(p) > 5 else ''}")
    if not rows:
        print("  attempts: none recorded")
    for i, l in _grep(ROOT / "docs/matching-guide.md", func):
        print(f"  guide mentions it (docs/matching-guide.md:{i}): {l.strip()[:160]}")
    batches = sorted(set(re.findall(r"^- Batch (\d+)", "\n".join(
        _batch_entries(ROOT / "docs/batch-log.md", func)), re.M)))
    if batches:
        print(f"  batch-log: mentioned under batch {', '.join(batches)} (grep {func} docs/batch-log.md)")
    for row in board._lines():
        ts, f, by, text = row.split("\t", 3)
        if f == func or func in text:
            print(f"  board ({ts}, {by}): {text}")

    if src.exists():
        _, out = _quiet(callargs.report, func, draft)
        calls = [l for l in out.splitlines() if l.startswith("  ")]
        flagged = [l for l in calls if l.endswith("<<")]
        print(f"  args: {len(calls)} call(s), {len(flagged)} flagged as a likely hidden argument")
        for l in flagged:
            print("    " + l.strip())
    for total, name, jac, cos, sz in siblings.ranked(func, 3):
        path = source_path(syms[name]).relative_to(ROOT) if name in syms else "?"
        print(f"  sibling {total:.2f} {name} (callees {jac:.2f}, mix {cos:.2f}) {path}")
    g = ROOT / "build/ghidra/c" / f"{func}.c"
    print(f"  ghidra: {g.relative_to(ROOT)}" if g.exists() else "  ghidra: not cached")
    import searchhist
    rs = searchhist.runs(func)
    if rs:
        same = [r for r in rs if src.exists() and r["draft"] == searchhist.text_hash(src.read_text())]
        print(f"  search.py: {len(rs)} earlier run(s), {len(same)} on this exact draft"
              + (" (a rerun reuses their scores and samples different moves)" if same else ""))
        for r in (same or rs)[-3:]:
            print(f"    {searchhist.describe(r)}")


def _batch_entries(path: Path, func: str) -> list[str]:
    """batch-log.md bullets ("- Batch N ...", with continuation lines) naming func."""
    if not path.exists():
        return []
    out, cur = [], []
    for l in path.read_text().splitlines():
        if l.startswith("- ") or l.startswith("#"):
            if cur and func in "\n".join(cur):
                out.append("\n".join(cur))
            cur = [l]
        else:
            cur.append(l)
    if cur and func in "\n".join(cur):
        out.append("\n".join(cur))
    return out
