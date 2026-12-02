#!/usr/bin/env python3
"""Assembly sources for the functions that are hand-written assembly in the
original (tools/asm_functions.txt). They cannot come from C, so they are
built from mwasmarm sources, src/<module>/<func>.s (the build's mwasm rule).

    asmsrc.py gen FUNC... | --all [--force] [--prune] [--keep]
                                  write src/<module>/<func>.s from the ROM's code
    asmsrc.py check FUNC... | --all
                                  assemble the .s and compare with the ROM
                                  (match.py's comparison): MATCH or the diff
    asmsrc.py add FUNC... | --all register each .s in delinks.txt (match.py add:
                                  refuses unless check prints MATCH)
    asmsrc.py show FUNC           print the source gen would write; writes nothing

gen decodes the function's bytes from the extracted ROM image (its own ARM
and Thumb decoder, mwasmarm spelling) and takes every name from config/ by
address: symbols.txt for the function, the symbols inside it (exported as
labels) and branch targets; relocs.txt for calls and literal-pool words
(`.word symbol`, `.word symbol + 0xN`). No name is stored in this tool and
build/asm_ref is not read, so after a rename `gen --all` rewrites every source
(`--prune` deletes generated sources whose function is gone; delinks.txt
entries are renamed by whoever renames the symbols). Branches and pool loads
inside the function use local labels (.L_ADDRESS); a pc-relative load that
reads outside the function keeps its `[pc, #N]`. A call is always written
`bl`: mwldarm makes it blx for a Thumb target.

Code and data: instructions are followed from the entry, the symbols inside
the function and calls into it. A pool word is `.word`. A run of words that
nothing reaches or loads is code when every word of it decodes (dead code,
or code entered through a pointer) and `.byte` rows otherwise (inline
tables); gen names each such run.

gen assembles what it wrote and compares it with the ROM instruction by
instruction. An instruction mwasmarm rejects or encodes differently becomes
`.word 0x...` (`.short` in Thumb) with the disassembly in a comment, and gen
says so; nothing else is written as a raw word. A source is written only when
the result matches (match.py's comparison); otherwise gen removes a generated
source of that name and says why. gen overwrites only files it generated
(their first line names tools/asmsrc.py); --force overwrites a hand-written
.s as well.

The linker script aligns every object's .text to 4 bytes. A short Thumb
function keeps the original padding halfword before its label or after its
.size where needed; its delinks range is the enclosing word-aligned range.
The padding must not contain another symbol, registered source or relocation.
check validates the entire .text envelope as well as the function bytes.
--keep retains an otherwise matching source whose envelope fails that safety
check; add always refuses it.

check and add always use src/<module>/<func>.s. match.py's source_path prefers a
registered .s over a stale C draft; an unregistered .s is selected only when
there is no C source.
"""
from __future__ import annotations
import re
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import match  # noqa: E402

MARKER = "tools/asmsrc.py"
COND = ["eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le", "", "nv"]
REG = ["r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11", "r12", "sp", "lr", "pc"]
SHIFT = ["lsl", "lsr", "asr", "ror"]
DP = ["and", "eor", "sub", "rsb", "add", "adc", "sbc", "rsc", "tst", "teq", "cmp", "cmn", "orr", "mov", "bic", "mvn"]
# Names mwasmarm reads as something else than a symbol.
RESERVED = re.compile(r"(?i)^(r\d+|sp|lr|pc|ip|sl|fp|sb|[cp]\d+|[cs]psr(_\w+)?|a[1-4]|v[1-8])$")


class GenError(Exception):
    pass


# --------------------------------------------------------------------------
# Names: everything comes from config/.

_BY_ADDR: dict | None = None


def by_addr() -> dict[str, dict[int, list]]:
    """module -> address -> symbols there (functions first)."""
    global _BY_ADDR
    if _BY_ADDR is None:
        _BY_ADDR = {}
        for s in match.load_symbols().values():
            _BY_ADDR.setdefault(s.module, {}).setdefault(s.addr, []).append(s)
        for mod in _BY_ADDR.values():
            for lst in mod.values():
                lst.sort(key=lambda s: (s.kind != "function", s.name))
    return _BY_ADDR


RELOC_RE = re.compile(r"from:0x([0-9a-f]+) kind:(\w+)\S* to:0x([0-9a-f]+) module:(\w+)(?:\(([\d,]*)\))?")
_RELOCS: dict = {}


