#!/usr/bin/env python3
"""Find the virtual-register numbering that gives a draft the ROM's
registers, and turn it into a spec to write source against.

For a draft whose instructions are right but whose registers differ, the
allocator's result is a function of the interference graph and the order
(numbering) of the virtual registers. xray.py dumps the graph; this tool
re-colours it offline (xray.simulate) under other numberings.

    renumber.py check FUNC [SRC]
        Does the offline model reproduce the compiler's real colours for
        this source? Per colouring pass: agreement n/N, push order, the
        first disagreement. EVERYTHING BELOW IS ONLY TRUSTWORTHY WHEN THE
        PASS IT USES IS EXACT (search and spec repeat the check and say so).
    renumber.py search FUNC [SRC] [--moves 1|2] [--pass N] [--limit K] [--seconds S]
        Move one vreg to another position in the numbering (--moves 2:
        pairs of moves, pruned: pairs of improving single moves, then
        every second move after the best few first moves), simulate, and
        count the vregs whose colour differs from the ROM's register.
        Prints the best K results (default 10) and a "stack": improving
        single moves added greedily (several independent loops need one
        move each). Capped at S seconds (default 120); says when it stopped
        early.
    renumber.py spec FUNC [SRC] --apply v12=5[,v9=20] [--pass N] [--changed]
    search and spec also take --want v209=r6[,..] (the ROM's register for a
        value, set by hand when the vote is missing or wrong) and
        --ignore v209[,..] (don't care).
        For that numbering (vN or a unique variable name = the number it
        gets; fractions sit between two vregs; paste the --apply string
        search prints): the predicted colour table in colouring order
        (--changed: only rows that change or differ from the ROM), and
        the ordering constraints in source terms: which value must be
        numbered before/after which, the range of positions that keeps
        the result, and the lever for each.

FUNC's draft comes from match.py's source_path; SRC overrides it. mwccarm
2.0/sp1p5 only (the compiler xray.py patches).

Reading the output
  ROM registers are xray's votes: for each vreg, the ROM's register at the
  instructions that align with ours. A vreg counts only when its votes
  are unanimous; no vote or a split vote is "don't care" (the counts are
  printed). A split vote means either that the ROM keeps what is one value
  here in two registers (a copy, another statement order: structural), or
  that an aligned instruction has its operands the other way round (a
  mirrored compare). When only split votes are left, search lists the
  colour combinations one move reaches and how many aligned operands each
  agrees with; for a mirrored instruction that numbering is still needed,
  with the source change that mirrors it.
  A unanimous vote can still be wrong where the ROM orders instructions
  differently (the alignment pairs another instruction): look for one-vote
  vregs next to split ones, check them in match.py check, and correct them
  with --want/--ignore.
  `left N` is the number of voted vregs still in another register.
  A move reads `vA up, above vB: number A AFTER B` (vA gets a number just
  above vB's: its value is created later) or `vA down, below vB: number A
  BEFORE B`. A temp is named by the instruction that sets it and the
  source line xray attributes it to. `stack:` is several single moves
  that together leave the fewest differences. Vregs are numbered,
  low to high: params, @N webs, cross-block locals (first declared
  highest), code generator temps in code order. Within a simplify sweep
  the higher number is coloured earlier.
  `~` marks a result that needed a spill pick the dump has no costs for,
  or left a vreg without a register: unreliable, ranked last.
  Predictions assume the edit only renumbers: same instructions, same
  overlaps, same spill set. A source change that also moves a statement
  or changes a lifetime needs `check` and `search` again on the new file.
"""
from __future__ import annotations
import argparse
import contextlib
import io
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import xray  # noqa: E402

