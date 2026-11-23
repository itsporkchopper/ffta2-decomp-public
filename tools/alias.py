#!/usr/bin/env python3
"""Explain memory-ordering differences: why mwccarm's scheduler did or did
not put an edge between two loads/stores (which decides store/load order
and whether a store can move past the epilogue's `add sp` / `pop`).

    alias.py build             patch a copy of mwccarm 2.0/sp1p5 with the
                               alias observer (tools/xray/hook.c plus
                               tools/alias/hook.c) into build/alias/; needs
                               clang. The other commands build it on first
                               use; the cache is keyed on both hook sources.
    alias.py edges FUNC [SRC] [--at 0xLO-0xHI]
                               every instruction of the compiled draft that
                               carries an alias (final offset, source line,
                               instruction, alias), then every pair the
                               scheduler asked about with its answer and why
    alias.py why FUNC [SRC] 0xA 0xB
                               the two instructions at those final offsets:
                               the overlap answer, then how each alias was
                               built (the def it came from, unions), with
                               the raw records underneath
    alias.py bases FUNC        from the ROM (build/asm_ref): each data word
                               in FUNC's literal pool, the offsets FUNC
                               reaches through it, how many other functions
                               hold the same word, which offsets only FUNC
                               uses, and whether the word looks like the
                               original translation unit's section base

FUNC's draft is found like match.py does (SRC overrides; a FUNC outside
symbols.txt needs SRC). sp1p5 and ARM only. Every compile also runs the
stock compiler and compares the two objects; the tool says so and stops
if they differ.

Reading `edges`. An alias is what the instruction may touch:
    data_X whole (N)      the whole object, N bytes as declared (`T x[]`
                          has no declared size)
    data_X+0x4..0x8       a part of it (constant offset and width)
    WORST-CASE            worst_case_ptr: overlaps every member
    worst_case_func       the alias calls carry
`member` / `not member` says whether the alias is in worst_case_ptr.
Externs, file-level variables and anything an alias union touched are
members; a function-scope `static` is not, so a store to one has no
memory edge to the epilogue pop (in the ROM such a store sits below
`add sp`). A pair line is one scheduler query: `overlap` put a memory
edge between the two, `no edge` put none (the tool sees only the alias
test, not the scheduler's other edges). Pairs the scheduler never asked
about are not listed.

Reading `why`. "uses a base register defined for data_Y" is an alias
union: the address was loaded for another variable and reused, both
objects join worst_case_ptr and the instruction becomes WORST-CASE. "out
of bounds" is the declared-size rule (docs/matching-guide.md, "Load/store
order across globals"). Anything else is printed as raw records (their
format is in tools/alias/hook.c) and called "not classified".

Reading `bases`. mwccarm addresses a variable the translation unit
DEFINES with an initialiser (`= 0` too) as section base + offset through
one pool word per section; each access keeps its own variable's alias, a
base register reused for another variable gives the worst-case alias,
and function-scope statics stay out of worst_case_ptr. A word flagged
SECTION BASE has the shape of such a base (the signals are printed);
batch 1195 found no extern declaration that reproduces those aliases.
Offsets only FUNC uses are candidates for its function-scope statics.
The scan follows `mov` and `add/sub #imm` copies of the base only; "also"
lists uses it could not turn into an offset (the register may be stale
there: the scan keeps a value alive across a conditional write). A
pointer stepped round a loop is reported as walked, and that function's
offsets never count as its own variables.
"""
from __future__ import annotations
import contextlib
import hashlib
import io
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / "tools"
HOOK = TOOLS / "alias/hook.c"
XRAY_HOOK = TOOLS / "xray/hook.c"
VERSION = "2.0/sp1p5"
OUT_DIR = ROOT / "build/alias" / VERSION
ASM_REF = ROOT / "build/asm_ref"

# Callees whose every call goes through the observer, and the scheduler's
# overlap test, hooked only where the dependence builder calls it.
HOOKED = {0x559450: "_b_alias", 0x591BF0: "_b_prop", 0x5597E0: "_b_disp", 0x591B00: "_b_def"}
OVERLAP = (0x559BA0, 0x4FF0E0, 0x4FF1F0, "_b_ovl")
FINAL_SITE = (0x471D6D, 0x4FE660, "_b_final")   # xray's own final-code call site

sys.path.insert(0, str(TOOLS))


def hook_key() -> str:
    h = hashlib.sha1(XRAY_HOOK.read_bytes())
    h.update(HOOK.read_bytes())
    h.update(repr((sorted(HOOKED.items()), OVERLAP, FINAL_SITE)).encode())
    return h.hexdigest()[:12]


def exe_path() -> Path:
    return OUT_DIR / hook_key() / "mwccarm.exe"


def call_sites(exe: bytes) -> list:
    """(address of the e8 call, target, hook symbol) for every call in
    .text to a HOOKED routine, and the overlap calls in OVERLAP's range."""
    pe = struct.unpack_from("<I", exe, 0x3C)[0]
    nsec = struct.unpack_from("<H", exe, pe + 6)[0]
    opt = struct.unpack_from("<H", exe, pe + 20)[0]
    base = struct.unpack_from("<I", exe, pe + 24 + 28)[0]
    out = []
    for i in range(nsec):
        o = pe + 24 + opt + 40 * i
        if exe[o:o + 5] != b".text":
            continue
        _vs, va, rs, rp = struct.unpack_from("<IIII", exe, o + 8)
        j = exe.find(b"\xe8", rp)
        while 0 <= j < rp + rs - 4:
            at = base + va + j - rp
            target = (at + 5 + struct.unpack_from("<i", exe, j + 1)[0]) & 0xFFFFFFFF
            if target in HOOKED:
                out.append((at, target, HOOKED[target]))
            elif target == OVERLAP[0] and OVERLAP[1] <= at < OVERLAP[2]:
                out.append((at, target, OVERLAP[3]))
            j = exe.find(b"\xe8", j + 1)
    return out