def relocs(module: str) -> dict[int, tuple[str, int, list[str]]]:
    """from address -> (kind, to address, modules the target may be in)."""
    if module not in _RELOCS:
        out = {}
        d = dict(match.module_dirs())[module]
        for line in (d / "relocs.txt").read_text().splitlines():
            m = RELOC_RE.match(line)
            if not m:
                continue
            if m.group(4) in ("overlay", "overlays"):
                mods = [f"ov{int(x):03d}" for x in m.group(5).split(",") if x]
            else:
                mods = [m.group(4)]
            out[int(m.group(1), 16)] = (m.group(2), int(m.group(3), 16), mods)
        _RELOCS[module] = out
    return _RELOCS[module]


def symbol_expr(addr: int, modules: list[str]) -> str | None:
    """`name` or `name + 0xN` for an address in one of the modules."""
    table = by_addr()
    exact = {table[mod][addr][0].name for mod in modules if table.get(mod, {}).get(addr)}
    if len(exact) > 1:
        raise GenError(f"{addr:#x} has a different name in each of {', '.join(modules)}: {', '.join(sorted(exact))}")
    if exact:
        return exact.pop()
    for mod in modules:
        below = [a for a, lst in table.get(mod, {}).items() if a < addr and lst[0].kind != "label"]
        if not below:
            continue
        s = table[mod][max(below)][0]
        # The symbol just below holds the address: a function by its size,
        # data and bss (no size in symbols.txt) up to the next symbol.
        if addr < s.addr + s.size or s.kind in ("data", "bss"):
            return f"{s.name} + 0x{addr - s.addr:x}"
    return None


# --------------------------------------------------------------------------
# Decoding. Every decoder returns the instruction text, or None when it has
# no spelling for the word (the caller then emits the raw word).

def sext(v: int, bits: int) -> int:
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def reglist(mask: int) -> str:
    parts = []
    i = 0
    while i < 16:
        if mask >> i & 1:
            j = i
            while j + 1 < 16 and mask >> (j + 1) & 1 and j + 1 < 13:
                j += 1
            if i >= 13:
                j = i
            parts.append(REG[i] if j == i else f"{REG[i]}-{REG[j]}" if j > i + 1 else f"{REG[i]}, {REG[j]}")
            i = j + 1
        else:
            i += 1
    return "{" + ", ".join(parts) + "}"


def arm_branch(w: int, addr: int):
    """(target, is call, condition) for b/bl/blx-immediate, else None."""
    if w >> 25 == 0x7D:
        return addr + 8 + sext(w & 0xFFFFFF, 24) * 4 + (w >> 24 & 1) * 2, True, 14
    if w >> 25 & 7 == 5 and w >> 28 != 15:
        return addr + 8 + sext(w & 0xFFFFFF, 24) * 4, bool(w >> 24 & 1), w >> 28
    return None


def arm_pool(w: int, addr: int):
    """(address, size) a pc-relative load reads, else None."""
    if w >> 28 == 15:
        return None
    if w & 0x0F7F0000 == 0x051F0000:  # ldr/ldrb rd, [pc, #imm]
        off = w & 0xFFF
        return addr + 8 + (off if w >> 23 & 1 else -off), 1 if w >> 22 & 1 else 4
    if w & 0x0F7F0090 == 0x015F0090 and w & 0x60:  # ldrh/ldrsb/ldrsh rd, [pc, #imm]
        off = (w >> 4 & 0xF0) | (w & 0xF)
        return addr + 8 + (off if w >> 23 & 1 else -off), 2
    return None


def op2(w: int) -> str | None:
    if w >> 25 & 1:
        rot = (w >> 8 & 15) * 2
        v = w & 0xFF
        v = ((v >> rot) | (v << (32 - rot))) & 0xFFFFFFFF
        return f"#0x{v:x}"
    rm = REG[w & 15]
    typ = w >> 5 & 3
    if w >> 4 & 1:
        if w >> 7 & 1:
            return None
        return f"{rm}, {SHIFT[typ]} {REG[w >> 8 & 15]}"
    amt = w >> 7 & 31
    if amt == 0:
        return rm if typ == 0 else f"{rm}, rrx" if typ == 3 else f"{rm}, {SHIFT[typ]} #32"
    return f"{rm}, {SHIFT[typ]} #{amt}"


