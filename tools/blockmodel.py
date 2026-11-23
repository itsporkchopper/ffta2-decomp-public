#!/usr/bin/env python3
"""Model one basic block's instruction order: the first (before
allocation) schedule, the 100-pcode cuts that shape it, and the
reschedule after allocation, for drafts whose remaining difference is
instruction ORDER inside one block.

    blockmodel.py blocks FUNC [SRC]            every first-schedule block: final offset range, pcode
                                               count, live-in count, pressure picks, where a 100-pcode
                                               cut fell and the source line it fell on, and the
                                               after-allocation schedule that replaced it (if any)
    blockmodel.py lines FUNC [SRC]             counted pcodes per source statement with the running
                                               count per block: which statement a cut lands on and
                                               how many pcodes would move it
    blockmodel.py first FUNC [SRC] --at 0xOFF [--brief]
                                               the first schedule of the block holding final offset
                                               OFF: each pick in order with its keys, live count vs
                                               limit and the candidates it beat
    blockmodel.py post FUNC [SRC] --at 0xOFF [--all]
                                               the after-allocation schedule of that block: ours,
                                               then the ROM's order replayed through the same
                                               scheduler with the ROM's registers
    blockmodel.py check FUNC [SRC]             how well the models reproduce this compile, per block
                                               (picks reproduced / total); run it before trusting
                                               `first`'s model line or `post`'s ROM replay

FUNC's draft is the one tools/match.py resolves (SRC overrides). Only
mwccarm 2.0/sp1p5 is modelled; other versions are refused. Offsets are
final function offsets as in `match.py lines` / `match.py asm`.

How the compiler orders a block (docs/matching-guide.md, "Instruction
order (scheduling)"): code generation opens a new block at the first
statement that starts after the block holds more than 100 pcodes; each
block is list-scheduled before allocation (keys: a due deadline, then
more successors made ready, then height, then rank, then input order;
with `limit` or more values live it is in pressure mode: input order
unless a later ready pcode costs strictly less); a block changed after
that (spill code, a removed copy) is scheduled again after allocation
with the same keys minus rank and pressure, over dependencies that now
include the allocated registers.

Reading the output

  blocks  one row per first-schedule block (#N is its schedule number).
          `press P/T` = P of T picks were made in pressure mode. `cut`
          names the count at which the block was closed and the
          statement that opened the next one. `post-RA #M` means the
          emitted order is schedule #M's, not this one's.
  lines   `start` is the block's count when the statement began (the
          cut check runs there), `net` what the statement added. The
          `cut` line says how many counted pcodes to remove before it,
          or add before the previous statement, to move the cut.
  first   one row per pick: cycle, live/limit, P when in pressure mode,
          the pcode (final offset and text, or `(removed)`), its vregs
          (D def, U use), then its keys: `due` (latest <= cycle), unc,
          h(eight), rank, or `cost` in pressure mode. Under it each
          candidate it beat and the key that decided. `INPUT ORDER`
          marks picks decided by nothing but input (program) order:
          those are the picks a statement reorder changes directly.
          The closing `model` line re-derives the order from the DAG
          and the pass's register operands and counts agreement.
  post    our emitted order beside the ROM's at the same offsets, the
          self-check of the text DAG builder against the compiler's
          own after-allocation DAG, then the replay of the ROM's
          order (ties ours satisfies are listed only with --all).
          `key violations` are picks where the scheduler, given the
          ROM's registers, would have taken something else:
          0 means the ROM's order follows from its registers and the
          input order alone, so only colouring and the pre-allocation
          order matter. `ties` are pairs the ROM's pick won on input
          order: constraints the order before allocation (the first
          schedule's output plus spill code) must satisfy, each
          marked ok or REVERSED for our input order.

Exact and approximate

  Exact (read from the compiler's own dump, tools/xray hook): every
  pick, key, candidate list, pressure cost, live count and limit in
  `first`; block membership, pcode counts and cuts in `blocks` and
  `lines`; our order and our DAG in `post`. The scheduler itself
  (xray.list_schedule and the copy here with pressure mode) reproduces
  dumped orders from dumped DAGs.
  Approximate:
  - `first`'s model line. Pressure costs and live counts are rebuilt
    from the first colouring pass's operands: a pcode removed before
    that pass (a coalesced copy) has no operands there, so its cost is
    borrowed from the dump. Which values are live out of the block is
    not dumped: it is guessed ("read by a later pcode in the pass's
    order") and corrected from the dump's live count at each pick;
    where a pick leaves a choice of which value lived on, the one
    defined outside the block is taken (the line counts these as
    ambiguous). The live count is resynchronised to the dump at each
    pick it still disagrees; the line says how often. The line is
    therefore a check of the key and cost rules against this compile,
    using this compile's live counts; it is not a prediction for
    another statement order (the tool has no what-if input yet).
  - `post`'s ROM replay. The ROM's DAG is: register and flag
    dependencies built from the ROM's disassembly text (rules read off
    dumped DAGs; sp carries none; only a first-operand result carries
    the producer's latency), plus the memory and other edges of OUR
    block's dumped DAG that text cannot give (which stores a load can
    alias, loads from constant data), carried over by pairing each ROM
    instruction with one of ours: same text first, then same shape.
    Latencies come from our dump per mnemonic. So it assumes the ROM's
    block holds the same instructions with the same memory
    dependencies; an instruction with no partner (another condition
    code, another addressing form) keeps only the builder's guessed
    rules, and repeated shapes can mispair (the ok/REVERSED marks
    too). The self-check line says how far the builder is from the
    compiler's DAG on our own block: `wrong register edges` should be
    0; if not, read violations on those instructions as builder noise.
  - A block ours did not reschedule has no dumped after-allocation
    DAG: `post` then shows what xray.after_allocation predicts for
    ours, carries its first-schedule DAG's edges instead, and the
    builder is unchecked for that block.
  Private caches or builds, if ever needed, go in build/blockmodel/.
"""
from __future__ import annotations
import contextlib
import io
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import xray  # noqa: E402

SP1P5 = "2.0/sp1p5"
CUT_LIMIT = 100
DEFAULT_LIMIT = 14


# -- loading ---------------------------------------------------------------
class Ctx:
    pass


def vrecords(text: str, func: str) -> list:
    """The V records (live, limit; one per pick) of FUNC, one list per D
    record (scheduled block), aligned with Final.blocks."""
    cur, keep = [], []
    for line in text.splitlines():
        tag, _, rest = line.partition(" ")
        if tag == "D":
            cur.append([])
        elif tag == "V" and cur:
            cur[-1].append(tuple(int(x) for x in rest.split()[:2]))
        elif tag == "Z":
            if rest.strip() == func:
                keep = cur
            cur = []
    return keep


