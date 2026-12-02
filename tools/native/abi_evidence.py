"""ROM evidence for the call sites where the C leaves a register implicit
(build/native/gen/references_abi_sites.txt, written by prepare.py): for each
site, what the DS had in the registers the C does not pass, from
`tools/match.py args CALLER` (cached in build/native/abi/CALLER.txt).

    python3 tools/native/abi_evidence.py [-j N] [--refresh]

Writes build/native/abi_evidence.tsv: caller, callee, ordinal, problem,
class, detail. Classes for a missing argument register rN:
  entry      rN still holds the caller's own incoming rN (its parameter N,
             if the caller's C declares one)
  prev-r0    r0 is the previous call's result (rN = r0 only)
  clobbered  rN was last written by the previous call (scratch: undefined)
  const      rN was set by `mov/mvn rN, #V` before the call with no label
             between (a constant the C stores elsewhere and does not pass)
  flow       regflow.py proved every missing register on every path
             (detail: rN:entry=K | const=V | prev | global=SYM+OFF)
  unknown    set by the caller's own code the C does not show; or the ROM
             call could not be matched to the site (its ROM and C call counts
             differ, or the caller's sites for this callee disagree); or, for
             r0, a label sits between the previous call and this one
For `result-of-void` sites the class is `void-result` (what the callee
leaves in r0 has to be read from the callee's asm). match.py's own output
says it is a heuristic over registers; this table is evidence to review, not
a proof, and the port emits repairs only from the reviewed table
(tools/native/abi_repairs.tsv).
"""
import argparse
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SITES = ROOT / "build" / "native" / "gen" / "references_abi_sites.txt"
CACHE = ROOT / "build" / "native" / "abi"
OUT = ROOT / "build" / "native" / "abi_evidence.tsv"
C_COUNTS = {}
ADDR = {}  # function -> DS address: overlays share addresses (Setup_SequenceStep is
           # Setup_StepPostInitialEventScene where that overlay is loaded)


def same(a, b):
    return a == b or (a in ADDR and ADDR.get(a) == ADDR.get(b))
LINE = re.compile(r"^\s{2}(\S+)\s+sets (\S+)\s+entry (\S+)\s+after (\S+)\s+callee")


def regs(field):
    return set() if field == "-" else set(field.split(","))


def evidence(caller, refresh):
    path = CACHE / (caller + ".txt")
    if refresh or not path.exists():
        r = subprocess.run([sys.executable, "tools/match.py", "args", caller], cwd=ROOT,
                           capture_output=True, text=True)
        path.write_text(r.stdout + r.stderr)
    calls = []
    for line in path.read_text().splitlines():
        m = LINE.match(line)
        if m:
            calls.append((m.group(1), regs(m.group(2)), regs(m.group(3)), regs(m.group(4))))
    return caller, calls


def rom_calls(caller, callee):
    """The caller's ROM calls to callee in order, each with whether a label
    sits between it and the previous call (another path into it)."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from void_results import BL, TAIL_B, asm

    out, label = [], False
    for l in asm(caller):
        if l.endswith(":"):
            label = True
            continue
        m = BL.match(l) or TAIL_B.match(l)
        if m:
            if same(m.group(1), callee):
                out.append(label)
            label = False if BL.match(l) else label
    return out


def pass_through(caller, callee, n, m):
    """A call match.py does not list: a tail jump to callee (`b callee`, or
    `ldr ip, =callee; bx ip`) in straight-line code. A missing register no
    instruction before the jump writes still holds the caller's own."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from void_results import tail_jumps

    jumps, lines = tail_jumps(caller)
    hits = [i for i, t in jumps if same(t, callee)]
    if len(hits) != 1 or ordinal_mismatch(caller, callee, 1):
        return "unknown", "call not found in the ROM order"
    before = lines[: hits[0]]
    if any(l.endswith(":") for l in before[1:]):
        return "unknown", "tail jump after a label"
    classes = []
    for i in range(n, min(m, 4)):
        writes = any(re.match(r"^(?!str|cmp|cmn|tst|teq|push|stm)\w+\s+r%d\b" % i, l) or
                     re.match(r"^(?:pop|ldm\w*)\s.*\{[^}]*\br%d\b" % i, l) for l in before)
        classes.append("unknown" if writes else "entry")
    if m > 4:
        classes.append("stack")
    kinds = sorted(set(c.split("=")[0] for c in classes))
    return (kinds[0] if len(kinds) == 1 else "mixed"), " ".join(
        "r%d:%s" % (n + i, c) for i, c in enumerate(classes))


