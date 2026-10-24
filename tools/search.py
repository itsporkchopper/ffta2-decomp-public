#!/usr/bin/env python3
"""Search source variants of one function for a lower match score.

    search.py FUNC [--src FILE] [--modes pragma,type,order,decl] [--time SECS]
              [-j JOBS] [--allow-store-reorder] [--out DIR]

Default: all four modes, 600 s, 2 jobs, input = the function's src/ draft.
Never writes src/ and never registers anything: the best variant goes to
build/search/FUNC/best.c (plus a diff on stdout); `match.py check` it, read
it, then copy it into src/ yourself.

Modes, in the order they run:
  pragma  file-level `#pragma opt_X off` sets of size 0-3 over the five
          pragmas in use, plus the draft's own set with one added or removed;
          the best few sets are kept and every later mode runs under each
  type    per param, local and return type: u8/s8/u16/s16/u32/s32
          (integer scalars only), repeated until nothing improves
  order   statement/declaration hill climb: one-line moves, then sampled
          two-move steps; equal scores are accepted (bounded plateau walk)
  decl    permutations of the top declaration block (multi-variable
          declarations are split one per line first)

Cost = match.py score + 2 per 4 bytes of size difference. Moves keep
semantics conservatively: a line never crosses braces, labels,
goto/return/break/continue, control-flow keywords, `volatile`, or a line
sharing a variable it reads or writes (`x++` is a write); a call only
crosses lines with no memory access; two memory stores keep their order
unless --allow-store-reorder (struct-init store order; read the result).
A final match is byte-identical by definition, but keep reading improved
non-matching variants before saving them as drafts.
"""
import argparse
import difflib
import hashlib
import itertools
import multiprocessing
import os
import random
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import MWCC_DEFAULT, ROOT, load_symbols, score_detail, source_path  # noqa: E402

PRAGMAS = ["opt_strength_reduction", "opt_lifetimes", "opt_propagation",
           "opt_loop_invariants", "opt_common_subs"]
INT_TYPES = ["u8", "s8", "u16", "s16", "u32", "s32"]
KEYWORDS = {"if", "else", "while", "for", "do", "switch", "case", "default", "return", "goto",
            "break", "continue", "sizeof", "struct", "union", "enum", "typedef", "const",
            "volatile", "register", "static", "extern", "unsigned", "signed", "void", "char",
            "short", "int", "long", "float", "double", "u8", "s8", "u16", "s16", "u32", "s32",
            "u64", "s64", "f32", "BOOL", "TRUE", "FALSE", "NULL", "inline"}
BARRIER_RE = re.compile(r"[{}]|^\s*\w+\s*:(?!:)|^\s*(case|default)\b|\b(goto|return|break|continue|if|else|"
                        r"while|for|do|switch|volatile|asm)\b|^\s*#")
DECL_RE = re.compile(r"^\s*((?:const|volatile|register|static|unsigned|signed|struct|union)\s+)*"
                     r"[A-Za-z_]\w*(?:\s+|\s*\*+\s*)[A-Za-z_*]")
ASSIGN_RE = re.compile(r"(<<=|>>=|[+\-*/%&|^]=|(?<![=!<>])=(?!=))")
IDENT_RE = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)(?!\w)")

WORKER = {}
TYPENAMES: set[str] = set()  # typedef names of the file being searched


# --------------------------------------------------------------------------
# Line analysis

class Info:
    __slots__ = ("barrier", "blank", "decl", "reads", "writes", "memr", "memw", "store_lhs", "call")


def strip_comment(s: str) -> str:
    s = re.sub(r"/\*.*?\*/", " ", s)
    return s.split("//")[0]


