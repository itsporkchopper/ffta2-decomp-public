#!/usr/bin/env python3
"""Measured naming signals: evidence that still works where a symbol's
neighbours are anonymous too. Used by names.py (brief, next, pack,
backtest); every number it prints is measured on the symbols that
already have names, at the moment it runs.

    namesignal.py backtest          the measurements behind every signal
    namesignal.py predict SYM...    module prefix prediction for symbols
    namesignal.py units [--module M]  inferred translation units
    namesignal.py roles             where function addresses are passed
    namesignal.py holdout OLDROOT   predict from an older checkout and score
                                    against the names landed since

Signals (all read from config/ and the matched sources):

- unit      A data symbol used by a handful of functions that all sit
            within 32 functions of each other is private to one source
            file, so the functions between its first and last user came
            from that file. Overlapping spans are merged into a unit.
- role      Where a function's address goes: argument N of a callee, a
            table entry. Functions in the same role are peers.
- shape     What a one-statement body is (namefacts.py), with the verbs
            the named functions of that shape carry.
- flow      What callers pass for each parameter.
- prefix    A module prefix predicted from unit, adjacency, shared
            private data, named globals, callers, callees, table peers
            and the function that passes the address. Each signal is
            weighted by its own leave-one-out accuracy, and the result
            is reported with the share of existing names a prediction
            of the same strength agrees with. A second pass lets
            confident predictions for anonymous functions vote
            ("propagated"), scored by hiding half the names.

Exact: units, roles, shapes and flows are facts of the ROM and sources.
Approximate: the prefix prediction, and the reading of a unit as one
source file (measured, not proven). The printed agreement is leave-one-
out over existing names, and it overstates how often the next name
landed will carry the predicted prefix: namers also open new prefixes
and choose between sibling ones. `holdout` measures that. 2026-11-26,
predicting from the tree of 11-25 (3,474 named) the 762 game functions
named by 11-26: margin>=4 right 86/99 (87%, leave-one-out said 99%),
>=3 66/75 (88%, said 93%), >=2 33/36 (92%), >=1 108/129 (84%), below
57/265 (22%, said 45%), propagated 64/70 (91%, said 90%); 69 of the 762
took a prefix that did not exist yet. So: margin 1 and up or propagated
is a lead worth reading first (about 6 in 7), below 1 is noise. Nothing
here proposes a name: a prefix is a place to start reading, and the
code decides.
"""
from __future__ import annotations
import collections
import math
import random
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from namegraph import Graph, Sym  # noqa: E402

MAX_SPAN = 32          # functions between the first and last user of private data
CO_USERS = 5           # shared-data signal: data with at most this many users
SIGNALS = ("unit", "adj1", "adj2", "codata", "gdata", "caller", "callee", "table", "passer")
BINS = (4.0, 3.0, 2.0, 1.0, 0.0)   # lower bounds of the margin classes
CONFIDENT = 3.0                    # margin that lets a prediction vote in the second pass
MIN_WEIGHT = 0.2
SDK_END = 0x0201d9d0


def prefix_of(name: str):
    from namegraph import is_anon
    if is_anon(name) or name.startswith("_") or "_" not in name:
        return None
    return name.split("_")[0]


def is_game(s: Sym) -> bool:
    return s.is_func and s.module != "itcm" and not (s.module == "main" and s.addr < SDK_END)


def verb_of(name: str) -> str:
    """First word after the module prefix: Unit_GetLevel -> Get."""
    m = re.match(r"[A-Z][a-z0-9]*", name.split("_", 1)[1] if "_" in name else "")
    return m.group() if m else ""