VERSION = "2.0/sp1p5"
LEVERS = """levers that move a number (docs/matching-guide.md, "Register swap ..."; docs/research/mwcc-regalloc.md):
  - cross-block locals are numbered in reverse declaration order: declare A before B to number A after B
  - temps (and locals used within one block) are numbered in code order: the first appearance of the
    expression decides; compute it earlier/later, or split/merge the expression so its parts appear in the
    wanted order (`dr = a * b >> 12; ...; r = dr + (p & 0x1f);`)
  - a named local for a temp gives it a local's number (below every temp); under `#pragma opt_propagation off`
    when the compiler would propagate it away; a conversion at the use makes a local a temp again
  - a block-scoped declaration (`{ s32 t = ...; }`) or inlining the local into its one use turns a
    cross-block local into a temp numbered where it is computed
  - a param is numbered first: carry it in a local to renumber it; a later live range of a local is an @N web
    numbered below every named local: give that range its own variable"""


# -- loading -------------------------------------------------------------------

def load(func: str, src: "Path | None"):
    """Compile through xray. Returns (path, passes, final)."""
    from match import compiler_for
    version = compiler_for(func)
    if version != VERSION:
        sys.exit(f"renumber: {func} is built with mwccarm {version}; this tool models {VERSION} only "
                 "(xray's dump hook and colour model are for that compiler)")
    if src is not None:
        src = Path(src).resolve()
        if not src.exists():
            sys.exit(f"renumber: no such file {src}")
    with contextlib.redirect_stdout(io.StringIO()):
        path, sym, ps, final, _ = xray.run(func, src, all_passes=True)
    return Path(path), src, ps, final


def pick_pass(ps: list, n: "int | None"):
    if n is None:
        return len(ps) - 1, ps[-1]
    if not 0 <= n < len(ps):
        sys.exit(f"renumber: --pass {n}: this compile has passes 0..{len(ps) - 1}")
    return n, ps[n]


def sim(p, number=None):
    """(push order coloured-first, colours, unreliable?)"""
    xray.simulate.uncosted = False
    order, col = xray.simulate(p, number or None)
    bad = bool(xray.simulate.uncosted) or any(c == -1 for c in col.values())
    xray.simulate.uncosted = False
    return order, col, bad


def check_pass(p) -> dict:
    """Compare the model with the compiler's colours on one pass."""
    order, col, _ = sim(p)
    actual = {v: c for v, (c, f) in p.color.items()}
    excluded = [v for v, n in p.nodes.items() if n["flags"] & 4]
    agree = [v for v in col if actual.get(v) == col[v]]
    first = next((v for v in order if actual.get(v) != col[v]), None)
    missing = sorted(v for v in actual if v not in col and not p.nodes.get(v, {}).get("flags", 0) & 4)
    push = [v for v in p.push if v in col]
    order_ok = push == order
    exact = len(agree) == len(col) and order_ok and not missing
    return dict(n=len(agree), N=len(col), excluded=len(excluded), first=first, order_ok=order_ok,
                missing=missing, exact=exact, col=col, actual=actual, order=order)


def check_line(i: int, p, r: dict) -> str:
    s = (f"pass {i} (class {p.cls}, round {p.round}, K={p.k}): {r['n']}/{r['N']} colours agree, "
         f"push order {'same' if r['order_ok'] else 'DIFFERS'}, {r['excluded']} spilled vregs not coloured")
    if r["exact"]:
        return s + ": EXACT"
    if r["first"] is not None:
        v = r["first"]
        s += (f"\n  first disagreement (colouring order): v{v} {p.nodes[v]['name']}: compiler "
              f"{xray.rname(r['actual'].get(v, -1))}, model {xray.rname(r['col'][v])}")
    if r["missing"]:
        s += f"\n  coloured by the compiler but not modelled: " + ", ".join(f"v{v}" for v in r["missing"][:8])
    return s + "\n  NOT EXACT"


def wanted(votes: dict) -> "tuple[dict, dict]":
    """(vreg -> ROM register for unanimous votes, vreg -> votes for split ones)."""
    want, split = {}, {}
    for v, c in votes.items():
        if len(c) == 1:
            want[v] = next(iter(c))
        elif c:
            split[v] = dict(c)
    return want, split


