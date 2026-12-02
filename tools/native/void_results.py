"""What a function its C defines as void leaves in r0 when it returns, for
the callers that read it (abi_evidence.py `void-result` sites): from the
ROM's asm (`tools/match.py asm`), at every return (pop/ldmia with pc,
bx lr), the last instruction before it that writes r0.

    python3 tools/native/void_results.py [-j N]

Writes build/native/void_results.tsv: function, class, detail. Classes:
  tail       every return (conditional ones too) follows `bl X` through
             instructions that cannot write r0 (stores without r0
             write-back, compares, other registers' loads and arithmetic, a
             conditional branch not taken) with no
             label between, or is a tail jump `b X`: r0 is X's result
  unknown    a return where r0 was last written by the function's own code,
             or returns that disagree
"""
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CACHE = ROOT / "build" / "native" / "abi" / "asm"
COND = r"(?:eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?"
RET = re.compile(r"^(?:pop" + COND + r"|ldm\w*)\s.*\bpc\b|^bx" + COND + r"\s+lr\b")
TAIL_B = re.compile(r"^b" + COND + r"\s+([A-Za-z_]\w*)$")  # a tail jump to a function
BL = re.compile(r"^bl\s+([A-Za-z_]\w*)$")
# on the way back from the call to the return, only these leave r0 alone
ALLOWED = re.compile(r"^(?:add|sub)" + COND + r"\s+sp\b|^(?:pop" + COND + r"|ldm\w*)\s[^\n]*$"
                     r"|^(?:cmp|cmn|tst|teq)" + COND + r"\s"  # flags only
                     r"|^b(?:eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)\s")  # a branch not taken


def asm(func):
    path = CACHE / (func + ".s")
    if not path.exists():
        r = subprocess.run([sys.executable, "tools/match.py", "asm", func], cwd=ROOT, capture_output=True, text=True)
        path.write_text(r.stdout)
    return [l.split(";")[0].strip() for l in path.read_text().splitlines()]


LITERAL = re.compile(r"^(\.L\w+):\s*\.word\s+([A-Za-z_]\w*)")
LDR_IP = re.compile(r"^ldr\s+ip,\s*(\.L\w+)$")


def tail_jumps(func):
    """[(index, target)] of the function's tail jumps: `b X` to a function,
    or `ldr ip, =X` then `bx ip` (mwcc's far tail call); with the
    instruction lines (labels kept, literals and directives dropped)."""
    raw = asm(func)
    literals = dict(m.groups() for m in map(LITERAL.match, raw) if m)
    lines = [l for l in raw if l and not l.startswith(("arm_func", "thumb_func"))
             and not LITERAL.match(l) and not (l.startswith(".") and not l.endswith(":"))]
    out = []
    for i, l in enumerate(lines):
        t = TAIL_B.match(l)
        if t and not t.group(1).startswith("L"):
            out.append((i, t.group(1)))
        elif re.match(r"^bx\s+ip$", l):
            for j in range(i - 1, -1, -1):
                m = LDR_IP.match(lines[j])
                if m and m.group(1) in literals:
                    out.append((i, literals[m.group(1)]))
                    break
                if lines[j].endswith(":") or re.match(r"^\w+\s+ip\b", lines[j]):
                    break
    return out, lines


def writes_r0(l):
    """Whether an instruction may write r0 (conditionally included)."""
    if re.match(r"^(?:str|stm|push|cmp|cmn|tst|teq)", l):
        return bool(re.search(r"\[r0[^\]]*\]!|\[r0\],|^stm\w*\s+r0!", l))
    if re.match(r"^(?:pop|ldm)", l):
        return bool(re.search(r"\{[^}]*\br0\b", l) or re.search(r"^ldm\w*\s+r0!", l))
    if re.match(r"^b(?:eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)\s", l):
        return False  # a branch not taken
    return bool(re.match(r"^\w+\s+r0\b", l))


def classify(func):
    """`tail X` only when every return (conditional ones too) is reached
    from `bl X` through allowlisted instructions with no label between, or
    is a tail jump `b X`."""
    lines = [l for l in asm(func) if l and not l.startswith(("arm_func", "thumb_func", ".word", ".byte", ".hword"))
             and not (l.startswith(".") and not l.endswith(":"))]
    tails = set()
    jumps, _ = tail_jumps(func)
    tails.update(t for _, t in jumps)
    for i, l in enumerate(lines):
        t = TAIL_B.match(l)
        if (t and not t.group(1).startswith("L")) or re.match(r"^bx\s+ip$", l):
            continue
        if not RET.match(l):
            continue
        j, found = i - 1, None
        while j >= 0:
            prev = lines[j]
            m = BL.match(prev)
            if m:
                found = m.group(1)
                break
            if prev.endswith(":") or RET.match(prev) or writes_r0(prev) or TAIL_B.match(prev) or \
                    re.match(r"^(?:b|bx|blx)\s", prev):
                break
            j -= 1
        tails.add(found)
    if tails and None not in tails:
        return func, "tail", " ".join(sorted(tails))  # every path ends in one of these calls
    return func, "unknown", " ".join(sorted(t or "own-code" for t in tails))


def main():
    CACHE.mkdir(parents=True, exist_ok=True)
    funcs = (ROOT / "build" / "native" / "abi" / "void_callees.txt").read_text().split()
    voids = set((ROOT / "build" / "native" / "gen" / "references_void_definitions.txt").read_text().split())
    # a tail's own callees defined void need classifying too (transitively)
    done, queue, rows = set(), list(funcs), []
    while queue:
        batch = [f for f in dict.fromkeys(queue) if f not in done]
        queue = []
        with ThreadPoolExecutor(2) as ex:
            got = list(ex.map(classify, batch))
        done.update(batch)
        rows += got
        for _, cls, detail in got:
            if cls == "tail":
                queue += [t for t in detail.split() if t in voids and t not in done]
    status = {r[0]: r for r in rows}
    changed = True
    while changed:  # a tail through a void callee that is not a tail itself is unknown
        changed = False
        for f, (name, cls, detail) in list(status.items()):
            if cls == "tail" and any(t in voids and status.get(t, (0, "unknown"))[1] != "tail" for t in detail.split()):
                status[f] = (name, "unknown", detail + " (through a void callee)")
                changed = True
    rows = list(status.values())
    (ROOT / "build" / "native" / "void_results.tsv").write_text("".join("\t".join(r) + "\n" for r in rows))
    n = sum(1 for r in rows if r[1] == "tail")
    print("%d void callees: %d tail, %d unknown" % (len(rows), n, len(rows) - n))
    return 0


if __name__ == "__main__":
    sys.exit(main())
