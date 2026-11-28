#!/usr/bin/env python3
"""Naming worklist, evidence and batches for the symbols still called
func_ADDR / data_ADDR.

    names.py status [--bindings [N]]  named and anonymous symbols by kind and
                                      module; --bindings also lists the N named
                                      C sources with the most weak local names
    names.py next [-n N] [--kind func|data] [--module M] [--min-named K]
                                      anonymous symbols, best-evidenced first
    names.py next --by body|unlock|confidence [--fresh] [same options]
                                      other orders, with the measured columns:
                                      body = readable now (its callees and
                                      data are named), unlock = named
                                      references it would give other anonymous
                                      symbols, confidence = prefix precision;
                                      --fresh leaves out symbols an earlier
                                      verdict dropped or held
    names.py brief SYM [--lines N]    everything known about one symbol
    names.py twins [--all]            anonymous functions with the same code
                                      as another function
    names.py pack [--size N] [--module M] [--out DIR] [--limit K] [--units]
                                      write naming batches for agents; --units
                                      never splits an inferred source file
    names.py stale [DIR]              pack by pack: rows still anonymous,
                                      renamed since, and tables already written
    names.py high FILE...             NNN_proposed.tsv -> NNN_high.tsv: the rows
                                      marked high, the verifier's input
    names.py lint FILE                check a proposal table against the
                                      naming conventions and rename.py's rules
    names.py backtest                 how often the prefix vote is right for
                                      the game functions that have names, then
                                      the measurements behind every signal

The flow these serve: `pack` writes NNN_in.tsv, NNN_brief.md and the two
prompts; one read-only agent per pack proposes names (NNN_proposed.tsv),
`high` keeps the high rows (NNN_high.tsv), a second agent verifies them
(NNN_out.tsv, the five-column table), `lint` gates the table (it runs
rename.py's checks too), and `rename.py apply` renames in a worktree.
Parameters, locals and fields are renamed with rebind.py.

A pack is a run of address-adjacent anonymous functions of one module
plus the anonymous data they are the first to use; data used only by
named functions comes in packs of its own, which sort first because
every reference is named. Packs are ordered by their share of named
references, so numbers change from one `pack` run to the next: finish
or discard a pack directory before packing again. A brief is 30-90 KB.

Exact: the reference edges (namegraph.py), the twins (two functions are
twins when their bytes are equal after zeroing every relocated word, so
the same code calling different targets still pairs up; functions under
0x18 bytes are left out), string previews (bytes of the original ROM).
Approximate, and marked so in the output:
- `prefix` is a vote among the Module_ prefixes of named callers (weight
  2), game callees (1), table siblings (2) and the two address neighbours
  on each side (3). `names.py backtest` scores it on the game functions
  that already have names: 2026-11-25, right for 1539 of the 1842 with
  any vote (84%). A hint for the namer, never a name.
- The `next` order is a heuristic: share of named references, then count.
- The brief lines `prefix (measured)`, `unit`, `shape`, `address passed`
  and `callers pass` come from namesignal.py, which says what each is,
  prints the numbers behind it (`names.py backtest`) and records how the
  prefix did on names landed later (about 6 in 7 at margin 1 and up).
  They need the facts cache (namefacts.py, clang); without clang a brief
  leaves out the lines read from source.
- `lint` warns when a main source uses OLD's name for a reference whose
  relocation can also reach another overlay's symbol at the same address:
  renaming would put the new name on a call that may not go there.
- `--bindings` is lexical: an identifier that is not a symbol, keyword or
  types.h name counts as weak when it is one or two characters long
  (i j k n x y z excepted) or looks generated (param_1, iVar2, unk_10,
  f14, sp18). It reads no declarations.

Read-only except `pack`, which writes under build/research/names/packs
(gitignored). String previews come from the ROM: keep them out of
committed files.
"""
from __future__ import annotations
import collections
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, load_symbols, source_path  # noqa: E402
from namegraph import Graph, Sym, is_anon  # noqa: E402

TOOLS = Path(__file__).resolve().parent
NAMES_DIRS = [ROOT / "docs" / "research" / "names", ROOT / "build" / "research" / "names",
              ROOT / "build" / "research" / "names" / "verify"]
