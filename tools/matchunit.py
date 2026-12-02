"""Verify and register a C translation unit against the original image."""
from __future__ import annotations

import argparse
import fcntl
import re
import stat
import struct
import subprocess
import tempfile
from pathlib import Path

import match
from lcf_abs import BSS_RANGE, GAP_SECTIONS, gap_alignments, source_aliases

DATA_SECTIONS = {".bss", ".data", ".rodata"}
# The generated section selectors leave these compiler sections unmapped.
UNMAPPED_EXCEPTION_SECTIONS = {".exceptix", ".exception"}
SECTION_RANGE = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)", re.M)


def section_ranges(block):
    return {m[1]: (int(m[2], 16), int(m[3], 16)) for m in SECTION_RANGE.finditer(block)}


def elf_placement(sections, ranges):
    """Map allocated ELF section indices to ROM addresses in linker order."""
    cursor = {name: start for name, (start, _) in ranges.items()}
    placement = {}
    for index, section in enumerate(sections):
        if not section["flags"] & 2 or not section["size"]:
            continue
        name = section["name"]
        if name in UNMAPPED_EXCEPTION_SECTIONS:
            continue
        if name not in cursor:
            raise ValueError(f"object has an unexpected allocated section {name}")
        align = section["align"] or 1
        addr = (cursor[name] + align - 1) & -align
        if addr != cursor[name]:
            raise ValueError(f"{name} input section needs padding at {cursor[name]:#x}")
        placement[index] = addr
        cursor[name] = addr + section["size"]
    for name, (_, end) in ranges.items():
        if cursor[name] != end:
            raise ValueError(f"{name} object ends at {cursor[name]:#x}, expected {end:#x}")
    return placement


def verify_data(elf, placement, ranges, module, config_symbols, aliases=None):
    data, sections, symbols, relocs = elf
    exported = {s["name"]: s for s in symbols if s["bind"] == 1 and s["shndx"] in placement}
    aliases = aliases or {}
    for name, alias in aliases.items():
        wanted = config_symbols.get(name)
        actual = exported.get(alias.base)
        if (name in exported or wanted is None or wanted.module != module or wanted.kind not in ("data", "bss")
                or actual is None or sections[actual["shndx"]]["name"] != alias.section
                or not 0 <= alias.offset < actual["size"]
                or placement[actual["shndx"]] + actual["value"] + alias.offset != wanted.addr):
            raise ValueError(f"linker alias {name} does not match the configured data symbol")
    for name, (start, end) in ranges.items():
        if name == ".text":
            continue
        for sym in config_symbols.values():
            if sym.module != module or sym.kind not in ("bss", "data") or not start <= sym.addr < end:
                continue
            if sym.name in aliases:
                continue
            actual = exported.get(sym.name)
            if actual is None or sections[actual["shndx"]]["name"] != name \
                    or placement[actual["shndx"]] + actual["value"] != sym.addr:
                raise ValueError(f"{name} must export {sym.name} at {sym.addr:#x}")
    base, image = match.module_image(module)
    original_relocs = match.load_relocs(module)
    for index, start in placement.items():
        section = sections[index]
        name, size, offset = section["name"], section["size"], section["off"]
        if name == ".text":
            continue
        original_sites = {addr - start for addr in original_relocs if start <= addr < start + size}
        object_relocs = relocs.get(index, [])
        if name == ".bss":
            if section["type"] != 8 or original_sites or object_relocs:
                raise ValueError(".bss must be uninitialized storage without relocations")
            continue
        if section["type"] != 1 or not base <= start <= start + size <= base + len(image):
            raise ValueError(f"{name} must supply file-backed bytes for the original range")
        expected = image[start - base:start - base + size]
        actual = bytearray(data[offset:offset + size])
        if {off for off, _, _, _ in object_relocs} != original_sites:
            raise ValueError(f"{name} relocation sites differ at {start:#x}")
        for off, kind, symbol, addend in object_relocs:
            if off % 4 or off + 4 > size or kind != 2 or original_relocs[start + off][0] != "load":
                raise ValueError(f"unsupported data relocation at {start + off:#x}")
            if symbol["shndx"] in placement:
                target = placement[symbol["shndx"]] + symbol["value"]
            else:
                target = match.target_address(symbol["name"], config_symbols)
            if target is None:
                raise ValueError(f"unknown relocation target {symbol['name']}")
            if addend is None:
                addend, = struct.unpack_from("<i", actual, off)
            struct.pack_into("<I", actual, off, target + addend)
        if actual != expected:
            raise ValueError(f"{name} bytes differ at {start:#x}")


