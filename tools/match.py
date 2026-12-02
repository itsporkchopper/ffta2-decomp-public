#!/usr/bin/env python3
"""Per-function matching helper.

    match.py brief FUNC [SRC]     one screen: score, diff kind and its guide sections,
                                  attempts row, board posts, flagged calls, siblings
    match.py info FUNC            module, address, size, mode, source path
    match.py asm FUNC             original disassembly with symbol names
    match.py check FUNC [SRC]     compile SRC (default: its source path) and
                                  compare against the original bytes
    match.py score FUNC [SRC]     one number: instructions that differ after
                                  aligning both listings (0 = MATCH); use it
                                  to rank variants in order/permutation searches
    match.py add FUNC...          register each FUNC's source as a complete delinks file
    match.py add-unit SRC [FUNC...] [--data-range SECTION START END]
                                  verify and register contiguous functions and/or data
    match.py type-data SRC SYMBOL KIND
                                  verify and record a fixed-size DSD data kind
    match.py args FUNC [SRC]      per call: registers the ROM sets up, what the
                                  callee reads, and the draft's argument counts
    match.py diff FUNC [SRC]      kind of difference left: size, pool, registers,
                                  slots, schedule or mixed (see tools/diffkind.py)
    match.py siblings FUNC [N]    matched functions with similar callees and shape
    match.py lines FUNC [SRC]     the source lines whose instructions differ from the ROM
    match.py regs FUNC [SRC]      variables whose register the ROM uses differently
    match.py align FUNC [SRC] [--ctx N] [--regs]
                                  runs of ROM-only / ours-only instructions once registers,
                                  slots and branch offsets are ignored (structural gaps)
    match.py next [MODULE] [N]    list unmatched functions, smallest first

A function matches when every byte equals the original, except at relocation
sites, where the relocation must point to the same target address. The full
build (ninja) remains the final proof.
"""
from __future__ import annotations
import functools
import os
import re
import struct
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config/usa/arm9"
EXTRACT = ROOT / "extract/usa"
TOOLS = ROOT / "tools/bin"
MWCC_DEFAULT = "2.0/sp1p5"

sys.path.insert(0, str(ROOT / "tools"))
from configure import CC_FLAGS, compiler_overrides, include_dirs  # noqa: E402


def asm_functions() -> set[str]:
    """Names in tools/asm_functions.txt: hand-written assembly, never
    decompiled."""
    f = ROOT / "tools/asm_functions.txt"
    return {l.split("#")[0].strip() for l in f.read_text().splitlines()
            if l.split("#")[0].strip()} if f.exists() else set()


def compiler_for(func: str) -> str:
    """mwccarm version for FUNC: $MWCC if set, else tools/compiler_overrides.txt,
    else MWCC_DEFAULT."""
    return os.environ.get("MWCC") or compiler_overrides().get(func, MWCC_DEFAULT)


@dataclass
class Sym:
    name: str
    module: str  # main, itcm, dtcm, ov000..ov017
    addr: int
    size: int
    kind: str  # function / data / bss / label
    mode: str  # arm / thumb / ""


def module_dirs():
    yield "main", CONFIG
    yield "itcm", CONFIG / "itcm"
    yield "dtcm", CONFIG / "dtcm"
    for d in sorted((CONFIG / "overlays").iterdir()):
        yield d.name, d


SYM_RE = re.compile(r"^(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:0x([0-9a-f]+)")
DATA_TYPE_RE = re.compile(r"(byte|short|word)(?:\[(0x[0-9a-fA-F]+|[0-9]+)\])?")
DATA_WIDTHS = {"byte": 1, "short": 2, "word": 4}


def data_kind_size(kind: str) -> int | None:
    """Return the DSD primitive size, including zero, or None for an unknown size."""
    found = DATA_TYPE_RE.fullmatch(kind)
    if found is None:
        return None
    element, length = found.groups()
    count = int(length, 16 if length.startswith("0x") else 10) if length else 1
    size = DATA_WIDTHS[element] * count
    return size if size <= 0xffffffff else None


_SYMS: dict[str, Sym] | None = None


def load_symbols() -> dict[str, Sym]:
    global _SYMS
    if _SYMS is None:
        _SYMS = _load_symbols()
    return _SYMS


def _load_symbols() -> dict[str, Sym]:
    out = {}
    for mod, d in module_dirs():
        for line in (d / "symbols.txt").read_text().splitlines():
            m = SYM_RE.match(line)
            if not m:
                continue
            name, kind, opts, addr = m.group(1), m.group(2), m.group(3) or "", int(m.group(4), 16)
            size = (data_kind_size(opts) or 0) if kind == "data" else 0
            mode = ""
            if kind != "data":
                for o in opts.split(","):
                    if o.startswith("size="):
                        size = int(o[5:], 16)
                    elif o in ("arm", "thumb"):
                        mode = o
            out.setdefault(name, Sym(name, mod, addr, size, kind, mode))
    return out