def left_of(col: dict, want: dict) -> list:
    return [v for v, r in want.items() if col.get(v) != r]


class Ctx:
    """One compile: the pass, the ROM's wanted colours and source text."""

    def __init__(self, func: str, src: "Path | None", npass: "int | None", want: str = "", ignore: str = ""):
        self.func = func
        self.path, self.src, self.ps, self.final = load(func, src)
        self.ipass, self.p = pick_pass(self.ps, npass)
        p = self.p
        self.chk = check_pass(p)
        with contextlib.redirect_stdout(io.StringIO()):
            votes, self.npairs, self.nseen, self.lines = xray.rom_votes(func, self.src, p, self.final)
        self.votes = votes
        self.ptrline = dict(getattr(xray.rom_votes, "ptrline", {}))
        ours = getattr(xray.rom_votes, "texts", ([], []))[1]
        self.ptrtext = {q[0]: t for q, t in zip(self.final.pcode, ours)}
        self.want, self.split = wanted(votes)
        self.forced = 0
        for x in filter(None, ignore.split(",")):   # --ignore: declared don't-care
            v = xray.resolve_vreg(p, x.strip())
            self.want.pop(v, None)
            self.split.pop(v, None)
            self.forced += 1
        for e in filter(None, want.split(",")):     # --want: the ROM register by hand (value identity)
            x, r = e.split("=")
            v = xray.resolve_vreg(p, x.strip())
            if r.strip() not in xray.REG_NUM:
                sys.exit(f"renumber: --want {e!r}: no register {r!r}")
            self.want[v] = xray.REG_NUM[r.strip()]
            self.split.pop(v, None)
            self.votes.setdefault(v, {})
            self.forced += 1
        self.text = self.path.read_text().splitlines()
        self.params = xray.param_names("\n".join(self.text), func)
        self.consts = xray.constants(p)
        self.info = {}
        xray.simulate(p, info=self.info)
        self.sim_nodes = sorted(self.chk["col"])
        self.virt = [v for v in self.sim_nodes if v >= p.nreal]
        self.base_col = self.chk["col"]
        self.base_left = left_of(self.base_col, self.want)
        self._defline = None

    def header(self) -> str:
        p, c = self.p, self.chk
        out = [f"{self.func}: {self.path}", check_line(self.ipass, p, c)]
        if not c["exact"]:
            out.append("WARNING: the model does not reproduce this compile; nothing below can be trusted.")
        if self.ipass != len(self.ps) - 1:
            out.append("note: not the last pass; ROM votes map the final code and may miss vregs here.")
        novote = [v for v in self.virt if v not in self.votes]
        out.append(f"ROM votes: {len(self.want)} vregs with a unanimous ROM register, {len(self.split)} split "
                   f"(don't care), {len(novote)} without a vote (don't care); "
                   f"{len(self.base_left)} voted vreg(s) in another register now"
                   + (f" ({self.forced} set by --want/--ignore)" if self.forced else ""))
        for v, c2 in sorted(self.split.items()):
            out.append(f"  split vote: {self.describe(v)} is {xray.rname(self.base_col.get(v, -1))}; ROM "
                       + ", ".join(f"{xray.rname(r)} x{n}" for r, n in sorted(c2.items(), key=lambda t: -t[1]))
                       + f" (lines {', '.join(map(str, sorted(self.lines.get(v, []))))})")
        return "\n".join(out)

    def def_line(self, v: int):
        if self._defline is None:
            self._defline, self._deftext = {}, {}
            p = self.p
            for ptr in p.order:
                ln = self.ptrline.get(ptr)
                for a in p.pcode[ptr]:
                    if a[0] == 0 and a[1] == p.cls and a[2] & 2 and a[3] >= p.nreal:
                        if ln:
                            self._defline.setdefault(a[3], ln)
                        if ptr in self.ptrtext:
                            self._deftext.setdefault(a[3], " ".join(self.ptrtext[ptr].split()))
        ln = self._defline.get(v)
        if ln is None and self.lines.get(v):
            ln = min(self.lines[v])
        return ln

    def describe(self, v: int) -> str:
        p = self.p
        if v < p.nreal:
            return xray.rname(v)
        name = p.nodes[v]["name"]
        k = xray.kind(p, v, self.params)
        if k in ("param", "local"):
            return f"`{name}` (v{v}, {k})"
        ln = self.def_line(v)
        what = "constant/address temp" if v in self.consts else ("@N web " + name if k == "frontend" else "temp")
        ins = self._deftext.get(v)
        ins = f", set by `{ins}`" if ins else ""
        if ln and isinstance(ln, int) and 0 < ln <= len(self.text):
            t = " ".join(self.text[ln - 1].split())
            return f"v{v} ({what}{ins}, line {ln}: `{t[:60]}`)"
        return f"v{v} ({what}{ins})"