def ordinal_mismatch(caller, callee, count):
    return C_COUNTS.get((caller, callee)) != count


IMM = re.compile(r"^(mov|mvn)\s+r(\d+),\s*#(-?0x[0-9a-fA-F]+|-?\d+)$")


LDR_LIT = re.compile(r"^ldr\s+r(\d+),\s*(\.L\w+)$")
LDR_MEM = re.compile(r"^ldr\s+r(\d+),\s*\[r(\d+)(?:,\s*#(-?0x[0-9a-fA-F]+|-?\d+))?\]$")


def global_word(lines, at, reg, literals):
    """`global=SYM+OFF` when rN was loaded by `ldr rN, [rM, #OFF]` with rM
    from the literal `.word SYM`, and nothing between that load and the call
    stores, calls or meets a label (the word is the same at the call)."""
    for j in range(at - 1, -1, -1):
        w = lines[j]
        if w.endswith(":") or BL_ANY.match(w) or w.startswith(("str", "stm", "push")):
            return None
        mm = LDR_MEM.match(w)
        if mm and int(mm.group(1)) == reg:
            base, off = int(mm.group(2)), int(mm.group(3) or "0", 0)
            for k in range(j - 1, -1, -1):
                b = lines[k]
                if b.endswith(":") or BL_ANY.match(b):
                    return None
                lm = LDR_LIT.match(b)
                if lm and int(lm.group(1)) == base:
                    sym = literals.get(lm.group(2))
                    return "global=%s+%d" % (sym, off) if sym else None
                if re.match(r"^\w+\s+r%d\b" % base, b):
                    return None
            return None
        if re.match(r"^(?!str|cmp|cmn|tst|teq|push|stm)\w+\s+r%d\b" % reg, w):
            return None
    return None


BL_ANY = re.compile(r"^blx?\s")
BL_ANY_NAME = re.compile(r"^(?:bl|b(?:eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)?)\s+([A-Za-z_]\w*)$")


COND_SUFFIX = re.compile(r"^[a-z]+?(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)\s")


def deref_of_entry(lines, at, reg):
    """`deref=K+OFF`: rN = [rB, #OFF] where rB = the caller's incoming rK
    (`mov rB, rK`, rK unwritten before), then optionally `cmp rN, #0` and an
    early exit (conditional instructions on one condition, one of them a
    return), then the call; nothing else between."""
    j = at - 1
    conds = set()
    has_return = False
    while j >= 0:
        m = COND_SUFFIX.match(lines[j])
        if not m or lines[j].startswith(("bl ", "blx ")):
            break
        conds.add(m.group(1))
        has_return |= bool(re.match(r"^(?:pop|ldm|bx)", lines[j]))
        j -= 1
    if conds and (len(conds) != 1 or not has_return):
        return None
    if j >= 0 and re.match(r"^cmp\s+r%d,\s*#0(?:x0)?$" % reg, lines[j]):
        j -= 1
    mm = LDR_MEM.match(lines[j]) if j >= 0 else None
    if not mm or int(mm.group(1)) != reg:
        return None
    base, off = int(mm.group(2)), int(mm.group(3) or "0", 0)
    for k in range(j - 1, -1, -1):
        b = lines[k]
        if b.endswith(":") or BL_ANY.match(b):
            return None
        mv = re.match(r"^mov\s+r%d,\s*r(\d)$" % base, b)
        if mv:
            src = int(mv.group(1))
            if src < 4 and not any(re.match(r"^(?!str|cmp|cmn|tst|teq|push|stm)\w+\s+r%d\b" % src, x)
                                   for x in lines[:k]):
                return "deref=%d+%d" % (src, off)
            return None
        if re.match(r"^\w+\s+r%d\b" % base, b):
            return None
    return None


