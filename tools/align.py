"""`match.py align FUNC [SRC] [--ctx N] [--regs]`: where the code differs in shape.

Aligns our instructions with the ROM's after normalizing what does not
change the code's shape: registers, [sp, #N] slot offsets and local branch
targets. Calls and tail calls keep their callee's name (ours from the
relocation, the ROM's from symbols.txt) and pc-relative loads show the pool
word they load (`ldr r1, =data_02132410`), so both anchor the alignment.
Literal-pool words are left out of both streams and compared as a multiset.

Prints each run of ROM-only (-), ours-only (+), replaced (!) and moved (~,
the same instruction on both sides at another place in the run) instructions
with N (default 2) aligned instructions of context, the ROM and our
offsets, and the source line of each of our instructions (-g line table).
Then the differing instructions counted by mnemonic, ROM/ours: a missing
`mov 1/0` before a call is usually an argument the draft does not pass, an
extra `and 0/1` a truncation the ROM does not do. With no runs left, the
rest is register choice, stack slots or both (`match.py regs`, `diff`).
--regs keeps registers in the comparison. From tooie's prototype
(func_02108e84: 198 -> 135 from one screen of its output).
"""
from __future__ import annotations
import difflib
import re
import struct
import tempfile
from collections import Counter
from pathlib import Path

from match import (BRANCH_RELOCS, compile_src, load_relocs, load_symbols, module_image, objdump_words,
                   read_elf, source_path, target_address)
import srclines

REG_RE = re.compile(r"\b(r1[0-5]|r[0-9]|sb|sl|fp|ip|lr)\b")
SP_RE = re.compile(r"\[sp, #-?(0x[0-9a-f]+|\d+)\]")
COND = r"(?:eq|ne|cs|cc|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?"
BR_RE = re.compile(r"^(b(?:lx|l)?" + COND + r")\s+0x([0-9a-f]+)")
PCLOAD_RE = re.compile(r"^(ldr\S*\s+\w+), \[pc(?:, #-?\d+)?\]")  # objdump prints offset 0 as [pc]
PCADDR_RE = re.compile(r"@ \(?0x([0-9a-f]+)")


def _namer(module: str):
    """Address -> symbol name, preferring the function's own module."""
    by = {}
    for s in load_symbols().values():
        if s.kind != "label":
            by.setdefault((s.module, s.addr), s.name)
    order = [module, "main", "itcm", "dtcm"]

    def name(v: int) -> str:
        for m in order:
            if (m, v) in by:
                return by[(m, v)]
        return f"{v:#x}"
    return name


def _our_code(func: str, path: Path, mwcc: str, thumb: bool):
    """(our bytes, {function offset: (reloc type, symbol name, addend)})."""
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "out.o"
        ok, msg = compile_src(path, obj, mwcc, thumb)
        if not ok:
            raise SystemExit("COMPILE ERROR\n" + msg)
        data, sections, osyms, relocs = read_elf(obj)
    fsym = next((s for s in osyms if s["name"] == func and s["shndx"] not in (0, 0xFFF1)), None)
    if fsym is None:
        raise SystemExit(f"{path.name} does not define {func}")
    sec = sections[fsym["shndx"]]
    start = fsym["value"] & ~1
    if fsym["size"]:
        end = start + fsym["size"]
    else:
        nexts = sorted(s["value"] & ~1 for s in osyms if s["shndx"] == fsym["shndx"] and s["type"] == 2
                       and not s["name"].startswith("$") and (s["value"] & ~1) > start)
        end = nexts[0] if nexts else sec["size"]
    code = data[sec["off"] + start:sec["off"] + end]
    rel = {off - start: (rtype, s["name"], addend) for off, rtype, s, addend in relocs.get(fsym["shndx"], [])
           if start <= off < end}
    return code, rel


def _pool_addr(addr: int, text: str, thumb: bool) -> int | None:
    m = PCADDR_RE.search(text)
    if m:
        return int(m.group(1), 16)
    m = re.search(r"\[pc(?:, #(-?\d+))?\]", text)
    if not m:
        return None
    return ((addr + 4) & ~3 if thumb else addr + 8) + int(m.group(1) or 0)


