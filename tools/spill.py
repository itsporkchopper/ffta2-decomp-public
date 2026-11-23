#!/usr/bin/env python3
"""Why mwccarm's register allocator spilled or coloured a value, and what
would change it: block loop weights, spill costs, spill picks, what-ifs.

    spill.py weights FUNC [SRC]
        per-block loop weights of each colouring pass, by final offset
        range, flagging loops whose blocks have weight 1
    spill.py costs FUNC [SRC] [--pass N] [--vreg v..]
        each vreg's L, D, C, cost and degree, its variable, our register
        and the ROM's register
    spill.py picks FUNC [SRC] [--pass N] [--top K]
        every spill pick in order with the best candidates, the margin
        the pick won by, exact ties marked
    spill.py whatif FUNC [SRC] [--pass N] --cost v=N [...] [--weight LO-HI=W ...]
        change costs or block weights, rerun the allocator simulation,
        print the spill-set and colour changes and whether the result
        equals the ROM's colours

FUNC's draft comes from match.py's source_path; SRC overrides it. v is a
vreg (`v123`) or its variable's name; N of --pass counts from 1 as in
`xray.py passes`. Works for mwccarm 2.0/sp1p5 only (as xray's allocator
dump does): a function with another version in
tools/compiler_overrides.txt or $MWCC is refused.

How the allocator decides (docs/research/mwcc-regalloc.md, xray.py):
simplify pushes every vreg whose degree is below K; when none is left it
makes a spill pick, the stuck vreg with the lowest cost / degree (ties:
the highest vreg number), pushes it and goes on. The last pushed is
coloured first. A pick that then finds no register is spilled and the
pass is run again on the new code. Costs come from estimatespillcosts
(0x592340), which runs only in a pass that needs a pick:

    L   sum over the vreg's reload regions of the block's weight: going
        up a block, its reads are pending until its definition (not
        counted), an instruction with a last-use operand of any register
        (effect bit 4), or the block's top; each of the last two counts
        one region for every vreg pending there
        (docs/research/mwccarm-spills.md)
    D   sum over its definitions of the block's weight
    C   number of register copies it is an operand of
    cost = 2L + D - C; L - D - C for a rematerializable value (constant,
        address, sp offset: `remat`); 2L - 1 - C with node flag 0x8000

A block's weight is 1 outside loops, 8 in a loop, 64 in a nested one. A
loop left at weight 1 (seen with `#pragma opt_dead_code off`, batch 1191)
makes its values as cheap to spill as straight-line ones.

Columns
  weights  blocks: positions in the pass's block list; offsets: range of
           final code offsets of the block's instructions (- when none
           survive); w: loop weight; depth: loop nesting from the block
           graph; n: pcode count; `LOOP AT WEIGHT 1` when depth > 0 and
           w is 1, `below 8^depth` when a loop block has some weight
           but less than its nesting gives. Exit status 1 when a loop
           block has weight 1.
  costs    L D C cost: the compiler's own numbers (the model's in a pass
           the compiler did not price, marked `model`); how: the cost
           formula; deg: degree at the start of simplify (a pair counts
           2); ours: register it got in that pass (SPILL when spilled);
           ROM: the register the ROM uses at the same instructions
           (xray's vote), `<-` where they differ (last pass only: an
           earlier pass's colours are thrown away); `!model L/D/C=cost`
           when the re-implementation disagrees with the dump. The
           footer counts the agreement. Default pass: the last one the
           compiler priced. Vregs no instruction uses are left out.
  picks    per pick, candidates lowest score first: cost, deg (degree at
           that moment), score = cost / deg, and `wins at cost <= N`: the
           highest cost at which that candidate would be picked instead.
           margin: runner-up score minus the pick's; `EXACT TIE` when
           cost_a * deg_b == cost_b * deg_a (the higher vreg wins).
           `protected` candidates (node flags 0x80, 0x400) are picked
           last.
  whatif   --cost sets a vreg's cost; --weight sets the weight of every
           block whose first final offset is in LO-HI (hex; the offsets
           `weights` prints; blocks without final code between two such
           blocks, or next to one with the same weight and depth, are
           included, and the positions set are printed) and reprices
           every vreg (dumped cost + the model's change). Lists changed
           costs, spill picks, the spill set and each changed colour
           against the ROM. The verdict is given for the last pass only:
           an earlier pass's spills change the code the later ones see.

The block weights need one more dump record (`bw`) than tools/xray/hook.c
writes. The first run builds a private copy of the patched compiler from
that hook plus the record under build/spill/ (keyed by the patched
source like build/xray/); build/xray is not touched. Needs clang, as
xray.py does.
"""
from __future__ import annotations
import contextlib
import copy
import hashlib
import os
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / "tools"
SPILL_DIR = ROOT / "build/spill"
XRAY_VERSION = "2.0/sp1p5"