def constant(caller, callee, ordinal, reg):
    """`const=V` when the register's last writer before the ordinal-th call
    to callee is `mov rN, #V` (or mvn) with no label between; else unknown."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from void_results import BL, asm

    from void_results import LITERAL
    raw = asm(caller)
    literals = dict(m.groups() for m in map(LITERAL.match, raw) if m)
    lines = [l for l in raw if l and not l.startswith((".word", "arm_func", "thumb_func")) and not LITERAL.match(l)]
    seen = 0
    for idx, l in enumerate(lines):
        m = BL.match(l)
        if not (m and same(m.group(1), callee)):
            continue
        seen += 1
        if seen != ordinal:
            continue
        g = global_word(lines, idx, reg, literals)
        if g:
            return g
        d = deref_of_entry(lines, idx, reg)
        if d:
            return d
        # `if (E == 0) { ...; goto out; } callee();`: the call's label is the
        # target of a b(eq|ne) right after `cmp rN, #0` and rN's load, and the
        # code between falls into an unconditional branch (only the jump arrives)
        if idx >= 1 and lines[idx - 1].endswith(":"):
            lab = lines[idx - 1][:-1]
            for j in range(idx - 2, 1, -1):
                if re.match(r"^b(?:eq|ne)\s+%s$" % re.escape(lab), lines[j]):
                    between = lines[j + 1:idx - 1]
                    if (between and re.match(r"^b\s", between[-1]) and not any(l.endswith(":") for l in between)
                            and re.match(r"^cmp\s+r%d,\s*#0(?:x0)?$" % reg, lines[j - 1])
                            and re.match(r"^(?!str|cmp|cmn|tst|teq|push|stm|b)\w+\s+r%d\b" % reg, lines[j - 2])):
                        return "cond"
                    break
        # `if (E) callee();`: rN = E, `cmp rN, #0`, a conditional branch
        # past the call, then the call: rN is the tested value
        if idx >= 3 and re.match(r"^b(?:eq|ne)\s", lines[idx - 1]) and \
                re.match(r"^cmp\s+r%d,\s*#0(?:x0)?$" % reg, lines[idx - 2]) and \
                re.match(r"^(?!str|cmp|cmn|tst|teq|push|stm|b)\w+\s+r%d\b" % reg, lines[idx - 3]):
            return "cond"
        for j in range(idx - 1, -1, -1):
            w = lines[j]
            if w.endswith(":") or BL.match(w):
                return "unknown"
            mm = IMM.match(w)
            if mm and int(mm.group(2)) == reg:
                v = int(mm.group(3), 0)
                v = (~v & 0xffffffff) if mm.group(1) == "mvn" else v & 0xffffffff
                return "const=%d" % v
            if re.match(r"^(?!str|cmp|cmn|tst|teq|push|stm)\w+\s+r%d\b" % reg, w) or \
                    re.match(r"^(?:pop|ldm\w*)\s.*\{[^}]*\br%d\b" % reg, w):
                return "unknown"
        return "unknown"
    return "unknown"


def flow(caller, callee, ordinal, n, m):
    """regflow.py's proof for the missing registers, or None."""
    from regflow import parse, provenance
    lines, literals = parse(caller)
    count = 0
    for i, l in enumerate(lines):
        mm = BL_ANY_NAME.match(l)
        if mm and same(mm.group(1), callee):
            count += 1
        elif re.match(r"^bx\s+ip$", l):
            for j in range(i - 1, -1, -1):
                lm = re.match(r"^ldr\s+ip,\s*(\.L\w+)$", lines[j])
                if lm:
                    count += same(literals.get(lm.group(1)), callee)
                    break
                if lines[j].endswith(":") or re.match(r"^\w+\s+ip\b", lines[j]):
                    break
    if C_COUNTS.get((caller, callee)) != count:
        return None
    try:
        st = provenance(caller, callee, ordinal, same)
    except Exception:  # noqa: BLE001 - an asm shape it does not parse: fall back
        return None
    if not st:
        return None
    items = []
    for i in range(n, min(m, 4)):
        v = st.get(i, ("unknown",))
        if v[0] == "entry":
            items.append("entry=%d" % v[1])
        elif v[0] == "const":
            items.append("const=%d" % v[1])
        elif v[0] == "call" and i == 0:
            items.append("prev")
        elif v[0] == "global" and v[1]:
            items.append("global=%s+%d" % (v[1], v[2]))
        elif v[0] == "deref":
            items.append("deref=%d+%d" % (v[1], v[2]))
        else:
            # proved to differ between paths (or set by the caller's own
            # code): the linear checks must not override it
            return "unknown", "r%d:%s (regflow)" % (i, v[0])
    if m > 4:
        return None
    return "flow", " ".join("r%d:%s" % (n + k, it) for k, it in enumerate(items))


