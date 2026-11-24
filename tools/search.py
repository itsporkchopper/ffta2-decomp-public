#!/usr/bin/env python3
"""Search source variants of one function for a lower match score.

    search.py FUNC [--src FILE] [--modes pragma,type,wide,order,decl,xray,mutate,roles] [--time SECS]
              [-j JOBS] [--allow-store-reorder] [--type-params] [--freeze NAME,...]
              [--seed N] [--progress-interval SECS] [--focus [W]] [--out DIR]
    search.py FUNC --history      every earlier run on FUNC, from any worktree

Default: all seven modes, 600 s, 2 jobs, input = the function's src/ draft.
Never writes src/ and never registers anything: the best variant goes to
build/search/FUNC/best.c (plus a diff on stdout); `match.py check` it, read
it, then copy it into src/ yourself.

Modes, in the order they run:
  pragma  file-level `#pragma opt_X off` sets of size 0-3 over the five
          pragmas in use, plus the draft's own set with one added or removed,
          opt_rotateloops / opt_optimizenonregaccess off alone or on the
          draft's set, each also with `#pragma optimization_level 2` first;
          the best few sets are kept and every later mode runs under each
  type    per local: u8/s8/u16/s16/u32/s32, repeated until nothing
          improves. Only plain scalar locals declared once, one per
          declaration (also tried with `T a, b;` lines split one per line,
          kept only if that helps), outside struct/union/enum definitions, whose address
          is never taken (`&x`) and not named in --freeze. Parameter and
          return types only with --type-params, and only non-pointer,
          non-array ones. Without it, 32-bit params are still tried as
          u8/s8/u16/s16 (7% of matched functions' register params are
          narrow; func_0207af50 matched that way) and the summary names any
          param best.c narrows: a lower non-matching score from a narrowed
          input can be a behaviour change, so read such variants. It also
          names a local or param whose type changes between signed and u32
          on a line with /, %, >> or a comparison (unsigned arithmetic
          there can differ even for values that fit both types)
  wide    per eligible local (same rules), full-width respellings that keep
          width and signedness: s32 -> signed long or a full-range signed
          enum (the guide's register-swap recipe), u32 -> unsigned long
  order   statement/declaration hill climb: one-line moves, then sampled
          two-move steps; equal scores are accepted (bounded plateau walk)
  decl    permutations of the top declaration block (multi-variable
          declarations are split one per line first)
  xray    edits aimed at the register allocator (tools/xray.py, needs
          clang, sp1p5 or gated sp1p6): runs xray's renumbering what-ifs on
          the current best and tries the matching declaration move
          (declare A before B) and the order moves of the lines that make
          either value; up to 4 rounds while it improves
  mutate  behaviour-preserving rewrites, each followed by a short order
          climb: an unused s32/u8 local at each declaration position;
          inlining a temp assigned once and read on one later line (with
          and without its declaration); a duplicate of a store, right
          after it or copied earlier in its block; an `extern T x;` as
          `extern T x[];` indexed [0] (each used one, each pair of 3-6, and
          all together); an `|=`/`&=` constant split in two;
          a local whose every use is `v + K` gets K folded into its
          assignment as one constant, when the base has v's type (mwcc
          splits a non-immediate offset only for the folded form; this
          matched func_02098fec, 8 -> 0, and cut func_020bdd30 14 -> 6);
          `T x = e;` split into `T x;` + `x = e;`, or the reverse join;
          merge two same-typed locals of one block whose live ranges cannot
          overlap (the second becomes the first: one register instead of
          two; func_020e40bc 108 -> 102, func_020a88d8 180 -> 167);
          `const` on extern data the function only reads, one at a time
          and all together (loads from const data are not ordered against
          stores: func_ov000_01ffd46c 34 -> 0); `A = E; f(.., E, ..);`
          folded to `f(.., A = E, ..)`; a once-assigned local holding an
          address or local arithmetic inlined into all its uses (a copy coloring deletes reschedules
          the block after allocation: func_ov011_0213f77c 2 -> 0); a size for an unsized
          extern scalar array (`T x[];`), the gap to the next data symbol
          and twice it (accesses into incomplete arrays, or at or past half
          the declared size, are taken as maybe-aliased: banjo,
          func_020eae64)
  roles   (only when asked for: --modes roles) simulated annealing over
          which variable holds each value and the declaration order.
          tools/cflow.py splits every local into webs (a definition and
          the uses it reaches) and finds which webs are live together; a
          web may move to another variable of the same type, or a new
          one, only when it interferes with nothing that variable holds,
          so every variant means the same. Macros are expanded first, so
          each expansion's temps can differ. A pointer value stays in
          pointers of its own type unless SEARCH_ROLES_POINTERS=any (then
          other pointer types too, with casts). From banjo's batch 1009
          annealer (func_02087060, registers only, 85 -> 0, which also
          needed cross-type holders and statement moves this mode does
          not make)

Focus: --focus [W] runs `match.py lines` on the input first and lets the
order mode move only lines within W (default 3) source lines of a line
whose instructions differ; the other modes are unchanged. It is a quick
first pass, not a replacement for an unfocused run: on three exact-size
schedule drafts (order only, 180 s each) it reached the same best scores
as unfocused runs, and on two it ran out of legal moves within seconds,
which shows statement moves alone cannot fix those differences.

History: every variant's score is kept per function and toolchain in
build/search-history/FUNC/ of the main checkout (searchhist.py), so a later
run, by any agent, does not compile a variant again, and each run is logged.
A run on a draft that was searched before says so at the start and uses the
next seed (1 + earlier runs on that exact text), so its sampled moves
differ, and the variants earlier runs scored cost nothing. (Measured on
func_0201fa3c, order+decl, 120 s twice: the second run reused 312 scores
and compiled 1265 new variants.)

Output: best.c (lowest cost), best_raw.c (lowest raw match.py score,
whatever its size; can differ from best.c when the size penalty decides)
and progress.json in the output directory are rewritten
(atomically) on every improvement and every --progress-interval seconds
(default 30), so a killed run leaves its best variant and truthful counts.
progress.json has the raw score, size difference, internal cost, elapsed
time, variants evaluated and reused, current mode, seed, and the draft,
best and toolchain hashes; "state" is "running" until the run ends.

Speed: each worker compiles --per-compile (default 6) variants in one
mwccarm process (match.compile_many, -nofail); scores are identical to
one process per variant. In 120 s, order mode, -j 2: func_0201fa3c 983 ->
3735 variants, func_02070acc (0x10e8 bytes) 613 -> 1129.

Cost = match.py score + 2 per 4 bytes of size difference. The log prints
both: `cost C (score S, size D)`; report the score, not the cost. Moves keep
semantics conservatively: a line never crosses braces, labels,
goto/return/break/continue, control-flow keywords, `volatile`, or a line
sharing a variable it reads or writes (`x++` is a write); a call only
crosses lines with no memory access; two memory stores keep their order
unless --allow-store-reorder (struct-init store order; read the result).
A final match is byte-identical by definition, but keep reading improved
non-matching variants before saving them as drafts.
"""
from __future__ import annotations
import argparse
import contextlib
import difflib
import hashlib
import io
import itertools
import json
import multiprocessing
import os
import random
import re
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, asm_functions, compile_many, compile_src, compiler_for, load_symbols, score_detail, source_path  # noqa: E402
import searchhist  # noqa: E402

PRAGMAS = ["opt_strength_reduction", "opt_lifetimes", "opt_propagation",
           "opt_loop_invariants", "opt_common_subs"]
# Tried one at a time on top of the draft's set and alone: loop rotation
# (a test copied before for/while bodies) and the single-exit loop block
# (pikmin, 2026-10-29: two of the eight options level 2 turns off).
PRAGMAS_ALONE = ["opt_rotateloops", "opt_optimizenonregaccess"]
# Every pragma set is also tried with this (func_020d1020 matched with it:
# loop counters stay named locals; 1 of 108 drafts matched in a sweep). It
# re-runs the option initializer, overwriting opt_* pragmas before it, so it
# is written first. Level 3 (the eight options on, level 2's two un-pragma'd
# changes) is tried on the draft's set and alone.
LEVEL = "optimization_level 2"
LEVEL3 = "optimization_level 3"
INT_TYPES = ["u8", "s8", "u16", "s16", "u32", "s32"]
# Full-width respellings for the wide mode; {E} becomes a unique enumerator prefix.
WIDE_TYPES = {
    "s32": ["signed long",
            "enum { {E}_MIN = (-2147483647 - 1), {E}_MAX = 2147483647 }",
            "enum { {E}_MIN = -2147483647, {E}_MAX = 2147483647 }"],
    "u32": ["unsigned long"],
}
STMT_KEYWORDS = {"return", "goto", "case", "else", "do", "sizeof", "if", "while", "for", "switch"}
# An integer type spelled with C keywords (`int`, `unsigned`, `short int`,
# `unsigned long`) or as one of INT_TYPES; int and long are 32-bit here.
INT_SPELLING = (r"\b(?:(?:(?:un)?signed\s+)?(?:short|long)(?:\s+int)?|(?:un)?signed(?:\s+int)?|int|"
                + "|".join(INT_TYPES) + r")\b")
LOCAL_INT_RE = re.compile(r"^\s*(?:register\s+)?(" + INT_SPELLING + r")\s+([A-Za-z_]\w*)\s*(=|;)")
# A type made only of builtin keywords: `unsigned x` declares x.
BUILTIN_TYPE_RE = re.compile(r"^\s*(?:(?:const|volatile|register|static)\s+)*"
                             r"(?:(?:unsigned|signed|short|long|int|char|float|double)\b\s*)+"
                             r"(?:(?:const|volatile)\b\s*)*")
KEYWORDS = {"if", "else", "while", "for", "do", "switch", "case", "default", "return", "goto",
            "break", "continue", "sizeof", "struct", "union", "enum", "typedef", "const",
            "volatile", "register", "static", "extern", "unsigned", "signed", "void", "char",
            "short", "int", "long", "float", "double", "u8", "s8", "u16", "s16", "u32", "s32",
            "u64", "s64", "f32", "BOOL", "TRUE", "FALSE", "NULL", "inline"}
BARRIER_RE = re.compile(r"[{}]|^\s*\w+\s*:(?!:)|^\s*(case|default)\b|\b(goto|return|break|continue|if|else|"
                        r"while|for|do|switch|volatile|asm)\b|^\s*#")
DECL_RE = re.compile(r"^\s*((?:const|volatile|register|static|unsigned|signed|struct|union)\s+)*"
                     r"[A-Za-z_]\w*(?:\s+|\s*\*+\s*)[A-Za-z_*]")


def int_canonical(spelling: str) -> str:
    """The INT_TYPES name of an INT_SPELLING match."""
    if spelling in INT_TYPES:
        return spelling
    words = spelling.split()
    return ("u" if "unsigned" in words else "s") + ("16" if "short" in words else "32")


def int_spellings(line: str):
    """(start, end, spelling) of each integer type in `line`, skipping the
    partial words of `long long`, `long double` and `(un)signed char`."""
    for m in re.finditer(INT_SPELLING, line):
        before = re.search(r"([A-Za-z_]\w*)\s*$", line[:m.start()])
        after = re.match(r"\s*([A-Za-z_]\w*)", line[m.end():])
        if before and before.group(1) in ("long", "short", "signed", "unsigned") \
                or after and after.group(1) in ("long", "short", "int", "char", "double"):
            continue
        yield m.start(), m.end(), m.group(0)


def decl_type_end(stmt: str) -> int:
    """End of the type at the start of a declaration statement."""
    b = BUILTIN_TYPE_RE.match(stmt)
    if b and re.match(r"\s*[A-Za-z_*]", stmt[b.end():]):
        return b.end()
    return re.match(r"^\s*(?:(?:const|volatile|register|static|unsigned|signed|struct|union)\s+)*"
                    r"[A-Za-z_]\w*", stmt).end()
ASSIGN_RE = re.compile(r"(<<=|>>=|[+\-*/%&|^]=|(?<![=!<>])=(?!=))")
IDENT_RE = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)(?!\w)")

WORKER = {}
TYPENAMES: set[str] = set()  # typedef names of the file being searched
SHARED_TYPES = (ROOT / "include/types.h").read_text()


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


PATH_RE = re.compile(r"(?<![\w.>])([A-Za-z_]\w*(?:\.\w+)+)")


def _idents(expr: str) -> set[str]:
    """Variables an expression reads; `s.f` on a local struct counts as the
    path `s.f`, so different fields of one struct do not conflict."""
    paths = set(PATH_RE.findall(expr))
    bare = PATH_RE.sub(" ", expr)
    names = {n for n in IDENT_RE.findall(bare)
             if n not in KEYWORDS and n not in TYPENAMES and not re.search(rf"\b{n}\s*\(", bare)}
    return names | {p for p in paths if p.split(".")[0] not in KEYWORDS | TYPENAMES}


def _overlap(a: set[str], b: set[str]) -> bool:
    for x in a:
        for y in b:
            if x == y or x.startswith(y + ".") or y.startswith(x + "."):
                return True
    return False


NARROW_PARAM_TYPES = ("u8", "s8", "u16", "s16")


def param_decls(text: str, func: str) -> list[str]:
    m = re.search(r"\b" + re.escape(func) + r"\s*\(([^)]*)\)\s*\{", text)
    return [p.strip() for p in m.group(1).split(",")] if m else []


def narrowed_params(before: str, after: str, func: str) -> list[str]:
    """Params declared 32-bit in `before` and u8/s8/u16/s16 in `after`."""
    out = []
    for b, a in zip(param_decls(before, func), param_decls(after, func)):
        if re.match(r"(u32|s32)\b", b) and re.match(r"(u8|s8|u16|s16)\b", a):
            out.append(f"{b} -> {a.split()[0]}")
    return out


def _int_decls(text: str, func: str) -> dict[str, str]:
    """name -> INT_TYPES name of FUNC's integer params and body locals."""
    out = {}
    for p in param_decls(text, func):
        m = re.match(r"(?:const\s+)?(" + INT_SPELLING + r")\s+(\w+)$", p)
        if m:
            out[m.group(2)] = int_canonical(" ".join(m.group(1).split()))
    src = Source(text, func)
    if src.body_ok:
        for line in src.lines[src.body[0]:src.body[1]]:
            m = LOCAL_INT_RE.match(strip_comment(line))
            if m:
                out[m.group(2)] = int_canonical(" ".join(m.group(1).split()))
    return out


def unused_locals_removed(text: str, func: str) -> str:
    """`text` without the function's top-level scalar declarations whose
    name appears nowhere else in the function."""
    m = re.search(r"\b" + re.escape(func) + r"\s*\([^;{]*\)\s*\{", text)
    if not m:
        return text
    head, body = text[:m.end()], text[m.end():]
    for d in list(re.finditer(r"^[ \t]+[A-Za-z_][\w ]*?\**[ \t]*\**[ \t]*([A-Za-z_]\w*);[ \t]*\n", body, re.M)):
        name = d.group(1)
        if name in C_WORDS or name in KEYWORDS:
            continue
        if len(re.findall(r"\b" + re.escape(name) + r"\b", body)) == 1:
            body = body.replace(d.group(0), "", 1)
    return head + body


def draft_names_restored(text: str, func: str, origin: dict) -> str:
    """Rename each generated local g in FUNC to origin[g] (the draft name
    its value came from) when nothing in the function uses that name,
    else to the name's stem plus the smallest free number."""
    m = re.search(r"\b" + re.escape(func) + r"\s*\(", text)
    if not m:
        return text
    head, body = text[:m.start()], text[m.start():]
    used = set(re.findall(r"[A-Za-z_]\w*", body))
    for g in sorted(origin, key=lambda n: (len(n), n)):
        if g not in used:
            continue
        want = origin[g]
        stem = re.sub(r"\d+$", "", want) or want
        cands = [want, stem] + [f"{stem}{k}" for k in range(2, 99)]
        new = next((n for n in cands if n not in used or n == g), g)
        if new == g:
            continue
        body = re.sub(r"(?<![\w.>])" + re.escape(g) + r"\b", new, body)
        used.discard(g)
        used.add(new)
    return head + body


def narrowed_locals(before: str, after: str, func: str) -> list[str]:
    """Body locals `after` declares narrower than `before`: a lower
    non-matching score from one is often a truncation (batch 999:
    `u8 xe` zeroed every `(x0 + w) << 12`)."""
    params = {p.split()[-1] for p in param_decls(before, func) if p.split()}
    old, new = _int_decls(before, func), _int_decls(after, func)
    out = []
    for n, t in new.items():
        if n in old and n not in params and int(t[1:]) < int(old[n][1:]):
            # A narrow local promotes to signed int: `u8 al; al << 24`
            # overflows for al >= 128 (codex-b); cast to u32 before the shift.
            ks = [int(m.group(1), 0)
                  for m in re.finditer(rf"(?<![\w.>]){re.escape(n)}\s*<<\s*(0x[0-9a-fA-F]+|\d+)", after)
                  if not re.search(r"\(\s*(?:u32|unsigned(?:\s+int|\s+long)?)\s*\)\s*$", after[:m.start()])]
            big = [k for k in ks if k + int(t[1:]) >= 32]
            out.append(f"{n} ({old[n]} -> {t}" + (f"; '{n} << {big[0]}' overflows int after promotion"
                                                    if big else "") + ")")
    return out