def decode_arm(w: int, addr: int, label) -> str | None:
    """label(target, is_call) -> operand text for a branch target; with
    is_call None, for the address a pc-relative load reads, or None when
    that address is outside the function (the load keeps its [pc, #N])."""
    c = COND[w >> 28]
    br = arm_branch(w, addr)
    if br:
        if w >> 25 == 0x7D:
            # To a symbol it is written bl: mwldarm turns bl into blx for a
            # Thumb target but leaves a blx to an ARM target as it is.
            to = label(br[0], True)
            return f"{'blx' if to.startswith('.L_') else 'bl'} {to}"
        return f"{'bl' if br[1] else 'b'}{c} {label(br[0], br[1])}"
    if w >> 28 == 15:
        return None
    rn, rd, rs, rm = REG[w >> 16 & 15], REG[w >> 12 & 15], REG[w >> 8 & 15], REG[w & 15]
    if w & 0x0FFFFFF0 == 0x012FFF10:
        return f"bx{c} {rm}"
    if w & 0x0FFFFFF0 == 0x012FFF30:
        return f"blx{c} {rm}"
    if w & 0x0FFF0FF0 == 0x016F0F10:
        return f"clz{c} {rd}, {rm}"
    s = "s" if w >> 20 & 1 else ""
    if w & 0x0FC000F0 == 0x00000090:
        if w >> 21 & 1:
            return f"mla{c}{s} {rn}, {rm}, {rs}, {rd}"
        return f"mul{c}{s} {rn}, {rm}, {rs}" if w >> 12 & 15 == 0 else None
    if w & 0x0F8000F0 == 0x00800090:
        name = ("s" if w >> 22 & 1 else "u") + ("mlal" if w >> 21 & 1 else "mull")
        return f"{name}{c}{s} {rd}, {rn}, {rm}, {rs}"
    if w & 0x0FB00FF0 == 0x01000090:
        return f"swp{c}{'b' if w >> 22 & 1 else ''} {rd}, {rm}, [{rn}]"
    p, u, wb, ld = w >> 24 & 1, w >> 23 & 1, w >> 21 & 1, w >> 20 & 1
    sign = "" if u else "-"
    if w & 0x0E000090 == 0x00000090 and w & 0x60:
        sh = w >> 5 & 3
        if not ld and sh != 1:
            return None  # ldrd/strd
        name = ("ldr" if ld else "str") + c + {1: "h", 2: "sb", 3: "sh"}[sh]
        pool = arm_pool(w, addr)
        if pool and p and not wb and label(pool[0], None):
            return f"{name} {rd}, {label(pool[0], None)}"
        if w >> 22 & 1:
            imm = (w >> 4 & 0xF0) | (w & 0xF)
            off = f"#{sign}0x{imm:x}"
            if imm == 0 and p and u:
                return f"{name} {rd}, [{rn}]{'!' if wb else ''}"
        else:
            if w >> 8 & 15:
                return None
            off = f"{sign}{rm}"
        if p:
            return f"{name} {rd}, [{rn}, {off}]{'!' if wb else ''}"
        return None if wb else f"{name} {rd}, [{rn}], {off}"
    if w & 0x0FBF0FFF == 0x010F0000:
        return f"mrs{c} {rd}, {'spsr' if w >> 22 & 1 else 'cpsr'}"
    if w & 0x0DB0F000 == 0x0120F000 and (w >> 25 & 1 or w & 0xFF0 == 0):
        fields = "".join(ch for bit, ch in ((19, "f"), (18, "s"), (17, "x"), (16, "c")) if w >> bit & 1)
        if not fields:
            return None
        src = op2(w) if w >> 25 & 1 else rm
        return f"msr{c} {'spsr' if w >> 22 & 1 else 'cpsr'}_{fields}, {src}"
    kind = w >> 26 & 3
    if kind == 0:
        op = w >> 21 & 15
        o2 = op2(w)
        if o2 is None or (not w >> 25 & 1 and w & 0x90 == 0x90):
            return None
        if 8 <= op <= 11:
            if not w >> 20 & 1 or w >> 12 & 15:
                return None
            return f"{DP[op]}{c} {rn}, {o2}"
        if op in (13, 15):
            return None if w >> 16 & 15 else f"{DP[op]}{c}{s} {rd}, {o2}"
        return f"{DP[op]}{c}{s} {rd}, {rn}, {o2}"
    if kind == 1:
        byte = "b" if w >> 22 & 1 else ""
        name = ("ldr" if ld else "str") + c + byte
        pool = arm_pool(w, addr)
        if pool and p and not wb and label(pool[0], None):
            return f"{name} {rd}, {label(pool[0], None)}"
        if w >> 25 & 1:
            if w >> 4 & 1:
                return None
            off = sign + op2(w & ~(1 << 25))
        else:
            imm = w & 0xFFF
            off = f"#{sign}0x{imm:x}"
            if imm == 0 and p and u:
                return f"{name} {rd}, [{rn}]{'!' if wb else ''}"
        if p:
            return f"{name} {rd}, [{rn}, {off}]{'!' if wb else ''}"
        return f"{name}{'t' if wb else ''} {rd}, [{rn}], {off}"
    if w >> 25 & 7 == 4:
        mode = {(0, 1): "ia", (1, 1): "ib", (0, 0): "da", (1, 0): "db"}[(p, u)]
        if w >> 16 & 15 == 13 and wb:
            if ld and mode == "ia":
                mode = "fd"
            elif not ld and mode == "db":
                mode = "fd"
        name = ("ldm" if ld else "stm") + c + mode
        return f"{name} {rn}{'!' if wb else ''}, {reglist(w & 0xFFFF)}{'^' if w >> 22 & 1 else ''}"
    if w & 0x0F000010 == 0x0E000010:
        name = "mrc" if ld else "mcr"
        return (f"{name}{c} p{w >> 8 & 15}, {w >> 21 & 7}, {rd}, c{w >> 16 & 15}, c{w & 15}, {w >> 5 & 7}")
    if w >> 24 & 15 == 15:
        return f"swi{c} 0x{w & 0xFFFFFF:x}"
    return None


