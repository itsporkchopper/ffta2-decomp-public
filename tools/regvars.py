"""`match.py regs FUNC [SRC]`: which variables sit in the wrong register.

Compiles the draft with -g (code unchanged; adds DWARF) and reads each
local's and parameter's location: the register (or stack offset) mwccarm
gave it. Then, over the differing instructions that differ only in
registers, counts which ROM register appears where ours has each register.
Prints every variable whose register the ROM uses differently, e.g.
`p (line 12) ours r5, ROM r4 at 6 instructions`, plus unattributed
register swaps (temporaries the compiler made). Use it with the guide's
register-swap recipes: declaration order, splitting or merging locals,
narrower live ranges.

The DWARF location is one register per variable (mwccarm emits no
location lists here), so a variable that moves between registers shows
only one of them.
"""
from __future__ import annotations
import re
import subprocess
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

from match import _norm_insn, compile_src, load_symbols, source_path
import srclines

REG_NAMES = {9: "sb", 10: "sl", 11: "fp", 12: "ip", 13: "sp", 14: "lr", 15: "pc"}
REG_RE = re.compile(r"\b(r1[0-5]|r[0-9]|sb|sl|fp|ip|lr)\b")


def reg_name(n: int) -> str:
    return REG_NAMES.get(n, f"r{n}")


def variables(func: str, src: Path, mwcc: str, thumb: bool) -> list[dict]:
    """[{name, line, kind (param/local), loc ('r4' or 'sp+N')}] from the -g object."""
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "g.o"
        ok, msg = compile_src(src, obj, mwcc, thumb, ("-g",))
        if not ok:
            raise SystemExit("COMPILE ERROR\n" + msg)
        out = subprocess.run(["arm-none-eabi-objdump", "--dwarf=info", str(obj)],
                             capture_output=True, text=True).stdout
    vars_, cur, in_func = [], None, False
    for l in out.splitlines():
        m = re.match(r"\s*<(\d+)><[0-9a-f]+>: Abbrev Number: \d+ \((DW_TAG_\w+)\)", l)
        if m:
            if cur and cur.get("name") and cur.get("loc"):
                vars_.append(cur)
            depth, tag = int(m.group(1)), m.group(2)
            if tag == "DW_TAG_subprogram":
                in_func = False
            cur = {"tag": tag, "depth": depth} if tag in ("DW_TAG_variable", "DW_TAG_formal_parameter") else None
            if tag == "DW_TAG_subprogram":
                cur = {"tag": tag}
            continue
        if cur is None:
            continue
        m = re.search(r"DW_AT_name\s*:\s*(\S+)", l)
        if m:
            if cur["tag"] == "DW_TAG_subprogram":
                in_func = m.group(1) == func
                cur = None
                continue
            cur["name"] = m.group(1)
        m = re.search(r"DW_AT_decl_line\s*:\s*(\d+)", l)
        if m:
            cur["line"] = int(m.group(1))
        m = re.search(r"DW_AT_location.*DW_OP_reg(\d+)", l)
        if m:
            cur["loc"] = reg_name(int(m.group(1)))
        m = re.search(r"DW_AT_location.*DW_OP_(?:fbreg|breg13)[^:]*:\s*(-?\d+)", l)
        if m:
            cur["loc"] = f"sp+{int(m.group(1)):#x}"
        if cur is not None:
            cur["in_func"] = in_func
    if cur and cur.get("name") and cur.get("loc"):
        vars_.append(cur)
    return [dict(name=v["name"], line=v.get("line", 0), loc=v["loc"],
                 kind="param" if v["tag"] == "DW_TAG_formal_parameter" else "local")
            for v in vars_ if v.get("in_func", True)]


def swaps(func: str, src: Path | None, mwcc: str) -> Counter:
    """(our register, ROM register) -> count over register-only differing instructions."""
    ok, diffs, _ = srclines.differing(func, src, mwcc)
    c = Counter()
    for _, o, r in diffs:
        a, b = _norm_insn(o), _norm_insn(r)
        if a == b or REG_RE.sub("R", a) != REG_RE.sub("R", b):
            continue
        for x, y in zip(REG_RE.findall(a), REG_RE.findall(b)):
            if x != y:
                c[(x, y)] += 1
    return c


def report(func: str, src: Path | None, mwcc: str) -> int:
    sym = load_symbols()[func]
    path = src or source_path(sym)
    sw = swaps(func, src, mwcc)
    if not sw:
        print(f"{func}: no register-only differences")
        return 0
    vs = variables(func, path, mwcc, sym.mode == "thumb")
    by_reg = defaultdict(list)
    for v in vs:
        by_reg[v["loc"]].append(v)
    used = set()
    print(f"{func}: variables whose register the ROM uses differently (from -g DWARF)")
    for (ours, rom), n in sw.most_common():
        for v in by_reg.get(ours, []):
            print(f"  {v['kind']:<5} {v['name']:<16} line {v['line']:<4} ours {ours:<3} ROM {rom:<3} at {n} instruction(s)")
            used.add((ours, rom))
    rest = [(k, n) for k, n in sw.most_common() if k not in used]
    if rest:
        print("  swaps of registers no variable lives in (compiler temporaries): "
              + ", ".join(f"{o}->{r} x{n}" for (o, r), n in rest))
    print(f"  all variables: " + ", ".join(f"{v['name']}={v['loc']}" for v in vs))
    return 1


def summary(func: str, mwcc: str) -> str:
    """One line for brief: `name ours->ROM` per variable in a swapped register."""
    sym = load_symbols()[func]
    sw = swaps(func, None, mwcc)
    if not sw:
        return ""
    vs = variables(func, source_path(sym), mwcc, sym.mode == "thumb")
    parts = []
    for (ours, rom), n in sw.most_common():
        parts += [f"{v['name']} {ours}->{rom}" for v in vs if v["loc"] == ours]
    return ", ".join(dict.fromkeys(parts))
