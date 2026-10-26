"""`match.py lines FUNC [SRC]`: which source lines produce the differing code.

Compiles the draft a second time with -g (mwccarm's -g leaves .text
unchanged; it adds a DWARF line table), aligns our instructions with the
ROM's the way `match.py score` does, and maps every instruction in a
non-equal stretch back to the source line that generated it. Instructions
only the ROM has are charged to the line at the point where they would go.
Prints the lines with differences in source order, each with its code and
the ours/ROM instruction pairs, then a summary. Point manual edits and
`search.py --focus` at these lines.
"""
from __future__ import annotations
import contextlib
import difflib
import io
import re
import subprocess
import tempfile
from pathlib import Path

from match import (ROOT, _norm_insn, check, compile_src, load_symbols, read_elf, source_path)

ROW_RE = re.compile(r"^([! ])\s*([0-9a-f]+) (.*?)\s*\| ?(.*)$")


def line_table(func: str, src: Path, mwcc: str, thumb: bool) -> list[tuple[int, int]]:
    """Sorted (function offset, source line) rows for src's own file."""
    return compile_g(func, src, mwcc, thumb)[0]


_G_CACHE: dict = {}


def compile_g(func: str, src: Path, mwcc: str, thumb: bool) -> tuple[list[tuple[int, int]], list[tuple[int, int]]]:
    """(line table rows, data ranges): data ranges are [start, end) function
    offsets the object marks as data ($d mapping symbols: literal pools).
    Cached per process for an unchanged source."""
    import hashlib
    key = (func, str(src), hashlib.sha1(Path(src).read_bytes()).hexdigest(), mwcc, thumb)
    if key not in _G_CACHE:
        if len(_G_CACHE) >= 8:
            _G_CACHE.pop(next(iter(_G_CACHE)))
        _G_CACHE[key] = _compile_g(func, src, mwcc, thumb)
    return _G_CACHE[key]


