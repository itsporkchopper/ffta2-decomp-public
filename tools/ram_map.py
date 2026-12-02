#!/usr/bin/env python3
"""Generate tools/ram_map.json (the names `play.py peek` resolves) from the
data and bss symbols in every module's symbols.txt, plus the hand-curated
rows of docs/ram-map.md.

    ram_map.py            rewrite tools/ram_map.json
    ram_map.py --check    exit 1 if tools/ram_map.json is out of date
    ram_map.py NAME...    print the entries for NAME (no write)

Each entry is {"addr": "02126000", "len": N, "module": "main", "kind":
"bss", "len_from": ...}. The length comes from, in order: an explicit
size=0x.. (len_from "size"), a byte[N]/word[N] type ("type"), else the
distance to the next symbol of any kind in the same module ("gap"), so a
length can be larger than the variable when the following bytes have no
symbol. The last symbol of a module gets 4 ("default"). Overlay symbols
share addresses with other overlays: their values are meaningful only
while that overlay is loaded (`module` says which). Rows of the
docs/ram-map.md table (| name | 0xADDR | len | evidence |) are added as
written, with len_from "doc", and win over a symbol of the same name.
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config" / "usa" / "arm9"
OUT = ROOT / "tools" / "ram_map.json"
DOC = ROOT / "docs" / "ram-map.md"

SYM_RE = re.compile(r"^(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:0x([0-9a-f]+)")
ARRAY_RE = re.compile(r"^(byte|word|short|hword)\[(\d+)\]$")
ELEM = {"byte": 1, "short": 2, "hword": 2, "word": 4}
DOC_ROW = re.compile(r"^\|\s*(\w+)\s*\|\s*0x([0-9a-fA-F]+)\s*\|\s*(\d+)\s*\|")


def module_dirs():
    yield "main", CONFIG
    yield "itcm", CONFIG / "itcm"
    yield "dtcm", CONFIG / "dtcm"
    for d in sorted((CONFIG / "overlays").iterdir()):
        if (d / "symbols.txt").exists():
            yield d.name, d


def explicit_len(opts: str) -> tuple[int, str] | None:
    for o in opts.split(","):
        o = o.strip()
        if o.startswith("size="):
            n = int(o[5:], 16)
            if n:
                return n, "size"
        m = ARRAY_RE.match(o)
        if m and int(m.group(2)):
            return ELEM[m.group(1)] * int(m.group(2)), "type"
    return None


def module_entries(module: str, path: Path) -> dict[str, dict]:
    syms = []
    for line in path.read_text().splitlines():
        m = SYM_RE.match(line)
        if m:
            syms.append((int(m.group(4), 16), m.group(1), m.group(2), m.group(3) or ""))
    addrs = sorted({a for a, _, _, _ in syms})
    nxt = {a: b for a, b in zip(addrs, addrs[1:])}
    out = {}
    for addr, name, kind, opts in syms:
        if kind not in ("data", "bss"):
            continue
        found = explicit_len(opts)
        if found:
            n, src = found
        elif addr in nxt:
            n, src = nxt[addr] - addr, "gap"
        else:
            n, src = 4, "default"
        out[name] = {"addr": f"{addr:08x}", "len": n, "module": module,
                     "kind": kind, "len_from": src}
    return out


def functions() -> list[tuple[int, int, str, str]]:
    """(start, end, name, module) for every function symbol in every module."""
    out = []
    for module, d in module_dirs():
        for line in (d / "symbols.txt").read_text().splitlines():
            m = SYM_RE.match(line)
            if not m or m.group(2) != "function":
                continue
            found = explicit_len(m.group(3) or "")
            if found:
                start = int(m.group(4), 16)
                out.append((start, start + found[0], m.group(1), module))
    return out


def functions_at(addr: int, funcs: list | None = None) -> list[str]:
    """Every function containing addr, as NAME+OFFSET [module]. Overlays share
    addresses, so a hit in overlay space can name several candidates."""
    addr &= ~1
    return [f"{n}+{addr - a:#x} [{mod}]" for a, b, n, mod in (funcs or functions())
            if a <= addr < b]


def doc_entries() -> dict[str, dict]:
    out = {}
    if DOC.exists():
        for line in DOC.read_text().splitlines():
            m = DOC_ROW.match(line)
            if m:
                out[m.group(1)] = {"addr": m.group(2).lower().rjust(8, "0"),
                                   "len": int(m.group(3)), "module": "main",
                                   "kind": "doc", "len_from": "doc"}
    return out


def build() -> dict[str, dict]:
    ram = {}
    for module, d in module_dirs():
        for name, e in module_entries(module, d / "symbols.txt").items():
            ram.setdefault(name, e)
    ram.update(doc_entries())
    return dict(sorted(ram.items()))


def render(ram: dict[str, dict]) -> str:
    lines = [f"  {json.dumps(k)}: {json.dumps(v)}" for k, v in ram.items()]
    return "{\n" + ",\n".join(lines) + "\n}\n"


def main(argv: list[str]) -> int:
    ram = build()
    if argv and argv[0] == "--check":
        if not OUT.exists() or OUT.read_text() != render(ram):
            print(f"{OUT.relative_to(ROOT)} is out of date; run python3 tools/ram_map.py",
                  file=sys.stderr)
            return 1
        return 0
    if argv:
        for name in argv:
            print(name, json.dumps(ram.get(name)))
        return 0 if all(n in ram for n in argv) else 1
    OUT.write_text(render(ram))
    mods = {}
    for e in ram.values():
        mods[e["module"]] = mods.get(e["module"], 0) + 1
    print(f"wrote {OUT.relative_to(ROOT)}: {len(ram)} names ("
          + ", ".join(f"{m} {n}" for m, n in sorted(mods.items())) + ")")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