# One record per pass block, written after its B record: the block's index,
# its address and 0x18 bytes of the block from +0x18 (u32 at block +0x24 is
# the loop weight estimatespillcosts multiplies by).
BW_ANCHOR_B = 'puts_("B ");'
BW_ANCHOR_LOOP = "\t\tfor (pc = *(u8 **)(b + 0x14); pc; pc = *(u8 **)pc) {\n"
BW_PATCH = ('\t\tputs_("bw ");\n'
            "\t\tputd(*(s32 *)(b + 0x1c));\n"
            "\t\tputc_(' ');\n"
            "\t\tputx((u32)b);\n"
            "\t\tputc_(' ');\n"
            "\t\tputhex(b + 0x18, 0x18);\n"
            "\t\tputc_('\\n');\n")
BW_WEIGHT_OFF = 0x24 - 0x18


def patch_hook(text: str) -> str:
    """tools/xray/hook.c with the `bw` record added to the pass dump."""
    b = text.find(BW_ANCHOR_B)
    at = text.find(BW_ANCHOR_LOOP, b) if b >= 0 else -1
    if at < 0:
        sys.exit("spill: tools/xray/hook.c no longer has the pass block loop this tool patches "
                 "(BW_ANCHOR_B / BW_ANCHOR_LOOP in tools/spill.py)")
    return text[:at] + BW_PATCH + text[at:]


@contextlib.contextmanager
def private_hook(xray):
    """Point xray at the patched hook and at build/spill for the compile
    inside the block, then put its paths back."""
    patched = patch_hook((xray.SRC_DIR / "hook.c").read_text())
    key = hashlib.sha1(patched.encode()).hexdigest()[:12]
    d = SPILL_DIR / "hook" / key
    if not (d / "hook.c").exists():
        d.mkdir(parents=True, exist_ok=True)
        tmp = d / ("hook.%d.c" % os.getpid())
        tmp.write_text(patched)
        os.replace(tmp, d / "hook.c")
    saved = (xray.SRC_DIR, xray.OUT_DIR)
    xray.SRC_DIR, xray.OUT_DIR = d, SPILL_DIR / XRAY_VERSION
    try:
        yield
    finally:
        xray.SRC_DIR, xray.OUT_DIR = saved


# -- dump --------------------------------------------------------------------

def parse_blocks(text: str, func: str) -> list:
    """Per pass of FUNC: [dict(idx, succ, weight)] in the pass's block
    order (the B records and the bw record after each)."""
    out, cur, f = [], None, None
    for line in text.splitlines():
        tag, _, rest = line.partition(" ")
        if tag == "F":
            f, cur = rest.strip(), None
        elif tag == "P":
            cur = [] if f == func else None
            if cur is not None:
                out.append(cur)
        elif tag == "Z":
            cur = None
        elif cur is None:
            continue
        elif tag == "B":
            parts = rest.split()
            cur.append(dict(idx=int(parts[0]), succ=[int(x) for x in parts[1:]], weight=None))
        elif tag == "bw" and cur:
            _idx, _ptr, hx = rest.split()
            cur[-1]["weight"] = struct.unpack_from("<I", bytes.fromhex(hx), BW_WEIGHT_OFF)[0]
    return out


class Ctx:
    pass


def load(func: str, src: "Path | None") -> Ctx:
    sys.path.insert(0, str(TOOLS))
    import xray
    from match import compiler_for
    version = compiler_for(func)
    if version != XRAY_VERSION:
        sys.exit(f"spill: {func} is compiled with mwccarm {version}; the allocator dump this tool reads exists "
                 f"for {XRAY_VERSION} only (tools/compiler_overrides.txt or $MWCC selects the version)")
    if src is not None:
        src = Path(src).resolve()
        if not src.exists():
            sys.exit(f"spill: no such source file {src}")
    c = Ctx()
    c.xray, c.func, c.src = xray, func, src
    with private_hook(xray):
        c.path, c.sym, c.ps, c.final, c.text = xray.run(func, src, all_passes=True)
    c.blocks = parse_blocks(c.text, func)
    if len(c.blocks) != len(c.ps) or any(len(b) != len(p.blocks) for b, p in zip(c.blocks, c.ps)) \
            or any(x["weight"] is None for b in c.blocks for x in b):
        sys.exit("spill: the dump has no block weight for every pass block (bw records)")
    # Final offset and text of each pcode that survives to the object.
    c.off, c.txt, c.offnote = {}, {}, ""
    ours = None
    if c.sym is not None:
        try:
            from align import compute
            ours = compute(func, src, version)[2]
        except (SystemExit, Exception) as e:  # noqa: BLE001 - offsets are optional
            c.offnote = f"(no aligned listing: {str(e).splitlines()[0] if str(e) else type(e).__name__})"
    if ours is not None and len(ours) == len(c.final.pcode):
        for (o, t), (ptr, _, _, _) in zip(ours, c.final.pcode):
            c.off[ptr], c.txt[ptr] = o, t
    else:
        # The final list's own offsets lag behind after a jump table.
        for ptr, o, _, _ in c.final.pcode:
            c.off[ptr] = o
        c.offnote = c.offnote or "(offsets from the final pcode list: they lag after a jump table)"
    return c