PACKS = ROOT / "build" / "research" / "names" / "packs"
SDK_END = 0x0201d9d0          # main below this is NitroSDK / MSL (HANDOFF.md)
WORD = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
GAME_FUNC = re.compile(r"^[A-Z][A-Za-z0-9]*_[A-Z][A-Za-z0-9]*$")
GLOBAL = re.compile(r"^g[A-Z][A-Za-z0-9]*$")
ADDRESS_IN_NAME = re.compile(r"[0-9a-fA-F]{7,8}")
C_WORDS = set("""auto break case char const continue default do double else enum
extern float for goto if inline int long register return short signed sizeof
static struct switch typedef union unsigned void volatile while asm pragma
include define undef ifdef ifndef endif elif opt_rotateloops off on push pop
reset thumb arm u8 u16 u32 u64 s8 s16 s32 s64 BOOL fx32 fx16 TRUE FALSE NULL
vu8 vu16 vu32 types h""".split())
FINE_SHORT = set("i j k n x y z".split())
SDK_PREFIX = re.compile(r"^(OS|MI|GX|G2|G3|G3X|GXS|FX|MTX|VEC|FS|CARD|PXI|SND|PM|RTC|TP|DC|IC|STD|MATH|CTRDG"
                        r"|WM|WH|WVR|SPI|EXI|SVC|CP|DGT|NNS|NNSi?[A-Z][A-Za-z0-9]*)i?_[A-Za-z0-9_]+$")
GENERATED = re.compile(r"^(param|arg|local|var|unk|pad|tmp|temp|field|[iupcbsl]Var|sp|"
                       r"[fpvarhbwq])_?[0-9a-fA-F]+_?$")


def prefix_of(name: str):
    if is_anon(name) or name.startswith("_") or "_" not in name:
        return None
    return name.split("_")[0]


def source_of(sym: Sym):
    d = ROOT / "src" / sym.module
    for suffix in (".c", ".thumb.c", ".s"):
        p = d / (sym.name + suffix)
        if p.exists():
            return p
    match_symbol = load_symbols().get(sym.name) if sym.is_func else None
    if match_symbol is not None:
        path = source_path(match_symbol)
        if path.exists():
            return path
    return None


def is_sdk(sym: Sym) -> bool:
    return sym.module == "main" and sym.addr < SDK_END


class Evidence:
    """Graph plus the lazily built side tables the commands share."""

    def __init__(self, g: Graph = None):
        self.g = g or Graph.load()
        self._twins = None
        self._proposals = None
        self._images = {}
        self._signals = None
        self._mentions = None

    @property
    def signals(self):
        """namesignal.Signals over this graph (no source facts when clang
        is missing and the facts cache is out of date)."""
        if self._signals is None:
            import namesignal
            sg = namesignal.Signals(self)
            try:
                sg.facts
            except SystemExit:
                sg._facts = {}
            self._signals = sg
        return self._signals

    def held(self, name: str) -> int:
        """Earlier verdicts that dropped or held this symbol."""
        return sum(1 for _, cols in self.proposals(name)
                   if len(cols) >= 2 and cols[1].strip() in ("drop", "hold"))

    def stray_users(self, sym: Sym) -> list[tuple[str, list[Sym]]]:
        """(function, the other symbols its reference can reach) for each
        C source that names sym where the relocation is not sym's alone."""
        if self._mentions is None:
            self._mentions = collections.defaultdict(set)
            for fn, fact in self.signals.facts.items():
                for word in [c for c, _ in fact["calls"]] + [n for n, _ in fact["passed"]] + fact["reads"]:
                    self._mentions[word].add(fn)
        out = []
        direct = {e.src for e in self.g.inn[sym] if not e.ambiguous}
        for fn in sorted(self._mentions.get(sym.name, ())):
            src = self.g.by_name.get(fn)
            if src is None or src is sym or src in direct:
                continue
            # A call cannot land on data: only functions are real alternatives.
            others = _uniq(e.dst for e in self.g.out[src] if e.dst is not sym and e.dst.addr == sym.addr
                           and e.dst.module != sym.module and (e.dst.is_func or not e.is_call))
            if not others and any(e.dst is sym for e in self.g.out[src]):
                continue
            out.append((fn, others))
        return out

    # -- references ---------------------------------------------------
    def related(self, sym: Sym) -> list[Sym]:
        seen, out = {sym}, []
        for e in self.g.inn[sym]:
            if e.src not in seen:
                seen.add(e.src)
                out.append(e.src)
        for e in self.g.out[sym]:
            if e.dst not in seen:
                seen.add(e.dst)
                out.append(e.dst)
        return out

    def readiness(self, sym: Sym) -> tuple[int, int]:
        rel = self.related(sym)
        return sum(1 for s in rel if not s.anon), len(rel)

    def tables(self, sym: Sym) -> list[tuple[Sym, int, list[Sym]]]:
        """(table, index of sym, every function entry) for each data
        symbol holding sym's address among at least three functions."""
        out = []
        for t in self.g.loaders(sym):
            if t.is_func:
                continue
            entries = [e.dst for e in sorted(self.g.out[t], key=lambda e: e.at) if e.dst.is_func]
            if len(entries) >= 3 and sym in entries:
                out.append((t, entries.index(sym), entries))
        return out

    def prefix_votes(self, sym: Sym) -> collections.Counter:
        votes = collections.Counter()

        def vote(s, w):
            p = prefix_of(s.name)
            if p:
                votes[p] += w
        for s in self.g.callers(sym):
            vote(s, 2)
        for s in self.g.callees(sym):
            if not is_sdk(s):
                vote(s, 1)
        for _, _, entries in self.tables(sym):
            for s in entries:
                if s is not sym:
                    vote(s, 2)
        if sym.is_func:
            before, after = self.g.neighbours(sym, 2)
            for s in before + after:
                vote(s, 3)
        return votes

    def prefix_hint(self, sym: Sym) -> str:
        votes = self.prefix_votes(sym)
        if not votes:
            return ""
        (p, w), total = votes.most_common(1)[0], sum(votes.values())
        return f"{p} ({w}/{total})"

    # -- ROM bytes ----------------------------------------------------
    def image(self, module: str):
        if module not in self._images:
            try:
                import match
                self._images[module] = match.module_image(module)
            except Exception:
                self._images[module] = None
        return self._images[module]

    def string_at(self, sym: Sym) -> str:
        """Printable ASCII at a data symbol (at least 4 characters)."""
        if sym.is_func or sym.kind == "bss":
            return ""
        im = self.image(sym.module)
        if not im:
            return ""
        base, data = im
        o = sym.addr - base
        m = re.match(rb"[\x20-\x7e]{4,}", data[o:o + min(sym.size, 96)])
        return m.group().decode() if m else ""

    def twins(self) -> dict[Sym, list[Sym]]:
        if self._twins is None:
            groups = collections.defaultdict(list)
            for s in self.g.syms:
                if not s.is_func or s.size < 0x18:
                    continue
                im = self.image(s.module)
                if not im:
                    continue
                base, data = im
                code = bytearray(data[s.addr - base:s.addr - base + s.size])
                for e in self.g.out[s]:
                    o = e.at - s.addr
                    if 0 <= o <= len(code) - 4:
                        code[o:o + 4] = b"\0\0\0\0"
                groups[bytes(code)].append(s)
            self._twins = {}
            for members in groups.values():
                if len(members) > 1:
                    for s in members:
                        self._twins[s] = [x for x in members if x is not s]
        return self._twins

    # -- earlier proposals ---------------------------------------------
    def proposals(self, name: str) -> list[tuple[str, list[str]]]:
        if self._proposals is None:
            self._proposals = collections.defaultdict(list)
            for d in NAMES_DIRS:
                if not d.is_dir():
                    continue
                for f in sorted(d.glob("*.tsv")):
                    if f.name.endswith(("_map.tsv", "_in.tsv")):
                        continue
                    for line in f.read_text(errors="replace").splitlines():
                        cols = line.split("\t")
                        if len(cols) >= 3 and cols[0] in ("func", "data") \
                                and (f.name, cols[2:]) not in self._proposals[cols[1]]:
                            self._proposals[cols[1]].append((f.name, cols[2:]))
        return self._proposals.get(name, [])