def load(func: str, src: "Path | None", need_text: bool = True) -> Ctx:
    from match import compiler_for, load_symbols
    version = compiler_for(func)
    if version != SP1P5:
        sys.exit(f"blockmodel: {func} builds with mwccarm {version}; only {SP1P5} is modelled")
    if load_symbols().get(func) is None:
        sys.exit(f"blockmodel: {func} is not in symbols.txt")
    c = Ctx()
    c.func = func
    with contextlib.redirect_stdout(io.StringIO()):
        c.path, c.sym, c.ps, c.final, raw = xray.run(func, src, all_passes=True)
    c.path = Path(c.path) if Path(c.path).is_absolute() else ROOT / c.path
    c.vrecs = vrecords(raw, func)
    while len(c.vrecs) < len(c.final.blocks):
        c.vrecs.append([])
    c.p0 = c.ps[0]
    c.rom, c.ours = [], []
    c.our_idx = {}
    if need_text:
        from align import compute
        with contextlib.redirect_stdout(io.StringIO()):
            _, c.rom, c.ours, _, _, _ = compute(func, src, version)
        if len(c.final.pcode) != len(c.ours):
            sys.exit(f"blockmodel: {len(c.final.pcode)} final pcodes for {len(c.ours)} instructions")
        c.our_idx = {ptr: j for j, (ptr, _, _, _) in enumerate(c.final.pcode)}
        c.ours = [(a, " ".join(t.split("@")[0].split())) for a, t in c.ours]
        c.rom = [(a, " ".join(t.split("@")[0].split())) for a, t in c.rom]
    return c


def off_of(c: Ctx, ptr: int):
    j = c.our_idx.get(ptr)
    return c.ours[j][0] if j is not None else None


def text_of(c: Ctx, ptr: int) -> str:
    j = c.our_idx.get(ptr)
    return c.ours[j][1] if j is not None else ""


def regs(p, ptr: int) -> "tuple[list, list]":
    """Class-0 register operands a pass's pcode writes and reads (sp left out)."""
    d, u = [], []
    for a in p.pcode.get(ptr, []):
        if a[0] == 0 and a[1] == 0 and a[3] != 13:
            if a[2] & 2:
                d.append(a[3])
            if a[2] & 1:
                u.append(a[3])
    return d, u


def vregs_of(c: Ctx, ptr: int) -> str:
    if ptr not in c.p0.pcode:
        return ""
    d, u = regs(c.p0, ptr)
    f = lambda r: f"v{r}" if r >= 16 else f"r{r}"
    return " ".join(["D" + f(r) for r in d] + ["U" + f(r) for r in u])


def name(c: Ctx, ptr: int, width: int = 0) -> str:
    o = off_of(c, ptr)
    s = f"{o:#05x} {text_of(c, ptr)}" if o is not None else f"(removed {ptr & 0xfffff:05x})"
    return s.ljust(width) if width else s


def block_range(c: Ctx, b: dict) -> str:
    at = sorted(o for o in (off_of(c, p) for p in b["order"]) if o is not None)
    return f"{at[0]:#05x}..{at[-1]:#05x}" if at else "(none emitted)"


def blocks_at(c: Ctx, off: int) -> "tuple[int | None, int | None]":
    """(first-schedule block index, after-allocation block index) of the
    instruction at final offset `off`; the last schedule of each kind."""
    ptr = next((p for p, j in c.our_idx.items() if c.ours[j][0] == off), None)
    if ptr is None:
        sys.exit(f"blockmodel: no instruction at {off:#x} (function offsets as in match.py asm)")
    pre = post = None
    for i, b in enumerate(c.final.blocks):
        if ptr in b["order"]:
            if b["coloring"]:
                pre = i
            else:
                post = i
    if pre is None and post is not None:
        # an instruction allocation added: the first-schedule block sharing most with its block
        mine = set(c.final.blocks[post]["order"])
        best = max(((len(mine & set(b["order"])), i) for i, b in enumerate(c.final.blocks) if b["coloring"]),
                   default=(0, None))
        pre = best[1] if best[0] else None
    return pre, post


def line_at(data: bytes, off) -> "tuple[object, str]":
    if not off or off >= len(data):
        return "-", "(no source location)"
    line = data.count(b"\n", 0, off) + 1
    end = data.find(b"\n", off)
    return line, data[off:end if end >= 0 else len(data)].decode("latin-1").strip()[:60]


def cut_statement(c: Ctx, old_block: int, new_block: int) -> "tuple[dict | None, dict | None]":
    """(last located statement that began in `old_block`, first located
    statement that began in `new_block`): the cut fell between them."""
    recs = c.final.lowers
    k = next((i for i, q in enumerate(recs) if q["old"] == new_block), None)
    if k is None:
        return None, None
    before = next((q for q in reversed(recs[:k]) if q["old"] == old_block and q["offset"]), None)
    after = next((q for q in recs[k:] if q["old"] == new_block and q["offset"]), None)
    return before, after


# -- first schedule --------------------------------------------------------
def decided(d: dict, x: dict, y: dict) -> str:
    """Which key made the scheduler keep x over y at dumped pick d."""
    if d["pressure"]:
        return "cost" if x["press"] < y["press"] else ("input order" if x["press"] == y["press"] else "?")
    t = d["cycle"]
    kx = (x["latest"] <= t, x["uncovers"], x["height"], -x["rank"])
    ky = (y["latest"] <= t, y["uncovers"], y["height"], -y["rank"])
    for label, a, b in zip(("due", "unc", "height", "rank"), kx, ky):
        if a != b:
            return label if a > b else "?"
    return "input order"


