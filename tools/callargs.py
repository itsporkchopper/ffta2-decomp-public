"""Call-argument report for `match.py args FUNC [SRC]` (heuristic).

For each call in FUNC's reference asm it prints:
  sets     r0-r3 written since the previous call, label or function entry
  entry    r0-r3 not written since function entry (FUNC's own params passed on)
  after    r0-r3 not written since the previous call (r0 = that call's result)
  callee   r0-r3 the callee reads before writing them on some path, plus
           stack params it loads from above its own frame
  draft    argument counts at this callee's calls in the draft
  protos   parameter counts of this callee's prototypes across src/ (with
           file counts; conflicting counts mean some extern is wrong)
Rows marked `<<` have callee reads outside what the draft passes.
"""
from __future__ import annotations
import re
from pathlib import Path

from match import ROOT, asm_lines, load_symbols, source_path

ALIAS = {"sb": "r9", "sl": "r10", "fp": "r11", "ip": "r12"}
ARGREGS = ("r0", "r1", "r2", "r3")
CONDS = ("eq", "ne", "cs", "hs", "cc", "lo", "mi", "pl", "vs", "vc",
         "hi", "ls", "ge", "lt", "gt", "le", "al")
NO_DST = {"str", "strb", "strh", "strd", "stm", "stmia", "stmib", "stmda", "stmdb",
          "push", "cmp", "cmn", "tst", "teq", "b", "bx", "blx", "bl", "nop"}
TWO_DST = {"smull", "umull", "smlal", "umlal"}
REG_RE = re.compile(r"\b(r1[0-5]|r[0-9]|sb|sl|fp|ip|sp|lr|pc)\b")


def _direct_call(base: str, text: str) -> bool:
    """bl NAME, or blx NAME (an ARM->Thumb call); not blx REG (indirect)."""
    return base == "bl" or (base == "blx" and not REG_RE.fullmatch(text.split()[-1]))


def _regs(text: str) -> list[str]:
    return [ALIAS.get(r, r) for r in REG_RE.findall(text)]


def _split_cond(mn: str) -> tuple[str, bool]:
    """Return (base mnemonic, is_conditional)."""
    if mn.startswith("bl") and mn[2:] in CONDS + ("",) and mn not in ("bls", "blt", "ble", "blo"):
        return "bl", mn[2:] not in ("", "al")
    if mn.startswith("bx") and mn[2:] in CONDS + ("",):
        return "bx", mn[2:] not in ("", "al")
    if mn.startswith("b") and mn[1:] in CONDS:
        return "b", mn[1:] != "al"
    # Block transfers: ldm/stm + addressing mode (ia/ib/da/db/fd/ed/fa/ea), with the
    # condition before (ldmeqib) or after (ldmibeq) the mode. Checked before the
    # generic loop, which would read "ldmib" as "ld" + "mi" + "b".
    m = re.fullmatch(r"(ldm|stm)(ia|ib|da|db|fd|ed|fa|ea)?(" + "|".join(CONDS) + r")?(ia|ib|da|db|fd|ed|fa|ea)?", mn)
    if m and not (m.group(2) and m.group(4)):
        return m.group(1) + (m.group(2) or m.group(4) or ""), (m.group(3) or "al") != "al"
    for c in CONDS:
        # condition code sits before an optional size/flag suffix (ldrneb, movnes) or at the end
        for suf in ("", "s", "b", "h", "sb", "sh"):
            if suf and mn.endswith(c + suf) and len(mn) > len(c + suf):
                return mn[:-len(c + suf)] + suf, c != "al"
            if not suf and mn.endswith(c) and len(mn) > len(c):
                base = mn[:-len(c)]
                if base in ("mov", "mvn", "add", "sub", "rsb", "and", "orr", "eor", "bic", "ldr", "str",
                            "ldrb", "ldrh", "ldrsb", "ldrsh", "strb", "strh", "cmp", "cmn", "tst", "teq",
                            "mul", "mla", "lsl", "lsr", "asr", "ror", "ldm", "stm", "pop", "push",
                            "movs", "adds", "subs", "ands", "orrs", "smull", "umull", "smlal", "umlal",
                            "smulbb", "smlabb", "clz", "rsbs", "mvns", "bics", "eors", "lsls", "lsrs",
                            "asrs"):
                    return base, c != "al"
    return mn, False