def signature(sym: Sym) -> str:
    """The definition header of a C function, from its own source."""
    p = source_of(sym)
    if p is None or p.suffix == ".s":
        return ""
    text = p.read_text(errors="replace")
    m = re.search(r"^[^\n;{}#/]*\b" + re.escape(sym.name) + r"\s*\([^;{]*\)\s*\{", text, re.M)
    return " ".join(m.group()[:-1].split()) if m else ""


def weak_bindings(path: Path, symbols: set) -> list[str]:
    text = re.sub(r"/\*.*?\*/|//[^\n]*|\"(\\.|[^\"\\])*\"", " ", path.read_text(errors="replace"), flags=re.S)
    out = []
    for w in sorted(set(WORD.findall(text))):
        if w in symbols or w in C_WORDS:
            continue
        if (len(w) <= 2 and w not in FINE_SHORT) or GENERATED.match(w):
            out.append(w)
    return out


# ---------------------------------------------------------------- commands

def cmd_status(ev: Evidence, args: list[str]) -> int:
    g = ev.g
    rows = collections.defaultdict(lambda: [0, 0, 0, 0])
    for s in g.syms:
        mod = "main (sdk)" if is_sdk(s) else s.module
        r = rows[mod]
        r[(0 if s.is_func else 2) + (1 if s.anon else 0)] += 1
    print(f"{'module':<12}{'func named':>11}{'anon':>6}{'data named':>12}{'anon':>6}")
    tot = [0, 0, 0, 0]
    for mod in sorted(rows):
        r = rows[mod]
        tot = [a + b for a, b in zip(tot, r)]
        print(f"{mod:<12}{r[0]:>11}{r[1]:>6}{r[2]:>12}{r[3]:>6}")
    print(f"{'total':<12}{tot[0]:>11}{tot[1]:>6}{tot[2]:>12}{tot[3]:>6}")
    named, all_ = tot[0] + tot[2], sum(tot)
    print(f"named {named}/{all_} ({100.0 * named / all_:.1f}%)")
    ready = sum(1 for s in g.syms if s.anon and ev.readiness(s)[0] > 0)
    print(f"anonymous with at least one named reference: {ready}")
    if "--bindings" in args:
        i = args.index("--bindings")
        n = int(args[i + 1]) if i + 1 < len(args) and args[i + 1].isdigit() else 20
        symbols = set(g.by_name)
        sources = {}
        for s in g.syms:
            if not s.is_func:
                continue
            p = source_of(s)
            if p is None or p.suffix != ".c":
                continue
            sources[p] = sources.get(p, False) or not s.anon
        found, total = [], 0
        for path, named_source in sources.items():
            weak = weak_bindings(path, symbols)
            total += len(weak)
            if weak and named_source:
                found.append((len(weak), path.name.split(".")[0], weak))
        print(f"weak local names (lexical): {total} in {len(sources)} C files")
        for count, name, weak in sorted(found, reverse=True)[:n]:
            print(f"  {count:>3} {name}: {' '.join(weak[:14])}{' ...' if count > 14 else ''}")
    return 0