def pass_weights(c: Ctx, pi: int) -> list:
    return [b["weight"] for b in c.blocks[pi]]


def block_ranges(c: Ctx, pi: int) -> list:
    """Per block of pass pi: (lowest, highest) final offset, or None."""
    out = []
    for blk in c.ps[pi].blocks:
        offs = [c.off[q] for q in blk if q in c.off]
        out.append((min(offs), max(offs)) if offs else None)
    return out


# -- loops -------------------------------------------------------------------

def sccs(nodes: list, succ: dict) -> list:
    """Strongly connected components of the graph restricted to `nodes`
    (Tarjan, iterative), each a list in discovery order."""
    inside = set(nodes)
    index, low, on, stack, out = {}, {}, set(), [], []
    n = 0
    for root in nodes:
        if root in index:
            continue
        work = [(root, iter([s for s in succ.get(root, ()) if s in inside]))]
        index[root] = low[root] = n
        n += 1
        stack.append(root)
        on.add(root)
        while work:
            v, it = work[-1]
            adv = False
            for s in it:
                if s not in index:
                    index[s] = low[s] = n
                    n += 1
                    stack.append(s)
                    on.add(s)
                    work.append((s, iter([t for t in succ.get(s, ()) if t in inside])))
                    adv = True
                    break
                if s in on:
                    low[v] = min(low[v], index[s])
            if adv:
                continue
            work.pop()
            if work:
                low[work[-1][0]] = min(low[work[-1][0]], low[v])
            if low[v] == index[v]:
                comp = []
                while True:
                    x = stack.pop()
                    on.discard(x)
                    comp.append(x)
                    if x == v:
                        break
                out.append(comp[::-1])
    return out


def loop_depths(nodes: list, succ: dict) -> dict:
    """node -> loop nesting depth (0 outside any cycle). A cycle's header
    is its first node entered from outside; inner loops are the cycles
    left once it is removed."""
    depth = {v: 0 for v in nodes}

    def walk(part):
        inside = set(part)
        for comp in sccs(part, succ):
            if len(comp) == 1 and comp[0] not in succ.get(comp[0], ()):
                continue
            cs = set(comp)
            for v in comp:
                depth[v] += 1
            entered = [v for v in part if v in cs and any(v in succ.get(u, ()) for u in nodes if u not in cs)]
            header = entered[0] if entered else [v for v in part if v in cs][0]
            walk([v for v in part if v in cs and v != header])
        return inside

    walk(list(nodes))
    return depth


def pass_depths(c: Ctx, pi: int) -> list:
    blocks = c.blocks[pi]
    ids = [b["idx"] for b in blocks]
    d = loop_depths(ids, {b["idx"]: b["succ"] for b in blocks})
    return [d[i] for i in ids]


# -- costs -------------------------------------------------------------------

def is_copy(p, ptr: int) -> bool:
    return bool(struct.unpack_from("<I", p.hdr[ptr], 0xC)[0] & 0x10)


def estimate(p, weights: list) -> dict:
    """estimatespillcosts' sums from a pass's pcode and block weights:
    vreg -> [L, D, C]. Each block is walked backwards: a definition
    counts the block's weight to D and drops the vreg from the pending
    reads; a last-use operand (effect bit 4) charges every pending vreg
    the block's weight to L and clears the set; a read adds its vreg;
    what is still pending at the block's top is charged there. A copy
    pcode (flags 0x10) adds 1 to C of each register operand
    (docs/research/mwccarm-spills.md, effects read 1 / write 2 /
    last-use 4)."""
    L, D, C = {}, {}, {}
    for bi, blk in enumerate(p.blocks):
        w = weights[bi]
        pending = set()
        for ptr in reversed(blk):
            regs = [(eff, reg) for kind, cls, eff, reg in p.pcode[ptr] if kind == 0 and cls == p.cls]
            if is_copy(p, ptr):
                for eff, reg in regs:
                    C[reg] = C.get(reg, 0) + 1
            for eff, reg in regs:
                if eff & 2:
                    D[reg] = D.get(reg, 0) + w
                    pending.discard(reg)
            for eff, reg in regs:
                if eff & 4:
                    for v in pending:
                        L[v] = L.get(v, 0) + w
                    pending = set()
            for eff, reg in regs:
                if eff & 1:
                    pending.add(reg)
        for v in pending:
            L[v] = L.get(v, 0) + w
    return {v: [L.get(v, 0), D.get(v, 0), C.get(v, 0)] for v in set(L) | set(D) | set(C)}