class Signals:
    def __init__(self, ev, facts: dict = None):
        self.ev, self.g = ev, ev.g
        self._facts = facts
        self.funcs = sorted((s for s in self.g.syms if is_game(s)), key=lambda s: (s.module, s.addr))
        self.idx = {s: i for i, s in enumerate(self.funcs)}
        self._users = {}
        self._units = None
        self._passers = None
        self._model = None
        self._prefixes = None
        self._callsites = None
        self._shape_verbs = None
        self._data_measure = None
        self._unit_pairs = None

    @property
    def facts(self) -> dict:
        if self._facts is None:
            import namefacts
            self._facts = namefacts.load()
        return self._facts

    def users(self, d: Sym) -> set:
        if d not in self._users:
            self._users[d] = {e.src for e in self.g.inn[d] if e.src.is_func}
        return self._users[d]

    # -- units ----------------------------------------------------------
    def units(self) -> list[tuple[int, int, list[Sym]]]:
        """(first, last, [private data]) index ranges into self.funcs."""
        if self._units is None:
            spans = []
            for d in self.g.syms:
                if d.is_func or d.kind == "label":
                    continue
                us = self.users(d)
                if len(us) < 2 or any(u not in self.idx for u in us):
                    continue
                ii = sorted(self.idx[u] for u in us)
                if self.funcs[ii[0]].module != self.funcs[ii[-1]].module or ii[-1] - ii[0] > MAX_SPAN:
                    continue
                spans.append((ii[0], ii[-1], d))
            spans.sort(key=lambda t: (t[0], t[1]))
            self._units, self._unit_of = [], {}
            for lo, hi, d in spans:
                if self._units and lo <= self._units[-1][1]:
                    u = self._units[-1]
                    self._units[-1] = (u[0], max(u[1], hi), u[2] + [d])
                else:
                    self._units.append((lo, hi, [d]))
            for n, (lo, hi, _) in enumerate(self._units):
                for i in range(lo, hi + 1):
                    self._unit_of[self.funcs[i]] = n
        return self._units

    def unit(self, s: Sym):
        """(member functions, private data) of s's unit, or None."""
        units = self.units()
        n = self._unit_of.get(s)
        if n is None:
            return None
        lo, hi, data = units[n]
        return self.funcs[lo:hi + 1], data

    def unit_pairs(self) -> tuple[int, int]:
        """(same prefix, all) over pairs of named functions in one unit."""
        if self._unit_pairs is None:
            pairs = same = 0
            for lo, hi, _ in self.units():
                labs = collections.Counter(p for p in (prefix_of(s.name) for s in self.funcs[lo:hi + 1]
                                                       if not s.anon) if p)
                n = sum(labs.values())
                pairs += n * (n - 1) // 2
                same += sum(c * (c - 1) // 2 for c in labs.values())
            self._unit_pairs = (same, pairs)
        return self._unit_pairs

    # -- roles ----------------------------------------------------------
    def passers(self) -> dict:
        """{function: [(passing function, how)]} from the sources."""
        if self._passers is None:
            self._passers = collections.defaultdict(list)
            self._roles = collections.defaultdict(list)
            for fn, fact in self.facts.items():
                src = self.g.by_name.get(fn)
                for name, how in fact["passed"]:
                    dst = self.g.by_name.get(name)
                    if src is None or dst is None or not dst.is_func:
                        continue
                    self._passers[dst].append((src, how))
                    if how.startswith("arg:") and dst not in self._roles[how]:
                        self._roles[how].append(dst)
        return self._passers

    def roles(self, s: Sym) -> list[tuple[str, Sym, list[Sym]]]:
        """(how, passing function, the other functions in that role)."""
        out, seen = [], set()
        for src, how in self.passers().get(s, []):
            if (how, src) in seen:
                continue
            seen.add((how, src))
            peers = [x for x in self._roles.get(how, []) if x is not s] if how.startswith("arg:") else []
            out.append((how, src, peers))
        return out

    def all_roles(self) -> dict:
        self.passers()
        return self._roles

    # -- shape and flow ---------------------------------------------------
    def shape(self, s: Sym) -> tuple[str, str]:
        fact = self.facts.get(s.name)
        return (fact["shape"], fact["detail"]) if fact else ("", "")

    def shape_verbs(self) -> dict:
        """{shape: Counter of verbs} over the named game functions."""
        if self._shape_verbs is not None:
            return self._shape_verbs
        out = self._shape_verbs = collections.defaultdict(collections.Counter)
        for s in self.funcs:
            if s.anon or not prefix_of(s.name):
                continue
            shape = self.shape(s)[0]
            if shape and shape != "other":
                out[shape][verb_of(s.name)] += 1
        return out

    def flow(self, s: Sym) -> list[collections.Counter]:
        """Per parameter, what the callers' sources pass."""
        if self._callsites is None:
            self._callsites = collections.defaultdict(list)
            for fact in self.facts.values():
                for callee, args in fact["calls"]:
                    self._callsites[callee].append(args)
        out = []
        for args in self._callsites.get(s.name, []):
            for i, a in enumerate(args):
                while len(out) <= i:
                    out.append(collections.Counter())
                out[i][a] += 1
        return out

    # -- prefix prediction ------------------------------------------------
    def global_prefix(self, name: str):
        """The known module prefix a gCamelCase global starts with."""
        if self._prefixes is None:
            self._prefixes = {p for p in (prefix_of(s.name) for s in self.funcs if not s.anon) if p}
        if not name.startswith("g"):
            return None
        best = None
        for i in range(len(name), 1, -1):
            if name[1:i] in self._prefixes:
                best = name[1:i]
                break
        return best

    def prefix_signals(self, s: Sym, lab) -> dict:
        """{signal: Counter of prefixes}; lab(sym) is the label in force."""
        out = {}

        def add(key, syms):
            c = collections.Counter(p for p in (lab(x) for x in syms if x is not s) if p)
            if c:
                out[key] = c
        g = self.g
        if s.is_func:
            u = self.unit(s)
            if u:
                add("unit", u[0])
            i = self.idx.get(s)
            if i is not None:
                near = lambda d: [self.funcs[j] for j in (i - d, i + d)  # noqa: E731
                                  if 0 <= j < len(self.funcs) and self.funcs[j].module == s.module]
                add("adj1", near(1))
                add("adj2", near(2))
            co = []
            for d in g.loads(s):
                if not d.is_func and len(self.users(d)) <= CO_USERS:
                    co.extend(self.users(d))
            add("codata", co)
            c = collections.Counter(p for p in (self.global_prefix(d.name) for d in g.loads(s)
                                                if not d.is_func and not d.anon) if p)
            if c:
                out["gdata"] = c
            add("caller", g.callers(s))
            add("callee", [c for c in g.callees(s) if is_game(c)])
            peers = []
            for _, _, entries in self.ev.tables(s):
                peers.extend(entries)
            add("table", peers)
            add("passer", [src for src, _ in self.passers().get(s, [])])
        else:
            add("user", self.users(s))
        return out

    def _score(self, sig: dict, weights: dict):
        score = collections.Counter()
        for key, c in sig.items():
            total = sum(c.values())
            for p, n in c.items():
                score[p] += weights.get(key, MIN_WEIGHT) * n / total
        if not score:
            return None, 0.0
        top = score.most_common(2)
        return top[0][0], top[0][1] - (top[1][1] if len(top) > 1 else 0.0)

    @staticmethod
    def _bin(margin: float) -> float:
        return next(b for b in BINS if margin >= b)

    def named(self) -> list[Sym]:
        return [s for s in self.funcs if not s.anon and prefix_of(s.name)]

    def measure(self, hidden: set = frozenset()) -> dict:
        """Signal accuracy, weights and calibration, predicting each
        named function (the hidden ones only, when given) from the rest."""
        def lab(x):
            return None if x.anon or x in hidden else prefix_of(x.name)
        test = [s for s in self.named() if not hidden or s in hidden]
        sigs = {s: self.prefix_signals(s, lab) for s in test}
        acc = {}
        for key in SIGNALS:
            hit = [sigs[s][key].most_common(1)[0][0] == prefix_of(s.name) for s in test if key in sigs[s]]
            acc[key] = (sum(hit), len(hit))
        weights = {k: max(MIN_WEIGHT, math.log((a + 1) / (n - a + 1))) for k, (a, n) in acc.items()}
        bins = {b: [0, 0] for b in BINS}
        voted = right = 0
        for s in test:
            p, margin = self._score(sigs[s], weights)
            if p is None:
                continue
            ok = p == prefix_of(s.name)
            voted += 1
            right += ok
            b = bins[self._bin(margin)]
            b[0] += ok
            b[1] += 1
        return {"test": len(test), "voted": voted, "right": right, "acc": acc, "weights": weights, "bins": bins}

    def _second_pass(self, labels: dict, weights: dict, targets) -> tuple[dict, dict]:
        """First-pass confident predictions for the unlabelled functions,
        then a second pass where those vote too."""
        first = {}
        for s in self.funcs:
            if s in labels:
                continue
            p, margin = self._score(self.prefix_signals(s, labels.get), weights)
            if p is not None and margin >= CONFIDENT:
                first[s] = p
        both = dict(labels)
        both.update(first)
        second = {}
        for s in targets:
            if s in labels or s in first:
                continue
            p, margin = self._score(self.prefix_signals(s, both.get), weights)
            if p is not None and margin >= CONFIDENT:
                second[s] = p
        return first, second

    def measure_propagation(self, weights: dict) -> tuple[int, int, int, int]:
        """Hide half the names; (right, total) of the first pass and of
        the second pass among the hidden ones."""
        named = self.named()
        hidden = set(random.Random(0).sample(named, len(named) // 2))
        labels = {s: prefix_of(s.name) for s in named if s not in hidden}
        first, second = self._second_pass(labels, weights, hidden)
        f = [first[s] == prefix_of(s.name) for s in hidden if s in first]
        t = [second[s] == prefix_of(s.name) for s in second]
        return sum(f), len(f), sum(t), len(t)

    def model(self) -> dict:
        if self._model is None:
            m = self.measure()
            labels = {s: prefix_of(s.name) for s in self.named()}
            anon = [s for s in self.funcs if s.anon]
            m["first"], m["second"] = self._second_pass(labels, m["weights"], anon)
            m["labels"] = labels
            m["prop"] = self.measure_propagation(m["weights"])
            self._model = m
        return self._model

    def predict(self, s: Sym):
        """None, or a dict: prefix, margin, right/of (held-out names at
        this strength), how ("direct" or "propagated"), parts."""
        if not s.is_func or not is_game(s):
            return None
        m = self.model()
        sig = self.prefix_signals(s, m["labels"].get)
        p, margin = self._score(sig, m["weights"])
        how = "direct"
        if s in m["second"]:
            both = dict(m["labels"])
            both.update(m["first"])
            sig = self.prefix_signals(s, both.get)
            p, margin = self._score(sig, m["weights"])
            how = "propagated"
        if p is None:
            return None
        if how == "direct":
            right, of = m["bins"][self._bin(margin)]
        else:
            right, of = m["prop"][2], m["prop"][3]
        parts = [f"{k} {sig[k][p]}/{sum(sig[k].values())}" for k in SIGNALS if k in sig and sig[k][p]]
        return {"prefix": p, "margin": margin, "right": right, "of": of, "how": how, "parts": parts}

    def hint(self, s: Sym) -> str:
        """One line for a brief or a table column; "" without a prediction."""
        r = self.predict(s)
        if not r or not r["of"]:
            return ""
        note = "after confident predictions vote; " if r["how"] == "propagated" else ""
        return (f"{r['prefix']} ({note}margin {r['margin']:.1f}, agrees with {r['right']}/{r['of']} = "
                f"{100.0 * r['right'] / r['of']:.0f}% of existing names at this strength; "
                f"from {', '.join(r['parts'])})")

    # -- data -------------------------------------------------------------
    def data_votes(self, d: Sym) -> collections.Counter:
        """Prefixes of the named game functions that use a data symbol."""
        return collections.Counter(p for p in (prefix_of(u.name) for u in self.users(d)
                                               if is_game(u) and not u.anon) if p)

    def measure_data(self) -> dict:
        """{single-prefix?: [right, total]} for named gPrefix globals."""
        if self._data_measure is not None:
            return self._data_measure
        out = self._data_measure = {True: [0, 0], False: [0, 0]}
        for d in self.g.syms:
            if d.is_func or d.anon:
                continue
            truth = self.global_prefix(d.name)
            votes = self.data_votes(d)
            if not truth or not votes:
                continue
            b = out[len(votes) == 1]
            b[0] += votes.most_common(1)[0][0] == truth
            b[1] += 1
        return out

    def data_hint(self, d: Sym) -> str:
        votes = self.data_votes(d)
        if not votes:
            return ""
        right, of = self.measure_data()[len(votes) == 1]
        p, n = votes.most_common(1)[0]
        return (f"{p} ({n}/{sum(votes.values())} named users; right for {right}/{of} = "
                f"{100.0 * right / max(of, 1):.0f}% of named globals "
                f"{'used under one prefix' if len(votes) == 1 else 'used under several prefixes'})")


def backtest(sg: Signals) -> list[str]:
    out = []
    m = sg.model()
    out.append(f"prefix prediction, each named game function predicted from the others: "
               f"{m['right']}/{m['voted']} right ({100.0 * m['right'] / max(m['voted'], 1):.1f}%), "
               f"{m['test'] - m['voted']} without a signal")
    out.append("  signal    alone right      weight")
    for k in SIGNALS:
        a, n = m["acc"][k]
        out.append(f"  {k:<9} {a:>5}/{n:<5} {100.0 * a / max(n, 1):>3.0f}%  {m['weights'][k]:.2f}")
    anon = [s for s in sg.funcs if s.anon]
    reach = collections.Counter()
    for s in anon:
        r = sg.predict(s)
        if r:
            reach[sg._bin(r["margin"]) if r["how"] == "direct" else "propagated"] += 1
    out.append("  strength   agrees (leave-one-out)   anonymous functions at this strength")
    for b in BINS:
        right, of = m["bins"][b]
        out.append(f"  margin>={b:<3} {right:>5}/{of:<5} {100.0 * right / max(of, 1):>3.0f}%  {reach[b]}")
    f_ok, f_n, s_ok, s_n = m["prop"]
    out.append(f"  half the names hidden: confident (margin>={CONFIDENT:g}) {f_ok}/{f_n} "
               f"{100.0 * f_ok / max(f_n, 1):.0f}%; propagated {s_ok}/{s_n} "
               f"{100.0 * s_ok / max(s_n, 1):.0f}%  {reach['propagated']}")
    units = sg.units()
    same, pairs = sg.unit_pairs()
    inside = sum(hi - lo + 1 for lo, hi, _ in units)
    anon_in = sum(1 for lo, hi, _ in units for s in sg.funcs[lo:hi + 1] if s.anon)
    out.append(f"units: {len(units)} hold {inside} functions ({anon_in} anonymous); named pairs in one unit "
               f"share a prefix {same}/{pairs} ({100.0 * same / max(pairs, 1):.0f}%)")
    for dist in (1, 5, 10):
        tot = ok = 0
        for i in range(len(sg.funcs) - dist):
            a, b = sg.funcs[i], sg.funcs[i + dist]
            pa, pb = prefix_of(a.name), prefix_of(b.name)
            if a.module == b.module and pa and pb:
                tot += 1
                ok += pa == pb
        out.append(f"  for comparison, named functions {dist} apart by address: {ok}/{tot} "
                   f"({100.0 * ok / max(tot, 1):.0f}%)")
    roles = sg.all_roles()
    passed = {s for members in roles.values() for s in members}
    out.append(f"roles: {len(roles)} argument roles hold {len(passed)} functions "
               f"({sum(1 for s in passed if s.anon)} anonymous)")
    verbs = sg.shape_verbs()
    counts = collections.Counter(sg.shape(s)[0] for s in anon)
    for shape in ("getter", "setter", "callget", "thunk", "forward", "const", "stub"):
        v = verbs.get(shape, collections.Counter())
        out.append(f"shape {shape}: {counts[shape]} anonymous; named ones ({sum(v.values())}): "
                   + ", ".join(f"{w} {n}" for w, n in v.most_common(5)))
    md = sg.measure_data()
    out.append(f"data prefix from users: one prefix {md[True][0]}/{md[True][1]}, "
               f"several {md[False][0]}/{md[False][1]} right for named globals")
    return out


def holdout(old_root: Path, sg_now: Signals) -> list[str]:
    """Predict from an older checkout; score against the current names."""
    import namefacts
    import names
    old = Signals(names.Evidence(Graph.load(old_root)), namefacts.load(old_root))
    now = {(s.module, s.addr): s for s in sg_now.g.syms if s.is_func}
    known = {prefix_of(s.name) for s in old.g.syms if not s.anon}
    res = collections.defaultdict(lambda: [0, 0])
    said = {}
    total = fresh = unit_ok = unit_n = 0
    for s in old.funcs:
        t = now.get((s.module, s.addr))
        truth = prefix_of(t.name) if s.anon and t is not None and not t.anon else None
        if not truth:
            continue
        total += 1
        fresh += truth not in known
        u = old.unit(s)
        if u:
            votes = collections.Counter(p for p in (prefix_of(x.name) for x in u[0] if not x.anon) if p)
            if votes:
                unit_n += 1
                unit_ok += votes.most_common(1)[0][0] == truth
        r = old.predict(s)
        if not r:
            res["no prediction"][1] += 1
            continue
        key = f"margin>={old._bin(r['margin']):g}" if r["how"] == "direct" else "propagated"
        res[key][0] += r["prefix"] == truth
        res[key][1] += 1
        said[key] = (r["right"], r["of"])
    out = [f"{total} game functions anonymous in {old_root} have a Module_ name now; "
           f"{fresh} under a prefix that did not exist there",
           "strength\tright\tof\tshare\tleave-one-out said"]
    for key in [f"margin>={b:g}" for b in BINS] + ["propagated", "no prediction"]:
        a, n = res[key]
        if n:
            c = said.get(key)
            out.append(f"{key}\t{a}\t{n}\t{100.0 * a / n:.0f}%\t" + (f"{100.0 * c[0] / max(c[1], 1):.0f}%" if c else ""))
    out.append(f"unit majority prefix\t{unit_ok}\t{unit_n}\t{100.0 * unit_ok / max(unit_n, 1):.0f}%\t")
    return out


def main(argv: list[str]) -> int:
    import names
    if not argv or argv[0] not in ("backtest", "predict", "units", "roles", "holdout"):
        print(__doc__, file=sys.stderr)
        return 2
    sg = Signals(names.Evidence())
    if argv[0] == "holdout":
        if len(argv) != 2 or not (Path(argv[1]) / "config").is_dir():
            sys.exit("usage: namesignal.py holdout OLDROOT (a checkout with config/ and src/)")
        print("\n".join(holdout(Path(argv[1]).resolve(), sg)))
        return 0
    if argv[0] == "backtest":
        print("\n".join(backtest(sg)))
    elif argv[0] == "predict":
        for name in argv[1:]:
            s = sg.g.by_name.get(name)
            if s is None:
                print(f"no symbol {name}", file=sys.stderr)
                return 1
            print(f"{name}\t{(sg.hint(s) if s.is_func else sg.data_hint(s)) or 'no prediction'}")
    elif argv[0] == "units":
        module = argv[argv.index("--module") + 1] if "--module" in argv else None
        print("module\tfirst\tlast\tfunctions\tanonymous\tprefixes\tprivate data")
        for lo, hi, data in sg.units():
            members = sg.funcs[lo:hi + 1]
            if module and members[0].module != module:
                continue
            pre = collections.Counter(p for p in (prefix_of(s.name) for s in members) if p)
            print(f"{members[0].module}\t{members[0].name}\t{members[-1].name}\t{len(members)}\t"
                  f"{sum(1 for s in members if s.anon)}\t"
                  f"{' '.join(f'{p}:{n}' for p, n in pre.most_common(3))}\t{len(data)}")
    else:
        print("role\tfunctions\tanonymous\tnamed examples")
        for how, members in sorted(sg.all_roles().items(), key=lambda kv: -len(kv[1])):
            named = sorted(s.name for s in members if not s.anon)
            print(f"{how}\t{len(members)}\t{sum(1 for s in members if s.anon)}\t{' '.join(named[:4])}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