def _opt(args: list[str], flag: str, default=None):
    if flag in args:
        i = args.index(flag)
        if i + 1 >= len(args):
            sys.exit(f"{flag} needs a value")
        return args[i + 1]
    return default


def select(ev: Evidence, args: list[str]) -> list[Sym]:
    kind, module = _opt(args, "--kind"), _opt(args, "--module")
    min_named = int(_opt(args, "--min-named", "0"))
    out = []
    for s in ev.g.syms:
        if not s.anon:
            continue
        if kind == "func" and not s.is_func or kind == "data" and s.is_func:
            continue
        if module and s.module != module:
            continue
        if ev.readiness(s)[0] < min_named:
            continue
        if "--fresh" in args and ev.held(s.name):
            continue
        out.append(s)
    return out


def body_share(ev: Evidence, sym: Sym) -> float:
    """Share of what a function calls and loads that is named (1.0 for a
    leaf): how much of its body reads without naming anything else."""
    out = _uniq(e.dst for e in ev.g.out[sym])
    return sum(1 for s in out if not s.anon) / len(out) if out else 1.0


def unlock_count(ev: Evidence, sym: Sym) -> int:
    """Anonymous symbols that would gain a named reference."""
    return sum(1 for s in ev.related(sym) if s.anon)


def next_by(ev: Evidence, syms: list[Sym], by: str, n: int) -> int:
    sg = ev.signals
    rows = []
    for s in syms:
        pred = sg.predict(s) if s.is_func else None
        conf = pred["right"] / pred["of"] if pred and pred["of"] else 0.0
        rows.append((s, body_share(ev, s) if s.is_func else 0.0, unlock_count(ev, s), conf, pred))
    order = {"body": lambda r: (-r[1], -r[2], r[0].size, r[0].module, r[0].addr),
             "unlock": lambda r: (-r[2], -r[1], r[0].module, r[0].addr),
             "confidence": lambda r: (-r[3], -(r[4]["margin"] if r[4] else 0), r[0].module, r[0].addr)}
    if by not in order:
        sys.exit("--by takes body, unlock or confidence")
    rows.sort(key=order[by])
    print(f"{len(rows)} anonymous by {by}; showing {min(n, len(rows))}")
    print("symbol\tmodule\tsize\tbody named\tunlocks\theld\tshape\tprefix (measured)")
    for s, body, unlock, conf, pred in rows[:n]:
        shape = sg.shape(s)[0] if s.is_func else ""
        hint = f"{pred['prefix']} {100 * conf:.0f}%{' propagated' if pred['how'] != 'direct' else ''}" if pred else ""
        if not s.is_func:
            hint = sg.data_hint(s).split(" (")[0]
        print(f"{s.name}\t{s.module}\t{s.size:#x}\t{100 * body:.0f}%\t{unlock}\t{ev.held(s.name) or ''}\t"
              f"{'' if shape == 'other' else shape}\t{hint}")
    return 0


def cmd_next(ev: Evidence, args: list[str]) -> int:
    n = int(_opt(args, "-n", "30"))
    syms = select(ev, args)
    if "--by" in args:
        return next_by(ev, syms, _opt(args, "--by"), n)

    def key(s):
        named, total = ev.readiness(s)
        return (-(named / total if total else 0), -named, s.module, s.addr)
    syms.sort(key=key)
    print(f"{len(syms)} anonymous; showing {min(n, len(syms))}")
    print("symbol\tmodule\tsize\tnamed/refs\tprefix (approx)\tnamed references")
    for s in syms[:n]:
        named, total = ev.readiness(s)
        names = [x.name for x in ev.related(s) if not x.anon]
        print(f"{s.name}\t{s.module}\t{s.size:#x}\t{named}/{total}\t{ev.prefix_hint(s)}\t"
              + " ".join(names[:6]) + (" ..." if len(names) > 6 else ""))
    return 0


