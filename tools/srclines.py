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
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "g.o"
        ok, msg = compile_src(src, obj, mwcc, thumb, ("-g",))
        if not ok:
            raise SystemExit("COMPILE ERROR\n" + msg)
        _, _, osyms, _ = read_elf(obj)
        fsym = next((s for s in osyms if s["name"] == func and s["shndx"] not in (0, 0xFFF1)), None)
        start = (fsym["value"] & ~1) if fsym else 0
        out = subprocess.run(["arm-none-eabi-objdump", "--dwarf=decodedline", str(obj)],
                             capture_output=True, text=True).stdout
    rows = []
    for l in out.splitlines():
        p = l.split()
        # "<file>  <line>  <address>  [view]  [x]"
        if len(p) >= 3 and p[0] == src.name and p[1].isdigit() and p[2].startswith("0x") or \
                (len(p) >= 3 and p[0] == src.name and p[1].isdigit() and p[2].isdigit()):
            rows.append((int(p[2], 0) - start, int(p[1])))
    return sorted(rows)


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


def report(func: str, src: Path | None, mwcc: str) -> int:
    syms = load_symbols()
    sym = syms[func]
    src = src or source_path(sym)
    ok, diffs, ours = differing(func, src, mwcc)
    if ok:
        print(f"MATCH {func}")
        return 0
    rows = line_table(func, src, mwcc, sym.mode == "thumb")
    if not rows:
        raise SystemExit("no line table in the -g object; cannot map offsets to lines")
    text = src.read_text().splitlines()
    by_line: dict[int, list[tuple[int, str, str]]] = {}
    for off, o, r in diffs:
        ln = line_at(rows, off) or 0
        by_line.setdefault(ln, []).append((off, o, r))
    code_lines = {ln for _, ln in rows}
    for ln in sorted(by_line):
        src_text = text[ln - 1].strip() if 0 < ln <= len(text) else "?"
        items = by_line[ln]
        print(f"{src.name}:{ln}  ({len(items)})  {src_text}")
        for off, o, r in items[:6]:
            print(f"    {off:5x}  ours {o:<34} rom {r}")
        if len(items) > 6:
            print(f"    ... {len(items) - 6} more")
    print(f"{len(diffs)} differing instruction(s) on {len(by_line)} of {len(code_lines)} source lines with code")
    return 1