def fit_liveout(picked: list, defs: dict, uses: dict, known: set, vrec: list, liveout: set) -> "tuple[int, int]":
    """Correct the guessed live-out set (in place) from the dump's live
    counts: along the compiler's own pick order, the change in live count
    at a pick says how many values died or were born there; where the
    guess gives another number, the values whose last use (or only
    definition) in the block is that pick are live-out, or not, after
    all. Live-out is a property of the block, not of the order, so the
    corrected set also holds for another order of the same block.
    -> (corrections, ambiguous ones: more candidates than needed)."""
    remaining = {}
    for p in picked:
        for r in uses.get(p, []):
            remaining[r] = remaining.get(r, 0) + 1
    fixed = unsure = 0
    # when a pick leaves a choice, a value defined outside the block is the
    # likelier one to live through it (a loop-carried variable)
    local = {r for p in picked for r in defs.get(p, [])}
    for k, p in enumerate(picked):
        us, ds = uses.get(p, []), defs.get(p, [])
        for r in us:
            remaining[r] -= 1
        if p not in known or k + 1 >= len(vrec):
            continue
        dying = [r for r in dict.fromkeys(us) if remaining[r] == 0]
        born = [r for r in dict.fromkeys(ds) if r not in us]
        sure = sum(1 for r in born if remaining.get(r, 0) > 0)
        maybe = [r for r in born if remaining.get(r, 0) <= 0]
        model = sure + sum(1 for r in maybe if r in liveout) - sum(1 for r in dying if r not in liveout)
        d = (vrec[k + 1][0] - vrec[k][0]) - model
        if d > 0:
            cand = [r for r in dying + maybe if r not in liveout]
            unsure += len(cand) > d
            liveout.update(sorted(cand, key=lambda r: (r in local, r))[:d])
            fixed += min(d, len(cand))
        elif d < 0:
            cand = [r for r in dying + maybe if r in liveout]
            unsure += len(cand) > -d
            liveout.difference_update(sorted(cand, key=lambda r: (r not in local, -r))[:-d])
            fixed += min(-d, len(cand))
    return fixed, unsure


def first_model(b: dict, c: Ctx, vrec: list) -> dict:
    """Re-derive block b's first schedule from its DAG, the first pass's
    register operands and the live-in count; b1181/b1188's model. Live
    counts are resynchronised to the dump (counted) while the picks agree."""
    dag = b["dag"]
    order = list(dag)
    inblk = set(order)
    p0 = c.p0
    known = {q for q in order if q in p0.pcode}
    defs = {q: regs(p0, q)[0] for q in order}
    uses = {q: regs(p0, q)[1] for q in order}
    # live-out, approximated: read by a pcode after the block in the pass's
    # order (b1188's rule; a loop-carried value read only earlier is missed)
    used_out = set()
    at = [k for k, q in enumerate(p0.order) if q in inblk]
    for q in p0.order[at[-1] + 1:] if at else []:
        used_out |= set(regs(p0, q)[1])
    liveout = {v for q in order for v in defs[q] + uses[q] if v >= 16 and v in used_out}
    fitted = fit_liveout(b["order"], defs, uses, known, vrec, liveout)
    succ = {q: [(r, l) for r, l in dag[q]["succ"] if r in dag] for q in order}
    lat = {q: dag[q]["latency"] for q in order}
    cyc = {q: dag[q]["cycles"] for q in order}
    rank = {q: dag[q]["rank"] for q in order}
    limit = vrec[0][1] if vrec else DEFAULT_LIMIT
    live = vrec[0][0] if vrec else 0
    dec = b["decisions"]
    preds = {p: 0 for p in order}
    for p in order:
        for q, _ in succ[p]:
            preds[q] += 1
    height = {}
    sys.setrecursionlimit(max(10000, sys.getrecursionlimit()))

    def h(p):
        if p not in height:
            height[p] = max([lat[p]] + [l + h(q) for q, l in succ[p]])
        return height[p]
    for p in order:
        h(p)
    crit = max(height.values()) if height else 0
    latest = {p: crit - height[p] for p in order}
    earliest = {p: 0 for p in order}
    nuses = {r: 1 for r in liveout}
    for p in order:
        for r in uses[p]:
            nuses[r] = nuses.get(r, 0) + 1
    st = dict(live_ok=0, live_resync=0, borrowed=0, cost_ok=0, cost_bad=0, press=0)
    out, left, counter, busy, sync = [], list(order), 0, 0, True
    trace = []

    def unc(p):
        return sum(1 for q, _ in succ[p] if preds.get(q) == 1)

    def cost(p, k):
        if p not in known:
            d = dec[k] if sync and k < len(dec) else None
            got = next((x["press"] for x in d["cands"] if x["ptr"] == p), None) if d else None
            return (16 if got is None else got), True
        e = max(1, live - limit)
        v = 16
        cnt = {}
        for r in uses[p]:
            cnt[r] = cnt.get(r, 0) + 1
        for r in uses[p]:
            if nuses.get(r, 0) - cnt[r] <= 0:
                v -= 1 + e
        for r in defs[p]:
            if r not in uses[p] and nuses.get(r, 0) > 0:
                v += e
        return v, False
    guard = 64 * (len(order) + sum(cyc.values()) + sum(lat.values()) + 16)
    while left:
        if busy == 0:
            ready = [p for p in left if preds[p] == 0 and earliest[p] <= counter]
            if ready:
                k = len(out)
                if sync and k < len(vrec):
                    if vrec[k][0] == live:
                        st["live_ok"] += 1
                    else:
                        st["live_resync"] += 1
                        live = vrec[k][0]
                press = live >= limit
                node = ready[0]
                costs = {}
                if press:
                    st["press"] += 1
                    used_borrowed = False
                    for x in ready:
                        costs[x], bor = cost(x, k)
                        used_borrowed |= bor and len(ready) > 1
                    st["borrowed"] += used_borrowed
                    if sync and k < len(dec) and dec[k]["pressure"]:
                        dumped = {x["ptr"]: x["press"] for x in dec[k]["cands"]}
                        for x in ready:
                            if x in known and x in dumped:
                                st["cost_ok" if dumped[x] == costs[x] else "cost_bad"] += 1
                    for x in ready[1:]:
                        if costs[x] < costs[node]:
                            node = x
                else:
                    for x in ready[1:]:
                        if not (latest[node] > counter or latest[x] <= counter):
                            continue
                        if latest[node] > counter and latest[x] <= counter:
                            node = x
                        elif unc(x) != unc(node):
                            node = x if unc(x) > unc(node) else node
                        elif height[x] != height[node]:
                            node = x if height[x] > height[node] else node
                        elif rank[x] < rank[node]:
                            node = x
                trace.append(dict(cycle=counter, press=press, live=live, node=node))
                for r in uses[node]:
                    nuses[r] -= 1
                    if nuses[r] == 0:
                        live -= 1
                for r in defs[node]:
                    if r not in uses[node] and nuses.get(r, 0) > 0:
                        live += 1
                for q, l in succ[node]:
                    preds[q] -= 1
                    earliest[q] = max(earliest[q], counter + l)
                out.append(node)
                left.remove(node)
                busy = cyc[node]
                if k >= len(b["order"]) or b["order"][k] != node:
                    sync = False
        counter += 1
        if busy:
            busy -= 1
        if counter > guard:
            break
    same = sum(1 for x, y in zip(out, b["order"]) if x == y)
    ppicks = [k for k, d in enumerate(dec) if d["pressure"]]
    st.update(fitted=fitted, order=out, trace=trace, same=same, total=len(b["order"]), unknown=len(order) - len(known),
              press_total=len(ppicks), press_same=sum(1 for k in ppicks if k < len(out) and out[k] == dec[k]["chosen"]))
    return st


