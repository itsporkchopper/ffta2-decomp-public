#!/usr/bin/env python3
"""Report matched code and registered C data coverage per ARM9 module.

    progress.py --unowned    TSV of uncovered data symbols and unnamed ranges

Code counts follow the registered functions. Data counts come from the
union of complete C ranges in each delinks.txt. The full build proves
the sourced bytes match.
"""
from __future__ import annotations

import csv
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import CONFIG, load_symbols, matched_functions, module_dirs, registered_files  # noqa: E402
from matchunit import section_ranges  # noqa: E402

DATA_SECTIONS = (".data", ".rodata", ".bss")


def delink_data(text):
    """Return module bounds and complete C intervals by section."""
    header, *blocks = re.split(r"\n(?=\S)", text)
    bounds = section_ranges(header)
    owned = {section: [] for section in DATA_SECTIONS}
    for block in blocks:
        heading, _, body = block.partition("\n")
        if not heading.endswith(".c:") or not any(line.strip() == "complete" for line in body.splitlines()):
            continue
        for section, span in section_ranges(body).items():
            if section in owned:
                owned[section].append(span)
    return bounds, owned


def uncovered(bounds, spans):
    """Complement of half-open intervals, clipped to the module section."""
    gaps = []
    cursor, limit = bounds
    for start, end in sorted(spans):
        if start >= limit:
            break
        if end <= max(cursor, start):
            continue
        if start > cursor:
            gaps.append((cursor, start))
        cursor = min(end, limit)
    if cursor < limit:
        gaps.append((cursor, limit))
    return gaps


def data_layout(config):
    for module, directory in module_dirs():
        delinks = config / directory.relative_to(CONFIG) / "delinks.txt"
        bounds, intervals = delink_data(delinks.read_text())
        sections = {}
        for section in DATA_SECTIONS:
            span = bounds.get(section, (0, 0))
            sections[section] = span, uncovered(span, intervals[section])
        yield module, sections


def fraction(owned, size):
    percentage = min(99.9, 100 * owned / size) if owned < size else 100.0
    return f"{owned}/{size} {percentage:.1f}%"


def data_coverage_lines(config=CONFIG):
    """Render the same per-module byte counts in progress.py and status.py."""
    yield f"{'module':<8}" + "".join(f" {section:>22}" for section in DATA_SECTIONS)
    totals = [[0, 0] for section in DATA_SECTIONS]
    for module, sections in data_layout(config):
        counts = []
        for (start, end), gaps in sections.values():
            size = end - start
            owned = size - sum(hi - lo for lo, hi in gaps)
            counts.append((owned, size))
        for total, (owned, size) in zip(totals, counts):
            total[0] += owned
            total[1] += size
        yield f"{module:<8}" + "".join(f" {fraction(*count):>22}" for count in counts)
    yield f"{'total':<8}" + "".join(f" {fraction(*count):>22}" for count in totals)


def owner_hints(graph, signals):
    """Infer source ownership from direct function users and their unit spans."""
    registered = defaultdict(list)
    for module, path, start, end in registered_files():
        registered[module].append((path, start, end))
    sources = {
        sym: next((path for path, lo, hi in registered[sym.module] if lo <= sym.addr < hi), None)
        for sym in graph.syms if sym.is_func
    }
    inferred = {}
    for lo, hi, _ in signals.units():
        first, last = signals.funcs[lo], signals.funcs[hi]
        for sym in signals.funcs[lo:hi + 1]:
            inferred[sym] = f"{first.module}:{first.name}..{last.name}"

    for sym in graph.syms:
        if sym.kind not in ("data", "bss"):
            continue
        edges = [edge for edge in graph.inn[sym] if edge.src.is_func and not edge.is_call]
        exact = {edge.src for edge in edges if not edge.ambiguous}
        users = {edge.src for edge in edges}
        names = ", ".join(sorted(user.name + ("" if user in exact else "?") for user in users))
        units = {sources[user] for user in exact}
        inferred_units = {inferred.get(user) for user in exact}
        if not exact:
            owner = "ambiguous relocation" if users else "no direct function reference"
        elif len(units) == 1 and None not in units:
            owner = next(iter(units))
        elif len(inferred_units) == 1 and None not in inferred_units:
            owner = next(iter(inferred_units))
        elif len(exact) == 1:
            owner = next(iter(exact)).name
        else:
            owner = "shared"
        yield sym, owner, names


def unowned_rows():
    from namegraph import Graph
    from names import Evidence
    from namesignal import Signals

    graph = Graph.load()
    by_module = defaultdict(list)
    for sym, owner, readers in owner_hints(graph, Signals(Evidence(graph))):
        by_module[sym.module].append((sym, owner, readers))

    for module, sections in data_layout(CONFIG):
        for section, ((base, limit), gaps) in sections.items():
            rows = []
            symbols = [entry for entry in by_module[module] if base <= entry[0].addr < limit]
            for start, end in gaps:
                named = []
                for sym, owner, readers in symbols:
                    lo, hi = max(start, sym.addr), min(end, sym.addr + sym.size)
                    alias = sym.size == 0 and start <= sym.addr < end
                    if lo >= hi and not alias:
                        continue
                    if not alias:
                        named.append((lo, hi))
                    size_kind = "alias" if alias else "declared" if sym.sized else "inferred"
                    rows.append((owner, lo, hi, sym.name, size_kind, readers))
                rows.extend(("unnamed", lo, hi, "", "gap", "") for lo, hi in uncovered((start, end), named))
            for owner, lo, hi, name, size_kind, readers in sorted(rows):
                yield module, section, owner, f"{lo:#010x}", f"{hi:#010x}", hi - lo, name, size_kind, readers


def main() -> int:
    if sys.argv[1:] == ["--unowned"]:
        writer = csv.writer(sys.stdout, dialect="excel-tab", lineterminator="\n")
        writer.writerow(("module", "section", "inferred owner", "start", "end", "bytes",
                         "symbol", "size basis", "relocation readers"))
        writer.writerows(unowned_rows())
        return 0
    if sys.argv[1:] == ["--help"]:
        print(__doc__)
        return 0
    if sys.argv[1:]:
        print(__doc__, file=sys.stderr)
        return 2
    print("Registered C data (bytes)")
    print("\n".join(data_coverage_lines()))
    print()
    syms = load_symbols()
    done = matched_functions()
    rows = {}
    for s in syms.values():
        if s.kind != "function":
            continue
        r = rows.setdefault(s.module, [0, 0, 0, 0])
        r[0] += 1
        r[2] += s.size
        if s.name in done:
            r[1] += 1
            r[3] += s.size
    tot = [sum(r[i] for r in rows.values()) for i in range(4)]
    print(f"{'module':<8} {'funcs':>13} {'bytes':>22}")
    for mod in sorted(rows, key=lambda m: (m != "main", m)):
        f, fm, b, bm = rows[mod]
        print(f"{mod:<8} {fm:>5}/{f:<5} {fm / f * 100 if f else 0:5.1f}%  {bm:>8}/{b:<8} {bm / b * 100 if b else 0:5.1f}%")
    f, fm, b, bm = tot
    print(f"{'total':<8} {fm:>5}/{f:<5} {fm / f * 100:5.1f}%  {bm:>8}/{b:<8} {bm / b * 100:5.1f}%")
    return 0


if __name__ == "__main__":
    sys.exit(main())