# -- moves ---------------------------------------------------------------------

def eff(number: dict, v: int) -> float:
    return number.get(v, v)


def key_at(ctx: Ctx, number: dict, v: int, side: str, u: int) -> "tuple[float, int]":
    """The scan key that puts v just below/above u given the moves in
    `number`, and the slot (index among the other vregs) it lands in."""
    rest = sorted((x for x in ctx.sim_nodes if x != v), key=lambda x: eff(number, x))
    i = rest.index(u)
    slot = i if side == "below" else i + 1
    return key_slot(number, rest, slot), slot


def key_slot(number: dict, rest: list, slot: int) -> float:
    if slot <= 0:
        return eff(number, rest[0]) - 1
    if slot >= len(rest):
        return eff(number, rest[-1]) + 1
    return (eff(number, rest[slot - 1]) + eff(number, rest[slot])) / 2


def cur_slot(ctx: Ctx, number: dict, v: int) -> int:
    k = eff(number, v)
    return sum(1 for x in ctx.sim_nodes if x != v and eff(number, x) < k)


def neighbours(ctx: Ctx, v: int) -> set:
    col = ctx.base_col
    return {u for u in ctx.p.nodes[v]["adj"] if u in col and u >= ctx.p.nreal}


def candidates(ctx: Ctx, number: dict, bad: list) -> list:
    """(v, side, u) single moves from the state `number`: movers are the
    mismatched vregs and their interference neighbours; positions are the
    gaps next to each neighbour of the mover and each mismatched vreg
    (crossing anything else changes nothing in the competition)."""
    movers = list(bad)
    seen = set(bad)
    for v in bad:
        for u in sorted(neighbours(ctx, v)):
            if u not in seen:
                seen.add(u)
                movers.append(u)
    out = []
    for v in movers:
        here = cur_slot(ctx, number, v)
        rest = sorted((x for x in ctx.sim_nodes if x != v), key=lambda x: eff(number, x))
        idx = {x: i for i, x in enumerate(rest)}
        slots = {}
        for u in sorted((neighbours(ctx, v) | set(bad)) - {v}):
            for side, s in (("below", idx[u]), ("above", idx[u] + 1)):
                if s != here and s not in slots:
                    slots[s] = (side, u)
        for s, (side, u) in sorted(slots.items()):
            out.append((v, side, u, key_slot(number, rest, s)))
    return out


class Result:
    def __init__(self, left: list, flag: bool, moves: list, number: dict):
        self.left, self.flag, self.moves, self.number = left, flag, moves, number

    def rank(self):
        return (self.flag, len(self.left), len(self.moves),
                sum(abs(k - v) for v, k in self.number.items()))

    def apply(self) -> str:
        return ",".join(f"v{v}={k!r}" for v, k in self.number.items())


def try_moves(ctx: Ctx, number: dict, moves: list, cands: list, deadline: float) -> "tuple[list, bool]":
    out = []
    for v, side, u, key in cands:
        if time.monotonic() > deadline:
            return out, True
        if v in number:
            continue
        num = dict(number)
        num[v] = key
        _, col, flag = sim(ctx.p, num)
        out.append(Result(left_of(col, ctx.want), flag, moves + [(v, side, u)], num))
    return out, False