def _stream(words, base: int, size: int, thumb: bool, branch_name, word_name, skip=()):
    """[(offset, display text)] for the code, plus {pool offset: word name}."""
    pool = {}
    # In address order, skipping words already known to be pool data: a
    # literal such as 0xe51f0010 decodes as `ldr r0, [pc, #-16]` and would
    # otherwise mark a real instruction as a pool word (mwccarm-rnd).
    for addr, text in words:
        if addr - base in pool:
            continue
        if PCLOAD_RE.match(text):
            p = _pool_addr(addr, text, thumb)
            if p is not None and 0 <= p - base < size:
                pool[p - base] = None
    out = []
    for addr, raw in words:
        off = addr - base
        if off in pool or any(a <= off < b for a, b in skip):
            continue
        text = re.sub(r"\s*@.*$", "", raw).strip()
        m = BR_RE.match(text)
        if m:
            text = f"{m.group(1)} {branch_name(off, int(m.group(2), 16))}"
        m = PCLOAD_RE.match(text)
        p = _pool_addr(addr, raw, thumb) if m else None
        if p is not None and 0 <= p - base < size:
            text = f"{m.group(1)}, ={word_name(p - base)}"
        out.append((off, " ".join(text.split())))
    for off in pool:
        pool[off] = word_name(off)
    return out, pool


def _key(text: str, keep_regs: bool) -> str:
    # A call to a Thumb function is `blx` in the ROM and a relocated `bl` in
    # our object (the linker turns it into blx): the same call.
    if text.startswith("blx ") and not REG_RE.fullmatch(text[4:].strip()):
        text = "bl " + text[4:]
    text = SP_RE.sub("[sp, #N]", text)
    return text if keep_regs else REG_RE.sub("R", text)


def compute(func: str, src: Path | None, mwcc: str, keep_regs: bool = False):
    syms = load_symbols()
    sym = syms[func]
    path = src or source_path(sym)
    thumb = sym.mode == "thumb"
    name = _namer(sym.module)
    base, image = module_image(sym.module)
    orig = image[sym.addr - base:sym.addr - base + sym.size]
    orig_relocs = load_relocs(sym.module)
    code, rel = _our_code(func, path, mwcc, thumb)
    rows, data = srclines.compile_g(func, path, mwcc, thumb)

    def rom_branch(off, tgt):
        return "X" if sym.addr <= tgt < sym.addr + sym.size else name(tgt)

    def rom_word(off):
        a = sym.addr + off
        if a in orig_relocs:
            return name(orig_relocs[a][1])
        v = struct.unpack_from("<I", orig, off)[0] if off + 4 <= len(orig) else 0
        return name(v) if v in (0,) or 0x01ff8000 <= v < 0x02400000 else f"{v:#x}"

    def our_target(off):
        if off not in rel:
            return None
        rtype, rs, addend = rel[off]
        tgt = target_address(rs, syms)
        if tgt is None:
            return rs
        if addend and rtype not in BRANCH_RELOCS:
            tgt += addend
        return name(tgt)

    def our_branch(off, tgt):
        return our_target(off) or "X"

    def our_word(off):
        t = our_target(off)
        if t is not None:
            return t
        v = struct.unpack_from("<I", code, off)[0] if off + 4 <= len(code) else 0
        return name(v) if 0x01ff8000 <= v < 0x02400000 else f"{v:#x}"

    rom, rom_pool = _stream(objdump_words(bytes(orig), sym.addr, thumb), sym.addr, len(orig), thumb,
                            rom_branch, rom_word)
    ours, our_pool = _stream(objdump_words(bytes(code), sym.addr, thumb), sym.addr, len(code), thumb,
                             our_branch, our_word, data)
    return path, rom, ours, rom_pool, our_pool, rows


def _mnemonic(text: str) -> str:
    return text.split()[0] if text else ""


