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
    or, when that batch already has a bullet (a follow-up report), updates
    its counts and adds the notes it does not already contain: an earlier
    pass's notes are kept (re-ingesting the same report changes nothing),
  - adds or replaces one docs/attempts.tsv row per unmatched function,
  - drops attempts rows of functions that are now matched,
  - warns about "matched" names that are not registered and lists reported
    asm names for you to verify before adding them to tools/asm_functions.txt.
Recipes still go into docs/matching-guide.md by hand.
"""
from __future__ import annotations
import json
import sys
import re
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


def _squash(text: str) -> str:
    return " ".join(text.split())


def _key(text: str) -> str:
    """A note's identity for idempotent merging: whitespace ignored, so a
    note wrapped differently (also at a hyphen) still matches."""
    return "".join(text.split())


def _join(lines: list[str]) -> str:
    """Wrapped bullet lines joined back; a line that ends in a hyphenated
    word's hyphen joins the next without a space (older fills broke there)."""
    out = ""
    for l in (x.strip() for x in lines):
        out += l if re.search(r"[A-Za-z]-$", out) else (" " + l if out else l)
    return out


def _fill(body: str) -> str:
    return textwrap.fill(body, width=74, initial_indent="- ", subsequent_indent="  ",
                         break_on_hyphens=False)


def merge_bullet(lines: list[str], batch: int, header: str, notes: list[str]) -> tuple[list[str], str]:
    """batch-log lines with batch's bullet added or merged. `header` is
    `Batch NNN (group, m/t)`. Returns (lines, 'added'|'merged'|'unchanged')."""
    head = f"- Batch {batch} ("
    start = next((i for i, l in enumerate(lines) if l.startswith(head)), None)
    if start is None:
        body = header + ": " + " ".join(n.strip() for n in notes)
        return lines + [_fill(body)], "added"
    end = start + 1
    while end < len(lines) and lines[end].startswith("  "):
        end += 1
    old = _squash(_join(lines[start:end]))[2:]
    old_notes = old.split("): ", 1)[1] if "): " in old else ""
    new = [n.strip() for n in notes if _key(n) not in _key(old_notes)]
    body = header + ": " + " ".join([old_notes] + new if old_notes else new)
    if _key(body) == _key(old):
        return lines, "unchanged"
    wrapped = _fill(body)
    return lines[:start] + [wrapped] + lines[end:], "merged"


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
        header = f"Batch {batch} ({group_of(batch)}, {len(matched)}/{total})"
        lines, how = merge_bullet(log.read_text().rstrip("\n").split("\n"), batch, header, notes)
        if how == "merged":
            print(f"{batch}: merged into its earlier batch-log bullet (earlier notes kept)")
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