def verify_link_order(path: Path, candidate: Path) -> None:
    config = match.CONFIG / "config.yaml"
    relative = path.relative_to(config.parent).as_posix()
    replacement = candidate.relative_to(config.parent).as_posix()
    value = re.compile(r"^(\s*delinks:\s*)" + re.escape(relative) + r"(?=[ \t]*$)", re.M)
    proposed, count = value.subn(lambda found: found[1] + replacement, config.read_text())
    if count != 1:
        raise ValueError(f"{relative} is not a unique delink list in {config.name}")
    with tempfile.NamedTemporaryFile(mode="w", suffix=".yaml", dir=config.parent) as scratch:
        scratch.write(proposed)
        scratch.flush()
        result = subprocess.run([str(match.TOOLS / "dsd"), "json", "delinks", "--config-path", scratch.name],
                                cwd=match.ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
    if result.returncode:
        raise ValueError(result.stderr.strip() or "dsd rejected the proposed link order")


def write_registration(path: Path, text: str) -> None:
    with tempfile.NamedTemporaryFile(mode="w", dir=path.parent, delete=False) as scratch:
        candidate = Path(scratch.name)
        try:
            scratch.write(text)
            scratch.close()
            verify_link_order(path, candidate)
            candidate.chmod(stat.S_IMODE(path.stat().st_mode))
            candidate.replace(path)
        finally:
            candidate.unlink(missing_ok=True)


def shrink_bss_range(block, ranges, previous_end, module, symbols):
    old = section_ranges(block)
    before = old.get(".bss")
    after = ranges.get(".bss")
    if before is None or after is None or before[1] != previous_end:
        raise ValueError("previous BSS end does not match the registration")
    if after[0] != before[0] or after[1] >= before[1] or ranges != {**old, ".bss": after}:
        raise ValueError("a BSS shrink can change only the end of the existing BSS section")
    for symbol in symbols.values():
        if symbol.module == module and after[1] <= symbol.addr < before[1]:
            raise ValueError(f"shrinking BSS would relinquish {symbol.name}")
    literal = BSS_RANGE.search(block)
    start, end = literal.span(2)
    return block[:start] + f"{after[1]:#010x}" + block[end:]


def type_data(src: Path, name: str, kind: str) -> None:
    """Prove a C object or terminal linker alias and write its sized DSD data kind."""
    size = match.data_kind_size(kind)
    if not size:
        raise ValueError("provide a sized DSD data kind (byte, short, word, or a fixed array)")
    with (match.ROOT / "build" / ".delinks.lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        _type_data(src, name, kind, size)


def _type_data(src: Path, name: str, kind: str, size: int) -> None:
    cfg = match._load_symbols()
    symbol = cfg[name]
    source = src.resolve()
    relative = source.relative_to(match.ROOT)
    if relative.parts[:2] != ("src", symbol.module) or src.suffix != ".c" or symbol.kind != "data":
        raise ValueError("provide a C source and initialized data symbol in the same module")
    for other in cfg.values():
        if other.module != symbol.module:
            continue
        contains_later_symbol = symbol.addr < other.addr < symbol.addr + size
        overlaps_earlier_data = other.kind == "data" and other.addr < symbol.addr < other.addr + other.size
        if contains_later_symbol or overlaps_earlier_data:
            raise ValueError(f"{name} extent overlaps {other.name}")

    directory = dict(match.module_dirs())[symbol.module]
    module_ranges = section_ranges((directory / "delinks.txt").read_text().split("\n\n", 1)[0])
    aliases = source_aliases(source, source.read_text())
    alias = aliases.get(name)
    object_name = alias.base if alias else name
    displacement = alias.offset if alias else 0
    if alias:
        base_symbol = cfg.get(object_name)
        if (base_symbol is None or base_symbol.module != symbol.module or base_symbol.kind != "data"
                or base_symbol.addr + displacement != symbol.addr):
            raise ValueError(f"linker alias {name} does not match the configured data symbol")
    stem = src.name.split(".")[0]
    version = match.compiler_overrides().get(stem, match.MWCC_DEFAULT)
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "table.o"
        ok, output = match.compile_src(source, obj, version, src.name.endswith(".thumb.c"))
        if not ok:
            raise ValueError(output)
        elf = match.read_elf(obj)
        objects = [item for item in elf[2] if item["name"] == object_name and item["bind"] == 1
                   and item["type"] == 1 and 0 < item["shndx"] < len(elf[1])]
        if len(objects) != 1:
            raise ValueError(f"{src} must define one global data object named {object_name}")
        item = objects[0]
        available = item["size"] - displacement
        if available != size:
            raise ValueError(f"{name} compiled size {available:#x} differs from {size:#x}")
        index = item["shndx"]
        section = elf[1][index]
        section_name = section["name"]
        start = symbol.addr - item["value"] - displacement
        end = start + section["size"]
        bounds = module_ranges.get(section_name)
        if (section_name not in (".data", ".rodata") or not bounds
                or (alias and alias.section != section_name)
                or not bounds[0] <= start <= symbol.addr < symbol.addr + size <= end <= bounds[1]
                or start % (section["align"] or 1)):
            raise ValueError(f"{name} must occupy its configured initialized data section")
        section_aliases = {key: item for key, item in aliases.items() if item.section == section_name}
        verify_data(elf, {index: start}, {section_name: (start, end)}, symbol.module, cfg, section_aliases)

    path = directory / "symbols.txt"
    row = re.compile(rf"^({re.escape(name)} kind:data\()([^)]*)(\) addr:{symbol.addr:#010x}\b)", re.M)
    text = path.read_text()
    existing = list(row.finditer(text))
    if len(existing) != 1 or existing[0][2] not in ("any", kind):
        raise ValueError(f"{name} must have one untyped or identical DSD data declaration")
    if existing[0][2] == kind:
        print(f"{name} already has kind:data({kind})")
        return
    start, end = existing[0].span(2)
    with tempfile.NamedTemporaryFile(mode="w", dir=directory, delete=False) as scratch:
        candidate = Path(scratch.name)
        try:
            scratch.write(text[:start] + kind + text[end:])
            scratch.close()
            candidate.chmod(stat.S_IMODE(path.stat().st_mode))
            candidate.replace(path)
        finally:
            candidate.unlink(missing_ok=True)
    match._SYMS = None
    print(f"{name} kind:data({kind}) at {symbol.addr:#010x}")


def type_data_main(argv):
    parser = argparse.ArgumentParser(prog="match.py type-data", description=type_data.__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("symbol")
    parser.add_argument("kind")
    args = parser.parse_args(argv)
    try:
        type_data(args.source, args.symbol, args.kind)
    except (KeyError, ValueError) as exc:
        parser.error(str(exc))
    return 0


def register(src, names, data_ranges, replace_units=(), shrink_bss_from=None):
    if shrink_bss_from is not None and replace_units:
        raise ValueError("shrinking BSS cannot replace other units")
    cfg = match.load_symbols()
    if len(set(names)) != len(names) or (len(names) < 2 and not data_ranges):
        raise ValueError("provide distinct functions and at least two functions or a data range")
    funcs = sorted((cfg[name] for name in names), key=lambda sym: sym.addr)
    rel = src.resolve().relative_to(match.ROOT)
    module = funcs[0].module if funcs else rel.parts[1] if len(rel.parts) >= 3 else ""
    thumb = src.name.endswith(".thumb.c")
    mode = "thumb" if thumb else "arm"
    if rel.parts[:2] != ("src", module) or src.suffix != ".c":
        raise ValueError("source must be a C file in the owning module")
    previous_units = set()
    for source in replace_units:
        previous = source.resolve().relative_to(match.ROOT)
        if previous.parts[:2] != ("src", module) or previous.suffix != ".c":
            raise ValueError("replaced units must be C sources in the owning module")
        previous_units.add(f"{previous}:")
    overrides = match.compiler_overrides()
    version = overrides.get(src.name.split(".")[0], match.MWCC_DEFAULT)
    ranges = {}
    explicit_ends = set()
    if funcs:
        start = end = funcs[0].addr
        for sym in funcs:
            if sym.kind != "function" or sym.module != module or sym.mode != mode or sym.addr != end:
                raise ValueError("functions must be contiguous and share the source module and instruction mode")
            if overrides.get(sym.name, match.MWCC_DEFAULT) != version:
                raise ValueError(f"{src.name} must select the compiler used by {sym.name}")
            end += sym.size
        ranges[".text"] = start, end
    for section, start_name, end_name in data_ranges:
        start = None if start_name.startswith("0x") else cfg[start_name]
        start_addr = int(start_name, 16) if start is None else start.addr
        end = None if end_name.startswith("0x") else cfg[end_name]
        end_addr = int(end_name, 16) if end is None else end.addr
        if end is None:
            explicit_ends.add(section)
        if section not in DATA_SECTIONS or section in ranges or start_addr >= end_addr \
                or (start is not None and start.module != module) or (end is not None and end.module != module):
            raise ValueError(f"invalid range for {section}")
        if module == "main" and section == ".bss" and start_addr % 4:
            raise ValueError("main BSS ranges must begin on a linker word boundary")
        ranges[section] = start_addr, end_addr

    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "unit.o"
        ok, output = match.compile_src(src, obj, version, thumb)
        if not ok:
            raise ValueError(output)
        elf = match.read_elf(obj)
        placement = elf_placement(elf[1], ranges)
        defined = {s["name"]: s for s in elf[2] if s["type"] == 2 and s["shndx"] in placement}
        for sym in funcs:
            found = defined.get(sym.name)
            if found is None or placement[found["shndx"]] + (found["value"] & ~1) != sym.addr:
                raise ValueError(f"{sym.name} is at the wrong offset in the grouped object")
            if not match.check(sym.name, src, version, quiet=True, obj=obj):
                raise ValueError(f"{sym.name} does not match")
        verify_data(elf, placement, ranges, module, cfg, source_aliases(src, src.read_text()))

    path = dict(match.module_dirs())[module] / "delinks.txt"
    suffix = ".thumb.c" if thumb else ".c"
    prior = {f"src/{module}/{sym.name}{suffix}:": (sym.addr, sym.addr + sym.size) for sym in funcs}
    object_path = rel.with_suffix(".o")
    record = f"{rel}:\n    complete\n"
    record += "".join(f"    {kind:<12}start:0x{start:08x} end:0x{end:08x}\n"
                      for kind, (start, end) in ranges.items())
    with (match.ROOT / "build" / ".delinks.lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        blocks = re.split(r"\n(?=\S)", path.read_text())
        kept = [blocks[0]]
        module_ranges = section_ranges(blocks[0])
        for name, (start, end) in ranges.items():
            bounds = module_ranges.get(name)
            if not bounds or not bounds[0] <= start < end <= bounds[1]:
                raise ValueError(f"{name} is outside module {module}")
            if name in explicit_ends and end != bounds[1]:
                nearby = [sym for sym in cfg.values() if sym.module == module
                          and sym.kind in ("bss", "data") and start <= sym.addr <= end]
                if not any(sym.addr == end for sym in nearby):
                    terminal = max(nearby, key=lambda sym: sym.addr, default=None)
                    if terminal is None or terminal.addr + terminal.size != end:
                        raise ValueError(f"{name} end {end:#x} needs a sized terminal symbol")
        replaced = set()
        owns_code = False
        shrank_bss = False
        for block in blocks[1:]:
            old = section_ranges(block)
            heading = block.splitlines()[0]
            if heading == f"{rel}:" and old == ranges:
                print(f"{rel} already registered")
                return
            if heading in previous_units:
                if not old or any(kind not in ranges or not ranges[kind][0] <= lo < hi <= ranges[kind][1]
                                  for kind, (lo, hi) in old.items()):
                    raise ValueError(f"{rel} must retain all ranges from {heading}")
                if ".text" in old:
                    lo, hi = old[".text"]
                    covered = {name: span for name, span in prior.items() if lo <= span[0] < span[1] <= hi}
                    if not covered or min(span[0] for span in covered.values()) != lo \
                            or max(span[1] for span in covered.values()) != hi:
                        raise ValueError(f"{heading} must cover whole verified functions")
                    replaced.update(covered)
                previous_units.remove(heading)
                continue
            if set(old) == {".text"} and prior.get(heading) == old[".text"]:
                replaced.add(heading)
                continue
            if heading == f"{rel}:":
                if shrink_bss_from is not None:
                    kept.append(shrink_bss_range(block, ranges, shrink_bss_from, module, cfg))
                    shrank_bss = True
                    owns_code = ".text" in old
                    continue
                if not old or any(ranges.get(kind) != span for kind, span in old.items()):
                    raise ValueError(f"{rel} is already registered with a different range")
                owns_code = ".text" in old
                continue
            existing = Path(heading.removesuffix(":"))
            if existing.suffix in (".c", ".s") and \
                    existing.with_suffix(".o").as_posix().casefold() == object_path.as_posix().casefold():
                raise ValueError(f"object path {object_path} collides with {existing}")
            for name, (start, end) in old.items():
                if name in ranges and start < ranges[name][1] and ranges[name][0] < end:
                    raise ValueError(f"{name} overlaps {heading}")
            kept.append(block)
        if previous_units:
            raise ValueError(f"no registration for {min(previous_units)}")
        if owns_code and replaced:
            raise ValueError("an existing grouped unit cannot replace other function sources")
        if not owns_code and replaced != prior.keys():
            raise ValueError("each old function must have its own registered C source")
        if shrink_bss_from is not None and not shrank_bss:
            raise ValueError(f"no BSS range to shrink for {rel}")
        proposed = "\n".join(kept).rstrip("\n")
        proposed += "\n" if shrank_bss else "\n\n" + record
        if module == "main":
            for section in GAP_SECTIONS:
                gap_alignments(proposed, section)
        write_registration(path, proposed)
    print(f"registered {rel} with {len(funcs)} functions")


def main(argv):
    parser = argparse.ArgumentParser(prog="match.py add-unit", description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("functions", nargs="*")
    parser.add_argument("--data-range", nargs=3, action="append", default=[],
                        metavar=("SECTION", "START", "END"),
                        help="own a data interval with symbol or hexadecimal bounds (END is exclusive)")
    parser.add_argument("--replace-unit", type=Path, action="append", default=[],
                        help="replace a registered C source whose verified ranges all fit in this unit")
    parser.add_argument("--shrink-bss-from", type=lambda value: int(value, 0), metavar="OLD_END",
                        help="shorten only the BSS tail of this registered source")
    args = parser.parse_args(argv)
    try:
        register(args.source, args.functions, args.data_range, args.replace_unit, args.shrink_bss_from)
    except (KeyError, ValueError) as exc:
        parser.error(str(exc))
    return 0