def thumb_bl(h1: int, h2: int, addr: int):
    """(target, is blx) for a Thumb bl/blx pair, else None."""
    if h1 >> 11 == 0x1E and h2 >> 11 in (0x1F, 0x1D):
        t = addr + 4 + (sext(h1 & 0x7FF, 11) << 12) + ((h2 & 0x7FF) << 1)
        return (t & ~3, True) if h2 >> 11 == 0x1D else (t, False)
    return None


def thumb_branch(h: int, addr: int):
    """(target, condition or 14) for b / b<cond>, else None."""
    if h >> 12 == 0xD and h >> 8 & 15 < 14:
        return addr + 4 + sext(h & 0xFF, 8) * 2, h >> 8 & 15
    if h >> 11 == 0x1C:
        return addr + 4 + sext(h & 0x7FF, 11) * 2, 14
    return None


def decode_thumb(h: int, addr: int, label) -> str | None:
    lo = lambda sh: REG[h >> sh & 7]
    br = thumb_branch(h, addr)
    if br:
        return f"b{COND[br[1]]} {label(br[0], False)}"
    top = h >> 13
    if top == 0:
        op = h >> 11 & 3
        if op < 3:
            return f"{SHIFT[op]} {lo(0)}, {lo(3)}, #{h >> 6 & 31}"
        name = "sub" if h >> 9 & 1 else "add"
        return f"{name} {lo(0)}, {lo(3)}, " + (f"#{h >> 6 & 7}" if h >> 10 & 1 else lo(6))
    if top == 1:
        return f"{['mov', 'cmp', 'add', 'sub'][h >> 11 & 3]} {lo(8)}, #0x{h & 0xFF:x}"
    if h >> 10 == 0x10:
        name = ["and", "eor", "lsl", "lsr", "asr", "adc", "sbc", "ror",
                "tst", "neg", "cmp", "cmn", "orr", "mul", "bic", "mvn"][h >> 6 & 15]
        return f"{name} {lo(0)}, {lo(3)}"
    if h >> 10 == 0x11:
        op = h >> 8 & 3
        rs = REG[h >> 3 & 15]
        rd = REG[(h & 7) | (h >> 4 & 8)]
        if op == 3:
            return None if h & 7 else f"{'blx' if h >> 7 & 1 else 'bx'} {rs}"
        if not h >> 6 & 3:
            return None  # both registers low: not the encoding the assembler picks
        return f"{['add', 'cmp', 'mov'][op]} {rd}, {rs}"
    if h >> 11 == 9:
        t = label((addr + 4 & ~3) + (h & 0xFF) * 4, None)
        return f"ldr {lo(8)}, {t}" if t else f"ldr {lo(8)}, [pc, #0x{(h & 0xFF) * 4:x}]"
    if h >> 12 == 5:
        name = (["str", "strh", "strb", "ldrsb", "ldr", "ldrh", "ldrb", "ldrsh"])[h >> 9 & 7]
        return f"{name} {lo(0)}, [{lo(3)}, {lo(6)}]"
    if top == 3:
        byte = h >> 12 & 1
        name = ("ldr" if h >> 11 & 1 else "str") + ("b" if byte else "")
        return f"{name} {lo(0)}, [{lo(3)}, #0x{(h >> 6 & 31) * (1 if byte else 4):x}]"
    if h >> 12 == 8:
        return f"{'ldrh' if h >> 11 & 1 else 'strh'} {lo(0)}, [{lo(3)}, #0x{(h >> 6 & 31) * 2:x}]"
    if h >> 12 == 9:
        return f"{'ldr' if h >> 11 & 1 else 'str'} {lo(8)}, [sp, #0x{(h & 0xFF) * 4:x}]"
    if h >> 12 == 10:
        return f"add {lo(8)}, {'sp' if h >> 11 & 1 else 'pc'}, #0x{(h & 0xFF) * 4:x}"
    if h >> 8 == 0xB0:
        return f"{'sub' if h >> 7 & 1 else 'add'} sp, #0x{(h & 0x7F) * 4:x}"
    if h & 0xF600 == 0xB400:
        pop = h >> 11 & 1
        mask = (h & 0xFF) | ((0x8000 if pop else 0x4000) if h >> 8 & 1 else 0)
        return f"{'pop' if pop else 'push'} {reglist(mask)}"
    if h >> 12 == 12:
        return f"{'ldmia' if h >> 11 & 1 else 'stmia'} {lo(8)}!, {reglist(h & 0xFF)}"
    if h >> 8 == 0xDF:
        return f"swi 0x{h & 0xFF:x}"
    return None


