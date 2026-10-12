#!/usr/bin/env python3
"""List function symbols that are really split-off epilogues of the previous
function: no incoming reference, and the first instruction is `add sp, sp, #N`
or `pop {..., pc}` (ARM) / `add sp, #N` or `pop {..., pc}` (Thumb).

    find_fragments.py           print candidates
    find_fragments.py --merge   fold each into the preceding function in symbols.txt
"""
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import load_symbols, module_dirs, module_image  # noqa: E402


def epilogue_start(code: bytes, off: int, mode: str) -> bool:
    if mode == "arm":
        w = struct.unpack_from("<I", code, off)[0]
        return (w & 0xFFFFF000) == 0xE28DD000 or (w & 0xFFFF8000) == 0xE8BD8000
    h = struct.unpack_from("<H", code, off)[0]
    return (h & 0xFF80) == 0xB000 or (h & 0xFF00) == 0xBD00


def main() -> int:
    merge = "--merge" in sys.argv
    syms = load_symbols()
    targets = set()
    for _, d in module_dirs():
        for line in (d / "relocs.txt").read_text().splitlines():
            m = re.search(r"to:0x([0-9a-f]+)", line)
            if m:
                targets.add(int(m.group(1), 16) & ~1)
    by_mod = {}
    for s in syms.values():
        if s.kind == "function":
            by_mod.setdefault(s.module, []).append(s)
    found = []
    for mod, fs in by_mod.items():
        base, code = module_image(mod)
        fs.sort(key=lambda s: s.addr)
        for prev, s in zip(fs, fs[1:]):
            if s.addr in targets or prev.addr + prev.size != s.addr or prev.mode != s.mode:
                continue
            if epilogue_start(code, s.addr - base, s.mode):
                found.append((mod, prev, s))
    for mod, prev, s in found:
        print(f"{mod} {s.name} size={s.size:#x} -> {prev.name}")
    if merge:
        dirs = dict(module_dirs())
        for mod, prev, s in found:
            p = dirs[mod] / "symbols.txt"
            t = p.read_text()
            t = re.sub(rf"^{prev.name} kind:function\({prev.mode},size=0x[0-9a-f]+\)",
                       f"{prev.name} kind:function({prev.mode},size={prev.size + s.size:#x})", t, flags=re.M)
            t = re.sub(rf"^{s.name} .*\n", "", t, flags=re.M)
            p.write_text(t)
    print(f"{len(found)} fragments")
    return 0


if __name__ == "__main__":
    sys.exit(main())