def model_line(st: dict) -> str:
    s = f"model: {st['same']}/{st['total']} picks reproduced"
    s += f", pressure picks {st['press_same']}/{st['press_total']}"
    if st["press_total"] == 0:
        s += " (pressure model not exercised)"
    s += f"; live count agreed at {st['live_ok']}/{st['live_ok'] + st['live_resync']} picks"
    if st["cost_ok"] + st["cost_bad"]:
        s += f"; pressure costs {st['cost_ok']}/{st['cost_ok'] + st['cost_bad']}"
    if st["fitted"][0]:
        s += f"; live-out corrected for {st['fitted'][0]} value(s) from the dump's live counts"
        s += f" ({st['fitted'][1]} ambiguous)" if st["fitted"][1] else ""
    if st["unknown"]:
        s += f"; {st['unknown']} pcode(s) removed before the first pass (no operands"
        s += f", {st['borrowed']} pick(s) used a borrowed cost)" if st["borrowed"] else ")"
    return s


def cmd_first(c: Ctx, off: int, brief: bool) -> int:
    pre, post = blocks_at(c, off)
    if pre is None:
        print(f"{off:#x} is in no first-schedule block (allocation added it); try a neighbouring offset")
        return 1
    b = c.final.blocks[pre]
    vrec = c.vrecs[pre]
    pos = {q: i for i, q in enumerate(b["dag"])}
    npress = sum(1 for d in b["decisions"] if d["pressure"])
    print(f"{c.func}: first schedule #{pre}, final {block_range(c, b)}, {len(b['dag'])} pcodes, critical path "
          f"{b['critical']}, live-in {vrec[0][0] if vrec else '?'} (limit {vrec[0][1] if vrec else '?'}), "
          f"{npress} pressure pick(s)")
    cut = next(((old, new, n) for old, new, n in c.final.splits if b.get("block") in (old, new)), None)
    if cut:
        print(f"  100-pcode cut: {'closed at' if cut[0] == b.get('block') else 'opened by a cut of the block before at'} "
              f"{cut[2]} pcodes (blockmodel.py lines)")
    if post is not None:
        print(f"  scheduled again after allocation (#{post}): the emitted order is that one (blockmodel.py post)")
    print("  pick cyc live/lim  in#  pcode" + " " * 34 + "keys")
    ties = 0
    for k, d in enumerate(b["decisions"]):
        x = next(z for z in d["cands"] if z["ptr"] == d["chosen"])
        v = vrec[k] if k < len(vrec) else ("?", "?")
        why = [(y, decided(d, x, y)) for y in d["cands"] if y["ptr"] != d["chosen"]]
        tie = [y for y, w in why if w == "input order"]
        ties += bool(tie)
        if d["pressure"]:
            keys = f"cost {x['press']}"
        else:
            keys = f"{'due ' if x['latest'] <= d['cycle'] else ''}unc {x['uncovers']} h {x['height']} rank {x['rank']}"
        mark = "P" if d["pressure"] else " "
        print(f"  {k:4d} {d['cycle']:3d} {v[0]:>3}/{v[1]:<3} {mark} {pos.get(d['chosen'], -1):3d}  "
              f"{name(c, d['chosen'], 30)} {vregs_of(c, d['chosen']):<16} {keys}"
              + (f"  INPUT ORDER over {len(tie)}" if tie else ""))
        if brief:
            continue
        for y, w in why:
            if d["pressure"]:
                ky = f"cost {y['press']}"
            else:
                ky = f"{'due ' if y['latest'] <= d['cycle'] else ''}unc {y['uncovers']} h {y['height']} rank {y['rank']}"
            print(f"         beat by {w:<11} in#{pos.get(y['ptr'], -1):<3} {name(c, y['ptr'], 30)} "
                  f"{vregs_of(c, y['ptr']):<16} {ky}")
    print(f"  {ties} of {len(b['decisions'])} picks decided by input order alone")
    st = first_model(b, c, vrec)
    print("  " + model_line(st))
    for k, (x, y) in enumerate(zip(st["order"], b["order"])):
        if x != y:
            print(f"  model first differs at pick {k}: model {name(c, x)} | compiler {name(c, y)}")
            break
    return 0


# -- blocks, lines ---------------------------------------------------------
def cmd_blocks(c: Ctx) -> int:
    data = c.path.read_bytes()
    final = c.final
    pre = [i for i, b in enumerate(final.blocks) if b["coloring"]]
    print(f"{c.func}: {len(pre)} first-schedule block(s), {len(final.blocks) - len(pre)} scheduled again after "
          f"allocation, {len(final.splits)} cut(s) at the {CUT_LIMIT}-pcode limit")
    print("    #  final offsets  pcodes live-in  press  notes")
    for i in pre:
        b = final.blocks[i]
        vrec = c.vrecs[i]
        npress = sum(1 for d in b["decisions"] if d["pressure"])
        notes = []
        for old, new, n in final.splits:
            if b.get("block") == old:
                q0, q1 = cut_statement(c, old, new)
                l0 = line_at(data, q0["offset"])[0] if q0 else "?"
                l1, s1 = line_at(data, q1["offset"]) if q1 else ("?", "")
                notes.append(f"cut: closed at {n} pcodes after line {l0}; line {l1} opened the next block: {s1}")
            elif b.get("block") == new:
                notes.append(f"opened by the cut at {n} pcodes")
        later = [j for j, r in enumerate(final.blocks) if not r["coloring"] and j > i
                 and set(r["order"]) & set(b["order"])]
        if later:
            notes.append("post-RA " + ", ".join(f"#{j} ({len(final.blocks[j]['order'])} pcodes)" for j in later))
        gone = sum(1 for p in b["order"] if p not in c.our_idx)
        if gone:
            notes.append(f"{gone} removed later")
        live = f"{vrec[0][0]}/{vrec[0][1]}" if vrec else "?"
        print(f"  {i:3d}  {block_range(c, b):<14} {len(b['dag']):5d} {live:>7}  {npress:2d}/{len(b['decisions']):<3} "
              + "; ".join(notes))
    return 0


