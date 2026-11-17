#!/usr/bin/env python3
"""Show mwccarm's register allocation for a draft: virtual registers,
interference, the order the colorer takes them in, and the register each
one gets.

    xray.py build              patch a copy of mwccarm 2.0/sp1p5 with the
                               dump hook (build/xray/; needs clang)
    xray.py FUNC [SRC] [--all] [--fast]
                               per virtual register in coloring order: its
                               variable, our register, the ROM's register
                               at the same instructions (<- where they
                               differ); --all lists volatile ones too,
                               --fast skips the what-ifs (each is capped
                               at XRAY_WHATIF_SECONDS, default 60)
    xray.py sched FUNC [SRC]   the instruction scheduler's decisions: for each
                               block, the first pick the ROM made the other
                               way round and which key decided it, and
                               blocks code generation cut at 100 pcodes
    xray.py slots FUNC [SRC]   each stack slot: our variable there and the
                               ROM's offset at the same instructions
    xray.py counts FUNC [SRC] [--all]
                               per-statement pcode counts in each block
                               code generation cut at 100 pcodes, and how
                               many to add or remove to move the cut
    xray.py whatif FUNC [SRC] [--order a,b,c] [--at x=N] [--late a,b] [--drop a:b] [--merge a:b]
                               several what-ifs at once (names or vN): --order
                               gives those vregs their numbers in that order
                               (first lowest), --at puts one at scan position N
                               (fractions sit between two); prints what each
                               vreg gets against the ROM
                               [--move L:T] moves the statement on line L to
                               just before the one on line T (L:T+ after it),
                               renumbering its temps; reliable only when the
                               first schedule keeps its order (it says)
    xray.py passes FUNC [SRC]  every coloring pass, the spilled ones too, with
                               the spill picks (cost, degree) and what
                               was spilled
    xray.py raw FUNC [SRC] [--passes]
                               compile SRC (default the draft) with the
                               patched compiler and print the raw dump

mwccarm colors registers like the CodeWarrior PPC backend
(docs/research/mwcc-regalloc.md): simplify pushes virtual registers in
ascending number, the last pushed is colored first and takes the lowest
free volatile register, else the next callee-saved one. tools/xray/hook.c
is injected into a copy of the compiler as a new PE section and three
calls are redirected to it. Without MWCC_XRAY set the patched compiler
behaves exactly like the original. The first run builds it (needs clang,
which can target i386 Windows: Apple clang and LLVM clang both do).

Reading the report: rows are virtual registers in coloring order (first
colored first); ours is the register it got, ROM the registers the ROM
uses at the same instructions (aligned as in match.py align). For each
mismatch it says why the order came out that way (degree, sweep) and
tries two kinds of what-if on the dumped graph: renumbering one vreg
(a source change that creates it earlier or later; numbering rules in
docs/research/mwcc-regalloc.md) and removing one or two overlaps (the
ROM's code does not keep those values live together). Each what-if also
shows the match score its colours alone predict (a lower bound when the
source change moves statements) and a tag: register-only, statement
move, needs a pragma, or no spelling (pikmin lane 94).
"""
from __future__ import annotations
import contextlib
import difflib
import io
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / "tools"
SRC_DIR = ROOT / "tools/xray"
ORIG_DIR = ROOT / "tools/bin/mwccarm/2.0/sp1p5"
def _hook_key() -> str:
    """Hash of the hook source and the patch list: each worktree's
    xray.py uses the compiler built from its own hook (build/ is shared,
    and a dump format change must not reach an older parser)."""
    import hashlib
    h = hashlib.sha1((SRC_DIR / "hook.c").read_bytes())
    h.update(repr(PATCHES + LIST_HOOKS).encode())
    return h.hexdigest()[:12]


OUT_DIR = ROOT / "build/xray/2.0/sp1p5"  # + hook key, see out_dir()
WIBO = ROOT / "tools/bin/wibo"
FLT_MAX = struct.unpack("<f", bytes.fromhex("ffff7f7f"))[0]

# Calls in colorinstructions (0x513ca0) that the hook takes over:
# (address of the e8 call, original target, hook symbol).
PATCHES = [
    (0x513D7E, 0x50B5E0, "_xray_build"),
    (0x513D8C, 0x513930, "_xray_color"),
    (0x513DF0, 0x592C50, "_xray_spill"),
    (0x471D6D, 0x4FE660, "_xray_final"),
    (0x4FF7BB, 0x4FF530, "_xray_dag"),
    (0x4FF8E8, 0x4FF750, "_xray_sched"),
    (0x4FF824, 0x4FF590, "_xray_select"),
    (0x471AFA, 0x50B610, "_xray_coalesce"),
    (0x471BED, 0x50B610, "_xray_coalesce"),
    # Code generation's 11 outer statement-lowering calls (Q records;
    # docs/research/mwccarm-codegen-counting.md).
    (0x50031D, 0x526270, "_xray_lower_10"),
    (0x50032D, 0x500240, "_xray_lower_0c"),
    (0x50033D, 0x5002A0, "_xray_lower_0e"),
    (0x500349, 0x500270, "_xray_lower_0d"),
    (0x500361, 0x4FFCF0, "_xray_lower_04"),
    (0x50037E, 0x4FFD80, "_xray_lower_06"),
    (0x50039E, 0x4FFD80, "_xray_lower_07"),
    (0x5003B6, 0x4FFD50, "_xray_lower_03"),
    (0x5003C0, 0x4FFD10, "_xray_lower_02"),
    (0x5003E5, 0x500140, "_xray_lower_08"),
    (0x500400, 0x5000D0, "_xray_lower_05"),
]
# Every call to the pcode list routines that clear a block's scheduled
# flag, to the three routines that insert through them for their caller,
# and to code generation's per-statement block check (target, hook symbol,
# number of call sites in .text).
LIST_HOOKS = [
    (0x4F8820, "_xray_delete", 160),
    (0x4F8870, "_xray_insert_before", 110),
    (0x4F88F0, "_xray_insert_after", 8),
    (0x4F83C0, "_xray_construct_before", 702),
    (0x4F8410, "_xray_construct_after", 7),
    (0x4F88C0, "_xray_prepend", 1),
    (0x4FFC90, "_xray_statement", 7),
]

REL_DIR32, REL_DIR32NB, REL_REL32 = 6, 7, 0x14


def out_dir() -> Path:
    return OUT_DIR / _hook_key()


def align(v: int, a: int) -> int:
    return (v + a - 1) & ~(a - 1)


def link_coff(obj: bytes, base: int) -> "tuple[bytes, int, dict]":
    """Lay out an i386 COFF object's sections at `base` and apply its
    relocations. Returns the initialized image bytes, the full size with
    uninitialized data, and the symbol addresses."""
    _, nsec, _, symptr, nsym, optsz, _ = struct.unpack_from("<HHIIIHH", obj, 0)
    strtab = symptr + 18 * nsym
    sections = []
    for i in range(nsec):
        o = 20 + optsz + 40 * i
        name = obj[o:o + 8].rstrip(b"\0").decode()
        _, _, rawsz, rawptr, relptr, _, nrel, _, chars = struct.unpack_from("<IIIIIIHHI", obj, o + 8)
        sections.append(dict(name=name, size=rawsz, ptr=rawptr, relptr=relptr, nrel=nrel, chars=chars))

    def keep(s):
        return not (s["chars"] & 0xA00) and not s["name"].startswith((".debug", ".llvm"))

    # Initialized sections first, then uninitialized ones (no file data):
    # the image is the initialized part, `total` the size with .bss.
    # Code first, then data on a page of its own: under Rosetta, stores
    # to a page holding code count as self-modifying code, and the hook's
    # buffer and counters next to its code crashed the compiler
    # (func_020d1020, depending on the code's exact size).
    addr = base
    sections.sort(key=lambda s: (not s["chars"] & 0x20,))
    first_data = True
    for bss in (False, True):
        for s in sections:
            if not keep(s) or bool(s["chars"] & 0x80) != bss:
                continue
            if not s["chars"] & 0x20 and first_data:
                addr = align(addr, 0x1000)
                first_data = False
            a = 1 << max(((s["chars"] >> 20) & 0xF) - 1, 0)
            addr = align(addr, a)
            s["addr"] = addr
            addr += s["size"]
        if not bss:
            init_end = addr
    total = addr - base
    image = bytearray(init_end - base)
    for s in sections:
        if "addr" in s and s["ptr"] and not s["chars"] & 0x80:
            image[s["addr"] - base:s["addr"] - base + s["size"]] = obj[s["ptr"]:s["ptr"] + s["size"]]

    syms = {}
    symaddr = []
    i = 0
    while i < nsym:
        o = symptr + 18 * i
        raw = obj[o:o + 8]
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]
            name = obj[strtab + off:obj.index(b"\0", strtab + off)].decode()
        else:
            name = raw.rstrip(b"\0").decode()
        value, secnum, _, _, naux = struct.unpack_from("<IhHBB", obj, o + 8)
        if secnum > 0 and "addr" in sections[secnum - 1]:
            a = sections[secnum - 1]["addr"] + value
        elif secnum == -1:
            a = value
        else:
            a = None
        if a is not None:
            syms[name] = a
        symaddr.append((name, a))
        symaddr.extend([(None, None)] * naux)
        i += 1 + naux

    for s in sections:
        if "addr" not in s:
            continue
        for r in range(s["nrel"]):
            va, si, typ = struct.unpack_from("<IIH", obj, s["relptr"] + 10 * r)
            name, target = symaddr[si]
            if target is None:
                sys.exit(f"xray: hook.c refers to undefined symbol {name}")
            at = s["addr"] - base + va
            old = struct.unpack_from("<i", image, at)[0]
            if typ == REL_DIR32:
                val = target + old
            elif typ == REL_REL32:
                val = target + old - (s["addr"] + va + 4)
            else:
                sys.exit(f"xray: relocation type {typ:#x} in hook.c")
            struct.pack_into("<I", image, at, val & 0xFFFFFFFF)
    return bytes(image), total, syms


def patch_exe(exe: bytes, obj: bytes, rw_guard: bool = False) -> bytes:
    d = bytearray(exe)
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, pe + 6)[0]
    optsz = struct.unpack_from("<H", d, pe + 20)[0]
    opt = pe + 24
    imagebase = struct.unpack_from("<I", d, opt + 28)[0]
    salign, falign = struct.unpack_from("<II", d, opt + 32)
    sizeofimage, sizeofheaders = struct.unpack_from("<II", d, opt + 56)
    hdr = opt + optsz + 40 * nsec
    if hdr + 40 > sizeofheaders:
        sys.exit("xray: no room for another section header")
    va = align(sizeofimage, salign)
    code, total, syms = link_coff(obj, imagebase + va)
    raw = align(len(d), falign)
    rawsz = align(len(code), falign)
    d.extend(b"\0" * (raw - len(d)))
    d.extend(code + b"\0" * (rawsz - len(code)))
    # RWX code and data; VirtualSize covers .bss (the loader zero-fills).
    d[hdr:hdr + 40] = struct.pack("<8sIIIIIIHHI", b".xray", total, va, rawsz, raw, 0, 0, 0, 0, 0xE0000060)
    struct.pack_into("<H", d, pe + 6, nsec + 1)
    struct.pack_into("<I", d, opt + 56, align(va + total, salign))
    text_va, text_raw = None, None
    for i in range(nsec):
        o = opt + optsz + 40 * i
        if d[o:o + 5] == b".text":
            text_vsz, text_va, text_rsz, text_raw = struct.unpack_from("<IIII", d, o + 8)
    hook_ranges = []
    for at, target, sym in PATCHES:
        off = at - imagebase - text_va + text_raw
        hook_ranges.append((off, off + 5))
        rel = struct.unpack_from("<i", d, off + 1)[0]
        if d[off] != 0xE8 or at + 5 + rel != target:
            sys.exit(f"xray: {at:#x} is not a call to {target:#x}; wrong compiler build?")
        struct.pack_into("<i", d, off + 1, syms[sym] - (at + 5))
    hooks = {t: (sym, n) for t, sym, n in LIST_HOOKS}
    found = {t: [] for t in hooks}
    for off in range(text_raw, text_raw + min(text_vsz, text_rsz) - 5):
        if d[off] == 0xE8:
            at = off - text_raw + text_va + imagebase
            t = at + 5 + struct.unpack_from("<i", d, off + 1)[0]
            if t in found:
                found[t].append(off)
    for t, offs in found.items():
        sym, n = hooks[t]
        if len(offs) != n:
            sys.exit(f"xray: {len(offs)} calls to {t:#x}, expected {n}; wrong compiler build?")
        for off in offs:
            hook_ranges.append((off, off + 5))
            at = off - text_raw + text_va + imagebase
            struct.pack_into("<i", d, off + 1, syms[sym] - (at + 5))
    if rw_guard:
        from xray_compiler import GUARD_NEW, GUARD_OFFSET, GUARD_OLD, apply_rw_guard
        apply_rw_guard(exe, hook_ranges)  # pinned pristine input and non-overlap
        if d[GUARD_OFFSET:GUARD_OFFSET + len(GUARD_OLD)] != GUARD_OLD:
            sys.exit("xray: observer changed the RW guard window")
        d[GUARD_OFFSET:GUARD_OFFSET + len(GUARD_NEW)] = GUARD_NEW
    return bytes(d)


def build(directory: Path | None = None, rw_guard: bool = False) -> Path:
    """Build build/xray/2.0/sp1p5/mwccarm.exe. build/ is shared by every
    worktree, so the exe is written under a temporary name and renamed:
    two first runs at once each produce a whole file."""
    od = directory if directory is not None else out_dir()
    if rw_guard and directory is None:
        raise ValueError("xray: guarded observers require a private temporary directory")
    od.mkdir(parents=True, exist_ok=True)
    tag = f"{os.getpid()}"
    obj = od / f"hook.{tag}.obj"
    subprocess.run(["clang", "-target", "i386-pc-windows-msvc", "-O2", "-ffreestanding",
                    "-fno-stack-protector", "-fno-builtin", "-fno-asynchronous-unwind-tables",
                    "-c", str(SRC_DIR / "hook.c"), "-o", str(obj)], check=True)
    exe = patch_exe((ORIG_DIR / "mwccarm.exe").read_bytes(), obj.read_bytes(), rw_guard=rw_guard)
    obj.unlink()
    for f in ORIG_DIR.iterdir():
        if f.suffix.lower() == ".dll":
            link = od / f.name
            if rw_guard:
                import shutil
                shutil.copyfile(f, link)
                continue
            try:
                link.symlink_to(f)
            except FileExistsError:
                pass
    tmp = od / f"mwccarm.{tag}.exe"
    tmp.write_bytes(exe)
    os.replace(tmp, od / "mwccarm.exe")
    return od / "mwccarm.exe"


# -- dump parsing ----------------------------------------------------------

class Pass:
    """One colorgraph call: graph, push order, colors, pre-coloring pcode."""

    def __init__(self, func: str, header: list):
        self.func = func
        self.cls, self.nreal, self.nvirt, self.k, self.volmask, self.round = map(int, header[:6], [0] * 6)
        # Callee-saved registers in the order obtain_nonvolatile_register
        # hands them out (free ones from the saved next index).
        nxt = int(header[6])
        pairs = [tuple(map(int, x.split(":"))) for x in header[7:]]
        self.nonvol = [r for r, st in pairs[nxt:] if st == 0]
        self.pcode = {}      # ptr -> [(kind, class, effect, reg)]
        self.hdr = {}        # ptr -> pcode header bytes (flags +0xc, op +0x28, condition +0x2a, mode +0x2b)
        self.order = []      # pcode ptrs in block order
        self.blocks = []     # the same, one list per basic block
        self.nodes = {}      # vreg -> dict(flags, cost, name, adj)
        self.push = []       # colored first .. last
        self.color = {}      # vreg -> (color, flags)
        self.ok = None


class Final:
    def __init__(self, func: str):
        self.func = func
        self.pcode = []      # [(ptr, offset, op, args)]
        self.blocks = []     # scheduled blocks: dict(dag, decisions, order)
        self.splits = []     # code generation's 100-pcode block splits: (old block, new block, count)
        self.unions = []     # copy coalescing before coloring: (merged vreg, root vreg)
        self.lowers = []     # statement lowerings (Q records): dict(site, depth, offset, old, oldn, new, newn)


def _arg(h: str):
    b = bytes.fromhex(h)
    kind, cls, effect, reg = struct.unpack_from("<BBHh", b, 0)
    return kind, cls, effect, reg


