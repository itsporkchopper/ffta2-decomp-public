"""`match.py siblings FUNC [N]`: matched functions that look like FUNC.

Scores every matched function against FUNC from the reference disassembly:
shared callees (Jaccard over `bl` targets, weight 0.5), instruction mix
(cosine over mnemonic counts, weight 0.35) and size (ratio, weight 0.15).
Prints the top N (default 8) with their source paths: copy a sibling's
extern signatures, struct layouts and spellings, or the whole body when the
callees and shape agree.
"""
from __future__ import annotations
import math
import re
from collections import Counter

from match import ROOT, load_symbols, matched_functions, source_path

_INDEX: dict[str, tuple[set[str], Counter, int]] | None = None


def index() -> dict[str, tuple[set[str], Counter, int]]:
    global _INDEX
    if _INDEX is not None:
        return _INDEX
    import filecache
    start = re.compile(r"^\s+(?:arm|thumb)_func_start (\S+)$")

    def one(f) -> dict:
        part, cur, calls, ops, n = {}, None, set(), Counter(), 0
        for line in f.read_text().splitlines():
            m = start.match(line)
            if m:
                cur, calls, ops, n = m.group(1), set(), Counter(), 0
                continue
            if cur is None:
                continue
            if re.match(r"^\s+(?:arm|thumb)_func_end ", line):
                part[cur] = (calls, ops, n)
                cur = None
                continue
            s = line.split(";")[0].strip()
            if not s or s.endswith(":") or s.startswith("."):
                continue
            parts = s.split()
            mn = parts[0]
            n += 1
            ops[re.sub(r"(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)$", "", mn)] += 1
            if mn in ("bl", "blx") and len(parts) > 1:
                calls.add(parts[-1])
        return part

    out = {}
    for part in filecache.per_file("siblings", sorted((ROOT / "build/asm_ref").glob("*.s")), one).values():
        out.update(part)
    _INDEX = out
    return out


def _cos(a: Counter, b: Counter) -> float:
    dot = sum(a[k] * b[k] for k in a if k in b)
    na = math.sqrt(sum(v * v for v in a.values()))
    nb = math.sqrt(sum(v * v for v in b.values()))
    return dot / (na * nb) if na and nb else 0.0


def ranked(func: str, n: int = 8) -> list[tuple[float, str, float, float, float]]:
    idx = index()
    if func not in idx:
        raise SystemExit(f"{func} not in build/asm_ref")
    calls, ops, size = idx[func]
    done = matched_functions()
    rows = []
    for name, (c2, o2, s2) in idx.items():
        if name == func or name not in done:
            continue
        jac = len(calls & c2) / len(calls | c2) if calls | c2 else 0.0
        cos = _cos(ops, o2)
        sz = min(size, s2) / max(size, s2) if size and s2 else 0.0
        rows.append((0.5 * jac + 0.35 * cos + 0.15 * sz, name, jac, cos, sz))
    rows.sort(reverse=True)
    return rows[:n]


def report(func: str, n: int = 8):
    syms = load_symbols()
    print(f"{func}: matched functions ranked by shared callees, instruction mix and size")
    for total, name, jac, cos, sz in ranked(func, n):
        path = source_path(syms[name]).relative_to(ROOT) if name in syms else "?"
        print(f"  {total:.2f}  {name:<24} callees {jac:.2f}  mix {cos:.2f}  size {sz:.2f}  {path}")