def _some(names: list[str], n: int = 6) -> str:
    return " ".join(names[:n]) + (f" ... {len(names) - n} more" if len(names) > n else "")


def measured_lines(ev: Evidence, sym: Sym) -> list[str]:
    """The namesignal.py evidence for one symbol, as brief lines."""
    sg, out = ev.signals, []
    if not sym.is_func:
        hint = sg.data_hint(sym) if sym.kind != "label" else ""
        return [f"prefix (measured, from users): {hint}"] if hint else []
    hint = sg.hint(sym)
    if hint:
        out.append(f"prefix (measured): {hint}")
    unit = sg.unit(sym)
    if unit:
        members, data = unit
        named = [x.name for x in members if not x.anon and x is not sym]
        same, pairs = sg.unit_pairs()
        out.append(f"unit (inferred source file; named pairs in one unit share a prefix "
                   f"{100.0 * same / max(pairs, 1):.0f}% of the time): {len(members)} functions {members[0].name} .. "
                   f"{members[-1].name} share private data {_some([d.name for d in data], 3)}; "
                   f"named members ({len(named)}): {_some(named) or 'none'}")
    shape, detail = sg.shape(sym)
    if shape and shape != "other":
        verbs = sg.shape_verbs().get(shape)
        out.append(f"shape: {shape}{' ' + detail if detail else ''}"
                   + (f"; the {sum(verbs.values())} named {shape} functions start with: "
                      + ", ".join(f"{v} {n}" for v, n in verbs.most_common(4)) if verbs else ""))
    for how, src, peers in sg.roles(sym):
        if how.startswith("arg:"):
            _, callee, index = how.split(":")
            named = sorted(x.name for x in peers if not x.anon)
            out.append(f"address passed: argument {index} of {callee} in {src.name}; "
                       f"{len(peers)} other functions go there, named ({len(named)}): {_some(named) or 'none'}")
        else:
            out.append(f"address passed: {how.replace(':', ' to ', 1)} in {src.name}")
    flow = sg.flow(sym)
    if flow:
        parts = []
        for i, c in enumerate(flow):
            top = [f"{a}{' x' + str(n) if n > 1 else ''}" for a, n in c.most_common(4) if a != "expr"]
            if top:
                parts.append(f"#{i} " + ", ".join(top) + (" ..." if len(c) > 4 else ""))
        if parts:
            out.append(f"callers pass ({sum(flow[0].values())} call sites): " + "; ".join(parts))
    return out


def brief(ev: Evidence, sym: Sym, lines: int = 80) -> str:
    g, out = ev.g, []
    named, total = ev.readiness(sym)
    out.append(f"## {sym.name}")
    out.append(f"{sym.kind} {sym.module} {sym.addr:#010x} size {sym.size:#x}"
               + ("" if sym.sized else " (to the next symbol)")
               + (" thumb" if sym.thumb else "") + f"; named references {named}/{total}")
    src = source_of(sym)
    if src:
        out.append(f"source: {src.relative_to(ROOT)}")
    gh = ROOT / "build" / "ghidra" / "c" / (sym.name + ".c")
    if gh.exists():
        out.append(f"ghidra: {gh.relative_to(ROOT)}")
    hint = ev.prefix_hint(sym)
    if hint:
        out.append(f"prefix (approximate vote): {hint}")
    out.extend(measured_lines(ev, sym))
    s = ev.string_at(sym)
    if s:
        out.append(f"ROM string: {s!r}")

    def listing(title, syms, sig=False):
        if not syms:
            return
        syms = sorted(syms, key=lambda x: (x.anon, x.name))
        out.append(f"{title} ({len(syms)}, {sum(1 for x in syms if not x.anon)} named):")
        for x in syms[:40]:
            extra = (signature(x) if sig and not x.anon else "") or ""
            text = ev.string_at(x)
            if text:
                extra = f"ROM string {text[:60]!r}"
            out.append(f"  {x.name}" + (f"    {extra}" if extra else ""))
        if len(syms) > 40:
            out.append(f"  ... {len(syms) - 40} more")
    if sym.is_func:
        listing("called by", g.callers(sym))
        listing("calls", g.callees(sym), sig=True)
        listing("uses data / takes address of", g.loads(sym))
        listing("address held by", g.loaders(sym))
    else:
        listing("used by", _uniq(e.src for e in g.inn[sym]))
        listing("points to", _uniq(e.dst for e in g.out[sym]))
    for table, index, entries in ev.tables(sym):
        lo, hi = max(0, index - 3), index + 4
        out.append(f"table {table.name}: entry {index} of {len(entries)}; entries {lo}-{min(hi, len(entries)) - 1}: "
                   + " ".join(x.name for x in entries[lo:hi]))
    if sym.is_func:
        before, after = g.neighbours(sym, 3)
        out.append("address neighbours (adjacency only): " + " ".join(x.name for x in before)
                   + " | " + " ".join(x.name for x in after))
        tw = ev.twins().get(sym)
        if tw:
            out.append("same code as: " + " ".join(x.name for x in tw))
    for fname, cols in ev.proposals(sym.name):
        out.append(f"earlier proposal ({fname}): " + " | ".join(c for c in cols if c)[:300])
    if src and lines and sym.is_func:
        text = src.read_text(errors="replace").splitlines()
        out.append("```" + ("" if src.suffix == ".s" else "c"))
        out.extend(text[:lines])
        if len(text) > lines:
            out.append(f"/* ... {len(text) - lines} more lines in {src.relative_to(ROOT)} */")
        out.append("```")
    return "\n".join(out)