def parse(text: str):
    """Passes (successful colorings; spilled ones are dropped by the hook,
    counted in `parse.spilled`) and final pcode lists."""
    passes, finals = [], []
    spilled = {}
    parse.spilled = spilled
    parse.spills = {}
    parse.spill_code = {}    # func -> per spilled pass: [(ptr, op)], or None (hook's table overflowed)
    last_x = None
    sched = []           # scheduled blocks seen since the last Z
    owner = {}           # pcode ptr -> the scheduled block it was last in
    by_block = {}        # Block ptr -> its last schedule
    splits = []          # L records since the last Z
    unions = []          # U records since the last Z
    lowers = []          # Q records since the last Z
    cur = None
    last_ptr = None
    for line in text.splitlines():
        tag, _, rest = line.partition(" ")
        if tag == "F":
            cur = ("F", rest)
        elif tag == "P":
            p = Pass(cur[1], rest.split())
            passes.append(p)
            cur = p
        elif tag == "Z":
            cur = Final(rest)
            cur.blocks, sched, owner, by_block = sched, [], {}, {}
            cur.splits, splits = splits, []
            cur.unions, unions = unions, []
            cur.lowers, lowers = lowers, []
            finals.append(cur)
        elif tag == "D":
            f = rest.split()
            sched.append(dict(coloring=int(f[0]), critical=int(f[1]), table=int(f[2], 16) if len(f) > 2 else 0,
                              dag={}, order=[], decisions=[]))
        elif tag == "G":
            head, _, succ = rest.partition(":")
            f = head.split()
            sched[-1]["dag"][int(f[0], 16)] = dict(
                latency=int(f[1]), rank=int(f[2]), earliest=int(f[3]), latest=int(f[4]), height=int(f[5]),
                preds=int(f[6]), cycles=int(f[7]),
                succ=[(int(a, 16), int(b)) for a, b in (x.split("/") for x in succ.split())])
        elif tag == "K":
            head, _, chosen = rest.partition(" -> ")
            f = head.split()
            cands = []
            for c in f[2:]:
                ptr, latest, unc, height, rank, press = c.split("/")
                cands.append(dict(ptr=int(ptr, 16), latest=int(latest), uncovers=int(unc), height=int(height),
                                  rank=int(rank), press=int(press)))
            sched[-1]["decisions"].append(dict(cycle=int(f[0]), pressure=int(f[1]), cands=cands,
                                               chosen=int(chosen, 16)))
        elif tag == "Y":
            by_block[int(rest, 16)] = sched[-1]
            sched[-1]["block"] = int(rest, 16)
        elif tag == "U":
            v, r = rest.split()
            unions.append((int(v), int(r)))
        elif tag == "L":
            old, new, n = rest.split()
            splits.append((int(old, 16), int(new, 16), int(n)))
        elif tag == "Q":
            f = rest.split()
            # loc: the statement's source location record, a file pointer then
            # the statement's byte offset in that file (u32, little-endian)
            off = struct.unpack_from("<I", bytes.fromhex(f[3]), 4)[0] if f[3] != "-" else None
            lowers.append(dict(site=int(f[0], 16), depth=int(f[1]), offset=off, old=int(f[4], 16),
                               oldn=int(f[5]), new=int(f[6], 16), newn=int(f[7])))
        elif tag == "O":
            sched[-1]["order"] = [int(x, 16) for x in rest.split()]
            for x in sched[-1]["order"]:
                owner[x] = sched[-1]
        elif tag == "M":
            op, site, pc, anchor, coloring, via, block = rest.split()
            # The Block the change was made to (a pcode can have moved from
            # another block since its schedule); by pcode if never seen.
            b = by_block.get(int(block, 16)) or owner.get(int(anchor, 16) or int(pc, 16))
            if b is not None:
                b.setdefault("changes", []).append(dict(op=op, site=int(site, 16) - 5, pcode=int(pc, 16),
                                                        coloring=int(coloring), via=int(via, 16)))
        elif tag == "B" and isinstance(cur, Pass):
            cur.blocks.append([])
        elif tag == "I":
            ptr, hdr = rest.split()
            ptr = int(ptr, 16)
            h = bytes.fromhex(hdr)
            last_ptr = ptr
            if isinstance(cur, Pass):
                cur.pcode[ptr] = []
                cur.hdr[ptr] = h
                cur.order.append(ptr)
                cur.blocks[-1].append(ptr)
            else:
                off, op = struct.unpack_from("<iH", h, 0x24)
                cur.pcode.append((ptr, off, op, []))
        elif tag == "A":
            a = _arg(rest)
            if isinstance(cur, Pass):
                cur.pcode[last_ptr].append(a)
            else:
                cur.pcode[-1][3].append(a)
        elif tag == "N":
            head, _, adj = rest.partition(":")
            v, flags, cost, _deg, name = (head.split() + [""])[:5]
            cur.nodes[int(v)] = dict(flags=int(flags, 0), cost=int(cost), name=name,
                                     adj=[int(x) for x in adj.split()])
        elif tag == "H":
            v, ll, dd, cc = rest.split()
            if isinstance(cur, Pass) and int(v) in cur.nodes:
                cur.nodes[int(v)].update(L=int(ll), D=int(dd), C=int(cc))
        elif tag == "S":
            cur.push = [int(x) for x in rest.split()]
        elif tag == "C":
            for item in rest.split():
                v, _, cf = item.partition("=")
                c, _, f = cf.partition("/")
                cur.color[int(v)] = (int(c), int(f, 0))
        elif tag == "R":
            cur.ok = int(rest)
        elif tag == "X":
            fname, *sp = rest.split()
            spilled[fname] = spilled.get(fname, 0) + 1
            parse.spills.setdefault(fname, []).append([x.split(":", 1) for x in sp])
            parse.spill_code.setdefault(fname, []).append([])
            last_x = fname
        elif tag == "W":
            code = parse.spill_code[last_x]
            if rest == "overflow":
                code[-1] = None
            else:
                ptr, op = rest.split()
                code[-1].append((int(ptr, 16), int(op)))
        elif tag == "T":
            sys.exit("xray: the dump overflowed its buffer (tools/xray/hook.c buf); rebuild it larger")
    return passes, finals


# -- simulation ------------------------------------------------------------

def simulate(p: Pass, number=None, drop=(), info=None, late=()) -> "tuple[list, dict]":
    """Re-run simplifygraph/colorgraph on the dumped graph. `number` maps
    vreg -> position used in place of its number for the scan order (a
    what-if renumbering); `drop` is a set of frozenset({a, b}) edges to
    leave out (a what-if shorter overlap). Returns (push order
    colored-first, colors); fills `info` with vreg -> (sweep, how,
    starting degree). Pairs and spill choice are modelled as in Coloring.c."""
    nodes = {v: n for v, n in p.nodes.items() if not n["flags"] & 4}
    adj = {v: [u for u in n["adj"] if (u in nodes or u < p.nreal) and frozenset((u, v)) not in drop]
           for v, n in nodes.items()}
    deg = {}
    for v, n in nodes.items():
        deg[v] = sum(2 if (nodes.get(u, {}).get("flags", 0) | n["flags"]) & 0x200 else 1 for u in adj[v])
    deg0 = dict(deg)
    scan = sorted(nodes, key=lambda v: number.get(v, v) if number else v)
    pushed, done = [], set()
    sweep = [0]

    def pop(v, how):
        done.add(v)
        pushed.append(v)
        if info is not None:
            info[v] = (sweep[0], how, deg0[v])
        for u in adj[v]:
            if u in deg:
                deg[u] -= 2 if (nodes[v]["flags"] | nodes.get(u, {}).get("flags", 0)) & 0x200 else 1

    while len(done) < len(nodes):
        changed = True
        while changed:
            changed = False
            sweep[0] += 1
            for v in scan:
                if v not in done and deg[v] < p.k and v not in late:
                    pop(v, "simplify")
                    changed = True
        if not changed and late and all(v in done or v in late for v in scan):
            # what-if: these had degree >= K until everything else was
            # pushed, so they are pushed last and colored first
            for v in scan:
                if v not in done:
                    pop(v, "late")
            break
        left = [v for v in scan if v not in done]
        if not left:
            break
        # Spill candidate: lowest cost/degree; the scan built the list in
        # reverse and ties keep the first seen there (the highest vreg).
        # Scores as in simplifygraph (mwccarm-spills.md): protected nodes at
        # the binary32 constants FLT_MAX (flag 0x80) and FLT_MAX/2 (0x400);
        # the cost/degree quotient stays in the x87 stack, so it is compared
        # exactly (binary64 here), not rounded to binary32.
        def score(v):
            f = nodes[v]["flags"]
            if f & 0x80:
                return FLT_MAX
            if f & 0x400:
                return FLT_MAX / 2
            return nodes[v]["cost"] / max(deg[v], 1)
        best = None
        for v in reversed(left):
            if best is None or score(v) < score(best):
                best = v
        # The costs and the protected flags 0x80/0x400 are written by
        # estimatespillcosts (0x592340), which simplifygraph (0x513590) calls
        # only when it needs a spill pick: in a pass that needed none every
        # dumped cost is 0, and a what-if that needs one here picks by the tie
        # rule alone (pikmin lane 116).
        if not any(n["cost"] for n in nodes.values()):
            simulate.uncosted = True
        pop(best, "spill pick")
    order = list(reversed(pushed))
    color = {}
    vol = p.volmask
    nonvol = p.nonvol
    used_nonvol = 0
    for v in order:
        mask = vol
        for u in p.nodes[v]["adj"]:
            if frozenset((u, v)) in drop:
                continue
            c = u if u < p.nreal else color.get(u, -1)
            if c != -1 and c < p.nreal:
                mask &= ~(1 << c)
        while True:
            free = [r for r in range(p.nreal) if mask >> r & 1]
            if free:
                color[v] = free[0]
                break
            if used_nonvol >= len(nonvol):
                color[v] = -1
                break
            vol |= 1 << nonvol[used_nonvol]
            mask |= 1 << nonvol[used_nonvol]
            used_nonvol += 1
    return order, color


simulate.uncosted = False  # set when a spill pick ran on a pass without costs
UNCOSTED = ("(a what-if above needed a spill pick in a pass whose compile needed none, so it has no spill "
            "costs (0x592340 runs only then): that pick fell to the tie rule, highest vreg; the compiler would "
            "price it, L - D - C for a constant, address or sp offset, else 2L + D - C)")


# -- compile and map ---------------------------------------------------------

def run(func: str, src: Path | None, all_passes: bool = False, debug: bool = False):
    run.obj, run.proof = None, None
    sys.path.insert(0, str(TOOLS))
    from match import CC_FLAGS, compiler_for, include_dirs, load_symbols, source_path
    from xray_compiler import P6, guarded_observation, supported, validate_graphs
    version = compiler_for(func)
    if not supported(version):
        sys.exit(f"xray: unsupported diagnostic compiler {version} for {func}")
    # A function outside symbols.txt (a compiler experiment) needs its
    # SRC; it is ARM unless the file is .thumb.c. Only commands that
    # compare with the ROM need a real symbol.
    sym = load_symbols().get(func)
    if sym is None and src is None:
        sys.exit(f"xray: {func} is not in symbols.txt; give its source file")
    path = src or source_path(sym)
    includes = [ROOT / d for d in include_dirs()]
    flags = " ".join(CC_FLAGS).split() + [x for d in includes for x in ("-i", str(d))]
    if (sym.mode == "thumb") if sym is not None else str(path).endswith(".thumb.c"):
        flags.append("-thumb")
    if version == P6:
        try:
            text, obj_bytes, proof = guarded_observation(ROOT, path, func, flags, includes,
                                                       WIBO, build, all_passes, debug)
            passes, finals = parse(text)
            validate_graphs(passes, finals, func)
        except (ValueError, OSError, IndexError, KeyError, struct.error, subprocess.CalledProcessError) as e:
            sys.exit(str(e))
        ps, fs = [p for p in passes if p.func == func], [f for f in finals if f.func == func]
        run.obj, run.proof = obj_bytes, proof
        print("xray: p5+RW guard; native parity with stock sp1p6 verified for this input", file=sys.stderr)
        return path, sym, ps, fs[-1], text
    exe = out_dir() / "mwccarm.exe"
    if not exe.exists():
        build()
    if debug:
        flags.append("-g")
    import tempfile
    with tempfile.TemporaryDirectory() as tmp:
        dump = Path(tmp) / "xray.txt"
        obj = Path(tmp) / "out.o"
        env = dict(os.environ, MWCC_XRAY=str(dump), MWCC_XRAY_ALL="1" if all_passes else "0")
        r = subprocess.run([str(WIBO), str(exe), *flags, "-c", str(path), "-o", str(obj)],
                           capture_output=True, text=True, cwd=ROOT, env=env)
        if r.returncode or not dump.exists():
            sys.exit("COMPILE ERROR\n" + (r.stdout + r.stderr).strip())
        text = dump.read_text()
        # The object (identical to the original compiler's) for match.py's
        # check, which scores the what-ifs without another compile.
        run.obj = obj.read_bytes() if obj.exists() else None
    passes, finals = parse(text)
    ps = [p for p in passes if p.func == func]
    fs = [f for f in finals if f.func == func]
    if not ps or not fs:
        sys.exit(f"xray: no dump for {func} (only {sorted({p.func for p in passes})})")
    return path, sym, ps, fs[-1], text


REG_RE = re.compile(r"\b(r1[0-5]|r[0-9]|sb|sl|fp|ip|lr|sp|pc)\b")
REG_NUM = {**{f"r{i}": i for i in range(16)}, "sb": 9, "sl": 10, "fp": 11, "ip": 12, "sp": 13, "lr": 14, "pc": 15}


def rname(r: int) -> str:
    return {9: "sb", 10: "sl", 11: "fp", 12: "ip", 13: "sp", 14: "lr", 15: "pc"}.get(r, f"r{r}")