def analyse(func: str, src: Path | None, mwcc: str, keep_regs: bool = False, ctx: int = 2):
    path, rom, ours, rom_pool, our_pool, rows = compute(func, src, mwcc, keep_regs)
    sm = difflib.SequenceMatcher(None, [_key(t, keep_regs) for _, t in rom],
                                 [_key(t, keep_regs) for _, t in ours], autojunk=False)
    groups = list(sm.get_grouped_opcodes(ctx)) if sm.ratio() < 1 else []
    groups = [g for g in groups if any(tag != "equal" for tag, *_ in g)]
    # An instruction both sides have, but at another place within one run,
    # was moved (scheduling), not added or dropped.
    moved_r, moved_o, counts = set(), set(), Counter()
    for g in groups:
        rk = [(i, _key(rom[i][1], keep_regs)) for tag, i1, i2, _, _ in g if tag != "equal" for i in range(i1, i2)]
        ok = [(j, _key(ours[j][1], keep_regs)) for tag, _, _, j1, j2 in g if tag != "equal" for j in range(j1, j2)]
        for i, k in rk:
            j = next((j for j, k2 in ok if k2 == k and j not in moved_o), None)
            if j is not None:
                moved_r.add(i)
                moved_o.add(j)
        for i, k in rk:
            counts[(_mnemonic(k), 0 if i not in moved_r else 2)] += 1
        for j, k in ok:
            counts[(_mnemonic(k), 1 if j not in moved_o else 3)] += 1
    return path, rom, ours, rom_pool, our_pool, rows, groups, counts, moved_r, moved_o


def _by_mnemonic(counts: Counter, limit: int = 0) -> str:
    """Instructions only one side has (moved ones left out), by mnemonic."""
    counts = Counter({k: v for k, v in counts.items() if k[1] < 2})
    names = sorted({m for m, _ in counts},
                   key=lambda m: (-abs(counts[(m, 0)] - counts[(m, 1)]), -(counts[(m, 0)] + counts[(m, 1)]), m))
    names = [m for m in names if counts[(m, 0)] != counts[(m, 1)]] + \
            [m for m in names if counts[(m, 0)] == counts[(m, 1)]]
    if limit:
        names = names[:limit]
    return ", ".join(f"{m} {counts[(m, 0)]}/{counts[(m, 1)]}" for m in names)


def _pool_diff(rom_pool: dict, our_pool: dict) -> str:
    a, b = Counter(rom_pool.values()), Counter(our_pool.values())
    only_rom, only_ours = a - b, b - a
    if not only_rom and not only_ours and len(rom_pool) == len(our_pool):
        return ""
    s = f"literal pool: ROM {len(rom_pool)} word(s), ours {len(our_pool)}"
    if only_rom:
        s += "; only the ROM loads " + ", ".join(sorted(only_rom.elements()))
    if only_ours:
        s += "; only ours loads " + ", ".join(sorted(only_ours.elements()))
    return s


def ldm_note(rom: list, ours: list, groups: list) -> str:
    """Where one side merges loads/stores into ldm/stm and the other keeps
    separate ldr/str from the same base: the merge condition (mwccarm-rnd,
    post-allocation peephole 0x58c2d0): physical registers strictly
    increasing with the addresses, same base, adjacent words, no volatile
    access."""
    def side(seq, ops, k1, k2):
        return [seq[k][1] for tag, i1, i2, j1, j2 in ops if tag != "equal"
                for k in range(*((i1, i2) if k1 else (j1, j2)))]
    for g in groups:
        r, o = side(rom, g, True, None), side(ours, g, False, None)
        for multi, singles, who in ((o, r, "ours"), (r, o, "the ROM")):
            for t in multi:
                m = re.match(r"(ldm|stm)\w*\s+(r\d+|fp|ip|sl|lr)!?,", t)
                if not m:
                    continue
                one = "ldr" if m.group(1) == "ldm" else "str"
                if sum(1 for u in singles if re.match(rf"{one}\s+\w+,\s*\[{m.group(2)}\b", u)) >= 2:
                    return (f"{who} merges {one}s into {m.group(1)} [{m.group(2)}]: the merge needs registers "
                            f"increasing with the addresses and no volatile access")
    return ""