def build(quiet: bool = False) -> Path:
    """Build build/alias/2.0/sp1p5/<key>/mwccarm.exe with xray's patcher
    (its module globals are redirected for the call and restored)."""
    import xray
    exe = exe_path()
    if exe.exists():
        if not quiet:
            print(f"alias: up to date: {exe.relative_to(ROOT)}")
        return exe
    od = exe.parent
    od.mkdir(parents=True, exist_ok=True)
    stock = (xray.ORIG_DIR / "mwccarm.exe").read_bytes()
    sites = call_sites(stock)
    taken = {p[0] for p in xray.PATCHES if p[0] != FINAL_SITE[0]}
    clash = [hex(s[0]) for s in sites if s[0] in taken]
    if clash:
        sys.exit(f"alias: call sites already patched by xray: {clash}")
    if not any(p[0] == FINAL_SITE[0] for p in xray.PATCHES):
        sys.exit("alias: xray no longer patches the final-code call site; update FINAL_SITE")
    if sum(1 for s in sites if s[2] == OVERLAP[3]) == 0:
        sys.exit("alias: no overlap call site found in the scheduler")
    patches = [FINAL_SITE if p[0] == FINAL_SITE[0] else p for p in xray.PATCHES] + sites
    (od / f"hook.{os.getpid()}.c").write_text(XRAY_HOOK.read_text() + "\n" + HOOK.read_text())
    os.replace(od / f"hook.{os.getpid()}.c", od / "hook.c")
    saved = xray.SRC_DIR, xray.PATCHES
    try:
        xray.SRC_DIR, xray.PATCHES = od, patches
        out = xray.build(directory=od)
    finally:
        xray.SRC_DIR, xray.PATCHES = saved
    if not quiet:
        print(f"alias: built {out.relative_to(ROOT)} ({len(sites)} call sites, "
              f"{sum(1 for s in sites if s[2] == OVERLAP[3])} overlap)")
    return out


# -- compile and parse -------------------------------------------------------

class Alias:
    """One printed alias: null, WCP, WCF or ptr:kind:index[:object:offset:size]."""

    def __init__(self, text: str):
        self.raw, _, m = text.partition("/")
        self.member = int(m) if m.lstrip("-").isdigit() else None
        f = self.raw.split(":")
        self.kind = self.raw if self.raw in ("null", "WCP", "WCF") else int(f[1])
        self.name = f[3] if len(f) >= 6 else None
        self.off = int(f[4]) if len(f) >= 6 else None
        self.size = int(f[5]) if len(f) >= 6 else None

    def same(self, other: "Alias") -> bool:
        return self.raw == other.raw

    def text(self) -> str:
        if self.kind == "null":
            return "no alias"
        if self.kind == "WCP":
            return "WORST-CASE"
        if self.kind == "WCF":
            return "worst_case_func"
        if self.kind == 0:
            return f"{self.name} whole ({self.size:#x})" if self.size else f"{self.name} whole (no declared size)"
        if self.kind == 1:
            return f"{self.name}+{self.off:#x}..{self.off + self.size:#x}"
        return f"alias set {self.raw}"

    def full(self) -> str:
        if self.kind in ("null", "WCP") or self.member is None:
            return self.text()
        return self.text() + (" [member]" if self.member == 1 else " [not member]" if self.member == 0 else "")


def overlap_reason(r: int, a: Alias, b: Alias) -> str:
    """Why the query answered r, from the two aliases; says so when the
    aliases do not explain the answer."""
    want, why = None, "not classified"
    if "null" in (a.kind, b.kind):
        why = "one side has no alias"
    elif a.kind == "WCP" and b.kind == "WCP":
        want, why = 1, "both are worst-case"
    elif "WCP" in (a.kind, b.kind):
        o = b if a.kind == "WCP" else a
        if o.kind == "WCF":
            why = "worst-case against worst_case_func"
        elif o.member == 1:
            want, why = 1, f"{o.text()} is a member of worst_case_ptr, the other side is worst-case"
        elif o.member == 0:
            want, why = 0, (f"{o.text()} is NOT a member of worst_case_ptr (as a function-scope static is "
                            "not), so the worst-case side does not overlap it")
    elif a.kind in (0, 1) and b.kind in (0, 1):
        if a.name != b.name:
            want, why = 0, f"different objects ({a.name}, {b.name}), both precise"
        elif a.off < b.off + b.size and b.off < a.off + a.size:
            want, why = 1, f"same object {a.name}, the byte ranges overlap"
        else:
            want, why = 0, f"same object {a.name}, disjoint parts"
    if want is not None and want != r:
        return f"{why}: but that predicts {'overlap' if want else 'no edge'}; read the raw record"
    return why


class Observation:
    pass


