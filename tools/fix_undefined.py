#!/usr/bin/env python3
"""Resolve link errors caused by compiler runtime calls (_fadd, _s32_div_f...).

mwcc emits calls to runtime helpers by name, while the ROM's copies still
carry dsd's generic func_XXXXXXXX names. For each undefined name the linker
reports, find the original call target through the referencing object's
relocations, rename that symbol in symbols.txt, and update any source file
that used the old name.

    fix_undefined.py            reads the link errors from `ninja`
"""
from __future__ import annotations
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, load_relocs, load_symbols, module_dirs, read_elf  # noqa: E402


def main() -> int:
    if sys.argv[1:]:
        print(__doc__ or "fix_undefined.py takes no arguments", file=sys.stderr)
        return 2
    out = subprocess.run(["ninja"], cwd=ROOT, capture_output=True, text=True).stdout
    pairs = re.findall(r'Undefined : "([^"]+)"\s*\n.*?Referenced from "([^"]+)"', out)
    if not pairs:
        print("no undefined symbols")
        return 0
    syms = load_symbols()
    renames = {}
    for name, ref in pairs:
        s = syms[ref]
        obj = ROOT / "build/usa/src" / s.module / (Path(next((ROOT / "src" / s.module).glob(ref + ".*c"))).stem + ".o")
        data, secs, osyms, rel = read_elf(obj)
        fs = next(x for x in osyms if x["name"] == ref)
        orel = load_relocs(s.module)
        for off, _, rs, _ in rel.get(fs["shndx"], []):
            if rs["name"] != name:
                continue
            target = orel.get(s.addr + off - (fs["value"] & ~1))
            if target is None:
                print(f"{name}: original has no relocation at the call site in {ref}")
                return 1
            old = next(n for n, x in syms.items() if x.addr == target[1] and x.kind == "function")
            if renames.get(old, name) != name:
                print(f"conflict: {old} wanted as {renames[old]} and {name}")
                return 1
            renames[old] = name
    for old, new in renames.items():
        mod = syms[old].module
        path = dict(module_dirs())[mod] / "symbols.txt"
        text = path.read_text()
        text = re.sub(rf"^{re.escape(old)} ", f"{new} ", text, flags=re.M)
        path.write_text(text)
        for src in (ROOT / "src").rglob("*.c"):
            t = src.read_text()
            if re.search(rf"\b{re.escape(old)}\b", t):
                src.write_text(re.sub(rf"\b{re.escape(old)}\b", new, t))
        print(f"{old} -> {new}")
        with open(ROOT / "tools/renames.txt", "a") as f:
            f.write(f"{old} {new}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