# --------------------------------------------------------------------------
# One function: its items (instructions and data), then the source text.

class Item:
    def __init__(self, addr: int, size: int, kind: str, text: str | None):
        self.addr, self.size, self.kind, self.text = addr, size, kind, text
        self.raw = False  # instruction emitted as a raw word


class Func:
    def __init__(self, name: str):
        syms = match.load_symbols()
        if name not in syms or syms[name].kind != "function":
            raise GenError(f"{name} is not a function in config/**/symbols.txt")
        self.sym = sym = syms[name]
        base, image = match.module_image(sym.module)
        self.code = image[sym.addr - base:sym.addr - base + sym.size]
        lo, hi = match.assembly_bounds(sym)
        if lo < base or hi > base + len(image):
            raise GenError("aligned assembly envelope extends outside the module image")
        self.prefix = image[lo - base:sym.addr - base]
        self.suffix = image[sym.addr + sym.size - base:hi - base]
        self.thumb = sym.mode == "thumb"
        unit = 2 if self.thumb else 4
        if sym.addr % unit or sym.size % unit:
            raise GenError(f"function not on {unit}-byte instruction boundaries")
        self.end = sym.addr + sym.size
        self.rel = relocs(sym.module)
        self.labels: set[int] = set()
        self.externs: set[str] = set()
        # Every loaded module this one can name without a relocation entry.
        self.near = [sym.module] + [m for m in ("main", "itcm", "dtcm") if m != sym.module]
        self.inner = {}  # address -> global names from symbols.txt inside the function
        for a, lst in by_addr().get(sym.module, {}).items():
            if sym.addr < a < self.end:
                self.inner[a] = [s.name for s in lst]
        self.items = self.thumb_items() if self.thumb else self.arm_items()

    def word(self, addr: int) -> int:
        return struct.unpack_from("<I", self.code, addr - self.sym.addr)[0]

    def half(self, addr: int) -> int:
        return struct.unpack_from("<H", self.code, addr - self.sym.addr)[0]

    def inside(self, addr: int) -> bool:
        return self.sym.addr <= addr < self.end

    def extern(self, expr: str) -> str:
        name = expr.split(" + ")[0]
        if RESERVED.match(name):
            raise GenError(f"symbol {name} is a register name to mwasmarm; it needs another name")
        if name != self.sym.name and name not in sum(self.inner.values(), []):
            self.externs.add(name)
        return expr

    def target(self, addr: int, from_addr: int, call=False) -> str | None:
        """Operand for a branch, call or (call None) pool address used at from_addr."""
        if call is None:
            if not self.inside(addr) or addr == self.sym.addr:
                return None
            self.labels.add(addr)
            return f".L_{addr:08x}"
        r = self.rel.get(from_addr)
        if r is not None and r[1] != (addr & ~1) and r[1] != addr:
            raise GenError(f"{from_addr:#x}: relocs.txt points to {r[1]:#x}, the instruction to {addr:#x}")
        if self.inside(addr) and addr != self.sym.addr:
            self.labels.add(addr)
            return f".L_{addr:08x}"
        expr = symbol_expr(addr, r[2] if r else self.near)
        if expr is None:
            raise GenError(f"{from_addr:#x}: no symbol for target {addr:#x}")
        return self.extern(expr)

    def data_word(self, addr: int) -> str:
        r = self.rel.get(addr)
        w = self.word(addr)
        if r is None:
            if self.inside(w) and w % 4 == 0 and w != self.sym.addr and w in getattr(self, "code_addrs", ()):
                self.labels.add(w)  # an address in this function relocs.txt does not relocate
                return f".word 0x{w:08x} ; .L_{w:08x}"
            return f".word 0x{w:08x}"
        if r[0] not in ("load",):
            raise GenError(f"{addr:#x}: data word with a {r[0]} relocation")
        to = r[1]
        if r[2] == [self.sym.module] and self.inside(to) and to != self.sym.addr:
            self.labels.add(to)
            return f".word .L_{to:08x}"
        expr = symbol_expr(to, r[2])
        if expr is None:
            raise GenError(f"{addr:#x}: no symbol for relocation target {to:#x}")
        return f".word {self.extern(expr)}"

    # ---- ARM

    def arm_items(self) -> list[Item]:
        sym = self.sym
        if sym.size % 4 or sym.addr % 4:
            raise GenError("ARM function not on word boundaries")
        addrs = range(sym.addr, self.end, 4)
        code, pool, tables = set(), {}, set()
        for a in addrs:
            p = arm_pool(self.word(a), a)
            if p and self.inside(p[0]):
                pool[a] = p
        # Instructions reached from the entry, the inner symbols and calls from elsewhere.
        work = [sym.addr] + [s.addr for s in match.load_symbols().values() if s.module == sym.module
                             and sym.addr < s.addr < self.end and s.kind in ("function", "label")]
        for mod in match.module_dirs():
            for frm, (kind, to, mods) in relocs(mod[0]).items():
                if kind.startswith("arm_call") and sym.module in mods and sym.addr < to < self.end:
                    work.append(to)
        loaded = {p[0] & ~3 for p in pool.values()}
        is_data = lambda a: a in loaded or (a in self.rel and self.rel[a][0] == "load")
        self.unreached = []
        while True:
            self.reach(work, code)
            # A run of words no instruction reaches and no load reads: dead code
            # or code entered through a pointer when every word of it decodes,
            # an inline table otherwise.
            run = []
            for a in list(addrs) + [None]:
                if a is not None and a not in code and not is_data(a) and a not in tables:
                    run.append(a)
                    continue
                if run:
                    if all(decode_arm(self.word(x), x, lambda t, call: "x") for x in run):
                        work = list(run)
                        self.unreached.append((run[0], len(run) * 4, "taken as code (every word decodes)"))
                        break
                    tables.update(run)
                    self.unreached.append((run[0], len(run) * 4, "data (not all of it decodes)"))
                    run = []
            else:
                break
        self.code_addrs = code
        items = []
        data_run: list[int] = []

        def flush():
            if not data_run:
                return
            start, n = data_run[0], len(data_run) * 4
            raw = self.code[start - sym.addr:start - sym.addr + n]
            for i in range(0, n, 16):
                row = ", ".join(f"0x{b:02x}" for b in raw[i:i + 16])
                items.append(Item(start + i, min(16, n - i), "data", f".byte {row}"))
            data_run.clear()

        for a in addrs:
            if a in code:
                flush()
                text = decode_arm(self.word(a), a, lambda t, call, a=a: self.target(t, a, call))
                items.append(Item(a, 4, "insn", text))
            elif is_data(a):
                flush()
                items.append(Item(a, 4, "data", self.data_word(a)))
            else:
                if data_run and (a in self.labels or a in self.inner):
                    flush()
                data_run.append(a)
        flush()
        # A label inside a .byte row: split the rows there.
        out = []
        for it in items:
            cut = sorted(x for x in self.labels | set(self.inner) if it.addr < x < it.addr + it.size)
            if it.kind == "data" and cut and it.text.startswith(".byte"):
                vals = it.text[6:].split(", ")
                prev = it.addr
                for x in cut + [it.addr + it.size]:
                    out.append(Item(prev, x - prev, "data", ".byte " + ", ".join(vals[prev - it.addr:x - it.addr])))
                    prev = x
            else:
                out.append(it)
        return out

    def reach(self, work: list[int], code: set[int]) -> None:
        """Add to code every instruction reached from the addresses in work."""
        while work:
            a = work.pop()
            if a in code or not self.inside(a):
                continue
            code.add(a)
            w = self.word(a)
            always = w >> 28 >= 14
            br = arm_branch(w, a)
            if br:
                work.append(br[0])
                if br[1] or not always:
                    work.append(a + 4)
                continue
            writes_pc = False
            if w & 0x0FFFFFF0 == 0x012FFF10:
                writes_pc = True  # bx
            elif w >> 28 != 15:
                if w >> 26 & 3 == 0 and w >> 12 & 15 == 15 and not 8 <= (w >> 21 & 15) <= 11 \
                        and w & 0x0FC000F0 != 0x00000090 and w & 0x0F8000F0 != 0x00800090:
                    writes_pc = True  # data processing into pc
                elif w >> 26 & 3 == 1 and w >> 20 & 1 and w >> 12 & 15 == 15:
                    writes_pc = True  # ldr pc
                elif w >> 25 & 7 == 4 and w >> 20 & 1 and w >> 15 & 1:
                    writes_pc = True  # ldm with pc
            if not (writes_pc and always):
                work.append(a + 4)

    # ---- Thumb

    def thumb_items(self) -> list[Item]:
        sym = self.sym
        items = []
        pool = set()
        a = sym.addr
        while a < self.end:
            h = self.half(a)
            if h >> 11 == 9:
                pool.add((a + 4 & ~3) + (h & 0xFF) * 4)
            a += 2
        a = sym.addr
        while a < self.end:
            if a in pool and a + 4 <= self.end:
                items.append(Item(a, 4, "data", self.data_word(a)))
                a += 4
                continue
            h = self.half(a)
            bl = thumb_bl(h, self.half(a + 2), a) if a + 4 <= self.end else None
            if bl:
                to = self.target(bl[0], a)
                items.append(Item(a, 4, "insn", f"{'blx' if bl[1] and to.startswith('.L_') else 'bl'} {to}"))
                a += 4
                continue
            items.append(Item(a, 2, "insn", decode_thumb(h, a, lambda t, call, a=a: self.target(t, a, call))))
            a += 2
        self.unreached = []
        return items

    # ---- text

    def render(self) -> tuple[str, dict[int, Item]]:
        """Source text and line number -> item."""
        sym = self.sym
        name = sym.name
        if RESERVED.match(name):
            raise GenError(f"symbol {name} is a register name to mwasmarm; it needs another name")
        lines = [f"; {name}: hand-written assembly in the original; generated from the ROM by "
                 f"{MARKER} gen, do not edit.",
                 "    .text"]
        lines += [f"    .extern {n}" for n in sorted(self.externs)]
        lines += [f"    .global {name}", f"    .type {name}, @function"]
        for a in sorted(self.inner):
            lines += [f"    .global {n}" for n in self.inner[a]]
        if self.prefix:
            value, = struct.unpack("<H", self.prefix)
            lines.append(f"    .short 0x{value:04x} ; original padding before the function")
        lines += ["    .thumb" if self.thumb else "    .arm", f"{name}:"]
        where = {}
        for it in self.items:
            for n in self.inner.get(it.addr, []):
                lines.append(f"{n}:")
            if it.addr in self.labels:
                lines.append(f".L_{it.addr:08x}:")
            if it.kind == "insn" and (it.raw or it.text is None):
                if self.thumb:
                    raw = ", ".join(f"0x{self.half(it.addr + i):04x}" for i in range(0, it.size, 2))
                    text = f".short {raw}"
                else:
                    text = f".word 0x{self.word(it.addr):08x}"
                text += f" ; {it.text or 'no mwasmarm spelling'}"
            else:
                text = it.text
            lines.append("    " + text)
            where[len(lines)] = it
        placed = {it.addr for it in self.items}
        missing = [a for a in self.labels | set(self.inner) if a not in placed]
        if missing:
            raise GenError("label inside an instruction or data row: " + ", ".join(f"{a:#x}" for a in sorted(missing)))
        lines.append(f"    .size {name}, .-{name}")
        if self.suffix:
            value, = struct.unpack("<H", self.suffix)
            lines.append(f"    .short 0x{value:04x} ; original padding after the function")
        return "\n".join(lines) + "\n", where


