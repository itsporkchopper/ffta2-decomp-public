#!/usr/bin/env python3
"""Add source-declared absolute symbols and relative aliases to the LCF.

    lcf_abs.py LCF ABS_SYMS [ALIASES]

ABS_SYMS lists the abs_XXXXXXXX names collected by configure.py. Sources
can declare an interior data label with this comment:

    // linker-alias: gInterior gTable 4 .rodata

configure.py adds the compiled object name to the generated ALIASES file.
The relative assignment follows that input section, after MWLD has placed
the base symbol.
"""
from __future__ import annotations

import re
import sys
from collections import Counter, defaultdict
from pathlib import Path
from typing import NamedTuple

ALIAS_MARKER = "/* source linker alias */"


class LinkerAlias(NamedTuple):
    base: str
    offset: int
    object_name: str
    section: str


def source_aliases(src: Path, text: str) -> dict[str, LinkerAlias]:
    aliases = {}
    for directive in re.findall(r"^\s*// linker-alias:([^\n]*)", text, re.M):
        fields = directive.split()
        if len(fields) != 4:
            raise ValueError(f"{src}: expected linker-alias NAME BASE OFFSET SECTION")
        name, base, offset, section = fields
        if name in aliases or not all(re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", n) for n in (name, base)):
            raise ValueError(f"{src}: invalid or duplicate linker alias {name}")
        offset = int(offset, 0)
        if offset <= 0 or section not in {".rodata", ".data", ".bss"}:
            raise ValueError(f"{src}: linker alias {name} needs a positive offset in a data section")
        aliases[name] = LinkerAlias(base, offset, src.with_suffix(".o").name, section)
    return aliases


def read_aliases(path: Path) -> dict[str, LinkerAlias]:
    aliases = {}
    for line in path.read_text().splitlines():
        name, base, offset, object_name, section = line.split()
        if name in aliases:
            raise ValueError(f"duplicate linker alias {name}")
        aliases[name] = LinkerAlias(base, int(offset, 0), object_name, section)
    return aliases


def add_symbols(text: str, names: list[str], aliases: dict[str, LinkerAlias]) -> str:
    by_selector = defaultdict(list)
    for name, (base, offset, object_name, section) in aliases.items():
        by_selector[f"{object_name}({section})"].append(f"{name} = {base} + {offset:#x}; {ALIAS_MARKER}")
    counts = Counter()
    out = []
    for line in text.splitlines():
        stripped = line.strip()
        if stripped.startswith("abs_") or stripped.endswith(ALIAS_MARKER):
            continue
        out.append(line)
        if stripped == "SECTIONS {":
            out.extend(f"    {n} = 0x{n[4:]};" for n in names)
        if stripped in by_selector:
            counts[stripped] += 1
            indent = line[:len(line) - len(line.lstrip())]
            out.extend(indent + assignment for assignment in by_selector[stripped])
    for selector in by_selector:
        if counts[selector] != 1:
            raise ValueError(f"expected exactly one linker input section {selector}")
    return "\n".join(out) + "\n"


def main() -> int:
    lcf, syms = Path(sys.argv[1]), Path(sys.argv[2])
    try:
        aliases = read_aliases(Path(sys.argv[3])) if len(sys.argv) > 3 else {}
        text = add_symbols(lcf.read_text(), syms.read_text().split(), aliases)
    except ValueError as error:
        print(error, file=sys.stderr)
        return 1
    lcf.write_text(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