def signedness_reaches(before: str, after: str, func: str) -> list[str]:
    """Names whose type `after` changes between signed and 32-bit unsigned
    and that share a line of `after` with /, %, >> or a comparison: there
    the usual arithmetic conversions can change the result even when the
    values fit both types ((s32)w - off - 20) / 2 with u32 off is an
    unsigned division; codex-b, batch 998)."""
    old, new = _int_decls(before, func), _int_decls(after, func)
    src = Source(after, func)
    if not src.body_ok:
        return []
    body = [(i + 1, strip_comment(l)) for i, l in enumerate(src.lines) if src.body[0] <= i < src.body[1]]
    out = []
    for name, t in new.items():
        o = old.get(name)
        if not o or o[0] == t[0] or "u32" not in (o, t):
            continue
        hits = [n for n, l in body if re.search(rf"\b{re.escape(name)}\b", l) and not LOCAL_INT_RE.match(l)
                and re.search(r"[/%]|>>|[<>]", l.replace("->", " ").replace("<<", " "))]
        if hits:
            out.append(f"{name} ({o} -> {t}; line{'s' if len(hits) > 1 else ''} {', '.join(map(str, hits))})")
    return out


C_WORDS = {"sizeof", "u8", "s8", "u16", "s16", "u32", "s32", "int", "char", "short", "long", "unsigned",
           "signed", "void", "const", "volatile", "struct", "fx32"}

# `extern T name[];` with no size.
UNSIZED_EXTERN_RE = re.compile(r"^(\s*extern\s+)([^;()=\[]*?)\b(\w+)\s*\[\s*\]\s*;\s*$")
SCALAR_SIZES = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "short": 2, "u32": 4, "s32": 4, "int": 4,
                "long": 4, "fx32": 4, "BOOL": 4, "f32": 4, "u64": 8, "s64": 8}
_DATA_ADDRS: dict | None = None


def data_gap(name: str) -> int | None:
    """Bytes from data symbol `name` to the next symbol of its module."""
    global _DATA_ADDRS
    if _DATA_ADDRS is None:
        _DATA_ADDRS = {}
        for sy in load_symbols().values():
            if sy.kind != "label":
                _DATA_ADDRS.setdefault(sy.module, set()).add(sy.addr)
        _DATA_ADDRS = {m: sorted(a) for m, a in _DATA_ADDRS.items()}
    sy = load_symbols().get(name)
    if sy is None or sy.kind not in ("data", "bss"):
        return None
    import bisect
    addrs = _DATA_ADDRS.get(sy.module, [])
    k = bisect.bisect_right(addrs, sy.addr)
    return addrs[k] - sy.addr if k < len(addrs) else None


_PROBES: dict[str, int | None] = {}


def _probe_sizes(prefix: str, exprs: list[str], mwcc: str) -> dict[str, int | None]:
    """Values of constant expressions, computed by the compiler: each one is
    the size of a bss array appended to `prefix` (a draft's declarations).
    None for an expression that does not compile (`&` of a bitfield)."""
    def run(batch):
        (ROOT / "build").mkdir(exist_ok=True)
        tmp = Path(tempfile.mkdtemp(prefix="reach", dir=ROOT / "build"))
        try:
            c, o = tmp / "probe.c", tmp / "probe.o"
            c.write_text(prefix + "\n" + "".join(f"char __reach_{k}[{e}];\n" for k, e in enumerate(batch)))
            if not compile_src(c, o, mwcc, False)[0]:
                return None
            nm = subprocess.run(["arm-none-eabi-nm", "-S", str(o)], capture_output=True, text=True).stdout
            vals = {int(m.group(2)): int(m.group(1), 16)
                    for m in re.finditer(r"^[0-9a-f]+ ([0-9a-f]+) \w __reach_(\d+)$", nm, re.M)}
            return [vals.get(k) for k in range(len(batch))]
        finally:
            shutil.rmtree(tmp, ignore_errors=True)

    keys = {e: hashlib.sha1((mwcc + prefix + "\0" + e).encode()).hexdigest() for e in exprs}
    todo = [e for e in exprs if keys[e] not in _PROBES]
    if todo:
        got = run(todo)
        if got is None:  # one bad expression fails the batch: try each alone
            got = [(run([e]) or [None])[0] for e in todo]
        for e, v in zip(todo, got):
            _PROBES[keys[e]] = v
    return {e: _PROBES[keys[e]] for e in exprs}


_INT_RANGES = {"u8": (0, 0xff), "s8": (-0x80, 0x7f), "char": (-0x80, 0x7f), "u16": (0, 0xffff),
               "s16": (-0x8000, 0x7fff), "short": (-0x8000, 0x7fff), "u32": (0, 0xffffffff),
               "s32": (-0x80000000, 0x7fffffff)}
_INT_ALIASES = {"int": "s32", "long": "s32", "BOOL": "s32", "fx32": "s32", "signed": "s32",
                "unsigned": "u32"}


class CTypes:
    """Declared C types of the names a draft uses, as short strings: a
    scalar (`u8`, `s32`, int-like aliases folded into `s32`) or `T*`.
    Unknown (None) for bitfields, names declared with different types and
    anything the line model cannot read."""

    def __init__(self, lines: list[str], src):
        self.decls: dict[str, set[str]] = {}
        self.bitfields: set[str] = set()
        for l in lines:
            for stmt in re.split(r"[;{}]", strip_comment(l)):
                stmt = re.sub(r"^\s*(?:extern|static)\s+", "", stmt)
                for n in declared_names(stmt.strip()):
                    self.decls.setdefault(n, set()).add(stmt.strip())
                self.bitfields.update(re.findall(r"([A-Za-z_]\w*)\s*:\s*\d", stmt))
        sig = " ".join(lines[src.def_idx:src.body[0]])
        for part in _depth0_split(sig[sig.find("(") + 1:sig.rfind(")")], ","):
            n = re.search(r"([A-Za-z_]\w*)\s*$", part)
            if n:
                self.decls.setdefault(n.group(1), set()).add(part.strip())

    @staticmethod
    def norm(t: str) -> str:
        return _INT_ALIASES.get(t, t)

    def of(self, e: str) -> str | None:
        e = e.strip()
        while e.startswith("(") and e.endswith(")") and _depth0_split(e[1:-1], ",") == [e[1:-1]] \
                and self._balanced(e[1:-1]):
            e = e[1:-1].strip()
        if re.fullmatch(r"-?\s*(0[xX][0-9a-fA-F]+|\d+)", e):
            return "s32"
        if re.fullmatch(r"-?\s*(0[xX][0-9a-fA-F]+|\d+)[uU][lL]?", e):
            return "u32"
        cast = re.fullmatch(r"\(\s*(?:(?:const|volatile)\s+)*(\w+)\s*(\**)\s*\)\s*([\w&(].*)", e)
        if cast and self._balanced(cast.group(3)):
            return self.norm(cast.group(1)) + cast.group(2)
        ops = self._top_binary(e)
        if ops:
            k, op = ops
            a, b = self.of(e[:k]), self.of(e[k + len(op):])
            if a is None or (b is None and op not in ("<<", ">>")):
                return None
            if a.endswith("*"):
                return a if op in "+-" and b in _INT_RANGES else None
            if op in ("<<", ">>"):
                return self.promote(a)
            if b.endswith("*"):
                return b if op == "+" else None
            pa, pb = self.promote(a), self.promote(b)
            return "u32" if "u32" in (pa, pb) else "s32" if pa and pb else None
        if e.startswith("&"):
            t = self.of(e[1:])
            return t + "*" if t else None
        if e.startswith("*"):
            t = self.of(e[1:])
            return t[:-1] if t and t.endswith("*") else None
        return self._lvalue(e)

    @staticmethod
    def promote(t: str | None) -> str | None:
        if t == "u32":
            return "u32"
        return "s32" if t in _INT_RANGES else None

    @staticmethod
    def _balanced(e: str) -> bool:
        depth = 0
        for c in e:
            depth += {"(": 1, ")": -1}.get(c, 0)
            if depth < 0:
                return False
        return depth == 0

    @staticmethod
    def _top_binary(e: str):
        """(index, op) of the lowest-precedence binary operator outside
        brackets (the last one of its level: left associative)."""
        levels = [("|",), ("^",), ("&",), ("<<", ">>"), ("+", "-"), ("*", "/", "%")]
        depth, found = 0, {}
        k = 0
        while k < len(e):
            c = e[k]
            if c in "([":
                depth += 1
            elif c in ")]":
                depth -= 1
            elif depth == 0 and k > 0:
                two = e[k:k + 2]
                if two in ("<<", ">>"):
                    found.setdefault(3, []).append((k, two))
                    k += 2
                    continue
                if two in ("->", "&&", "||", "==", "!=", "<=", ">="):
                    k += 2
                    continue
                prev = e[:k].rstrip()
                if c in "|^&+-*/%" and prev and (prev[-1].isalnum() or prev[-1] in "_)]"):
                    lvl = next(i for i, ops in enumerate(levels) if c in ops)
                    found.setdefault(lvl, []).append((k, c))
            k += 1
        for lvl in range(len(levels)):
            if lvl in found:
                return found[lvl][-1]
        return None

    def fixed_address(self, e: str) -> bool:
        """An address that never changes: `&` of an object reached through
        `.` and constant subscripts only, or an array's name, plus or minus
        a constant (`&w.e[0].h[0]`, `buf + 8`, `&glob`)."""
        e = re.sub(r"\s+", "", e)
        m = re.fullmatch(r"(&)?([A-Za-z_]\w*)((?:\.\w+|\[(?:0[xX][0-9a-fA-F]+|\d+)\])*)"
                         r"(?:[-+](?:0[xX][0-9a-fA-F]+|\d+))?", e)
        if not m or not (m.group(1) or not m.group(3)):
            return False
        ds = self.decls.get(m.group(2), ())
        if len(ds) != 1:
            return False
        d = next(iter(ds))
        obj = re.search(rf"(\**)\s*\b{m.group(2)}\s*(\[[^\]]*\])?", d)
        if not obj or obj.group(1):
            return False  # a pointer: its value can change
        return bool(m.group(1)) or bool(obj.group(2))  # &object, or an array name

    def _lvalue(self, e: str) -> str | None:
        flat = re.sub(r"\[[^\[\]]*\]", "[]", e)
        if not re.fullmatch(r"[A-Za-z_]\w*(?:\s*(?:\.|->)\s*\w+|\s*\[\])*", flat):
            return None
        names = re.findall(r"[A-Za-z_]\w*", flat)
        subs = len(re.findall(r"\[\]", flat[flat.rfind(names[-1]):]))
        if names[-1] in self.bitfields:
            return None
        found = set()
        for d in self.decls.get(names[-1], ()):
            m = re.search(rf"^(?:(?:const|volatile|static|extern|register)\s+)*(\w+)\s*(?:[^;]*?,\s*)?"
                          rf"(\**)\s*{names[-1]}\s*((?:\[[^\]]*\])*)\s*(:)?", d)
            if not m or m.group(4):
                return None
            depth = len(m.group(2)) + m.group(3).count("[") - subs
            if depth < 0:
                return None
            found.add(self.norm(m.group(1)) + "*" * depth)
        return found.pop() if len(found) == 1 else None


_UNSIGNED_MAX = {"u8": 0xff, "u16": 0xffff, "unsigned char": 0xff, "unsigned short": 0xffff}
_BINOPS = {"|": 0, "^": 1, "&": 2, "<<": 3, ">>": 3, "+": 4, "-": 4, "*": 5, "/": 5, "%": 5}