def cmd_lines(c: Ctx) -> int:
    data = c.path.read_bytes()
    final = c.final
    if not final.lowers:
        print(f"{c.func}: no statement lowering records (rebuild the hook: xray.py build)")
        return 1
    idx = {b.get("block"): i for i, b in enumerate(final.blocks) if b["coloring"]}
    cut_new = {new: (old, n) for old, new, n in final.splits}
    print(f"{c.func}: {len(final.lowers)} statement lowering(s), {len(final.splits)} cut(s) at the "
          f"{CUT_LIMIT}-pcode limit; start = the block's count when the statement began")
    cur, prev_start = None, 0
    for q in final.lowers:
        if q["old"] != cur:
            if q["old"] in cut_new:
                old, n = cut_new[q["old"]]
                print(f"  ---- cut: the block held {n} (> {CUT_LIMIT}) when the next statement began; remove "
                      f"{n - CUT_LIMIT} counted pcode(s) before it to keep it in the block above, or add "
                      f"{max(0, CUT_LIMIT + 1 - prev_start)} before the last statement above to cut one earlier")
            cur = q["old"]
            i = idx.get(cur)
            print(f"block {cur & 0xfffff:05x}" + (f" (first schedule #{i}, final {block_range(c, final.blocks[i])})"
                                                 if i is not None and c.our_idx else
                                                 (f" (first schedule #{i})" if i is not None else "")))
            print("  start   net  line: statement")
        ln, s = line_at(data, q["offset"])
        if q["new"] == q["old"]:
            net = f"{q['newn'] - q['oldn']:+d}"
        else:
            net = "->blk"
        tail = "" if q["new"] == q["old"] else f"   (ends in block {q['new'] & 0xfffff:05x}, count {q['newn']})"
        print(f"  {q['oldn']:5d} {net:>5}  {'  ' * q['depth']}{ln}: {s}{tail}")
        if q["depth"] == 0:
            prev_start = q["oldn"]
    return 0