@functools.lru_cache(maxsize=None)
def load_relocs(module: str) -> dict[int, tuple[str, int]]:
    d = dict(module_dirs())[module]
    out = {}
    for line in (d / "relocs.txt").read_text().splitlines():
        m = re.match(r"from:0x([0-9a-f]+) kind:(\w+) to:0x([0-9a-f]+)", line)
        if m:
            out[int(m.group(1), 16)] = (m.group(2), int(m.group(3), 16))
    return out


@functools.lru_cache(maxsize=None)
def load_linker_constants(module: str) -> dict[int, str]:
    path = dict(module_dirs())[module] / "relocs.txt"
    return {int(address, 16): name for address, name in re.findall(
        r"^from:0x([0-9a-f]+) kind:link_time_const\(([A-Za-z_][A-Za-z0-9_]*)\)$",
        path.read_text(), re.M)}


@functools.lru_cache(maxsize=None)
def module_image(module: str) -> tuple[int, bytes]:
    import yaml_lite
    if module == "main":
        return 0x02000000, (EXTRACT / "arm9/arm9.bin").read_bytes()
    if module in ("itcm", "dtcm"):
        base = yaml_lite.scalar(EXTRACT / f"arm9/{module}.yaml", "base_address")
        return base, (EXTRACT / f"arm9/{module}.bin").read_bytes()
    ov = int(module[2:])
    base = yaml_lite.overlay_base(EXTRACT / "arm9_overlays/overlays.yaml", ov)
    return base, (EXTRACT / f"arm9_overlays/{module}.bin").read_bytes()


def source_path(sym: Sym) -> Path:
    suffix = ".thumb.c" if sym.mode == "thumb" else ".c"
    path = ROOT / "src" / sym.module / f"{sym.name}{suffix}"
    asm = path.with_name(f"{sym.name}.s")
    if asm.exists():
        # A registered assembly source takes priority over an old C draft.
        for mod, name, start, end in registered_files():
            if mod == sym.module and name == str(asm.relative_to(ROOT)) and start <= sym.addr < end:
                return asm
        if not path.exists():
            return asm
    if not path.exists():
        # A function registered inside another function's file.
        for mod, name, start, end in registered_files():
            if mod == sym.module and start <= sym.addr < end and (ROOT / name).exists():
                return ROOT / name
    return path


# --------------------------------------------------------------------------
# Minimal ELF32 reader for mwcc output.