def _uniq(it):
    seen, out = set(), []
    for x in it:
        if x not in seen:
            seen.add(x)
            out.append(x)
    return out


def cmd_brief(ev: Evidence, args: list[str]) -> int:
    lines = int(_opt(args, "--lines", "80"))
    names = [a for i, a in enumerate(args) if not a.startswith("--") and (i == 0 or args[i - 1] != "--lines")]
    if not names:
        sys.exit("usage: names.py brief SYM [--lines N]")
    rc = 0
    for name in names:
        sym = ev.g.by_name.get(name)
        if sym is None:
            print(f"no symbol {name} (try: python3 tools/rename.py which {name})", file=sys.stderr)
            rc = 1
            continue
        print(brief(ev, sym, lines))
    return rc


def cmd_twins(ev: Evidence, args: list[str]) -> int:
    show_all = "--all" in args
    seen, count = set(), 0
    for s in sorted(ev.twins(), key=lambda s: (s.module, s.addr)):
        if s in seen:
            continue
        group = [s] + ev.twins()[s]
        seen.update(group)
        anon = [x for x in group if x.anon]
        named = [x for x in group if not x.anon]
        if not anon or (not named and not show_all):
            continue
        count += len(anon)
        print(" ".join(x.name for x in anon) + "\t= " + (" ".join(x.name for x in named) or "(no named twin)"))
    print(f"{count} anonymous functions listed", file=sys.stderr)
    return 0


def unit_runs(ev: Evidence, funcs: list[Sym], size: int) -> list[list[Sym]]:
    """Address-ordered packs that keep inferred source files whole and
    never join two modules. Functions outside any unit fill the space
    between. A pack may run a quarter over size to fit its last unit.
    A larger unit gets its own pack."""
    sg = ev.signals
    sg.units()
    groups = []                      # runs sharing one unit (or no unit)
    for s in funcs:
        key = (s.module, sg._unit_of.get(s))
        if groups and groups[-1][0] == key:
            groups[-1][1].append(s)
        else:
            groups.append((key, [s]))
    packs, cur, limit = [], [], size + size // 4
    for (module, unit), members in groups:
        if unit is None:                 # no unit: any cut is as good as another
            for s in members:
                if cur and (cur[-1].module != module or len(cur) >= size):
                    packs.append(cur)
                    cur = []
                cur.append(s)
            continue
        if cur and (cur[-1].module != module or len(cur) + len(members) > limit):
            packs.append(cur)
            cur = []
        cur.extend(members)
    if cur:
        packs.append(cur)
    return packs


def make_packs(ev: Evidence, syms: list[Sym], size: int, units: bool = False) -> list[list[Sym]]:
    """Address-ordered runs of functions, each with the anonymous data
    whose first referencing function is in the run; leftover data last."""
    wanted = set(syms)
    funcs = sorted((s for s in syms if s.is_func), key=lambda s: (s.module, s.addr))
    packs, cur = [], []
    for s in ([] if units else funcs):
        if cur and (len(cur) >= size or cur[-1].module != s.module):
            packs.append(cur)
            cur = []
        cur.append(s)
    if cur:
        packs.append(cur)
    if units:
        packs = unit_runs(ev, funcs, size)
    owner = {}
    for i, pack in enumerate(packs):
        for s in pack:
            owner[s] = i
    extra = collections.defaultdict(list)
    loose = []
    for d in sorted((s for s in syms if not s.is_func), key=lambda s: (s.module, s.addr)):
        users = sorted((e.src for e in ev.g.inn[d] if e.src in owner), key=lambda s: (s.module, s.addr))
        if users:
            extra[owner[users[0]]].append(d)
        else:
            loose.append(d)
    out = [pack + extra[i] for i, pack in enumerate(packs)]
    for i in range(0, len(loose), size):
        out.append(loose[i:i + size])
    assert sum(len(p) for p in out) == len(wanted)
    return out