# -- after allocation ------------------------------------------------------
REG_RE = re.compile(r"\b(r1[0-5]|r[0-9]|sb|sl|fp|ip|sp|lr|pc)\b")
ALIAS = {"sb": 9, "sl": 10, "fp": 11, "ip": 12, "sp": 13, "lr": 14, "pc": 15}
CONDS = ("eq", "ne", "cs", "cc", "hs", "lo", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le")
DATA_OPS = ("mov", "mvn", "add", "adc", "sub", "sbc", "rsb", "rsc", "and", "orr", "eor", "bic", "lsl", "lsr",
            "asr", "ror", "mul", "mla", "umull", "smull", "umlal", "smlal", "clz")
MEM_OPS = ("ldrsh", "ldrsb", "ldrh", "ldrb", "ldr", "strh", "strb", "str", "ldm", "stm", "ldmia", "stmia",
           "push", "pop")
CMP_OPS = ("cmp", "cmn", "tst", "teq")


def parse_insn(text: str) -> dict:
    """Registers written and read, memory class, flags and call-ness of
    one disassembled ARM instruction (b1188_dag.parse, generalised)."""
    text = text.split("@")[0].strip()
    op, _, rest = text.partition(" ")
    rest = rest.strip()
    base, cond, sets = op, None, False
    known = DATA_OPS + MEM_OPS + CMP_OPS + tuple(m + x for m in ("ldm", "stm") for x in ("ib", "da", "db", "fd"))
    if base not in known and base[-2:] in CONDS and base[:-2] in known + tuple(x + "s" for x in DATA_OPS):
        cond, base = base[-2:], base[:-2]
    if base not in known and base.endswith("s") and base[:-1] in DATA_OPS:
        sets, base = True, base[:-1]
    # sp is left out: the compiler's DAGs carry no dependency through it
    rs = [ALIAS[r] if r in ALIAS else int(r[1:]) for r in REG_RE.findall(rest) if r != "sp"]
    d = dict(op=op, base=base, cond=cond, defs=[], uses=[], mem=None, lat=1, cyc=1, call=False, flags=sets,
             branch=False, text=text)
    if base in ("bl", "blx"):
        d.update(call=True, lat=3, cyc=3, defs=[14, 0, 1, 2, 3, 12], uses=[0, 1, 2, 3] + rs)
        return d
    if base in ("bx",) or (base.startswith("b") and base not in known and (base == "b" or base[1:] in CONDS)):
        d.update(branch=True, uses=rs, cond=base[1:] if base[1:] in CONDS else None)
        return d
    wb = [rs[1]] if len(rs) > 1 and ("!" in rest or re.search(r"\],\s*\S", rest)) else []
    slot = re.search(r"\[sp(?:, #(-?(?:0x[0-9a-f]+|\d+)))?\]$", rest)
    if base in ("strh", "strb", "str"):
        d["uses"], d["defs"] = rs, wb
        d["mem"] = ("ws", int(slot.group(1) or "0", 0)) if slot else ("w", None)
        return d
    if base.startswith("stm") or base == "push":
        d["uses"], d["mem"] = rs, ("w", None)
        d["defs"] = [] if base == "push" else (rs[:1] if "!" in rest else [])
        return d
    if base.startswith("ldm") or base == "pop":
        d["lat0"] = True     # only a first-operand result carries the latency
        d["defs"] = rs if base == "pop" else (rs[1:] + (rs[:1] if "!" in rest else []))
        d["uses"] = [] if base == "pop" else rs[:1]
        d["mem"], d["lat"] = ("r", None), 2
        return d
    if base.startswith("ldr"):
        d["defs"], d["uses"] = rs[:1] + wb, rs[1:]
        d["lat"] = 2 if base == "ldr" else 3
        if "=" in rest or re.search(r"\[pc\b", rest):
            d["uses"] = []
        else:
            d["mem"] = ("rs", int(slot.group(1) or "0", 0)) if slot else ("r", None)
        return d
    if base in CMP_OPS:
        d["uses"], d["flags"] = rs, True
        return d
    if base == "mla":
        d.update(lat=6, cyc=6)
    elif base == "mul":
        d.update(lat=4, cyc=4)
    n = 2 if base in ("umull", "smull", "umlal", "smlal") else 1
    d["defs"], d["uses"] = rs[:n], rs[n:]
    return d


def build_dag(insns: list, lat: list, mem: bool = True) -> dict:
    """After-allocation dependency DAG of instructions in program order,
    i -> [(j, latency)] (b1188_dag.build; rules read off dumped DAGs)."""
    n = len(insns)
    succ = {i: [] for i in range(n)}
    have = {i: set() for i in range(n)}

    def add(i, j, l):
        if j != i and j not in have[i]:
            have[i].add(j)
            succ[i].insert(0, (j, l))
    defs, uses = {}, {}
    reads, writes, later, calls, conds, fdef = [], [], [], [], [], []
    for i in reversed(range(n)):
        p = insns[i]
        L = 0 if p["call"] else lat[i]
        for k, r in enumerate(p["defs"]):
            for q in uses.get(r, []) + defs.get(r, []):
                add(i, q, L if k == 0 and not p.get("lat0") else 0)
        for r in p["defs"]:
            defs[r], uses[r] = [i], []
        for r in p["uses"]:
            for q in defs.get(r, []):
                add(i, q, 0)
            uses.setdefault(r, []).append(i)
        if p["cond"]:
            for q in fdef:
                add(i, q, 0)
            conds.append(i)
        if p["flags"]:
            for q in conds + fdef:
                add(i, q, 0)
            conds, fdef = [], [i]
        m = p["mem"] if mem else None
        if m:
            if m[0] in ("r", "rs"):
                for q in writes:
                    if insns[q]["mem"] == (("w", None) if m[0] == "r" else ("ws", m[1])):
                        add(i, q, L)
                reads.append(i)
            else:
                for q in reads:
                    if insns[q]["mem"] == (("r", None) if m[0] == "w" else ("rs", m[1])):
                        add(i, q, L)
                for q in writes:
                    if insns[q]["mem"] == m:
                        add(i, q, L)
                writes.append(i)
        if p["call"]:
            for q in later:
                add(i, q, 0)
            calls.append(i)
        else:
            for q in calls:
                add(i, q, 0)
        later.append(i)
    return succ


def replay(n: int, succ: dict, lat: list, cyc: list) -> "tuple[list, list]":
    """Replay program order 0..n-1 as the scheduler's OUTPUT (b1188_dag.replay):
    -> (ties [(picked, other)], violations [(cycle, picked, kind, [(other, key)], key)])."""
    preds = [0] * n
    for i in range(n):
        for j, _ in succ[i]:
            preds[j] += 1
    h = [0] * n
    for i in reversed(range(n)):
        h[i] = max([lat[i]] + [l + h[j] for j, l in succ[i]])
    crit = max(h) if h else 0
    latest = [crit - x for x in h]
    earliest = [0] * n
    left = set(range(n))
    counter = busy = k = 0
    ties, viol, waited = [], [], set()

    def unc(p):
        return sum(1 for q, _ in succ[p] if preds[q] == 1)
    while k < n:
        if busy == 0:
            ready = sorted(p for p in left if preds[p] == 0 and earliest[p] <= counter)
            if preds[k] != 0:
                raise ValueError(f"the order breaks a dependency at instruction {k}")
            if ready and k not in ready:
                if k not in waited:
                    waited.add(k)
                    viol.append((counter, k, "not ready", [(x, None) for x in ready], None))
                counter += 1
                continue
            if ready:
                key = lambda p: (latest[p] <= counter, unc(p), h[p])
                kn = key(k)
                better = [(x, key(x)) for x in ready if x != k and key(x) > kn]
                if better:
                    viol.append((counter, k, "better", better, kn))
                ties += [(k, x) for x in ready if x != k and key(x) == kn]
                for q, l in succ[k]:
                    preds[q] -= 1
                    earliest[q] = max(earliest[q], counter + l)
                left.remove(k)
                busy = cyc[k]
                k += 1
        counter += 1
        if busy:
            busy -= 1
    return ties, viol


def latency_table(c: Ctx) -> dict:
    """mnemonic -> (latency, cycles) as the compiler's dumped DAGs have them."""
    t = {}
    for b in c.final.blocks:
        for q, g in b["dag"].items():
            s = text_of(c, q)
            if s:
                t.setdefault(s.split()[0], (g["latency"], g["cycles"]))
    return t


def text_dag(c: Ctx, texts: list, table: dict) -> "tuple[list, dict, list, list]":
    ins = [parse_insn(t) for t in texts]
    lat = [table.get(p["op"], (p["lat"], p["cyc"]))[0] for p in ins]
    cyc = [table.get(p["op"], (p["lat"], p["cyc"]))[1] for p in ins]
    return ins, build_dag(ins, lat), lat, cyc


def our_edges(c: Ctx, b: dict, table: dict) -> dict:
    """Block b's dumped DAG against the text builder's on our own
    instructions, as {(from ptr, to ptr): latency}: `extra` are edges the
    builder makes and the compiler does not, `missing` the compiler's
    edges the builder does not make (memory classes, mostly)."""
    order = [q for q in b["dag"] if q in c.our_idx]
    texts = [text_of(c, q) for q in order]
    ins, succ, lat, cyc = text_dag(c, texts, table)
    built = {(order[i], order[j]): l for i in succ for j, l in succ[i]}
    have = set(order)
    dumped = {(q, r): l for q in order for r, l in b["dag"][q]["succ"] if r in have}
    nomem = build_dag(ins, lat, mem=False)
    regs_only = {(order[i], order[j]) for i in nomem for j, _ in nomem[i]}
    return dict(order=order, built=built, dumped=dumped,
                drop={e for e in built if e not in dumped and e not in regs_only},
                extra={e: l for e, l in built.items() if dumped.get(e) != l},
                missing={e: l for e, l in dumped.items() if built.get(e) != l})


def builder_check(c: Ctx, b: dict, table: dict) -> dict:
    """Text DAG builder against block b's dumped after-allocation DAG, and
    the schedule from the builder's DAG plus the carried (missing) edges."""
    e = our_edges(c, b, table)
    order = e["order"]
    edges = {k: l for k, l in e["built"].items() if k not in e["drop"]}
    edges.update(e["missing"])
    succ = {q: [] for q in order}
    for (q, r), l in edges.items():
        succ[q].append((r, l))
    try:
        out = xray.list_schedule(order, succ, {q: b["dag"][q]["latency"] for q in order},
                                 {q: b["dag"][q]["cycles"] for q in order})
    except ValueError:
        out = []
    want = [q for q in b["order"] if q in set(order)]
    e.update(same=sum(1 for x, y in zip(out, want) if x == y), total=len(want), edges=len(e["dumped"]))
    return e


def dumped_resched(b: dict) -> "tuple[int, int]":
    """xray.list_schedule on block b's dumped after-allocation DAG vs its dumped order."""
    order = list(b["dag"])
    succ = {q: [(r, l) for r, l in b["dag"][q]["succ"] if r in b["dag"]] for q in order}
    try:
        out = xray.list_schedule(order, succ, {q: b["dag"][q]["latency"] for q in order},
                                 {q: b["dag"][q]["cycles"] for q in order})
    except ValueError:
        out = []
    return sum(1 for x, y in zip(out, b["order"]) if x == y), len(b["order"])


def pair_rom(rom_texts: list, our_texts: list) -> dict:
    """ROM index -> our index within one block: same text first, then same
    shape (registers ignored), each in order of occurrence."""
    from align import _key
    out, used = {}, set()
    for keyf in (lambda t: t, lambda t: _key(t, False)):
        pool = {}
        for j, t in enumerate(our_texts):
            if j not in used:
                pool.setdefault(keyf(t), []).append(j)
        for i, t in enumerate(rom_texts):
            if i not in out and pool.get(keyf(t)):
                out[i] = pool[keyf(t)].pop(0)
                used.add(out[i])
    return out


def rom_dag(c: Ctx, rom_texts: list, emitted: list, carried: dict, dropped: set, table: dict):
    """The ROM block's after-allocation DAG: the text builder's edges on the
    ROM's instructions, corrected with our block's dumped DAG through
    instruction pairing (carried: edges to add; dropped: guessed memory
    edges to remove). -> (ins, succ, lat, cyc, pair, backward)."""
    our_texts = [text_of(c, q) for q in emitted]
    ins, succ, lat, cyc = text_dag(c, rom_texts, table)
    pair = pair_rom(rom_texts, our_texts)
    rom_of = {emitted[j]: i for i, j in pair.items()}
    edges = {(i, j): l for i in succ for j, l in succ[i]}
    # memory edges the builder guessed and the compiler's DAG of ours lacks (a load from constant data)
    nomem = build_dag(ins, lat, mem=False)
    rom_regs = {(i, j) for i in nomem for j, _ in nomem[i]}
    for q, r in dropped:
        e = (rom_of.get(q), rom_of.get(r))
        if e in edges and e not in rom_regs:
            del edges[e]
    backward = []
    for (q, r), l in carried.items():
        i, j = rom_of.get(q), rom_of.get(r)
        if i is None or j is None:
            continue
        if i < j:
            edges[(i, j)] = l
        else:
            backward.append((i, j))
    succ = {i: [] for i in range(len(ins))}
    for (i, j), l in edges.items():
        succ[i].append((j, l))
    return ins, succ, lat, cyc, pair, backward


def cmd_post(c: Ctx, off: int, show_all: bool = False) -> int:
    from align import _key
    pre, post = blocks_at(c, off)
    table = latency_table(c)
    args = {ptr: a for ptr, _, _, a in c.final.pcode}
    if post is not None:
        b = c.final.blocks[post]
        inp = [q for q in b["dag"]]
        print(f"{c.func}: after-allocation schedule #{post}, final {block_range(c, b)}, {len(b['order'])} pcodes "
              f"(first schedule: " + ", ".join(f"#{i}" for i, r in enumerate(c.final.blocks) if r["coloring"]
                                                and set(r["order"]) & set(b["order"])) + ")")
        changes = xray.block_changes(c.final, b)
        if changes:
            print("  rescheduled because: " + "; ".join(changes[:3]))
        same, total = dumped_resched(b)
        print(f"  scheduler on the compiler's own DAG: {same}/{total} picks reproduced")
        chk = builder_check(c, b, table)
        wrong = {e: l for e, l in chk["extra"].items() if e not in chk["drop"]}
        print(f"  text DAG builder on our instructions vs the compiler's DAG ({chk['edges']} edges): "
              f"{len(wrong)} register edge(s) the compiler lacks or gives another latency, {len(chk['drop'])} guessed "
              f"memory edge(s) it lacks (dropped), {len(chk['missing'])} compiler edge(s) the builder lacks (carried "
              f"to the ROM's DAG below); schedule from the corrected DAG {chk['same']}/{chk['total']} picks")
        for (q, r), l in list(wrong.items())[:6]:
            print(f"      builder only: {text_of(c, q)!r} -> {text_of(c, r)!r} /{l}"
                  + (f" (compiler: /{chk['dumped'][(q, r)]})" if (q, r) in chk["dumped"] else ""))
        carried, dropped = chk["missing"], chk["drop"]
    else:
        if pre is None:
            print(f"{off:#x} is in no scheduled block")
            return 1
        b = c.final.blocks[pre]
        inp = [q for q in b["order"]]
        # no after-allocation DAG: carry the first schedule's edges the text builder does not make
        carried, dropped = our_edges(c, b, table)["missing"], set()
        print(f"{c.func}: the block at {off:#x} (first schedule #{pre}, final {block_range(c, b)}) was NOT scheduled "
              "again after allocation in our build: its emitted order is the first schedule's")
        try:
            would = [q for q in xray.after_allocation(b, args)]
            now = [q for q in b["order"] if q in args]
            print("  if a later pass changed it (spill code, a removed copy), xray.after_allocation predicts "
                  + ("the same order" if would == now else "a different order:"))
            if would != now:
                for q in would:
                    print(f"      {name(c, q)}")
        except (ValueError, KeyError):
            print("  (xray.after_allocation could not model it)")
        print(f"  no after-allocation DAG was dumped for it: the text DAG builder is unchecked here; "
              f"{len(carried)} edge(s) of its first-schedule DAG are carried to the ROM's DAG below. Violations "
              "below can also mean the ROM did not reschedule this block either (the first schedule has rank and "
              "pressure keys the replay does not use)")
    emitted = sorted((q for q in b["order"] if q in c.our_idx), key=lambda q: off_of(c, q))
    if not emitted:
        print("  nothing of this block is in the final code")
        return 1
    lo, hi = off_of(c, emitted[0]), off_of(c, emitted[-1])
    inpos = {q: i for i, q in enumerate(inp)}
    our_texts = [text_of(c, q) for q in emitted]
    romblk = [(a, t) for a, t in c.rom if lo <= a <= hi]
    rom_texts = [t for _, t in romblk]
    print(f"\n  offset  in#  ours{' ' * 32}ROM (same offsets)")
    for k, q in enumerate(emitted):
        rt = rom_texts[k] if k < len(rom_texts) else ""
        mark = "" if rt == our_texts[k] else ("  <" if _key(rt, False) != _key(our_texts[k], False) else "  < regs")
        print(f"  {off_of(c, q):#06x} {inpos.get(q, -1):4d}  {our_texts[k]:<34}  {rt}{mark}")
    from collections import Counter
    rk, ok = Counter(_key(t, False) for t in rom_texts), Counter(_key(t, False) for t in our_texts)
    if rk != ok:
        print("\n  WARNING: the ROM's instructions at these offsets are not the same set as ours (registers ignored): "
              "the block differs in more than order, or the ROM's block has other bounds; read the replay with care")
        print("    only in the ROM: " + "; ".join(sorted((rk - ok).elements())[:5]))
        print("    only in ours:    " + "; ".join(sorted((ok - rk).elements())[:5]))
    # the ROM's order through the after-allocation scheduler, with the ROM's registers
    ins, succ, lat, cyc, pair, backward = rom_dag(c, rom_texts, emitted, carried, dropped, table)
    print(f"\n  ROM order replayed through the after-allocation scheduler ({len(ins)} nodes; register edges from "
          f"the ROM's text, {len(carried)} memory/other edge(s) carried from our DAG by pairing instructions):")
    for i, j in backward:
        print(f"    a dependency of ours runs backward in the ROM: ours has {romblk[i][1]!r} before "
              f"{romblk[j][1]!r} (mispaired, or the ROM's block lacks that dependency)")
    try:
        ties, viol = replay(len(ins), succ, lat, cyc)
    except ValueError as e:
        print(f"  replay failed: {e} (the text DAG is wrong for this block, or it is not one block in the ROM)")
        return 1
    A = lambda i: f"{romblk[i][0]:#05x} {romblk[i][1]}"
    print(f"  key violations: {len(viol)}"
          + ("  (the ROM's order is what the scheduler gives from the ROM's registers, given the ties below)"
             if not viol else ""))
    for cycle, k, kind, others, kn in viol:
        if kind == "not ready":
            print(f"    cycle {cycle}: ROM has {A(k)!r} next, but it is not ready yet (latency) while "
                  + ", ".join(repr(A(x)) for x, _ in others[:3]) + " is")
        else:
            print(f"    cycle {cycle}: ROM picked {A(k)!r} (due,unc,height)={tuple(int(x) for x in kn)}; scheduler "
                  "would take " + ", ".join(f"{A(x)!r} {tuple(int(v) for v in ky)}" for x, ky in others[:3]))
    print(f"  ties decided by input order: {len(ties)} (first must precede second in the order before the "
          "reschedule, i.e. the first schedule's output plus spill code)")
    rev = 0
    for a, x in ties:
        qa, qx = pair.get(a), pair.get(x)
        if qa is None or qx is None:
            st = "?"
        else:
            pa, px = inpos.get(emitted[qa]), inpos.get(emitted[qx])
            st = "?" if pa is None or px is None else ("ok" if pa < px else "REVERSED in ours")
        rev += st.startswith("REV")
        if show_all or st != "ok":
            print(f"    {A(a):<36} < {A(x):<36} {st}")
    if ties:
        print(f"  {rev} of {len(ties)} ties are reversed in our input order"
              + ("" if show_all else "; --all lists the ones ours satisfies too"))
    return 0


# -- check -----------------------------------------------------------------
def cmd_check(c: Ctx) -> int:
    table = latency_table(c)
    tot = dict(fs=0, ft=0, ps=0, pt=0, ds=0, dt=0, ts=0, tt=0, ex=0, mi=0, ed=0, dr=0)
    for i, b in enumerate(c.final.blocks):
        if b["coloring"]:
            st = first_model(b, c, c.vrecs[i])
            tot["fs"] += st["same"]; tot["ft"] += st["total"]
            tot["ps"] += st["press_same"]; tot["pt"] += st["press_total"]
            print(f"  #{i:<3} first   {block_range(c, b):<14} {model_line(st)}")
        else:
            same, total = dumped_resched(b)
            tot["ds"] += same; tot["dt"] += total
            chk = builder_check(c, b, table)
            tot["ts"] += chk["same"]; tot["tt"] += chk["total"]
            wrong = len([e for e in chk["extra"] if e not in chk["drop"]])
            tot["ex"] += wrong; tot["mi"] += len(chk["missing"]); tot["ed"] += chk["edges"]
            tot["dr"] += len(chk["drop"])
            tail = (f"text DAG: {wrong} wrong register edge(s), {len(chk['drop'])} memory guess(es) dropped, "
                    f"{len(chk['missing'])} of {chk['edges']} compiler edges carried; schedule from it "
                    f"{chk['same']}/{chk['total']} picks")
            print(f"  #{i:<3} post-RA {block_range(c, b):<14} scheduler on dumped DAG {same}/{total} picks; {tail}")
    print(f"{c.func}: first schedule {tot['fs']}/{tot['ft']} picks (pressure {tot['ps']}/{tot['pt']}); after "
          f"allocation {tot['ds']}/{tot['dt']} on dumped DAGs, {tot['ts']}/{tot['tt']} from corrected text DAGs "
          f"(text builder: {tot['ex']} wrong register edge(s), {tot['dr']} memory guess(es) dropped, {tot['mi']} of "
          f"{tot['ed']} compiler edges carried)")
    return 0


def main() -> int:
    argv = sys.argv[1:]
    if argv and argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    if len(argv) < 2 or argv[0] not in ("blocks", "lines", "first", "post", "check"):
        print(__doc__)
        return 1
    cmd, func = argv[0], argv[1]
    rest = argv[2:]
    off = None
    if "--at" in rest:
        k = rest.index("--at")
        try:
            off = int(rest[k + 1], 0)
        except (IndexError, ValueError):
            sys.exit("blockmodel: --at needs an offset, e.g. --at 0x238")
        del rest[k:k + 2]
    brief = "--brief" in rest
    show_all = "--all" in rest
    rest = [a for a in rest if not a.startswith("--")]
    src = Path(rest[0]).resolve() if rest else None
    if src is not None and not src.exists():
        sys.exit(f"blockmodel: no such file {src}")
    if cmd in ("first", "post") and off is None:
        sys.exit(f"blockmodel: {cmd} needs --at 0xOFF (a final offset inside the block; match.py lines FUNC)")
    c = load(func, src, need_text=cmd != "lines")
    if cmd == "blocks":
        return cmd_blocks(c)
    if cmd == "lines":
        return cmd_lines(c)
    if cmd == "first":
        return cmd_first(c, off, brief)
    if cmd == "post":
        return cmd_post(c, off, show_all)
    return cmd_check(c)


if __name__ == "__main__":
    sys.exit(main())
