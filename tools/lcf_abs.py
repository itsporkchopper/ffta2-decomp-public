#!/usr/bin/env python3
"""Add source-declared absolute symbols and relative aliases to the LCF.

    lcf_abs.py LCF ABS_SYMS [ALIASES [MAIN_DELINKS [OVERLAY_DELINK_DIR]]]

ABS_SYMS lists the abs_XXXXXXXX names collected by configure.py. Sources
can declare a data label at the start of an object or within it:

    // linker-alias: gInterior gTable 4 .rodata

configure.py adds the compiled object name to the generated ALIASES file.
The relative assignment follows that input section, after MWLD has placed
the base symbol. MAIN_DELINKS identifies main data and BSS
inputs that end inside a linker word and are followed by a generated gap.
Narrow only the gap's alignment to preserve its original start address.
OVERLAY_DELINK_DIR allows the same adjustment for a final overlay BSS gap.
"""
from __future__ import annotations

import re
import sys
from collections import Counter, defaultdict
from math import gcd
from pathlib import Path
from typing import NamedTuple

ALIAS_MARKER = "/* source linker alias */"
OVERLAY_BSS_GAP_MARKER = "/* overlay terminal BSS gap alignment */"
BSS_RANGE = re.compile(r"^[ \t]+\.bss\s+start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)", re.M)
DATA_RANGE = re.compile(r"^[ \t]+\.data\s+start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)", re.M)
RODATA_RANGE = re.compile(r"^[ \t]+\.rodata\s+start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)", re.M)
GAP_SECTIONS = {
    ".bss": ("BSS", BSS_RANGE),
    ".data": ("initialized data", DATA_RANGE),
    ".rodata": ("read-only data", RODATA_RANGE),
}
MAIN_GAP = re.compile(r"_dsd_gap@main_\d+\.o\((\.bss|\.data|\.rodata)\)")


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
        if name == base or name in aliases or not all(re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", n) for n in (name, base)):
            raise ValueError(f"{src}: invalid or duplicate linker alias {name}")
        offset = int(offset, 0)
        if offset < 0 or section not in {".rodata", ".data", ".bss"}:
            raise ValueError(f"{src}: linker alias {name} needs a nonnegative offset in a data section")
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


def gap_alignments(delinks: str, section: str) -> dict[str, tuple[str, int]]:
    """Find the alignment and following input for each unaligned tail."""
    label, section_range = GAP_SECTIONS[section]
    inputs = []
    for block in re.split(r"\n(?=\S)", delinks)[1:]:
        interval = section_range.search(block)
        if interval is not None:
            start, end = (int(part, 16) for part in interval.groups())
            source = Path(block.splitlines()[0].removesuffix(":"))
            inputs.append((start, end, f"{source.with_suffix('.o').name}({section})"))
    inputs.sort()

    gaps = {}
    for index, (start, end, selector) in enumerate(inputs):
        if start % 4 == 0 and end % 4 == 0:
            continue
        following = inputs[index + 1] if index + 1 < len(inputs) else None
        if start % 4 or following is None or following[0] % 4 or end >= following[0]:
            raise ValueError(f"{selector}: an unaligned {label} end needs a gap before the next word-aligned input")
        gaps[selector] = (following[2], gcd(end, 4))
    return gaps


def align_gaps(lines: list[str], gaps: dict[str, tuple[str, int]], section: str) -> list[str]:
    label, _ = GAP_SECTIONS[section]
    marker = f"/* main {label} gap alignment */"
    gap_lines = {}
    for owner, (following, alignment) in gaps.items():
        positions = [i for i, line in enumerate(lines) if line.strip() == owner]
        if len(positions) != 1:
            raise ValueError(f"expected exactly one linker input section {owner}")
        gap = positions[0] + 1
        match = MAIN_GAP.fullmatch(lines[gap].strip()) if gap + 1 < len(lines) else None
        if match is None or match[1] != section or lines[gap + 1].strip() != following:
            raise ValueError(f"expected a generated main {label} gap between {owner} and {following}")
        gap_lines[gap] = alignment
    return insert_gap_alignment(lines, gap_lines, marker)


def insert_gap_alignment(lines: list[str], gap_lines: dict[int, int], marker: str) -> list[str]:
    out = []
    for index, line in enumerate(lines):
        if index in gap_lines:
            indent = line[:len(line) - len(line.lstrip())]
            out.extend((f"{indent}ALIGNALL({gap_lines[index]}); {marker}", line,
                        f"{indent}ALIGNALL(4); {marker}"))
        else:
            out.append(line)
    return out


def align_overlay_bss_tail(lines: list[str], module: str, delinks: str) -> list[str]:
    """Keep an overlay's generated trailing gap at a subword BSS boundary."""
    header, *blocks = re.split(r"\n(?=\S)", delinks)
    bounds = BSS_RANGE.search(header)
    if bounds is None:
        return lines
    module_end = int(bounds[2], 16)
    inputs = []
    for block in blocks:
        interval = BSS_RANGE.search(block)
        if interval is not None:
            start, end = (int(part, 16) for part in interval.groups())
            name = Path(block.splitlines()[0].removesuffix(":")).with_suffix(".o").name
            inputs.append((start, end, f"{name}(.bss)"))
    if not inputs:
        return lines
    start, end, owner = max(inputs)
    if end % 4 == 0:
        return lines
    if start % 4 or module_end % 4 or end >= module_end:
        raise ValueError(f"{owner}: expected a word-aligned input and a trailing BSS gap")

    begin = f"{module.upper()}_BSS_START = .;"
    finish = f"{module.upper()}_BSS_END = .;"
    bounds = [i for i, line in enumerate(lines) if line.strip() in (begin, finish)]
    if len(bounds) != 2 or lines[bounds[0]].strip() != begin:
        raise ValueError(f"expected one {module} BSS section")
    positions = [i for i in range(bounds[0] + 1, bounds[1]) if lines[i].strip() == owner]
    if len(positions) != 1:
        raise ValueError(f"expected exactly one {module} linker input section {owner}")
    index = positions[0] + 1
    gap = rf"_dsd_gap@{re.escape(module)}_\d+\.o\(\.bss\)"
    if (re.fullmatch(gap, lines[index].strip()) is None
            or [line.strip() for line in lines[index + 1:bounds[1]] if line.strip()] != [". = ALIGN(32);"]):
        raise ValueError(f"expected a generated final {module} BSS gap after {owner}")
    return insert_gap_alignment(lines, {index: gcd(end, 4)}, OVERLAY_BSS_GAP_MARKER)


def add_symbols(text: str, names: list[str], aliases: dict[str, LinkerAlias],
                main_delinks: str | None = None, overlay_delinks: dict[str, str] | None = None) -> str:
    by_selector = defaultdict(list)
    for name, (base, offset, object_name, section) in aliases.items():
        by_selector[f"{object_name}({section})"].append(f"{name} = {base} + {offset:#x}; {ALIAS_MARKER}")
    markers = (ALIAS_MARKER, OVERLAY_BSS_GAP_MARKER)
    if main_delinks is not None:
        markers += tuple(f"/* main {label} gap alignment */" for label, _ in GAP_SECTIONS.values())
    lines = [line for line in text.splitlines()
             if not line.strip().startswith("abs_") and not line.rstrip().endswith(markers)]
    if main_delinks is not None:
        for section in GAP_SECTIONS:
            lines = align_gaps(lines, gap_alignments(main_delinks, section), section)
    for module, delinks in (overlay_delinks or {}).items():
        lines = align_overlay_bss_tail(lines, module, delinks)
    counts = Counter()
    out = []
    for line in lines:
        stripped = line.strip()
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
        main_delinks = Path(sys.argv[4]).read_text() if len(sys.argv) > 4 else None
        overlay_paths = Path(sys.argv[5]).glob("ov*/delinks.txt") if len(sys.argv) > 5 else ()
        overlay_delinks = {path.parent.name: path.read_text() for path in overlay_paths}
        text = add_symbols(lcf.read_text(), syms.read_text().split(), aliases, main_delinks, overlay_delinks)
    except ValueError as error:
        print(error, file=sys.stderr)
        return 1
    lcf.write_text(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
