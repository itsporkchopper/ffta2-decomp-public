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
from lcf_abs import source_aliases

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
                or not 0 < alias.offset < actual["size"]
                or placement[actual["shndx"]] + actual["value"] + alias.offset != wanted.addr):
            raise ValueError(f"linker alias {name} does not match the configured interior data symbol")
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


def register(src, names, data_ranges):
    cfg = match.load_symbols()
    if len(set(names)) != len(names) or (len(names) < 2 and not data_ranges):
        raise ValueError("provide distinct functions and at least two functions or a data range")
    funcs = sorted((cfg[name] for name in names), key=lambda sym: sym.addr)
    module = funcs[0].module if funcs else cfg[data_ranges[0][1]].module
    rel = src.resolve().relative_to(match.ROOT)
    thumb = src.name.endswith(".thumb.c")
    mode = "thumb" if thumb else "arm"
    if rel.parts[:2] != ("src", module) or src.suffix != ".c":
        raise ValueError("source must be a C file in the owning module")
    overrides = match.compiler_overrides()
    version = overrides.get(src.name.split(".")[0], match.MWCC_DEFAULT)
    ranges = {}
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
        start, end = cfg[start_name], cfg[end_name]
        if section not in DATA_SECTIONS or section in ranges or start.module != module \
                or end.module != module or start.addr >= end.addr:
            raise ValueError(f"invalid range for {section}")
        # The generated ARM9 LCF uses ALIGNALL(4) between BSS inputs.
        if module == "main" and section == ".bss" and (start.addr % 4 or end.addr % 4):
            raise ValueError("main BSS ranges must begin and end on a linker word boundary")
        ranges[section] = start.addr, end.addr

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
        replaced = set()
        extending = False
        for block in blocks[1:]:
            old = section_ranges(block)
            heading = block.splitlines()[0]
            if heading == f"{rel}:" and old == ranges:
                print(f"{rel} already registered")
                return
            if set(old) == {".text"} and prior.get(heading) == old[".text"]:
                replaced.add(heading)
                continue
            if heading == f"{rel}:":
                if not old or any(ranges.get(kind) != span for kind, span in old.items()):
                    raise ValueError(f"{rel} is already registered with a different range")
                extending = True
                continue
            existing = Path(heading.removesuffix(":"))
            if existing.suffix in (".c", ".s") and \
                    existing.with_suffix(".o").as_posix().casefold() == object_path.as_posix().casefold():
                raise ValueError(f"object path {object_path} collides with {existing}")
            for name, (start, end) in old.items():
                if name in ranges and start < ranges[name][1] and ranges[name][0] < end:
                    raise ValueError(f"{name} overlaps {heading}")
            kept.append(block)
        if extending and replaced:
            raise ValueError("an existing grouped unit cannot replace other function sources")
        if not extending and replaced != prior.keys():
            raise ValueError("each old function must have its own registered C source")
        write_registration(path, "\n".join(kept).rstrip("\n") + "\n\n" + record)
    print(f"registered {rel} with {len(funcs)} functions")


def main(argv):
    parser = argparse.ArgumentParser(prog="match.py add-unit", description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("functions", nargs="*")
    parser.add_argument("--data-range", nargs=3, action="append", default=[],
                        metavar=("SECTION", "START_SYMBOL", "END_SYMBOL"))
    args = parser.parse_args(argv)
    try:
        register(args.source, args.functions, args.data_range)
    except (KeyError, ValueError) as exc:
        parser.error(str(exc))
    return 0