def _cond_code(mn: str, base: str) -> str:
    """The condition code of mnemonic mn (whose base _split_cond gave), or ""."""
    for c in CONDS[:-1]:
        for k in range(len(mn) - len(c) + 1):
            if mn[k:k + len(c)] == c and mn[:k] + mn[k + len(c):] == base:
                return c
    return ""


# Inverse conditions, for following both sides of a flag test once.
INVERSE = {"eq": "ne", "ne": "eq", "cs": "cc", "cc": "cs", "mi": "pl", "pl": "mi",
           "vs": "vc", "vc": "vs", "hi": "ls", "ls": "hi", "ge": "lt", "lt": "ge",
           "gt": "le", "le": "gt"}
SAME = {"hs": "cs", "lo": "cc"}


def _sets_flags(base: str) -> bool:
    return base in ("cmp", "cmn", "tst", "teq", "bl", "blx", "msr") or (
        base.endswith("s") and not base.startswith(("ldr", "str", "ldm", "stm")))


def parse(lines: list[str]):
    """Instructions as ("insn", base, cond, writes, reads, text), cond being the
    condition code ("" when unconditional), or ("label", name)."""
    out = []
    for l in lines:
        s = l.split(";")[0].strip()
        if not s or s.startswith(("arm_func", "thumb_func", ".word", ".byte", ".short")):
            continue
        if s.endswith(":"):
            out.append(("label", s[:-1]))
            continue
        parts = s.split(None, 1)
        mn, ops = parts[0], parts[1] if len(parts) > 1 else ""
        base, cond = _split_cond(mn)
        cond = SAME.get(_cond_code(mn, base), _cond_code(mn, base)) if cond else ""
        writes, reads = [], []
        if base in ("ldm", "ldmia", "ldmib", "ldmda", "ldmdb", "pop") or base.startswith("ldm"):
            m = re.search(r"\{([^}]*)\}", ops)
            writes = _regs(m.group(1)) if m else []
            reads = _regs(ops.split("{")[0])
        elif base == "push":
            pass  # saving registers is not a use of their values
        elif base in ("stm", "stmia", "stmib", "stmda", "stmdb") or base.startswith("stm"):
            reads = _regs(ops)
        elif base in ("bl", "blx"):
            writes = list(ARGREGS) + ["r12", "lr"]
        elif base in NO_DST or base.startswith("str"):
            reads = _regs(ops)
        else:
            regs = _regs(ops)
            n = 2 if base in TWO_DST else 1
            writes, reads = regs[:n], regs[n:]
            # Long accumulates read their destination pair. MLA only reads
            # its explicit operands; keep a conditional skip conservative.
            if base in ("smlal", "umlal") or (base == "mla" and cond):
                reads = regs
        out.append(("insn", base, cond, writes, reads, s))
    return out


_READS_CACHE: dict[tuple[str, int], tuple[list[str], list[int]] | None] = {}


def _literal_tail_target(ins, index: int, pools: dict[str, str]) -> str | None:
    """Resolve only an unchanged literal-loaded jump register in this block."""
    regs = _regs(ins[index][5])
    if len(regs) != 1 or regs[0] == "lr":
        return None
    reg = regs[0]
    for e in reversed(ins[:index]):
        if e[0] == "label":
            break
        _, base, cond, writes, _, text = e
        if base in ("b", "bx", "bl", "blx") or "pc" in writes:
            break
        # Register-list ranges are not expanded by parse(); stay conservative.
        if (base.startswith("ldm") or base == "pop") and re.search(r"\{[^}]*-", text):
            break
        # The second destination of ldrd is also absent from parse() writes.
        if re.fullmatch(r"ldr(?:[a-z]{2})?d(?:[a-z]{2})?", base):
            break
        # parse() does not include address writeback among register writes.
        wb = re.search(r"\[([^\]]+)\]\s*(?:!|,)", text)
        block_wb = re.match(r"\S+\s+(\w+)!", text)
        if (wb and _regs(wb.group(1))[:1] == [reg]) or \
                (block_wb and _regs(block_wb.group(1)) == [reg]):
            break
        if reg in writes:
            if base == "ldr" and not cond:
                m = re.fullmatch(r"ldr\s+\w+,\s*(\.[\w.]+)", text)
                if m:
                    return pools.get(m.group(1))
            break
    return None