def observe(func: str, src: "Path | None") -> Observation:
    """Compile the draft with the observer and with the stock compiler,
    compare the objects, and return FUNC's records."""
    from match import CC_FLAGS, TOOLS as BIN, compile_src, compiler_for, include_dirs, load_symbols, source_path
    version = compiler_for(func)
    if version != VERSION:
        sys.exit(f"alias: {func} is compiled with mwccarm {version}; the observer exists for {VERSION} only")
    sym = load_symbols().get(func)
    if sym is None and src is None:
        sys.exit(f"alias: {func} is not in symbols.txt; give its source file")
    path = (src or source_path(sym)).resolve()
    if not path.exists():
        sys.exit(f"alias: no source file {path}")
    if (sym.mode == "thumb") if sym is not None else str(path).endswith(".thumb.c"):
        sys.exit(f"alias: {func} is Thumb; the observer maps final pcode to offsets for ARM only")
    exe = build(quiet=True)
    flags = " ".join(CC_FLAGS).split() + [x for d in include_dirs() for x in ("-i", str(ROOT / d))]
    ob = Observation()
    ob.func, ob.path, ob.sym = func, path, sym
    with tempfile.TemporaryDirectory() as tmp:
        dump, o1, o2 = Path(tmp) / "alias.txt", Path(tmp) / "obs.o", Path(tmp) / "stock.o"
        env = dict(os.environ, MWCC_XRAY=str(dump), MWCC_XRAY_ALL="1")
        r = subprocess.run([str(BIN / "wibo"), str(exe), *flags, "-c", str(path), "-o", str(o1)],
                           capture_output=True, text=True, cwd=ROOT, env=env)
        if r.returncode or not dump.exists() or not o1.exists():
            sys.exit("COMPILE ERROR (observer)\n" + (r.stdout + r.stderr).strip())
        ok, msg = compile_src(path, o2, VERSION, False)
        if not ok:
            sys.exit("COMPILE ERROR (stock)\n" + msg)
        ob.identical = o1.read_bytes() == o2.read_bytes()
        ob.size = o2.stat().st_size
        if not ob.identical:
            sys.exit(f"alias: the observer's object DIFFERS from stock {VERSION}'s for {path}; "
                     "its records cannot be trusted (rebuild: remove build/alias)")
        text = dump.read_text(errors="replace")
        dis = subprocess.run(["arm-none-eabi-objdump", "-d", str(o2)], capture_output=True, text=True).stdout
    if re.search(r"^T$", text, re.M):
        sys.exit("alias: the dump overflowed the hook's buffer")
    ob.insns = function_insns(dis, func)
    ob.records, ob.final = function_records(text, func)
    if not ob.final:
        sys.exit(f"alias: no final code for {func} in the dump of {path}")
    ob.pos = {p: 4 * k for k, p in enumerate(ob.final)}
    ob.warn = None
    n = len(ob.final)
    words = [t for _o, t in ob.insns]
    if n > len(words) or any(not t.startswith(".word") for t in words[n:]) or (n and words[n - 1].startswith(".word")):
        ob.warn = (f"{n} final pcodes against {len(words)} words of code: offsets assume one instruction "
                   "per pcode and are not verified here")
    ob.text = dict(ob.insns)
    ob.alias = {}                      # pcode -> Alias at final code
    for rec in ob.records:
        if rec[0] == "jA":
            ob.alias[int(rec[1], 16)] = Alias(rec[2])
    ob.lines = None
    try:
        import srclines
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            ob.lines = srclines.line_table(func, path, VERSION, False)
    except (Exception, SystemExit):
        ob.lines = None
    return ob


def function_insns(dis: str, func: str) -> list:
    out, on = [], False
    for l in dis.splitlines():
        if re.match(r"^[0-9a-f]+ <%s>:" % re.escape(func), l):
            on = True
            continue
        if on and re.match(r"^[0-9a-f]+ <", l):
            break
        m = re.match(r"^\s+([0-9a-f]+):\s+[0-9a-f]+\s+(.*)$", l)
        if on and m:
            out.append((int(m.group(1), 16), " ".join(m.group(2).split(";")[0].split("@")[0].split())))
    if out:
        first = out[0][0]
        out = [(o - first, t) for o, t in out]
    return out


def function_records(text: str, func: str) -> "tuple[list, list]":
    """(observer records since the previous function's final code, final
    pcode pointers) of the last `Z func` in the dump. Pcode pointers
    repeat between functions, so only this stretch is FUNC's."""
    pending, records, final, cur = [], [], [], None
    for l in text.splitlines():
        tag = l[:2]
        if tag == "Z ":
            cur = l[2:].strip()
            if cur == func:
                records, final = pending, []
            pending = []
        elif tag == "F ":
            cur = None
        elif tag == "I " and cur == func:
            final.append(int(l.split()[1], 16))
        elif l.startswith("j") and len(l) > 3 and l[2] == " ":
            pending.append(l.split())
    return records, final


def line_of(ob: Observation, off: int) -> str:
    if not ob.lines:
        return "-"
    import srclines
    n = srclines.line_at(ob.lines, off)
    return str(n) if n is not None else "-"


def insn(ob: Observation, p: int) -> str:
    o = ob.pos.get(p)
    return f"{o:#6x} {ob.text.get(o, '?')}" if o is not None else f"(pcode {p:#x} not in final code)"