def idiom_note(rom: list, ours: list, groups: list) -> str:
    """Instruction-selection idioms with a known source cause
    (docs/research/mwccarm-instruction-selection.md): a compare against 0
    folded into `subs`, and a byte constant built as 255 or -1."""
    def side(seq, ops, first):
        return [seq[k][1] for tag, i1, i2, j1, j2 in ops if tag != "equal"
                for k in range(*((i1, i2) if first else (j1, j2)))]
    for g in groups:
        r, o = side(rom, g, True), side(ours, g, False)
        for a, b, who in ((r, o, "the ROM"), (o, r, "ours")):
            if any(re.match(r"subs\b", t) for t in a) and any(re.match(r"cmp\s+\w+,\s*#0\b", t) for t in b) \
                    and any(re.match(r"b(gt|le)\b", t) for t in b):
                return (f"{who} folds the compare into subs: that needs a != 0 test (or unsigned > 0); "
                        f"a signed > 0 keeps sub; cmp #0; bgt")
        if any(re.match(r"movne\s+\w+,\s*#255\b", t) for t in r) and any(re.match(r"mvnne\s+\w+,\s*#0\b", t) for t in o):
            return "the ROM builds the byte as 255 (an unsigned byte value), ours as -1 (mvn #0)"
        if any(re.match(r"mvnne\s+\w+,\s*#0\b", t) for t in r) and any(re.match(r"movne\s+\w+,\s*#255\b", t) for t in o):
            return "the ROM builds the byte as -1 (mvn #0, a signed value), ours as 255"
    return ""


CONDS = "eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le"
COND_DATA_RE = re.compile(r"^(?:(?:mov|mvn|add|adc|sub|sbc|rsb|rsc|and|orr|eor|bic|mul|mla|lsl|lsr|asr|ror)(" + CONDS +
                          r")|(?:ldr|str)(?:b|h|sb|sh|d)?(" + CONDS + r")|(?:ldr|str)(" + CONDS + r")(?:b|h|sb|sh)?)\s")
COND_BRANCH_RE = re.compile(r"^b(" + CONDS + r")\s")


def ifconv_note(rom: list, ours: list, groups: list) -> str:
    """Where one side runs an arm as conditional instructions and the
    other branches around it: mwccarm's if-conversion (0x503060, called
    from 0x503c10) converts an arm of at most 3 instructions, 4 when the
    arm then returns (5 and 20 under optimize_for_size), with no call and
    nothing that sets or reads the flags, after head/tail merging has
    moved statements both arms share out of them
    (docs/research/mwccarm-if-conversion.md)."""
    def side(seq, ops, first):
        return [seq[k][1] for tag, i1, i2, j1, j2 in ops if tag != "equal"
                for k in range(*((i1, i2) if first else (j1, j2)))]
    for g in groups:
        r, o = side(rom, g, True), side(ours, g, False)
        rc = sum(1 for t in r if COND_DATA_RE.match(t))
        oc = sum(1 for t in o if COND_DATA_RE.match(t))
        rb = any(COND_BRANCH_RE.match(t) for t in r)
        ob = any(COND_BRANCH_RE.match(t) for t in o)
        for n, other_branches, who, other in ((rc - oc, ob and not rb, "the ROM", "ours"),
                                               (oc - rc, rb and not ob, "ours", "the ROM")):
            if n > 0 and other_branches:
                return (f"{who} runs an arm as {n} conditional instruction(s) where {other} branches: mwccarm "
                        f"converts an arm of at most 3 instructions (4 if it then returns; 5/20 under "
                        f"optimize_for_size), no call or flag-setting op, after moving statements both arms share "
                        f"out of them")
    return ""


