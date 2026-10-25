#!/usr/bin/env python3
"""Integrator: fold a batch agent's report into the records.

    ingest.py NNN [NNN...]

Reads build/reports/NNN.json, written by the batch agent:

    {"batch": 457,
     "matched": ["func_...", ...],
     "unmatched": [{"func": "func_...", "score": 3, "note": "what is left; what was tried"}, ...],
     "asm": ["func_...", ...],
     "notes": ["reusable lesson", ...]}

and then
  - appends `- Batch NNN (group, matched/total): notes` to docs/batch-log.md,
    or replaces that batch's bullet in place when it already has one (a
    refined report supersedes the earlier summary),
  - adds or replaces one docs/attempts.tsv row per unmatched function,
  - drops attempts rows of functions that are now matched,
  - warns about "matched" names that are not registered and lists reported
    asm names for you to verify before adding them to tools/asm_functions.txt.
Recipes still go into docs/matching-guide.md by hand.
"""
from __future__ import annotations
import json
import sys
import textwrap
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, matched_functions  # noqa: E402

REPORTS = ROOT / "build" / "reports"


def group_of(batch: int) -> str:
    idx = ROOT / "build" / "batches" / "index.txt"
    if idx.exists():
        for line in idx.read_text().splitlines():
            parts = line.split()
            if parts and int(parts[0]) == batch:
                return parts[1]
    return "?"


def batch_size(batch: int) -> int | None:
    f = ROOT / "build" / "batches" / f"{batch:03d}.txt"
    return len(f.read_text().splitlines()) if f.exists() else None


def ingest(batch: int) -> int:
    path = REPORTS / f"{batch:03d}.json"
    if not path.exists():
        print(f"{batch}: no report at {path.relative_to(ROOT)}")
        return 1
    r = json.loads(path.read_text())
    matched = r.get("matched", [])
    unmatched = r.get("unmatched", [])
    asm = r.get("asm", [])
    notes = r.get("notes", [])
    done = matched_functions()
    problems = [f for f in matched if f not in done]
    total = batch_size(batch) or len(matched) + len(unmatched) + len(asm)

    log = ROOT / "docs" / "batch-log.md"
    if notes:
        body = f"Batch {batch} ({group_of(batch)}, {len(matched)}/{total}): " + " ".join(n.strip() for n in notes)
        wrapped = textwrap.fill(body, width=74, initial_indent="- ", subsequent_indent="  ")
        lines = log.read_text().rstrip("\n").split("\n")
        head = f"- Batch {batch} ("
        start = next((i for i, l in enumerate(lines) if l.startswith(head)), None)
        if start is None:
            lines.append(wrapped)
        else:
            end = start + 1
            while end < len(lines) and lines[end].startswith("  "):
                end += 1
            lines[start:end] = [wrapped]
            print(f"{batch}: replaced its earlier batch-log bullet")
        log.write_text("\n".join(lines) + "\n")

    att = ROOT / "docs" / "attempts.tsv"
    rows = att.read_text().splitlines()
    by_func = {u["func"]: u for u in unmatched if "func" in u}
    kept = [l for l in rows if l.startswith("#") or (l.split("\t", 1)[0] not in by_func
                                                      and l.split("\t", 1)[0] not in done)]
    today = time.strftime("%Y-%m-%d")
    for f, u in by_func.items():
        note = " ".join(str(u.get("note", "")).split()).replace("\t", " ")
        kept.append(f"{f}\t{today}\t{u.get('score', '?')}\tv2\t{batch}\t{note}")
    att.write_text("\n".join(kept) + "\n")

    print(f"{batch} ({group_of(batch)}): matched {len(matched)}/{total}, unmatched {len(unmatched)}, "
          f"asm {len(asm)}; attempts rows {len(rows) - 1} -> {len(kept) - 1}")
    for f in problems:
        print(f"  WARNING: reported matched but not registered: {f}")
    for f in asm:
        print(f"  asm to verify (match.py asm {f}), then add to tools/asm_functions.txt")
    return 1 if problems else 0


def main(argv: list[str]) -> int:
    if not argv:
        print(__doc__)
        return 2
    return max(ingest(int(a)) for a in argv)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