def cost_of(ldc, flags: int, is_remat: bool) -> int:
    l, d, cc = ldc
    if is_remat:
        return l - d - cc
    if flags & 0x8000:
        return 2 * l - 1 - cc
    return 2 * l + d - cc


def formula(flags: int, is_remat: bool) -> str:
    return "L-D-C" if is_remat else "2L-1-C" if flags & 0x8000 else "2L+D-C"


def live_nodes(p) -> dict:
    return {v: n for v, n in p.nodes.items() if not n["flags"] & 4}


def priced(p) -> bool:
    """The compiler ran estimatespillcosts in this pass (it needed a pick).
    In a pass it did not, every dumped cost is 0 and the dumped L, D, C
    are whatever the node's memory held."""
    return any(n["cost"] for n in live_nodes(p).values())


def model_costs(p, weights: list, rm: dict) -> dict:
    """vreg -> (L, D, C, cost) from the re-implementation."""
    est = estimate(p, weights)
    out = {}
    for v, n in live_nodes(p).items():
        ldc = est.get(v, [0, 0, 0])
        out[v] = (ldc[0], ldc[1], ldc[2], cost_of(ldc, n["flags"], v in rm))
    return out


def agreement(p, model: dict) -> "tuple[int, int, list]":
    """(agreeing, total, disagreeing vregs) over the pass's priced nodes."""
    bad, tot = [], 0
    for v, n in sorted(live_nodes(p).items()):
        if "L" not in n:
            continue
        tot += 1
        if model.get(v) != (n["L"], n["D"], n["C"], n["cost"]):
            bad.append(v)
    return tot - len(bad), tot, bad


def degrees(p) -> dict:
    """Degree of each live node at the start of simplify (a pair counts 2),
    as xray.simulate computes it."""
    nodes = live_nodes(p)
    deg = {}
    for v, n in nodes.items():
        deg[v] = sum(2 if (nodes.get(u, {}).get("flags", 0) | n["flags"]) & 0x200 else 1
                     for u in n["adj"] if u in nodes or u < p.nreal)
    return deg


# -- picks -------------------------------------------------------------------

def is_tie(cost_a: int, deg_a: int, cost_b: int, deg_b: int) -> bool:
    """cost_a / deg_a == cost_b / deg_b exactly (degree 0 counts as 1)."""
    return cost_a * max(deg_b, 1) == cost_b * max(deg_a, 1)