def stack(ctx: Ctx, start: "Result | None", singles: list, deadline: float) -> "Result | None":
    """Greedy: add the improving single move that leaves the fewest
    differences, re-simulated in combination, until none improves."""
    base = len(ctx.base_left)
    pool = [r for r in singles if not r.flag and len(r.left) < base]
    cur = start
    if cur is None:
        if not pool:
            return None
        cur = min(pool, key=Result.rank)
    while cur.left and time.monotonic() < deadline:
        best = None
        for r in pool:
            v, side, u = r.moves[0]
            if v in cur.number or u in cur.number:
                continue
            num = dict(cur.number)
            num[v] = key_at(ctx, cur.number, v, side, u)[0]
            _, col, flag = sim(ctx.p, num)
            cand = Result(left_of(col, ctx.want), flag, cur.moves + [(v, side, u)], num)
            if not flag and len(cand.left) < len(cur.left) and (best is None or cand.rank() < best.rank()):
                best = cand
        if best is None:
            break
        cur = best
    # Then up to three fresh single-move searches from the stacked state
    # (a move that only helps once the others are in place).
    for _ in range(3):
        if not cur.left or time.monotonic() > deadline:
            break
        rs, _ = try_moves(ctx, cur.number, cur.moves, candidates(ctx, cur.number, cur.left), deadline)
        rs = [r for r in rs if not r.flag and len(r.left) < len(cur.left)]
        if not rs:
            break
        cur = min(rs, key=Result.rank)
    return cur


def search(ctx: Ctx, nmoves: int, seconds: float) -> "tuple[list, Result | None, list]":
    notes = []
    t0 = time.monotonic()
    deadline = t0 + seconds
    cands = candidates(ctx, {}, ctx.base_left)
    singles, stopped = try_moves(ctx, {}, [], cands, t0 + seconds * (0.5 if nmoves > 1 else 0.8))
    notes.append(f"single moves: {len(singles)} of {len(cands)} simulated in {time.monotonic() - t0:.1f}s"
                 + (" (STOPPED EARLY: raise --seconds)" if stopped else ""))
    results = list(singles)
    if nmoves > 1 and singles:
        base = len(ctx.base_left)
        ranked = sorted((r for r in singles if not r.flag), key=Result.rank)
        # (a) pairs of improving single moves (one best move per vreg and outcome)
        seen, top = set(), []
        for r in ranked:
            k = (r.moves[0][0], tuple(sorted(r.left)))
            if len(r.left) < base and k not in seen:
                seen.add(k)
                top.append(r)
        top = top[:40]
        npairs, stopped = 0, False
        for i, a in enumerate(top):
            for b in top[i + 1:]:
                if time.monotonic() > deadline:
                    stopped = True
                    break
                v, side, u = b.moves[0]
                if v in a.number or u in a.number:
                    continue
                num = dict(a.number)
                num[v] = key_at(ctx, a.number, v, side, u)[0]
                _, col, flag = sim(ctx.p, num)
                results.append(Result(left_of(col, ctx.want), flag, a.moves + [(v, side, u)], num))
                npairs += 1
        notes.append(f"pairs of improving single moves: {npairs} simulated" + (" (STOPPED EARLY)" if stopped else ""))
        # (b) every second move after the best first moves (distinct outcomes)
        seen, firsts = set(), []
        for r in ranked:
            k = tuple(sorted(r.left))
            if k not in seen:
                seen.add(k)
                firsts.append(r)
        nbeam, n2 = 0, 0
        for a in firsts[:8]:
            if time.monotonic() > deadline:
                notes.append("second moves: STOPPED EARLY (raise --seconds)")
                break
            c2 = candidates(ctx, a.number, a.left or ctx.base_left)
            rs, stopped = try_moves(ctx, a.number, a.moves, c2, deadline)
            results.extend(rs)
            nbeam += 1
            n2 += len(rs)
        notes.append(f"second moves after the best {nbeam} first move(s): {n2} simulated")
    # dedupe by numbering
    uniq = {}
    for r in results:
        k = tuple(sorted(r.number.items()))
        if k not in uniq or r.rank() < uniq[k].rank():
            uniq[k] = r
    results = sorted(uniq.values(), key=Result.rank)
    st = stack(ctx, None, singles, deadline + 20)
    return results, st, notes