def cmd_pack(ev: Evidence, args: list[str]) -> int:
    size = int(_opt(args, "--size", "40"))
    limit = int(_opt(args, "--limit", "0"))
    lines = int(_opt(args, "--lines", "60"))
    outdir = Path(_opt(args, "--out", str(PACKS)))
    syms = select(ev, args)
    units = "--units" in args
    packs = make_packs(ev, syms, size, units)

    def score(pack):
        r = [ev.readiness(s) for s in pack]
        return -sum(n / t for n, t in r if t) / len(pack)
    packs.sort(key=lambda p: (score(p), p[0].module, p[0].addr))
    if limit:
        packs = packs[:limit]
    outdir.mkdir(parents=True, exist_ok=True)
    for name in ("names_propose_prompt.txt", "names_verify_prompt.txt"):
        (outdir / name.replace("names_", "").upper().replace("_PROMPT.TXT", "_PROMPT.txt")).write_text(
            (TOOLS / name).read_text())
    index = ["pack\tsymbols\tfunctions\tmodule\tfirst\tnamed_reference_share"]
    for i, pack in enumerate(packs, 1):
        rows = ["kind\tsymbol\tmodule\taddress\tsize\tnamed_refs\tprefix_hint" + ("\tprefix_measured" if units else "")]
        briefs = []
        for s in pack:
            named, total = ev.readiness(s)
            rows.append(f"{'func' if s.is_func else 'data'}\t{s.name}\t{s.module}\t{s.addr:#010x}\t"
                        f"{s.size:#x}\t{named}/{total}\t{ev.prefix_hint(s)}")
            if units:
                sg = ev.signals
                rows[-1] += "\t" + (sg.hint(s) if s.is_func else sg.data_hint(s))
            briefs.append(brief(ev, s, lines))
        (outdir / f"{i:03d}_in.tsv").write_text("\n".join(rows) + "\n")
        (outdir / f"{i:03d}_brief.md").write_text("\n\n".join(briefs) + "\n")
        index.append(f"{i:03d}\t{len(pack)}\t{sum(1 for s in pack if s.is_func)}\t{pack[0].module}\t"
                     f"{pack[0].name}\t{-score(pack):.2f}")
    (outdir / "INDEX.tsv").write_text("\n".join(index) + "\n")
    print(f"{len(packs)} packs, {sum(len(p) for p in packs)} symbols -> {outdir}")
    print("per pack: NNN_in.tsv (rows), NNN_brief.md (evidence); prompts: PROPOSE_PROMPT.txt, VERIFY_PROMPT.txt")
    return 0


def cmd_stale(ev: Evidence, args: list[str]) -> int:
    """Pack by pack: how many rows are still anonymous symbols."""
    import rename
    outdir = Path(args[0]) if args else PACKS
    files = sorted(outdir.rglob("*_in.tsv"))
    if not files:
        print(f"no NNN_in.tsv under {outdir}")
        return 1
    current = {}
    for line in (TOOLS / "renames.txt").read_text().splitlines():
        parts = line.split()
        if len(parts) == 2:
            current[parts[0]] = parts[1]
    print("pack\trows\tanonymous\trenamed\tgone\tstate")
    for f in files:
        names = [ln.split("\t")[1] for ln in f.read_text().splitlines()[1:] if "\t" in ln]
        live = sum(1 for n in names if n in ev.g.by_name and is_anon(n))
        renamed = 0
        for n in names:
            new = n
            for _ in range(8):
                if new not in current:
                    break
                new = current[new]
            renamed += new != n and new in ev.g.by_name
        gone = len(names) - live - renamed
        done = [s for s in ("_proposed", "_high", "_out") if f.with_name(f.name.replace("_in", s)).exists()]
        state = "done" if live == 0 else ("fresh" if live == len(names) else "partly stale: pack again")
        print(f"{f.relative_to(outdir).as_posix()[:-7]}\t{len(names)}\t{live}\t{renamed}\t{gone}\t{state}"
              + (" (has " + " ".join(d[1:] for d in done) + ")" if done else ""))
    return 0


def cmd_high(ev: Evidence, args: list[str]) -> int:
    if not args:
        sys.exit("usage: names.py high NNN_proposed.tsv...")
    for arg in args:
        src = Path(arg)
        rows = [ln for ln in src.read_text().splitlines()
                if len(ln.split("\t")) >= 4 and ln.split("\t")[3].strip() == "high" and ln.split("\t")[2].strip()]
        name = src.name.replace("_proposed", "_high") if "_proposed" in src.name else src.stem + "_high.tsv"
        dst = src.with_name(name)
        dst.write_text("".join(r + "\n" for r in rows))
        print(f"{dst}: {len(rows)} high rows")
    return 0