def wins_at(v: int, deg_v: int, best: int, cost_b: int, deg_b: int) -> int:
    """Highest cost at which v is picked instead of `best` (cost_b, deg_b):
    a strictly lower cost / degree, or an equal one when v is the higher
    vreg."""
    num, den = cost_b * max(deg_v, 1), max(deg_b, 1)
    if v > best:
        return num // den
    return -((-num) // den) - 1


def trace(p, flt_max: float, costs: "dict | None" = None) -> "tuple[list, list]":
    """Replay simplify (as xray.simulate does) and record every spill
    pick: (push order coloured-first, [dict(best, sweep, cands)]) where
    cands is [(vreg, cost, degree, score, protected)], lowest score first,
    ties highest vreg first: the order the compiler would take them in."""
    nodes = live_nodes(p)
    cost = {v: n["cost"] for v, n in nodes.items()}
    cost.update(costs or {})
    adj = {v: [u for u in n["adj"] if u in nodes or u < p.nreal] for v, n in nodes.items()}
    deg = degrees(p)
    scan = sorted(nodes)
    pushed, done, picks = [], set(), []
    sweep = 0

    def pop(v):
        done.add(v)
        pushed.append(v)
        for u in adj[v]:
            if u in deg:
                deg[u] -= 2 if (nodes[v]["flags"] | nodes.get(u, {}).get("flags", 0)) & 0x200 else 1

    def score(v):
        f = nodes[v]["flags"]
        if f & 0x80:
            return flt_max
        if f & 0x400:
            return flt_max / 2
        return cost[v] / max(deg[v], 1)

    while len(done) < len(nodes):
        changed = True
        while changed:
            changed = False
            sweep += 1
            for v in scan:
                if v not in done and deg[v] < p.k:
                    pop(v)
                    changed = True
        left = [v for v in scan if v not in done]
        if not left:
            break
        best = None
        for v in reversed(left):
            if best is None or score(v) < score(best):
                best = v
        cands = sorted(((v, cost[v], deg[v], score(v), bool(nodes[v]["flags"] & 0x480)) for v in left),
                       key=lambda x: (x[3], -x[0]))
        picks.append(dict(best=best, sweep=sweep, cands=cands))
        pop(best)
    return pushed[::-1], picks


# -- reports -----------------------------------------------------------------

def vname(p, v: int) -> str:
    n = p.nodes.get(v, {}).get("name", "")
    return n if n not in ("", "-") else "-"


def vlabel(p, v: int) -> str:
    n = vname(p, v)
    return f"v{v}" + (f"({n})" if n != "-" else "")


def rom_want(c: Ctx, pi: int) -> "tuple[dict, str]":
    """vreg -> the ROM's register by xray's vote on pass pi, and a note
    when there is none."""
    if c.sym is None:
        return {}, "not in symbols.txt: no ROM to compare with"
    try:
        votes = c.xray.rom_votes(c.func, c.src, c.ps[pi], c.final)[0]
    except SystemExit as e:
        return {}, f"no ROM vote ({e})"
    return {v: cnt.most_common(1)[0][0] for v, cnt in votes.items()}, ""


def pass_index(c: Ctx, n: "int | None", default: int) -> int:
    if n is None:
        return default
    if not 1 <= n <= len(c.ps):
        sys.exit(f"spill: --pass {n}: {c.func} has {len(c.ps)} colouring pass(es)")
    return n - 1


def last_priced(c: Ctx) -> int:
    for pi in range(len(c.ps) - 1, -1, -1):
        if priced(c.ps[pi]):
            return pi
    return len(c.ps) - 1


def weight_runs(c: Ctx, pi: int) -> list:
    """Consecutive blocks with the same weight and depth merged:
    [first, last, lo, hi, weight, depth, pcodes]."""
    ws, ds, rs = pass_weights(c, pi), pass_depths(c, pi), block_ranges(c, pi)
    runs = []
    for i, (w, d, r) in enumerate(zip(ws, ds, rs)):
        n = len(c.ps[pi].blocks[i])
        if runs and runs[-1][4] == w and runs[-1][5] == d:
            run = runs[-1]
            run[1] = i
            run[6] += n
            if r:
                run[2] = r[0] if run[2] is None else min(run[2], r[0])
                run[3] = r[1] if run[3] is None else max(run[3], r[1])
        else:
            runs.append([i, i, r[0] if r else None, r[1] if r else None, w, d, n])
    return runs


def weights_report(c: Ctx) -> int:
    if c.offnote:
        print(c.offnote)
    prev = None
    flagged_any = False
    for pi, p in enumerate(c.ps):
        runs = weight_runs(c, pi)
        ws, ds = pass_weights(c, pi), pass_depths(c, pi)
        bad = [i for i, (w, d) in enumerate(zip(ws, ds)) if d > 0 and w == 1]
        loops = sum(1 for d in ds if d > 0)
        head = (f"pass {pi + 1}: {len(ws)} blocks, {loops} in loops, "
                f"{'spilled' if not p.ok else 'colored'}")
        key = [(r[0], r[1], r[4], r[5]) for r in runs]
        if key == prev:
            print(head + ": weights as in the pass before")
        else:
            print(head)
            print(f"  {'blocks':>9} {'offsets':>13} {'w':>4} {'depth':>5} {'n':>4}")
            for a, b, lo, hi, w, d, n in runs:
                rng = f"{lo:#x}-{hi:#x}" if lo is not None else "-"
                blk = f"{a}-{b}" if a != b else f"{a}"
                flag = "  LOOP AT WEIGHT 1" if d > 0 and w == 1 else f"  below 8^depth = {8 ** d}" if w < 8 ** d else ""
                print(f"  {blk:>9} {rng:>13} {w:>4} {d:>5} {n:>4}{flag}")
        prev = key
        if bad:
            flagged_any = True
            print(f"  {len(bad)} of {loops} loop block(s) have weight 1: values read or written there are priced "
                  "as straight-line code")
        else:
            print("  every loop block has a weight above 1" if loops else "  no loops")
    if flagged_any:
        print("a loop at weight 1: the optimizer's loop detection missed it (seen with `#pragma opt_dead_code off` "
              "and with unreachable code: grep docs/batch-log.md for it)")
    return 1 if flagged_any else 0


def costs_report(c: Ctx, pno: "int | None", vregs: list) -> int:
    pi = pass_index(c, pno, last_priced(c))
    p = c.ps[pi]
    rm = c.xray.remat(p)
    model = model_costs(p, pass_weights(c, pi), rm)
    deg = degrees(p)
    want, note = rom_want(c, pi)
    is_priced = priced(p)
    only = [c.xray.resolve_vreg(p, x) for x in vregs] if vregs else None
    print(f"pass {pi + 1} of {len(c.ps)}: {len(live_nodes(p))} vregs, K={p.k}, "
          f"{'spilled' if not p.ok else 'colored'}; "
          + ("costs as the compiler computed them" if is_priced else
             "the compiler priced nothing here (no spill pick was needed): L D C cost are the model's"))
    if note:
        print(note)
    last = pi == len(c.ps) - 1
    if not last:
        print(f"(not the last pass: `ours` is the colouring of pass {pi + 1}, which the compiler threw away "
              "after spilling; `ROM` is voted at the instructions that survive)")
    print(f"  {'vreg':>6} {'name':<12} {'L':>5} {'D':>5} {'C':>3} {'cost':>5} {'how':<7} {'deg':>4} {'ours':>5} {'ROM':>4}")
    hidden = 0
    for v, n in sorted(live_nodes(p).items()):
        if only is not None and v not in only:
            continue
        m = model.get(v, (0, 0, 0, 0))
        if only is None and deg[v] == 0 and m[:3] == (0, 0, 0) and not n["cost"]:
            hidden += 1     # a node no instruction uses
            continue
        if is_priced and "L" in n:
            l, d, cc, cost = n["L"], n["D"], n["C"], n["cost"]
            diff = "" if m == (l, d, cc, cost) else f"  !model {m[0]}/{m[1]}/{m[2]}={m[3]}"
        elif is_priced:
            l, d, cc, cost = "?", "?", "?", n["cost"]
            diff = ""
        else:
            (l, d, cc, cost), diff = m, "  model"
        col, fl = p.color.get(v, (None, 0))
        ours = "-" if col is None else "SPILL" if col < 0 or fl & 1 else c.xray.rname(col)
        rom = c.xray.rname(want[v]) if v in want else "?"
        mark = "  <-" if last and v in want and col is not None and col >= 0 and col != want[v] else ""
        print(f"  {'v%d' % v:>6} {vname(p, v):<12} {l:>5} {d:>5} {cc:>3} {cost:>5} "
              f"{formula(n['flags'], v in rm):<7} {deg[v]:>4} {ours:>5} {rom:>4}{mark}{diff}")
    if hidden:
        print(f"  ({hidden} vregs no instruction uses are not listed)")
    tot_ok = tot_n = 0
    for qi, q in enumerate(c.ps):
        if not priced(q):
            continue
        ok, n, _ = agreement(q, model_costs(q, pass_weights(c, qi), c.xray.remat(q)))
        tot_ok += ok
        tot_n += n
        if qi == pi:
            print(f"model agrees with the compiler on {ok}/{n} priced nodes of pass {pi + 1}")
    print(f"all priced passes: model agrees on {tot_ok}/{tot_n} nodes"
          if tot_n else "no pass of this compile needed a spill pick: the compiler priced nothing")
    return 0 if tot_ok == tot_n else 1


def sim_picks(c: Ctx, p) -> list:
    info = {}
    order, _ = c.xray.simulate(p, info=info)
    return [v for v in reversed(order) if info[v][1] == "spill pick"]


def fmt_score(s: float, flt_max: float) -> str:
    return "protected" if s >= flt_max / 2 else f"{s:.4f}"


def print_picks(c: Ctx, p, picks: list, top: int) -> None:
    fm = c.xray.FLT_MAX
    spilled = {v for v, (col, fl) in p.color.items() if fl & 1}
    for k, pk in enumerate(picks, 1):
        cands = pk["cands"]
        best = pk["best"]
        bv, bc, bd, bs, bp = cands[0]
        line = f"  pick {k}: {vlabel(p, best)} among {len(cands)} stuck (sweep {pk['sweep']})"
        if len(cands) > 1:
            rv, rc, rd, rs, rp = cands[1]
            if bp or rp:
                line += f"; runner-up {vlabel(p, rv)}" + (" (protected)" if rp else "")
            elif is_tie(bc, bd, rc, rd):
                line += f"; EXACT TIE with {vlabel(p, rv)} ({bc}/{bd} = {rc}/{rd}): the higher vreg is picked"
            else:
                line += f"; margin {rs - bs:.4f} over {vlabel(p, rv)}"
        if best in spilled:
            line += "; spilled in this compile"
        print(line)
        for v, cost, d, s, prot in cands[:top]:
            n = p.nodes[v]
            ldc = f"L {n['L']} D {n['D']} C {n['C']}" if "L" in n else ""
            if v == best:
                tail = "<== pick"
            elif prot or bp:
                tail = ""
            else:
                tail = f"wins at cost <= {wins_at(v, d, best, bc, bd)}"
                if is_tie(cost, d, bc, bd):
                    tail += "  (tie)"
            print(f"      {'v%d' % v:>6} {vname(p, v):<12} cost {cost:>5} deg {d:>3} score {fmt_score(s, fm):>9}"
                  f"  {ldc:<18} {tail}")
        if len(cands) > top:
            print(f"      ... {len(cands) - top} more")


def picks_report(c: Ctx, pno: "int | None", top: int) -> int:
    rc = 0
    if pno is not None:
        pass_index(c, pno, 0)
    for pi, p in enumerate(c.ps):
        if pno is not None and pi != pno - 1:
            continue
        order, picks = trace(p, c.xray.FLT_MAX)
        print(f"pass {pi + 1} of {len(c.ps)}: {len(live_nodes(p))} vregs, K={p.k}, "
              f"{'spilled' if not p.ok else 'colored'}, {len(picks)} spill pick(s)")
        if [pk["best"] for pk in picks] != sim_picks(c, p):
            print("  WARNING: this replay and xray.simulate disagree on the picks")
            rc = 1
        if list(order) != list(p.push) and p.push:
            print("  note: the replayed push order differs from the compiler's dumped one")
        print_picks(c, p, picks, top)
    return rc


def blocks_in_range(rngs: list, lo: int, hi: int, groups: "list | None" = None) -> list:
    """Positions of the blocks whose first final offset is in lo..hi, of
    the blocks without final code between two of those, and (with
    `groups`, one key per block) of the blocks without final code next to
    one of those with the same key: the rows `weights` prints."""
    hit = {i for i, r in enumerate(rngs) if r is not None and lo <= r[0] <= hi}
    known = [i for i, r in enumerate(rngs) if r is not None]
    for a, b in zip(known, known[1:]):
        if a in hit and b in hit:
            hit.update(range(a + 1, b))
    grew = groups is not None
    while grew:
        grew = False
        for i, r in enumerate(rngs):
            if r is None and i not in hit and any(j in hit and groups[j] == groups[i] for j in (i - 1, i + 1)):
                hit.add(i)
                grew = True
    return sorted(hit)


def spans(positions: list) -> str:
    """[3, 4, 5, 9] -> '3-5 9'."""
    out = []
    for i in positions:
        if out and out[-1][1] == i - 1:
            out[-1][1] = i
        else:
            out.append([i, i])
    return " ".join(f"{a}-{b}" if a != b else f"{a}" for a, b in out)


def parse_weight(spec: str) -> "tuple[int, int, int]":
    try:
        rng, w = spec.split("=")
        lo, hi = rng.split("-")
        return int(lo, 16), int(hi, 16), int(w, 0)
    except ValueError:
        sys.exit(f"spill: --weight takes LO-HI=W with hex final offsets (got {spec!r})")


def whatif_report(c: Ctx, pno: "int | None", cost_specs: list, weight_specs: list) -> int:
    xray = c.xray
    pi = pass_index(c, pno, len(c.ps) - 1)
    p = c.ps[pi]
    last = pi == len(c.ps) - 1
    rm = xray.remat(p)
    w0 = pass_weights(c, pi)
    base_model = model_costs(p, w0, rm)
    is_priced = priced(p)
    actual = {v: col for v, (col, f) in p.color.items()}
    xray.simulate.uncosted = False
    _, base = xray.simulate(p)
    simok = all(base.get(v) == actual.get(v) for v in base)
    print(f"pass {pi + 1} of {len(c.ps)} ({'spilled' if not p.ok else 'colored'}): the simulation "
          f"{'reproduces' if simok else 'DOES NOT reproduce'} the compiler's colours")
    if is_priced:
        ok, n, _ = agreement(p, base_model)
        print(f"  cost model agrees with the compiler on {ok}/{n} priced nodes")
    else:
        print("  the compiler priced nothing in this pass (it needed no spill pick): the what-if starts from "
              "the model's costs")
    # New costs.
    cur = {v: (n["cost"] if is_priced else base_model[v][3]) for v, n in live_nodes(p).items()}
    new = dict(cur)
    if weight_specs:
        w1 = list(w0)
        rngs = block_ranges(c, pi)
        groups = list(zip(w0, pass_depths(c, pi)))
        for spec in weight_specs:
            lo, hi, w = parse_weight(spec)
            hit = blocks_in_range(rngs, lo, hi, groups)
            if not hit:
                sys.exit(f"spill: --weight {spec}: no block of pass {pi + 1} starts in {lo:#x}-{hi:#x} "
                         "(see `spill.py weights`)")
            for i in hit:
                w1[i] = w
            print(f"  --weight {spec}: {len(hit)} block(s) ({spans(hit)}) set to weight {w} "
                  f"(were {', '.join(str(x) for x in sorted({w0[i] for i in hit}))})")
        m1 = model_costs(p, w1, rm)
        for v in new:
            new[v] = cur[v] + m1[v][3] - base_model[v][3]
    for spec in cost_specs:
        for item in spec.split(","):
            name, _, val = item.partition("=")
            try:
                new[xray.resolve_vreg(p, name)] = int(val, 0)
            except ValueError:
                sys.exit(f"spill: --cost takes v=N (got {item!r})")
    changed = sorted(v for v in new if new[v] != cur[v])
    print(f"  {len(changed)} cost(s) changed" + (": " if changed else "")
          + ", ".join(f"{vlabel(p, v)} {cur[v]}->{new[v]}" for v in changed[:24])
          + (f", ... {len(changed) - 24} more" if len(changed) > 24 else ""))
    # Both sides are simulated from explicit costs, so an unpriced pass
    # compares model against model.
    q0, q1 = copy.copy(p), copy.copy(p)
    q0.nodes = {v: dict(n, cost=cur.get(v, n["cost"])) for v, n in p.nodes.items()}
    q1.nodes = {v: dict(n, cost=new.get(v, n["cost"])) for v, n in p.nodes.items()}
    _, col0 = xray.simulate(q0)
    _, col1 = xray.simulate(q1)
    _, picks0 = trace(q0, xray.FLT_MAX)
    _, picks1 = trace(q1, xray.FLT_MAX)
    s0 = [pk["best"] for pk in picks0]
    s1 = [pk["best"] for pk in picks1]
    print("spill picks " + ("unchanged: " if s0 == s1 else "before: ") + (" ".join(vlabel(p, v) for v in s0) or "none"))
    if s0 != s1:
        print("            after:  " + (" ".join(vlabel(p, v) for v in s1) or "none"))
    sp0 = {v for v, x in col0.items() if x == -1}
    sp1 = {v for v, x in col1.items() if x == -1}
    print(f"spill set: {len(sp0)} -> {len(sp1)}"
          + ("" if sp0 == sp1 else
             "; no longer spilled: " + (" ".join(vlabel(p, v) for v in sorted(sp0 - sp1)) or "none")
             + "; newly spilled: " + (" ".join(vlabel(p, v) for v in sorted(sp1 - sp0)) or "none")))
    want, note = rom_want(c, pi) if last else ({}, "")

    def reg(x):
        return "?" if x is None else "SPILL" if x < 0 else xray.rname(x)

    diff = sorted(v for v in col1 if col0.get(v) != col1[v])
    print(f"{len(diff)} vreg(s) change register")
    for v in diff[:60]:
        tail = ""
        if v in want:
            tail = f", ROM {xray.rname(want[v])}  {'ok' if col1[v] == want[v] else '<-'}"
        print(f"  {vlabel(p, v)}: {reg(col0.get(v))} -> {reg(col1[v])}{tail}")
    if len(diff) > 60:
        print(f"  ... {len(diff) - 60} more")
    if xray.simulate.uncosted:
        print(xray.UNCOSTED)
    if not last:
        print(f"pass {pi + 1} is not the last: its spill set changes the code of the later passes, so the final "
              "colours cannot be judged here (compare the spill set with what the ROM keeps on the stack)")
        return 0
    if note or not want:
        print(note or "xray could vote no ROM register: no verdict")
        return 0
    before, after = xray.mismatches(col0, want), xray.mismatches(col1, want)
    print(f"against the ROM ({len(want)} voted vregs): {len(before)} off before, {len(after)} off after: "
          + ("the result EQUALS the ROM's colours" if not after else "the result does NOT equal the ROM's colours"))
    for v in sorted(after)[:20]:
        print(f"  still off: {vlabel(p, v)} {reg(col1.get(v))}, ROM {xray.rname(want[v])}")
    return 0 if not after else 1


# -- command line ------------------------------------------------------------

def main() -> int:
    a = sys.argv[1:]
    if not a or a[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    cmd = a[0]
    if cmd not in ("weights", "costs", "picks", "whatif") or len(a) < 2:
        sys.exit("usage: spill.py weights|costs|picks|whatif FUNC [SRC] [options] (spill.py --help)")
    func, rest = a[1], a[2:]
    src = None
    if rest and not rest[0].startswith("--"):
        src, rest = Path(rest[0]), rest[1:]
    pno, top, vregs, costs, weights = None, 6, [], [], []
    i = 0
    while i < len(rest):
        opt = rest[i]
        vals = []
        i += 1
        while i < len(rest) and not rest[i].startswith("--"):
            vals.append(rest[i])
            i += 1
        if not vals:
            sys.exit(f"spill: {opt} needs a value")
        try:
            if opt == "--pass":
                pno = int(vals[0])
            elif opt == "--top" and cmd == "picks":
                top = int(vals[0])
            elif opt == "--vreg" and cmd == "costs":
                vregs += [x for val in vals for x in val.split(",") if x]
            elif opt == "--cost" and cmd == "whatif":
                costs += vals
            elif opt == "--weight" and cmd == "whatif":
                weights += vals
            else:
                sys.exit(f"spill: unknown option {opt} for {cmd}")
        except ValueError:
            sys.exit(f"spill: {opt} takes a number (got {vals[0]!r})")
    if cmd == "whatif" and not costs and not weights:
        sys.exit("spill: whatif needs --cost v=N or --weight LO-HI=W")
    c = load(func, src)
    if cmd == "weights":
        return weights_report(c)
    if cmd == "costs":
        return costs_report(c, pno, vregs)
    if cmd == "picks":
        return picks_report(c, pno, top)
    return whatif_report(c, pno, costs, weights)


if __name__ == "__main__":
    sys.exit(main())