def read_elf(path: Path):
    data = path.read_bytes()
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    secs = []
    for i in range(shnum):
        secs.append(struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize))
    shstr = secs[shstrndx]
    name = lambda off, tab: data[tab[4] + off:data.index(b"\0", tab[4] + off)].decode()
    sections = [dict(name=name(s[0], shstr), type=s[1], flags=s[2], off=s[4], size=s[5], link=s[6], info=s[7],
                     align=s[8], entsize=s[9]) for s in secs]
    symtab = next(s for s in sections if s["type"] == 2)
    strtab = sections[symtab["link"]]
    syms = []
    for i in range(symtab["size"] // 16):
        st_name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", data, symtab["off"] + i * 16)
        nm = data[strtab["off"] + st_name:data.index(b"\0", strtab["off"] + st_name)].decode()
        syms.append(dict(name=nm, value=value, size=size, bind=info >> 4, type=info & 15, shndx=shndx))
    relocs = {}
    for s in sections:
        if s["type"] not in (4, 9):
            continue
        target = s["info"]
        ent = 12 if s["type"] == 4 else 8
        for i in range(s["size"] // ent):
            off, info = struct.unpack_from("<II", data, s["off"] + i * ent)
            addend = struct.unpack_from("<i", data, s["off"] + i * ent + 8)[0] if ent == 12 else None
            relocs.setdefault(target, []).append((off, info & 0xFF, syms[info >> 8], addend))
    return data, sections, syms, relocs


# --------------------------------------------------------------------------

def compile_src(src: Path, out: Path, mwcc: str, thumb: bool, extra: tuple = ()) -> tuple[bool, str]:
    cc = TOOLS / "mwccarm" / mwcc / "mwccarm.exe"
    flags = " ".join(CC_FLAGS).split() + [x for d in include_dirs() for x in ("-i", str(ROOT / d))] + list(extra)
    if thumb:
        flags.append("-thumb")
    cmd = [str(TOOLS / "wibo"), str(cc), *flags, "-c", str(src), "-o", str(out)]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    return r.returncode == 0 and out.exists(), (r.stdout + r.stderr).strip()


def assemble_src(src: Path, out: Path, mwcc: str) -> tuple[bool, str]:
    """Assemble a .s the way the build's mwasm rule does (tools/configure.py)."""
    cmd = [str(TOOLS / "wibo"), str(TOOLS / "mwccarm" / mwcc / "mwasmarm.exe"), "-proc", "arm5te",
           str(src), "-o", str(out)]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    return r.returncode == 0 and out.exists(), (r.stdout + r.stderr).strip()


@functools.lru_cache(maxsize=64)
def objdump_words(code: bytes, base: int, thumb: bool) -> list[str]:
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f:
        f.write(code)
        p = f.name
    # -z: keep runs of zero words (objdump otherwise collapses them to "..."),
    # which shifted the side-by-side listing after a pool of zeros.
    args = ["arm-none-eabi-objdump", "-D", "-z", "-b", "binary", "-m", "armv5te", f"--adjust-vma=0x{base:x}"]
    if thumb:
        args.append("-Mforce-thumb")
    out = subprocess.run(args + [p], capture_output=True, text=True).stdout
    os.unlink(p)
    lines = []
    for l in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+([0-9a-f ]+?)\s{2,}(.*)", l)
        if m:
            lines.append((int(m.group(1), 16), m.group(3).split(";")[0].strip()))
    return lines


# R_ARM_PC24, THM_CALL, CALL, JUMP24, THM_JUMP24, XPC25, THM_XPC22
BRANCH_RELOCS = {1, 10, 28, 29, 30, 15, 16}


THUMB_BRANCH_RELOCS = {10, 30, 16}


def rom_branch(code: bytes, off: int, addr: int, thumb: bool) -> tuple[int, int] | None:
    """(target, kind) of the b/bl/blx at code[off:], else None. kind is what a
    relocation leaves alone: the condition and b-or-call; bl and blx count as
    the same call, the linker picks between them."""
    if thumb:
        if off + 4 > len(code):
            return None
        h1, h2 = struct.unpack_from("<HH", code, off)
        if h1 >> 11 != 0x1E or h2 >> 11 not in (0x1F, 0x1D):
            return None
        hi = (h1 & 0x7FF) - 0x800 if h1 & 0x400 else h1 & 0x7FF
        tgt = addr + 4 + (hi << 12) + ((h2 & 0x7FF) << 1)
        return (tgt & ~3 if h2 >> 11 == 0x1D else tgt), 0xEB
    if off + 4 > len(code):
        return None
    w, = struct.unpack_from("<I", code, off)
    if w >> 25 & 7 != 5:
        return None
    disp = (w & 0xFFFFFF) - 0x1000000 if w & 0x800000 else w & 0xFFFFFF
    if w >> 28 == 15:
        return addr + 8 + disp * 4 + (w >> 24 & 1) * 2, 0xEB
    return addr + 8 + disp * 4, w >> 24


def target_address(sym_name: str, syms: dict[str, Sym]) -> int | None:
    if sym_name in syms:
        return syms[sym_name].addr
    m = re.search(r"([0-9a-f]{8})$", sym_name)
    return int(m.group(1), 16) if m else None


def compile_many(srcs: list[Path], outdir: Path, mwcc: str, thumb: bool) -> dict[Path, Path]:
    """Compile several sources in one mwccarm process (-nofail: a file with
    errors does not stop the others). Returns source -> object for the files
    that compiled; objects land in outdir. The code, data and relocations are
    identical to compiling each file on its own (checked on 27 search
    variants), and it takes about a third of the time per file."""
    cc = TOOLS / "mwccarm" / mwcc / "mwccarm.exe"
    flags = " ".join(CC_FLAGS).split() + [x for d in include_dirs() for x in ("-i", str(ROOT / d))]
    if thumb:
        flags.append("-thumb")
    given = list(srcs)
    srcs = [Path(x).resolve() for x in srcs]
    outdir = Path(outdir).resolve()
    for src in srcs:
        (outdir / (src.stem + ".o")).unlink(missing_ok=True)
    subprocess.run([str(TOOLS / "wibo"), str(cc), *flags, "-nofail", "-c", *map(str, srcs)],
                   capture_output=True, text=True, cwd=outdir)
    out = {}
    for orig, src in zip(given, srcs):
        o = outdir / (src.stem + ".o")
        if o.exists():
            out[orig] = o
    return out


_CHECK_CACHE: dict = {}  # (func, path, source hash, mwcc, quiet) -> (result, printed text); last few only


def check(func: str, src: Path | None, mwcc: str, quiet: bool = False, obj: Path | None = None) -> bool:
    """Compile src (or use the already compiled obj) and compare with the ROM.
    Repeated calls on an unchanged source in one process reuse the result."""
    import contextlib
    import hashlib
    import io
    key = None
    if obj is None:
        path = src or (source_path(load_symbols()[func]) if func in load_symbols() else None)
        if path is not None and Path(path).exists():
            key = (func, str(path), hashlib.sha1(Path(path).read_bytes()).hexdigest(), mwcc, quiet)
            if key in _CHECK_CACHE:
                res, text = _CHECK_CACHE[key]
                sys.stdout.write(text)
                return res
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        res = _check(func, src, mwcc, quiet, obj)
    sys.stdout.write(buf.getvalue())
    if key is not None:
        if len(_CHECK_CACHE) >= 8:
            _CHECK_CACHE.pop(next(iter(_CHECK_CACHE)))
        _CHECK_CACHE[key] = (res, buf.getvalue())
    return res


def _check(func: str, src: Path | None, mwcc: str, quiet: bool = False, obj: Path | None = None) -> bool:
    syms = load_symbols()
    if func not in syms:
        sys.exit(f"unknown symbol {func}")
    sym = syms[func]
    src = src or source_path(sym)
    assembly = src.suffix == ".s"
    if not src.exists():
        sys.exit(f"no source at {src}")
    base, image = module_image(sym.module)
    orig = image[sym.addr - base:sym.addr - base + sym.size]
    orig_relocs = load_relocs(sym.module)
    linker_constants = load_linker_constants(sym.module)

    if obj is not None:
        data, sections, osyms, relocs = read_elf(obj)
    else:
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp) / "out.o"
            if src.suffix == ".s":
                ok, msg = assemble_src(src, out, MWCC_DEFAULT)
            else:
                ok, msg = compile_src(src, out, mwcc, sym.mode == "thumb")
            if not ok:
                print("COMPILE ERROR\n" + msg)
                return False
            data, sections, osyms, relocs = read_elf(out)

    fsym = next((s for s in osyms if s["name"] == func and s["shndx"] not in (0, 0xFFF1)), None)
    if fsym is None:
        print(f"FAIL: {src.name} does not define {func}")
        return False
    sec_idx = fsym["shndx"]
    sec = sections[sec_idx]
    start = fsym["value"] & ~1
    # Function + trailing constant pool: up to the next function symbol in the section.
    if fsym["size"]:
        end = start + fsym["size"]
    else:
        nexts = sorted(s["value"] & ~1 for s in osyms if s["shndx"] == sec_idx and s["type"] == 2
                       and not s["name"].startswith("$") and (s["value"] & ~1) > start)
        end = nexts[0] if nexts else sec["size"]
    ours = bytearray(data[sec["off"] + start:sec["off"] + end])
    ok = True
    problems = []
    if len(ours) != len(orig):
        problems.append(f"size {len(ours):#x} != original {len(orig):#x}")
        ok = False

    if assembly:
        if fsym["bind"] != 1 or fsym["type"] != 2 or fsym["size"] != sym.size:
            problems.append("assembly entry must be a global function with its exact explicit size")
            ok = False
        mappings = [s for s in osyms if s["shndx"] == sec_idx and s["value"] <= start
                    and s["name"] in ("$a", "$t", "$d")]
        expected_mode = "$t" if sym.mode == "thumb" else "$a"
        if not mappings or max(mappings, key=lambda s: s["value"])["name"] != expected_mode \
                or (sym.mode == "arm" and fsym["value"] & 1):
            problems.append(f"assembly entry does not have the original {sym.mode} instruction mode")
            ok = False
        defined = {s["name"]: s for s in osyms if s["shndx"] not in (0, 0xFFF1)}
        for inner in syms.values():
            if inner.module != sym.module or not sym.addr < inner.addr < sym.addr + sym.size:
                continue
            found = defined.get(inner.name)
            if found is None or found["shndx"] != sec_idx or found["bind"] != 1 \
                    or (found["value"] & ~1) != start + inner.addr - sym.addr:
                problems.append(f"assembly must export {inner.name} at its original section offset")
                ok = False
        for index, section in enumerate(sections):
            if index != sec_idx and section.get("flags", 0) & 2 and section["size"]:
                problems.append(f"assembly has an extra allocated section {section['name']}")
                ok = False
        lo, hi = assembly_bounds(sym)
        expected_start = sym.addr - lo
        if start != expected_start or sec["size"] != hi - lo:
            problems.append(f"assembly .text range or function offset differs from {lo:#x}..{hi:#x}")
            ok = False
        else:
            text = data[sec["off"]:sec["off"] + sec["size"]]
            original_text = image[lo - base:hi - base]
            tail = expected_start + sym.size
            if text[:expected_start] != original_text[:expected_start] or text[tail:] != original_text[tail:]:
                problems.append("assembly padding differs from the original")
                ok = False
        if any(not start <= off < start + sym.size for off, _, _, _ in relocs.get(sec_idx, [])):
            problems.append("assembly padding contains a relocation")
            ok = False

    our_rel = {off - start: (rtype, s, addend) for off, rtype, s, addend in relocs.get(sec_idx, [])
               if start <= off < end}
    n = min(len(ours), len(orig))
    step = 2 if sym.mode == "thumb" else 4
    bad_offsets = set()
    if assembly:
        for addr, (kind, _) in orig_relocs.items():
            if not sym.addr <= addr < sym.addr + sym.size:
                continue
            off = addr - sym.addr
            relocation = our_rel.get(off)
            if relocation is None:
                problems.append(f"{addr:#x}: original {kind} relocation is missing from the assembly object")
                bad_offsets.add(off)
            elif (kind == "load" and relocation[0] != 2) or ("call" in kind and (
                    relocation[0] not in (THUMB_BRANCH_RELOCS if sym.mode == "thumb" else BRANCH_RELOCS - THUMB_BRANCH_RELOCS))):
                problems.append(f"{addr:#x}: assembly relocation kind differs from original {kind}")
                bad_offsets.add(off)
    for off in range(0, n, step):
        addr = sym.addr + off
        linker_name = linker_constants.get(addr)
        if linker_name is not None:
            relocation = our_rel.get(off)
            if relocation is None or relocation[0] != 2 or relocation[1]["shndx"] != 0 \
                    or relocation[1]["name"] != linker_name or off + 4 > n:
                problems.append(f"{addr:#x}: expected an absolute relocation to linker symbol {linker_name}")
                bad_offsets.add(off)
            else:
                addend = relocation[2]
                if addend is None:
                    addend, = struct.unpack_from("<I", ours, off)
                if addend != 0:
                    problems.append(f"{addr:#x}: unexpected addend for linker symbol {linker_name}")
                    bad_offsets.add(off)
            continue
        if sym.mode == "thumb" and addr - 2 in linker_constants:
            continue
        if sym.mode == "thumb" and off - 2 in our_rel and our_rel[off - 2][0] in THUMB_BRANCH_RELOCS:
            continue  # the branch check above includes both halfwords
        if off in our_rel:
            rtype, rs, addend = our_rel[off]
            if assembly:
                if rs["shndx"] == sec_idx:
                    tgt = sym.addr + rs["value"] - start
                elif rs["shndx"] == 0 and rs["name"] in syms:
                    tgt = syms[rs["name"]].addr
                elif rs["shndx"] == 0 and re.fullmatch(r"abs_[0-9a-f]{8}", rs["name"]) and rtype == 2:
                    tgt = int(rs["name"][4:], 16)
                else:
                    tgt = None
                    problems.append(f"{addr:#x}: assembly target {rs['name']} is not a config symbol, local label or supported absolute symbol")
                    bad_offsets.add(off)
            else:
                tgt = target_address(rs["name"], syms)
                if rs["shndx"] not in (0,) and rs["name"] not in syms:
                    # Local symbol in our object (e.g. a label); compare bytes.
                    tgt = None
                    if rs["shndx"] == sec_idx:
                        tgt = sym.addr + rs["value"] - start
            # Data loads carry an offset in the addend; branches the offset less the PC bias.
            if tgt is not None and addend is not None:
                tgt += addend
                if rtype in BRANCH_RELOCS:
                    tgt += 4 if rtype in THUMB_BRANCH_RELOCS else 8
            o = orig_relocs.get(addr)
            if rtype in BRANCH_RELOCS and tgt is not None:
                rb = rom_branch(orig, off, addr, sym.mode == "thumb")
                mine = rom_branch(bytes(ours), off, addr, sym.mode == "thumb")
                if rb is None or mine is None or rb[1] != mine[1]:
                    problems.append(f"{addr:#x}: a different kind of branch to {rs['name']} than the original's")
                    bad_offsets.add(off)
                elif assembly and sym.mode == "arm":
                    # mwldarm converts BL to BLX for a Thumb target, but keeps
                    # an explicit BLX to an ARM target, which changes execution mode.
                    target = syms.get(rs["name"])
                    target_mode = target.mode if target else ""
                    if target and not target_mode:
                        owner = next((s for s in syms.values() if s.module == target.module
                                      and s.kind == "function" and s.addr <= tgt < s.addr + s.size), None)
                        target_mode = owner.mode if owner else ""
                    word, = struct.unpack_from("<I", ours, off)
                    if target_mode == "arm" and word >> 28 == 15:
                        problems.append(f"{addr:#x}: explicit BLX targets ARM function {rs['name']}")
                        bad_offsets.add(off)
                if o is None and rb is not None and mine is not None and rb[1] == mine[1]:
                    # relocs.txt records calls, not a plain b to another function:
                    # the ROM instruction's own target stands in.
                    o = ("branch", rb[0])
            if tgt is None and rs["shndx"] == 0:
                # External name the ROM symbol tables do not define: the link would fail.
                problems.append(f"{addr:#x}: {rs['name']} is not a symbol in config/**/symbols.txt")
                bad_offsets.add(off)
            elif tgt is None:
                if ours[off:off + step] != orig[off:off + step] and o is None:
                    bad_offsets.add(off)
            elif o is None and re.fullmatch(r"abs_[0-9a-f]{8}", rs["name"]) and rtype == 2 \
                    and struct.unpack_from("<I", orig, off)[0] == tgt:
                pass  # absolute symbol defined by tools/lcf_abs.py: links to the same word
            elif o is None:
                problems.append(f"{addr:#x}: we relocate to {rs['name']}, original has no relocation")
                bad_offsets.add(off)
            elif o[1] != tgt:
                problems.append(f"{addr:#x}: we point to {rs['name']} ({tgt:#x}), original to {o[1]:#x}")
                bad_offsets.add(off)
            # Thumb BL spans two halfwords.
            if sym.mode == "thumb":
                bad_offsets.discard(off + 2)
        else:
            if addr in orig_relocs and sym.mode == "thumb" and (addr - 2) in orig_relocs:
                continue
            if ours[off:off + step] != orig[off:off + step]:
                if addr in orig_relocs:
                    problems.append(f"{addr:#x}: original relocates to {orig_relocs[addr][1]:#x}, we don't")
                bad_offsets.add(off)
    if bad_offsets:
        ok = False
    if ok:
        print(f"MATCH {func} ({len(orig):#x} bytes)")
        return True
    print(f"NO MATCH {func}: {len(bad_offsets)} differing units")
    for p in problems[:20]:
        print("  " + p)
    if not quiet:
        a = objdump_words(bytes(orig), sym.addr, sym.mode == "thumb")
        b = objdump_words(bytes(ours), sym.addr, sym.mode == "thumb")
        print(f"{'original':<44} | ours")
        for i in range(max(len(a), len(b))):
            la = a[i][1] if i < len(a) else ""
            lb = b[i][1] if i < len(b) else ""
            off = (a[i][0] if i < len(a) else b[i][0]) - sym.addr
            mark = "!" if off in bad_offsets else " "
            print(f"{mark}{off:4x} {la:<38} | {lb}")
    return False


def build_asm_ref(ref: Path) -> None:
    """Disassemble the whole ROM into `ref` with the current symbol names.
    dsd dis skips code a delinks.txt file entry covers, so it runs on a copy
    of the config whose delinks.txt files keep only their section headers."""
    import shutil
    # Same depth as config/usa/arm9: config.yaml's paths are relative.
    tmp = ROOT / "extern" / f"asm_ref_config.{os.getpid()}" / "arm9"
    shutil.rmtree(tmp.parent, ignore_errors=True)
    tmp.parent.mkdir(parents=True)
    shutil.copytree(CONFIG, tmp)
    for d in tmp.rglob("delinks.txt"):
        head = []
        for line in d.read_text().splitlines():
            if line and not line[0].isspace():
                break
            head.append(line)
        d.write_text("\n".join(head).rstrip("\n") + "\n")
    out = ref.with_name(ref.name + ".new")
    shutil.rmtree(out, ignore_errors=True)
    subprocess.run([str(TOOLS / "dsd"), "dis", "--config-path", str(tmp / "config.yaml"),
                    "--asm-path", str(out), "--ual"], check=True, capture_output=True)
    shutil.rmtree(tmp.parent, ignore_errors=True)
    out.rename(ref)


def asm_lines(func: str) -> list[str] | None:
    """The function's reference disassembly lines, or None if not found."""
    ref = ROOT / "build/asm_ref"
    if not ref.exists():
        build_asm_ref(ref)
    pat = re.compile(rf"^\s+(arm|thumb)_func_start {re.escape(func)}$")
    for f in sorted(ref.glob("*.s")):
        lines = f.read_text().splitlines()
        for i, l in enumerate(lines):
            if pat.match(l):
                j = i
                while j < len(lines) and not re.match(rf"^\s+(arm|thumb)_func_end {re.escape(func)}$", lines[j]):
                    j += 1
                return lines[i:j + 1]
    return None


def show_asm(func: str):
    syms = load_symbols()
    syms.get(func) or sys.exit(f"unknown symbol {func}")
    lines = asm_lines(func)
    if lines is None:
        sys.exit(f"{func} not found in {ROOT / 'build/asm_ref'}")
    print("\n".join(lines))


DELINK_FILE_RE = re.compile(r"^(\S.*):$")


DELINK_TEXT_RE = re.compile(r"^\s+\.text\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)")


def registered_files():
    """Yield (module, source path, text start, text end) per delinks.txt entry."""
    for mod, d in module_dirs():
        name = None
        for line in (d / "delinks.txt").read_text().splitlines():
            m = DELINK_FILE_RE.match(line)
            if m:
                name = m.group(1)
                continue
            m = DELINK_TEXT_RE.match(line)
            if m and name:
                yield mod, name, int(m.group(1), 16), int(m.group(2), 16)
                name = None


def grouped_c_sources() -> dict[str, list[str]]:
    """Registered C translation units whose text spans several functions."""
    syms = load_symbols()
    groups = {}
    for module, path, start, end in registered_files():
        if not path.endswith(".c"):
            continue
        primary = syms.get(Path(path).name.split(".")[0])
        if primary and primary.addr == start and primary.addr + primary.size == end:
            continue
        members = [sym.name for sym in syms.values()
                   if sym.kind == "function" and sym.module == module and start <= sym.addr < end]
        if len(members) > 1:
            groups[path] = members
    return groups


def matched_functions() -> set[str]:
    """Functions with a registered source: the file's own name, plus every
    function inside the .text range of a file that holds more than one
    (src/main/MenuGraphics_UpdateSubDisplayTransitionState.c
    holds MenuGraphics_UploadSubObjPaletteWithConditionalRelease too)."""
    done = set()
    wide = []
    syms = load_symbols()
    for mod, name, start, end in registered_files():
        func = Path(name).name.split(".")[0]
        s = syms.get(func)
        if s is not None:
            done.add(func)
        if s is None or s.addr != start or s.addr + s.size != end:
            wide.append((mod, start, end))
    if wide:
        for s in syms.values():
            if s.kind == "function" and any(m == s.module and a <= s.addr < e for m, a, e in wide):
                done.add(s.name)
    return done


def assembly_bounds(sym: Sym) -> tuple[int, int]:
    """Word-aligned .text envelope required by the linker's ALIGNALL(4)."""
    return sym.addr & ~3, (sym.addr + sym.size + 3) & ~3


def own_object_problem(sym: Sym, assembly: bool = False) -> str | None:
    """Why SYM cannot own a .text object. Assembly may include original
    padding halfwords outside its function label and .size, but must not
    consume another symbol, registered source, or relocation."""
    end = sym.addr + sym.size
    if not assembly:
        if sym.addr % 4:
            return f"it starts at {sym.addr:#x}, not on a 4-byte boundary"
        base, image = module_image(sym.module)
        if end % 4 and any(image[end - base:((end + 3) & ~3) - base]):
            return f"it ends at {end:#x} and the bytes up to the 4-byte boundary are not zero padding"
        return None
    unit = 2 if sym.mode == "thumb" else 4
    if sym.addr % unit or sym.size % unit:
        return f"its address or size is not aligned to its {unit}-byte instruction width"
    lo, hi = assembly_bounds(sym)
    base, image = module_image(sym.module)
    if lo < base or hi > base + len(image):
        return "its aligned assembly envelope extends outside the module image"

    def padding_overlap(start, finish):
        return (start < sym.addr and finish > lo) or (start < hi and finish > end)

    for other in load_symbols().values():
        if other.module == sym.module and other.name != sym.name and padding_overlap(
                other.addr, other.addr + max(1, other.size)):
            return f"its aligned assembly padding overlaps symbol {other.name}"
    for addr, (kind, _) in load_relocs(sym.module).items():
        width = 4 if kind == "load" or "call" in kind else 2
        if padding_overlap(addr, addr + width):
            return f"its aligned assembly padding overlaps relocation at {addr:#x}"
    own = f"src/{sym.module}/{sym.name}.s"
    for mod, name, start, finish in registered_files():
        if mod == sym.module and name != own and padding_overlap(start, finish):
            return f"its aligned assembly padding overlaps registered source {name}"
    return None


def add(func: str, mwcc: str = MWCC_DEFAULT, src: Path | None = None):
    syms = load_symbols()
    sym = syms[func]
    src = src or source_path(sym)
    if not src.exists():
        sys.exit(f"no source at {src}")
    if not check(func, src, mwcc, quiet=True):
        sys.exit(f"refusing to register {func}: it does not match")
    assembly = src.suffix == ".s"
    if assembly:
        why = own_object_problem(sym, assembly=True)
        if why:
            sys.exit(f"refusing to register {func}: {why}")
    lo, hi = assembly_bounds(sym) if assembly else (sym.addr, sym.addr + sym.size)
    d = dict(module_dirs())[sym.module]
    path = d / "delinks.txt"
    import fcntl
    lock = open(ROOT / "build" / ".delinks.lock", "w")
    fcntl.flock(lock, fcntl.LOCK_EX)
    text = path.read_text()
    rel = src.relative_to(ROOT)
    if f"{rel}:" in text:
        print(f"{rel} already registered")
        return
    for mod, name, start, end in registered_files():
        if mod == sym.module and lo < end and start < hi:
            sys.exit(f"{func} overlaps {name}, a registered file; "
                     "its delinks entry is kept by hand")
    if not text.endswith("\n"):
        text += "\n"
    text += f"\n{rel}:\n    complete\n    .text       start:0x{lo:08x} end:0x{hi:08x}\n"
    path.write_text(text)
    print(f"registered {rel}")


def remove(func: str):
    syms = load_symbols()
    sym = syms[func]
    rel = source_path(sym).relative_to(ROOT)
    path = dict(module_dirs())[sym.module] / "delinks.txt"
    import fcntl
    lock = open(ROOT / "build" / ".delinks.lock", "w")
    fcntl.flock(lock, fcntl.LOCK_EX)
    blocks = re.split(r"\n(?=\S)", path.read_text())
    for b in blocks:
        if b.startswith(f"{rel}:") and len([l for l in b.splitlines()[1:] if l.strip().startswith(".")]) > 1:
            sys.exit(f"{rel} owns more than .text (data the file defines): "
                     "its delinks entry is kept by hand, not by add/remove")
    kept = [b for b in blocks if not b.startswith(f"{rel}:")]
    if len(kept) == len(blocks):
        print(f"{rel} not registered")
        return
    path.write_text("\n".join(kept).rstrip("\n") + "\n")
    print(f"unregistered {rel}")


def next_unmatched(module: str | None, count: int):
    syms = load_symbols()
    done = matched_functions()
    funcs = [s for s in syms.values() if s.kind == "function" and s.name not in done
             and (module is None or s.module == module)]
    funcs.sort(key=lambda s: (s.size, s.addr))
    for s in funcs[:count]:
        print(f"{s.name} {s.module} {s.addr:#010x} size={s.size:#x} {s.mode}")


def _norm_insn(x: str) -> str:
    x = re.sub(r"\s*@ 0x[0-9a-f]+", "", x)
    x = re.sub(r"\b(b[a-z]*)\s+0x[0-9a-f]+", r"\1 T", x)
    return re.sub(r"\[pc, #\d+\]", "[pc]", x)


def score(func: str, src: Path | None, mwcc: str) -> int:
    """Aligned diff size; 0 for a match, 99999 if it does not compile."""
    return score_detail(func, src, mwcc)[0]


def score_detail(func: str, src: Path | None, mwcc: str, obj: Path | None = None) -> tuple[int, int]:
    """(score, our size minus original size in bytes); obj: an already compiled src."""
    import contextlib
    import difflib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = check(func, src, mwcc, obj=obj)
    if ok:
        return 0, 0
    out = buf.getvalue()
    if out.startswith("COMPILE ERROR") or "does not define" in out:
        return 99999, 0
    m = re.search(r"size (0x[0-9a-f]+) != original (0x[0-9a-f]+)", out)
    size_delta = int(m.group(1), 16) - int(m.group(2), 16) if m else 0
    left, right = [], []
    for line in out.splitlines():
        m = re.match(r"^[! ]\s*[0-9a-f]+ (.*?)\s*\| ?(.*)$", line)
        if m:
            a, b = m.group(1).strip(), m.group(2).strip()
            if line.startswith(" ") and a:
                # Pool words check accepted via relocation: ours disassembles blank.
                b = a
            if a:
                left.append(_norm_insn(a))
            if b:
                right.append(_norm_insn(b))
    sm = difflib.SequenceMatcher(None, left, right, autojunk=False)
    diff = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")
    # Relocations pointing at the wrong target do not show up as text diffs.
    return max(1, diff + out.count("we point to")), size_delta


def main(argv):
    if len(argv) < 1:
        print(__doc__)
        return 2
    op = argv[0]
    mwcc = compiler_for(argv[1]) if len(argv) > 1 else MWCC_DEFAULT
    if op == "info":
        s = load_symbols()[argv[1]]
        print(f"{s.name} module={s.module} addr={s.addr:#010x} size={s.size:#x} mode={s.mode} "
              f"src={source_path(s).relative_to(ROOT)}")
    elif op == "regs":
        import regvars
        return regvars.report(argv[1], Path(argv[2]) if len(argv) > 2 else None, mwcc)
    elif op == "align":
        import align
        rest = argv[2:]
        ctx = int(rest[rest.index("--ctx") + 1]) if "--ctx" in rest else 2
        pos = [a for k, a in enumerate(rest) if not a.startswith("--") and (k == 0 or rest[k - 1] != "--ctx")]
        return align.report(argv[1], Path(pos[0]) if pos else None, mwcc, ctx, "--regs" in rest)
    elif op == "lines":
        import srclines
        return srclines.report(argv[1], Path(argv[2]) if len(argv) > 2 else None, mwcc)
    elif op == "brief":
        import brief
        brief.report(argv[1], Path(argv[2]) if len(argv) > 2 else None)
    elif op == "asm":
        show_asm(argv[1])
    elif op == "check":
        return 0 if check(argv[1], Path(argv[2]) if len(argv) > 2 else None, mwcc) else 1
    elif op == "score":
        print(score(argv[1], Path(argv[2]) if len(argv) > 2 else None, mwcc))
    elif op == "add":
        for name in argv[1:]:
            add(name, compiler_for(name))
    elif op == "add-unit":
        import matchunit
        return matchunit.main(argv[1:])
    elif op == "type-data":
        import matchunit
        return matchunit.type_data_main(argv[1:])
    elif op == "remove":
        remove(argv[1])
    elif op == "diff":
        import diffkind
        diffkind.report(argv[1], Path(argv[2]) if len(argv) > 2 else None, mwcc)
    elif op == "siblings":
        import siblings
        siblings.report(argv[1], int(argv[2]) if len(argv) > 2 else 8)
    elif op == "args":
        import callargs
        callargs.report(argv[1], Path(argv[2]) if len(argv) > 2 else None)
    elif op == "next":
        next_unmatched(argv[1] if len(argv) > 1 else None, int(argv[2]) if len(argv) > 2 else 20)
    else:
        print(__doc__)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