def queries(ob: Observation) -> dict:
    """(pa, pb) -> list of (r, Alias a, Alias b) in dump order."""
    out = {}
    for rec in ob.records:
        if rec[0] == "jO" and len(rec) >= 6:
            out.setdefault((int(rec[1], 16), int(rec[2], 16)), []).append((int(rec[3]), Alias(rec[4]), Alias(rec[5])))
    return out


def header(ob: Observation):
    try:
        shown = ob.path.relative_to(ROOT)
    except ValueError:
        shown = ob.path
    print(f"alias: {ob.func} from {shown}; observer object identical to stock {VERSION} ({ob.size} bytes)")
    if ob.warn:
        print(f"alias: WARNING: {ob.warn}")


def edges(func: str, src: "Path | None", lo: int, hi: int) -> int:
    ob = observe(func, src)
    header(ob)
    q = queries(ob)
    stale = 0
    print(f"\ninstructions with an alias in {lo:#x}-{min(hi, 4 * len(ob.final)):#x} (offset, source line, instruction, alias)")
    for p in ob.final:
        o = ob.pos[p]
        a = ob.alias.get(p)
        if a is None or not lo <= o <= hi:
            continue
        print(f"  {o:#6x} {line_of(ob, o):>5}  {ob.text.get(o, '?'):<34} {a.full()}")
    print("\nscheduler queries (last answer per pair; xN: asked N times)")
    shown = 0
    for (pa, pb), rs in q.items():
        oa, ob_ = ob.pos.get(pa), ob.pos.get(pb)
        if oa is None or ob_ is None or not (lo <= oa <= hi or lo <= ob_ <= hi):
            continue
        r, a, b = rs[-1]
        for p, x in ((pa, a), (pb, b)):
            fa = ob.alias.get(p)
            if fa is not None and not fa.same(x):
                stale += 1
        n = f" x{len(rs)}" if len(rs) > 1 else ""
        flip = " (earlier answers differed)" if len({x[0] for x in rs}) > 1 else ""
        print(f"  {oa:#6x} {ob.text.get(oa, '?'):<26} || {ob_:#6x} {ob.text.get(ob_, '?'):<26} "
              f"{'overlap' if r else 'no edge':<8}{n}{flip}\n           {a.full()}  ||  {b.full()}\n           {overlap_reason(r, a, b)}")
        shown += 1
    if not shown:
        print("  none in this range")
    if stale:
        print(f"\n{stale} alias(es) changed between a query and the final code; the pair lines show the alias at the query")
    return 0


def construction(ob: Observation, p: int) -> list:
    """Groups of records that built pcode p's alias: each propagation
    (jE) with the def read before it (jV) and what ran inside it."""
    groups, pend_v, inner = [], [], []
    for rec in ob.records:
        t = rec[0]
        if t == "jV":
            pend_v.append(rec)
        elif t in ("jL", "jU") and int(rec[1], 16) == p:
            inner.append(rec)
        elif t == "jE":
            if int(rec[1], 16) == p:
                g = (tuple(map(tuple, pend_v[-1:])), tuple(map(tuple, inner)), tuple(rec))
                if groups and groups[-1][0] == g:
                    groups[-1][1] += 1
                else:
                    groups.append([g, 1])
            pend_v, inner = [], []
    return groups


def declared_size(ob: Observation, name: str) -> "int | None":
    for rec in ob.records:
        if rec[0] == "jL" and rec[3] == name:
            return int(rec[4])
    return None


def explain_group(ob: Observation, g: tuple) -> str:
    vs, inner, e = g
    al, off = Alias(e[4]), int(e[5])
    before, after = Alias(e[6]), Alias(e[8])
    via = f"through register {e[3]} (its number at propagation) whose def carries {al.text()}"
    if vs:
        d = int(vs[0][1], 16)
        via += f" (def: {insn(ob, d).strip()})"
    if after.same(before):
        if before.kind == "WCP":
            return f"{via}: already worst-case, stays worst-case"
        return f"{via}: alias unchanged ({after.text()})"
    if before.kind == "null":
        return f"{via}: the instruction had no alias of its own and takes the def's -> {after.text()}"
    if after.kind == "WCP":
        if al.kind == "WCP":
            return f"{via}: the def is already worst-case, so the access becomes WORST-CASE"
        if al.name is not None and before.name is not None and al.name != before.name:
            return (f"access to {before.name} through a base register defined for {al.name}: alias union, both "
                    "objects join worst_case_ptr -> WORST-CASE alias")
        if al.name is not None and al.name == before.name:
            size = declared_size(ob, al.name)
            for u in inner:
                if u[0] == "jU" and size is not None and Alias(u[2]).off is not None:
                    reach = Alias(u[2]).off + int(u[3]) + int(u[4])
                    if reach > size:
                        return (f"out of bounds: the def's part of {al.name} at {Alias(u[2]).off:#x} displaced by "
                                f"{int(u[3]):#x}, width {int(u[4])} reaches {reach:#x} > declared {size:#x} "
                                "-> WORST-CASE alias")
            return f"{via}: same object {al.name} on both sides, became WORST-CASE; cause not classified (offset field {off})"
        return f"{via}: became WORST-CASE; cause not classified"
    return f"{via}: {before.text()} -> {after.text()}; not classified"