def assemble(src: Path, out: Path) -> tuple[bool, str]:
    return match.assemble_src(src, out, match.MWCC_DEFAULT)


def generate(name: str) -> tuple[str, Func, list[str]]:
    """Source text for NAME that assembles to the ROM's bytes; notes for the user."""
    f = Func(name)
    notes = []
    with tempfile.TemporaryDirectory() as tmp:
        src, obj = Path(tmp) / f"{name}.s", Path(tmp) / f"{name}.o"
        for it in f.items:
            if it.kind == "insn" and it.text is None:
                notes.append(f"{it.addr:#010x}: no mwasmarm spelling for this instruction: raw word")
        for _ in range(8):
            text, where = f.render()
            src.write_text(text)
            obj.unlink(missing_ok=True)
            ok, msg = assemble(src, obj)
            changed = False
            if not ok:
                bad = {int(m.group(1)) for m in re.finditer(r"^#\s+(\d+):", msg, re.M)}
                if not bad:
                    raise GenError("mwasmarm failed:\n" + msg)
                for n in sorted(bad):
                    it = where.get(n)
                    if it is None or it.kind != "insn" or it.raw:
                        raise GenError(f"mwasmarm rejects line {n}: {text.splitlines()[n - 1].strip()}\n{msg}")
                    it.raw = changed = True
                    notes.append(f"{it.addr:#010x}: mwasmarm rejects `{it.text}`: raw word")
            else:
                data, sections, osyms, orel = match.read_elf(obj)
                fs = next(s for s in osyms if s["name"] == name and s["shndx"] not in (0, 0xFFF1))
                sec = sections[fs["shndx"]]
                start = fs["value"] & ~1
                ours = data[sec["off"] + start:sec["off"] + start + f.sym.size]
                rsites = {off - start for off, _, _, _ in orel.get(fs["shndx"], [])}
                for it in f.items:
                    o = it.addr - f.sym.addr
                    if it.kind != "insn" or it.raw or o in rsites:
                        continue
                    if ours[o:o + it.size] != f.code[o:o + it.size]:
                        it.raw = changed = True
                        notes.append(f"{it.addr:#010x}: mwasmarm encodes `{it.text}` as "
                                     f"{ours[o:o + it.size][::-1].hex()}, the ROM has "
                                     f"{f.code[o:o + it.size][::-1].hex()}: raw word")
            if not changed:
                break
        if not ok:
            raise GenError("mwasmarm failed:\n" + msg)
        import contextlib
        import io
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            good = match.check(name, src, match.MWCC_DEFAULT, obj=obj)
        if not good:
            raise GenError(buf.getvalue().rstrip())
    for start, n, what in f.unreached:
        notes.append(f"{start:#010x}: {n:#x} bytes no instruction reaches: {what}")
    return text, f, notes


