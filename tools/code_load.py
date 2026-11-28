#!/usr/bin/env python3
"""Register verified ARM code pointer literals that dsd missed.

    code_load.py MODULE --load SITE OWNER OFFSET LABEL [--load ...]

SITE is the address of the literal word in the original module. OWNER is
the ARM function containing the destination at OFFSET bytes from its entry.
LABEL is the corresponding entry point exported by the owner's source.

Checks the original word against the requested destination before recording
the label and relocation. Reapplying the same records is safe.
"""
from __future__ import annotations

import argparse
import fcntl
import re
import struct
import sys

import match

SYMBOL_ADDRESS = re.compile(r"\baddr:0x([0-9a-f]+)")
RELOC_ADDRESS = re.compile(r"^from:0x([0-9a-f]+)\b")


def insert_record(lines, pattern, address, record):
    for index, line in enumerate(lines):
        found = pattern.search(line)
        if found and int(found[1], 16) > address:
            lines.insert(index, record)
            return
    lines.append(record)


def annotate(symbols_text, relocs_text, module, base, image, loads):
    symbols, relocs = symbols_text.splitlines(), relocs_text.splitlines()
    entries = {m[1]: m for line in symbols if (m := match.SYM_RE.match(line))}
    existing = {int(m[1], 16): line for line in relocs if (m := RELOC_ADDRESS.match(line))}
    for site, owner, offset, label in loads:
        if not re.fullmatch(r"[A-Za-z_]\w*", label, re.ASCII):
            raise ValueError(f"invalid label {label}")
        function = entries.get(owner)
        if function is None or function[2] != "function" or "arm" not in function[3].split(","):
            raise ValueError(f"{owner} is not an ARM function in {module}")
        size = re.search(r"(?:^|,)size=0x([0-9a-f]+)", function[3])
        if size is None or offset % 4 or not 0 < offset < int(size[1], 16):
            raise ValueError(f"{owner}+{offset:#x} is not an aligned interior address")
        target = int(function[4], 16) + offset
        if site % 4 or not base <= site <= base + len(image) - 4:
            raise ValueError(f"{site:#010x} is not an aligned word in {module}")
        literal, = struct.unpack_from("<I", image, site - base)
        if literal != target:
            raise ValueError(f"{site:#010x} contains {literal:#010x}, expected {target:#010x}")

        symbol = f"{label} kind:label(arm) addr:{target:#010x}"
        if label in entries and entries[label][0] != symbol:
            raise ValueError(f"{label} is already defined differently")
        if label not in entries:
            if any(int(entry[4], 16) == target for entry in entries.values()):
                raise ValueError(f"{target:#010x} is already named")
            insert_record(symbols, SYMBOL_ADDRESS, target, symbol)
            entries[label] = match.SYM_RE.match(symbol)

        relocation = f"from:{site:#010x} kind:load to:{target:#010x} module:{module}"
        if site in existing and existing[site] != relocation:
            raise ValueError(f"{site:#010x} already has a relocation")
        if site not in existing:
            insert_record(relocs, RELOC_ADDRESS, site, relocation)
            existing[site] = relocation
    return "\n".join(symbols) + "\n", "\n".join(relocs) + "\n"


def main():
    dirs = dict(match.module_dirs())
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("module", choices=dirs)
    parser.add_argument("--load", action="append", required=True, nargs=4, metavar=("SITE", "OWNER", "OFFSET", "LABEL"))
    args = parser.parse_args()
    try:
        loads = [(int(site, 0), owner, int(offset, 0), label) for site, owner, offset, label in args.load]
        base, image = match.module_image(args.module)
        symbols = dirs[args.module] / "symbols.txt"
        relocs = dirs[args.module] / "relocs.txt"
        with (match.ROOT / "build" / ".delinks.lock").open("a") as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            before = (symbols.read_text(), relocs.read_text())
            after = annotate(*before, args.module, base, image, loads)
            for path, old, new in zip((symbols, relocs), before, after):
                if old != new:
                    path.write_text(new)
    except ValueError as exc:
        parser.error(str(exc))
    print(f"verified {len(loads)} code loads in {args.module}")


if __name__ == "__main__":
    main()
