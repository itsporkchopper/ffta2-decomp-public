#!/usr/bin/env python3
"""Symbol reference graph from the dsd config, for the naming tools.

    namegraph.py stats            counts: symbols, edges, unresolved relocs
    namegraph.py refs NAME        what NAME references and what references it

Library use: `g = Graph.load()`; then `g.syms` (every symbol), `g.by_name`,
`g.out[sym]` / `g.inn[sym]` (lists of Edge), `g.neighbours(sym, n)`.

Exact: symbols and relocations are read from every symbols.txt and
relocs.txt under config/, so an edge exists exactly when the ROM has a
call or a pool/data word pointing at the target. Symbols are keyed by
(module, address): overlays share address ranges, and a name alone is
only unique because rename.py keeps it so.

Approximate:
- Data and bss with no explicit size are taken to end at the next
  storage symbol of the module (the last one: 1 MiB on). Typed data
  uses its declared width, and a zero-width data alias can be a
  relocation target without owning any storage. A relocation into the
  gap after a function is attached to that function.
- A relocation tagged `overlays(a,b,...)` is resolved to every listed
  overlay that has a symbol at that address (edge.ambiguous is set).
- References that need no relocation are invisible: a branch inside a
  function, a pc-relative Thumb call in the same module, an address
  computed at run time.
- neighbours() is address adjacency. The original translation units are
  unknown, so adjacency supports a shared module prefix at most.

Read-only; needs nothing but config/.
"""
from __future__ import annotations
import bisect
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, module_dirs  # noqa: E402

SYM_RE = re.compile(r"^(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:0x([0-9a-f]+)")
REL_RE = re.compile(r"^from:0x([0-9a-f]+) kind:(\w+)(?:\([^)]*\))? to:0x([0-9a-f]+)"
                    r"(?: add:(-?0x[0-9a-f]+|-?\d+))? module:(\S+)")
DATA_TYPE_RE = re.compile(r"(byte|short|word)(?:\[(0x[0-9a-fA-F]+|[0-9]+)\])?")
DATA_WIDTHS = {"byte": 1, "short": 2, "word": 4}
LAST_SIZE = 0x100000   # assumed extent of a module's last unsized symbol
ANON_RE = re.compile(r"^(func|data)_(ov\d+_)?[0-9a-f]{8}$")


def is_anon(name: str) -> bool:
    """True for an address placeholder (func_ADDR, data_ovNNN_ADDR)."""
    return bool(ANON_RE.match(name))


class Sym:
    __slots__ = ("name", "kind", "module", "addr", "size", "thumb", "sized")

    def __init__(self, name, kind, module, addr, size, thumb, sized):
        self.name, self.kind, self.module, self.addr = name, kind, module, addr
        self.size, self.thumb, self.sized = size, thumb, sized

    @property
    def is_func(self) -> bool:
        return self.kind == "function"

    @property
    def anon(self) -> bool:
        return is_anon(self.name)

    @property
    def key(self):
        return (self.module, self.addr)

    def __repr__(self):
        return f"<{self.name} {self.kind} {self.module}:{self.addr:#010x}>"


class Edge:
    __slots__ = ("src", "dst", "kind", "at", "offset", "ambiguous")

    def __init__(self, src, dst, kind, at, offset, ambiguous):
        self.src, self.dst, self.kind, self.at = src, dst, kind, at
        self.offset, self.ambiguous = offset, ambiguous

    @property
    def is_call(self) -> bool:
        return self.kind.startswith(("arm_call", "thumb_call"))


def _target_modules(tag: str) -> list[str]:
    m = re.match(r"overlays?\(([\d,]+)\)", tag)
    if m:
        return ["ov%03d" % int(n) for n in m.group(1).split(",")]
    return [tag]


def parse_symbols(text: str, module: str) -> list[Sym]:
    out = []
    for line in text.splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        name, kind, attrs, addr = m.group(1), m.group(2), m.group(3) or "", int(m.group(4), 16)
        sm = re.search(r"size=0x([0-9a-f]+)", attrs)
        size = int(sm.group(1), 16) if sm else None
        data = DATA_TYPE_RE.fullmatch(attrs) if kind == "data" else None
        if data:
            element, length = data.groups()
            count = int(length, 16 if length.startswith("0x") else 10) if length else 1
            size = DATA_WIDTHS[element] * count
        out.append(Sym(name, kind, module, addr, size if size is not None else 0,
                       "thumb" in attrs.split(","), size is not None))
    return out


def parse_relocs(text: str) -> list[tuple[int, str, int, str]]:
    out = []
    for line in text.splitlines():
        m = REL_RE.match(line)
        if m:
            out.append((int(m.group(1), 16), m.group(2), int(m.group(3), 16), m.group(5)))
    return out


