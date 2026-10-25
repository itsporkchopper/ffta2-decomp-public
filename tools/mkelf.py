#!/usr/bin/env python3
"""Build ELF images of the original code with every known symbol, for
disassemblers and decompilers (Ghidra through REA, Hopper, IDA).

    mkelf.py [OVERLAY...]     default: main plus every overlay

Writes build/elf/main.elf (main, ITCM, DTCM) and build/elf/ovNNN.elf (the same
plus that overlay, so calls into main resolve). Code bytes come from the
extracted ROM modules; function (Thumb ones with bit 0 set and `$t` mapping
symbols, ARM ones with `$a`), data and bss symbols come from
config/usa/arm9/**/symbols.txt. bss ranges are NOBITS sections. The build's
own arm9.o is not usable for this: its code sections are empty.
"""
from __future__ import annotations
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, load_symbols, module_dirs, module_image  # noqa: E402

OUT = ROOT / "build" / "elf"
BASE_MODULES = ["main", "itcm", "dtcm"]


def sections_for(modules: list[str], syms) -> list[dict]:
    secs = []
    for m in modules:
        base, img = module_image(m)
        end = base + len(img)
        secs.append(dict(name=f".{m}", addr=base, data=img, nobits=False, code=m != "dtcm"))
        tail = [s for s in syms if s.module == m and s.addr >= end]
        if tail:
            bss_end = max(s.addr + max(s.size, 1) for s in tail)
            secs.append(dict(name=f".{m}.bss", addr=end, size=bss_end - end, nobits=True, code=False))
    return secs


def build(modules: list[str], path: Path):
    allsyms = load_symbols().values()
    syms = [s for s in allsyms if s.module in modules]
    secs = sections_for(modules, syms)

    shstr = bytearray(b"\0")
    strtab = bytearray(b"\0")

    def name_off(tab: bytearray, n: str) -> int:
        off = len(tab)
        tab += n.encode() + b"\0"
        return off

    # Section indices: 0 null, 1..len(secs) content, then symtab, strtab, shstrtab.
    def sec_index(addr: int) -> int:
        for i, s in enumerate(secs, 1):
            size = s["size"] if s["nobits"] else len(s["data"])
            if s["addr"] <= addr < s["addr"] + size:
                return i
        return 0xFFF1  # SHN_ABS

    entries = [b"\0" * 16]
    locals_, globals_ = [], []
    for s in sorted(syms, key=lambda s: s.addr):
        idx = sec_index(s.addr)
        if s.kind == "function":
            thumb = s.mode == "thumb"
            val = s.addr | 1 if thumb else s.addr
            locals_.append(struct.pack("<IIIBBH", name_off(strtab, "$t" if thumb else "$a"), s.addr, 0, 0, 0, idx))
            globals_.append(struct.pack("<IIIBBH", name_off(strtab, s.name), val, s.size, (1 << 4) | 2, 0, idx))
        elif s.kind in ("data", "bss"):
            globals_.append(struct.pack("<IIIBBH", name_off(strtab, s.name), s.addr, s.size, (1 << 4) | 1, 0, idx))
        else:
            globals_.append(struct.pack("<IIIBBH", name_off(strtab, s.name), s.addr, 0, (1 << 4) | 0, 0, idx))
    entries += locals_ + globals_
    first_global = 1 + len(locals_)
    symtab = b"".join(entries)

    # Layout: ELF header, program headers, section data, symtab, strtab, shstrtab, section headers.
    nph = sum(1 for s in secs if not s["nobits"])
    off = 52 + 32 * nph
    for s in secs:
        if not s["nobits"]:
            off = (off + 3) & ~3
            s["off"] = off
            off += len(s["data"])
        else:
            s["off"] = off
    sym_off = (off + 3) & ~3
    str_off = sym_off + len(symtab)
    names = [name_off(shstr, s["name"]) for s in secs]
    n_symtab, n_strtab, n_shstr = name_off(shstr, ".symtab"), name_off(shstr, ".strtab"), name_off(shstr, ".shstrtab")
    shstr_off = str_off + len(strtab)
    sh_off = (shstr_off + len(shstr) + 3) & ~3
    nsec = 1 + len(secs) + 3

    out = bytearray(sh_off + 40 * nsec)
    entry = 0x02000800
    struct.pack_into("<16sHHIIIIIHHHHHH", out, 0, b"\x7fELF\x01\x01\x01" + b"\0" * 9, 2, 40, 1, entry, 52,
                     sh_off, 0x05000000, 52, 32, nph, 40, nsec, nsec - 1)
    ph = 52
    for s in secs:
        if s["nobits"]:
            continue
        flags = 5 if s["code"] else 6  # R+X or R+W
        struct.pack_into("<IIIIIIII", out, ph, 1, s["off"], s["addr"], s["addr"], len(s["data"]), len(s["data"]),
                         flags, 4)
        ph += 32
        out[s["off"]:s["off"] + len(s["data"])] = s["data"]
    out[sym_off:sym_off + len(symtab)] = symtab
    out[str_off:str_off + len(strtab)] = strtab
    out[shstr_off:shstr_off + len(shstr)] = shstr
    sh = sh_off + 40
    for s, n in zip(secs, names):
        if s["nobits"]:
            struct.pack_into("<IIIIIIIIII", out, sh, n, 8, 3, s["addr"], s["off"], s["size"], 0, 0, 4, 0)
        else:
            flags = 6 if s["code"] else 3  # ALLOC|EXEC or ALLOC|WRITE
            struct.pack_into("<IIIIIIIIII", out, sh, n, 1, flags, s["addr"], s["off"], len(s["data"]), 0, 0, 4, 0)
        sh += 40
    sym_i, str_i = 1 + len(secs), 2 + len(secs)
    struct.pack_into("<IIIIIIIIII", out, sh, n_symtab, 2, 0, 0, sym_off, len(symtab), str_i, first_global, 4, 16)
    struct.pack_into("<IIIIIIIIII", out, sh + 40, n_strtab, 3, 0, 0, str_off, len(strtab), 0, 0, 1, 0)
    struct.pack_into("<IIIIIIIIII", out, sh + 80, n_shstr, 3, 0, 0, shstr_off, len(shstr), 0, 0, 1, 0)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(out)
    print(f"{path.relative_to(ROOT)}: {len(syms)} symbols, sections {', '.join(s['name'] for s in secs)}")


def main(argv: list[str]) -> int:
    known = [m for m, _ in module_dirs() if m.startswith("ov")]
    bad = [a for a in argv if a not in known]
    if bad:
        print(f"unknown overlay(s): {' '.join(bad)}\n{__doc__}", file=sys.stderr)
        return 2
    overlays = argv or known
    build(BASE_MODULES, OUT / "main.elf")
    for ov in overlays:
        build(BASE_MODULES + [ov], OUT / f"{ov}.elf")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