def rom_votes(func: str, src: Path | None, p: Pass, final: Final):
    """vreg -> Counter(ROM register) over instructions aligned with the
    ROM's (same shape), via each final instruction's pre-coloring args."""
    from collections import Counter
    from align import compute, _key
    from match import compiler_for
    from srclines import line_at
    path, rom, ours, _, _, rows = compute(func, src, compiler_for(func))
    sm = difflib.SequenceMatcher(None, [_key(t, False) for _, t in rom], [_key(t, False) for _, t in ours],
                                 autojunk=False)
    pairs = {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for i, j in zip(range(i1, i2), range(j1, j2)):
                pairs[ours[j][0]] = (rom[i][1], ours[j][1])
    # The final pcode list is in code order, one entry per instruction
    # (pool words are not pcode). Its +0x24 offsets lag behind after a
    # jump table, so map by position.
    if len(final.pcode) != len(ours):
        sys.exit(f"xray: {len(final.pcode)} final pcode for {len(ours)} instructions")
    by_off = {o: (ptr, args) for (o, _), (ptr, _, _, args) in zip(ours, final.pcode)}
    lines = {}
    for o, (ptr, _) in by_off.items():
        ln = line_at(rows, o)
        for a in p.pcode.get(ptr, []):
            if a[0] == 0 and a[1] == p.cls and a[3] >= p.nreal and ln:
                lines.setdefault(a[3], set()).add(ln)
    votes = {}
    seen = 0
    for off, (rt, ot) in pairs.items():
        if off not in by_off:
            continue
        ptr, fargs = by_off[off]
        pre = p.pcode.get(ptr)
        if pre is None or len(pre) != len(fargs):
            continue
        seen += 1
        rregs = [REG_NUM[x] for x in REG_RE.findall(rt)]
        oregs = [REG_NUM[x] for x in REG_RE.findall(ot)]
        if len(rregs) != len(oregs):
            continue
        # Operand registers in our text, each matched to the next pcode
        # argument with that final register.
        cand = [(a[3], b[3]) for a, b in zip(fargs, pre) if a[0] == 0 and a[1] == p.cls]
        used = [False] * len(cand)
        for o, r in zip(oregs, rregs):
            for k, (fr, v) in enumerate(cand):
                if not used[k] and fr == o:
                    used[k] = True
                    if v >= p.nreal:
                        votes.setdefault(v, Counter())[r] += 1
                    break
    # The two instruction texts, for the what-ifs' predicted scores.
    rom_votes.texts = ([t for _, t in rom], [t for _, t in ours])
    rom_votes.offsets = [o for o, _ in ours]
    rom_votes.ptrline = {ptr: line_at(rows, o) for o, (ptr, _) in by_off.items()}
    return votes, len(pairs), seen, lines


def mismatches(color: dict, want: dict) -> list:
    return [v for v, r in want.items() if color.get(v) != r]


def _candidates(p: Pass, want: dict) -> "tuple[list, set]":
    """Mismatched vregs, plus the neighbours that hold the register each
    of them should have (they are what keeps it from getting it)."""
    bad = mismatches({v: c for v, (c, f) in p.color.items()}, want)
    cands = set(bad)
    actual = {v: c for v, (c, f) in p.color.items()}
    for v in bad:
        cands.update(u for u in p.nodes[v]["adj"] if u in p.nodes and actual.get(u) == want[v])
    return bad, cands


def merged(p: Pass, a: int, b: int) -> Pass:
    """A copy of the pass with vreg b folded into a (one variable for both:
    union of their overlaps). The caller picks the number via simulate's
    `number`."""
    import copy
    q = copy.copy(p)
    q.nodes = {}
    for v, n in p.nodes.items():
        if v == b:
            continue
        adj = [a if u == b else u for u in n["adj"]]
        if v == a:
            adj = adj + [a if u == b else u for u in p.nodes[b]["adj"]]
            adj = [u for u in adj if u not in (a, b)]
        q.nodes[v] = dict(n, adj=list(dict.fromkeys(adj)))
    q.nodes[a]["cost"] = p.nodes[a]["cost"] + p.nodes[b]["cost"]
    q.color = {v: c for v, c in p.color.items() if v != b}
    return q


def whatif_late(p: Pass, want: dict, limit: int = 6) -> list:
    """One or two vregs whose degree reaching K (pushed in a later sweep,
    so colored before the rest) leaves fewer mismatches."""
    import itertools
    bad, cands = _candidates(p, want)
    base = len(bad)
    out = []
    for c in [(v,) for v in sorted(cands)] + list(itertools.combinations(sorted(cands), 2)):
        left = len(mismatches(simulate(p, late=set(c))[1], want))
        if left < base:
            out.append((left, len(c), c))
    out.sort()
    return out[:limit]


def whatif_merge(p: Pass, want: dict, limit: int = 8, deadline: float = None) -> list:
    """Pairs of vregs the ROM keeps in the same register, that never live
    together and got different registers here: fold each pair into one
    variable (numbered as either) and keep those that leave fewer
    mismatches. [(left, a, b, numbered-as)]. banjo matched func_020e40bc
    (96 -> 0) with merges like these."""
    import time
    actual = {v: c for v, (c, f) in p.color.items()}
    base = len(mismatches(actual, want))
    vs = sorted(v for v in want if v in p.nodes and not p.nodes[v]["flags"] & 4)
    bad = set(mismatches(actual, want))
    out = []
    for i, a in enumerate(vs):
        for b in vs[i + 1:]:
            if a not in bad and b not in bad:
                continue
            if deadline and time.monotonic() > deadline:
                whatif.stopped = True
                return sorted(out)[:limit]
            if want[a] != want[b] or b in p.nodes[a]["adj"] or (actual.get(a) == want[a] and actual.get(b) == want[b]):
                continue
            q = merged(p, a, b)
            for as_ in (a, b):
                col = simulate(q, {a: as_} if as_ != a else None)[1]
                col[b] = col.get(a)
                left = len(mismatches(col, want))
                if left < base:
                    out.append((left, a, b, as_))
    out.sort()
    seen, best = set(), []
    for left, a, b, as_ in out:
        if (a, b) not in seen:
            seen.add((a, b))
            best.append((left, a, b, as_))
    return best[:limit]


WHATIF_SECONDS = float(os.environ.get("XRAY_WHATIF_SECONDS", "60"))


def whatif(p: Pass, want: dict, limit: int = 8, deadline: float = None) -> list:
    """Single renumberings (vreg v moved just below or above vreg u in the
    scan order) that leave fewer mismatches. [(left, v, 'below'/'above', u)]."""
    bad, cands = _candidates(p, want)
    base = len(bad)
    out = []
    # Positions next to the other candidates and to v's own neighbours:
    # moving past anything else changes nothing in the competition.
    import time
    for v in sorted(cands):
        vs = sorted(cands | {u for u in p.nodes[v]["adj"] if u in p.nodes})
        if deadline and time.monotonic() > deadline:
            whatif.stopped = True
            break
        for u in vs:
            if u == v:
                continue
            for side, d in (("below", -0.5), ("above", 0.5)):
                left = len(mismatches(simulate(p, {v: u + d})[1], want))
                if left < base:
                    out.append((left, v, side, u))
    # Keep the closest move per (v, outcome).
    seen, best = set(), []
    for left, v, side, u in sorted(out, key=lambda t: (t[0], abs(t[3] - t[1]))):
        if (v, left) not in seen:
            seen.add((v, left))
            best.append((left, v, side, u))
    return best[:limit]


def whatif_edges(p: Pass, want: dict, limit: int = 8, deadline: float = None) -> list:
    """Interferences whose removal (one, or two of the same vreg) leaves
    fewer mismatches: the ROM's graph lacks that overlap. [(left, v, (u..))]."""
    import itertools
    import time
    bad, cands = _candidates(p, want)
    base = len(bad)
    out = []
    for v in sorted(cands):
        nb = [u for u in p.nodes[v]["adj"] if u >= p.nreal and u in p.nodes]
        combos = [(u,) for u in nb]
        if len(nb) <= 24:
            combos += list(itertools.combinations(nb, 2))
        for c in combos:
            if deadline and time.monotonic() > deadline:
                whatif.stopped = True
                break
            drop = {frozenset((v, u)) for u in c}
            left = len(mismatches(simulate(p, drop=drop)[1], want))
            if left < base:
                out.append((left, len(c), v, c))
    out.sort()
    seen, best = set(), []
    for left, _, v, c in out:
        if (v, left) not in seen:
            seen.add((v, left))
            best.append((left, v, c))
    return best[:limit]


def param_names(text: str, func: str) -> list[str]:
    m = re.search(r"\b" + re.escape(func) + r"\s*\(([^)]*)\)\s*\{", text)
    if not m:
        return []
    out = []
    for prm in m.group(1).split(","):
        ids = re.findall(r"[A-Za-z_]\w*", prm.split("[")[0])
        if len(ids) > 1:
            out.append(ids[-1])
    return out


def kind(p: Pass, v: int, params: list) -> str:
    name = p.nodes[v]["name"]
    if name in params:
        return "param"
    if name.startswith("@"):
        return "frontend"
    if name and name not in ("-", "?"):
        return "local"
    return "temp"


def constants(p: Pass) -> set:
    """Temps whose every defining instruction reads no register but pc:
    a constant or an address the code generator loads."""
    defs = {}
    for ptr in p.order:
        args = p.pcode[ptr]
        reads = {a[3] for a in args if a[0] == 0 and a[1] == p.cls and a[2] & 1}
        for a in args:
            if a[0] == 0 and a[1] == p.cls and a[2] & 2 and a[3] >= p.nreal:
                defs.setdefault(a[3], []).append(reads - {15, a[3]})
    return {v for v, rs in defs.items() if all(not r for r in rs) and kind(p, v, []) == "temp"}


# Opcodes 0x501000 accepts outright: iLDA, iLDC, lda, ldconst, Thumb forms.
REMAT_OPS = {0x17, 0x1B, 0x80, 0x81, 0x1CE, 0x1E6, 0x1E7, 0x200}


def remat(p: Pass) -> dict:
    """Rematerializable vregs -> their one defining pcode, as 0x50b4a0
    marks them at the end of graph construction (pikmin lanes 111, 116):
    after coalescing, exactly one definition (node flags 0x30/0x800 clear,
    a pair's second register skipped) that passes 0x501000: condition AL,
    pcode flags & 0x300 == 0, and iLDA/iLDC/lda/ldconst, `mov Rd,#imm`,
    `add Rd,sp,#imm`, a copy of sp, or a Thumb form. Their spill cost is
    L - D - C instead of 2L + D - C (0x592340); spilled, the def is deleted
    and cloned before each reading instruction (0x592c50, 0x592ba0), with no
    stack slot (0x592a10). The frame base is taken as sp: frame-pointer
    frames and the RWPI base copy are not modelled."""
    defs = {}
    for ptr in p.order:
        args = p.pcode[ptr]
        i = 0
        while i < len(args):
            k, cls, eff, reg = args[i]
            if k == 0 and cls == p.cls and eff & 2 and reg >= p.nreal and reg in p.nodes \
                    and not p.nodes[reg]["flags"] & 0x30:
                if eff & 0x20:
                    i += 1
                else:
                    defs.setdefault(reg, []).append(ptr)
            i += 1
    out = {}
    for v, ds in defs.items():
        if len(ds) != 1 or p.nodes[v]["flags"] & 0x800:
            continue
        h, args = p.hdr.get(ds[0]), p.pcode[ds[0]]
        if h is None or h[0x2A] != 14 or struct.unpack_from("<I", h, 0xC)[0] & 0x300:
            continue
        op = struct.unpack_from("<h", h, 0x28)[0]
        rn = args[1][3] if len(args) > 1 else None
        if (op in REMAT_OPS or (op == 0xB2 and h[0x2B] == 1) or (op == 0x6D and h[0x2B] == 1 and rn == 13)
                or (op in (0x7B, 0x1DF) and rn == 13)):
            out[v] = ds[0]
    return out


# Address and pool-constant temps a pointer local can hold (pikmin lanes 113,
# 126, 129). A pointer object is numbered with the locals (later declaration,
# lower number), below every code generator temp, so it can be colored after
# a local the temp is colored before. Only in a loop: there the load is hoisted
# and held; in straight-line code it is re-emitted at each use and a pointer
# local changes nothing (lane 129 mech.c A, P).
OBJ_ADDR_OPS = {0x17: "iLDA", 0x80: "lda"}       # an address (the fixtures cover a global's only)
OBJ_POOL_OPS = {0x1B: "iLDC", 0x81: "ldconst"}   # a pool word: an I/O address or a large constant


def def_op(p: Pass, v: int):
    """The opcode of v's definitions when they all have the same one, else None."""
    ops = set()
    for ptr in p.order:
        for a in p.pcode[ptr]:
            if a[0] == 0 and a[1] == p.cls and a[2] & 2 and a[3] == v and ptr in p.hdr:
                ops.add(struct.unpack_from("<h", p.hdr[ptr], 0x28)[0])
    return ops.pop() if len(ops) == 1 else None


def whatif_object(p: Pass, want: dict, params: list, consts: set, limit: int = 6) -> list:
    """Address/pool-constant temps numbered just below a local or @N object
    they interfere with, as a pointer local declared after that variable
    would be: [(left, temp, object, opcode)], the best object per temp.
    func_ov003_0213be28 (lane 129): v253 below idx, 15 -> 13 vregs."""
    actual = {v: c for v, (c, f) in p.color.items()}
    base = len(mismatches(actual, want))
    live = {v for v, n in p.nodes.items() if not n["flags"] & 4}
    objs = {v for v in live if kind(p, v, params) in ("local", "frontend")}
    rm = remat(p)
    best = {}
    for k in sorted(live):
        if kind(p, k, params) != "temp" or not (k in consts or k in rm):
            continue
        op = def_op(p, k)
        if op not in OBJ_ADDR_OPS and op not in OBJ_POOL_OPS:
            continue
        for u in sorted(set(p.nodes[k]["adj"]) & objs, reverse=True):
            left = len(mismatches(simulate(p, {k: u - 0.5})[1], want))
            if left < base and (k not in best or left < best[k][0]):
                best[k] = (left, k, u, op)
    return sorted(best.values())[:limit]


def object_hint(p: Pass, k: int, u: int, op: int, prop_off: bool) -> str:
    n = p.nodes[u]["name"]
    nu = n if n and n not in ("-", "?") and not n.startswith("@") else f"v{u}'s variable"
    if n.startswith("@"):
        nu += (f" ({n} is a later live range: give that range its own variable declared in its block, "
               f"func_020525e8's second arm)")
    if prop_off:
        return (f"propagation is off: a local holding the value, declared after {nu}, is already an object "
                f"(\"Colouring order and the 8-clique rule\")")
    if op in OBJ_ADDR_OPS:
        return (f"hold the address in a pointer local declared after {nu} (`T *q; q = &sym;`, or `T **q` for a "
                f"global pointer), assigned before the loop where the hoisted load sits, and use it through q "
                f"(func_ov003_0213be28; \"Colouring order and the 8-clique rule\"). The load moves to q's "
                f"assignment. A loop-bottom re-assignment is not needed, and in some loops it gives the temp "
                f"back or changes code")
    return (f"if the word is an address used as a base: a pointer local declared after {nu}, assigned before "
            f"the loop and re-assigned at the loop bottom (no code; the pool load moves to the first "
            f"assignment); a plain pointer local is propagated away (func_020525e8; \"Colouring order and "
            f"the 8-clique rule\"). Any other constant has no code-free spelling with propagation on: a held "
            f"constant re-assigned at the bottom adds moves (\"Colouring order and the 8-clique rule\")")


def renumber_hint(p: Pass, hi: int, lo: int, params: list, info: dict, consts: set = frozenset()) -> str:
    """How source could give vreg `hi` a higher number than `lo` (or the
    same effect through the sweeps). Rules: docs/research/mwcc-regalloc.md."""
    kh, kl = kind(p, hi, params), kind(p, lo, params)

    def nm(v):
        n = p.nodes[v]["name"]
        return n if n and n not in ("-", "?") else f"v{v}"
    nh, nl = nm(hi), nm(lo)
    if lo in consts and kl == "temp":
        h = (f"{nl} holds a constant the code generator loads (a temp, numbered above every local): "
             f"hold the constant in a local under `#pragma opt_propagation off` so it gets a local's "
             f"number (a narrow type avoids an extra `and`; func_020fe260)")
    elif kh == "param":
        h = (f"{nh} is a param (numbered first): carry its value in a local or block-local value "
             f"instead, or let its degree reach K={p.k} so it waits for a later sweep: separate locals "
             f"rather than reused params, without `opt_lifetimes off` (func_020faea8)")
    elif kh == "local" and kl == "local":
        h = (f"declare {nh} before {nl} (cross-block locals are numbered in reverse declaration order; "
             f"this moves only each variable's first live range in code order)")
    elif kh == "temp" and kl == "temp":
        h = (f"compute {nh}'s value after {nl}'s (temps, incl. locals used within one block, "
             f"are numbered in code order)")
    elif kh in ("local", "frontend") and kl == "temp":
        # Objects number params < @N < named locals (reverse declaration)
        # < code generator temps (pikmin lane 85).
        if kh == "frontend":
            h = (f"{nh} is an @N object (a later live range of a local, or an optimizer temp), numbered "
                 f"below every named local and temp, so it cannot go above {nl}: keep that value within one "
                 f"block (it becomes a temp) computed after {nl}'s")
        else:
            h = (f"{nh} is a cross-block local, numbered below every code generator temp, so it cannot go "
                 f"above {nl}: keep that value within one block (it becomes a temp) computed after {nl}'s, "
                 f"or make {nl}'s value a named local declared after {nh} and read after a join, under "
                 f"`#pragma opt_propagation off` (otherwise the local is propagated away; pikmin lane 85)")
    elif kh == "frontend" and kl in ("local", "param"):
        h = (f"{nh} is an @N object, a later live range of a local or an optimizer temp (loop "
             f"invariant, CSE: those no source order renumbers). As a live range (only the first range in "
             f"code order keeps the "
             f"local's own number; a parameter also keeps its earliest separately assigned range "
             f"besides its incoming value, mwccarm-rnd): make this range the variable's first in code "
             f"order, or give it its own variable declared before {nl}")
    elif kh == "frontend" and kl == "frontend":
        h = (f"{nh} and {nl} are later live ranges: they are colored earlier when their variable is "
             f"used first in the code, and within one variable the last range in code goes first; "
             f"use a variable first used earlier for {nh}, or later for {nl}")
    else:
        h = f"{nh} ({kh}) needs a higher number than {nl} ({kl})"
    if info.get(hi, (0,))[0] == info.get(lo, (0,))[0] and info.get(hi, (1,))[0] > 1:
        h += (f"; or, since both wait for sweep {info[hi][0]}, let {nl} simplify in an earlier "
              f"sweep (fewer values live with it)")
    elif info.get(hi, (0,))[0] < info.get(lo, (0,))[0]:
        h += f"; or give {nh} more overlaps so it waits for sweep {info[lo][0]} or later"
    return h


# -- source edits for the levers converted on the game (pikmin lane 133) -----
#
# Each matches a what-if that only renumbers (same instructions, same order
# before allocation) by the classes and data flow of the two vregs, and names
# the spelling that converted it.

def dataflow(p: Pass) -> dict:
    """vreg -> [(defining pcode, vregs it reads)], and vreg -> reading pcodes."""
    defs, uses = {}, {}
    for ptr in p.order:
        regs = [a for a in p.pcode[ptr] if a[0] == 0 and a[1] == p.cls]
        rd = {a[3] for a in regs if a[2] & 1}
        for a in regs:
            if a[2] & 2 and a[3] in p.nodes:
                defs.setdefault(a[3], []).append((ptr, rd))
        for r in rd:
            uses.setdefault(r, []).append(ptr)
    return dict(defs=defs, uses=uses)


def _ancestors(flow: dict, v: int, depth: int = 4) -> set:
    out, todo = set(), [(v, 0)]
    while todo:
        x, d = todo.pop()
        for _, rd in flow["defs"].get(x, []):
            for y in rd - {x} - out:
                out.add(y)
                if d + 1 < depth:
                    todo.append((y, d + 1))
    return out


def lever_edit(p: Pass, hi: int, lo: int, cross: list, params: list, ctx: dict) -> "str | None":
    """The converted source edit that numbers `hi` above `lo`, or None.
    ctx: flow, ins (pcode ptr -> our instruction text), consts, prop_off,
    info, final. Lever 4's held address/constant is whatif_object's (lane 129)."""
    flow, ins, info = ctx["flow"], ctx["ins"], ctx["info"]
    defs, uses = flow["defs"], flow["uses"]
    kh, kl = kind(p, hi, params), kind(p, lo, params)

    def nm(v):
        n = p.nodes[v]["name"]
        return n if n and n not in ("-", "?") else f"v{v}"

    def text(v):
        ds = defs.get(v, [])
        return ins.get(ds[0][0], "") if len(ds) == 1 else ""

    def load(v):
        t = text(v)
        return t.startswith("ldr") and "[" in t

    def reads(a, b):
        return any(b in rd for _, rd in defs.get(a, []))

    def mem(v):
        return [q for q in uses.get(v, []) if ins.get(q, "")[:3] in ("ldr", "str") and "[" in ins.get(q, "")]
    classes = {_vclass(p, w, params, ctx["consts"]) for w in cross if w not in (hi, lo)}
    if kh == "local" and kl == "local" and classes <= {"L"}:
        return (f"declare {nm(hi)} before {nm(lo)}, or {nm(lo)} in a later nested block (a later declaration "
                f"numbers lower; func_02065780, func_020b3208; \"Colouring order and the 8-clique rule\")")
    # The three temp levers converted under `opt_propagation off` and outside
    # blocks scheduled in register-pressure mode (func_ov003_0213a300: such a
    # statement move predicted 0, measured 13).
    if (kh == "temp" and kl == "temp" and classes <= {"T"} and ctx["prop_off"]
            and not pressure_blocks(p, ctx["final"], [hi, lo] + list(cross))):
        if reads(hi, lo) and len(defs.get(hi, [])) == 1 and load(lo):
            return (f"read {nm(lo)}'s load (`{text(lo)}`) into a local in a statement of its own before the one "
                    f"computing {nm(hi)} (`n = s->f; c = n * K;`): an assignment reserves its result before its "
                    f"operands, so the local's load is numbered first (func_ov004_0213a670; \"Vreg numbering "
                    f"and xray's what-ifs\")")
        if reads(lo, hi) and text(lo)[:3] == "add" and mem(lo) and text(hi)[:3] in ("mul", "mla", "lsl"):
            return (f"assign {nm(lo)} (`{text(lo)}`) first, computing {nm(hi)}'s value inside it (`e = &a[i];` "
                    f"before `o = i * K;`): its result is reserved before its operands, and the later equal "
                    f"expression reuses the value (func_020aa964; \"Vreg numbering and xray's what-ifs\")")
        if load(hi) and not reads(hi, lo) and hi not in _ancestors(flow, lo):
            for c in uses.get(hi, []):
                rd = {a[3] for a in p.pcode[c] if a[0] == 0 and a[1] == p.cls and a[2] & 1}
                if any(lo == x or lo in _ancestors(flow, x) for x in rd - {hi}):
                    return (f"split the statement where {nm(hi)}'s load (`{text(hi)}`) meets the value of "
                            f"{nm(lo)}: assign that other operand to the variable first, then combine it with "
                            f"the load in a second statement (`y = (a * t[i]) >> 12; y = s->f + y;`; "
                            f"func_020d52e0; \"Vreg numbering and xray's what-ifs\")")
    if kh == "frontend" and kl == "temp" and len(defs.get(hi, [])) == 1:
        rd = defs[hi][0][1]
        if hi not in rd and rd - {15} and text(hi)[:3] in ("add", "sub", "mla") and mem(hi):
            return (f"{nm(hi)} is an address (`{text(hi)}`) shared across statements: hold it in a block-scoped "
                    f"pointer where it is used (`{{ T *bp = &x[i].f; f(bp); bp->g = ...; }}`), so it is a temp "
                    f"computed after {nm(lo)} (func_020b2ff0; \"Vreg numbering and xray's what-ifs\")")
    return None


def decl_block(text: str, func: str, name: str) -> "int | None":
    """Offset of the `{` that opens the block declaring `name` in FUNC's
    body, or None when not found or declared more than once (which
    declaration a vreg is cannot be told from the name)."""
    m = re.search(rf"\b{re.escape(func)}\s*\([^;{{]*\)\s*\{{", text)
    if not m:
        return None
    stack, opens, end = [], {}, len(text)
    for i in range(m.end() - 1, len(text)):
        if text[i] == "{":
            stack.append(i)
        elif text[i] == "}":
            opens[i] = stack.pop()
            if not stack:
                end = i
                break
    body = text[:end]
    ds = list(re.finditer(rf"^[ \t]*(?!(?:return|goto|else|case|do)\b)(?:(?:const|volatile|unsigned|signed|struct|"
                          rf"register)[ \t]+)*[A-Za-z_]\w*[ \t*]+(?:[^;(){{}}\n=]*,[ \t*]*)?{re.escape(name)}[ \t]*"
                          rf"[;,=\[]", body[m.end():], re.M))
    if len(ds) != 1:
        return None
    at = m.end() + ds[0].start()
    inner = [o for c, o in opens.items() if o < at < c]
    return max(inner) if inner else m.end() - 1


def whatif_swap(p: Pass, want: dict, params: list, ok=None, limit: int = 6, deadline: float = None) -> list:
    """Two cross-block named locals exchanging numbers (their declarations
    swapped), at least one of them a candidate: [(left, a, b)]. A single
    move past every vreg between them also crosses the others (func_020b3208
    col/cnt: no single move helps, the swap leaves 0; lanes 113, 119).
    `ok(a, b)` filters the pairs first."""
    import time
    bad, cands = _candidates(p, want)
    base = len(bad)
    locs = sorted(v for v, n in p.nodes.items() if not n["flags"] & 4 and kind(p, v, params) == "local")
    out = []
    for i, a in enumerate(locs):
        for b in locs[i + 1:]:
            if a not in cands and b not in cands or ok and not ok(a, b):
                continue
            if deadline and time.monotonic() > deadline:
                whatif.stopped = True
                return sorted(out)[:limit]
            left = len(mismatches(simulate(p, {a: b, b: a})[1], want))
            if left < base:
                out.append((left, a, b))
    # The closest pair per (outcome, vreg): one local swapped with each of
    # several others often gives the same colors.
    seen, best = set(), []
    for left, a, b in sorted(out, key=lambda t: (t[0], t[2] - t[1])):
        if (left, a) not in seen and (left, b) not in seen:
            seen.update(((left, a), (left, b)))
            best.append((left, a, b))
    return best[:limit]


# -- statement moves (pikmin lanes 132, 144) ----------------------------------
#
# Code generation numbers its temps statement by statement, so a statement
# moved in the source takes its temps' numbers along: they fall between the
# temps of the statements around its new place (named locals and @N keep
# theirs). When the first (before allocation) schedule of the moved input
# still gives the dumped order, the instructions, their order and so the
# interference graph do not change and only that numbering acts: the what-if
# is exact (func_0203f708: the kept move undone predicts 71, measured 71).
# A move that changes that order, or into another block, also changes
# liveness, which the dump cannot rebuild (it has no block successors; lane
# 132 rebuilt it with a hook that dumps them), so xray marks it unreliable.

MOVE_FLAG = {"P": "its block was scheduled in register-pressure mode before allocation (replayed from the dumped "
                  "picks)",
             "Y": "it crosses a call",
             "K": "a constant crossing a call (a call ends constant reuse, so the move can add a register: not "
                  "scorable)",
             "R": "opt_propagation on (the assignment may be forwarded differently)",
             "C": "in a block code generation cut at 100 pcodes (the move can shift the cut)"}


def _h(p: Pass, q: int, off: int, fmt: str = "<I") -> int:
    return struct.unpack_from(fmt, p.hdr[q], off)[0]


def _defs(p: Pass, ptrs) -> list:
    return [a[3] for q in ptrs for a in p.pcode[q] if a[0] == 0 and a[1] == p.cls and a[2] & 2 and a[3] >= p.nreal]


def move_context(p: Pass, final: Final, ptrline: dict) -> dict:
    """The statement of each pcode (header +0x20, pointers increase in source
    order; a pcode with 0 there belongs to the next statement created, by the
    sequence at +0x18), its line (most of its pcode's), its block, and each
    temp's defining statement rank."""
    import bisect
    from collections import Counter
    seq = {q: _h(p, q, 0x18) for q in p.order}
    sp = {q: _h(p, q, 0x20) for q in p.order}
    nz = sorted((seq[q], sp[q]) for q in p.order if sp[q])
    keys = [k for k, _ in nz]
    st = {}
    for q in p.order:
        j = bisect.bisect_right(keys, seq[q])
        st[q] = sp[q] or (nz[j][1] if j < len(nz) else (nz[-1][1] if nz else 0))
    votes = {}
    for q in p.order:
        if sp[q] and ptrline.get(q) is not None:
            votes.setdefault(st[q], Counter())[ptrline[q]] += 1
    rank = {k: i for i, k in enumerate(sorted(set(st.values())))}
    ds = {}
    for q in p.order:
        for v in _defs(p, [q]):
            n = p.nodes.get(v)
            if n is not None and n["name"] in ("", "-") and not n["flags"] & 4:
                ds[v] = min(ds.get(v, 1 << 30), rank[st[q]])
    # Later backend passes number their temps after all of code generation's
    # while their pcode keep early sequence numbers: a new population starts
    # where the defining statement drops by more than 15 against the five
    # temps before and stays down (medians).
    xs = sorted(ds)
    med = lambda a: sorted(a)[len(a) // 2]
    cuts = []
    for i in range(5, len(xs) - 4):
        if max(ds[xs[i]], med([ds[v] for v in xs[i:i + 5]])) < med([ds[v] for v in xs[i - 5:i]]) - 15 \
                and (not cuts or i - xs.index(cuts[-1]) > 5):
            cuts.append(xs[i])
    cut = {b for s in final.splits for b in s[:2]}
    block = {q: i for i, b in enumerate(p.blocks) for q in b}
    dblk, dop, later = {}, {}, set()
    for q in p.order:
        for v in _defs(p, [q]):
            dblk.setdefault(v, block[q])
            dop.setdefault(v, _h(p, q, 0x28, "<h"))
    # A later pass's temps: past a population cut, or numbered after a temp of one of the next 8 statements
    # (code generation numbers statement by statement); lda temps follow the general rule
    lower = []
    for v in xs:
        later_first = [u for u in lower if ds[v] < ds[u] <= ds[v] + 8]
        lower.append(v)
        if dop[v] != 0x80 and (later_first or any(v >= x for x in cuts)):
            later.add(v)
    return dict(p=p, final=final, stmt=st, line={k: c.most_common(1)[0][0] for k, c in votes.items()},
                block=block, rank=rank, ds=ds, cuts=cuts, dblk=dblk, dop=dop, later=later,
                cutblock={q for q in p.order if _h(p, q, 8) in cut})


def move_numbers(m: dict, S: list, T: list, side: str) -> dict:
    """vreg -> fractional number for the moved statement's temps. Code
    generation's: between the temps (same population) of the statements
    before its new place and those after it, within 8 statements each side
    when there are any there (a switch's dispatch or a loop test is generated
    out of source order). A later pass's (a division's shifts and adds, some
    loads; not lda): it numbers the blocks in order and each block backward,
    so these sit above those of the same block's later statements and below
    its earlier ones' (func_ov003_021372b8)."""
    ds, seg = m["ds"], lambda v: sum(1 for x in m["cuts"] if v >= x)
    temps = sorted({v for v in _defs(m["p"], S) if v in ds})
    if not temps or not T:
        return {}
    tk = m["rank"][m["stmt"][T[0]]]
    pos = tk - 0.5 if side == "before" else tk + 0.5
    late = m["later"]
    groups = [(None, [v for v in temps if v in late])] + \
        [(g, [v for v in temps if v not in late and seg(v) == g]) for g in sorted({seg(v) for v in temps})]
    out = {}
    for g, tg in groups:
        if not tg:
            continue
        if g is None:
            same = [(v, d) for v, d in ds.items() if v in late and v not in temps and m["dblk"][v] == m["dblk"][tg[0]]]
            lo = [v for v, d in same if d > pos]
            hi = [v for v, d in same if d < pos]
        else:
            others = [(v, d) for v, d in ds.items() if v not in temps and v not in late and seg(v) == g]
            for w in (8, 1 << 30):
                lo = [v for v, d in others if pos - w <= d < pos]
                hi = [v for v, d in others if pos < d <= pos + w]
                if lo or hi:
                    break
        if hi:
            b = min(hi)
            a = max([v for v in lo if v < b] or [b - 1])
        elif lo:
            a = max(lo)
            b = a + 1
        else:
            continue
        out.update({v: a + (k + 1) * (b - a) / (len(tg) + 1) for k, v in enumerate(tg)})
    return out


def move_gate(m: dict, S: list, T: list, side: str) -> dict:
    """The first schedule of the block holding S and T replayed with S's
    pcode moved before/after T's: gate 'same' (the dumped order again),
    'changed', 'invalid' (a dependence would be reversed) or 'unknown'.
    Calls are barriers: S may cross one when that is the only reversed
    dependence and S reads no physical register; the barrier edges are then
    re-pointed (crossed)."""
    p, final = m["p"], m["final"]
    pre = [b for b in final.blocks if b["coloring"]]
    seen = {q for b in pre for q in b["dag"]}
    both = [q for q in S + T if q in seen]
    b = next((b for b in reversed(pre) if both and all(q in b["dag"] for q in both)), None)
    if b is None:
        return dict(gate="unknown")
    G = b["dag"]
    order = list(G)
    S = [q for q in order if q in S]       # spill code has no DAG node
    rest = [q for q in order if q not in S]
    tp = [rest.index(q) for q in T if q in rest]
    if not tp or not S:
        return dict(gate="unknown")
    k = min(tp) if side == "before" else max(tp) + 1
    new = rest[:k] + S + rest[k:]
    pos = {q: j for j, q in enumerate(new)}
    dag = {q: list(G[q]["succ"]) for q in order}
    bad = [(q, s) for q in new for s, _ in dag[q] if s in pos and pos[s] < pos[q]]
    if bad:
        Ss = set(S)
        call = lambda q: q in p.hdr and _h(p, q, 0xc) & 8
        phys = any(a[0] == 0 and a[1] == 0 and a[2] & 1 and a[3] < p.nreal and a[3] != 13 for q in S for a in p.pcode[q])
        if phys or not all(call(q) and s in Ss or call(s) and q in Ss for q, s in bad):
            return dict(gate="invalid")
        calls = [q for q in new if call(q)]
        dag = {q: [(x, l) for x, l in d if not (q in Ss and call(x) or call(q) and x in Ss)] for q, d in dag.items()}
        for s in S:
            nxt = [x for x in calls if pos[x] > pos[s]]
            prev = [x for x in calls if pos[x] < pos[s]]
            if nxt:
                dag[s].append((nxt[0], 0))
            if prev:
                dag[prev[-1]].append((s, 0))
    key = lambda f: {q: G[q][f] for q in order}
    try:
        if list_schedule(order, {q: list(G[q]["succ"]) for q in order}, key("latency"), key("cycles"),
                         key("rank"), b["decisions"]) != b["order"]:
            return dict(gate="unknown")
        out = list_schedule(new, dag, key("latency"), key("cycles"), key("rank"), b["decisions"])
    except ValueError:
        return dict(gate="unknown")
    return dict(gate="same" if out == b["order"] else "changed", crossed=bool(bad),
                pressure=any(d["pressure"] for d in b["decisions"]))


def move_rows(m: dict, prop_on: bool, deadline: float = None, only: tuple = None) -> list:
    """Every move of one statement (one block, no branch, call or condition
    setter) to just before/after another statement of its block, all the
    statements between in that block too: [dict(S, T, side, line, to, gate,
    flags, number)], gates 'same' and 'changed'; `only` = (line, to, side)
    keeps that move whatever its gate."""
    import time
    p, st, blk = m["p"], m["stmt"], m["block"]
    sb = {}
    for q in p.order:
        sb.setdefault(st[q], set()).add(blk[q])
    allk = sorted(sb)
    rows = []
    for bi, b in enumerate(p.blocks):
        g = {}
        for q in b:
            g.setdefault(st[q], []).append(q)
        keys = sorted(g)
        for i, ks in enumerate(keys):
            S = g[ks]
            if sb[ks] != {bi} or any(_h(p, q, 0xc) & (1 | 8 | 0x800) for q in S):
                continue
            for kt in keys:
                for side in ("before", "after"):
                    if kt == ks or (side == "before" and kt == (keys[i + 1] if i + 1 < len(keys) else None)) \
                            or (side == "after" and kt == (keys[i - 1] if i else None)):
                        continue
                    lo, hi = sorted((ks, kt))
                    if any(sb[k] != {bi} for k in allk if lo < k < hi) \
                            or only and (m["line"].get(ks), m["line"].get(kt), side) != only:
                        continue
                    if deadline and time.monotonic() > deadline:
                        whatif.stopped = True
                        return rows
                    r = move_gate(m, S, g[kt], side)
                    if r["gate"] not in ("same", "changed") and not only:
                        continue
                    const = len(S) == 1 and _h(p, S[0], 0x28, "<h") in (0xb2, 0xbd) and len(p.pcode[S[0]]) == 2 \
                        and p.pcode[S[0]][1][0] == 2
                    x = r.get("crossed")
                    flags = ("P" if r.get("pressure") else "") + ("K" if const and x else "Y" if x else "") \
                        + ("R" if prop_on else "") + ("C" if m["cutblock"] & set(S + g[kt]) else "")
                    rows.append(dict(r, S=S, T=g[kt], side=side, line=m["line"].get(ks), to=m["line"].get(kt),
                                     flags=flags, number=move_numbers(m, S, g[kt], side)))
    return rows


def const_copies(p: Pass, final: Final) -> Pass:
    """p with the arguments of constants the after-allocation CSE (0x471caa)
    turned into `mov rX, rH` extended by that physical source, so whatif_text
    re-registers their destination (it skips pcode whose argument count
    changed; pikmin lane 132)."""
    import copy
    actual = {v: c for v, (c, f) in p.color.items()}
    q = copy.copy(p)
    q.pcode = dict(p.pcode)
    infinal = {ptr for ptr, _, _, _ in final.pcode}
    gone = {}
    for ptr in p.order:
        a = p.pcode[ptr]
        if ptr not in infinal and len(a) == 2 and a[0][0] == 0 and a[0][2] & 2 and a[1][0] == 2 and a[0][3] >= p.nreal:
            gone.setdefault(actual.get(a[0][3]), []).append(a[0][3])
    for ptr, _, op, fa in final.pcode:
        a = q.pcode.get(ptr)
        if a is None and op == 0x7b and len(fa) == 2 and fa[0][0] == 0 and fa[1][0] == 0 and gone.get(fa[0][3]):
            q.pcode[ptr] = [(0, 0, 2, gone[fa[0][3]].pop(0)), fa[1]]
        elif a is not None and len(a) == 1 and len(fa) == 2 and a[0][2] & 2 and fa[1][0] == 0 and fa[1][3] < p.nreal:
            q.pcode[ptr] = [a[0], fa[1]]
    return q


def analyse(func: str, src: Path | None, seconds: float = 20) -> dict:
    """The data search.py's xray mode needs: the last pass, the ROM's
    register per vreg (`want`), source lines per vreg, param names, sweep
    info and the renumbering what-ifs that leave fewer mismatches."""
    import time
    path, sym, ps, final, _ = run(func, src)
    p = ps[-1]
    _, sim = simulate(p)
    actual = {v: c for v, (c, f) in p.color.items()}
    votes, _, _, lines = rom_votes(func, src, p, final)
    want = {v: c.most_common(1)[0][0] for v, c in votes.items()}
    info = {}
    simulate(p, info=info)
    out = dict(path=path, p=p, want=want, lines=lines, info=info,
               params=param_names(path.read_text() if path.exists() else "", func),
               simok=all(sim.get(v) == actual[v] for v in sim),
               bad=mismatches(actual, want), moves=[])
    if out["bad"] and out["simok"]:
        whatif.stopped = False
        out["moves"] = whatif(p, want, limit=12, deadline=time.monotonic() + seconds)
    return out


def absorbed(p: Pass, final) -> list:
    """Named variables copy coalescing merged into an @N or code
    generator temp before coloring: [(merged vreg, root vreg)]."""
    def nm(v):
        return p.nodes.get(v, {}).get("name") or ""
    return [(v, r) for v, r in getattr(final, "unions", [])
            if nm(v) not in ("", "-", "?") and not nm(v).startswith("@") and (nm(r) in ("", "-") or nm(r).startswith("@"))]


# -- what-if consequences: predicted score, tag, caveats (pikmin lane 94) ----
#
# xray's "N left" counts traced vregs whose register differs from the ROM's;
# match.py's score counts aligned instruction differences, so the two differ
# (func_ov003_0213a300: 2 vregs, score 4). For each what-if the report also
# prints the score the what-if's colours alone would give: our text with its
# registers changed, and each block the after-allocation scheduler ran on
# scheduled again under the register dependences those colours make. That
# holds only when the source change leaves the instructions and their order
# before allocation alone; the tag says how far a source change can do that.

TAGS = ("register-only", "statement move", "needs a pragma", "no spelling")
# Register names as objdump (and so match.py check) prints them.
OBJDUMP_REG = {10: "sl", 11: "fp", 12: "ip", 13: "sp", 14: "lr", 15: "pc"}


def _canon(t: str) -> str:
    return REG_RE.sub(lambda m: f"r{REG_NUM[m.group(0)]}", t)


def text_score(rom: list, ours: list) -> int:
    """match.py's score metric (score_detail: difflib over _norm_insn of the
    ROM's and our instruction text). Relocation targets, which match.py also
    counts, do not show in the text, and a match there is 0, not max(1, ...)."""
    sys.path.insert(0, str(TOOLS))
    from match import _norm_insn
    a = [_norm_insn(_canon(t)) for t in rom]
    b = [_norm_insn(_canon(t)) for t in ours]
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")


def _reg_succ(order: list, args: dict) -> dict:
    """after_allocation's register dependences: a write (operand k) before the
    next readers and the next writer of that register (the producer's latency
    when k == 0, else 0), a read before the next writer (0). {p: {q: latency}}."""
    succ = {p: {} for p in order}
    defs, uses = {}, {}
    for p in reversed(order):
        regs = [(k, a) for k, a in enumerate(args[p]) if a[0] == 0 and a[1] == 0]
        for k, a in regs:
            if a[2] & 2:
                for q in uses.get(a[3], []) + defs.get(a[3], []):
                    if q != p and q not in succ[p]:
                        succ[p][q] = None if k == 0 else 0
                defs[a[3]], uses[a[3]] = [p], []
        for k, a in regs:
            if a[2] & 1:
                for q in defs.get(a[3], []):
                    if q != p and q not in succ[p]:
                        succ[p][q] = 0
                uses.setdefault(a[3], []).append(p)
    return succ


def whatif_text(p: Pass, final: Final, ours: list, col: dict) -> "tuple[list, int]":
    """Our instruction text (`ours`, one per final pcode) with the colours
    `col` (vreg -> register): operands re-registered as rom_votes pairs them,
    and each block the after-allocation scheduler ran on scheduled again (its
    dumped DAG minus the edges our registers explain, plus the edges the new
    registers make). Returns (text, blocks whose order changes). pikmin lane
    94: rebuilds every after-allocation DAG of 15 drafts (301 blocks) and
    predicts a fixture's text after a renumbering exactly."""
    ptrs = [ptr for ptr, _, _, _ in final.pcode]
    fargs = {ptr: a for ptr, _, _, a in final.pcode}
    new, text = {}, {}
    for (ptr, _, _, a), t in zip(final.pcode, ours):
        pre = p.pcode.get(ptr)
        if pre is None or len(pre) != len(a):
            new[ptr], text[ptr] = a, t
            continue
        new[ptr] = [(x[0], x[1], x[2], col.get(y[3], x[3]) if x[0] == 0 and x[1] == p.cls and y[3] >= p.nreal
                     else x[3]) for x, y in zip(a, pre)]
        cand = [(x[3], y[3]) for x, y in zip(a, pre) if x[0] == 0 and x[1] == p.cls]
        used = [False] * len(cand)

        def sub(m, cand=cand, used=used):
            r = REG_NUM[m.group(0)]
            for k, (fr, v) in enumerate(cand):
                if not used[k] and fr == r:
                    used[k] = True
                    c = col.get(v, r) if v >= p.nreal else r
                    return m.group(0) if c == r or c < 0 else OBJDUMP_REG.get(c, f"r{c}")
            return m.group(0)
        text[ptr] = REG_RE.sub(sub, t)
    at = {ptr: i for i, ptr in enumerate(ptrs)}
    order = list(ptrs)
    last = {}
    for b in final.blocks:
        if not b["coloring"]:
            last[b.get("block", id(b))] = b
    moved = 0
    for b in last.values():
        dag = b["dag"]
        prog = list(dag)
        if not prog or any(q not in at or q not in fargs for q in prog) or set(prog) != set(b["order"]):
            continue
        lat = {q: dag[q]["latency"] for q in prog}
        cyc = {q: dag[q]["cycles"] for q in prog}
        old = _reg_succ(prog, fargs)
        keep = {q: [(s, l) for s, l in dag[q]["succ"] if s not in old[q]] for q in prog}
        # The block's last instruction (its branch or return) stays last: the
        # dumped DAG has edges into it from only some instructions, and new
        # heights could pick it earlier (pikmin lane 125, func_0201fa3c: an
        # add landed after the `b`).
        end = b["order"][-1]
        try:
            if list_schedule(prog, {q: list(dag[q]["succ"]) for q in prog}, lat, cyc) != b["order"]:
                continue
            # A block whose registers all stay is scheduled as before (the
            # edges into its last instruction below would otherwise move it:
            # func_020d52e0 scored 50 with its own colours, against 46;
            # pikmin lane 144)
            if all(new[q] == fargs[q] for q in prog):
                continue
            regs = _reg_succ(prog, new)
            succ = {}
            for q in prog:
                d = dict(keep[q])
                for s, l in regs[q].items():
                    d[s] = max(d.get(s, 0), lat[q] if l is None else l)
                if q != end:
                    d.setdefault(end, 0)
                succ[q] = list(d.items())
            out = list_schedule(prog, succ, lat, cyc)
        except ValueError:
            continue
        if out != b["order"]:
            moved += 1
            for i, q in zip(sorted(at[q] for q in b["order"]), out):
                order[i] = q
    return [text[q] for q in order], moved


def _pragma_off(path: Path, func: str, name: str) -> bool:
    """Whether the last `#pragma NAME` before FUNC's definition turns it off."""
    try:
        text = path.read_text()
    except OSError:
        return False
    m = re.search(rf"^[^\n#]*\b{re.escape(func)}\s*\([^;]*$", text, re.M)
    head = text[:m.start()] if m else text
    last = re.findall(rf"^\s*#\s*pragma\s+{name}\s+(on|off|reset)\b", head, re.M)
    return bool(last) and last[-1] == "off"


def _vclass(p: Pass, v: int, params: list, consts: set) -> str:
    """P param, N @N object, L named local, K constant/address temp, T temp.
    Numbering: P < N < L < T (pikmin lane 85)."""
    if v in consts:
        return "K"
    return {"param": "P", "frontend": "N", "local": "L"}.get(kind(p, v, params), "T")


def _pair_tag(ch: str, cl: str, prop_off: bool) -> str:
    """How source can number `hi` (class ch, now below lo) above `lo` (class cl).
    register-only: declaration order of two cross-block locals (lane 85
    t3_two/t3_two_yx: same instructions). statement move: code generation
    order of temps (prop off: lane 85 t2/t7), an @N web's own variable or
    its variable's first use (lane 94 n.c), a cross-block value made
    block-local. needs a pragma: a constant held in a local is propagated
    away unless opt_propagation is off (lane 85 t5; func_020525e8 18, and
    517 with the pragma). no spelling: a parameter is numbered first and a
    local copy of it is colored as the parameter (lanes 26, 40)."""
    if ch == "P":
        return "no spelling"
    if ch == "L" and cl == "L":
        return "register-only"
    if cl == "K" and ch in "LN":
        return "statement move" if prop_off else "needs a pragma"
    return "statement move"


def _worst(tags) -> str:
    return max(tags, key=TAGS.index) if tags else TAGS[1]


def crossed(p: Pass, v: int, pos: float) -> list:
    """The neighbours of v between its number and `pos`: a renumbering's
    outcome changes only when it crosses one (lane 94: 48 of 48 what-ifs on
    15 drafts), so the source change must put v past every one of them."""
    lo, hi = min(v, pos), max(v, pos)
    return sorted(u for u in set(p.nodes[v]["adj"]) if u in p.nodes and not p.nodes[u]["flags"] & 4
                  and u >= p.nreal and lo < u < hi)


def pressure_blocks(p: Pass, final: Final, vregs) -> list:
    """Indexes of before-allocation schedules holding a definition of any of
    `vregs` that picked an instruction in register-pressure mode (a K record
    with its pressure flag set). xray's scheduler model reproduces 645 of 684
    such schedules in 15 drafts and fails only in pressure mode (lane 94), so
    whether a statement move changes the order there cannot be predicted."""
    want = set(vregs)
    defs = {ptr for ptr in p.order for a in p.pcode[ptr]
            if a[0] == 0 and a[1] == p.cls and a[2] & 2 and a[3] in want}
    return [i for i, b in enumerate(final.blocks)
            if b["coloring"] and defs & set(b["dag"]) and any(d["pressure"] for d in b["decisions"])]


def score_context(func: str, src: Path | None) -> dict:
    """match.py's check rows for the object run() compiled (no compile):
    [(differs, offset, ROM text, our text)], the count of wrong relocation
    targets, and our instruction texts in final pcode order (by the offsets
    rom_votes aligned). The score is match.py's score_detail on these rows."""
    sys.path.insert(0, str(TOOLS))
    from match import check, compiler_for
    import tempfile
    ctx = dict(rows=None, extra=0, ours=None)
    if getattr(run, "obj", None) is None:
        return ctx
    with tempfile.TemporaryDirectory() as tmp:
        o = Path(tmp) / "out.o"
        o.write_bytes(run.obj)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            ok = check(func, src, compiler_for(func), obj=o)
    out = buf.getvalue()
    if ok or out.startswith("COMPILE ERROR"):
        return ctx
    rows = []
    for line in out.splitlines():
        m = re.match(r"^([! ])\s*([0-9a-f]+) (.*?)\s*\| ?(.*)$", line)
        if m:
            rows.append((m.group(1) == "!", int(m.group(2), 16), m.group(3).strip(), m.group(4).strip()))
    ctx["rows"], ctx["extra"] = rows, out.count("we point to")
    at = {off: i for i, (_, off, _, _) in enumerate(rows)}
    offs = getattr(rom_votes, "offsets", [])
    if all(o in at and rows[at[o]][3] for o in offs):
        ctx["ours"] = [rows[at[o]][3] for o in offs]
        ctx["at"] = [at[o] for o in offs]
    return ctx


def rows_score(rows: list, extra: int, floor: bool = True) -> int:
    """match.py's score_detail metric on check rows (floor: at least 1, as
    for a function check did not match; a what-if's rows can reach 0)."""
    sys.path.insert(0, str(TOOLS))
    from match import _norm_insn
    left, right = [], []
    for bad, _, a, b in rows:
        if not bad and a:
            b = a
        if a:
            left.append(_norm_insn(a))
        if b:
            right.append(_norm_insn(b))
    sm = difflib.SequenceMatcher(None, left, right, autojunk=False)
    diff = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal") + extra
    return max(1, diff) if floor else diff


def score_now(ctx: dict) -> "int | None":
    if ctx.get("rows") is None:
        return None
    return rows_score(ctx["rows"], ctx["extra"])


def consequence(p: Pass, final: Final, col: dict, actual: dict, tag: str, vregs, ctx: dict) -> "tuple[object, str]":
    """(predicted score, note) of a what-if whose colours are `col`: our
    instructions re-registered and re-scheduled (whatif_text) in match.py's
    check rows; an instruction whose text is unchanged keeps its row."""
    full = dict(actual)
    full.update(col)
    notes = []
    if ctx.get("ours") is not None:
        text, moved = whatif_text(p, final, ctx["ours"], full)
        rows = list(ctx["rows"])
        for i, t in zip(ctx["at"], text):
            bad, off, a, b = rows[i]
            if t != b:
                rows[i] = (True, off, a, t)
        score = rows_score(rows, ctx["extra"], floor=False)
    else:
        rom, ours = rom_votes.texts
        text, moved = whatif_text(p, final, ours, full)
        score = text_score(rom, text)
        notes.append("score from the aligned text, not match.py's rows")
    vol = p.volmask
    saved = lambda c: {r for r in c.values() if r >= 0 and not vol >> r & 1}
    if saved(full) != saved(actual):
        notes.append("callee-saved set changes: push/pop and sp offsets not modelled")
    if moved:
        notes.append(f"the new registers also reorder {moved} block(s) after allocation (included)")
    if tag in ("statement move",):
        pb = pressure_blocks(p, final, vregs)
        if pb:
            notes.append(f"caveat: a value sits in {len(pb)} block(s) scheduled in register-pressure mode before "
                         f"allocation, where a statement move may reorder instructions unpredictably "
                         f"(func_ov003_0213a300: predicted 0, measured 13)")
    return score, "; ".join(notes)


def report(func: str, src: Path | None, show_all: bool = False, fast: bool = False) -> int:
    path, sym, ps, final, _ = run(func, src)
    p = ps[-1]
    order, sim = simulate(p)
    actual = {v: c for v, (c, f) in p.color.items()}
    simok = all(sim.get(v) == actual[v] for v in sim)
    votes, npairs, nseen, lines = rom_votes(func, src, p, final)
    pos = {v: i for i, v in enumerate(p.push)}
    print(f"{func}: {len(p.nodes)} virtual registers (v{p.nreal}..v{p.nvirt - 1}), K={p.k}, "
          f"{parse.spilled.get(func, 0) + len(ps)} coloring pass(es); simulation {'reproduces' if simok else 'DIFFERS FROM'} the compiler")
    print(f"aligned instructions: {npairs}, traced to pcode: {nseen}")
    for k, sp in enumerate(parse.spills.get(func, []), 1):
        names = ", ".join(f"v{v} {n if n not in ('-', '') else '(temp)'}" for v, n in sp)
        print(f"coloring pass {k} ran out of registers and spilled {names} (the next pass keeps each on "
              f"the stack, ldr/str [sp] around each use, or, if it is a constant, address or sp offset with "
              f"one definition, re-emits that definition before each use: `xray.py passes` says which; "
              f"the ROM may need fewer values live at once)")
    want = {v: c.most_common(1)[0][0] for v, c in votes.items()}

    def lns(v):
        ls = sorted(lines.get(v, ()))
        return ",".join(map(str, ls[:6])) + ("..." if len(ls) > 6 else "")
    print(f"{'order':>5} {'vreg':>5} {'name':<10} {'ours':>4} {'ROM':<12} {'deg':>4}  lines")
    for v in p.push:
        n = p.nodes[v]
        c = actual.get(v, -1)
        vc = votes.get(v)
        bad = v in want and want[v] != c
        if show_all or bad or c >= 4:
            rom = ", ".join(f"{rname(r)}x{k}" for r, k in vc.most_common(3)) if vc else ""
            print(f"{pos[v]:>5} {'v%d' % v:>5} {n['name'] or '-':<10} {rname(c) if c >= 0 else 'spill':>4} "
                  f"{rom:<12} {len(n['adj']):>4}  {lns(v)}{'  <-' if bad else ''}")
    for v, r in absorbed(p, final):
        if r not in want or want[r] == actual.get(r):
            continue
        nv = p.nodes[v]["name"]
        print(f"v{r} ({p.nodes[r]['name'] or 'temp'}) is {nv} too: copy coalescing merged {nv} (v{v}) into it "
              f"before coloring and the lower vreg survives, so {nv} is colored with v{r}'s number. A loop "
              f"counter merged into its conversion temp (@N = (conv){nv} left by CSE) keeps its own number with "
              f"`(unsigned long){nv}` in the compare, or a parameter dead by then as the counter "
              f"(mwccarm-optimization-level.md, 'Who owns the merged counter')")
    bad = mismatches(actual, want)
    if not bad:
        print("every traced virtual register has the ROM's register")
        return 0
    info = {}
    simulate(p, info=info)
    print(f"\n{len(bad)} virtual register(s) differ. The colorer takes them in the order above; "
          f"each takes the lowest free volatile register, else the next callee-saved one "
          f"({', '.join(rname(r) for r in p.nonvol)}).")
    print("Push order comes from simplify: sweeps over vregs in ascending number, pushing those whose "
          f"degree (interfering registers left) is below K={p.k}; the last pushed is colored first.")
    ctx = score_context(func, src)
    now = score_now(ctx)
    if now is None:
        rom_text, our_text = rom_votes.texts
        now = text_score(rom_text, our_text)
    print(f"score now {now} (match.py's score of this object: instructions, "
          f"not vregs). Each what-if below gives its vregs left, the score its colors alone predict "
          f"(registers changed and the after-allocation schedule rerun; valid only if the source change "
          f"keeps the instructions and their order before allocation), and a tag: {', '.join(TAGS)}.")
    _, cands = _candidates(p, want)
    for v in sorted(cands, key=lambda v: pos[v]):
        sw, how, d0 = info[v]
        real = sum(1 for u in p.nodes[v]["adj"] if u < p.nreal)
        print(f"  v{v} {p.nodes[v]['name'] or '(temp)'}: degree {d0} ({real} real registers), "
              f"pushed in sweep {sw} ({how}), colored {pos[v] + 1}th, got {rname(actual[v])}, "
              f"ROM {rname(want[v]) if v in want else '?'}")
    if not simok or fast:
        return 0
    import time
    whatif.stopped = False
    simulate.uncosted = False
    deadline = time.monotonic() + WHATIF_SECONDS
    moves = whatif(p, want, deadline=deadline)
    if moves:
        print("renumberings that help (a later vreg number is pushed later in its sweep, so colored earlier):")
    params = param_names(path.read_text() if path.exists() else "", func)
    consts = constants(p)
    prop_off = propagation_off(path, func)
    lt_off = _pragma_off(path, func, "opt_lifetimes")

    def nm(u):
        return p.nodes[u]["name"] or "temp"

    def tail(left, score, tag, note):
        return f": {left} left, predicted score {score} [{tag}]" + (f"\n    {note}" if note else "")
    lv = dict(flow=dataflow(p), consts=consts, prop_off=prop_off, info=info, seen=set(), final=final,
              ins={ptr: t for (ptr, _, _, _), t in zip(final.pcode, rom_votes.texts[1])})
    rows = []
    for left, v, side, u in moves:
        pos_ = u + (0.5 if side == "above" else -0.5)
        cross = crossed(p, v, pos_) or [u]
        pairs = [(v, w) if pos_ > v else (w, v) for w in cross]
        tag = _worst([_pair_tag(_vclass(p, h, params, consts), _vclass(p, l, params, consts), prop_off)
                      for h, l in pairs])
        score, note = consequence(p, final, simulate(p, {v: pos_})[1], actual, tag, [v] + cross, ctx)
        rows.append((score, left, v, side, u, pos_, cross, tag, note))
    for score, left, v, side, u, pos_, cross, tag, note in sorted(rows, key=lambda r: (r[0], r[1])):
        print(f"  number v{v} ({nm(v)}, lines {lns(v)}) just {side} v{u} ({nm(u)}, lines {lns(u)})"
              + tail(left, score, tag, note))
        print(f"    crosses {len(cross)} neighbour(s), each must end on the other side of v{v}: " +
              ", ".join(f"v{w} ({nm(w)}, {_vclass(p, w, params, consts)})" for w in cross[:8]) +
              (f" and {len(cross) - 8} more" if len(cross) > 8 else "") +
              " (P param, N @N, L named local, K constant, T temp)")
        hi, lo = (v, u) if side == "above" else (u, v)
        print(f"    {renumber_hint(p, hi, lo, params, info, consts)}")
        edit = lever_edit(p, hi, lo, cross, params, lv) if score is not None and score < now else None
        if edit and (hi, edit.split()[0]) not in lv["seen"]:
            lv["seen"].add((hi, edit.split()[0]))
            print(f"    suggested edit (predicted score {score}): {edit}")
    # A swap across blocks must keep each variable in scope: two cases with a
    # function-level local and a nested block's had no spelling (pikmin lane
    # 127 E3: func_ov003_021372b8, func_ov004_02135ca4), so only one block's.
    src_text = path.read_text() if path.exists() else ""
    blk = {}

    def same_block(a, b):
        for v in (a, b):
            if v not in blk:
                blk[v] = decl_block(src_text, func, p.nodes[v]["name"])
        return blk[a] is not None and blk[a] == blk[b]
    swaps = whatif_swap(p, want, params, same_block, deadline=time.monotonic() + WHATIF_SECONDS / 4)
    rows = []
    for left, a, b in swaps:
        score, note = consequence(p, final, simulate(p, {a: b, b: a})[1], actual, "register-only", (a, b), ctx)
        if score is not None and score < now:
            rows.append((score, left, a, b, note))
    if rows:
        print("declaration swaps that help (two cross-block locals declared in the same block exchange numbers; a "
              "later declaration numbers lower; exact when neither owns an @N range; func_020b3208; "
              "\"Colouring order and the 8-clique rule\"):")
    rows_swap = rows
    for score, left, a, b, note in sorted(rows):
        hi, lo = (a, b) if a < b else (b, a)
        print(f"  suggested edit (predicted score {score}): swap the declarations of {nm(a)} (v{a}) and {nm(b)} "
              f"(v{b}), so {nm(hi)} is declared first: {left} left [register-only]" + (f"\n    {note}" if note else ""))
    mc = move_context(p, final, rom_votes.ptrline)
    cp = const_copies(p, final)
    rows = []
    # A move is named by source line, so both lines must hold one statement
    # each: func_ov004_0213a670's line 30 holds three, and its listed move
    # (predicted 13) measured 17; "line None" rows had no source line at all.
    from collections import Counter
    per_line = Counter(mc["line"].values())
    for r in move_rows(mc, not prop_off, deadline=time.monotonic() + WHATIF_SECONDS / 4):
        if r["gate"] != "same" or "K" in r["flags"] or not r["number"]:
            continue
        if r["line"] is None or r["to"] is None or per_line[r["line"]] > 1 or per_line[r["to"]] > 1:
            continue
        col = simulate(p, r["number"])[1]
        if col == sim:
            continue
        # exact here, so without the caveat for blocks scheduled in pressure mode
        score, note = consequence(cp, final, col, actual, "register-only", list(r["number"]), ctx)
        if score is not None and score < now:
            rows.append((score, len(mismatches(col, want)), r, note))
    if rows:
        print("statement moves that help (the moved statement's temps are numbered at its new place; listed only "
              "when the first schedule replays to the same order, so the instructions and their order before "
              "allocation stay and the prediction is exact; func_0203f708; \"Vreg numbering and xray's "
              "what-ifs\"; flags: " + ", ".join(f"{k} {x}" for k, x in MOVE_FLAG.items()) + "):")
    for score, left, r, note in sorted(rows, key=lambda t: (t[0], t[1]))[:6]:
        print(f"  move line {r['line']} to just {r['side']} line {r['to']}" + (f" ({r['flags']})" if r["flags"] else "")
              + tail(left, score, "statement move", note))
        print("    its temps renumber: " + ", ".join(f"v{v} -> {x:.2f}" for v, x in sorted(r["number"].items())))
    rows_move = rows
    held = whatif_object(p, want, params, consts)
    if held:
        print("addresses a pointer local could hold (numbered with the locals, so colored after a local it "
              "is now colored before; func_020525e8, func_ov003_0213be28; \"Colouring order and the 8-clique "
              "rule\"):")
    rows = []
    for left, k, u, op in held:
        score, note = consequence(p, final, simulate(p, {k: u - 0.5})[1], actual, "statement move", [k], ctx)
        rows.append((score, left, k, u, op, note))
    for score, left, k, u, op, note in sorted(rows, key=lambda r: (r[0], r[1])):
        opn = OBJ_ADDR_OPS.get(op) or OBJ_POOL_OPS.get(op)
        print(f"  v{k} ({opn}, lines {lns(k)}) numbered just below v{u} ({nm(u)}, lines {lns(u)})"
              + tail(left, score, "statement move", note))
        print(f"    {object_hint(p, k, u, op, prop_off)}")
    edges = whatif_edges(p, want, deadline=deadline + WHATIF_SECONDS / 2)
    if edges:
        print("overlaps whose removal helps (the ROM's code keeps these values apart; a statement move holds "
              "only when a may-alias store or call keeps the scheduler from joining them again, pikmin lane 94):")
    rows = []
    for left, v, c in edges:
        col = simulate(p, drop={frozenset((v, u)) for u in c})[1]
        score, note = consequence(p, final, col, actual, "statement move", (v,) + tuple(c), ctx)
        rows.append((score, left, v, c, note))
    for score, left, v, c, note in sorted(rows, key=lambda r: (r[0], r[1])):
        others = ", ".join(f"v{u} ({nm(u)}, lines {lns(u)})" for u in c)
        print(f"  v{v} ({nm(v)}) not live with {others}" + tail(left, score, "statement move", note))
    lates = whatif_late(p, want)
    if lates:
        print(f"degree what-ifs (a vreg whose degree reaches K={p.k} waits for a later sweep and is colored "
              f"first: keep more values live across it, e.g. separate locals instead of reused params, "
              f"without opt_lifetimes off; func_020faea8; no instruction-neutral spelling measured, "
              f"pikmin lane 94):")
    rows = []
    for left, _, c in lates:
        score, note = consequence(p, final, simulate(p, late=set(c))[1], actual, "no spelling", c, ctx)
        rows.append((score, left, c, note))
    for score, left, c, note in sorted(rows, key=lambda r: (r[0], r[1])):
        print("  " + " and ".join(f"v{v} ({nm(v)}, degree {info[v][2]} of K={p.k})" for v in c)
              + " colored first" + tail(left, score, "no spelling", note))
    merges = whatif_merge(p, want, deadline=deadline + WHATIF_SECONDS)
    if merges:
        print("merges that help (one variable for two values the ROM keeps in one register, never live together; "
              "realised only under `#pragma opt_lifetimes off`, or by a parameter whose incoming value is read, "
              "since with lifetimes on a reused variable's later value is split off; pikmin lane 85):")
    rows = []
    for left, a, b, as_ in merges:
        q = merged(p, a, b)
        col = simulate(q, {a: as_} if as_ != a else None)[1]
        col[b] = col.get(a)
        # A temp's value is read only in its own region: given to a variable, its
        # copy is forwarded and dies, so it stays a temp (pikmin lane 40; tried
        # on func_ov003_0213a300 and func_ov007_0213a70c: no change).
        kinds = (kind(p, a, params), kind(p, b, params))
        # A parameter keeps a later value in its own vreg only when its incoming
        # value is read (lane 85 t3_param); a parameter beside an @N web of its
        # own shows that it is not, so only opt_lifetimes off merges them.
        param = "param" in kinds and "frontend" not in kinds
        tag = ("no spelling" if "temp" in kinds else
               "statement move" if param or lt_off else "needs a pragma")
        score, note = consequence(p, final, col, actual, tag, (a, b), ctx)
        rows.append((score, left, a, b, as_, tag, note))
    for score, left, a, b, as_, tag, note in sorted(rows, key=lambda r: (r[0], r[1])):
        print(f"  v{a} ({nm(a)}, lines {lns(a)}) + v{b} ({nm(b)}, lines {lns(b)}) as one variable numbered "
              f"like v{as_}" + tail(left, score, tag, note))
    if simulate.uncosted:
        print(UNCOSTED)
    if whatif.stopped:
        print(f"(what-ifs stopped at their time limits, {WHATIF_SECONDS:.0f} s each; "
              f"XRAY_WHATIF_SECONDS=N for longer)")
    if not moves and not rows_swap and not rows_move and not edges and not merges and not lates and not held:
        print("no single renumbering, merge or one/two-overlap change fixes any of them")
    return 0


# Scheduler rank (0x4febf0; docs/research/mwccarm-first-schedule.md): the
# opcode descriptor's flag 0x10 (copies) gives 0, else flag 2 (loads) 3,
# else the register operands decide.
RANK_NAMES = {0: "copy", 1: "no register write", 2: "reads and writes registers", 3: "load",
              4: "writes without reading, e.g. a constant"}


def rank_name(r) -> str:
    return f"{r} ({RANK_NAMES[r]})" if r in RANK_NAMES else str(r)


def why(d: dict, x: dict, y: dict, *, coloring: bool) -> str:
    """Why selectinstruction (0x4ff590) took x over y at decision d."""
    c = d["cycle"]
    if coloring and d["pressure"]:
        if x["press"] < y["press"]:
            return f"register pressure is high and it frees more (press {x['press']} < {y['press']})"
        return f"register pressure is high, equal press {x['press']}, and it comes first in program order"
    if x["latest"] <= c < y["latest"]:
        return f"its deadline is due (latest {x['latest']} <= cycle {c} < {y['latest']})"
    if x["uncovers"] != y["uncovers"]:
        return f"it makes more successors ready ({x['uncovers']} > {y['uncovers']})"
    if x["height"] != y["height"]:
        return f"it is higher on the critical path (height {x['height']} > {y['height']})"
    if coloring and x["rank"] != y["rank"]:
        return f"lower opcode rank ({rank_name(x['rank'])} < {rank_name(y['rank'])})"
    return "all active keys equal; it comes first in current program order"


SPILL_RE = re.compile(r"^(ldr|str)\w*\s.*\[sp\b")

# Call sites of the pcode list routines, by the pass that calls them
# (docs/research/mwccarm-rescheduling.md). A change through one of these
# to a scheduled block makes the final scheduler run on it again.
CHANGE_SITES = {}
for _name, _sites in [
    ("local CSE used a register already holding the value (0x505100)", (0x504C02, 0x504C17)),
    ("compare-to-zero folded into a flag-setting instruction (0x587250)", (0x587354,)),
    ("loads/stores merged (0x58c2d0)", (0x58C7EC, 0x58C7F6, 0x58C6AB)),
    ("instruction constructed before an anchor (0x4f83c0; trigger is its caller)", (0x4F83F6,)),
    ("instruction constructed after an anchor (0x4f8410; trigger is its caller)", (0x4F844A,)),
    ("instruction moved to a block head (0x4f88c0; trigger is its caller)", (0x4F88D1,)),
    ("stack address resolved to sp/frame offset (0x4fcfa0)", (0x4FD1F7, 0x4FD0ED, 0x4FD20F)),
    ("tail call converted (0x4fbf70)", (0x4FC00F, 0x4FC056)),
    ("common tail of predecessors merged (0x502a40)", (0x502AB6, 0x502ABD, 0x502ACA)),
    ("copy coalesced and deleted (0x50ad60)", (0x50AFF3, 0x50AFDD)),
    ("spill reload inserted (0x526dc0)", (0x526DDA,)),
    ("spill store inserted (0x526df0)", (0x526E11, 0x526E1A)),
    ("spill reload or rematerialization inserted (0x592ba0)", (0x592BEB,)),
    ("spilled definition deleted (0x592c50)", (0x592F24,)),
    ("copy deleted after coloring gave both sides one register (0x513b00)", (0x513BA6,)),
    ("instructions moved up into a conditional predecessor (0x5024e0)", (0x502513, 0x50251B)),
    ("conditional chain collapsed (0x502550)", (0x50261C,)),
    ("epilogue duplicated before a branch (0x502840)", (0x50285F,)),
    ("equal child-block instruction moved to the parent (0x502ee0)",
     (0x502F66, 0x502F6D, 0x502F79, 0x50301D, 0x503024, 0x503030)),
    ("instruction equal to the predecessor's deleted (0x502b70)", (0x502CB3,)),
    ("redundant branch deleted (0x503340)", (0x5033D8, 0x5033C4)),
    ("branch over a branch inverted (0x5034b0)", (0x5035C0, 0x503606, 0x50363A)),
    ("branch to the epilogue replaced (0x503700)", (0x5037F9, 0x50377D)),
    ("adjacent blocks merged (0x4f8c40)", (0x4F8C95, 0x4F8CDA)),
    ("local CSE deleted a copy of an equal value (0x5048e0)", (0x504902,)),
    ("local CSE reused a value for a read (0x5049b0)", (0x504A14, 0x504A77, 0x504A8F)),
    ("local CSE reused a value for a special read (0x504b00)", (0x504B56, 0x504B6B)),
    ("local CSE reused a value for an alternate read (0x504c80)", (0x504CDF, 0x504CF4)),
    ("local CSE built a constant from an earlier one (0x504720)", (0x5047A7, 0x5047AF)),
    ("soft-float compare folded into its branch (0x5039b0/0x503ac0)", (0x503A37, 0x503B51)),
    ("dead instruction deleted by the peephole pass (0x50ba07)", (0x50BA07,)),
    ("and #0xffff/#0xff rewritten (0x585fb0)", (0x585FEC, 0x58601C)),
    ("and with a low mask of a shifted value rewritten (0x586e60)",
     (0x586EE7, 0x586F0F, 0x586F1E, 0x586F3E, 0x586F60)),
    ("byte extend of a 0xff mask became a copy (0x5861b0)", (0x5861E2,)),
    ("halfword extend of an lsr by more than 16 became a copy (0x586cb0)", (0x586D24, 0x586D30)),
    ("halfword extend of a halfword load became a copy (0x5860f0)", (0x586174, 0x586180)),
    ("byte extend of a byte load became a copy (0x586030)", (0x5860B4, 0x5860C0)),
    ("add of a register folded into a load/store address (0x586320)", (0x5863C3, 0x5863E7)),
    ("register-index add folded into a load/store address (0x586200)", (0x5862C5, 0x586300)),
    ("shifted index folded into a load/store address (0x586400)", (0x58647B, 0x586499, 0x586500, 0x58651E)),
    ("peephole replacement (0x5874b0)", (0x58750F,)),
    ("peephole replacement of a dead result (0x588ad0)", (0x588B2E,)),
    ("and/eor with a dead result became tst/teq (0x588930)", (0x5889BF, 0x588A02, 0x588A32, 0x588A64, 0x588A99)),
    ("paired multiply rewritten to one long multiply (0x588b40)", (0x588C0B, 0x588C3B)),
    ("paired add expanded into two copies and a long add (0x588fe0)", (0x589165, 0x5891A1, 0x5891EB, 0x58923A)),
    ("constant operand split into two immediates (0x58dce0)", (0x58DD66,)),
    ("redundant or constant-operand instruction deleted or rewritten (0x58db80)",
     (0x58DC31, 0x58DC56, 0x58DC75, 0x58DC84)),
    ("operation moved after a copy (0x5871f0)", (0x5871AD, 0x5871B7)),
    ("out-of-range stack offset expanded (0x4fcc40)", (0x4FCCA3,)),
    ("store forwarded to a later load (0x58d730)", (0x58DAF3,)),
    ("earlier store to the same address deleted (0x58d660)", (0x58D714,)),
    ("move of a move collapsed or rewritten (0x58e010)", (0x58E068, 0x58E077, 0x58E0B2, 0x58E0F1)),
    ("loop-invariant code moved out (0x508cb0)", (0x508CE3,)),
    ("add/sub folded into an address mode (0x586920)", (0x586C19,)),
    ("pointer increment after a store merged into it (0x589290)", (0x589376, 0x58939E, 0x5893A5)),
    ("shift producer folded into its user's shifter operand and deleted (0x589610/0x589620 via 0x589560)",
     (0x589518,)),
    ("constant built by a cheaper recipe (0x58de60)",
     (0x58DEB7, 0x58DEF1, 0x58DF05, 0x58DF3F, 0x58DF53, 0x58DFA4, 0x58DFC4, 0x58DEC0, 0x58DF14, 0x58DF62,
      0x58DFD3)),
    ("compare-to-zero branch folded into its flag producer (0x587370)", (0x587498,)),
    ("literal pool load emitted (0x515130)", (0x515208, 0x515253, 0x51531E)),
    ("pool alignment nop added or removed (0x5153e0)", (0x5154A1, 0x5154BF)),
    ("out-of-range Thumb branch expanded (0x515500)", (0x515624, 0x51562D, 0x5156A7)),
    ("call expanded for encoding (0x517010)",
     (0x517079, 0x5170B4, 0x5170DC, 0x5170F0, 0x517134, 0x51718E, 0x5171CA, 0x5171EC, 0x51719F)),
]:
    for _s in _sites:
        CHANGE_SITES[_s] = _name


def change_name(site: int, coloring: int = 0) -> str:
    """The pass behind a pcode list change at call site `site`; coloring
    is the hook's coloring flag (set until registers are assigned)."""
    name = CHANGE_SITES.get(site, f"unclassified change at {site:#x}")
    return name + (" before registers were assigned" if coloring else "")


def block_changes(final, b: dict) -> list:
    """The passes that changed block b's instructions after their first
    schedule (the first change to each such block, in order), so the
    final scheduler ran on it again."""
    mine = set(b["order"])
    names = [change_name(c["site"], c["coloring"]) for f in final.blocks
             if f["coloring"] and set(f["order"]) & mine for c in f.get("changes", [])]
    return list(dict.fromkeys(names))


STACK_RE = re.compile(r"^(ldr|str)\w*\s.*\[sp\b")


def stack_ordered(b: dict, text) -> list:
    """The after-allocation schedule of block b (one our build scheduled
    after allocation; its DAG is in program order) with its stack loads
    and stores kept in program order, as when narrow spilled variables'
    slots are not told apart (batch 1040, func_0207680c: u8 x, y gave
    store #68 -> store #64 -> reload #68 edges that u32 did not)."""
    dag = b["dag"]
    order = list(dag)
    succ = {q: list(dag[q]["succ"]) for q in order}
    stack = [q for q in order if STACK_RE.search(text(q))]
    for i, q in enumerate(stack):
        store = text(q).startswith("str")
        have = {x for x, _ in succ[q]}
        for r in stack[i + 1:]:
            if r not in have and (store or text(r).startswith("str")):
                succ[q].append((r, 1 if store else 0))
    return list_schedule(order, succ, {q: dag[q]["latency"] for q in order},
                         {q: dag[q]["cycles"] for q in order})


def resched_row(final, b: dict, order: list, addr: int, inv, args: dict, text=lambda p: "",
                rom_text=None) -> dict:
    """One block with an inverted pair, for match.py brief: its address
    (ours), its inverted pairs now, whether our build scheduled it again
    after allocation, and the pairs the other choice leaves. A block ours
    schedules only before allocation is simulated with the after-allocation
    pass (the ROM's build changed it after coloring if that leaves 0); a
    block ours schedules again is compared in its first-schedule order (the
    ROM's build did not change it if that leaves 0), with the instructions
    added (stack loads and stores counted as spill code) and removed after
    the first schedule that made ours run it."""
    row = {"addr": addr, "now": inv(order), "after": not b["coloring"]}
    if split_count(final, b) is not None:
        row["split"] = split_count(final, b)
    if b["coloring"]:
        try:
            row["other"] = inv(after_allocation(b, args))
        except ValueError:
            row["other"] = None
        return row
    mine = set(b["order"])
    first = next((f for f in final.blocks if f["coloring"] and set(f["order"]) & mine), None)
    if first is None:
        row["other"] = None
        return row
    row["other"] = inv([p for p in first["order"] if p in mine])
    row["changes"] = block_changes(final, b)
    # Compared by exact text with the ROM's instructions at the block's
    # addresses (the inversion count pairs same-shape stack loads loosely).
    try:
        row["stack"] = rom_text is not None and [text(p) for p in stack_ordered(b, text)] == rom_text(b)
    except (KeyError, ValueError):
        row["stack"] = False
    row["removed"] = sum(1 for p in first["order"] if p not in mine and p not in args)
    added = [p for p in b["order"] if p not in set(first["order"])]
    row["spills"] = sum(1 for p in added if SPILL_RE.search(text(p)))
    row["added"] = len(added) - row["spills"]
    return row


def split_count(final, b: dict):
    """The pcode count at which code generation cut block b at its
    100-pcode limit (b's Block was the old or new side of the cut), or None."""
    return next((n for old, new, n in getattr(final, "splits", []) if b.get("block") in (old, new)), None)


SPLIT_HINT = ("code generation cut this block at a statement once it held {n} pcodes (limit 100); if the ROM "
              "orders instructions across that cut, its cut fell elsewhere: `#pragma optimization_level 3` "
              "(-O4's second IR pass shortened temp chains and moved it, func_0204f6c0), dropping a copy or "
              "adding raw pcode moves it (matching-guide.md, Instruction order)")


def resched_line(rows: list, limit: int = 4) -> str:
    """The brief's resched line from resched_row dicts: per block, ours
    rescheduled after allocation yes/no, and whether the other choice gives
    the ROM's order."""
    if not rows:
        return ""
    parts = []
    for r in rows[:limit]:
        if r["after"]:
            why = (f"; after the first schedule {r['spills']} spill load/store(s) and {r['added']} other "
                   f"instruction(s) added, {r['removed']} removed" if "added" in r else "")
            if "changes" in r:
                why += ("; first changed by: " + ", ".join(r["changes"]) if r["changes"] else
                        "; no pcode list change recorded (changed some other way)")
            s = f"{r['addr']:#x} ours rescheduled after allocation{why}; "
            s += ("it had no schedule before allocation" if r["other"] is None else
                  "the ROM's order is our first schedule's" if r["other"] == 0 else
                  f"our first schedule leaves {r['other']} inverted pair(s) (ours now {r['now']})")
            if r.get("stack"):
                s += ("; rescheduling it with its stack loads/stores kept in order gives the ROM's order "
                      "(the ROM's build likely rescheduled it too, with more memory dependencies: a spilled "
                      "u8/u16 variable's word-wide spill store falls back to the worst-case alias set, which "
                      "orders it against other stack accesses; that needs the spilled variable itself narrow, "
                      "so declare the locals and the callee parameters they pass to narrow, both: "
                      "func_0207680c, func_020c5f50; mwccarm-scheduler-memory.md)")
        else:
            s = f"{r['addr']:#x} ours not rescheduled; "
            s += ("no simulation" if r["other"] is None else
                  "an after-allocation reschedule gives the ROM's order (the ROM's build changed the block after "
                  "its first schedule; a coalesced copy leaves no other trace, e.g. f(8, o->b = 6, 1): "
                  "mwcc-regalloc.md's table)" if r["other"] == 0 else
                  f"an after-allocation reschedule leaves {r['other']} inverted pair(s) (ours now {r['now']})")
        if r.get("split") is not None:
            s += "; " + SPLIT_HINT.format(n=r["split"])
        parts.append(s)
    more = f" (+{len(rows) - limit} more)" if len(rows) > limit else ""
    return f"{len(rows)} block(s) with inverted pairs: " + " | ".join(parts) + more


def sched_brief(func: str, src: Path | None = None) -> "tuple[str, str]":
    """(sched line, resched line) for match.py brief from one xray run."""
    if not diagnostic_supported(compiler_for_func(func)):
        return "", ""
    out, rows = io.StringIO(), []
    with contextlib.redirect_stdout(out):
        sched_report(func, src, rows)
    return _first_inversion(out.getvalue().splitlines()), resched_line(rows)


def sched_summary(func: str, src: Path | None = None) -> str:
    """One line for match.py brief: the first explained inversion."""
    return sched_brief(func, src)[0]


def _first_inversion(lines: list) -> str:
    for k, l in enumerate(lines):
        if l.startswith("ours puts"):
            first = l.split("ours puts", 1)[1].strip()
            second = lines[k + 1].split("before", 1)[1].strip()
            n = next((l.split()[0] for l in lines if "pair(s) of scheduled" in l), "?")
            at = next((i for i in range(k + 3, min(k + 6, len(lines))) if "allocation, cycle" in lines[i]), None)
            if at is None:
                return f"{n} inverted pair(s); first {first!r} before {second!r}"
            reason = lines[at].split(": ", 1)[1]
            nxt = lines[at + 2] if at + 2 < len(lines) else ""
            if "first schedule's" in nxt and ": " in nxt:
                pick = nxt.split(": ", 1)[1]
                reason += ("; the first schedule tied too (code generation order)"
                           if "all active keys equal" in pick else "; set by the first schedule: " + pick)
            elif "no schedule before allocation" in nxt or "different blocks" in nxt:
                reason += "; " + nxt.strip().split(": ")[0]
            if reason.endswith("its predecessors:"):
                late = [l.strip() for l in lines[at + 1:at + 8] if l.startswith("  ") and
                        ("too late" in l or "not picked yet" in l)]
                reason = reason[:-len("its predecessors:")] + "it waits for " + ("; ".join(late) or "?")
            return f"{n} inverted pair(s); first {first!r} before {second!r}: {reason}"
    return ""


def list_schedule(order: list, succ: dict, latency: dict, cycles: dict, rank: dict = None,
                  decisions: list = None) -> list:
    """scheduleblock (0x4ff750) in Python: `order` is the block in program
    order, succ[p] = [(q, latency)]. Without `rank` it is the after-
    allocation pass (no rank tie-break, no register-pressure mode).
    Reproduces every after-allocation block schedule dumped so far.
    `decisions` (a before-allocation block's dumped picks) replays a
    permuted input of that block: pick k takes the register-pressure mode
    and press costs of the dumped pick k (both depend only on the picks
    before it, pikmin lane 98), and the replay stops after the first pick
    that differs from the dump's (the output is then not the block's order)."""
    preds = {p: 0 for p in order}
    for p in order:
        for q, _ in succ[p]:
            if q in preds:
                preds[q] += 1
    height = {}
    for p in reversed(order):
        height[p] = max([latency[p]] + [lat + height[q] for q, lat in succ[p] if q in height])
    crit = max(height.values()) if height else 0
    latest = {p: crit - height[p] for p in order}
    earliest = {p: 0 for p in order}
    out, left, counter, busy = [], list(order), 0, 0
    limit = 64 * (len(order) + sum(cycles.values()) + sum(latency.values()) + 16)

    def unc(p):
        return sum(1 for q, _ in succ[p] if preds.get(q) == 1)
    while left:
        if busy == 0:
            ready = [p for p in left if preds[p] == 0 and earliest[p] <= counter]
            if ready:
                node = ready[0]
                d = decisions[len(out)] if decisions and len(out) < len(decisions) else None
                if d and d["pressure"]:
                    # first in program order unless one costs strictly less
                    cost = {x["ptr"]: x["press"] for x in d["cands"]}
                    if any(c not in cost for c in ready):
                        raise ValueError("list_schedule: a pressure pick with no dumped cost")
                    for c in ready[1:]:
                        if cost[c] < cost[node]:
                            node = c
                for c in ([] if d and d["pressure"] else ready[1:]):
                    if not (latest[node] > counter or latest[c] <= counter):
                        continue
                    if latest[node] > counter and latest[c] <= counter:
                        node = c
                    elif unc(c) != unc(node):
                        node = c if unc(c) > unc(node) else node
                    elif height[c] != height[node]:
                        node = c if height[c] > height[node] else node
                    elif rank is not None and rank[c] < rank[node]:
                        node = c
                for q, lat in succ[node]:
                    if q in preds:
                        preds[q] -= 1
                        earliest[q] = max(earliest[q], counter + lat)
                out.append(node)
                left.remove(node)
                busy = cycles[node]
                if d and node != d["chosen"]:
                    return out
        counter += 1
        if busy:
            busy -= 1
        if counter > limit:
            raise ValueError("list_schedule: a dependency cycle")
    return out


def after_allocation(block: dict, args: dict) -> list:
    """The order an after-allocation reschedule of a block scheduled only
    before allocation would give: its dependencies plus the ones the
    allocated registers add (read after write with the producer's
    latency, write after read/write without)."""
    dag = block["dag"]
    order = [p for p in block["order"] if p in dag and p in args]
    succ = {p: list(dag[p]["succ"]) for p in order}
    defs, uses = {}, {}
    for p in reversed(order):
        regs = [(k, a) for k, a in enumerate(args[p]) if a[0] == 0 and a[1] == 0]
        have = {q for q, _ in succ[p]}
        for k, a in regs:
            if a[2] & 2:
                r = a[3]
                for q in uses.get(r, []) + defs.get(r, []):
                    if q not in have and q != p:
                        succ[p].append((q, dag[p]["latency"] if k == 0 else 0))
                        have.add(q)
                defs[r], uses[r] = [p], []
        for k, a in regs:
            if a[2] & 1:
                r = a[3]
                for q in defs.get(r, []):
                    if q not in have and q != p:
                        succ[p].append((q, 0))
                        have.add(q)
                uses.setdefault(r, []).append(p)
    return list_schedule(order, succ, {p: dag[p]["latency"] for p in order},
                         {p: dag[p]["cycles"] for p in order})


def propagation_off(path: Path, func: str) -> bool:
    """Whether the last opt_propagation pragma before FUNC's definition
    turns it off."""
    try:
        text = path.read_text()
    except OSError:
        return False
    m = re.search(rf"^[^\n#]*\b{re.escape(func)}\s*\([^;]*$", text, re.M)
    head = text[:m.start()] if m else text
    last = re.findall(r"^\s*#\s*pragma\s+opt_propagation\s+(on|off|reset)\b", head, re.M)
    return bool(last) and last[-1] == "off"


def first_pass_order(final, b: dict, xp: int, yp: int, name, propagation_off: bool = False) -> None:
    """For an after-allocation tie kept in program order: how the first
    (before allocation) schedule of the pair's block put them in that
    order, since its output is the program order the tie falls back to."""
    k = next(i for i, r in enumerate(final.blocks) if r is b)
    pre = next((r for r in reversed(final.blocks[:k]) if r["coloring"] and xp in r["order"]), None)
    if pre is None:
        print("  the first was in no schedule before allocation: allocation added it (in the drafts "
              "surveyed, a spill store or a stack-slot address 'add rN, sp, #K')")
        return
    if yp not in pre["order"]:
        print("  the program order it falls back to comes from the first schedule, where the two were in "
              "different blocks (merged later): their blocks' order decides it")
        return
    # Only picks among two or more ready instructions are dumped.
    d = next((r for r in pre["decisions"] if r["chosen"] == xp), None)
    x = d and next(c for c in d["cands"] if c["ptr"] == xp)
    y = d and next((c for c in d["cands"] if c["ptr"] == yp), None)
    print("  that program order is the first schedule's (before allocation)"
          + (f", cycle {d['cycle']}: " if d else ": "), end="")
    if y:
        reason = why(d, x, y, coloring=True)
        print(f"both ready; took the first because {reason}")
        keys = ("latest", "uncovers", "height", "rank")
        print("    keys " + "/".join(keys) + ": " + "/".join(str(x[k]) for k in keys) +
              " vs " + "/".join(str(y[k]) for k in keys))
        if reason.startswith("all active keys equal"):
            if propagation_off:
                print("    a tie there too, in the order the statements make them: this draft has "
                      "opt_propagation off, under which swapping two such statements swapped them in "
                      "func_0204e4ac and func_020866b4")
            else:
                print("    a tie there too: with opt_propagation on, a value's defining expression can be "
                      "substituted at its uses and the assignment removed, so statement order may not reach "
                      "the scheduler (func_020866b4: swaps changed nothing; with propagation off they did; "
                      "docs/research/mwccarm-first-schedule.md)")
    else:
        print("the second was not ready yet" + ("" if d else " (the first was the only ready instruction)"))
    dag = pre["dag"]
    for label, p in (("first", xp), ("second", yp)):
        outs = dag.get(p, {}).get("succ", [])
        print(f"    {label} in that schedule: height {dag.get(p, {}).get('height')}")
        for q, lat in outs:
            print(f"      before {name(q)}  (latency {lat})")
    gone = [p for p in pre["order"] if p not in b["order"] and "removed" in name(p)]
    if gone:
        print(f"    {len(gone)} of that block's instructions were removed before the final code (a copy "
              "coalesced away, a peephole); removing one is what scheduled the block again")


def sched_report(func: str, src: Path | None, blocks: list | None = None) -> int:
    """For each scheduled block: the first pair of instructions our
    schedule puts in the opposite order to the ROM, and why the scheduler
    took the first of them then (a key, or the other not being ready).
    blocks, when given, gets one dict per block with an inverted pair: its
    address, whether our build scheduled it again after allocation, and
    the inverted pairs left by the other choice (see resched_row)."""
    from align import compute, _key
    from match import compiler_for
    path, sym, ps, final, _ = run(func, src)
    _, rom, ours, _, _, rows = compute(func, src, compiler_for(func))
    if len(final.pcode) != len(ours):
        sys.exit(f"xray: {len(final.pcode)} final pcode for {len(ours)} instructions")
    our_idx = {ptr: j for j, (ptr, _, _, _) in enumerate(final.pcode)}
    rk, ok = [_key(t, False) for _, t in rom], [_key(t, False) for _, t in ours]
    rom_of = {}
    sm = difflib.SequenceMatcher(None, rk, ok, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for i, j in zip(range(i1, i2), range(j1, j2)):
                rom_of[j] = i
    # Moved instructions: the diff may split a swap into a delete and an
    # insert; pair each left-over instruction with the nearest left-over
    # identical one in the ROM.
    free = [i for i in range(len(rk)) if i not in set(rom_of.values())]
    for j in range(len(ok)):
        if j in rom_of:
            continue
        cand = [i for i in free if rk[i] == ok[j]]
        if cand:
            i = min(cand, key=lambda i: abs(i - j))
            free.remove(i)
            rom_of[j] = i

    def name(ptr):
        j = our_idx.get(ptr)
        return f"{ours[j][0]:#x} {ours[j][1]}" if j is not None else f"pcode {ptr:#x} (removed before the final code)"
    pre = sum(1 for b in final.blocks if b["coloring"])
    print(f"{func}: {len(final.blocks)} block schedule(s), {pre} before register allocation, "
          f"{len(final.blocks) - pre} after (blocks changed after the first pass are scheduled again)"
          + (f"; code generation split {len(final.splits)} block(s) at the 100-pcode limit" if final.splits else ""))
    # A block scheduled again after allocation: only its last schedule
    # decides the emitted order.
    # A later record overlapping an earlier one (rescheduled, split or
    # merged block) replaces it: the later schedule is what was emitted.
    last = []
    for b in reversed(final.blocks):
        if not any(set(b["order"]) & set(l["order"]) for l in last):
            last.append(b)
        elif b["coloring"] and any(not l["coloring"] for l in last if set(b["order"]) & set(l["order"])):
            # Pointers of a pre-allocation block not covered by the
            # post-allocation ones that replaced part of it.
            covered = set().union(*(l["order"] for l in last))
            rest = [p for p in b["order"] if p not in covered]
            if len(rest) > 1:
                last.append(dict(b, order=rest))
    inversions = 0
    for b in last:
        order = sorted((p for p in b["order"] if p in our_idx and our_idx[p] in rom_of), key=our_idx.get)
        inversions += sum(1 for a in range(len(order)) for c in range(a + 1, len(order))
                          if rom_of[our_idx[order[c]]] < rom_of[our_idx[order[a]]])
    print(f"{inversions} pair(s) of scheduled instructions in the opposite order to the ROM")
    inv = lambda seq: sum(1 for i in range(len(seq)) for j in range(i + 1, len(seq))
                          if seq[i] in our_idx and seq[j] in our_idx and our_idx[seq[i]] in rom_of
                          and our_idx[seq[j]] in rom_of and rom_of[our_idx[seq[j]]] < rom_of[our_idx[seq[i]]])
    args = {ptr: a for ptr, _, _, a in final.pcode}

    def rom_text(blk):
        """The ROM's instructions at block blk's addresses in ours."""
        at = sorted(ours[our_idx[p]][0] for p in blk["order"] if p in our_idx)
        return [t for a, t in rom if at[0] <= a <= at[-1]]
    found = 0
    for b in reversed(last):
        picked = {d["chosen"]: d for d in b["decisions"]}
        # By position in the final code: a later pass can still move an
        # instruction (pool loads, peephole), so compare what is emitted.
        order = sorted((p for p in b["order"] if p in our_idx and our_idx[p] in rom_of), key=our_idx.get)
        pair = None
        for a in range(len(order)):
            for c in range(a + 1, len(order)):
                if rom_of[our_idx[order[c]]] < rom_of[our_idx[order[a]]]:
                    pair = (order[a], order[c])
                    break
            if pair:
                break
        if not pair:
            continue
        if blocks is not None:
            blocks.append(resched_row(final, b, order, ours[our_idx[order[0]]][0], inv, args,
                                      lambda p: ours[our_idx[p]][1] if p in our_idx else "", rom_text))
        found += 1
        xp, yp = pair
        d = picked.get(xp)
        jx, jy = our_idx[xp], our_idx[yp]
        print(f"\nours puts   {name(xp)}")
        print(f"before      {name(yp)}")
        print(f"ROM has {rom[rom_of[jy]][1]!r} at {rom[rom_of[jy]][0]:#x} first, "
              f"{rom[rom_of[jx]][1]!r} at {rom[rom_of[jx]][0]:#x} after")
        if split_count(final, b) is not None:
            print("  " + SPLIT_HINT.format(n=split_count(final, b)))
        if not b["coloring"] and block_changes(final, b):
            print("  ours schedules this block again after allocation; first changed after its first schedule by: "
                  + ", ".join(block_changes(final, b)))
        if d is None:
            print("  (no pick recorded for it)")
            continue
        x = next(c for c in d["cands"] if c["ptr"] == xp)
        y = next((c for c in d["cands"] if c["ptr"] == yp), None)
        print(f"{'before' if b['coloring'] else 'after'} register allocation, cycle {d['cycle']}: ", end="")
        if y is not None:
            reason = why(d, x, y, coloring=bool(b['coloring']))
            print(f"both ready; took the first because {reason}")
            keys = ("latest", "uncovers", "height") + (("rank",) if b["coloring"] else ())
            print("  keys " + "/".join(keys) + ": " + "/".join(str(x[k]) for k in keys) +
                  " vs " + "/".join(str(y[k]) for k in keys))
            if not b["coloring"] and reason.startswith("all active keys equal"):
                first_pass_order(final, b, xp, yp, name, propagation_off(path, func))
        else:
            dag = b["dag"]
            preds = [(p, lat) for p, n in dag.items() for s2, lat in n["succ"] if s2 == yp]
            when = {dd["chosen"]: dd["cycle"] for dd in b["decisions"]}
            print("the second was not ready yet; its predecessors:")
            for p, lat in preds:
                w = when.get(p)
                state = ("not picked yet" if w is None or w >= d["cycle"] else
                         f"picked at cycle {w}, ready at {w + lat}" + (" (too late)" if w + lat > d["cycle"] else ""))
                print(f"  {name(p)}  latency {lat}, {state}")
            print("  the ROM's order needs the second ready by then: fewer or shorter dependencies "
                  "(e.g. its operand computed earlier, or a load/store it must follow removed), "
                  "or the first not ready yet")
        if b["coloring"]:
            try:
                sim = after_allocation(b, args)
            except ValueError:
                sim = order
            now, then = inv(order), inv(sim)
            if then < now:
                print(f"  an after-allocation reschedule of this block (which our build does not run: nothing "
                      f"changed it after coloring) leaves {then} of its {now} inverted pair(s)"
                      + (" - the ROM's order" if then == 0 else ""))
                print("  so the ROM's build inserted or deleted an instruction in this block after the first "
                      "schedule (any pcode insert/delete reschedules a block): usually a copy the allocator "
                      "coalesced and deleted (0x50ad60); also spill code, a peephole or a CFG cleanup. Give the "
                      "block such a copy (banjo, func_ov011_0213f77c: 'f(8, self->b605 = 6, 1)' instead of "
                      "'self->b605 = 6; f(8, 6, 1)')")
        # The two instructions' dependencies, both ways.
        dag = b["dag"]
        for label, p in (("first", xp), ("second", yp)):
            ins = [(q, lat) for q, n in dag.items() for s2, lat in n["succ"] if s2 == p]
            outs = dag.get(p, {}).get("succ", [])
            n = dag.get(p, {})
            print(f"  {label}: height {n.get('height')}, latest {n.get('latest')}, latency {n.get('latency')}, "
                  f"rank {n.get('rank')}" + ("" if b["coloring"] else " (ignored after allocation)"))
            for q, lat in ins:
                print(f"    after  {name(q)}  (latency {lat})")
            for q, lat in outs:
                print(f"    before {name(q)}  (latency {lat})")
    if not found:
        print("no pair of scheduled instructions is in the opposite order to the ROM; the order "
              "differs through other instructions or a later pass")
    print("\nheight = longest latency path to the block's end; latest = critical path - height. "
          "Current program order decides ties between active keys; rank and pressure apply only before allocation.")
    return 0


CUT_LIMIT = 100  # 0x4ffc90 opens a new block once the current one holds more


def counts_report(func: str, src: Path | None, show_all: bool = False) -> int:
    """Per-statement pcode counts in the blocks code generation cut at its
    100-pcode limit: for each statement (Q records, in lowering order) its
    source line, the block's count when it began and its net count, and
    how many counted pcodes would move the cut one statement either way.
    Counts are raw linked pcodes (each append or insert 1, each delete -1;
    docs/research/mwccarm-codegen-counting.md); the cut check runs at each
    statement's start."""
    path, sym, ps, final, _ = run(func, src)
    text = Path(path).read_bytes() if Path(path).is_absolute() else (ROOT / path).read_bytes()
    lowers = getattr(final, "lowers", [])
    if not lowers:
        print(f"{func}: no statement lowering records (hook too old? rebuild with 'xray.py build')")
        return 1

    def where(off):
        if off is None or off >= len(text):
            return "?", ""
        line = text.count(b"\n", 0, off) + 1
        end = text.find(b"\n", off)
        return line, text[off:end if end >= 0 else len(text)].decode("latin-1").strip()[:48]

    cut_old = {old: (new, n) for old, new, n in final.splits}
    blocks = []      # [(block, [records])] in lowering order, by the block each record began in
    for q in lowers:
        if not blocks or blocks[-1][0] != q["old"]:
            blocks.append((q["old"], []))
        blocks[-1][1].append(q)
    print(f"{func}: {len(lowers)} statement lowering(s), {len(final.splits)} block(s) cut at the "
          f"{CUT_LIMIT}-pcode limit")
    if not final.splits and not show_all:
        print("no cut; --all lists every block")
        return 0
    for b, recs in blocks:
        cut = cut_old.get(b)
        if cut is None and not show_all:
            continue
        print()
        print(f"block {b:#x}" + (f": cut once it held {cut[1]} pcodes (next statement opened {cut[0]:#x})"
                                 if cut else ""))
        for q in recs:
            line, s = where(q["offset"])
            net = q["newn"] - q["oldn"] if q["new"] == q["old"] else None
            tail = f"+{net}" if net is not None else f"-> block {q['new']:#x} (count {q['newn']})"
            ind = "  " * q["depth"]
            print(f"  {q['oldn']:4d} {tail:>9}  {ind}{line}: {s}")
        if cut is not None:
            # The cut statement is the first one that began in the new block;
            # the check sees this block's count at that statement's start.
            starts = [q["oldn"] for q in recs] + [cut[1]]
            last = starts[-2] if len(starts) > 1 else 0
            print(f"  cut: the next statement began at {cut[1]} (> {CUT_LIMIT}); remove "
                  f"{cut[1] - CUT_LIMIT} counted pcode(s) before it to keep it in this block, or add "
                  f"{CUT_LIMIT + 1 - last} before the last statement above to cut one statement earlier")
    return 0


SP_OFF_RE = re.compile(r"\[sp(?:, #(-?(?:0x[0-9a-f]+|\d+)))?\]|\bsp, #(0x[0-9a-f]+|\d+)")


def slots_report(func: str, src: Path | None) -> int:
    """Stack slots: each [sp, #N] our code uses, the variable there (from
    -g; unnamed = a spill temporary or the outgoing argument area) and the
    offset the ROM uses at the same instructions. Slot order rule
    (docs/research/mwcc-regalloc.md, Stack slots): passes by size, newest
    first in the locals list (declared locals last-declared first),
    ascending offsets."""
    from collections import Counter
    from align import compute, _key
    from match import compiler_for, load_symbols, source_path
    import regvars
    sym = load_symbols()[func]
    path = src or source_path(sym)
    mwcc = compiler_for(func)
    _, rom, ours, _, _, _ = compute(func, src, mwcc)
    sm = difflib.SequenceMatcher(None, [_key(t, False) for _, t in rom], [_key(t, False) for _, t in ours],
                                 autojunk=False)
    votes = {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            continue
        for i, j in zip(range(i1, i2), range(j1, j2)):
            a = [m.group(1) or m.group(2) or "0" for m in SP_OFF_RE.finditer(rom[i][1])]
            b = [m.group(1) or m.group(2) or "0" for m in SP_OFF_RE.finditer(ours[j][1])]
            if len(a) == len(b) == 1 and "push" not in ours[j][1] and "sub sp" not in ours[j][1] \
                    and "add sp, sp" not in ours[j][1]:
                votes.setdefault(int(b[0], 0), Counter())[int(a[0], 0)] += 1
    names = {}
    for v in regvars.variables(func, path, mwcc, sym.mode == "thumb"):
        if v["loc"].startswith("sp+"):
            names[int(v["loc"][3:], 0)] = f"{v['name']} ({v['kind']}, line {v['line']})"
    if not votes:
        print("no aligned [sp] accesses")
        return 0
    # Spill slots: insertspillcode (0x592a10) gives each spilled vreg
    # without memory a 4-byte slot from a running offset, in ascending vreg
    # number; a rematerializable one gets none (0x592a10 skips node+8 != 0).
    # Line them up with the slots the named spilled locals hold.
    spill = {}
    if diagnostic_supported(compiler_for(func)):
        try:
            with contextlib.redirect_stdout(io.StringIO()):
                ps1 = run(func, src, all_passes=True)[2]
            first = next((q for q in ps1 if not q.ok), None)
            rm = remat(first) if first is not None else {}
            sp = [(int(v), n) for pas in parse.spills.get(func, [])[:1] for v, n in pas if int(v) not in rm]
        except SystemExit:
            sp = []
        # Params passed on the stack (fifth and later) keep their incoming
        # slot and get no new one.
        stack_params = set(param_names(path.read_text(), func)[4:]) if path.exists() else set()
        sp = [(v, n) for v, n in sp if n not in stack_params]
        named_off = {n.split(" (")[0]: off for off, n in names.items()}
        spilled_names = {n for _, n in sp}
        best = None
        for start in sorted(votes):
            k = sum(1 for i, (v, n) in enumerate(sp) if named_off.get(n) == start + 4 * i)
            if best is None or k > best[0]:
                best = (k, start)
        if best and best[0] >= 2:
            for i, (v, n) in enumerate(sp):
                off = best[1] + 4 * i
                other = names.get(off, "").split(" (")[0]
                if other and other != n and other not in spilled_names:
                    break  # an address-taken local: spill slots end below it
                spill[off] = (v, n)
    print(f"{'ours':>6} {'ROM':>10}  variable")
    moved = []
    for off in sorted(votes):
        r, k = votes[off].most_common(1)[0]
        mark = "  <-" if r != off else ""
        if r != off:
            moved.append((off, r))
        label = names.get(off)
        if off in spill:
            v, n = spill[off]
            label = (label + "; " if label else "") + f"spill slot of v{v} {n if n not in ('-', '') else '(temp)'}"
        print(f"{off:#6x} {r:#6x} x{k:<3} {label or '(unnamed: call area or other)'}{mark}")
    if moved:
        print("\nslot order: per size class (<= 1, 2, 4, 8 ... bytes), offsets ascend through the locals "
              "list: declared locals last-declared lowest. Spill slots go to spilled vregs in "
              "ascending vreg number (xray.py passes shows them), so swapping two spill slots means "
              "swapping their vreg numbers: the numbering rules in docs/research/mwcc-regalloc.md "
              "(declaration order, code order of temps). To raise an address-taken local's slot "
              "within its size class declare it earlier; a smaller type moves it into a lower class.")
    return 0


def passes_report(func: str, src: Path | None) -> int:
    """Every coloring pass, the spilled ones included: push order, what
    each vreg got, and in a spilled pass which ones were spilled and why
    (the spill pick: lowest cost / degree when nothing simplifies)."""
    path, sym, ps, final, _ = run(func, src, all_passes=True)
    # Final instruction text by pcode pointer, for spill code that survives.
    text = {}
    if parse.spill_code.get(func):
        from align import compute
        from match import compiler_for
        ours = compute(func, src, compiler_for(func))[2]
        if len(ours) == len(final.pcode):
            text = {ptr: f"{o:#x} {t}" for (o, t), (ptr, _, _, _) in zip(ours, final.pcode)}
    codes = iter(parse.spill_code.get(func, []))
    for k, p in enumerate(ps, 1):
        info = {}
        order, col = simulate(p, info=info)
        actual = {v: c for v, (c, f) in p.color.items()}
        same = all(col.get(v) == actual[v] for v in col)
        print(f"pass {k}: {len(p.nodes)} vregs, K={p.k}, {'spilled' if not p.ok else 'colored'}; "
              f"simulation {'reproduces' if same else 'DIFFERS FROM'} it")
        picks = [v for v in p.push if info.get(v, (0, ''))[1] == "spill pick"]
        # Spilled = node flag 1 (colorgraph); coalesced nodes (flag 4) also
        # have no color but are not spilled.
        spilled = [v for v, (c, f) in p.color.items() if f & 1]
        rm = remat(p)

        def how(v):
            return (" (rematerializable: its def is re-emitted before each use, no stack slot)" if v in rm
                    else " (to the stack: str after each def, ldr before each use)")
        for v in picks:
            n = p.nodes[v]
            ldc = f" (L {n['L']}, D {n['D']}, C {n['C']})" if "L" in n else ""
            print(f"  spill pick v{v} {n['name'] or '(temp)'}: cost {n['cost']}"
                  f"{' = L - D - C' if v in rm else ' = 2L - 1 - C' if n['flags'] & 0x8000 else ' = 2L + D - C'}{ldc}, degree {info[v][2]} at start, "
                  f"sweep {info[v][0]}{'  -> spilled' + how(v) if v in spilled else '  -> got ' + rname(actual[v])}")
        for v in spilled:
            if v not in picks:
                print(f"  spilled v{v} {p.nodes[v]['name'] or '(temp)'}{how(v)}")
        if p.ok:
            continue
        code = next(codes, [])
        if code is None:
            print("  spill code: not recorded (too many pcode for the hook's table)")
            continue
        print(f"  spill code inserted by insertspillcode: {len(code)} instruction(s)")
        nxt = ps[k] if k < len(ps) else None
        for ptr, op in code:
            args = nxt.pcode.get(ptr, []) if nxt else []
            regs = " ".join(f"{'v' if a[3] >= p.nreal else 'r'}{a[3]}"
                            f"{'(def)' if a[2] & 2 else ''}{'(use)' if a[2] & 1 else ''}"
                            for a in args if a[0] == 0 and a[1] == p.cls)
            print(f"    {ptr:#x} op {op}" + (f"  {regs}" if regs else "")
                  + f"  -> {text.get(ptr, '(not in the final code)')}")
    return 0


def summary(func: str, src: Path | None = None) -> str:
    """One line for match.py brief: the mismatched vregs, or ''."""
    if not diagnostic_supported(compiler_for_func(func)):
        return ""
    path, sym, ps, final, _ = run(func, src)
    p = ps[-1]
    votes = rom_votes(func, src, p, final)[0]
    want = {v: c.most_common(1)[0][0] for v, c in votes.items()}
    actual = {v: c for v, (c, f) in p.color.items()}
    bad = mismatches(actual, want)
    if not bad:
        return "every traced vreg has the ROM's register"
    return ", ".join(f"v{v} {p.nodes[v]['name'] or 'temp'} {rname(actual[v])}->{rname(want[v])}"
                     for v in sorted(bad, key=p.push.index)[:6])


def compiler_for_func(func: str) -> str:
    sys.path.insert(0, str(TOOLS))
    from match import compiler_for
    return compiler_for(func)


def diagnostic_supported(version: str) -> bool:
    from xray_compiler import supported
    return supported(version)


def resolve_vreg(p: Pass, name: str) -> int:
    """A vreg by number (`v123`) or by its variable's name (unique)."""
    if re.fullmatch(r"v\d+", name):
        v = int(name[1:])
        if v not in p.nodes:
            raise SystemExit(f"xray: no live-range node v{v}")
        return v
    hits = sorted(v for v, n in p.nodes.items() if n["name"] == name)
    if len(hits) != 1:
        raise SystemExit(f"xray: {name!r} is " + (", ".join(f"v{v}" for v in hits) or "no vreg") +
                         "; name it as vN")
    return hits[0]


def whatif_report(func: str, src: Path | None, args: list) -> int:
    """Several what-ifs at once on the dumped graph: --order a,b,c gives
    those vregs their current numbers in that order (a lowest); --at x=N
    puts x at scan position N (a fraction sits between two vregs);
    --late a,b; --drop a:b,c:d; --merge a:b (one variable, numbered as a);
    --move L:T / L:T+ (statement on line L just before / after line T's)."""
    number, late, drop, merges, moves = {}, set(), set(), [], []
    path, sym, ps, final, _ = run(func, src)
    p = ps[-1]
    votes, _, _, _ = rom_votes(func, src, p, final)
    want = {v: c.most_common(1)[0][0] for v, c in votes.items()}
    i = 0
    while i < len(args):
        opt = args[i]
        val = args[i + 1] if i + 1 < len(args) else ""
        if opt == "--order":
            vs = [resolve_vreg(p, x) for x in val.split(",")]
            for v, slot in zip(vs, sorted(vs)):
                number[v] = slot
        elif opt == "--at":
            x, n = val.split("=")
            number[resolve_vreg(p, x)] = float(n)
        elif opt == "--late":
            late |= {resolve_vreg(p, x) for x in val.split(",")}
        elif opt == "--drop":
            for e in val.split(","):
                x, y = e.split(":")
                drop.add(frozenset((resolve_vreg(p, x), resolve_vreg(p, y))))
        elif opt == "--merge":
            x, y = val.split(":")
            merges.append((resolve_vreg(p, x), resolve_vreg(p, y)))
        elif opt == "--move":
            mt = re.fullmatch(r"(\d+):(\d+)(\+?)", val)
            if not mt:
                raise SystemExit("xray: --move takes L:T or L:T+ (source lines)")
            spec = (int(mt.group(1)), int(mt.group(2)), "after" if mt.group(3) else "before")
            rs = move_rows(move_context(p, final, rom_votes.ptrline), not propagation_off(path, func), only=spec)
            if not rs:
                raise SystemExit(f"xray: no statement on line {spec[0]} that can move within its block to line "
                                 f"{spec[1]} (one block, no branch, call or compare, every line between in it)")
            r = rs[0]
            if r["gate"] == "invalid":
                raise SystemExit(f"xray: moving line {spec[0]} {spec[2]} line {spec[1]} reverses a dependence "
                                 "in the first schedule")
            why = {"changed": "the first schedule orders the block differently, so liveness changes too and "
                              "only the renumbering is modelled",
                   "unknown": "the first schedule of its block is not replayed"}.get(r["gate"])
            if "K" in r["flags"]:
                why = "a constant crossing a call may need a new register"
            print(f"move line {spec[0]} {spec[2]} line {spec[1]}"
                  + (" (" + "; ".join(f"{k} {MOVE_FLAG[k]}" for k in r["flags"]) + ")" if r["flags"] else "") + ": "
                  + (f"UNRELIABLE, {why}" if why else "the first schedule keeps its order, only the numbering "
                     "changes (exact)") + "; temps: "
                  + (", ".join(f"v{v} -> {x:.2f}" for v, x in sorted(r["number"].items())) or "none"))
            number.update(r["number"])
            moves.append(r)
        else:
            raise SystemExit(f"xray: unknown option {opt}")
        i += 2
    q = p
    for a, b in merges:
        q = merged(q, a, b)
        number.setdefault(a, a)
    _, base = simulate(p)
    actual = {v: c for v, (c, f) in p.color.items()}
    simok = all(base.get(v) == actual[v] for v in base)
    simulate.uncosted = False
    _, col = simulate(q, number or None, drop, late=late)
    for a, b in merges:
        col[b] = col.get(a)
    before, after = mismatches(actual, want), mismatches(col, want)
    print(f"{func}: {len(before)} vreg(s) in a different register from the ROM; with these what-ifs "
          f"{len(after)}" + ("" if simok else " (the simulation does not reproduce the compiler here)"))
    for v in sorted(set(want) | set(col)):
        if actual.get(v) != col.get(v) or v in after:
            mark = "ok" if col.get(v) == want.get(v) else "<-"
            print(f"  v{v} {p.nodes[v]['name'] or '(temp)'}: {rname(actual.get(v))} -> {rname(col.get(v))}, "
                  f"ROM {rname(want[v]) if v in want else '?'}  {mark}")
    if moves:
        ctx = score_context(func, src)
        tag = "register-only" if all(r["gate"] == "same" and "K" not in r["flags"] for r in moves) else "statement move"
        score, note = consequence(const_copies(p, final), final, col, actual, tag, list(number), ctx)
        print(f"score now {score_now(ctx)}, predicted {score}" + (f" ({note})" if note else ""))
    if simulate.uncosted:
        print(UNCOSTED)
    return 0 if not after else 1


def main() -> int:
    a = sys.argv[1:]
    if not a or a[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    if a[0] == "build":
        print(build())
        return 0
    if a[0] == "sched":
        return sched_report(a[1], Path(a[2]) if len(a) > 2 else None)
    if a[0] == "raw":
        allp = "--passes" in a
        a = [x for x in a if x != "--passes"]
        print(run(a[1], Path(a[2]) if len(a) > 2 else None, allp)[4], end="")
        return 0
    if a[0] == "slots":
        return slots_report(a[1], Path(a[2]) if len(a) > 2 else None)
    if a[0] == "counts":
        show = "--all" in a
        a = [x for x in a if x != "--all"]
        return counts_report(a[1], Path(a[2]) if len(a) > 2 else None, show)
    if a[0] == "passes":
        return passes_report(a[1], Path(a[2]) if len(a) > 2 else None)
    if a[0] == "whatif":
        rest = a[2:]
        src = None
        if rest and not rest[0].startswith("--"):
            src, rest = Path(rest[0]), rest[1:]
        return whatif_report(a[1], src, rest)
    show_all = "--all" in a
    fast = "--fast" in a
    a = [x for x in a if x not in ("--all", "--fast")]
    return report(a[0], Path(a[1]) if len(a) > 1 else None, show_all, fast)


if __name__ == "__main__":
    sys.exit(main())