# -- reports -------------------------------------------------------------------

def move_text(ctx: Ctx, number: dict, v: int) -> str:
    """One moved vreg in source terms: the direction it moved and the vreg
    it now sits next to on the side it came from."""
    key = number[v]
    rest = sorted((x for x in ctx.sim_nodes if x != v), key=lambda x: eff(number, x))
    slot = sum(1 for x in rest if eff(number, x) < key)
    if key > v:
        u = rest[slot - 1] if slot > 0 else None
        return (f"v{v} up, above v{u}: number {ctx.describe(v)} AFTER {ctx.describe(u)}" if u is not None
                else f"v{v}: number {ctx.describe(v)} first")
    u = rest[slot] if slot < len(rest) else None
    return (f"v{v} down, below v{u}: number {ctx.describe(v)} BEFORE {ctx.describe(u)}" if u is not None
            else f"v{v}: number {ctx.describe(v)} last")


def vote_text(ctx: Ctx, v: int, col: dict) -> str:
    n = sum(ctx.votes[v].values())
    if not n:
        return f"v{v} {ctx.p.nodes[v]['name']} {xray.rname(col.get(v, -1))}->{xray.rname(ctx.want[v])} (--want)"
    return (f"v{v} {ctx.p.nodes[v]['name']} {xray.rname(col.get(v, -1))}->{xray.rname(ctx.want[v])} "
            f"({n} vote{'s' if n != 1 else ''})")


def print_result(ctx: Ctx, tag: str, r: Result) -> None:
    base = len(ctx.base_left)
    print(f"{tag} left {len(r.left)} (was {base}){' ~unreliable' if r.flag else ''}: --apply {r.apply()}")
    for v in r.number:
        print(f"      {move_text(ctx, r.number, v)}")
    if r.left:
        _, col, _ = sim(ctx.p, r.number)
        print("      still different: " + ", ".join(vote_text(ctx, v, col) for v in sorted(r.left)[:8])
              + (" ..." if len(r.left) > 8 else ""))


def split_report(ctx: Ctx, seconds: float) -> None:
    """With only split votes left: which colour combinations of those
    vregs one move reaches, and how many aligned instructions each
    satisfies (none satisfies all: the ROM has two registers there)."""
    sv = sorted(ctx.split)
    cands = candidates(ctx, {}, sv)
    rs, stopped = try_moves(ctx, {}, [], cands, time.monotonic() + seconds)
    total = sum(sum(c.values()) for c in ctx.split.values())

    def sat(col):
        return sum(ctx.split[v].get(col.get(v), 0) for v in sv)
    combos = {}
    for r in [Result([], False, [], {})] + [r for r in rs if not r.flag]:
        _, col, _ = sim(ctx.p, r.number)
        if left_of(col, ctx.want):
            continue  # breaks a voted vreg
        k = tuple(col.get(v) for v in sv)
        if k not in combos:
            combos[k] = r
    print(f"split votes only ({len(cands)} single moves tried{', STOPPED EARLY' if stopped else ''}): colour "
          "combinations one move reaches without breaking a voted vreg, and the aligned ROM operands each agrees with:")
    for k, r in sorted(combos.items(), key=lambda t: -sat(dict(zip(sv, t[0])))):
        print("  " + ", ".join(f"v{v}={xray.rname(c)}" for v, c in zip(sv, k))
              + f": {sat(dict(zip(sv, k)))}/{total}" + (f"  --apply {r.apply()}" if r.number else "  (now)"))
    if all(sat(dict(zip(sv, k))) < total for k in combos):
        print("no numbering agrees with every aligned instruction. Read the differing lines in match.py check: "
              "either the ROM has these values in two registers (a copy, another statement order: structural), "
              "or one aligned instruction has its operands the other way round (a mirrored compare: `cmp a, b` "
              "+ lt against `cmp b, a` + gt). In the second case a numbering above that gives the ROM's "
              "registers at the definitions is still needed, together with the source change that mirrors "
              "the instruction.")


