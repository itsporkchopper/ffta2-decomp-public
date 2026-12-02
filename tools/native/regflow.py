"""Register provenance at each call of a function, by forward data flow over
its ROM asm (tools/match.py asm, cached by void_results.asm): what r0-r3
hold when the function reaches `bl CALLEE`, on every path. abi_evidence.py
asks it first; a value proven on all paths is a repair, anything else is
left to the linear checks or trapped.

    from regflow import provenance
    provenance(caller, callee, ordinal) -> {0: ("entry", 0), 1: ("const", 5), ...} or None

Values: ("entry", K) the caller's incoming rK; ("const", V); ("call", X)
the result of the call to X just before (r0 only); ("global", SYM, OFF) the
word loaded from SYM+OFF, and ("deref", K, OFF) the word loaded from the
caller's incoming rK + OFF, each with no store or call since; ("unknown",).
Conditional instructions join their effect with the state before them.
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from void_results import BL, LITERAL, asm  # noqa: E402

COND = r"(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)"
UNKNOWN = ("unknown",)
OPS = re.compile(r"^([a-z]+?)" + COND + r"?(s?)\s+(.*)$")


def parse(caller):
    raw = asm(caller)
    literals = dict(m.groups() for m in map(LITERAL.match, raw) if m)
    lines = []
    for l in raw:
        if not l or l.startswith(("arm_func", "thumb_func", ".word", ".byte", ".hword")) or LITERAL.match(l):
            continue
        if l.startswith(".") and not l.endswith(":"):
            continue
        lines.append(l)
    return lines, literals


def regs_of(text):
    return [int(r) for r in re.findall(r"\br(\d+)\b", text)]


def written_too(line):
    """Registers an instruction writes besides its first operand: a written-back
    base ([rN, #i]!, [rN], #i, ldm/stm rN!) and the second register of a long
    multiply or a doubleword load."""
    out = []
    b = re.search(r"\[r(\d+)[^\]]*\]!", line) or re.search(r"\[r(\d+)\],", line) \
        or re.match(r"^(?:ldm|stm)\w*\s+r(\d+)!", line)
    if b:
        out.append(int(b.group(1)))
    d = re.match(r"^(?:[us]mull|[us]mlal)\w*\s+r\d+,\s*r(\d+)", line)
    if d:
        out.append(int(d.group(1)))
    d = re.match(r"^ldr\w*d\w*\s+r(\d+)", line)
    if d:
        out.append(int(d.group(1)) + 1)
    return out


def step(state, line, literals):
    """The state after one unconditional instruction."""
    s = step_first(state, line, literals)
    for r in written_too(line):
        s[r] = UNKNOWN
    return s


def step_first(state, line, literals):
    s = dict(state)
    m = BL.match(line)
    if m or re.match(r"^blx\s", line):
        s[0] = ("call", m.group(1)) if m else UNKNOWN
        for r in (1, 2, 3, 12, 14):
            s[r] = UNKNOWN
        for r in list(s):  # the callee may change any word loaded earlier
            if s[r][0] in ("global", "deref"):
                s[r] = UNKNOWN
        return s
    if re.match(r"^(?:str|stm|push)", line):
        for r in list(s):  # a store may change any word loaded earlier
            if s[r][0] in ("global", "deref"):
                s[r] = UNKNOWN
        return s
    if re.match(r"^(?:cmp|cmn|tst|teq)", line) or re.match(r"^b(?:" + COND[1:-1] + r")?\s", line):
        return s
    if re.match(r"^(?:pop|ldm)", line):
        for r in regs_of(line[line.find("{"):] if "{" in line else line):
            s[r] = UNKNOWN
        return s
    mm = re.match(r"^(mov|mvn)\s+r(\d+),\s*(.+)$", line)
    if mm:
        rd, src = int(mm.group(2)), mm.group(3).strip()
        im = re.fullmatch(r"#(-?0x[0-9a-fA-F]+|-?\d+)", src)
        if im:
            v = int(im.group(1), 0)
            s[rd] = ("const", (~v if mm.group(1) == "mvn" else v) & 0xffffffff)
        elif mm.group(1) == "mov" and re.fullmatch(r"r\d+", src):
            s[rd] = s.get(int(src[1:]), UNKNOWN)
        else:
            s[rd] = UNKNOWN
        return s
    lm = re.match(r"^ldr\s+r(\d+),\s*(\.L\w+)$", line)
    if lm:
        sym = literals.get(lm.group(2))
        s[int(lm.group(1))] = ("addr", sym) if sym else UNKNOWN
        return s
    lm = re.match(r"^ldr\s+r(\d+),\s*\[r(\d+)(?:,\s*#(-?0x[0-9a-fA-F]+|-?\d+))?\]$", line)
    if lm:
        base = s.get(int(lm.group(2)), UNKNOWN)
        off = int(lm.group(3) or "0", 0)
        if base[0] == "addr":
            s[int(lm.group(1))] = ("global", base[1], off)
        elif base[0] == "entry":
            s[int(lm.group(1))] = ("deref", base[1], off)
        else:
            s[int(lm.group(1))] = UNKNOWN
        return s
    w = re.match(r"^[a-z]+\s+r(\d+)\b", line)
    if w:
        s[int(w.group(1))] = UNKNOWN
    return s


def join(a, b):
    if a is None:
        return dict(b)
    return {r: (a.get(r) if a.get(r) == b.get(r) else UNKNOWN) for r in set(a) | set(b)}


def exits_on(lines, i, cond):
    """Whether a conditional return (or branch to a function) on `cond`
    follows line i before any label, compare or other flag change: then an
    instruction on `cond` at i runs only on the path that leaves."""
    for l in lines[i + 1:]:
        if l.endswith(":") or re.match(r"^(?:cmp|cmn|tst|teq)|^\w+s\s", l):
            return False
        m = OPS.match(l)
        if not (m and m.group(2) == cond):
            return False
        if re.match(r"^(?:pop|ldm)\w*\s.*\bpc\b|^bx\w*\s+lr\b", l):
            return True
    return False


def provenance(caller, callee, ordinal, same=lambda a, b: a == b):
    lines, literals = parse(caller)
    labels = {l[:-1]: i for i, l in enumerate(lines) if l.endswith(":")}
    entry = {r: ("entry", r) for r in range(4)}
    states = [None] * (len(lines) + 1)
    states[0] = entry
    work = [0]
    from void_results import TAIL_B
    calls = []
    for i, l in enumerate(lines):
        m = BL.match(l) or TAIL_B.match(l)
        if m and same(m.group(1), callee):
            calls.append(i)
        elif re.match(r"^bx\s+ip$", l):  # ldr ip, =X; bx ip: a far tail call to X
            for j in range(i - 1, -1, -1):
                lm = re.match(r"^ldr\s+ip,\s*(\.L\w+)$", lines[j])
                if lm:
                    if same(literals.get(lm.group(1)), callee):
                        calls.append(i)
                    break
                if lines[j].endswith(":") or re.match(r"^\w+\s+ip\b", lines[j]):
                    break
    if len(calls) < ordinal:
        return None
    target = calls[ordinal - 1]
    guard = 0
    while work and guard < 100000:
        guard += 1
        i = work.pop()
        if i >= len(lines) or states[i] is None:
            continue
        line, s = lines[i], states[i]
        succs = []
        if line.endswith(":"):
            out = s
            succs = [i + 1]
        else:
            op = OPS.match(line)
            conditional = bool(op and op.group(2)) and not line.startswith(("bl ", "blx "))
            out = step(s, line, literals)
            if conditional and exits_on(lines, i, op.group(2)):
                out = s  # only on the path that leaves: the fall-through never ran it
            elif conditional:
                out = join(out, s)
            is_ret = bool(re.match(r"^(?:pop|ldm)\w*\s.*\bpc\b|^bx\w*\s+lr\b|^bx\w*\s+ip\b", line))
            br = re.match(r"^b(?:" + COND[1:-1] + r")?\s+(\S+)$", line)
            if re.match(r"^add\w*\s+pc,\s*pc,", line):
                # a jump table: each `b` right after it is a case (the first, the
                # out-of-range default); the fall-through runs when the guard fails
                k = i + 1
                while k < len(lines) and (re.match(r"^b\s", lines[k]) or lines[k].endswith(":")):
                    succs.append(k)
                    k += 1
                if conditional:
                    succs.append(i + 1)
            elif br:
                tgt = labels.get(br.group(1))
                if tgt is not None:
                    succs.append(tgt)
                if conditional:
                    succs.append(i + 1)  # not taken
                # an unconditional `b` to a function is a tail call: the path ends
            elif is_ret or re.match(r"^bx\w*\s", line):
                if conditional:
                    succs.append(i + 1)
            else:
                succs.append(i + 1)
        for nx in succs:
            if nx is None or nx > len(lines):
                continue
            new = join(states[nx], out)
            if new != states[nx]:
                states[nx] = new
                work.append(nx)
    return states[target]