def why(func: str, src: "Path | None", a_off: int, b_off: int) -> int:
    ob = observe(func, src)
    header(ob)
    rev = {o: p for p, o in ob.pos.items()}
    for o in (a_off, b_off):
        if o not in rev:
            sys.exit(f"alias: no instruction at {o:#x} (code is 0..{4 * len(ob.final) - 4:#x})")
    pa, pb = rev[a_off], rev[b_off]
    print()
    for o, p in ((a_off, pa), (b_off, pb)):
        a = ob.alias.get(p)
        print(f"  {o:#6x} line {line_of(ob, o):>4}  {ob.text.get(o, '?'):<34} {a.full() if a else 'no alias'}")
    q = queries(ob)
    rs = [(k, x) for k in ((pa, pb), (pb, pa)) for x in q.get(k, [])]
    print("\noverlap")
    if not rs:
        print("  the scheduler never put the alias question for this pair in this compile (no overlap query names both)")
    else:
        (k, (r, a, b)) = rs[-1]
        if k == (pb, pa):
            a, b = b, a
        answers = sorted({x[1][0] for x in rs})
        print(f"  {'OVERLAP: the alias test puts a memory edge between them' if r else 'NO EDGE from the alias test'}"
              f" (asked {len(rs)} time(s){', answers ' + str(answers) if len(answers) > 1 else ''})")
        print(f"  {a_off:#x}: {a.full()}\n  {b_off:#x}: {b.full()}\n  because {overlap_reason(r, a, b)}")
    for o, p in ((a_off, pa), (b_off, pb)):
        print(f"\nhow the alias of {o:#x} ({ob.text.get(o, '?')}) was built")
        own = [rec for rec in ob.records if rec[0] == "jL" and int(rec[1], 16) == p]
        groups = construction(ob, p)
        if not groups:
            fa = ob.alias.get(p)
            print(f"  nothing was propagated to it: it keeps the alias code generation gave it"
                  f" ({fa.full() if fa else 'none'})")
        seen = set()
        for g, n in groups:
            s = explain_group(ob, g)
            if s in seen:
                continue
            seen.add(s)
            print(f"  - {s}" + (f"  (x{n})" if n > 1 else ""))
            for rec in list(g[0]) + list(g[1]) + [g[2]]:
                print("      " + " ".join(rec))
        if not groups and own:
            for rec in own[:6]:
                print("      " + " ".join(rec))
    return 0


# -- bases: ROM scan ---------------------------------------------------------

FUNC_RE = re.compile(r"^\s+(arm|thumb)_func_start (\S+)$")
WORD_RE = re.compile(r"^(\.L_\w+):\s+\.word\s+(\S.*?)\s*$")
LABEL_RE = re.compile(r"^(\.L_\w+|\w+):")
CONDS = "eq|ne|cs|cc|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|hs|lo|al"
BASES = ("ldrsb|ldrsh|ldrb|ldrh|ldrd|ldr|strb|strh|strd|str|movw|movt|mov|mvn|add|adc|sub|sbc|rsb|rsc|and|orr|eor|bic|"
         "mul|mla|umull|umlal|smull|smlal|lsl|lsr|asr|ror|rrx|clz|cmp|cmn|tst|teq|push|pop|ldm\\w\\w|stm\\w\\w|ldm|stm")
MN_RE = re.compile(rf"^({BASES})(s?)({CONDS})?$")
BR_RE = re.compile(rf"^(blx|bl|bx|b)({CONDS})?$")
WALK_LIMIT = 16     # offsets one register may hold before the scan calls it a walked pointer
CALLER_SAVED = ("r0", "r1", "r2", "r3", "ip", "lr", "r12", "r14")
NO_DST = ("cmp", "cmn", "tst", "teq", "str", "strb", "strh", "strd", "push")


def split_mnemonic(mn: str) -> "tuple[str, bool]":
    """(base mnemonic, conditional) of a UAL mnemonic as dsd prints it."""
    m = BR_RE.match(mn)
    if m:
        return m.group(1), bool(m.group(2)) and m.group(2) != "al"
    m = MN_RE.match(mn)
    if m:
        return m.group(1), bool(m.group(3)) and m.group(3) != "al"
    return mn, False


def split_ops(ops: str) -> list:
    return [o.strip() for o in re.split(r",\s*(?![^\[{]*[\]}])", ops)] if ops else []


def imm(text: str) -> int:
    return int(text.replace("#", "").strip(), 0)


def parse_function(lines: list) -> "tuple[list, dict, dict]":
    """(instructions [(mnemonic, operand text)], label -> instruction index,
    pool label -> .word operand) of one function's dsd listing. Pool words
    take a slot too, so index * 4 is the ARM offset."""
    ins, labels, pool = [], {}, {}
    for l in lines:
        s = l.split(";")[0].rstrip()
        if not s.strip() or FUNC_RE.match(s) or "_func_end" in s:
            continue
        m = WORD_RE.match(s.strip())
        if m:
            labels[m.group(1)] = len(ins)
            pool[m.group(1)] = m.group(2)
            ins.append((".word", m.group(2)))
            continue
        m = LABEL_RE.match(s.strip())
        if m:
            labels[m.group(1)] = len(ins)
            s = s.strip()[m.end():]
            if not s.strip():
                continue
        parts = s.split(None, 1)
        ins.append((parts[0], parts[1].strip() if len(parts) > 1 else ""))
    return ins, labels, pool