def _compile_g(func: str, src: Path, mwcc: str, thumb: bool) -> tuple[list[tuple[int, int]], list[tuple[int, int]]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "g.o"
        ok, msg = compile_src(src, obj, mwcc, thumb, ("-g",))
        if not ok:
            raise SystemExit("COMPILE ERROR\n" + msg)
        _, sections, osyms, _ = read_elf(obj)
        fsym = next((s for s in osyms if s["name"] == func and s["shndx"] not in (0, 0xFFF1)), None)
        start = (fsym["value"] & ~1) if fsym else 0
        maps = sorted((s["value"] - start, s["name"][:2]) for s in osyms
                      if fsym and s["shndx"] == fsym["shndx"] and s["name"][:2] in ("$a", "$t", "$d"))
        data = []
        for k, (off, kind) in enumerate(maps):
            if kind == "$d":
                end = maps[k + 1][0] if k + 1 < len(maps) else 1 << 30
                data.append((off, end))
        out = subprocess.run(["arm-none-eabi-objdump", "--dwarf=decodedline", str(obj)],
                             capture_output=True, text=True).stdout
    rows = []
    for l in out.splitlines():
        p = l.split()
        # "<file>  <line>  <address>  [view]  [x]"
        if len(p) >= 3 and p[0] == src.name and p[1].isdigit() and p[2].startswith("0x") or \
                (len(p) >= 3 and p[0] == src.name and p[1].isdigit() and p[2].isdigit()):
            rows.append((int(p[2], 0) - start, int(p[1])))
    return sorted(rows), data


def in_data(data: list[tuple[int, int]], off: int) -> bool:
    return any(a <= off < b for a, b in data)


def attribute(func: str, src: Path | None, mwcc: str):
    """(matched?, {source line: [(offset, ours, rom)]}, pool diffs, line table rows)."""
    sym = load_symbols()[func]
    path = src or source_path(sym)
    ok, diffs, _ = differing(func, src, mwcc)
    if ok:
        return True, {}, [], []
    rows, data = compile_g(func, path, mwcc, sym.mode == "thumb")
    by_line: dict[int, list[tuple[int, str, str]]] = {}
    pool = []
    for off, o, r in diffs:
        if in_data(data, off):
            pool.append((off, o, r))
            continue
        by_line.setdefault(line_at(rows, off) or 0, []).append((off, o, r))
    return False, by_line, pool, rows


def line_at(rows: list[tuple[int, int]], off: int) -> int | None:
    best = None
    for o, ln in rows:
        if o <= off:
            best = ln
        else:
            break
    return best


def differing(func: str, src: Path | None, mwcc: str):
    """(ok, [(our offset or None, ours text, rom text)] for every non-equal aligned
    position, our listing [(offset, text)])."""
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = check(func, src, mwcc)
    out = buf.getvalue()
    if ok:
        return True, [], []
    if out.startswith("COMPILE ERROR") or "does not define" in out:
        raise SystemExit(out.strip())
    ours, rom, marked = [], [], set()
    for line in out.splitlines():
        m = ROW_RE.match(line)
        if not m:
            continue
        off = int(m.group(2), 16)
        a, b = m.group(3).strip(), m.group(4).strip()
        if line.startswith(" ") and a and not b:
            b = a  # pool word check accepted through its relocation
        if a:
            rom.append(a)
        if b:
            ours.append((off, b))
        if m.group(1) == "!" and _norm_insn(a) == _norm_insn(b):
            marked.add(off)  # same text, wrong relocation target
    sm = difflib.SequenceMatcher(None, [_norm_insn(x) for x in rom], [_norm_insn(t) for _, t in ours],
                                 autojunk=False)
    diffs = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for j in range(j1, j2):
                if ours[j][0] in marked:
                    diffs.append((ours[j][0], ours[j][1], rom[i1 + j - j1] + "  (relocation)"))
            continue
        for k in range(max(i2 - i1, j2 - j1)):
            o = ours[j1 + k] if j1 + k < j2 else None
            r = rom[i1 + k] if i1 + k < i2 else ""
            at = o[0] if o else (ours[j1][0] if j1 < len(ours) else (ours[-1][0] if ours else 0))
            diffs.append((at, o[1] if o else "(missing)", r))
    return False, diffs, ours


def aligned(func: str, src: Path | None, mwcc: str):
    """(matched?, [(our offset anchor, equal?, ours text or None, rom text or None)]) for
    every aligned position: equal pairs, replaced pairs, ours-only and ROM-only
    instructions (ROM-only ones are anchored at the next of our instructions)."""
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = check(func, src, mwcc)
    out = buf.getvalue()
    if ok:
        return True, []
    if out.startswith("COMPILE ERROR") or "does not define" in out:
        raise SystemExit(out.strip())
    ours, rom, marked = [], [], set()
    for line in out.splitlines():
        m = ROW_RE.match(line)
        if not m:
            continue
        off = int(m.group(2), 16)
        a, b = m.group(3).strip(), m.group(4).strip()
        if line.startswith(" ") and a and not b:
            b = a
        if a:
            rom.append(a)
        if b:
            ours.append((off, b))
        if m.group(1) == "!" and _norm_insn(a) == _norm_insn(b):
            marked.add(off)
    sm = difflib.SequenceMatcher(None, [_norm_insn(x) for x in rom], [_norm_insn(t) for _, t in ours],
                                 autojunk=False)
    rows = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for j in range(j1, j2):
                rows.append((ours[j][0], ours[j][0] not in marked, ours[j][1], rom[i1 + j - j1]))
            continue
        for k in range(max(i2 - i1, j2 - j1)):
            o = ours[j1 + k] if j1 + k < j2 else None
            r = rom[i1 + k] if i1 + k < i2 else None
            at = o[0] if o else (ours[j1][0] if j1 < len(ours) else (ours[-1][0] if ours else 0))
            rows.append((at, False, o[1] if o else None, r))
    return False, rows


def report(func: str, src: Path | None, mwcc: str) -> int:
    sym = load_symbols()[func]
    path = src or source_path(sym)
    ok, by_line, pool, rows = attribute(func, src, mwcc)
    if ok:
        print(f"MATCH {func}")
        return 0
    if not rows:
        raise SystemExit("no line table in the -g object; cannot map offsets to lines")
    text = path.read_text().splitlines()
    for ln in sorted(by_line):
        src_text = text[ln - 1].strip() if 0 < ln <= len(text) else "?"
        items = by_line[ln]
        print(f"{path.name}:{ln}  ({len(items)})  {src_text}")
        for off, o, r in items[:6]:
            print(f"    {off:5x}  ours {o:<34} rom {r}")
        if len(items) > 6:
            print(f"    ... {len(items) - 6} more")
    if pool:
        print(f"literal pool ({len(pool)} word(s) differ; data, not code: compare the pool order and targets"
              f" with `match.py check`): " + ", ".join(f"{off:x}" for off, _, _ in pool))
    n = sum(len(v) for v in by_line.values())
    print(f"{n} differing instruction(s) on {len(by_line)} of {len({ln for _, ln in rows})} source lines with code"
          + (f", plus {len(pool)} literal-pool word(s)" if pool else ""))
    return 1