def cmd_check(a) -> int:
    path, src, ps, final = load(a.func, a.src)
    print(f"{a.func}: {path}")
    ok = True
    for i, p in enumerate(ps):
        r = check_pass(p)
        ok = ok and r["exact"]
        print(check_line(i, p, r))
    last = check_pass(ps[-1])["exact"]
    if ok:
        print("model EXACT on every pass: search and spec results are predictions for edits that only renumber")
    elif last:
        print("model exact on the last pass (the one search and spec use) but not on an earlier, spilled pass: "
              "a renumbering that changes what is spilled is outside the model")
    else:
        print("model NOT exact on the last pass: do not trust search or spec for this source")
    return 0 if last else 1


def cmd_search(a) -> int:
    ctx = Ctx(a.func, a.src, a.npass, a.want, a.ignore)
    print(ctx.header())
    if not ctx.base_left:
        print("no voted vreg is in another register: nothing for a renumbering to fix")
        if ctx.split:
            split_report(ctx, a.seconds)
        return 0
    print("now different: " + ", ".join(vote_text(ctx, v, ctx.base_col) for v in sorted(ctx.base_left)))
    results, st, notes = search(ctx, a.moves, a.seconds)
    for n in notes:
        print(n)
    base = len(ctx.base_left)
    shown = [r for r in results if len(r.left) < base or r.flag is False][:a.limit]
    if not any(len(r.left) < base for r in results):
        print("no move leaves fewer differences")
    for i, r in enumerate(shown, 1):
        if len(r.left) >= base:
            break
        print_result(ctx, f"{i:2}.", r)
    if st is not None and len(st.moves) > 1:
        print_result(ctx, "stack:", st)
    best = min(([st] if st else []) + results[:1], key=Result.rank, default=None)
    if best is not None and not best.left and not best.flag:
        print(f"a numbering with the ROM's colour for every voted vreg exists: renumber.py spec {a.func} "
              + (f"{a.src} " if a.src else "") + f"--apply {best.apply()}")
    return 0


def parse_apply(ctx: Ctx, s: str) -> dict:
    number = {}
    for e in s.split(","):
        if "=" not in e:
            sys.exit(f"renumber: --apply takes vN=NUMBER[,vM=NUMBER]: {e!r}")
        x, n = e.split("=")
        v = xray.resolve_vreg(ctx.p, x.strip())
        if v not in ctx.base_col:
            sys.exit(f"renumber: v{v} is spilled in this pass and has no colour to predict")
        number[v] = float(n)
    return number