def _upper(expr: str, body: list[str], line: int, lo: int, depth: int, types: bool = True) -> int | None:
    """Largest value `expr` (on body line `line`) can take, or None when it
    cannot be bounded. Values are kept as non-negative intervals. With
    types=False only constants count: no variable, mask of a variable or
    cast of one (those say what a value may be, not what the code
    reaches). With types=True a variable is bounded by its u8/u16 type or
    by the one plain assignment that reaches the use: the nearest earlier
    one, whose block is still open at the use, with no label between."""
    toks = re.findall(r"0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*|[A-Za-z_]\w*|<<|>>|[-+*/%&|^()~]", expr)
    if not toks or "".join(toks).replace(" ", "") != re.sub(r"\s+", "", expr):
        return None
    pos = [0]

    def var(n):
        if not types:
            return None
        # A u8/u16 local or parameter (the signature is just above the body)
        # is bounded by its type whatever is assigned to it.
        for j in range(line, max(lo - 8, 0) - 1, -1) if types else ():
            d = re.search(rf"(?:^|[(,;])\s*(?:const\s+)?(u8|u16|unsigned char|unsigned short)\s+(?:[A-Za-z_]\w*\s*,\s*)*{n}\s*[;,=)]", body[j])
            if d:
                return (0, _UNSIGNED_MAX[d.group(1)])
        if depth <= 0:
            return None
        for j in range(line - 1, lo - 1, -1):
            a = re.match(rf"\s*(?:[A-Za-z_]\w*\s+)?{n}\s*=(?!=)\s*([^;]*);\s*$", body[j])
            if a:
                if re.search(rf"\b{n}\b\s*([-+*/%&|^]|<<|>>)=|(\+\+|--)\s*{n}\b|\b{n}\s*(\+\+|--)", "\n".join(body[lo:])):
                    return None
                level = 0
                for k in range(j, line):
                    level += body[k].count("{") - body[k].count("}")
                    if level < 0 or (k > j and re.match(r"\s*(case\b|default\s*:|[A-Za-z_]\w*\s*:(?!:))", body[k])):
                        return None  # a's block closed, or a jump target lies between
                u = _upper(a.group(1), body, j, lo, depth - 1, types)
                return None if u is None else (0, u)
        return None

    def primary():
        if pos[0] >= len(toks):
            return None
        t = toks[pos[0]]
        pos[0] += 1
        if t == "(":
            c = re.match(r"(?:const\s+)?(u8|u16|s8|s16|s32|u32|int|unsigned char|unsigned short)$",
                         " ".join(toks[pos[0]:pos[0] + 2]) if pos[0] + 2 < len(toks) and toks[pos[0] + 2] == ")"
                         else toks[pos[0]] if pos[0] < len(toks) else "")
            if c and toks[pos[0] + len(c.group(0).split())] == ")":
                pos[0] += len(c.group(0).split()) + 1
                v = primary()
                cap = _UNSIGNED_MAX.get(c.group(1))
                if cap is not None and (v is None or v[1] > cap or v[0] < 0):
                    return (0, cap) if types else None
                return v
            v = binary(0)
            if pos[0] < len(toks) and toks[pos[0]] == ")":
                pos[0] += 1
                return v
            return None
        if re.match(r"\d|0[xX]", t):
            n = int(re.sub(r"[uUlL]+$", "", t), 0)
            return (n, n)
        if re.match(r"[A-Za-z_]", t):
            if pos[0] < len(toks) and toks[pos[0]] in ("(", "["):
                return None
            return var(t)
        return None

    def apply(op, a, b):
        if op == "&" and types:
            ks = [x for x in (a, b) if x is not None and x[0] >= 0]
            return (0, min(x[1] for x in ks)) if ks else None
        if a is None or b is None or a[0] < 0 or b[0] < 0:
            return None
        if op == "+":
            return (a[0] + b[0], a[1] + b[1])
        if op == "-":
            return (a[0] - b[1], a[1] - b[0]) if a[0] - b[1] >= 0 else None
        if op == "*":
            return (a[0] * b[0], a[1] * b[1])
        if op in ("/", ">>", "<<", "%") and b[0] == b[1]:
            c = b[0]
            if op == "/":
                return (a[0] // c, a[1] // c) if c else None
            if op == "%":
                return (0, c - 1) if c else None
            return (a[0] >> c, a[1] >> c) if op == ">>" else (a[0] << c, a[1] << c)
        if op in ("|", "^"):
            top = (1 << max(a[1], b[1]).bit_length()) - 1
            return (0, top)
        return None

    def binary(minp):
        a = primary()
        while pos[0] < len(toks) and toks[pos[0]] in _BINOPS and _BINOPS[toks[pos[0]]] >= minp:
            op = toks[pos[0]]
            pos[0] += 1
            b = binary(_BINOPS[op] + 1)
            a = apply(op, a, b)
        return a

    v = binary(0)
    if pos[0] != len(toks) or v is None or v[0] < 0:
        return None
    return v[1]


_SECTIONS: dict[str, dict[str, tuple[int, int]]] = {}


def data_section(name: str) -> str | None:
    """The section (`.rodata`, `.data`, `.bss`, ...) holding data symbol
    `name`, from the section table at the top of its module's delinks.txt;
    None for an unknown symbol."""
    sy = load_symbols().get(name)
    if sy is None or sy.kind not in ("data", "bss"):
        return None
    if sy.module not in _SECTIONS:
        base = ROOT / "config/usa/arm9"
        path = (base / "delinks.txt" if sy.module == "main" else
                base / sy.module / "delinks.txt" if sy.module in ("itcm", "dtcm") else
                base / "overlays" / sy.module / "delinks.txt")
        secs = {}
        if path.exists():
            for line in path.read_text().splitlines():
                if not line.strip():
                    break
                m = re.match(r"\s*(\.\w+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)", line)
                if m:
                    secs[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
        _SECTIONS[sy.module] = secs
    for sec, (lo, hi) in _SECTIONS[sy.module].items():
        if lo <= sy.addr < hi:
            return sec
    return None


_MENTIONS: dict[str, list[Path]] | None = None


def files_mentioning(name: str) -> list[Path]:
    """Every source file under src/ that names `name` (an index built once
    per process)."""
    global _MENTIONS
    if _MENTIONS is None:
        _MENTIONS = {}
        # Data symbols by the config, not by prefix: renamed ones (gAuction)
        # no longer start with data_.
        data = {s.name for s in load_symbols().values() if s.kind != "function"}
        for f in sorted((ROOT / "src").rglob("*.c")):
            for n in set(re.findall(r"\b[A-Za-z_]\w*", f.read_text(errors="replace"))):
                if n in data or n.startswith(("data_", "abs_")):
                    _MENTIONS.setdefault(n, []).append(f)
    return _MENTIONS.get(name, [])


# `extern T name[..];` data (not a function, not already const).# `extern T name[..];` data (not a function, not already const).
EXTERN_DATA_RE = re.compile(r"^(\s*extern\s+)(?!const\b)([^;()=]*?)\b(\w+)\s*((?:\[[^\]]*\])*)\s*;\s*$")


def typedef_names(text: str) -> set[str]:
    """Type names a typedef introduces. `typedef struct {...} S, *PS;` gives S
    and PS; a variable of an unnamed struct type (`struct {...} w;`) is not a
    type name (treating it as one hid w.* accesses from the move rules)."""
    names = set(re.findall(r"typedef\s+[^;{}]*?\b([A-Za-z_]\w*)\s*;", text))
    for m in re.finditer(r"\btypedef\s+(?:struct|union|enum)\b[^;{]*\{", text):
        depth, k = 1, m.end()
        while k < len(text) and depth:
            depth += {"{": 1, "}": -1}.get(text[k], 0)
            k += 1
        tail = text[k:text.find(";", k)] if text.find(";", k) >= 0 else ""
        names |= set(re.findall(r"([A-Za-z_]\w*)\s*(?:,|$)", tail.strip()))
    return names


def volatile_context(text: str) -> bool:
    """Find volatile qualifiers, including the shared and local typedef chains.

    This line model cannot resolve every lvalue's C type. Once a volatile
    type/object is present, keep executable statements fixed rather than
    guessing whether a later bare name or pointer dereference is volatile.
    """
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    return bool(volatile_aliases(text).intersection(re.findall(r"\b\w+\b", text)))


def volatile_aliases(text: str) -> set[str]:
    """`volatile` and every type name whose definition contains it, through
    typedef chains and struct/union bodies (a struct with a volatile member
    is volatile here; `struct tag` names count too)."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", SHARED_TYPES + "\n" + text, flags=re.S)
    defs = [(d, [n]) for d, n in re.findall(r"\btypedef\s+([^;{}]*?)\b([A-Za-z_]\w*)\s*;", text)]
    for m in re.finditer(r"\b(?:typedef\s+)?(?:struct|union)\s*(\w*)\s*\{", text):
        depth, k = 1, m.end()
        while k < len(text) and depth:
            depth += {"{": 1, "}": -1}.get(text[k], 0)
            k += 1
        tail = re.match(r"\s*([^;]*);", text[k:])
        names = [m.group(1)] if m.group(1) else []
        if text[m.start():m.end()].startswith("typedef") and tail:
            names += re.findall(r"[A-Za-z_]\w*", tail.group(1))
        defs.append((text[m.end():k], names))
    aliases = {"volatile"}
    changed = True
    while changed:
        changed = False
        for definition, names in defs:
            if any(n not in aliases for n in names) and aliases.intersection(re.findall(r"\b\w+\b", definition)):
                aliases.update(names)
                changed = True
    return aliases


def _address_taken(code: str) -> list[str]:
    """Names after a unary `&` (address-of): not `&&`, and not a binary `&`
    (one whose left side ends an operand: a name, number, `)` or `]`)."""
    flat = code.replace("&&", "  ")
    out = []
    for m in re.finditer(r"&", flat):
        before = flat[:m.start()].rstrip()
        if before and (before[-1].isalnum() or before[-1] in "_)]"):
            continue  # binary and
        n = re.match(r"\s*\(*\s*([A-Za-z_]\w*)", flat[m.end():])
        if n:
            out.append(n.group(1))
    return out


def escaped_names(text: str, body: list[str]) -> set[str]:
    """Names whose address may be taken in the function body: `&x`, `&(x)`,
    the argument a function-like macro passes where its expansion takes the
    address of that parameter (`&vr`), and every name the expansion itself
    takes the address of (`&cr` on a local the macro names directly),
    wherever the macro is used. A binary `&` in an expansion escapes
    nothing."""
    joined = "\n".join(body)
    out = set(_address_taken(joined))
    flat = re.sub(r"\\\n", " ", text)
    addr_macros = {}
    for m in re.finditer(r"^\s*#\s*define\s+([A-Za-z_]\w*)\(([^)]*)\)(.*)$", flat, re.M):
        params = [x.strip() for x in m.group(2).split(",")]
        taken = set(_address_taken(m.group(3)))
        if taken:
            addr_macros[m.group(1)] = ({k for k, x in enumerate(params) if x in taken},
                                       taken - set(params))
    for name, (slots, free) in addr_macros.items():
        for m in re.finditer(rf"\b{name}\s*\(", joined):
            depth, k = 1, m.end()
            while k < len(joined) and depth:
                depth += {"(": 1, ")": -1}.get(joined[k], 0)
                k += 1
            args = _depth0_split(joined[m.end():k - 1], ",")
            for slot in slots:
                if slot < len(args):
                    out |= set(re.findall(r"[A-Za-z_]\w*", args[slot]))
            out |= free
    return out


def declared_names(stmt: str) -> list[str]:
    b = BUILTIN_TYPE_RE.match(stmt)
    if not (DECL_RE.match(stmt) or b and re.match(r"\s*\**\s*[A-Za-z_]", stmt[b.end():])):
        return []
    rest = stmt[decl_type_end(stmt):]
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
                inf.writes.add(target)
                inf.reads.add(target)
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
                base = lhs.strip("() ")
                if not re.fullmatch(r"[A-Za-z_]\w*(?:\.\w+)*", base):
                    base = base.split(".")[0]
                inf.writes.add(base)
                if op != "=":
                    inf.reads.add(base)
        inf.reads |= _idents(rhs)
        inf.memr |= _has_mem(rhs, locals_)
    if inf.call:
        inf.memr = inf.memw = True
    return inf


def conflict(a: Info, b: Info, allow_store_reorder: bool) -> bool:
    if _overlap(a.writes, b.reads | b.writes) or _overlap(b.writes, a.reads):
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
            end = decl_type_end(s)
            ty, rest = s[:end].rstrip(), s[end:-1]
            indent = l[:len(l) - len(l.lstrip())]
            for d in _depth0_split(rest, ","):
                out.append(f"{indent}{ty} {d.strip()};")
        else:
            out.append(l)
    out += lines[body[1]:]
    return out


PRAGMA_RE = re.compile(r"\s*#pragma\s+(opt_\w+\s+(off|on|reset)|optimization_level\s+\d+)\s*$")


def set_pragmas(lines: list[str], def_idx: int, offs: list[str]) -> tuple[list[str], int]:
    """Replace file-level opt_* and optimization_level pragmas before the
    definition with `offs` (opt_X names turned off, or LEVEL), placed
    where the draft had its first one (else after the last #include, else
    just before the definition)."""
    head = lines[:def_idx]
    first = next((i for i, l in enumerate(head) if PRAGMA_RE.match(l)), None)
    if first is None:
        incs = [i for i, l in enumerate(head) if l.lstrip().startswith("#include")]
        first = incs[-1] + 1 if incs else def_idx
    before = [l for l in head[:first] if not PRAGMA_RE.match(l)]
    after = [l for l in head[first:] if not PRAGMA_RE.match(l)]
    tail = [l for l in lines[def_idx:] if not re.match(r"\s*#pragma\s+opt_\w+\s+reset\s*$", l)]
    levels = [f"#pragma {p}" for p in offs if p.startswith("optimization_level")]
    new_head = before + levels + [f"#pragma {p} off" for p in offs
                                  if not p.startswith("optimization_level")] + after
    return new_head + tail, len(new_head)


def current_pragmas(lines: list[str], def_idx: int) -> list[str]:
    out = []
    for l in lines[:def_idx]:
        m = re.match(r"\s*#pragma\s+(opt_\w+)\s+off\s*$", l) or \
            re.match(r"\s*#pragma\s+(optimization_level\s+\d+)\s*$", l)
        if m and " ".join(m.group(1).split()) not in out:
            out.append(" ".join(m.group(1).split()))
    return out


# --------------------------------------------------------------------------
# Evaluation

def _worker_init(func, outdir, mwcc):
    WORKER.update(func=func, outdir=outdir, mwcc=mwcc, thumb=load_symbols()[func].mode == "thumb")


def _eval_chunk(texts: list[str]) -> list[tuple[str, int, int]]:
    """Score several variants with one compiler process (see match.compile_many)."""
    d = Path(WORKER["outdir"]) / "tmp" / f"w{os.getpid()}"
    d.mkdir(parents=True, exist_ok=True)
    paths = []
    for t in texts:
        p = d / f"{hashlib.sha1(t.encode()).hexdigest()[:16]}.c"
        p.write_text(t)
        paths.append(p)
    objs = compile_many(paths, d, WORKER["mwcc"], WORKER["thumb"])
    out = []
    for p in paths:
        o = objs.get(p)
        if o is None:
            s, dd = 99999, 0
        else:
            try:
                s, dd = score_detail(WORKER["func"], p, WORKER["mwcc"], obj=o)
            except SystemExit:
                s, dd = 99999, 0
            o.unlink(missing_ok=True)
        p.unlink(missing_ok=True)
        out.append((p.stem, s, dd))
    return out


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
    def __init__(self, func: str, outdir: Path, mwcc: str, jobs: int, deadline: float, history: bool = True):
        self.func, self.history = func, history
        self.key = searchhist.toolchain_key(mwcc)
        self.cache: dict[str, tuple[int, int]] = searchhist.load_scores(func, self.key) if history else {}
        self.stored = set(self.cache)  # scored by earlier runs
        self.reused: set[str] = set()
        self.on_batch = None  # called after every evaluated batch (progress checkpoints)
        self.best_raw: tuple[int, int, str | None] = (10 ** 9, 0, None)  # lowest raw score seen
        self.per_compile = 6  # variants per compiler process (match.compile_many)
        self.deadline = deadline
        (outdir / "tmp").mkdir(parents=True, exist_ok=True)
        ctx = multiprocessing.get_context("fork")
        self.pool = ctx.Pool(jobs, _worker_init, (func, str(outdir), mwcc))
        self.jobs = jobs
        self.count = 0

    def time_left(self) -> float:
        return self.deadline - time.monotonic()

    @staticmethod
    def cost(s: int, d: int) -> int:
        return s if s >= 99999 else s + 2 * (abs(d) // 4)

    def many(self, texts: list[str]) -> list[int]:
        keys = [hashlib.sha1(t.encode()).hexdigest()[:16] for t in texts]
        self.reused.update(k for k in keys if k in self.stored)
        todo = list({k: t for k, t in zip(keys, texts) if k not in self.cache}.values())
        per = getattr(self, "per_compile", 1)  # variants per compiler process
        batch_size = max(1, self.jobs * 2 * per)
        for start in range(0, len(todo), batch_size):
            if self.time_left() <= 0:
                break
            batch = todo[start:start + batch_size]
            new = []
            if per > 1:
                chunks = [batch[i:i + per] for i in range(0, len(batch), per)]
                results = [r for rs in self.pool.imap_unordered(_eval_chunk, chunks) for r in rs]
            else:
                results = self.pool.imap_unordered(_eval, batch)
            for h, s, d in results:
                self.cache[h] = (s, d)
                self.count += 1
                new.append((h, s, d))
            if self.history:
                searchhist.save_scores(self.func, self.key, new)
            if getattr(self, "on_batch", None):
                self.on_batch()
        if hasattr(self, "best_raw"):
            for k, t in zip(keys, texts):
                if k in self.cache and self.cache[k][0] < self.best_raw[0]:
                    self.best_raw = (self.cache[k][0], self.cache[k][1], t)
        return [self.cost(*self.cache[k]) if k in self.cache else 10 ** 9 for k in keys]

    def one(self, text: str) -> int:
        return self.many([text])[0]

    def close(self):
        self.pool.terminate()


# --------------------------------------------------------------------------
# Modes

class Search:
    def __init__(self, func, text, ev: Evaluator, allow_store_reorder: bool, log,
                 type_params: bool = False, freeze: set[str] | None = None):
        self.func, self.ev, self.asr, self.log = func, ev, allow_store_reorder, log
        self.type_params, self.freeze = type_params, freeze or set()
        self.focus: set[str] | None = None  # stripped texts of lines order may move
        self.best_text, self.best_cost = text, ev.one(text)
        self.start_cost = self.best_cost
        self.mode = "start"
        self.gains: dict[str, int] = {}  # mode -> cost improvement it found
        self.on_improve = None  # called after every improvement (progress checkpoints)

    def raw(self, text: str) -> tuple[int, int]:
        """(match.py score, size difference in bytes) of an evaluated text."""
        return self.ev.cache.get(searchhist.text_hash(text), (-1, 0))

    def label(self, text: str, cost: int) -> str:
        sc, d = self.raw(text)
        return f"cost {cost} (score {sc}, size {d:+d})"

    def consider(self, text: str, cost: int, what: str):
        if cost < self.best_cost:
            if self.best_cost < 99999:
                self.gains[self.mode] = self.gains.get(self.mode, 0) + self.best_cost - cost
            self.best_text, self.best_cost = text, cost
            self.log(f"  {self.label(text, cost)}  {what}")
            if cost == 0:
                self.ev.deadline = 0  # matched: every mode stops
            if self.on_improve:
                self.on_improve()

    # -- pragma
    def pragma_sets(self, text: str, keep: int) -> list[tuple[int, list[str], str]]:
        src = Source(text, self.func)
        cur = current_pragmas(src.lines, src.def_idx)
        sets = [list(c) for k in range(4) for c in itertools.combinations(PRAGMAS, k)]
        sets.append(cur)
        sets += [cur + [p] for p in PRAGMAS if p not in cur]
        sets += [[q for q in cur if q != p] for p in cur]
        sets += [cur + [p] for p in PRAGMAS_ALONE if p not in cur] + [[p] for p in PRAGMAS_ALONE]
        sets += [s + [LEVEL] for s in sets if not any(q.startswith("optimization_level") for q in s)]
        base = [q for q in cur if not q.startswith("optimization_level")]
        sets += [base + [LEVEL3], [LEVEL3]]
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
    def type_slots(self, text: str, wide: bool = False) -> list[tuple[int, int, int, str, list[str]]]:
        """(line, start, end, current type, replacement types) for every
        declaration the type/wide modes may respell. Pure: no compiling."""
        src = Source(text, self.func)
        lines = src.lines
        body = [strip_comment(l) for l in lines[src.body[0]:src.body[1]]]
        escaped = escaped_names(text, body)
        counts: dict[str, int] = {}
        for l in body:
            for stmt in _depth0_split(l, ";"):
                first = re.match(r"\s*([A-Za-z_]\w*)", stmt)
                if first and first.group(1) in STMT_KEYWORDS:
                    continue  # `return x` is not a declaration of x
                for n in declared_names(stmt.strip()):
                    counts[n] = counts.get(n, 0) + 1
        skip = escaped | self.freeze

        def cands(cur: str, i: int) -> list[str]:
            canon = int_canonical(cur)
            if wide:
                return [t.replace("{E}", f"SEARCH_W{i}") for t in WIDE_TYPES.get(canon, [])
                        if t != " ".join(cur.split())]
            return [t for t in INT_TYPES if t != canon]

        slots = []
        if not wide:
            for i in range(src.def_idx, src.body[0]):
                line = strip_comment(lines[i])
                fpos = line.find(self.func) if i == src.def_idx else -1
                for start, end, spelled in int_spellings(line):
                    if 0 <= fpos and start < fpos:
                        if not self.type_params:
                            continue
                        seg = line[:fpos]  # return type
                        name = None
                    else:
                        a = max(line.rfind(",", 0, start), line.rfind("(", 0, start)) + 1
                        ends = [x for x in (line.find(",", end), line.find(")", end)) if x >= 0]
                        seg = line[a:min(ends) if ends else len(line)]
                        ids = re.findall(r"[A-Za-z_]\w*", seg)
                        name = ids[-1] if ids else None
                    if "*" in seg or "[" in seg or (name is not None and name in skip):
                        continue
                    if self.type_params:
                        slots.append((i, start, end, spelled, cands(spelled, i)))
                    elif int_canonical(spelled) in ("u32", "s32"):
                        slots.append((i, start, end, spelled, list(NARROW_PARAM_TYPES)))
        stack: list[bool] = []  # brace scopes in the body; True = aggregate definition
        for i in range(*src.body):
            s = body[i - src.body[0]]
            m = None if any(stack) else LOCAL_INT_RE.match(s)
            if m and (m.end(1), m.group(1)) not in {(e, t) for _, e, t in int_spellings(s)}:
                m = None  # `long long x`, `unsigned char c`
            if m and s.count(";") == 1 and m.group(2) not in skip and counts.get(m.group(2)) == 1 \
                    and len(declared_names(s.strip().rstrip(";"))) == 1:
                c = cands(m.group(1), i)
                if c:
                    slots.append((i, m.start(1), m.end(1), m.group(1), c))
            for k, ch in enumerate(s):
                if ch == "{":
                    stack.append(bool(re.search(r"\b(struct|union|enum)\b", s[:k])))
                elif ch == "}" and stack:
                    stack.pop()
        return slots

    def types(self, text: str, cost: int, wide: bool = False) -> tuple[str, int]:
        # Only one-name declarations have slots, so also run on a copy with
        # `T a, b;` split one per line (func_02029ef0's `s32 minx, maxx` needed
        # s16 maxx), keeping the split only when a respelling then helps.
        out = self._types(text, cost, wide)
        sp = Source(text, self.func)
        if sp.body_ok and self.ev.time_left() > 0:
            split = "\n".join(split_decls(sp.lines, sp.body))
            if split != text:
                t2, c2 = self._types(split, self.ev.many([split])[0], wide)
                if c2 < out[1] and t2 != split:
                    out = (t2, c2)
        return out

    def _types(self, text: str, cost: int, wide: bool = False) -> tuple[str, int]:
        # Each accepted respelling lowers the cost, so this terminates.
        changed = True
        while changed and self.ev.time_left() > 0:
            changed = False
            for (i, a, b, cur_t, types) in self.type_slots(text, wide):
                if self.ev.time_left() <= 0:
                    break
                lines = text.split("\n")
                cands = []
                for t in types:
                    l2 = lines[:]
                    l2[i] = lines[i][:a] + t + lines[i][b:]
                    cands.append(("\n".join(l2), f"{'wide' if wide else 'type'} line {i + 1}: {cur_t} -> {t}"))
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
        TYPENAMES.update(typedef_names(SHARED_TYPES + "\n" + text))
        src = Source(text, self.func)
        if not src.body_ok:
            return None
        lines = src.lines
        locs = local_names(lines, src.body, params_of(src))
        infos = {i: analyse(lines[i], locs) for i in range(*src.body)}
        # A local whose address is taken is memory: a store through a
        # pointer or a call may reach it.
        escaped = escaped_names(text, [strip_comment(lines[i]) for i in range(*src.body)])
        for info in infos.values():
            if info.reads & escaped:
                info.memr = True
            if info.writes & escaped:
                info.memw = True
        # Only whole statements move: a line that does not end one (a
        # continuation, `if (c)` before a braceless body) and the line after
        # it (that body, the rest of the statement) stay where they are.
        prev_open = False
        for i in range(*src.body):
            code = strip_comment(lines[i]).strip()
            if not code:
                continue
            if prev_open:
                infos[i].barrier = True
            prev_open = not code.startswith("#") and code[-1] not in ";{}:"
            if prev_open:
                infos[i].barrier = True
        if volatile_context(text):
            for i, info in infos.items():
                # Pure declarations have no accesses to duplicate or move.
                # Keep their allocation search; initialized declarations and
                # executable statements may hide volatile accesses by name.
                statement = strip_comment(lines[i])
                literal_arrays = re.sub(r"\[\s*(?:0[xX][\da-fA-F]+|\d+)[uUlL]*\s*\]", "", statement)
                pure_decl = (info.decl and not info.barrier and not info.call
                             and statement.count(";") == 1 and statement.rstrip().endswith(";")
                             and "=" not in statement and "[" not in literal_arrays)
                if info.blank or pure_decl:
                    continue
                info.barrier = True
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
            focus = getattr(self, "focus", None)
            if focus is not None and lines[i].strip() not in focus:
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
        # Permute single-name declarations: `s32 i, j, k;` would otherwise
        # be one unmovable line (func_ov003_02137538 needed j before i).
        orig_text = text
        sp = Source(text, self.func)
        if sp.body_ok:
            text = "\n".join(split_decls(sp.lines, sp.body))
        m = self._model(text)
        if m is None:
            return orig_text, cost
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
            return orig_text, cost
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
        best_t, best_c = orig_text, cost
        for chunk in range(0, len(cands), 64):
            if self.ev.time_left() <= 0:
                break
            cs = self.ev.many(cands[chunk:chunk + 64])
            for t, c in zip(cands[chunk:chunk + 64], cs):
                if c < best_c:
                    best_t, best_c = t, c
                    self.consider(t, c, "declaration order")
        return best_t, best_c


    # -- xray: edits aimed at the register allocator's own what-ifs
    def _decl_before(self, text: str, hi: str, lo: str) -> list[tuple[str, str]]:
        """Move the declaration of `hi` to just before that of `lo` when
        both are plain one-name declarations in the same block (first
        declared = higher vreg number = colored earlier). Multi-name
        declarations are split first."""
        sp = Source(text, self.func)
        if sp.body_ok:
            text = "\n".join(split_decls(sp.lines, sp.body))
        m = self._model(text)
        if m is None:
            return []
        src, lines, infos = m

        def decl_line(name):
            for i in range(*src.body):
                st = strip_comment(lines[i]).strip()
                if infos[i].decl and st.count(";") == 1 and declared_names(st[:-1]) == [name]:
                    return i
            return None
        a, b = decl_line(hi), decl_line(lo)
        if a is None or b is None or a < b:
            return []
        between = "".join(strip_comment(l) for l in lines[b:a])
        if "{" in between or "}" in between or any(conflict(infos[a], infos[k], self.asr) for k in range(b, a)):
            return []
        l2 = lines[:]
        l2.insert(b, l2.pop(a))
        return [("\n".join(l2), f"xray: declare {hi} before {lo}")]

    def xray_variants(self, text: str) -> list[tuple[str, str]]:
        try:
            import xray
            from match import compiler_for
        except Exception:
            return []
        if not shutil.which("clang") or not xray.diagnostic_supported(compiler_for(self.func)):
            return []
        path = self.outdir / "tmp" / "xray.c"
        path.write_text(text)
        try:
            with contextlib.redirect_stdout(io.StringIO()):
                a = xray.analyse(self.func, path, seconds=20)
        except (SystemExit, Exception) as e:
            self.log(f"xray: no analysis ({str(e)[:80]})")
            return []
        p = a["p"]
        out = []
        moves = self.moves(text)
        for left, v, side, u in a["moves"][:6]:
            hi, lo = (v, u) if side == "above" else (u, v)
            kh, kl = xray.kind(p, hi, a["params"]), xray.kind(p, lo, a["params"])
            if kh == "local" and kl == "local":
                out += self._decl_before(text, p.nodes[hi]["name"], p.nodes[lo]["name"])
            # Order moves of the lines that make either value (the first
            # two lines each appears on): a temp is numbered where its
            # value is computed.
            want_lines = set()
            for x in (hi, lo):
                want_lines.update(sorted(a["lines"].get(x, ()))[:2])
            for t, desc in moves:
                mm = re.match(r"move line (\d+) ", desc)
                if mm and int(mm.group(1)) in want_lines:
                    out.append((t, f"xray ({left} left predicted): {desc}"))
        uniq = {}
        for t, d in out:
            uniq.setdefault(t, d)
        return [(t, d) for t, d in uniq.items() if t != text]

    def xray(self, text: str, cost: int, rounds: int = 4) -> tuple[str, int]:
        for _ in range(rounds):
            if self.ev.time_left() <= 0:
                break
            vs = self.xray_variants(text)
            if not vs:
                break
            costs = self.ev.many([t for t, _ in vs])
            j = min(range(len(vs)), key=lambda k: costs[k])
            self.log(f"xray: {len(vs)} targeted variants, best {costs[j]}")
            if costs[j] >= cost:
                break
            text, cost = vs[j][0], costs[j]
            self.consider(text, cost, vs[j][1])
        return text, cost

    # -- mutate: spelling rewrites that keep behaviour
    def _decl_block(self, lines, infos, lo, hi) -> list[int]:
        idx = []
        for i in range(lo, hi):
            if infos[i].blank:
                continue
            if infos[i].decl and not infos[i].barrier:
                idx.append(i)
            else:
                break
        return idx

    def mutations(self, text: str) -> list[tuple[str, str]]:
        m = self._model(text)
        if m is None:
            return []
        src, lines, infos = m
        lo, hi = src.body
        out = []
        decls = self._decl_block(lines, infos, lo, hi)
        indent = "    "
        if decls:
            indent = lines[decls[0]][:len(lines[decls[0]]) - len(lines[decls[0]].lstrip())]
        # 1. an unused local at each position of the declaration block
        positions = [decls[0] + k for k in range(len(decls) + 1)] if decls else [lo]
        for ty in ("s32", "u8"):
            for pos in positions:
                l2 = lines[:pos] + [f"{indent}{ty} dummy_;"] + lines[pos:]
                out.append(("\n".join(l2), f"unused {ty} local at line {pos + 1}"))
        # 2. inline a temp that is assigned once and read on one later line
        params = set(params_of(src))
        locs = local_names(lines, src.body, [])
        body = range(lo, hi)
        for i in body:
            s = strip_comment(lines[i]).strip()
            mm = re.fullmatch(r"([A-Za-z_]\w*)\s*=\s*([^=;][^;]*);", s)
            if not mm or infos[i].barrier or infos[i].call:
                continue
            var, expr = mm.group(1), mm.group(2).strip()
            if var in params or var not in locs or re.search(r"\+\+|--|(?<![=!<>])=(?!=)", expr):
                continue
            pat = re.compile(rf"\b{var}\b")
            uses = [j for j in body if j != i and pat.search(strip_comment(lines[j]))
                    and not infos[j].decl]
            if len(uses) != 1 or uses[0] < i:
                continue
            j = uses[0]
            # the definition must be movable down to the use without crossing anything
            ok = all(not infos[k].barrier and not conflict(infos[i], infos[k], False)
                     for k in range(i + 1, j))
            if not ok or infos[j].barrier and not re.search(r"\b(if|while|return)\b", lines[j]):
                continue
            if re.match(rf"\s*{var}\s*(=[^=]|\+\+|--|[+\-*/%&|^]=)", strip_comment(lines[j]).strip()):
                continue  # the use line also writes var
            l2 = lines[:]
            l2[j] = pat.sub(f"({expr})", lines[j])
            del l2[i]
            out.append(("\n".join(l2), f"inline {var} = {expr[:40]} into line {j + 1}"))
            for d in decls:
                if declared_names(strip_comment(lines[d]).strip().rstrip(";")) == [var] and "=" not in lines[d]:
                    l3 = l2[:d] + l2[d + 1:] if d < i else l2
                    out.append(("\n".join(l3), f"inline {var} into line {j + 1} and drop its declaration"))
        # 3. a duplicate of a store, earlier in its block or right after itself
        for s_i in body:
            a = infos[s_i]
            s_txt = strip_comment(lines[s_i]).strip()
            plain = re.fullmatch(r"[^=;]+[^=!<>+\-*/%&|^]=[^=][^;]*;", s_txt) is not None
            field = bool(a.writes) and all("." in w for w in a.writes) and not _overlap(a.writes, a.reads)
            if a.barrier or a.call or a.memr or a.decl or not plain or not (
                    (a.memw and not a.writes) or (field and not a.memw)):
                continue
            out.append(("\n".join(lines[:s_i + 1] + [lines[s_i]] + lines[s_i + 1:]),
                        f"duplicate store at line {s_i + 1}"))
            k = s_i - 1
            while k >= lo and not infos[k].barrier and not infos[k].decl:
                if not infos[k].blank and conflict(a, infos[k], self.asr):
                    break
                l2 = lines[:k] + [lines[s_i]] + lines[k:]
                out.append(("\n".join(l2), f"copy store line {s_i + 1} to before line {k + 1}"))
                k -= 1
            k = s_i + 1
            while k < hi and not infos[k].barrier:
                if not infos[k].blank and conflict(a, infos[k], self.asr):
                    break
                l2 = lines[:k + 1] + [lines[s_i]] + lines[k + 1:]
                out.append(("\n".join(l2), f"copy store line {s_i + 1} to after line {k + 1}"))
                k += 1
        # 4. a scalar or struct extern declared as an array and indexed [0];
        #    also all of them at once and (3-6 of them) each pair: two
        #    complete globals can share a worst-case alias set, so only
        #    converting both removes the memory edge between them
        #    (func_0210ecf4: either alone 28, both 17;
        #    docs/research/mwccarm-scheduler-memory.md)
        arrays = []
        for i in range(0, src.def_idx):
            mm = re.match(r"^(\s*extern\s+(?:const\s+|volatile\s+)*[A-Za-z_]\w*\s+)([A-Za-z_]\w*)\s*;\s*$", lines[i])
            if mm and re.search(rf"\b{mm.group(2)}\b", "\n".join(lines[lo:hi])):
                arrays.append((i, mm.group(1), mm.group(2)))

        def as_arrays(group):
            l2 = lines[:]
            for i, decl, name in group:
                l2[i] = f"{decl}{name}[];"
                for k in range(lo, hi):
                    l2[k] = re.sub(rf"\b{name}\b(?!\s*\[)", f"{name}[0]", l2[k])
            return ("\n".join(l2), "extern " + ", ".join(n for _, _, n in group) + " as array" +
                    ("s" if len(group) > 1 else ""))
        groups = [[g] for g in arrays]
        if 3 <= len(arrays) <= 6:
            groups += [list(p) for p in itertools.combinations(arrays, 2)]
        if len(arrays) >= 2:
            groups.append(arrays)
        out.extend(as_arrays(g) for g in groups)
        # 5. split an |= / &= constant into two statements
        for i in body:
            mm = re.match(r"^(\s*)(.+?)\s*(\|=|&=)\s*(0x[0-9a-fA-F]+|\d+)\s*;\s*$", lines[i])
            if not mm or infos[i].barrier:
                continue
            c = int(mm.group(4), 0)
            ind, lhs, op = mm.group(1), mm.group(2), mm.group(3)
            if op == "&=":
                c = ~c & 0xffffffff
            seen = set()
            for sh in range(0, 32, 2):
                part = c & (0xff << sh) & 0xffffffff
                rest = c & ~part & 0xffffffff
                if not part or not rest or part in seen:
                    continue
                seen.add(part)
                for x, y in ((part, rest), (rest, part)):
                    vx, vy = (x, y) if op == "|=" else (~x & 0xffffffff, ~y & 0xffffffff)
                    l2 = lines[:i] + [f"{ind}{lhs} {op} {vx:#x};", f"{ind}{lhs} {op} {vy:#x};"] + lines[i + 1:]
                    out.append(("\n".join(l2), f"split {op} constant at line {i + 1}"))
        # 6. fold `v + K` uses into v's single assignment, as one constant
        #    (`v = base + K1; ... v + K ...` -> `v = base + (K1 + K); ... v ...`)
        #    only when base has v's declared type, so the arithmetic is unchanged
        decl_re = r"^\s*((?:const\s+)?[A-Za-z_]\w*(?:\s*\*+)?)\s*{}\s*;"
        whole = "\n".join(lines)

        def type_of(name: str) -> str | None:
            mm = re.search(rf"extern\s+((?:const\s+)?[A-Za-z_]\w*(?:\s*\*+)?)\s*{name}\s*\(", whole)
            if mm is None:
                mm = re.search(rf"((?:const\s+)?[A-Za-z_]\w*(?:\s*\*+)?)\s*\b{name}\s*[;,)=]", whole)
            return " ".join(mm.group(1).split()) if mm else None

        for i in body:
            st = strip_comment(lines[i]).strip()
            mm = re.fullmatch(r"([A-Za-z_]\w*)\s*=\s*([^=;][^;]*);", st)
            if not mm or infos[i].barrier:
                continue
            var, expr = mm.group(1), mm.group(2).strip()
            if var not in locs or var in params:
                continue
            dline = next((j for j in body if re.match(decl_re.format(var), lines[j])), None)
            if dline is None:
                continue
            ty = " ".join(re.match(decl_re.format(var), lines[dline]).group(1).split())
            em = re.fullmatch(r"(.*?)\s*\+\s*(0x[0-9a-fA-F]+|\d+)", expr)
            base, k1 = (em.group(1).strip(), int(em.group(2), 0)) if em else (expr, 0)
            bm = re.fullmatch(r"\(\s*((?:const\s+)?[A-Za-z_]\w*\s*\**)\s*\)\s*[A-Za-z_]\w*", base) or \
                re.fullmatch(r"([A-Za-z_]\w*)\s*\(.*\)", base) or re.fullmatch(r"([A-Za-z_]\w*)", base)
            if bm is None:
                continue
            bty = " ".join(bm.group(1).split()) if base.startswith("(") else type_of(bm.group(1))
            if bty is None or bty.replace(" ", "") != ty.replace(" ", ""):
                continue
            pat = re.compile(rf"\b{var}\b")
            others = [j for j in body if j not in (i, dline) and pat.search(strip_comment(lines[j]))]
            ks, ok = set(), bool(others) and var not in escaped_names(whole, lines[lo:hi])
            for j in others:
                t = strip_comment(lines[j])
                found = re.findall(rf"\b{var}\s*\+\s*(0x[0-9a-fA-F]+|\d+)\b(?!\s*[\[(*/%])", t)
                if len(found) != len(pat.findall(t)) or re.search(rf"&\s*{var}\b", t):
                    ok = False
                    break
                ks.update(int(k, 0) for k in found)
            if not ok or len(ks) != 1:
                continue
            k = ks.pop()
            l2 = lines[:]
            ind = lines[i][:len(lines[i]) - len(lines[i].lstrip())]
            l2[i] = f"{ind}{var} = {base} + {k1 + k:#x};"
            for j in others:
                l2[j] = re.sub(rf"\b{var}\s*\+\s*(0x[0-9a-fA-F]+|\d+)\b", var, l2[j])
            out.append(("\n".join(l2), f"fold +{k:#x} into {var}'s assignment (line {i + 1})"))
        # 7. split `T x = e;` in the top declaration block into `T x;` plus
        #    `x = e;` (right after the block, or in place when it is the last
        #    declaration); join `T x;` with an `x = e;` that directly follows
        #    the block. 15 of 581 small draft->match fixes in git history did
        #    one of these; alone it improved none of the 2026-10-25 drafts
        #    scoring 40 or less (183 candidates), so it stays a cheap extra.
        #    The split moves `e` past the later declarations, so their
        #    initializers must be integer literals: anything else could call,
        #    read x or see a side effect of e in the wrong order.
        if decls:
            last = decls[-1]
            for i in decls:
                st = strip_comment(lines[i]).strip()
                mm = re.fullmatch(r"((?:const\s+|register\s+|unsigned\s+|signed\s+|struct\s+|enum\s+)*"
                                  r"[A-Za-z_]\w*[\s*]+)([A-Za-z_]\w*)\s*=\s*([^;]+);", st)
                if not mm or "," in mm.group(3) or "static" in st or "volatile" in st:
                    continue
                later = [re.search(r"=\s*([^;]+);", strip_comment(lines[j])) for j in decls if j > i]
                if any(m2 and not re.fullmatch(r"-?(0x[0-9a-fA-F]+|\d+)[uUlL]*", m2.group(1).strip())
                       for m2 in later):
                    continue
                ind = lines[i][:len(lines[i]) - len(lines[i].lstrip())]
                ty, var, e = mm.group(1).rstrip(), mm.group(2), mm.group(3).strip()
                l2 = lines[:]
                l2[i] = f"{ind}{ty}{'' if ty.endswith('*') else ' '}{var};"
                l2.insert(last + 1, f"{ind}{var} = {e};")
                out.append(("\n".join(l2), f"split {var}'s initializer after the declarations"))
            nxt = last + 1
            while nxt < hi and infos[nxt].blank:
                nxt += 1
            if nxt < hi:
                st = strip_comment(lines[nxt]).strip()
                mm = re.fullmatch(r"([A-Za-z_]\w*)\s*=\s*([^;=][^;]*);", st)
                if mm:
                    var, e = mm.group(1), mm.group(2).strip()
                    for i in decls:
                        dm = re.fullmatch(rf"((?:const\s+|register\s+|unsigned\s+|signed\s+|struct\s+|enum\s+)*"
                                          rf"[A-Za-z_]\w*[\s*]+){var}\s*;", strip_comment(lines[i]).strip())
                        if dm and not re.search(rf"\b{var}\b", " ".join(lines[i + 1:nxt])) and \
                                not any(re.search(r"=", strip_comment(lines[j])) for j in decls if j > i):
                            ind = lines[i][:len(lines[i]) - len(lines[i].lstrip())]
                            l2 = lines[:]
                            dty = dm.group(1).rstrip()
                            l2[i] = f"{ind}{dty}{'' if dty.endswith('*') else ' '}{var} = {e};"
                            del l2[nxt]
                            out.append(("\n".join(l2), f"join {var}'s first assignment into its declaration"))
        # 8. merge two locals of one type whose live ranges cannot overlap:
        #    every line naming `a` comes before `b = ...;` (b's first line), no
        #    loop or backward goto spans both, neither has its address taken;
        #    b's uses become a and b's declaration goes. The far-big team pilot
        #    (func_020e40bc) closed two size gaps this way by hand.
        out += self._merges(lines, src, decls, locs, params)
        # 9. `const` on extern data the function only reads: a load from a
        #    const object need not stay ordered against stores through
        #    pointers, which changes the schedule (func_020459b0 and
        #    func_ov000_01ffd46c matched this way, rnd 2026-10-26).
        out += self._const_externs(lines, src)
        # 10. a size for an unsized extern array (`T x[];`): mwccarm takes an
        #     access at or past half an object's declared size, and any into
        #     an incomplete array, as maybe-aliased, which orders it after
        #     earlier stores (banjo, func_020eae64: s16 P[54] 95 -> 42). The
        #     size is the gap to the next data symbol, and twice that.
        out += self._sized_externs(lines, src)
        # 11. `A = E; f(.., E, ..);` -> `f(.., A = E, ..);`: the store's
        #     value travels through a copy that coloring deletes, which
        #     makes the block scheduled again after allocation (banjo,
        #     func_ov011_0213f77c: f(8, self->b605 = 6, 1)).
        out += self._fold_assignments(lines, src)
        # 12. inline a once-assigned local whose value is an address or
        #     arithmetic on locals/params into all its uses (trial: 6 drafts
        #     better, func_ov004_0213b74c 27 -> 2).
        out += self._inline_locals(lines, src)
        # 13. commute `a OP b` (trial: 3 drafts better, func_020437f0 38 -> 26);
        #     in a volatile file not where it reorders a volatile access.
        out += self._commutes(lines, src)
        # 14. regroup address arithmetic in element units (codex-a:
        #     func_020c4364 114 -> 49, func_0205691c 36 -> 34, both exact size).
        out += self._reassoc(lines, src)
        # 15. while/for loops tested at the top (ROM has an extra `b` in 14
        #     size/mixed drafts; trial: 3 of them closer).
        out += self._top_test_loops(lines, src)
        return out

    def _split_postinc(self, lines: list[str], src) -> list[tuple[str, str]]:
        """`x[j++] = v;` -> `x[j] = v; j++;` (b954: the index then keeps
        its own vreg instead of an @N live range; func_020f3be4)."""
        out = []
        lo, hi = src.body
        for i in range(lo, hi):
            st = strip_comment(lines[i]).rstrip()
            if not st.endswith(";") or re.match(r"\s*(if|while|for|return|switch)\b", st):
                continue
            for m in re.finditer(r"\[\s*([A-Za-z_]\w*)\s*(\+\+|--)\s*\]", st):
                var = m.group(1)
                if len(re.findall(rf"\b{var}\b", st)) != 1:
                    continue
                ind = lines[i][:len(lines[i]) - len(lines[i].lstrip())]
                l2 = lines[:]
                l2[i] = lines[i][:m.start()] + f"[{var}]" + lines[i][m.end():]
                l2.insert(i + 1, f"{ind}{var}{m.group(2)};")
                out.append(("\n".join(l2), f"split {var}{m.group(2)} out of line {i + 1}"))
        return out

    def _inline_locals(self, lines: list[str], src) -> list[tuple[str, str]]:
        """A local assigned once (`p = E;` or `T p = E;`) from an expression
        without calls or side effects whose names are not assigned again:
        replace every later use with (E) and drop it (several b955/b956
        matches removed element-pointer locals this way)."""
        out = []
        lo, hi = src.body
        body = [strip_comment(l) for l in lines]
        params = set(params_of(src))
        locs = local_names(lines, src.body, list(params))
        for i in range(lo, hi):
            m = re.fullmatch(r"(\s*)(?:(?:const\s+)?[A-Za-z_]\w*[\s*]+)?([A-Za-z_]\w*)\s*=\s*([^=;][^;]*);\s*", body[i])
            if not m:
                continue
            var, expr = m.group(2), m.group(3).strip()
            if "(" in expr and not re.fullmatch(r"\(\s*[A-Za-z_][\w\s*]*\)\s*[^()]*|[^()]*\([^()]*\)[^()]*", expr):
                continue
            if re.search(r"\+\+|--|\b[A-Za-z_]\w*\s*\(", expr.replace("sizeof", "")):
                continue  # calls or side effects
            names = set(re.findall(r"[A-Za-z_]\w*", expr))
            # Only values that a later read cannot see differently: an
            # address (&...), or arithmetic on locals, params and
            # constants. A memory read (->, [], *, a global) moved past
            # stores or calls would be a behaviour change.
            if not expr.startswith("&"):
                if re.search(r"->|\[|(?<![\w)\]])\*", expr) or names - locs - params - TYPENAMES - C_WORDS:
                    continue
            assign = re.compile(rf"\b{var}\b\s*([-+*/%&|^]|<<|>>)?=(?!=)|(\+\+|--)\s*{var}\b|\b{var}\s*(\+\+|--)|&\s*{var}\b")
            if any(assign.search(body[j]) for j in range(lo, hi) if j != i):
                continue
            later = range(i + 1, hi)
            if any(re.search(rf"\b{n}\b\s*([-+*/%&|^]|<<|>>)?=(?!=)|(\+\+|--)\s*{n}\b|\b{n}\s*(\+\+|--)", body[j])
                   for j in later for n in names if n != var):
                continue
            uses = [j for j in later if re.search(rf"\b{var}\b", body[j])]
            if len(uses) < 2:
                continue  # one use: search's inline-temp mutation covers it
            # Every use in the assignment's own block (not after it closes),
            # no label between: each use then runs in the same pass as the
            # assignment, with E's names unchanged (checked above).
            ct = CTypes(lines, src)
            level, ok = 0, True
            for j in range(i, uses[-1] + 1) if not ct.fixed_address(expr) else ():
                level += body[j].count("{") - body[j].count("}")
                if level < 0 or (j > i and re.match(r"\s*(case\b|default\s*:|[A-Za-z_]\w*\s*:(?!:))", body[j])):
                    ok = False
                    break
            if not ok:
                continue
            # The uses read E with E's type instead of var's: they must agree
            # (a u8 local truncates, an int constant in a u32 local
            # compares unsigned, a pointer's type scales arithmetic).
            tv = ct.of(var)
            if tv is None:
                continue
            num = re.fullmatch(r"(-?)\s*(0[xX][0-9a-fA-F]+|\d+)", expr)
            if num:
                v = int(num.group(2), 0) * (-1 if num.group(1) else 1)
                if not (tv in _INT_RANGES and tv != "u32" and _INT_RANGES[tv][0] <= v <= _INT_RANGES[tv][1]):
                    continue
            elif ct.of(expr) != tv:
                continue
            l2 = lines[:]
            lv = re.fullmatch(r"&\s*([A-Za-z_][\w.]*(?:\[[^\[\]]*\])*(?:(?:\.|->)\w+(?:\[[^\[\]]*\])*)*)", expr)
            plain = re.fullmatch(r"[A-Za-z_]\w*|-?(?:0[xX][0-9a-fA-F]+|\d+)", expr)
            for j in uses:
                t = lines[j]
                if lv:  # (&x)->f is x.f
                    t = re.sub(rf"\b{var}\s*->", lv.group(1) + ".", t)
                t = re.sub(rf"\b{var}\b", expr if plain else f"({expr})", t)
                l2[j] = t
            drop = {i} | {d for d in range(lo, i)
                          if re.fullmatch(rf"\s*[A-Za-z_][\w\s*]*\b{var}\s*;\s*", body[d])}
            l2 = [l for k, l in enumerate(l2) if k not in drop]
            out.append(("\n".join(l2), f"inline {var} = {expr[:40]} into {len(uses)} uses"))
        return out

    def _commutes(self, lines: list[str], src) -> list[tuple[str, str]]:
        """`a OP b` -> `b OP a` for a whole expression (between ( = , and
        ) ; ,) with side-effect-free operands and OP in + * & | ^ == !=:
        operand order decides which value the code generator makes first,
        so it moves temps' vreg numbers and compare operand order."""
        opnd = r"(?:[A-Za-z_]\w*(?:(?:\.|->)\w+|\[[^\[\]()]*\])*|0[xX][0-9a-fA-F]+|\d+)"
        pat = re.compile(r"(?<=[(=,?:])(\s*)(" + opnd + r")(\s*)(\+|\*|&(?!&)|\|(?!\|)|\^|==|!=)(\s*)("
                         + opnd + r")(?=\s*[),;?:])")
        out = []
        lo, hi = src.body
        text = "\n".join(lines)
        skip = typedef_names(SHARED_TYPES + "\n" + text) | C_WORDS
        vol = None
        if volatile_context(text):
            aliases = volatile_aliases(text)
            decls = self._declarations(lines, src)

            def access(x):  # a memory read: x.f, x->f, x[i], or a volatile name
                return bool(re.search(r"\.|->|\[", x)) or volatile(x)

            def volatile(x):  # declared with a volatile type, or undeclared
                if re.fullmatch(r"\d+|0[xX][0-9a-fA-F]+", x):
                    return False
                d = decls.get(re.match(r"\w+", x).group(0))
                return d is None or bool(aliases.intersection(re.findall(r"\b\w+\b", d)))

            vol = (access, volatile)
        for i in range(lo, hi):
            line = lines[i]
            for m in pat.finditer(strip_comment(line)):
                a, op, b = m.group(2), m.group(4), m.group(6)
                if a == b or re.fullmatch(r"\d+|0[xX][0-9a-fA-F]+", a) and re.fullmatch(r"\d+|0[xX][0-9a-fA-F]+", b):
                    continue
                if {re.match(r"\w+", a).group(0), re.match(r"\w+", b).group(0)} & skip:
                    continue  # a type name or keyword, not an operand
                if vol and ((vol[1](a) and vol[0](b)) or (vol[1](b) and vol[0](a))):
                    continue  # would reorder a volatile access against another read
                new = line[:m.start(2)] + b + m.group(3) + op + m.group(5) + a + line[m.end(6):]
                l2 = lines[:]
                l2[i] = new
                out.append(("\n".join(l2), f"commute line {i + 1}: {a} {op} {b}"))
        return out

    @staticmethod
    def _plus_terms(e: str) -> list[str]:
        """`e` split at its top-level binary `+` (none: [e])."""
        terms, depth, start = [], 0, 0
        for k, c in enumerate(e):
            if c in "([":
                depth += 1
            elif c in ")]":
                depth -= 1
            elif c == "+" and depth == 0 and k + 1 < len(e) and e[k + 1] not in "+=" and e[k - 1:k] != "+":
                prev = e[:k].rstrip()
                if prev and (prev[-1].isalnum() or prev[-1] in "_)]"):
                    terms.append(e[start:k])
                    start = k + 1
        return [t.strip() for t in terms + [e[start:]]]

    def _reassoc(self, lines: list[str], src) -> list[tuple[str, str]]:
        """Regroup address arithmetic in element units of one pointer type
        (codex-a: func_0205691c 36 -> 34, func_020c4364 114 -> 49, both exact size):
        `P + X + Y` <-> `P + (X + Y)`, `P[X + Y]` -> `(P + X)[Y]`,
        `(P + X)[Y]` -> `P[X + Y]`, and a constant subscript part split at
        the load offset limits, `P[A + K]` -> `(P + A + K1)[K2]` (K2 = K &
        0xff or K & 0xfff). Only when P's pointer type and every term's
        integer type are known (CTypes): no cast is added, so no byte
        offset meets a typed pointer. Each rewrite also comes applied to
        every identical occurrence in the body."""
        ct = CTypes(lines, src)
        lo, hi = src.body
        ints = set(_INT_RANGES)

        def ptr(e):
            t = ct.of(e)
            return bool(t) and t.endswith("*") and not t.startswith("void")

        def num(e):
            m = re.fullmatch(r"(0[xX][0-9a-fA-F]+|\d+)", e.strip())
            return int(m.group(1), 0) if m else None

        found: dict[tuple[str, str], str] = {}  # (old, new) -> description
        base_re = re.compile(r"(\((?:[^()]|\([^()]*\))*\)|[A-Za-z_]\w*(?:(?:\.|->)\w+)*)\s*\[")
        for i in range(lo, hi):
            line = strip_comment(lines[i])
            for m in base_re.finditer(line):
                depth, k = 1, m.end()
                while k < len(line) and depth:
                    depth += {"[": 1, "]": -1}.get(line[k], 0)
                    k += 1
                if depth:
                    continue
                base, sub, old = m.group(1), line[m.end():k - 1], line[m.start():k]
                inner = base[1:-1].strip() if base.startswith("(") else None
                bt = self._plus_terms(inner) if inner is not None else []
                if len(bt) >= 2 and ptr(bt[0]) and all(ct.of(t) in ints for t in bt[1:]) \
                        and ct.of(sub) in ints:  # (P + X)[Y] -> P[X + Y]
                    p0 = bt[0] if re.fullmatch(r"[\w.>-]+|\(.*\)", bt[0]) else f"({bt[0]})"
                    found[(old, f"{p0}[{' + '.join(bt[1:])} + {sub.strip()}]")] = "join"
                if not ptr(base):
                    continue
                terms = self._plus_terms(sub)
                if len(terms) < 2 or any(ct.of(t) not in ints for t in terms):
                    continue
                for j in range(len(terms)):
                    rest = terms[:j] + terms[j + 1:]
                    found[(old, f"({base} + {' + '.join(rest)})[{terms[j]}]")] = "split"
                    kv = num(terms[j])
                    if kv is not None:
                        for mask in (0xff, 0xfff):
                            k2, k1 = kv & mask, kv - (kv & mask)
                            if k1 and k2:
                                found[(old, f"({base} + {' + '.join(rest)} + {k1:#x})[{k2:#x}]")] = "split constant"
            # P + X + Y <-> P + (X + Y) in each argument list, parenthesis and right-hand side
            segs = []
            for m in re.finditer(r"\(", line):
                depth, k = 1, m.end()
                while k < len(line) and depth:
                    depth += {"(": 1, ")": -1}.get(line[k], 0)
                    k += 1
                if not depth:
                    segs += _depth0_split(line[m.end():k - 1], ",")
            rhs = re.match(r"[^=;]*[^=!<>+\-*/%&|^]=(?!=)([^;]*);", line)
            if rhs:
                segs.append(rhs.group(1))
            for seg in segs:
                terms = self._plus_terms(seg.strip())
                if len(terms) < 2 or not ptr(terms[0]):
                    continue
                if len(terms) >= 3 and all(ct.of(t) in ints for t in terms[1:]):
                    found[(seg.strip(), f"{terms[0]} + ({' + '.join(terms[1:])})")] = "group"
                if len(terms) == 2 and terms[1].startswith("(") and terms[1].endswith(")"):
                    sub = self._plus_terms(terms[1][1:-1])
                    if len(sub) >= 2 and all(ct.of(t) in ints for t in sub) and ct._balanced(terms[1][1:-1]):
                        found[(seg.strip(), f"{terms[0]} + {' + '.join(sub)}")] = "ungroup"
        out = []
        for (old, new), kind in found.items():
            if old == new:
                continue
            hits = [i for i in range(lo, hi) if old in lines[i]]
            for i in hits[:1]:
                l2 = lines[:]
                l2[i] = lines[i].replace(old, new, 1)
                out.append(("\n".join(l2), f"reassoc ({kind}) line {i + 1}: {old[:40]} -> {new[:40]}"))
            if len(hits) > 1 or sum(lines[i].count(old) for i in hits) > 1:
                l2 = [l.replace(old, new) if lo <= k < hi else l for k, l in enumerate(lines)]
                out.append(("\n".join(l2), f"reassoc ({kind}) everywhere: {old[:40]} -> {new[:40]}"))
        return out

    def _top_test_loops(self, lines: list[str], src) -> list[tuple[str, str]]:
        """`while (C) { B }` -> `L: if (C) { B goto L; }` and
        `for (I; C; N) { B }` -> `I; L: if (C) { B N; goto L; }`: mwccarm
        rotates a while/for loop to test at the bottom, and the ROM sometimes
        tests at the top and ends with `b` (board, batch 954,
        func_0210337c). Only braced bodies without a `break` or `continue`
        of their own, so every jump keeps its target."""
        text = "\n".join(lines)
        lo = sum(len(l) + 1 for l in lines[:src.body[0]])
        hi = sum(len(l) + 1 for l in lines[:src.body[1]])
        code = re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: " " * len(m.group(0)), text, flags=re.S)
        out = []
        used = set(re.findall(r"\btl\d+\b", text))
        n = 0
        for m in re.finditer(r"\b(while|for)\s*\(", code[lo:hi]):
            start = lo + m.start()
            k, depth = lo + m.end(), 1
            while k < hi and depth:
                depth += {"(": 1, ")": -1}.get(code[k], 0)
                k += 1
            header = code[lo + m.end():k - 1]
            rest = re.match(r"\s*\{", code[k:hi])
            if depth or not rest:
                continue
            if m.group(1) == "while" and re.search(r"\}\s*$", code[lo:start]) and \
                    re.search(r"\bdo\b", code[max(lo, start - 400):start]):
                continue  # possibly the tail of a do-while
            b0 = k + rest.end()
            j, depth = b0, 1
            while j < hi and depth:
                depth += {"{": 1, "}": -1}.get(code[j], 0)
                j += 1
            if depth:
                continue
            body = code[b0:j - 1]
            # break/continue of this loop: not inside a nested loop or switch
            flat = body
            while True:
                nested = re.search(r"\b(while|for|do|switch)\b[^{;]*\{", flat)
                if not nested:
                    break
                q, d = nested.end(), 1
                while q < len(flat) and d:
                    d += {"{": 1, "}": -1}.get(flat[q], 0)
                    q += 1
                flat = flat[:nested.start()] + " " * (q - nested.start()) + flat[q:]
            if re.search(r"\b(break|continue)\b", flat):
                continue
            if m.group(1) == "for":
                parts = _depth0_split(header, ";")
                if len(parts) != 3 or not parts[1].strip():
                    continue
                init, cond, step = (x.strip() for x in parts)
            else:
                init, cond, step = "", header.strip(), ""
            while True:
                n += 1
                label = f"tl{n}"
                if label not in used:
                    break
            ind = re.match(r"[ \t]*", text[text.rfind("\n", 0, start) + 1:]).group(0)
            new = (f"{init};\n{ind}" if init else "") + f"{label}: if ({cond}) {{" + text[b0:j - 1].rstrip() + \
                  (f"\n{ind}    {step};" if step else "") + f"\n{ind}    goto {label};\n{ind}}}"
            out.append((text[:start] + new + text[j:], f"top-test the {m.group(1)} loop at line {text.count(chr(10), 0, start) + 1}"))
        return out

    def _swaps(self, lines: list[str], src) -> list[tuple[str, str]]:
        """Exchange two adjacent independent whole statements (blank and
        comment lines between stay put). The order mode's moves include
        these; trial.py runs them alone (rndskill2's baseline: 2 drafts
        better in 222)."""
        m = self._model("\n".join(lines))
        if m is None:
            return []
        src, lines, infos = m
        lo, hi = src.body
        code = [i for i in range(lo, hi) if not infos[i].blank]
        out = []
        for i, j in zip(code, code[1:]):
            a, b = infos[i], infos[j]
            if a.barrier or b.barrier or conflict(a, b, self.asr):
                continue
            l2 = lines[:]
            l2[i], l2[j] = lines[j], lines[i]
            out.append(("\n".join(l2), f"swap lines {i + 1} and {j + 1}: "
                                       f"{lines[i].strip()[:40]} | {lines[j].strip()[:40]}"))
        return out

    @staticmethod
    def _volatile_expr(e: str, lines: list[str], src) -> bool:
        """True when `e` may touch volatile memory: a volatile type (through
        typedefs and struct bodies) in a cast, in a macro it expands, or in
        the declaration of a name it uses; a name with no declaration counts
        as volatile."""
        text = "\n".join(lines)
        aliases = volatile_aliases(text)
        macros = {}
        for m in re.finditer(r"^\s*#\s*define\s+([A-Za-z_]\w*)(\([^)]*\))?\s*(.*)$",
                             SHARED_TYPES + "\n" + re.sub(r"\\\n", " ", text), re.M):
            macros[m.group(1)] = (m.group(2) or "") + " " + m.group(3)
        words, todo = set(), re.findall(r"[A-Za-z_]\w*", e)
        while todo:
            w = todo.pop()
            if w in words:
                continue
            words.add(w)
            if w in macros:
                todo += re.findall(r"[A-Za-z_]\w*", macros[w])
        if words & aliases:
            return True
        decls = CTypes(lines, src).decls
        skip = typedef_names(SHARED_TYPES + "\n" + text) | C_WORDS | set(macros)
        for w in re.findall(r"[A-Za-z_]\w*", re.sub(r"(?:\.|->)\s*\w+", "", e)):
            if w in skip:
                continue
            if w not in decls or any(aliases & set(re.findall(r"\b\w+\b", d)) for d in decls[w]):
                return True
        return False

    @staticmethod
    def _value_kept(lhs: str, rhs: str, lines: list[str], src) -> bool:
        """True when `(lhs = rhs)` has the value rhs had: rhs is 0, or a
        constant within lhs's type, or of a type whose range lhs's type
        holds (u8 into s32, the same type). Unknown types (CTypes) give
        False."""
        if re.fullmatch(r"0+[uUlL]*|0[xX]0+[uUlL]*", rhs):
            return True
        ct = CTypes(lines, src)
        a = ct.of(lhs)
        if a is None:
            return False
        num = re.fullmatch(r"(-?)\s*(0[xX][0-9a-fA-F]+|\d+)[uUlL]*", rhs)
        if num:
            v = int(num.group(2), 0) * (-1 if num.group(1) else 1)
            return a in _INT_RANGES and _INT_RANGES[a][0] <= v <= _INT_RANGES[a][1]
        b = ct.of(rhs)
        if b is None:
            return False
        if a == b:
            return True
        return (a in _INT_RANGES and b in _INT_RANGES and _INT_RANGES[a][0] <= _INT_RANGES[b][0]
                and _INT_RANGES[b][1] <= _INT_RANGES[a][1])

    @staticmethod
    def _declarations(lines: list[str], src) -> dict[str, str]:
        """Declaration text of each name declared in the file (file-scope and
        body declarations) or the function's parameter list."""
        out: dict[str, str] = {}
        for l in lines:
            for stmt in _depth0_split(strip_comment(l), ";"):
                for n in declared_names(stmt.strip()):
                    out.setdefault(n, stmt)
        sig = " ".join(lines[src.def_idx:src.body[0]])
        inner = sig[sig.find("(") + 1:sig.rfind(")")] if "(" in sig else ""
        for part in _depth0_split(inner, ","):
            n = re.search(r"([A-Za-z_]\w*)\s*(\[[^\]]*\])*\s*$", part)
            if n:
                out[n.group(1)] = part
        return out

    def _fold_assignments(self, lines: list[str], src) -> list[tuple[str, str]]:
        """`A = E;` followed by a line that uses E: the assignment moves into
        that use as `(A = E)` (the board's `f(.., A = E, ..)` folds). Only
        where it keeps the program's meaning: the next line is an
        expression statement, `if`, `switch` or `return` (not a loop
        test), the use is evaluated unconditionally (no `&&`, `||` or `?`
        before it), the line does not otherwise read or write A or assign
        anything, and the only calls in it are the ones the use is an
        argument of (another call could observe the store)."""
        out = []
        lo, hi = src.body
        for i in range(lo, hi - 1):
            m = re.fullmatch(r"(\s*)([^=;]*[^=!<>+\-*/%&|^])=([^=;][^;]*);", strip_comment(lines[i]).rstrip())
            if not m:
                continue
            lhs, rhs = m.group(2).strip(), m.group(3).strip()
            if not rhs or "(" in rhs or "++" in rhs or "--" in rhs:
                continue
            nxt = strip_comment(lines[i + 1])
            if re.match(r"\s*(while|for|do|else|case|default)\b|\s*\w+\s*:(?!:)", nxt) or not nxt.rstrip().endswith((";", "{", ")")):
                continue
            pat = re.compile(r"(?<![\w.>])" + re.escape(rhs) + r"(?![\w(\[])")
            k = pat.search(nxt)
            if not k or "(" not in nxt[:k.start()] or lines[i + 1][k.start():k.end()] != rhs:
                continue  # only as an argument or inside an expression after a call paren
            # The full expression holding the use: an if/switch condition,
            # else the statement. What follows it (a braceless if body) runs
            # after the store either way.
            end = len(nxt)
            c = re.match(r"\s*(if|switch)\s*\(", nxt)
            if c:
                depth = 0
                for p in range(c.end() - 1, len(nxt)):
                    depth += {"(": 1, ")": -1}.get(nxt[p], 0)
                    if depth == 0:
                        end = p + 1
                        break
                if k.end() > end:
                    continue
            before, after = nxt[:k.start()], nxt[k.end():end]
            # `X = <use>`: one leading assignment, whose store comes after
            # the use either way (the board's chained `X = A = 0`).
            head = re.match(r"(\s*)([^=;()]*(?:\([^()]*\)[^=;()]*)*[^=!<>+\-*/%&|^])=(?!=)", before)
            if head and not c:
                x = head.group(2).strip()
                if re.search(rf"(?<![\w.>]){re.escape(lhs)}(?![\w(\[])", x) or \
                        re.search(rf"(?<![\w.>]){re.escape(x)}(?![\w(\[])", lhs):
                    continue
                before = before[head.end():]
            if re.search(r"&&|\|\||\?", before):
                continue  # the use may not be evaluated
            rest = before + " @ " + after
            if re.search(r"(?<![=!<>])=(?!=)|\+\+|--|[-+*/%&|^]=|<<=|>>=", rest.replace("==", "  ").replace("!=", "  ")
                         .replace("<=", "  ").replace(">=", "  ")):
                continue  # another assignment in the line
            if re.search(r"(?<![\w.>])" + re.escape(lhs) + r"(?![\w(\[])", rest):
                continue  # the line reads A too: order would change
            depth, enclosing = 0, set()
            for p in range(k.start() - 1, -1, -1):  # calls whose argument list holds the use
                c = nxt[p]
                if c == ")":
                    depth += 1
                elif c == "(":
                    if depth:
                        depth -= 1
                    else:
                        call = re.search(r"([A-Za-z_]\w*)\s*$", nxt[:p])
                        if call:
                            enclosing.add(p)
            calls = [c.end() - 1 for c in re.finditer(r"\b(?!(?:if|switch|return|sizeof)\b)[A-Za-z_]\w*\s*\(", nxt[:end])]
            if any(c not in enclosing for c in calls) or "(*" in nxt[:end]:
                continue  # another call could see A before or after the store
            if self._volatile_expr(lhs, lines, src) or self._volatile_expr(rhs, lines, src):
                continue  # mwccarm reads a volatile A back for (A = E); a volatile E is read once, not twice
            if not self._value_kept(lhs, rhs, lines, src):
                continue  # (A = E) has A's type: it must hold every value of E
            l2 = lines[:]
            l2[i + 1] = lines[i + 1][:k.start()] + f"({lhs} = {rhs})" + lines[i + 1][k.end():]
            del l2[i]
            out.append(("\n".join(l2), f"fold '{lhs} = {rhs}' into line {i + 2}"))
        return out

    def _sized_externs(self, lines: list[str], src) -> list[tuple[str, str]]:
        out = []
        for i in range(src.def_idx):
            m = UNSIZED_EXTERN_RE.match(strip_comment(lines[i]))
            if not m:
                continue
            ty, name = m.group(2).split(), m.group(3)
            size = SCALAR_SIZES.get(ty[-1]) if ty else None
            gap = data_gap(name)
            if not size or not gap or gap % size:
                continue
            n = gap // size
            # Never smaller than what the function itself reaches: labels
            # after a table can be aliases inside it (codex-b, func_02031dbc:
            # the gap gave s16[2048], the code indexes 0..8191).
            acc: list = []
            need = self._extern_reach(lines, src, name, size, accesses=acc)
            typed = self._extern_reach(lines, src, name, size, types=True)
            # mwccarm-rnd: a constant load or store at byte b, width w of a
            # global is treated as maybe-aliased when the declared size is
            # below 2b + w (the alias builder adds the retained offset and
            # the displacement, both b; 0x559803, check 0x559536). Each such
            # access flips at that size: try both sides of every threshold.
            flips = set()
            for b, w in acc:
                t = 2 * b + w
                flips.update({(t - 1) // size, -(-t // size)})
            near = sorted((k for k in flips if k >= max(need, 1) and k not in (n, 2 * n)), key=lambda k: abs(k - n))
            for k in near[:12]:
                l2 = lines[:]
                l2[i] = lines[i].replace(f"{name}[]", f"{name}[{k}]", 1)
                out.append(("\n".join(l2), f"size {name}[{k}]: moves the alias threshold (accesses at byte b "
                                           f"may alias when 2b + width > {k * size}); "
                                           f"check it against the ROM's index range"))
            for k in (n, 2 * n):
                if k < need:
                    continue
                l2 = lines[:]
                l2[i] = lines[i].replace(f"{name}[]", f"{name}[{k}]", 1)
                note = (f"; its subscripts can reach {typed} elements (masks, casts, types)" if k < typed else "")
                out.append(("\n".join(l2), f"size {name}[{k}] from the symbol gap ({gap:#x} bytes){note}: "
                                           f"check it against the ROM's index range"))
        return out

    @staticmethod
    def _extern_reach(lines: list[str], src, name: str, size: int, types: bool = False,
                      accesses: list | None = None) -> int:
        """Elements of `name` (element size `size`) the function reaches at
        least: the largest value each subscript `name[E]` (or `name + E`,
        `((T *)name)[E]`) can take, from constants, casts, masks, shifts and
        the locals' declared types or earlier plain assignments
        (`idx = (u16)ang >> 4; name[idx * 2 + 1]` reaches 8191). With
        `accesses` (a list), each constant load or store of `name` is
        appended to it as (byte offset, width)."""
        lo, hi = src.body
        body = [strip_comment(l) for l in lines]
        names = {name} | {a.group(1) for l in lines for a in
                          [re.match(rf"\s*#\s*define\s+([A-Za-z_]\w*)\s+\(?\s*{name}\s*\)?\s*$", l)] if a}
        alt = "|".join(sorted(names))
        need = 0
        # Struct views: ((T *)name)->f.g[C], ((T *)name)[C].f, and #define
        # aliases of the cast. The compiler gives each field's end offset.
        casts = [(r"\(\s*\(\s*(?:(?:const|volatile)\s+)*(\w+)\s*\*\s*\)\s*\b(?:" + alt + r")\b\s*\)", None)]
        for l in lines:
            d = re.match(r"\s*#\s*define\s+([A-Za-z_]\w*)\s+\(\s*\(\s*(?:(?:const|volatile)\s+)*(\w+)\s*\*\s*\)"
                         rf"\s*\(?\s*(?:{alt})\s*\)?\s*\)\s*$", l)
            if d:
                casts.append((rf"\b{d.group(1)}\b", d.group(2)))
        # Object-like macros the body uses are scanned as extra lines after it.
        used = set(re.findall(r"[A-Za-z_]\w*", "\n".join(body[lo:hi])))
        body = body + [d.group(2) for l in lines[:src.def_idx]
                       for d in [re.match(r"\s*#\s*define\s+([A-Za-z_]\w*)\s+(.*)$", strip_comment(l))]
                       if d and d.group(1) in used]
        scan = list(range(lo, hi)) + list(range(len(lines), len(body)))
        probes = []
        for j in scan:
            for pat, ty in casts:
                for m in re.finditer(pat + r"((?:\s*(?:->|\.)\s*\w+|\s*\[[^\[\]]*\])+)", body[j]):
                    t = ty or m.group(1)
                    if t in SCALAR_SIZES:
                        continue  # scalar views are handled below
                    chain = re.sub(r"\s+", "", m.group(m.lastindex))
                    if not re.match(r"->|\[", chain):
                        continue
                    chain = re.sub(r"\[([^\[\]]*)\]", lambda x: f"[{_upper(x.group(1), body, j, lo, 0, False) or 0}]",
                                   chain)
                    probes.append((t, chain))
        if probes:
            # A field's end; for a bitfield (no address) its enclosing
            # aggregate's end, where its storage lies.
            def end(t, chain):
                if not chain:
                    return f"sizeof({t})"
                return f"(unsigned)&(((({t} *)0)){chain}) + sizeof(((({t} *)0)){chain})"
            prefix, mwcc = "\n".join(lines[:src.def_idx]), compiler_for(src.func)
            probes = sorted(set(probes))
            got = _probe_sizes(prefix, [end(t, c) for t, c in probes], mwcc)
            retry = [(t, re.sub(r"(->|\.)\w+$", "", c)) for t, c in probes if got[end(t, c)] is None]
            if retry:
                got.update(_probe_sizes(prefix, [end(t, c) for t, c in retry], mwcc))
            vals = [v for v in got.values() if v]
            if vals:
                need = max(need, -(-max(vals) // size))
            if accesses is not None:
                fields = [(t, c) for t, c in probes if got.get(end(t, c))]
                starts = _probe_sizes(prefix, [f"(unsigned)&(((({t} *)0)){c}) + 1" for t, c in fields], mwcc)
                widths = _probe_sizes(prefix, [f"sizeof(((({t} *)0)){c})" for t, c in fields], mwcc)
                for t, c in fields:
                    b, w = starts[f"(unsigned)&(((({t} *)0)){c}) + 1"], widths[f"sizeof(((({t} *)0)){c})"]
                    if b and w and w in (1, 2, 4):
                        accesses.append((b - 1, w))
        for j in scan:
            for m in re.finditer(rf"(\(\s*\(\s*(?:const\s+)?(\w+)\s*\*\s*\)\s*)?\b(?:{alt})\b(\s*\)\s*)?\s*(\[|\+)", body[j]):
                view = m.group(1) and m.group(3)  # ((T *)name)[..]; ((T *)name[..]) casts the element
                k = m.end()
                if m.group(4) == "[":
                    depth = 1
                    while k < len(body[j]) and depth:
                        depth += {"[": 1, "]": -1}.get(body[j][k], 0)
                        k += 1
                    expr = body[j][m.end():k - 1]
                else:
                    e = re.match(r"\s*((?:\([^()]*\)|[\w\s*])+)", body[j][k:])
                    expr = e.group(1) if e else ""
                top = _upper(expr, body, j, lo, 4, types)
                if top is None:
                    continue
                w = SCALAR_SIZES.get(m.group(2)) if view else size
                if w:
                    need = max(need, -(-(top + 1) * w // size))
                    if accesses is not None and m.group(4) == "[" and not types and w in (1, 2, 4):
                        accesses.append((top * w, w))
        return need

    def _written_elsewhere(self, name: str, func: str) -> bool:
        """True when any other source file in src/ writes `name` (the same
        checks as for the draft: assignment, increment, address taken,
        decay into a writable use). Reads in one function do not make data
        read-only; matched code shows CodeWarrior keeps initialized tables
        and strings in .data, so the section alone does not decide."""
        for f in files_mentioning(name):
            other = f.name.split(".")[0]
            if other == func:
                continue
            text = f.read_text(errors="replace")
            try:
                src = Source(text, other)
            except StopIteration:
                return True  # cannot read the file: assume it writes
            lines = text.split("\n")
            body = "\n".join(strip_comment(l) for l in lines[src.body[0]:src.body[1]]) if src.body_ok \
                else "\n".join(strip_comment(l) for l in lines)
            if (re.search(rf"\b{name}\b\s*(\[[^\]]*\]|\.\w+|->\w+)*\s*([-+*/%&|^]|<<|>>)?=(?!=)", body)
                    or re.search(rf"(\+\+|--)\s*{name}\b|\b{name}\b[^;]*?(\+\+|--)", body)
                    or re.search(rf"&\s*{name}\b", body)
                    or (src.body_ok and self._escapes(name, body, lines, src))):
                return True
        return False

    @staticmethod
    def _escapes(name: str, body: str, lines: list[str], src) -> bool:
        """True when `name` is used other than by reading an element or field
        (`name[i]`, `name.f`, `name->f`): an array decays to a pointer the
        code can write through (codex-b: memset destinations and callee
        output buffers in func_ov000_01ffaf78). A bare use, also with a
        cast or `+ k`, is allowed only as a call argument whose parameter
        the callee's prototype in the draft declares `const T *`; an
        unknown prototype counts as writing."""
        decl = next((strip_comment(l) for l in lines[:src.def_idx]
                     if re.match(rf"\s*extern\b[^;()]*\b{name}\s*(\[|;)", strip_comment(l))), "")
        if not re.search(rf"(\*\s*{name}\b|\b{name}\s*\[)", decl):
            return False  # a scalar or struct: a bare use reads it
        locs = CTypes(lines, src).decls
        protos = {}
        for l in lines[:src.def_idx]:
            m = re.match(r"\s*(?:extern\s+)?[\w\s*]+?\b([A-Za-z_]\w*)\s*\(([^()]*)\)\s*;", strip_comment(l))
            if m:
                protos[m.group(1)] = [a.strip() for a in m.group(2).split(",")]
        for m in re.finditer(rf"\b{name}\b", body):
            if re.match(r"\s*(\[|\.|->)", body[m.end():]):
                continue  # an element or field: the write check above covers it
            if re.search(r"sizeof\s*\(?\s*$", body[:m.start()]):
                continue
            if re.search(r"\(\s*const\b[^()]*\*\s*\)\s*\(?\s*$", body[:m.start()]):
                continue  # cast to a const pointer
            a = re.search(r"([A-Za-z_]\w*)\s*=\s*(?:\([^()]*\)\s*)?$", body[:m.start()])
            if a and re.match(r"\s*(?:[-+]\s*\w+\s*)?;", body[m.end():]) and \
                    any(re.search(rf"\bconst\b[^;*]*\*\s*{a.group(1)}\b", d) for d in locs.get(a.group(1), ())):
                continue  # copied into a const pointer local
            # Walk out through grouping parens: under a dereference the use
            # yields a value (a read unless that lvalue is assigned); a call
            # paren makes it an argument; the statement level means the
            # pointer itself flows somewhere.
            k, derefed = m.start(), False
            while True:
                depth, commas = 0, 0
                k -= 1
                while k >= 0:
                    c = body[k]
                    if c in ")]":
                        depth += 1
                    elif c in "([":
                        if depth == 0:
                            break
                        depth -= 1
                    elif c == "," and depth == 0:
                        commas += 1
                    elif c in ";{}" and depth == 0:
                        break
                    k -= 1
                if k < 0 or body[k] in ";{}":
                    if derefed:
                        break
                    return True
                if body[k] == "[":
                    break  # an index: a value
                close, d = k, 0
                for e in range(k, len(body)):
                    d += {"(": 1, ")": -1}.get(body[e], 0)
                    if d == 0:
                        close = e
                        break
                before = body[:k].rstrip()
                after = body[close + 1:].lstrip()
                if re.match(r"(\[|->)", after) or re.search(r"(^|[^\w)\]\s])\s*\*\s*(\([^()]*\)\s*)?$", body[:k]):
                    derefed = True
                    deref_end = close
                call = re.search(r"([A-Za-z_]\w*)\s*$", before)
                if call and call.group(1) not in STMT_KEYWORDS and not derefed:
                    params = protos.get(call.group(1))
                    if not params or commas >= len(params) or not re.search(r"\bconst\b[^*]*\*", params[commas]):
                        return True
                    break
                if call and call.group(1) in STMT_KEYWORDS:
                    if derefed:
                        break
                    return True
                if derefed:
                    rest = re.sub(r"^(\[[^\[\]]*\]|->\s*\w+|\.\s*\w+|\s)+", "", body[deref_end + 1:])
                    if re.match(r"(<<|>>|[-+*/%&|^])?=(?!=)|\+\+|--", rest):
                        return True  # the dereferenced lvalue is written
                    break
        return False

    def _const_externs(self, lines: list[str], src) -> list[tuple[str, str]]:
        body = "\n".join(strip_comment(l) for l in lines[src.body[0]:src.body[1]])
        idx = []
        for i in range(src.def_idx):
            m = EXTERN_DATA_RE.match(strip_comment(lines[i]))
            if not m:
                continue
            name = m.group(3)
            if not re.search(rf"\b{name}\b", body) or data_section(name) not in (".rodata", ".data"):
                continue  # .bss (uninitialized) or unknown: not const data
            written = (re.search(rf"\b{name}\b\s*(\[[^\]]*\]|\.\w+|->\w+)*\s*([-+*/%&|^]|<<|>>)?=(?!=)", body)
                       or re.search(rf"(\+\+|--)\s*{name}\b|\b{name}\b[^;]*?(\+\+|--)", body)
                       or re.search(rf"&\s*{name}\b", body)
                       or self._escapes(name, body, lines, src))
            if not written and (data_section(name) == ".rodata" or not self._written_elsewhere(name, src.func)):
                idx.append(i)
        out = []
        for i in idx:
            l2 = lines[:]
            l2[i] = re.sub(r"\bextern\s+", "extern const ", lines[i], count=1)
            out.append(("\n".join(l2), f"const on line {i + 1}: {lines[i].strip()[:50]}"))
        if len(idx) > 1:
            l2 = lines[:]
            for i in idx:
                l2[i] = re.sub(r"\bextern\s+", "extern const ", lines[i], count=1)
            out.append(("\n".join(l2), f"const on all {len(idx)} read-only externs"))
        return out

    @staticmethod
    def _loop_end(body: dict, j: int, hi: int, blocks: list) -> int:
        """Last line of the loop whose keyword is on line j: the closing brace of
        its body when the body is a block (`{` on line j after the header, or
        on a later line), else, conservatively, the end of the function."""
        m = re.search(r"\b(for|while|do)\b", body[j])
        k, col = j, m.end()
        if m.group(1) != "do":  # skip the parenthesised header, possibly multi-line
            depth, found = 0, False
            while k < hi and not found:
                text = body[k]
                for i in range(col if k == j else 0, len(text)):
                    if text[i] == "(":
                        depth += 1
                    elif text[i] == ")":
                        depth -= 1
                        if depth == 0:
                            col, found = i + 1, True
                            break
                if not found:
                    k += 1
            if not found:
                return hi
        while k < hi:
            t = (body[k][col:] if k == j or col else body[k]).strip()
            if t:
                if t.startswith("{"):
                    return min((e for o, e in blocks if o == k), default=hi)
                return hi  # unbraced body (or a do-while tail): be conservative
            k, col = k + 1, 0
        return hi

    def _merges(self, lines, src, decls, locs, params, limit: int = 40) -> list[tuple[str, str]]:
        """Merge-locals candidates, per block: two locals declared at the top of
        the same { } block, same type, b declared without an initializer; every
        line naming a (after the declarations) precedes b's first line, which
        assigns b; no loop or backward goto spans both; neither is address-taken
        or redeclared in an inner block. A frozen b only merges into a frozen a:
        type mode could otherwise narrow the survivor that now holds b's values."""
        lo, hi = src.body
        body = {j: strip_comment(lines[j]) for j in range(lo - 1, hi + 1)}
        escaped = escaped_names("\n".join(lines), [body[j] for j in range(lo, hi)])
        decl_re = re.compile(r"^\s*((?:unsigned\s+|signed\s+|struct\s+|enum\s+)*[A-Za-z_]\w*(?:\s*\*+)?)"
                             r"\s*([A-Za-z_]\w*)\s*(=[^;]*)?;\s*$")
        # blocks: (open line, close line); the function body is one of them
        blocks, stack = [], []
        for j in range(lo - 1, hi + 1):
            for ch in body[j]:
                if ch == "{":
                    stack.append(j)
                elif ch == "}" and stack:
                    blocks.append((stack.pop(), j))
        loops = []
        for j in range(lo, hi):
            if re.search(r"\b(for|while|do)\b", body[j]):
                loops.append((j, self._loop_end(body, j, hi, blocks)))
        labels = {m.group(1): j for j in range(lo, hi) for m in [re.match(r"\s*([A-Za-z_]\w*)\s*:(?!:)", body[j])]
                  if m and m.group(1) != "default"}
        loops += [(labels[g], j) for j in range(lo, hi) for g in re.findall(r"\bgoto\s+([A-Za-z_]\w*)", body[j])
                  if g in labels and labels[g] <= j]
        cands = []
        for o, e in blocks:
            if o < lo - 1:
                continue
            ds = {}
            j = o + 1
            while j < e and (not body[j].strip() or decl_re.match(body[j])):
                m = decl_re.match(body[j])
                if m and m.group(1).split()[0] not in ("return", "goto"):
                    ds[m.group(2)] = (j, " ".join(m.group(1).split()), m.group(3) is not None)
                j += 1
            first_stmt = j
            uses = {}
            for v in ds:
                pat = re.compile(rf"\b{re.escape(v)}\b")
                inner_redecl = any(decl_re.match(body[k]) and decl_re.match(body[k]).group(2) == v
                                   for k in range(first_stmt, e))
                if v in escaped or v in params or inner_redecl:
                    continue
                uses[v] = [k for k in range(first_stmt, e) if pat.search(body[k])]
            for a, ua in uses.items():
                for b, ub in uses.items():
                    if a == b or not ua or not ub or ds[b][2]:
                        continue
                    frozen = getattr(self, "freeze", set())
                    if b in frozen and a not in frozen:
                        continue
                    if ds[a][1].replace(" ", "") != ds[b][1].replace(" ", ""):
                        continue
                    a_last, b_first = max(ua), min(ub)
                    if a_last >= b_first or not re.match(rf"\s*{re.escape(b)}\s*=(?!=)", body[b_first]):
                        continue
                    # Only loops inside this block can carry a value of a into b's range;
                    # locals of a block inside a loop start afresh each iteration.
                    # A loop that starts inside this block (its end clamped to the
                    # block's end; unknown ends are taken as the function's end).
                    if any(o < s0 < e and s0 <= a_last and b_first <= min(e0, e) for s0, e0 in loops):
                        continue
                    cands.append((b_first - a_last, a, b, ds[b][0], first_stmt, e))
        out = []
        for _, a, b, db, fs, e in sorted(cands)[:limit]:
            l2 = lines[:]
            for k in range(fs, e):
                l2[k] = re.sub(rf"\b{re.escape(b)}\b", a, l2[k])
            del l2[db]
            out.append(("\n".join(l2), f"merge local {b} into {a} (line {db + 1})"))
        return out

    # -- roles: which variable holds each value (tools/cflow.py)
    def roles(self, text: str, cost: int, batch: int = 8) -> tuple[str, int]:
        """Simulated annealing over which variable holds each web (one
        variable's definitions and the uses they reach), the top-level
        declaration order, statement order, and block declarations hoisted
        to the top. A web may take another variable, or a new one, that
        cflow.Model.can_hold allows (same type; an integer type its values
        fit, with u32 only where signedness cannot matter; another pointer
        type, with casts) when no web that variable holds interferes with
        it, so every variant means the same. Macros are expanded first so
        each expansion's temps can differ (banjo's batch 1009 annealer:
        func_02087060, 85 -> 0)."""
        import cflow
        import math

        def build(t):
            """Analysis of text t: a dict, or None."""
            try:
                sp = Source(t, self.func)
                if sp.body_ok:
                    t = "\n".join(split_decls(sp.lines, sp.body))
                m = cflow.Model(t, self.func)
                top = [m.vars[v].name for v in m.top_vars()]
            except (cflow.Unsupported, ValueError, IndexError, KeyError, StopIteration) as e:
                build.err = str(e)
                return None
            holders = {}
            for v in m.vars:
                words = v.type.split()
                if not (v.array or v.escaped or "volatile" in words or "static" in words):
                    holders.setdefault(v.name, v)
            conflicts = {w: set() for w in range(len(m.webs))}
            for pair in m.interfere:
                x, y = tuple(pair)
                conflicts[x].add(y)
                conflicts[y].add(x)
            real = m.real_webs()
            return {"m": m, "text": t, "holders": holders, "conflicts": conflicts,
                    "movable": m.movable(), "assign": {w: m.web_var(w).name for w in real},
                    "order": list(top), "fresh": {}, "hold": {}}
        build.err = ""
        origin = {}     # generated local -> the draft variable its first value came from
        try:
            base = cflow.expand_macros(text, self.func)
        except cflow.Unsupported as e:
            self.log(f"roles: not analysed ({str(e)[:80]})")
            return text, cost
        ctx = build(base)
        if ctx is None:
            self.log(f"roles: not analysed ({build.err[:80]})")
            return text, cost

        def type_of(c, name):
            return c["fresh"].get(name) or c["holders"][name].type

        # a pointer held in a variable of another pointer type needs casts at
        # every use; on by SEARCH_ROLES_POINTERS=any (banjo's func_02087060
        # used one), off by default (func_ov004_02137fec reached the same 5
        # without)
        same_ptr = os.environ.get("SEARCH_ROLES_POINTERS") != "any"

        def holds(c, w, ty):
            key = (w, ty)
            if key not in c["hold"]:
                src_t = c["m"].web_var(w).type
                if same_ptr and "*" in src_t.split() and ty != src_t:
                    c["hold"][key] = False      # no pointer held as another type (no casts)
                else:
                    c["hold"][key] = c["m"].can_hold(w, ty)
            return c["hold"][key]

        def targets(c, assign, fresh, w):
            m = c["m"]
            out = []
            for name in set(assign.values()) | set(fresh) | set(c["holders"]):
                if name == assign[w]:
                    continue
                if name in fresh:
                    ty = fresh[name]
                else:
                    v = c["holders"].get(name)
                    if v is None or not m.in_scope(w, v):
                        continue
                    ty = v.type
                if not holds(c, w, ty):
                    continue
                if any(n == name and o in c["conflicts"][w] for o, n in assign.items()):
                    continue
                out.append(name)
            return out

        def render(c, assign, order, fresh):
            m = c["m"]
            changed = {w: n for w, n in assign.items() if n != m.web_var(w).name}
            types = {n: v.type for n, v in c["holders"].items()}
            return m.emit(changed, order, fresh, types)

        def propose(c, cur_text):
            """(text, what, new state or None to rebuild from text)."""
            m = c["m"]
            assign, order, fresh = dict(c["assign"]), list(c["order"]), dict(c["fresh"])
            r = random.random()
            if r < 0.12 and c["movable"]:
                # every movable web one variable holds, to one other variable
                src = random.choice(sorted({assign[w] for w in c["movable"]}))
                group = [w for w in c["movable"] if assign[w] == src]
                common = None
                for w in group:
                    ts = set(targets(c, assign, fresh, w))
                    common = ts if common is None else common & ts
                common = sorted((common or set()) - {src})
                if not common:
                    return None
                name = random.choice(common)
                for w in group:
                    assign[w] = name
                what = f"all of {src}'s webs -> {name}"
            elif r < 0.6 and c["movable"]:
                w = random.choice(c["movable"])
                ts = targets(c, assign, fresh, w)
                # holders that need casts (another pointer type) are tried less often
                src_t = m.web_var(w).type
                plain = [n for n in ts if "*" not in src_t.split() or
                         (fresh.get(n) or c["holders"][n].type) == src_t]
                if plain and len(plain) < len(ts) and random.random() < 0.75:
                    ts = plain
                if random.random() < 0.15 or not ts:
                    # named after the variable the value came from: i2, e2, ...
                    stem = re.sub(r"\d+$", "", m.web_var(w).name) or "v"
                    k = 2
                    while f"{stem}{k}" in fresh or f"{stem}{k}" in c["holders"] or \
                            f"{stem}{k}" in assign.values():
                        k += 1
                    name = f"{stem}{k}"
                    src_name = m.web_var(w).name
                    origin.setdefault(name, origin.get(src_name, src_name))
                    own = m.web_var(w).type
                    # a new pointer local takes the value's own type (no casts);
                    # a new integer local any type that holds its values
                    kinds = [own] if "*" in own.split() else \
                        sorted({v.type for v in c["holders"].values() if holds(c, w, v.type)} | {own})
                    fresh[name] = random.choice(kinds)
                    order.insert(random.randrange(len(order) + 1), name)
                else:
                    name = random.choice(ts)
                assign[w] = name
                what = f"web {w} ({m.web_var(w).name}) -> {name} ({type_of({'fresh': fresh, 'holders': c['holders']}, name)})"
            elif r < 0.78 and len(order) > 1:
                i, j = random.sample(range(len(order)), 2)
                if r < 0.7:
                    order[i], order[j] = order[j], order[i]
                    what = f"swap declarations {order[j]}, {order[i]}"
                else:
                    order.insert(j, order.pop(i))
                    what = f"move declaration {order[j]}"
                inits = m.init_names()
                if [n for n in order if n in set(inits)] != inits:
                    return None     # an initializer may read a variable declared above it
            elif r < 0.84:
                if "moves" not in c:
                    c["moves"] = self.moves(cur_text)
                if not c["moves"]:
                    return None
                t2, w2 = random.choice(c["moves"])
                return t2, "order: " + w2, None
            else:
                # hoist or sink from the current text, which carries the accepted renames
                if c.get("cur_model", (None,))[0] != cur_text:
                    try:
                        c["cur_model"] = (cur_text, cflow.Model(cur_text, self.func))
                    except (cflow.Unsupported, ValueError, IndexError, KeyError):
                        return None
                mm = c["cur_model"][1]
                if r >= 0.92:
                    sk = mm.sinkable()
                    if not sk:
                        return None
                    vid, k = random.choice(sk)
                    merge = random.random() < 0.5
                    try:
                        t2 = mm.sink(vid, k, merge)
                    except (cflow.Unsupported, ValueError, IndexError):
                        return None
                    return t2, f"declare {mm.vars[vid].name} in its block" + (" with its first value" if merge else ""), None
                hs = mm.hoistable()
                if not hs:
                    return None
                vid = random.choice(hs)
                v = mm.vars[vid]
                names = {x.name for x in mm.vars}
                name = v.name if sum(1 for x in mm.vars if x.name == v.name) == 1 else \
                    next(f"{v.name}{k}" for k in range(1, 99) if f"{v.name}{k}" not in names)
                try:
                    t2 = mm.hoist(vid, name)
                except cflow.Unsupported:
                    return None
                return t2, f"hoist {v.name} to the top", None
            for name in [n for n in fresh if n not in assign.values()]:
                del fresh[name]
                order.remove(name)
            return render(c, assign, order, fresh), what, (assign, order, fresh)

        cur_text = render(ctx, ctx["assign"], ctx["order"], ctx["fresh"])
        cur_cost = self.ev.one(cur_text)
        self.consider(cur_text, cur_cost, "roles: macros expanded, one declaration per name")
        best_cost = cur_cost
        t0 = max(3.0, 0.15 * cur_cost)
        began, budget = time.monotonic(), max(1.0, self.ev.time_left())
        self.log(f"roles: {len(ctx['assign'])} webs, {len(ctx['movable'])} movable, "
                 f"{len(ctx['m'].interfere)} interfering pairs, {len(ctx['m'].hoistable())} hoistable; "
                 f"start {cur_cost}")
        reserve = min(15.0, 0.05 * budget)     # for the tidy compile below
        while self.ev.time_left() > reserve and best_cost > 0:
            frac = min(1.0, (time.monotonic() - began) / budget)
            temp = t0 * (1 - frac) + 0.3 * frac
            props = [p for p in (propose(ctx, cur_text) for _ in range(batch)) if p is not None]
            if not props:
                break
            costs = self.ev.many([p[0] for p in props])
            k = min(range(len(props)), key=lambda i: costs[i])
            c = costs[k]
            if c <= cur_cost or random.random() < math.exp((cur_cost - c) / temp):
                t2, what, st = props[k]
                if st is None:
                    nc = build(t2)
                    if nc is None:
                        continue
                    ctx = nc
                else:
                    ctx["assign"], ctx["order"], ctx["fresh"] = st
                    ctx.pop("moves", None)
                cur_text, cur_cost = t2, c
                if c < best_cost:
                    best_cost = c
                    self.consider(t2, c, "roles: " + what)
        # tidy the best: drop every top-level local nothing uses (all at once;
        # one at a time can shift the numbering where all together does not)
        best = self.best_text
        tidy = unused_locals_removed(best, self.func)
        if tidy != best:
            c = self.ev.one(tidy)
            if c <= self.best_cost:
                self.best_text, self.best_cost = tidy, c
                self.log(f"  {self.label(tidy, c)}  roles: unused declarations removed")
        # give generated locals back the draft's names where those are free
        named = draft_names_restored(self.best_text, self.func, origin)
        if named != self.best_text:
            c = self.ev.one(named)
            if c <= self.best_cost:
                self.best_text, self.best_cost = named, c
                self.log(f"  {self.label(named, c)}  roles: draft names restored")
        return self.best_text, self.best_cost

    def mutate(self, text: str, cost: int, rounds: int = 3) -> tuple[str, int]:
        """Try every single rewrite; keep strict improvements, and run a
        short order climb on the best few even when they score worse alone."""
        for _ in range(rounds):
            if self.ev.time_left() <= 0:
                break
            ms = self.mutations(text)
            if not ms:
                break
            costs = self.ev.many([m[0] for m in ms])
            ranked = sorted(zip(costs, range(len(ms))))
            improved = False
            for c, k in ranked[:3]:
                if self.ev.time_left() <= 0:
                    break
                t2, c2 = ms[k][0], c
                self.consider(t2, c2, ms[k][1])
                t3, c3 = self.order(t2, c2, plateau=5, pairs=40)
                if c3 < cost:
                    text, cost, improved = t3, c3, True
                    break
            if not improved:
                break
        return text, cost

def focus_lines(func: str, text: str, outdir: Path, mwcc: str, window: int) -> set[str]:
    """Stripped texts of the lines within `window` of a line whose code differs."""
    import srclines
    syms = load_symbols()
    f = outdir / "tmp" / "focus.c"
    f.write_text(text)
    try:
        ok, by_line, _, _ = srclines.attribute(func, f, mwcc)
        if ok:
            return set()
    finally:
        f.unlink(missing_ok=True)
    lines = text.split("\n")
    flagged = set(by_line) - {0}
    out = set()
    for ln in flagged:
        for k in range(max(1, ln - window), min(len(lines), ln + window) + 1):
            if lines[k - 1].strip():
                out.add(lines[k - 1].strip())
    return out


# --------------------------------------------------------------------------

def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func")
    ap.add_argument("--src")
    ap.add_argument("--modes", default="pragma,type,wide,order,decl,xray,mutate")
    ap.add_argument("--time", type=float, default=600)
    ap.add_argument("-j", "--jobs", type=int, default=2)
    ap.add_argument("--allow-store-reorder", action="store_true")
    ap.add_argument("--type-params", action="store_true",
                    help="type mode respells non-pointer parameters to any int type and return types (default: 32-bit params narrowed only)")
    ap.add_argument("--freeze", default="", help="comma-separated locals/params type and wide never respell")
    ap.add_argument("--keep", type=int, default=3, help="pragma sets to search under (default 3)")
    ap.add_argument("--out")
    ap.add_argument("--seed", type=int, default=None,
                    help="default: 1 + earlier runs on this exact draft")
    ap.add_argument("--history", action="store_true", help="list earlier runs on FUNC and exit")
    ap.add_argument("--no-history", action="store_true", help="neither read nor write the shared history")
    ap.add_argument("--focus", type=int, nargs="?", const=3, default=None, metavar="W",
                    help="order moves only lines within W (default 3) of lines with differing code")
    ap.add_argument("--per-compile", type=int, default=6,
                    help="variants compiled per mwccarm process (default 6; 1 = one process each)")
    ap.add_argument("--progress-interval", type=float, default=30,
                    help="seconds between best.c/progress.json checkpoints (default 30)")
    a = ap.parse_args(argv)
    syms = load_symbols()
    if a.func not in syms:
        sys.exit(f"unknown symbol {a.func}")
    if a.func in asm_functions():
        sys.exit(f"{a.func} is listed in tools/asm_functions.txt (hand-written assembly): not searched")
    if a.history:
        rs = searchhist.runs(a.func)
        for r in rs:
            print(f"draft {r['draft']}  {searchhist.describe(r)}")
        print(f"{len(rs)} earlier run(s) of {a.func}")
        return 0
    src_path = Path(a.src) if a.src else source_path(syms[a.func])
    text = src_path.read_text()
    draft = searchhist.text_hash(text)
    prev = [] if a.no_history else [r for r in searchhist.runs(a.func) if r["draft"] == draft]
    for r in prev:
        print(f"this exact draft was searched before: {searchhist.describe(r)}", flush=True)
    seed = a.seed if a.seed is not None else 1 + len(prev)
    random.seed(seed)
    started = time.monotonic()
    outdir = Path(a.out) if a.out else ROOT / "build/search" / a.func
    outdir.mkdir(parents=True, exist_ok=True)
    mwcc = compiler_for(a.func)
    modes = a.modes.split(",")
    ev = Evaluator(a.func, outdir, mwcc, a.jobs, time.monotonic() + a.time, not a.no_history)
    ev.per_compile = max(1, a.per_compile)
    log = lambda s: print(s, flush=True)
    try:
        s = Search(a.func, text, ev, a.allow_store_reorder, log, a.type_params,
                   {n for n in a.freeze.split(",") if n})
        s.outdir = outdir
        log(f"{a.func}: start {s.label(text, s.best_cost)}")
        last = [0.0]

        def checkpoint(state: str = "running", force: bool = False):
            if not force and time.monotonic() - last[0] < a.progress_interval:
                return
            last[0] = time.monotonic()
            sc, d = s.raw(s.best_text)
            ssc, sd = s.raw(text)
            info = {"func": a.func, "state": state, "src": str(src_path), "draft": draft,
                    "best_hash": searchhist.text_hash(s.best_text), "score": sc, "size_diff": d,
                    "cost": s.best_cost, "start_score": ssc, "start_size_diff": sd,
                    "start_cost": s.start_cost, "elapsed": int(time.monotonic() - started),
                    "evaluated": ev.count, "reused": len(ev.reused), "mode": s.mode,
                    "modes": ",".join(modes), "seed": seed, "toolchain": ev.key, "gains": s.gains,
                    "runtime": searchhist.runtime_ids(mwcc)}
            files = [("best.c", s.best_text)]
            rs, rd, rt = ev.best_raw
            if rt is not None:
                info.update(raw_best_score=rs, raw_best_size_diff=rd, raw_best_hash=searchhist.text_hash(rt))
                files.append(("best_raw.c", rt))
            files.append(("progress.json", json.dumps(info, indent=1) + "\n"))
            for name, body in files:
                tmp = outdir / f".{name}.tmp"
                tmp.write_text(body)
                os.replace(tmp, outdir / name)

        s.on_improve = lambda: checkpoint(force=True)
        if a.focus is not None:
            s.focus = focus_lines(a.func, text, outdir, mwcc, a.focus)
            n_body = sum(1 for l in text.split("\n") if l.strip())
            log(f"focus: order moves limited to {len(s.focus)} distinct line texts (of {n_body} non-blank lines)")
        ev.on_batch = checkpoint
        checkpoint(force=True)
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
            s.mode = "pragma"
            starts = [(c, p, t) for c, p, t in s.pragma_sets(base, a.keep)]
        else:
            starts = [(ev.one(base), None, base)]
        final = ev.deadline
        for n, (c, prag, t) in enumerate(starts):
            if time.monotonic() >= final or s.best_cost == 0:
                break
            # Share the remaining time between the remaining pragma sets.
            ev.deadline = time.monotonic() + (final - time.monotonic()) / (len(starts) - n)
            log(f"under pragmas {prag if prag is not None else '(as given)'}: {c}")
            if "type" in modes:
                s.mode = "type"
                t, c = s.types(t, c)
            if "wide" in modes:
                s.mode = "wide"
                t, c = s.types(t, c, wide=True)
            if "order" in modes:
                s.mode = "order"
                t, c = s.order(t, c)
            if "decl" in modes:
                s.mode = "decl"
                t, c = s.decl(t, c)
            if "xray" in modes:
                s.mode = "xray"
                t, c = s.xray(t, c)
            if "mutate" in modes:
                s.mode = "mutate"
                t, c = s.mutate(t, c)
            if "roles" in modes:
                s.mode = "roles"
                t, c = s.roles(t, c)
            if "type" in modes and "order" in modes and ev.time_left() > 0:
                s.mode = "type"
                t, c = s.types(t, c)
            if s.best_cost == 0:
                break
            ev.deadline = final
    finally:
        ev.close()
    best = outdir / "best.c"
    s.mode = "done"
    checkpoint("done", force=True)
    for f in (outdir / "tmp").glob("*.c"):
        f.unlink()
    print(f"evaluated {ev.count} variants ({len(ev.reused)} more reused from earlier runs)")
    if not a.no_history:
        searchhist.add_run(a.func, draft=draft, modes=",".join(modes), seconds=int(time.monotonic() - started),
                           seed=seed, start=s.start_cost, best=s.best_cost, new=ev.count,
                           cached=len(ev.reused), best_hash=searchhist.text_hash(s.best_text), key=ev.key,
                           best_score=s.raw(s.best_text)[0],
                           gains=",".join(f"{k}:{v}" for k, v in s.gains.items()),
                           runtime=searchhist.runtime_ids(mwcc))
    print(f"best {s.label(s.best_text, s.best_cost)} -> {best}")
    narrowed = narrowed_params(text, s.best_text, a.func)
    if narrowed and s.best_cost:
        print(f"note: best.c narrows parameter(s) {', '.join(narrowed)}; callers may pass wider values "
              "(a behaviour change unless the ROM's code shows it is narrow)")
    narrow = narrowed_locals(text, s.best_text, a.func)
    if narrow and s.best_cost:
        print(f"note: best.c narrows local(s) {', '.join(narrow)}; check every value assigned to them "
              "fits, or the lower score may come from a truncation")
    flipped = signedness_reaches(text, s.best_text, a.func)
    if flipped and s.best_cost:
        print(f"note: best.c changes the signedness of {', '.join(flipped)}, used with /, %, >> or a "
              "comparison: the usual arithmetic conversions can change results even for values that fit "
              "both types; read those lines")
    if s.best_text != text:
        sys.stdout.writelines(difflib.unified_diff(text.splitlines(True), s.best_text.splitlines(True),
                                                   str(src_path), str(best)))
    return 0 if s.best_cost == 0 else 1


if __name__ == "__main__":
    # Searches run for many minutes beside landings and one-off checks; at a
    # lower priority they leave the CPU to those first (FFTA2_NICE=0: normal).
    try:
        os.nice(int(os.environ.get("FFTA2_NICE", "10")))
    except OSError:
        pass  # already at or near the lowest priority (a niced parent shell)
    sys.exit(main(sys.argv[1:]))