def deref_of_entry_for(caller, callee, ordinal, n, m):
    """The dedicated deref/cond checks for one missing register (r0 cases)."""
    if m - n != 1:
        return None
    cls = constant(caller, callee, ordinal, n)
    if cls.startswith(("deref", "cond")):
        return cls.split("=")[0], "r%d:%s" % (n, cls)
    return None


def classify(site, calls):
    caller, callee, ordinal, problem = site
    if problem == "result-of-void":
        return "void-result", ""
    n, m = (int(x) for x in problem.split()[1].split("/"))
    proved = flow(caller, callee, ordinal, n, m)
    if proved and (proved[0] == "flow" or not any(x in proved[1] for x in ("deref", "cond"))):
        if proved[0] == "flow":
            return proved
        # regflow does not model these two: an early-exit load and an if's
        # tested value; the dedicated checks may still prove them
        for reg_class in (deref_of_entry_for(caller, callee, ordinal, n, m),):
            if reg_class:
                return reg_class
        return proved
    seen = [c for c in calls if same(c[0], callee)]
    if len(seen) < ordinal:
        return pass_through(caller, callee, n, m)
    _, sets, entry, after = seen[ordinal - 1]
    labels = rom_calls(caller, callee)
    if C_COUNTS.get((caller, callee)) != len(labels):
        return "unknown", "ROM has %d calls, the C %s" % (len(labels), C_COUNTS.get((caller, callee)))
    classes = []
    for i in range(n, min(m, 4)):
        r = "r%d" % i
        if r in sets:
            classes.append(constant(caller, callee, ordinal, i))  # set by code the C does not show
        elif r in entry:
            classes.append("entry")
        elif r in after:
            classes.append(("prev-r0" if not labels[ordinal - 1] else "unknown") if i == 0 else "clobbered")
        else:
            classes.append("unknown")
    if m > 4:
        classes.append("stack")
    kinds = sorted(set(c.split("=")[0] for c in classes))
    return (kinds[0] if len(kinds) == 1 else "mixed"), " ".join(
        "r%d:%s" % (n + i, c) for i, c in enumerate(classes))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("-j", type=int, default=2)
    ap.add_argument("--refresh", action="store_true")
    a = ap.parse_args()
    sites = []
    for line in SITES.read_text().splitlines():
        caller, callee, ordinal, problem = line.split("\t")
        sites.append((caller, callee, int(ordinal), problem))
    CACHE.mkdir(parents=True, exist_ok=True)
    callers = sorted({s[0] for s in sites if s[3] != "result-of-void"})
    with ThreadPoolExecutor(a.j) as ex:
        found = dict(ex.map(lambda c: evidence(c, a.refresh), callers))
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from modules import load_modules
    for m in load_modules():
        for sym in m.symbols:
            if sym.kind in ("function", "label"):
                ADDR[sym.name] = sym.addr
    for line in (ROOT / "build" / "native" / "gen" / "references_call_counts.txt").read_text().splitlines():
        a, b, n = line.split("\t")
        C_COUNTS[(a, b)] = int(n)
    classified = {s: classify(s, found.get(s[0], [])) for s in sites}
    # a caller whose sites for one callee disagree: ROM order may not be C order
    by_pair = {}
    for s, (cls, _) in classified.items():
        if s[3] != "result-of-void":
            by_pair.setdefault((s[0], s[1]), set()).add(cls)
    rows, counts = [], {}
    for s in sites:
        cls, detail = classified[s]
        if s[3] != "result-of-void" and len(by_pair[(s[0], s[1])]) > 1:
            cls, detail = "unknown", "sites of this caller and callee disagree (%s)" % ",".join(
                sorted(by_pair[(s[0], s[1])]))
        counts[cls] = counts.get(cls, 0) + 1
        rows.append("\t".join(map(str, s)) + "\t%s\t%s\n" % (cls, detail))
    OUT.write_text("".join(rows))
    print("%d sites: %s" % (len(sites), ", ".join("%s %d" % kv for kv in sorted(counts.items()))))
    return 0


if __name__ == "__main__":
    sys.exit(main())