def cmd_spec(a) -> int:
    ctx = Ctx(a.func, a.src, a.npass, a.want, a.ignore)
    p = ctx.p
    print(ctx.header())
    number = parse_apply(ctx, a.apply)
    order, col, flag = sim(p, number)
    left = left_of(col, ctx.want)
    print(f"with --apply {a.apply}: {len(ctx.base_left)} -> {len(left)} voted vreg(s) in another register"
          + (" ~unreliable (a spill pick without costs, or a vreg left without a register)" if flag else ""))
    print("\npredicted colours, in colouring order (first coloured first):")
    print(f"  {'vreg':<6}{'now':<5}{'pred':<5}{'ROM':<6} value")
    for v in order:
        if v < p.nreal:
            continue
        now, pr = ctx.base_col.get(v, -1), col[v]
        rom = xray.rname(ctx.want[v]) if v in ctx.want else ("split" if v in ctx.split else "?")
        mark = ""
        if v in ctx.want:
            mark = "ok" if pr == ctx.want[v] else "<-"
        if now != pr:
            mark += " changed"
        if v in number:
            mark += " moved"
        if a.changed and not (now != pr or mark.startswith("<-") or v in number):
            continue
        print(f"  v{v:<5}{xray.rname(now):<5}{xray.rname(pr):<5}{rom:<6} {ctx.describe(v)}  {mark}".rstrip())
    print("\nordering constraints:")
    target = len(left)
    changed = {x: c for x, c in col.items() if ctx.base_col.get(x) != c and (x in ctx.want or x in number)}
    for v, key in number.items():
        rest = sorted((x for x in ctx.sim_nodes if x != v), key=lambda x: eff(number, x))
        chosen = sum(1 for x in rest if eff(number, x) < key)
        okslots = set()
        for s in range(len(rest) + 1):
            num = dict(number)
            num[v] = key_slot(number, rest, s)
            _, c2, f2 = sim(p, num)
            # keeps the result: no more differences, and every colour this
            # numbering changes stays as predicted
            if not f2 and len(left_of(c2, ctx.want)) <= target and all(c2.get(x) == c for x, c in changed.items()):
                okslots.add(s)
        lo = hi = chosen
        while lo - 1 in okslots:
            lo -= 1
        while hi + 1 in okslots:
            hi += 1
        up = key > v
        cross = [u for u in xray.crossed(p, v, key) if u in col]
        print(f"- {ctx.describe(v)}: number it {'later' if up else 'earlier'} "
              f"(now {v}, wanted about {key!r})")
        if chosen not in okslots:
            print("    (this position does not reach the result by itself)")
        after = rest[lo - 1] if lo > 0 else None
        before = rest[hi] if hi < len(rest) else None
        print(f"    any number works that is after {ctx.describe(after) if after is not None else 'the start'}")
        print(f"    and before {ctx.describe(before) if before is not None else 'the end (highest number)'}")
        if cross:
            print(f"    overlapping values it must end up {'after' if up else 'before'} (it is "
                  f"{'before' if up else 'after'} them now):")
            hints = []
            for u in cross:
                print(f"      {ctx.describe(u)}")
                h = xray.renumber_hint(p, v, u, ctx.params, ctx.info, ctx.consts) if up else \
                    xray.renumber_hint(p, u, v, ctx.params, ctx.info, ctx.consts)
                if h not in hints:
                    hints.append(h)
            for h in hints[:4]:
                print(f"    lever: {h}")
        else:
            print("    it crosses no value it overlaps: the effect comes through the order of other values")
    print("\n" + LEVERS)
    print("\nAfter the edit: match.py check, then renumber.py check/search again (a statement that moves "
          "changes overlaps too).")
    return 0 if not left else 1


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 epilog="see the docstring at the top of tools/renumber.py")
    sub = ap.add_subparsers(dest="cmd")
    for name in ("check", "search", "spec"):
        s = sub.add_parser(name)
        s.add_argument("func")
        s.add_argument("src", nargs="?", type=Path)
        if name != "check":
            s.add_argument("--pass", dest="npass", type=int, default=None)
            s.add_argument("--want", default="")
            s.add_argument("--ignore", default="")
        if name == "search":
            s.add_argument("--moves", type=int, choices=(1, 2), default=1)
            s.add_argument("--limit", type=int, default=10)
            s.add_argument("--seconds", type=float, default=120)
        if name == "spec":
            s.add_argument("--apply", required=True)
            s.add_argument("--changed", action="store_true")
    if len(sys.argv) < 2 or sys.argv[1] in ("-h", "--help"):
        print(__doc__)
        return 0
    a = ap.parse_args()
    return {"check": cmd_check, "search": cmd_search, "spec": cmd_spec}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main())