def scan_base(lines: list, want) -> "tuple[dict, list]":
    """Forward may-dataflow of "register holds the base (+k)" from each
    `ldr rX, <pool label>` that want(label, operand) accepts, through mov
    and add/sub #imm copies; killed by other writes and, for r0-r3/ip/lr,
    by calls. Returns ({offset: set of mnemonics}, other uses);
    scan_base.walked says a register was stepped through more than
    WALK_LIMIT offsets (a loop over an array)."""
    ins, labels, pool = parse_function(lines)
    scan_base.calls, scan_base.walked = [], False
    if not ins:
        return {}, []
    state = [None] * len(ins)
    state[0] = {}
    work = [0]
    uses, other, calls = {}, {}, {}

    def merge(t, st):
        if t is None or not 0 <= t < len(ins):
            return
        cur = state[t]
        if cur is None:
            state[t] = {k: set(v) for k, v in st.items()}
            work.append(t)
            return
        changed = False
        for k, v in st.items():
            if not v <= cur.get(k, set()):
                cur.setdefault(k, set()).update(v)
                changed = True
        # a register absent on one path may still hold the base on another: keep the union
        if changed:
            work.append(t)

    steps = 0
    while work and steps < 400000:
        steps += 1
        x = work.pop()
        mn, ops = ins[x]
        if mn == ".word" or mn.startswith("."):
            continue
        st = state[x]
        base, cond = split_mnemonic(mn)
        opl = split_ops(ops)
        dst = opl[0] if opl else None
        for reg, offs in st.items():
            mu = re.search(r"\[%s(?:, (#-?[0-9a-fx]+))?(?:, ([^\]]+))?\](!?)(, .+)?" % reg, ops)
            if mu and base[:3] in ("ldr", "str") and not (dst == reg and base.startswith("str") and not mu):
                if mu.group(2) or mu.group(3) or mu.group(4):
                    for o in offs:
                        other.setdefault(f"indexed or writeback from +{o:#x} ({mn} {ops})", x)
                else:
                    d = imm(mu.group(1)) if mu.group(1) else 0
                    for o in offs:
                        uses.setdefault(o + d, set()).add(base)
                if base.startswith("str") and dst == reg:
                    for o in offs:
                        other.setdefault(f"address +{o:#x} stored to memory ({mn} {ops})", x)
            elif base in ("push", "pop") or base.startswith(("ldm", "stm")):
                pass                       # a register list saves or restores it; not a use of the address
            elif re.search(r"\b%s\b" % reg, ops):
                is_def = dst == reg and base not in NO_DST and base not in ("b", "bl", "bx", "blx")
                srcs = ",".join(opl[1:]) if is_def else ops
                rest = opl[1:]
                copy = (base == "mov" and rest == [reg]) or (base in ("add", "sub") and len(rest) == 2
                                                               and rest[0] == reg and rest[1].startswith("#"))
                if re.search(r"\b%s\b" % reg, srcs) and not copy:
                    for o in offs:
                        other.setdefault(f"+{o:#x} used by {mn} {ops}", x)
        new = {k: set(v) for k, v in st.items()}
        if base.startswith("ldr") and len(opl) == 2 and opl[1] in pool:
            if not cond:
                new.pop(dst, None)
            if want(opl[1], pool[opl[1]]):
                new.setdefault(dst, set()).add(0)
        elif base in ("pop",) or base.startswith("ldm"):
            for r_ in re.findall(r"\b(r\d+|ip|lr|sl|fp|sb)\b", ops.split("{")[-1]):
                if not cond:
                    new.pop(r_, None)
        elif base in ("bl", "blx"):
            for r_ in ("r0", "r1", "r2", "r3"):
                for o in st.get(r_, ()):
                    calls.setdefault(f"+{o:#x} in {r_} at the call to {ops}", x)
            for r_ in CALLER_SAVED:
                new.pop(r_, None)
        elif dst and re.match(r"^(r\d+|ip|lr|sl|fp|sb)$", dst) and base not in NO_DST and base not in ("b", "bx"):
            val = None
            if base == "mov" and len(opl) == 2 and opl[1] in st:
                val = set(st[opl[1]])
            elif base in ("add", "sub") and len(opl) == 3 and opl[1] in st and opl[2].startswith("#"):
                k = imm(opl[2]) if base == "add" else -imm(opl[2])
                val = {o + k for o in st[opl[1]]}
            elif base in ("add", "sub") and len(opl) == 2 and dst in st and opl[1].startswith("#"):
                k = imm(opl[1]) if base == "add" else -imm(opl[1])
                val = {o + k for o in st[dst]}
            if val is not None and len(val) > WALK_LIMIT:
                # a pointer stepped round a loop gains an offset per pass: an array walk, not variables
                other.setdefault(f"pointer walked in a loop ({mn} {ops})", x)
                scan_base.walked = True
                val = None
                new.pop(dst, None)
            if val is not None:
                if cond:
                    new.setdefault(dst, set()).update(val)
                else:
                    new[dst] = val
            elif not cond:
                new.pop(dst, None)
        term = False
        if base == "b":
            merge(labels.get(ops.strip()), new)
            term = not cond
        elif base == "bx" and not cond:
            term = True
        elif (base == "pop" or base.startswith("ldm")) and "pc" in ops and not cond:
            term = True
        elif dst == "pc" and base in ("mov", "add", "ldr") and not cond:
            term = True
        if base == "add" and dst == "pc":
            t = x + 2                      # x+1 is the default entry
            while t < len(ins) and ins[t][0] == "b":
                merge(t, new)
                t += 1
        if not term:
            merge(x + 1, new)
    scan_base.calls = sorted(calls, key=calls.get)   # argument registers still holding it at a call (may be stale)
    return uses, sorted(other, key=other.get)