def asm_path(sym) -> Path:
    return ROOT / "src" / sym.module / f"{sym.name}.s"


def generated(path: Path) -> bool:
    if not path.exists():
        return False
    with open(path, errors="replace") as fh:
        return MARKER in fh.readline()


def names(args: list[str]) -> list[str]:
    syms = match.load_symbols()
    if "--all" in args:
        got = [n for n in match.asm_functions() if n in syms]
        return sorted(got, key=lambda n: (syms[n].module, syms[n].addr))
    got = [a for a in args if not a.startswith("--")]
    for n in got:
        if n not in syms:
            sys.exit(f"unknown symbol {n}")
    return got


def cmd_gen(args: list[str]) -> int:
    force, keep = "--force" in args, "--keep" in args
    failed = 0
    todo = names(args)
    for name in todo:
        sym = match.load_symbols()[name]
        path = asm_path(sym)
        if path.exists() and not generated(path) and not force:
            print(f"{name}: {path.relative_to(ROOT)} is hand-written, left alone (--force to overwrite)")
            continue
        try:
            text, f, notes = generate(name)
        except GenError as e:
            failed += 1
            print(f"{name}: FAIL {e}")
            if generated(path):
                path.unlink()
            continue
        why = match.own_object_problem(sym, assembly=True)
        if why and not keep:
            failed += 1
            print(f"{name}: MATCH, but no source written: {why}")
            if generated(path):
                path.unlink()
            continue
        path.parent.mkdir(parents=True, exist_ok=True)
        if not path.exists() or path.read_text() != text:
            path.write_text(text)
        print(f"{name}: wrote {path.relative_to(ROOT)} ({sym.size:#x} bytes)")
        for n in notes:
            print(f"  {n}")
    if "--all" in args:
        syms = match.load_symbols()
        want = set(todo)
        for p in sorted((ROOT / "src").glob("*/*.s")):
            if generated(p) and p.stem not in want:
                if "--prune" in args:
                    p.unlink()
                    print(f"pruned {p.relative_to(ROOT)}")
                else:
                    print(f"stale: {p.relative_to(ROOT)} is generated but "
                          f"{'not in tools/asm_functions.txt' if p.stem in syms else 'not a symbol'} (--prune deletes it)")
    return 1 if failed else 0