def callee_reads(name: str, depth: int = 0) -> tuple[list[str], list[int]] | None:
    """r0-r3 read before written on some path, and stack-param offsets.

    A call made before r0-r3 are written passes them on: the inner callee's
    reads count too (wrappers like `f(x) { g(x); h(); }`). Unconditional
    literal-loaded register tails are followed within the same depth bound."""
    key = (name, depth)
    if key in _READS_CACHE:
        return _READS_CACHE[key]
    _READS_CACHE[key] = None  # recursion guard; depth also bounds tail cycles
    res = _callee_reads(name, depth)
    _READS_CACHE[key] = res
    return res


def _callee_reads(name: str, depth: int) -> tuple[list[str], list[int]] | None:
    lines = asm_lines(name)
    if lines is None:
        return None
    ins = parse(lines)
    pools = dict(re.findall(
        r"(?m)^\s*(\.[\w.]+):\s*\.word\s+([A-Za-z_]\w*)\s*(?:;[^\n]*)?$",
        "\n".join(lines)))
    labels = {e[1]: i for i, e in enumerate(ins) if e[0] == "label"}
    found: set[str] = set()
    seen: set[tuple[int, frozenset, frozenset]] = set()
    # known: conditions known to hold since the last flag-setting instruction,
    # so a second test of the same flags follows only the consistent side
    # (mwcc writes r3 under bne, then reads it under a later bne).
    stack = [(0, frozenset(), frozenset())]
    while stack:
        i, written, known = stack.pop()
        while i < len(ins):
            if (i, written, known) in seen:
                break
            seen.add((i, written, known))
            e = ins[i]
            if e[0] == "label":
                i += 1
                continue
            _, base, cond, writes, reads, text = e
            if cond and INVERSE.get(cond) in known:
                i += 1  # never executes on this path
                continue
            if cond in known:
                cond = ""  # always executes on this path
            for r in reads:
                if r in ARGREGS and r not in written:
                    found.add(r)
            if _direct_call(base, text) and depth < 3:
                inner = callee_reads(text.split()[-1], depth + 1)
                if inner:
                    found |= {r for r in inner[0] if r not in written}
            if base == "bx" and not cond and depth < 3:
                target = _literal_tail_target(ins, i, pools)
                sym = load_symbols().get(target) if target else None
                if sym is not None and sym.kind == "function":
                    inner = callee_reads(target, depth + 1)
                    if inner:
                        found |= {r for r in inner[0] if r not in written}
            # Conditional writes count: mwcc pairs them (moveq/movne) before a use.
            written = written | set(ARGREGS if base in ("bl", "blx") else writes)
            if _sets_flags(base):
                known = frozenset()
            if base == "b":
                tgt = text.split()[-1]
                if tgt in labels:
                    if cond:
                        stack.append((labels[tgt], written, known | {cond}))
                        if cond in INVERSE:
                            known = known | {INVERSE[cond]}
                    else:
                        i = labels[tgt]
                        continue
            if (base == "bx" and not cond) or (base == "pop" and "pc" in text and not cond) \
                    or (base.startswith("ldm") and "pc" in text and not cond):
                break
            i += 1
    # Frame size from the prologue; loads from at or above it are stack params.
    frame = 0
    stackp = []
    for e in ins[:6]:
        if e[0] != "insn":
            continue
        if e[1] == "push":
            frame += 4 * len(_regs(e[5].split("{", 1)[1]))
        m = re.match(r"sub sp, sp, #(0x[0-9a-f]+|\d+)$", e[5])
        if m:
            frame += int(m.group(1), 0)
    if frame:
        for e in ins:
            if e[0] == "insn" and e[1].startswith("ldr"):
                m = re.search(r"\[sp, #(0x[0-9a-f]+|\d+)\]", e[5])
                if m and int(m.group(1), 0) >= frame:
                    stackp.append(int(m.group(1), 0) - frame)
    return sorted(found, key=ARGREGS.index), sorted(set(stackp))


def _top_level_args(s: str) -> int:
    """Number of top-level comma-separated items in an argument list body."""
    s = s.strip()
    if not s or s == "void":
        return 0
    depth, n = 0, 1
    for ch in s:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif ch == "," and depth == 0:
            n += 1
    return n


def _paren_body(text: str, start: int) -> str | None:
    depth = 0
    for j in range(start, len(text)):
        if text[j] == "(":
            depth += 1
        elif text[j] == ")":
            depth -= 1
            if depth == 0:
                return text[start + 1:j]
    return None