class Graph:
    def __init__(self, symbols: dict[str, list[Sym]], relocs: dict[str, list]):
        """symbols: module -> [Sym]; relocs: module -> [(from, kind, to, tag)]."""
        self.syms: list[Sym] = []
        self.by_name: dict[str, Sym] = {}
        self.mod: dict[str, list[Sym]] = {}
        self._ranges: dict[str, list[Sym]] = {}
        self._addrs: dict[str, list[int]] = {}
        self._aliases: dict[tuple[str, int], Sym] = {}
        self.out: dict[Sym, list[Edge]] = {}
        self.inn: dict[Sym, list[Edge]] = {}
        self.unresolved: list[tuple[str, int, str, int, str]] = []
        for module, syms in symbols.items():
            syms = sorted(syms, key=lambda s: (s.addr, s.kind == "label"))
            # A label inside a function (_ll_sdiv in _ll_udiv's body) is a
            # name, not a container: keep it findable, off the range table.
            self.mod[module] = [s for s in syms if s.kind != "label"]
            ranged = []
            for s in self.mod[module]:
                if s.kind == "data" and s.sized and s.size == 0:
                    self._aliases.setdefault(s.key, s)
                else:
                    ranged.append(s)
            for i, s in enumerate(ranged):
                if not s.sized:
                    nxt = ranged[i + 1].addr if i + 1 < len(ranged) else s.addr + LAST_SIZE
                    s.size = max(nxt - s.addr, 1)
            self._ranges[module] = ranged
            self._addrs[module] = [s.addr for s in ranged]
            for s in syms:
                self.syms.append(s)
                self.by_name.setdefault(s.name, s)
                self.out[s] = []
                self.inn[s] = []
        for module, rels in relocs.items():
            for frm, kind, to, tag in rels:
                src = self.containing(module, frm, loose=True)
                cands = []
                for tm in _target_modules(tag):
                    d = self._aliases.get((tm, to)) or self.containing(tm, to)
                    if d is not None:
                        cands.append(d)
                if src is None or not cands:
                    self.unresolved.append((module, frm, kind, to, tag))
                    continue
                for d in cands:
                    e = Edge(src, d, kind, frm, to - d.addr, len(cands) > 1)
                    self.out[src].append(e)
                    self.inn[d].append(e)

    @classmethod
    def load(cls, root: Path = ROOT) -> "Graph":
        symbols, relocs = {}, {}
        base = root / "config" / "usa" / "arm9"
        for module, d in module_dirs():
            d = base / d.relative_to(next(iter(module_dirs()))[1])
            f = d / "symbols.txt"
            if f.exists():
                symbols[module] = parse_symbols(f.read_text(), module)
            f = d / "relocs.txt"
            if f.exists():
                relocs[module] = parse_relocs(f.read_text())
        return cls(symbols, relocs)

    def containing(self, module: str, addr: int, loose: bool = False):
        """The symbol whose range holds addr; loose also takes the gap
        after a function (its literal pool padding)."""
        addrs = self._addrs.get(module)
        if not addrs:
            return None
        i = bisect.bisect_right(addrs, addr) - 1
        if i < 0:
            return None
        s = self._ranges[module][i]
        if addr < s.addr + s.size or loose:
            return s
        return None

    def neighbours(self, sym: Sym, n: int = 3) -> tuple[list[Sym], list[Sym]]:
        """The n symbols of the same kind class before and after sym."""
        peers = [s for s in self.mod[sym.module] if s.is_func == sym.is_func]
        i = peers.index(sym)
        return peers[max(0, i - n):i], peers[i + 1:i + 1 + n]

    def callers(self, sym: Sym) -> list[Sym]:
        return _uniq(e.src for e in self.inn[sym] if e.is_call)

    def callees(self, sym: Sym) -> list[Sym]:
        return _uniq(e.dst for e in self.out[sym] if e.is_call)

    def loads(self, sym: Sym) -> list[Sym]:
        """Symbols whose address sym holds (pool words, table entries)."""
        return _uniq(e.dst for e in self.out[sym] if not e.is_call)

    def loaders(self, sym: Sym) -> list[Sym]:
        """Symbols that hold sym's address."""
        return _uniq(e.src for e in self.inn[sym] if not e.is_call)


def _uniq(it):
    seen, out = set(), []
    for x in it:
        if x not in seen:
            seen.add(x)
            out.append(x)
    return out


def main(argv: list[str]) -> int:
    if len(argv) >= 1 and argv[0] == "stats":
        g = Graph.load()
        funcs = [s for s in g.syms if s.is_func]
        print(f"symbols {len(g.syms)}: {len(funcs)} functions, {len(g.syms) - len(funcs)} data/bss/label")
        edges = sum(len(v) for v in g.out.values())
        calls = sum(1 for v in g.out.values() for e in v if e.is_call)
        amb = sum(1 for v in g.out.values() for e in v if e.ambiguous)
        print(f"edges {edges}: {calls} calls, {edges - calls} loads, {amb} ambiguous")
        print(f"unresolved relocations {len(g.unresolved)}")
        return 0
    if len(argv) == 2 and argv[0] == "refs":
        g = Graph.load()
        s = g.by_name.get(argv[1])
        if s is None:
            print(f"no symbol {argv[1]}", file=sys.stderr)
            return 1
        print(f"{s.name} {s.kind} {s.module} {s.addr:#010x} size {s.size:#x}"
              + ("" if s.sized else " (to next symbol)"))
        for title, lst in (("callers", g.callers(s)), ("callees", g.callees(s)),
                           ("loads", g.loads(s)), ("loaded by", g.loaders(s))):
            print(f"{title} ({len(lst)}): " + " ".join(x.name for x in lst))
        return 0
    print(__doc__, file=sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