def cmd_check(args: list[str]) -> int:
    bad = 0
    todo = names(args)
    for name in todo:
        sym = match.load_symbols()[name]
        path = asm_path(sym)
        if not path.exists():
            print(f"{name}: no assembly source at {path.relative_to(ROOT)}")
            bad += 1
            continue
        if not match.check(name, path, match.MWCC_DEFAULT, quiet="--all" in args):
            bad += 1
    print(f"assembly check: {len(todo) - bad}/{len(todo)} MATCH")
    return 1 if bad else 0


def cmd_add(args: list[str]) -> int:
    bad = 0
    for name in names(args):
        sym = match.load_symbols()[name]
        path = asm_path(sym)
        if not path.exists():
            print(f"{name}: no assembly source at {path.relative_to(ROOT)}")
            bad += 1
            continue
        try:
            match.add(name, match.MWCC_DEFAULT, path)
        except SystemExit as e:
            if e.code not in (None, 0):
                print(e.code)
                bad += 1
    return 1 if bad else 0


def main(argv: list[str]) -> int:
    if argv in (["--help"], ["-h"]):
        print(__doc__)
        return 0
    if len(argv) < 2 or argv[0] not in ("gen", "check", "add", "show"):
        print(__doc__)
        return 2
    if argv[0] == "show":
        try:
            text, f, notes = generate(argv[1])
        except GenError as e:
            sys.exit(f"{argv[1]}: FAIL {e}")
        sys.stdout.write(text)
        for n in notes:
            print(f"; note: {n}")
        return 0
    return {"gen": cmd_gen, "check": cmd_check, "add": cmd_add}[argv[0]](argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