def draft_calls(src: Path, callee: str) -> list[int]:
    if not src.exists():
        return []
    text = src.read_text()
    counts = []
    for m in re.finditer(rf"\b{re.escape(callee)}\s*\(", text):
        line_start = text.rfind("\n", 0, m.start()) + 1
        line = text[line_start:text.find("\n", m.start())]
        if line.lstrip().startswith("extern") or re.match(r"\s*(static\s+)?[\w\s\*]+\b" + re.escape(callee) + r"\s*\([^;]*\)\s*$", line):
            continue
        body = _paren_body(text, m.end() - 1)
        if body is not None:
            counts.append(_top_level_args(body))
    return counts


def param_regs(src: Path, callee: str, nargs: int) -> int:
    """Registers nargs arguments take under callee's prototype in src: a
    double or 64-bit parameter takes a register pair (r0:r1). Without a
    prototype, one register per argument."""
    if not src.exists():
        return nargs
    m = re.search(rf"\b{re.escape(callee)}\s*\(([^;{{}}]*)\)\s*;", src.read_text())
    if not m:
        return nargs
    params = [x for x in (_depth0_params(m.group(1))) if x not in ("", "void")]
    wide = [2 if re.search(r"\b(double|long\s+long|[su]64|f64)\b", x) and "*" not in x else 1 for x in params]
    return sum(wide[:nargs]) + max(0, nargs - len(wide))


def _depth0_params(s: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in s:
        depth += ch in "([{"
        depth -= ch in ")]}"
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    out.append(cur.strip())
    return out


_PROTO_CACHE: dict[str, dict[int, int]] | None = None


def prototypes() -> dict[str, dict[int, int]]:
    """callee -> {param count: number of files declaring it that way}."""
    global _PROTO_CACHE
    if _PROTO_CACHE is not None:
        return _PROTO_CACHE
    import filecache
    out: dict[str, dict[int, int]] = {}
    decl = re.compile(r"^\s*(?:extern\s+|static\s+)?[A-Za-z_][\w\s\*]*?\b(func_\w+|_\w+)\s*\(([^;{]*)\)\s*[;{]?\s*$",
                      re.M)

    def one(f: Path) -> set:
        seen = set()
        for m in decl.finditer(f.read_text(errors="replace")):
            name, body = m.group(1), m.group(2)
            if re.search(r"[=+\-]|\breturn\b", body) or not body.strip():
                continue  # a call, or an unprototyped `f()` declaration
            seen.add((name, _top_level_args(body)))
        return seen

    for seen in filecache.per_file("prototypes", (ROOT / "src").rglob("*.c"), one).values():
        for name, n in seen:
            out.setdefault(name, {}).setdefault(n, 0)
            out[name][n] += 1
    _PROTO_CACHE = out
    return out


def report(func: str, src: Path | None):
    syms = load_symbols()
    if func not in syms:
        raise SystemExit(f"unknown symbol {func}")
    src = src or source_path(syms[func])
    lines = asm_lines(func)
    if lines is None:
        raise SystemExit(f"{func} not in asm reference")
    ins = parse(lines)
    protos = prototypes()
    print(f"{func}: calls in ROM order (heuristic; registers only, check the asm)")
    since_entry: set[str] = set()
    since_call: set[str] | None = None  # None until the first call on the linear path
    window: set[str] = set()
    for e in ins:
        if e[0] == "label":
            window = set()
            continue
        _, base, cond, writes, reads, text = e
        if _direct_call(base, text):
            callee = text.split()[-1]
            info = callee_reads(callee)
            creads, cstack = info if info else ([], [])
            entry = [r for r in ARGREGS if r not in since_entry]
            after = [r for r in ARGREGS if since_call is not None and r not in since_call]
            dc = draft_calls(src, callee)
            pc = protos.get(callee, {})
            need = len(creads) and ARGREGS.index(creads[-1]) + 1
            need += len(cstack)
            flag = " <<" if dc and need > max(param_regs(src, callee, n) for n in dc) else ""
            sets = ",".join(r for r in ARGREGS if r in window) or "-"
            print(f"  {callee:<24} sets {sets:<12} entry {','.join(entry) or '-':<12}"
                  f"after {','.join(after) or '-':<12} callee {','.join(creads) or '-'}"
                  f"{' +stack' + str(cstack) if cstack else '':<10} draft {dc or '-'}"
                  f"  protos {dict(sorted(pc.items())) or '-'}{flag}")
            since_entry |= set(ARGREGS)
            since_call = set()
            window = set()
            continue
        ws = set(writes)
        window |= ws
        since_entry |= ws
        if since_call is not None:
            since_call |= ws
