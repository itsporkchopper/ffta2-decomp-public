#!/usr/bin/env python3
"""Keep the integrator's records in step with what is matched.

    records.py prune     drop docs/attempts.tsv rows whose function is now matched,
                         and older duplicate rows of one function; keep only the
                         last docs/batch-log.md bullet of each batch (union merges
                         of branches can leave two). land.sh runs it after merging.
    records.py open      list func_ names in the guide's "Still open" section
                         that are now matched (edit those items by hand)
"""
from __future__ import annotations
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, matched_functions  # noqa: E402


def prune() -> int:
    path = ROOT / "docs/attempts.tsv"
    done = matched_functions()
    lines = path.read_text().splitlines()
    # Union merges of agent branches can leave two rows for one function: keep the last.
    last = {l.split("\t", 1)[0]: i for i, l in enumerate(lines) if l and not l.startswith("#")}
    kept = [l for i, l in enumerate(lines) if l.startswith("#") or
            (l and last.get(l.split("\t", 1)[0]) == i and l.split("\t", 1)[0] not in done)]
    path.write_text("\n".join(kept) + "\n")
    print(f"removed {len(lines) - len(kept)} matched or duplicate rows, {len(kept) - 1} left")
    log = ROOT / "docs/batch-log.md"
    if log.exists():
        text = log.read_text().rstrip("\n").split("\n")
        blocks, cur = [], []
        for l in text:
            if l.startswith("- ") or l.startswith("#") or not l.strip():
                if cur:
                    blocks.append(cur)
                cur = [l]
            else:
                cur.append(l)
        if cur:
            blocks.append(cur)
        key = lambda b: (re.match(r"- Batch (\d+) \(", b[0]) or [None, None])[1]
        last = {key(b): i for i, b in enumerate(blocks) if key(b)}
        out = [b for i, b in enumerate(blocks) if not key(b) or last[key(b)] == i]
        if len(out) != len(blocks):
            log.write_text("\n".join(l for b in out for l in b) + "\n")
        print(f"removed {len(blocks) - len(out)} duplicate batch-log bullet(s)")
    return 0


def still_open() -> int:
    text = (ROOT / "docs/matching-guide.md").read_text()
    m = re.search(r"^## Still open\n(.*?)(?=^## |\Z)", text, re.S | re.M)
    if not m:
        sys.exit("no Still open section")
    done = matched_functions()
    stale = sorted({n for n in re.findall(r"func_[0-9a-z_]+", m.group(1)) if n in done})
    for n in stale:
        print(n)
    print(f"{len(stale)} matched names in Still open")
    return 0


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else ""
    if cmd == "prune":
        sys.exit(prune())
    if cmd == "open":
        sys.exit(still_open())
    print(__doc__)
    sys.exit(2)