def _depth0_split(s: str, sep: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == sep and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    out.append(cur)
    return out


def _is_unary_star(s: str, i: int) -> bool:
    j = i - 1
    while j >= 0 and s[j] == " ":
        j -= 1
    return j < 0 or s[j] in "(=,+-*/%&|^!~<>?:;" or s[max(0, j - 5):j + 1].endswith("return")


def _has_mem(expr: str, locals_: set[str]) -> bool:
    if "->" in expr or "[" in expr:
        return True
    for i, ch in enumerate(expr):
        if ch == "*" and _is_unary_star(expr, i):
            return True
    for name in IDENT_RE.findall(expr):
        if name not in KEYWORDS and name not in TYPENAMES and name not in locals_ \
                and not re.search(rf"\b{name}\s*\(", expr):
            return True  # a global
    return False


def _idents(expr: str) -> set[str]:
    return {n for n in IDENT_RE.findall(expr)
            if n not in KEYWORDS and n not in TYPENAMES and not re.search(rf"\b{n}\s*\(", expr)}


def typedef_names(text: str) -> set[str]:
    names = set(re.findall(r"\}\s*([A-Za-z_]\w*)\s*;", text))
    names |= set(re.findall(r"typedef\s+[^;{}]*?\b([A-Za-z_]\w*)\s*;", text))
    return names


def declared_names(stmt: str) -> list[str]:
    m = DECL_RE.match(stmt)
    if not m:
        return []
    first = re.match(r"^\s*(?:(?:const|volatile|register|static|unsigned|signed|struct|union)\s+)*[A-Za-z_]\w*",
                     stmt)
    rest = stmt[first.end():]
    names = []
    for d in _depth0_split(rest, ","):
        d = d.split("=")[0].split("[")[0].replace("*", " ").strip()
        if re.fullmatch(r"[A-Za-z_]\w*", d):
            names.append(d)
    return names


def analyse(line: str, locals_: set[str]) -> Info:
    inf = Info()
    s = strip_comment(line).strip()
    inf.blank = not s
    inf.barrier = bool(BARRIER_RE.search(s)) if s else False
    inf.decl = False
    inf.reads, inf.writes = set(), set()
    inf.memr = inf.memw = inf.call = False
    inf.store_lhs = []
    if inf.blank or inf.barrier:
        return inf
    inf.call = bool(re.search(r"\b(?!(?:if|while|for|switch|return|sizeof)\b)[A-Za-z_]\w*\s*\(", s)) or "(*" in s
    for stmt in _depth0_split(s, ";"):
        stmt = stmt.strip()
        if not stmt:
            continue
        names = declared_names(stmt)
        if names:
            inf.decl = True
            inf.writes |= set(names)
            for d in _depth0_split(stmt, ","):
                if "=" in d:
                    init = d.split("=", 1)[1]
                    inf.reads |= _idents(init)
                    inf.memr |= _has_mem(init, locals_)
            continue
        for m in re.finditer(r"(\+\+|--)\s*([A-Za-z_][\w.]*(?:->\w+|\[[^\]]*\])*)|"
                             r"([A-Za-z_][\w.]*(?:->\w+|\[[^\]]*\])*)\s*(\+\+|--)", stmt):
            target = m.group(2) or m.group(3)
            if _has_mem(target, locals_):
                inf.memw = True
                inf.store_lhs.append(target)
                inf.reads |= _idents(target)
            else:
                inf.writes.add(target.split(".")[0])
                inf.reads.add(target.split(".")[0])
        parts = ASSIGN_RE.split(stmt)
        # parts: lhs, op, lhs2, op2, ..., rhs
        lhss = parts[0:-1:2] if len(parts) > 1 else []
        rhs = parts[-1]
        for lhs, op in zip(lhss, parts[1::2]):
            lhs = lhs.strip()
            if _has_mem(lhs, locals_):
                inf.memw = True
                inf.store_lhs.append(lhs)
                inf.reads |= _idents(lhs)
                inf.memr |= op != "="
            else:
                base = lhs.split(".")[0].strip("() ")
                inf.writes.add(base)
                if op != "=":
                    inf.reads.add(base)
        inf.reads |= _idents(rhs)
        inf.memr |= _has_mem(rhs, locals_)
    if inf.call:
        inf.memr = inf.memw = True
    return inf


def conflict(a: Info, b: Info, allow_store_reorder: bool) -> bool:
    if a.writes & (b.reads | b.writes) or b.writes & a.reads:
        return True
    if a.call or b.call:
        other = b if a.call else a
        return other.memr or other.memw
    if a.memw and b.memw:
        if not allow_store_reorder:
            return True
        if set(a.store_lhs) & set(b.store_lhs):
            return True
    if (a.memw and b.memr) or (b.memw and a.memr):
        return True
    return False


# --------------------------------------------------------------------------
# Source model

class Source:
    def __init__(self, text: str, func: str):
        self.func = func
        self.lines = text.split("\n")
        self.def_idx = next(i for i, l in enumerate(self.lines)
                            if re.search(rf"\b{func}\s*\(", l) and not l.rstrip().endswith(";")
                            and not l.lstrip().startswith(("extern", "#", "//")))
        b = self.def_idx
        while "{" not in self.lines[b]:
            b += 1
        self.body_ok = self.lines[b].strip().endswith("{") and self.lines[b].count("{") == 1
        depth, e = 0, b
        for e in range(b, len(self.lines)):
            depth += self.lines[e].count("{") - self.lines[e].count("}")
            if depth == 0:
                break
        self.body = (b + 1, e)  # body lines [start, end)
        self.body_ok &= self.lines[e].strip() == "}"


def params_of(src: Source) -> list[str]:
    sig = " ".join(src.lines[src.def_idx:src.body[0]])
    m = re.search(rf"\b{src.func}\s*\((.*)\)", sig)
    out = []
    if m and m.group(1).strip() not in ("", "void"):
        for p in _depth0_split(m.group(1), ","):
            n = re.findall(r"[A-Za-z_]\w*", p)
            if n:
                out.append(n[-1])
    return out


def local_names(lines: list[str], body: tuple[int, int], params: list[str]) -> set[str]:
    names = set(params)
    for l in lines[body[0]:body[1]]:
        for stmt in _depth0_split(strip_comment(l), ";"):
            names |= set(declared_names(stmt.strip()))
    return names


def split_decls(lines: list[str], body: tuple[int, int]) -> list[str]:
    """`T a, *b;` (no initialisers with commas) -> one declaration per line."""
    out = lines[:body[0]]
    for l in lines[body[0]:body[1]]:
        s = strip_comment(l).strip()
        if s.endswith(";") and s.count(";") == 1 and declared_names(s[:-1]) and len(declared_names(s[:-1])) > 1 \
                and "(" not in s and "{" not in s:
            first = re.match(r"^\s*(?:(?:const|volatile|register|static|unsigned|signed|struct|union)\s+)*"
                             r"[A-Za-z_]\w*", s)
            ty, rest = s[:first.end()], s[first.end():-1]
            indent = l[:len(l) - len(l.lstrip())]
            for d in _depth0_split(rest, ","):
                out.append(f"{indent}{ty} {d.strip()};")
        else:
            out.append(l)
    out += lines[body[1]:]
    return out


PRAGMA_RE = re.compile(r"\s*#pragma\s+opt_\w+\s+(off|on|reset)\s*$")


def set_pragmas(lines: list[str], def_idx: int, offs: list[str]) -> tuple[list[str], int]:
    """Replace file-level opt_* pragmas before the definition with `offs`,
    placed where the draft had its first one (else after the last
    #include, else just before the definition)."""
    head = lines[:def_idx]
    first = next((i for i, l in enumerate(head) if PRAGMA_RE.match(l)), None)
    if first is None:
        incs = [i for i, l in enumerate(head) if l.lstrip().startswith("#include")]
        first = incs[-1] + 1 if incs else def_idx
    before = [l for l in head[:first] if not PRAGMA_RE.match(l)]
    after = [l for l in head[first:] if not PRAGMA_RE.match(l)]
    tail = [l for l in lines[def_idx:] if not re.match(r"\s*#pragma\s+opt_\w+\s+reset\s*$", l)]
    new_head = before + [f"#pragma {p} off" for p in offs] + after
    return new_head + tail, len(new_head)


def current_pragmas(lines: list[str], def_idx: int) -> list[str]:
    out = []
    for l in lines[:def_idx]:
        m = re.match(r"\s*#pragma\s+(opt_\w+)\s+off\s*$", l)
        if m and m.group(1) not in out:
            out.append(m.group(1))
    return out


# --------------------------------------------------------------------------
# Evaluation

def _worker_init(func, outdir, mwcc):
    WORKER.update(func=func, outdir=outdir, mwcc=mwcc)


def _eval(text: str) -> tuple[str, int, int]:
    h = hashlib.sha1(text.encode()).hexdigest()[:16]
    p = Path(WORKER["outdir"]) / "tmp" / f"{h}.c"
    p.write_text(text)
    try:
        s, d = score_detail(WORKER["func"], p, WORKER["mwcc"])
    except SystemExit:
        s, d = 99999, 0
    p.unlink(missing_ok=True)
    return h, s, d


class Evaluator:
    def __init__(self, func: str, outdir: Path, mwcc: str, jobs: int, deadline: float):
        self.cache: dict[str, tuple[int, int]] = {}
        self.deadline = deadline
        (outdir / "tmp").mkdir(parents=True, exist_ok=True)
        ctx = multiprocessing.get_context("fork")
        self.pool = ctx.Pool(jobs, _worker_init, (func, str(outdir), mwcc))
        self.jobs = jobs
        self.count = 0

    def time_left(self) -> float:
        return self.deadline - time.time()

    @staticmethod
    def cost(s: int, d: int) -> int:
        return s if s >= 99999 else s + 2 * (abs(d) // 4)

    def many(self, texts: list[str]) -> list[int]:
        keys = [hashlib.sha1(t.encode()).hexdigest()[:16] for t in texts]
        todo = list({k: t for k, t in zip(keys, texts) if k not in self.cache}.values())
        if todo and self.time_left() > 0:
            for h, s, d in self.pool.imap_unordered(_eval, todo):
                self.cache[h] = (s, d)
                self.count += 1
        return [self.cost(*self.cache[k]) if k in self.cache else 10 ** 9 for k in keys]

    def one(self, text: str) -> int:
        return self.many([text])[0]

    def close(self):
        self.pool.terminate()


# --------------------------------------------------------------------------
# Modes

class Search:
    def __init__(self, func, text, ev: Evaluator, allow_store_reorder: bool, log):
        self.func, self.ev, self.asr, self.log = func, ev, allow_store_reorder, log
        self.best_text, self.best_cost = text, ev.one(text)

    def consider(self, text: str, cost: int, what: str):
        if cost < self.best_cost:
            self.best_text, self.best_cost = text, cost
            self.log(f"  {cost:>6}  {what}")
            if cost == 0:
                self.ev.deadline = 0  # matched: every mode stops

    # -- pragma
    def pragma_sets(self, text: str, keep: int) -> list[tuple[int, list[str], str]]:
        src = Source(text, self.func)
        cur = current_pragmas(src.lines, src.def_idx)
        sets = [list(c) for k in range(4) for c in itertools.combinations(PRAGMAS, k)]
        sets.append(cur)
        sets += [cur + [p] for p in PRAGMAS if p not in cur]
        sets += [[q for q in cur if q != p] for p in cur]
        uniq = {}
        for s in sets:
            uniq.setdefault(tuple(sorted(s)), s)
        variants = []
        for s in uniq.values():
            lines, _ = set_pragmas(src.lines, src.def_idx, s)
            variants.append((s, "\n".join(lines)))
        costs = self.ev.many([v[1] for v in variants])
        cur_cost = costs[[tuple(sorted(v[0])) for v in variants].index(tuple(sorted(cur)))]
        if cur_cost != self.ev.one(text):
            self.log(f"warning: the draft's own pragma set scores {cur_cost} once rewritten, "
                     f"{self.ev.one(text)} as given (pragma placement or a reset matters)")
        ranked = sorted(zip(costs, [v[0] for v in variants], [v[1] for v in variants]), key=lambda x: x[0])
        for c, s, t in ranked[:1]:
            self.consider(t, c, f"pragmas {s or 'none'}")
        self.log(f"pragma sets: {len(variants)} tried; best "
                 + ", ".join(f"{c} {s or 'none'}" for c, s, _ in ranked[:keep]))
        return ranked[:keep]

    # -- type
    def types(self, text: str, cost: int) -> tuple[str, int]:
        changed = True
        while changed and self.ev.time_left() > 0:
            changed = False
            src = Source(text, self.func)
            slots = []
            # return type, params, single-declarator locals
            for i in range(src.def_idx, src.body[0]):
                for m in re.finditer(r"\b(" + "|".join(INT_TYPES) + r")\b(?!\s*\*)", src.lines[i]):
                    slots.append((i, m.start(), m.end()))
            for i in range(*src.body):
                s = strip_comment(src.lines[i])
                m = re.match(r"^\s*(?:register\s+)?(" + "|".join(INT_TYPES) + r")\s+(?!\*)[A-Za-z_]\w*\s*(=|;)", s)
                if m:
                    slots.append((i, m.start(1), m.end(1)))
            for (i, a, b) in slots:
                if self.ev.time_left() <= 0:
                    break
                lines = text.split("\n")
                cur_t = lines[i][a:b]
                cands = []
                for t in INT_TYPES:
                    if t != cur_t:
                        l2 = lines[:]
                        l2[i] = lines[i][:a] + t + lines[i][b:]
                        cands.append(("\n".join(l2), f"type line {i + 1}: {cur_t} -> {t}"))
                costs = self.ev.many([c[0] for c in cands])
                j = min(range(len(cands)), key=lambda k: costs[k])
                if costs[j] < cost:
                    text, cost = cands[j][0], costs[j]
                    self.consider(text, cost, cands[j][1])
                    changed = True
                    break  # slot positions shift; rescan
        return text, cost

    # -- order
    def _model(self, text: str):
        TYPENAMES.clear()
        TYPENAMES.update(typedef_names(text))
        src = Source(text, self.func)
        if not src.body_ok:
            return None
        lines = src.lines
        locs = local_names(lines, src.body, params_of(src))
        infos = {i: analyse(lines[i], locs) for i in range(*src.body)}
        return src, lines, infos

    def moves(self, text: str) -> list[tuple[str, str]]:
        m = self._model(text)
        if m is None:
            return []
        src, lines, infos = m
        out = []
        lo, hi = src.body
        for i in range(lo, hi):
            a = infos[i]
            if a.barrier or a.blank:
                continue
            for step in (-1, 1):
                k = i + step
                while lo <= k < hi:
                    b = infos[k]
                    if b.barrier or conflict(a, b, self.asr):
                        break
                    if not b.blank:
                        l2 = lines[:]
                        moved = l2.pop(i)
                        l2.insert(k, moved)
                        out.append(("\n".join(l2), f"move line {i + 1} to {k + 1}: {moved.strip()[:50]}"))
                    k += step
        return out

    def order(self, text: str, cost: int, plateau: int = 25, pairs: int = 150) -> tuple[str, int]:
        seen = {text}
        flat = 0
        while self.ev.time_left() > 0:
            ms = [m for m in self.moves(text) if m[0] not in seen]
            if not ms:
                break
            random.shuffle(ms)
            costs = self.ev.many([m[0] for m in ms])
            seen.update(m[0] for m in ms)
            j = min(range(len(ms)), key=lambda k: costs[k])
            if costs[j] < cost:
                text, cost, flat = ms[j][0], costs[j], 0
                self.consider(text, cost, ms[j][1])
                continue
            # two-move steps from the current text
            cands = []
            for t1, w1 in random.sample(ms, min(len(ms), 30)):
                for t2, w2 in self.moves(t1):
                    if t2 not in seen:
                        cands.append((t2, f"{w1}; {w2}"))
            random.shuffle(cands)
            cands = cands[:pairs]
            if cands:
                c2 = self.ev.many([c[0] for c in cands])
                seen.update(c[0] for c in cands)
                k = min(range(len(cands)), key=lambda x: c2[x])
                if c2[k] < cost:
                    text, cost, flat = cands[k][0], c2[k], 0
                    self.consider(text, cost, cands[k][1])
                    continue
            eq = [m for m, c in zip(ms, costs) if c == cost]
            if eq and flat < plateau:
                flat += 1
                text = random.choice(eq)[0]
                continue
            break
        return text, cost

    # -- decl
    def decl(self, text: str, cost: int, limit: int = 2000) -> tuple[str, int]:
        m = self._model(text)
        if m is None:
            return text, cost
        src, lines, infos = m
        lo, hi = src.body
        idx = []
        for i in range(lo, hi):
            if infos[i].blank:
                continue
            if infos[i].decl and not infos[i].barrier:
                idx.append(i)
            else:
                break
        if len(idx) < 2 or idx != list(range(idx[0], idx[0] + len(idx))):
            return text, cost
        n = len(idx)
        if n <= 7:
            perms = list(itertools.permutations(range(n)))
        else:
            perms = []
            for _ in range(limit * 3):
                p = list(range(n))
                for a, b in [random.sample(range(n), 2) for _ in range(random.randint(1, 3))]:
                    p.insert(b, p.pop(a))
                perms.append(tuple(p))
        random.shuffle(perms)
        cands = []
        for p in perms:
            ok = all(not conflict(infos[idx[p[x]]], infos[idx[p[y]]], self.asr)
                     for x in range(n) for y in range(x + 1, n) if p[x] > p[y])
            if ok:
                l2 = lines[:]
                l2[idx[0]:idx[0] + n] = [lines[idx[k]] for k in p]
                cands.append("\n".join(l2))
            if len(cands) >= limit:
                break
        best_t, best_c = text, cost
        for chunk in range(0, len(cands), 64):
            if self.ev.time_left() <= 0:
                break
            cs = self.ev.many(cands[chunk:chunk + 64])
            for t, c in zip(cands[chunk:chunk + 64], cs):
                if c < best_c:
                    best_t, best_c = t, c
                    self.consider(t, c, "declaration order")
        return best_t, best_c


# --------------------------------------------------------------------------

def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func")
    ap.add_argument("--src")
    ap.add_argument("--modes", default="pragma,type,order,decl")
    ap.add_argument("--time", type=float, default=600)
    ap.add_argument("-j", "--jobs", type=int, default=2)
    ap.add_argument("--allow-store-reorder", action="store_true")
    ap.add_argument("--keep", type=int, default=3, help="pragma sets to search under (default 3)")
    ap.add_argument("--out")
    ap.add_argument("--seed", type=int, default=1)
    a = ap.parse_args(argv)
    random.seed(a.seed)
    syms = load_symbols()
    if a.func not in syms:
        sys.exit(f"unknown symbol {a.func}")
    src_path = Path(a.src) if a.src else source_path(syms[a.func])
    text = src_path.read_text()
    outdir = Path(a.out) if a.out else ROOT / "build/search" / a.func
    outdir.mkdir(parents=True, exist_ok=True)
    mwcc = os.environ.get("MWCC", MWCC_DEFAULT)
    modes = a.modes.split(",")
    ev = Evaluator(a.func, outdir, mwcc, a.jobs, time.time() + a.time)
    log = lambda s: print(s, flush=True)
    try:
        s = Search(a.func, text, ev, a.allow_store_reorder, log)
        log(f"{a.func}: start cost {s.best_cost}")
        starts = [(s.best_cost, None, text)]
        sp = Source(text, a.func)
        if sp.body_ok:
            split = "\n".join(split_decls(sp.lines, sp.body))
            if split != text:
                c = ev.one(split)
                s.consider(split, c, "split multi-variable declarations")
                starts.append((c, None, split))
        base = min(starts, key=lambda x: x[0])[2]
        if "pragma" in modes:
            starts = [(c, p, t) for c, p, t in s.pragma_sets(base, a.keep)]
        else:
            starts = [(ev.one(base), None, base)]
        final = ev.deadline
        for n, (c, prag, t) in enumerate(starts):
            if time.time() >= final or s.best_cost == 0:
                break
            # Share the remaining time between the remaining pragma sets.
            ev.deadline = time.time() + (final - time.time()) / (len(starts) - n)
            log(f"under pragmas {prag if prag is not None else '(as given)'}: {c}")
            if "type" in modes:
                t, c = s.types(t, c)
            if "order" in modes:
                t, c = s.order(t, c)
            if "decl" in modes:
                t, c = s.decl(t, c)
            if "type" in modes and "order" in modes and ev.time_left() > 0:
                t, c = s.types(t, c)
            if s.best_cost == 0:
                break
            ev.deadline = final
    finally:
        ev.close()
    best = outdir / "best.c"
    best.write_text(s.best_text)
    for f in (outdir / "tmp").glob("*.c"):
        f.unlink()
    print(f"evaluated {ev.count} variants")
    print(f"best cost {s.best_cost} -> {best}")
    if s.best_text != text:
        sys.stdout.writelines(difflib.unified_diff(text.splitlines(True), s.best_text.splitlines(True),
                                                   str(src_path), str(best)))
    return 0 if s.best_cost == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
