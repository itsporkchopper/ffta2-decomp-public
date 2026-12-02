#!/usr/bin/env python3
"""Record the last symbol's verified size in a bounded C BSS range.

    bss_size.py MODULE --range SOURCE START_SYMBOL EXCLUSIVE_END [--range ...]

Compile each C source and verify its BSS against the original layout before
updating symbols.txt. An exact range may leave an unnamed linker-owned gap
between its end and the next symbol. A terminal linker alias takes the
remaining size of its verified base object. Use --check to report sizes
without writing. Use --shrink-size-from to replace a known larger size.
Register the source separately with match.py add-unit.
"""
from __future__ import annotations

import argparse
import fcntl
import stat
from pathlib import Path
from tempfile import NamedTemporaryFile, TemporaryDirectory

import match
import matchunit


def prove_extent(elf, start, end, symbols, aliases):
    if start.kind != "bss" or start.addr >= end:
        raise ValueError(f"{start.name} does not start a nonempty BSS range")
    ranges = {".bss": (start.addr, end)}
    sections = [section if section["name"] == ".bss" else dict(section, flags=0)
                for section in elf[1]]
    placement = matchunit.elf_placement(sections, ranges)
    matchunit.verify_data(elf, placement, ranges, start.module, symbols, aliases)
    terminal = max((symbol for symbol in symbols.values()
                    if symbol.module == start.module and symbol.kind == "bss"
                    and start.addr <= symbol.addr < end), key=lambda symbol: symbol.addr)
    alias = aliases.get(terminal.name)
    object_name = alias.base if alias is not None else terminal.name
    defined = [entry for entry in elf[2] if entry["name"] == object_name
               and entry["bind"] == 1 and entry["type"] == 1 and entry["shndx"] in placement]
    if len(defined) == 1:
        entry = defined[0]
        native_end = placement[entry["shndx"]] + entry["value"] + entry["size"]
        if native_end == end:
            return terminal, end - terminal.addr
    raise ValueError(f"{terminal.name} must refer to a BSS object ending at {end:#x}")


def annotate(text, extents, shrink_size_from=None):
    lines = text.splitlines()
    for symbol, size in extents:
        original = f"{symbol.name} kind:bss addr:{symbol.addr:#010x}"
        bounded = f"{symbol.name} kind:bss(size={size:#x}) addr:{symbol.addr:#010x}"
        if shrink_size_from is not None:
            if not 0 < size < shrink_size_from:
                raise ValueError(f"{symbol.name} size must shrink from {shrink_size_from:#x}")
            original = f"{symbol.name} kind:bss(size={shrink_size_from:#x}) addr:{symbol.addr:#010x}"
        if lines.count(original) + lines.count(bounded) != 1:
            raise ValueError(f"{symbol.name} already has a different record or is not unique")
        if original in lines:
            lines[lines.index(original)] = bounded
    return "\n".join(lines) + "\n"


def check_range(source, start, end, module, bounds, symbols):
    if start.module != module or not bounds[0] <= start.addr < end <= bounds[1]:
        raise ValueError(f"{source}: BSS range is outside module {module}")
    version = match.compiler_overrides().get(source.name.split(".")[0], match.MWCC_DEFAULT)
    with TemporaryDirectory() as directory:
        obj = Path(directory) / "unit.o"
        ok, diagnostic = match.compile_src(source, obj, version, source.name.endswith(".thumb.c"))
        if not ok:
            raise ValueError(diagnostic)
        aliases = {name: alias for name, alias in matchunit.source_aliases(source, source.read_text()).items()
                   if alias.section == ".bss"}
        return prove_extent(match.read_elf(obj), start, end, symbols, aliases)


def main():
    modules = dict(match.module_dirs())
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("module", choices=modules)
    parser.add_argument("--range", action="append", required=True, nargs=3,
                        metavar=("SOURCE", "START_SYMBOL", "EXCLUSIVE_END"))
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--shrink-size-from", type=lambda value: int(value, 0), metavar="OLD_SIZE")
    args = parser.parse_args()
    module_dir = modules[args.module]
    path = module_dir / "symbols.txt"
    try:
        with (match.ROOT / "build" / ".delinks.lock").open("a") as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            bounds = matchunit.section_ranges((module_dir / "delinks.txt").read_text().partition("\n\n")[0])[".bss"]
            symbols = match.load_symbols()
            extents = [check_range(Path(source), symbols[start], int(end, 0), args.module, bounds, symbols)
                       for source, start, end in args.range]
            original = path.read_text()
            bounded = annotate(original, extents, args.shrink_size_from)
            if not args.check and bounded != original:
                with NamedTemporaryFile(mode="w", dir=path.parent, delete=False) as scratch:
                    candidate = Path(scratch.name)
                    try:
                        scratch.write(bounded)
                        scratch.close()
                        candidate.chmod(stat.S_IMODE(path.stat().st_mode))
                        candidate.replace(path)
                    finally:
                        candidate.unlink(missing_ok=True)
    except (KeyError, OSError, ValueError) as error:
        parser.error(str(error))
    for (source, _, end), (symbol, size) in zip(args.range, extents):
        print(f"{source}: {symbol.name} size={size:#x}, BSS {symbol.addr:#010x}..{int(end, 0):#010x}")


if __name__ == "__main__":
    main()