_ASM: "dict | None" = None


def asm_functions() -> dict:
    """name -> (file stem, mode, lines) for every function in build/asm_ref."""
    global _ASM
    if _ASM is None:
        if not ASM_REF.exists():
            import match
            match.asm_lines("")          # runs dsd dis once
        _ASM = {}
        for f in sorted(ASM_REF.glob("*.s")):
            cur, buf = None, []
            for l in f.read_text().splitlines():
                m = FUNC_RE.match(l)
                if m:
                    cur, buf = (m.group(2), m.group(1)), []
                if cur:
                    buf.append(l)
                    if "_func_end" in l:
                        _ASM.setdefault(cur[0], (f.stem, cur[1], buf))
                        cur = None
    return _ASM


def sym_addr(operand: str) -> "tuple[str, int | None, str]":
    """(symbol, address or None, kind) of a .word operand like data_X or data_X+0x4."""
    from match import load_symbols
    m = re.match(r"^([A-Za-z_]\w*)\s*(?:([+-])\s*(0x[0-9a-f]+|\d+))?$", operand)
    if not m:
        return operand, None, ""
    s = load_symbols().get(m.group(1))
    if s is None:
        return m.group(1), None, ""
    k = int(m.group(3), 0) * (-1 if m.group(2) == "-" else 1) if m.group(3) else 0
    return m.group(1), s.addr + k, s.kind


def base_signals(func: str, operand: str, addr: int, per_func: dict, pools: dict, walkers=()) -> dict:
    """Evidence that a pool word is a section base rather than one object.
    per_func: user -> {offset: mnemonics}; pools: user -> {label: operand};
    walkers: users that step a pointer through it (their offsets are an
    array's, never counted as one function's own variable)."""
    from match import load_symbols
    syms = load_symbols()
    owners = {}
    for f, offs in per_func.items():
        for o in offs:
            owners.setdefault(o, set()).add(f)
            if f in walkers:
                owners[o].add("(walked)")
    single = {o: next(iter(fs)) for o, fs in owners.items() if len(fs) == 1}
    reach = max(owners) if owners else 0
    # `&var` words: other pool words of the users that point inside the reached range, or a
    # second word for the base address itself (pool entries key on Object + addend)
    interior, twice = set(), set()
    for f, pool in pools.items():
        n = 0
        for _label, op in pool.items():
            _s, a, _k = sym_addr(op)
            if a is None:
                continue
            if a == addr:
                n += 1
            elif addr < a <= addr + reach and op != operand:
                interior.add(op)
        if n > 1:
            twice.add(f)
    addr_of = {f: syms[f].addr for f in per_func if f in syms}
    return dict(users=len(per_func), reach=reach, walkers=sorted(walkers), single=single, owners=owners, interior=sorted(interior),
                twice=sorted(twice), single_owners=len(set(single.values())), run=static_run(owners, addr_of),
                span=(min(addr_of.values()), max(addr_of.values())) if addr_of else None)


def static_run(owners: dict, addr_of: dict) -> list:
    """The best stretch of neighbouring reached offsets that each belong
    to one function, the owners in function address order: the shape of
    function-scope statics, which a unit allocates as it generates each
    function. Returns [(offset, function)]; best = most owners, then longest."""
    best, run = [], []
    for o in sorted(owners):
        fs = owners[o]
        f = next(iter(fs)) if len(fs) == 1 else None
        if f is not None and (not run or addr_of.get(run[-1][1], 0) <= addr_of.get(f, 0)):
            run.append((o, f))
            continue
        if (len({x[1] for x in run}), len(run)) > (len({x[1] for x in best}), len(best)):
            best = run
        run = [(o, f)] if f is not None else []
    if (len({x[1] for x in run}), len(run)) > (len({x[1] for x in best}), len(best)):
        best = run
    return best


def looks_like_section_base(sig: dict) -> "tuple[bool, list]":
    """A translation unit's .data/.bss base rather than one object: at
    least three functions use the word and either (a) three or more
    neighbouring offsets belong to one function each, to two or more
    functions in address order (function-scope statics), or (b) a user
    holds the base address twice in its pool (a second Object at the same
    address, `&var`) and two or more functions own an offset alone."""
    why = []
    run = sig["run"]
    owners = []
    for _o, f in run:
        if f not in owners:
            owners.append(f)
    statics = len(run) >= 3 and len(owners) >= 2
    if statics:
        why.append(f"+{run[0][0]:#x}..+{run[-1][0]:#x}: {len(run)} neighbouring offsets each used by one function, the "
                   f"owners in function address order ({', '.join(owners[:4])}{', ...' if len(owners) > 4 else ''}): "
                   "function-scope statics")
    if sig["twice"]:
        why.append(f"the base address is in the pool twice in {', '.join(sig['twice'][:3])} (a second Object at the "
                   "same address: `&var`)")
    if sig["interior"]:
        why.append(f"users also hold pool words for addresses inside the reached range: {', '.join(sig['interior'][:4])}")
    flag = sig["users"] >= 3 and (statics or (bool(sig["twice"]) and sig["single_owners"] >= 2))
    return flag, why