def cmd_backtest(ev: Evidence, args: list[str]) -> int:
    total = voted = right = 0
    for s in ev.g.syms:
        if not s.is_func or s.anon or is_sdk(s) or s.module == "itcm" or not prefix_of(s.name):
            continue
        total += 1
        votes = ev.prefix_votes(s)
        if votes:
            voted += 1
            right += votes.most_common(1)[0][0] == prefix_of(s.name)
    print(f"named game functions {total}: {voted} get a vote, top vote right for {right} "
          f"({100.0 * right / max(voted, 1):.0f}% of voted)")
    import namesignal
    print("\n".join(namesignal.backtest(ev.signals)))
    return 0


def read_rows(path: Path) -> list[tuple[str, str, str]]:
    """(kind, old, new) from a two-column or naming-agent table; rows
    with verdict drop or no name are skipped."""
    rows = []
    for line in path.read_text().splitlines():
        line = line.split("#")[0].rstrip()
        if not line.strip():
            continue
        cols = [c.strip() for c in line.split("\t")]
        if len(cols) >= 3 and cols[0] in ("func", "data"):
            if len(cols) >= 4 and cols[3] == "drop":
                continue
            if cols[2]:
                rows.append((cols[0], cols[1], cols[2]))
            continue
        parts = line.split()
        if len(parts) == 2:
            rows.append(("", parts[0], parts[1]))
        elif cols[0] not in ("kind",):
            sys.exit(f"cannot read line: {line!r}")
    return rows


def lint_rows(ev: Evidence, rows: list[tuple[str, str, str]]) -> tuple[list[str], list[str]]:
    errors, warnings = [], []
    existing = {s.name.replace("_", "").lower(): s.name for s in ev.g.syms if not s.anon}
    prefixes = collections.Counter(p for p in (prefix_of(s.name) for s in ev.g.syms) if p)
    renamed = {}
    for line in (TOOLS / "renames.txt").read_text().splitlines():
        parts = line.split()
        if len(parts) == 2:
            renamed[parts[0]] = parts[1]
    for kind, old, new in rows:
        sym = ev.g.by_name.get(old)
        if sym is None:
            now = renamed.get(old)
            errors.append(f"{old} -> {new}: OLD is not a symbol"
                          + (f" (already renamed to {now})" if now else ""))
            continue
        if kind and (kind == "func") != sym.is_func:
            errors.append(f"{old} -> {new}: row says {kind}, the symbol is {sym.kind}")
        if is_anon(new) or ADDRESS_IN_NAME.search(new):
            errors.append(f"{old} -> {new}: an address in a name is not descriptive")
            continue
        clash = existing.get(new.replace("_", "").lower())
        if clash and clash != new:
            warnings.append(f"{old} -> {new}: differs from existing {clash} only by case or underscores")
        if sym.module.startswith("ov"):
            for fn, others in ev.stray_users(sym):
                warnings.append(f"{old} -> {new}: {fn}'s source uses this name, but its reference "
                                + (f"can also reach {' '.join(o.name for o in others)}" if others
                                   else "is not a relocation to this symbol")
                                + "; confirm which overlay it reaches before renaming")
        if is_sdk(sym) or SDK_PREFIX.match(new):
            continue
        # A zero-size assembly label can be a callable entry point.
        if sym.is_func or (sym.kind == "label" and GAME_FUNC.match(new)):
            if not GAME_FUNC.match(new):
                warnings.append(f"{old} -> {new}: game function not in Module_VerbNoun form")
            elif prefixes[new.split("_")[0]] == 0:
                warnings.append(f"{old} -> {new}: new module prefix {new.split('_')[0]}_ "
                                f"(vote here: {ev.prefix_hint(sym) or 'none'})")
        elif not GLOBAL.match(new):
            warnings.append(f"{old} -> {new}: game global not in gCamelCase form")
    return errors, warnings


def cmd_lint(ev: Evidence, args: list[str]) -> int:
    if len(args) != 1:
        sys.exit("usage: names.py lint FILE")
    import rename
    rows = read_rows(Path(args[0]))
    errors, warnings = lint_rows(ev, rows)
    _, bad = rename.validate([(old, new) for _, old, new in rows])
    errors += [b for b in bad if not any(e.startswith(b) for e in errors)]
    for w in warnings:
        print("warning: " + w)
    for e in errors:
        print("error: " + e)
    print(f"{len(rows)} rows: {len(errors)} errors, {len(warnings)} warnings")
    return 1 if errors else 0


COMMANDS = {"status": cmd_status, "next": cmd_next, "brief": cmd_brief, "twins": cmd_twins,
            "pack": cmd_pack, "stale": cmd_stale, "high": cmd_high, "lint": cmd_lint, "backtest": cmd_backtest}


def main(argv: list[str]) -> int:
    if not argv or argv[0] not in COMMANDS:
        print(__doc__, file=sys.stderr)
        return 2
    return COMMANDS[argv[0]](Evidence(), argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