def summary(func: str, src: Path | None, mwcc: str) -> str:
    """One line for brief: runs, mnemonic counts, pool difference."""
    _, rom, ours, rom_pool, our_pool, _, groups, counts, _, _ = analyse(func, src, mwcc)
    if not groups:
        s = "same shape (registers and stack slots ignored)"
    else:
        moved = sum(c for (m, side), c in counts.items() if side == 2)
        s = f"{len(groups)} run(s); not in the other side, ROM/ours: {_by_mnemonic(counts, 6) or 'none'}" \
            + (f"; {moved} moved" if moved else "")
        n = ldm_note(rom, ours, groups) or idiom_note(rom, ours, groups) or ifconv_note(rom, ours, groups)
        if n:
            s += "; " + n
    p = _pool_diff(rom_pool, our_pool)
    return s + ("; " + p if p else "")


def report(func: str, src: Path | None, mwcc: str, ctx: int = 2, keep_regs: bool = False) -> int:
    import contextlib
    import io
    from match import check
    with contextlib.redirect_stdout(io.StringIO()):
        matched = check(func, src, mwcc)  # same cache key as brief and lines
    if matched:
        print(f"MATCH {func}")
        return 0
    path, rom, ours, rom_pool, our_pool, rows, groups, counts, moved_r, moved_o = \
        analyse(func, src, mwcc, keep_regs, ctx)
    sym = load_symbols()[func]
    text = path.read_text().splitlines()

    def line(j):
        ln = srclines.line_at(rows, ours[j][0]) if 0 <= j < len(ours) else None
        return ln

    w = 36
    for g in groups:
        tags = [x for x in g if x[0] != "equal"]
        lns = sorted({line(j) for _, _, _, j1, j2 in tags for j in range(j1, j2)} - {None})
        if not lns:
            j = tags[0][3]
            lns = [ln for ln in [line(j)] if ln]
        r0 = rom[g[0][1]][0] if g[0][1] < len(rom) else len(rom) * 4
        o0 = ours[g[0][3]][0] if g[0][3] < len(ours) else 0
        where = f"{path.name}:{lns[0]}" + (f"-{lns[-1]}" if len(lns) > 1 else "") if lns else ""
        src_text = text[lns[0] - 1].strip() if lns and 0 < lns[0] <= len(text) else ""
        print(f"@@ ROM {r0:x} ours {o0:x}  {where}  {src_text[:60]}")
        for tag, i1, i2, j1, j2 in g:
            n = max(i2 - i1, j2 - j1) if tag != "equal" else i2 - i1
            for k in range(n):
                i, j = i1 + k, j1 + k
                r = rom[i] if i < i2 else None
                o = ours[j] if j < j2 else None
                mark = " " if tag == "equal" else ("!" if r and o else ("-" if r else "+"))
                if (r and i in moved_r) or (o and j in moved_o):
                    mark = "~" if not (r and o) else mark
                rs = f"{r[0]:5x} {r[1]:<{w}}" if r else " " * (w + 6)
                os_ = f"{o[0]:5x} {o[1]:<{w}}" if o else " " * (w + 6)
                ln = line(j) if o else None
                print(f"{mark}{rs}{os_}{ln or ''}".rstrip())
    if groups:
        nr = sum(c for (m, side), c in counts.items() if side == 0)
        no = sum(c for (m, side), c in counts.items() if side == 1)
        moved = sum(c for (m, side), c in counts.items() if side == 2)
        print(f"{len(groups)} run(s): {nr} ROM-only and {no} ours-only instruction(s)"
              + (f", {moved} moved within a run (~, scheduling)" if moved else ""))
        if nr or no:
            print(f"not in the other side, by mnemonic, ROM/ours: {_by_mnemonic(counts)}")
    else:
        print("same shape once registers and stack slots are ignored"
              + ("" if keep_regs else ": what is left is register choice and slots (match.py regs, diff)"))
    p = _pool_diff(rom_pool, our_pool)
    if p:
        print(p)
    size = f"size ours {len(ours) + len(our_pool)} words vs ROM {len(rom) + len(rom_pool)}" if sym.mode != "thumb" else ""
    if size:
        print(f"{size}: code {len(ours)}/{len(rom)}, pool {len(our_pool)}/{len(rom_pool)} (ours/ROM)")
    return 1