def bases(func: str) -> int:
    from match import load_symbols
    fns = asm_functions()
    if func not in fns:
        sys.exit(f"alias: {func} not found in {ASM_REF.relative_to(ROOT)}")
    _stem, mode, lines = fns[func]
    if mode != "arm":
        sys.exit(f"alias: {func} is Thumb; bases scans ARM functions only")
    _ins, labels, pool = parse_function(lines)
    data = []
    for label, op in pool.items():
        name, addr, kind = sym_addr(op)
        if addr is not None and kind not in ("function", "label"):
            data.append((label, op, name, addr, kind))
    print(f"{func}: {len(pool)} literal-pool words, {len(data)} data words")
    if not data:
        return 0
    syms = load_symbols()
    flagged = 0
    index = {}
    for f, (_s, m, ls) in fns.items():
        for l in ls:
            mm = WORD_RE.match(l.strip())
            if mm:
                index.setdefault(mm.group(2), set()).add(f)
    for label, op, name, addr, kind in data:
        mine, also = scan_base(lines, lambda lb, o, label=label: lb == label)
        at_calls = scan_base.calls
        users = sorted(index.get(op, {func}), key=lambda f: syms[f].addr if f in syms else 0)
        per_func, pools, thumb, walkers = {}, {}, 0, set()
        for f in users:
            _s, m, ls = fns[f]
            if m != "arm":
                thumb += 1
                continue
            per_func[f] = scan_base(ls, lambda lb, o, op=op: o == op)[0]
            if scan_base.walked:
                walkers.add(f)
            pools[f] = parse_function(ls)[2]
        sig = base_signals(func, op, addr, per_func, pools, walkers)
        flag, reasons = looks_like_section_base(sig)
        # a second pool word for the same address that FUNC only passes on is `&var`, not the base
        second = not mine and sum(1 for o in pool.values() if o == op) > 1
        flagged += flag and not second
        others = [f for f in users if f != func]
        print(f"\n{label[3:]} {op} ({kind} {addr:#010x})" + ("   second word for a SECTION BASE's address: `&var` of the "
              "variable at +0, not the base" if flag and second else "   SECTION BASE (likely)" if flag else ""))
        if mine:
            print("  " + func + " reaches: " + " ".join(f"+{o:#x}({','.join(sorted(m))})" for o, m in sorted(mine.items())))
        else:
            print(f"  {func} reaches no constant offset through this word")
        if also:
            print("  also: " + "; ".join(also[:5]) + (f"; ... {len(also) - 5} more" if len(also) > 5 else ""))
        if at_calls:
            print("  still in an argument register (may be stale): " + "; ".join(at_calls[:3])
                  + (f"; ... {len(at_calls) - 3} more" if len(at_calls) > 3 else ""))
        span = ""
        if sig["span"] and others:
            span = f", users span {sig['span'][0]:#010x}..{sig['span'][1]:#010x}"
        print(f"  shared with {len(others)} other function(s){span}" + (f" ({thumb} Thumb, not scanned)" if thumb else ""))
        if others and len(others) <= 6:
            print("    " + " ".join(others))
        only = sorted(o for o, f in sig["single"].items() if f == func and o in mine)
        if others:
            print("  offsets only " + func + " uses: " + (" ".join(f"+{o:#x}" for o in only) if only else "none"))
        print(f"  signals: {sig['users']} ARM users, offsets up to +{sig['reach']:#x}, {len(sig['owners'])} distinct, "
              f"{len(sig['single'])} used by one function each ({sig['single_owners']} owners)"
              + (f", {len(sig['walkers'])} user(s) walk a pointer through it" if sig["walkers"] else ""))
        for r in reasons:
            print(f"    {r}")
        if flag and not second:
            print("  => looks like the original translation unit's section base: accesses keep per-variable aliases, a "
                  "reused base register is worst-case, the offsets only one function uses are its function-scope statics")
    if not flagged:
        print("\nno word of this pool looks like a section base")
    return 0


def main(argv: list) -> int:
    if len(argv) < 2 or argv[1] in ("-h", "--help"):
        print(__doc__)
        return 0 if len(argv) > 1 else 2
    cmd, args = argv[1], argv[2:]
    if cmd == "build":
        build()
        return 0
    if cmd == "bases" and len(args) == 1:
        return bases(args[0])
    if cmd == "edges" and args:
        lo, hi = 0, 1 << 30
        if "--at" in args:
            i = args.index("--at")
            if i + 1 >= len(args):
                sys.exit("alias: --at needs 0xLO-0xHI")
            a, _, b = args[i + 1].partition("-")
            lo, hi = int(a, 16), int(b or a, 16)
            del args[i:i + 2]
        if len(args) > 2:
            sys.exit(__doc__)
        return edges(args[0], Path(args[1]) if len(args) > 1 else None, lo, hi)
    if cmd == "why" and len(args) in (3, 4):
        return why(args[0], Path(args[1]) if len(args) == 4 else None, int(args[-2], 16), int(args[-1], 16))
    sys.exit(__doc__)


if __name__ == "__main__":
    sys.exit(main(sys.argv))
