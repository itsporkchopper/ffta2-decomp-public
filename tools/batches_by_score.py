#!/usr/bin/env python3
"""Write second-pass batches grouped by how close each draft is.

    batches_by_score.py [FIRST_NUMBER] [--scores FILE] [--skip-batches A-B,C,...]

Scores every unmatched function over 4 bytes with `match.py score` (or reads
FILE, lines `name module size score|nodraft`), then writes
build/batches/NNN.txt starting at FIRST_NUMBER (default 300) in this order:

  new-small  no draft, size < 0x400        35 per batch
  near       draft score 1-4               15 per batch
  mid        draft score 5-20              15 per batch
  new-mid    no draft, 0x400 <= size < 0x800   6 per batch
  new-big    no draft, size >= 0x800        3 per batch
  far        draft score > 20, size < 0x800    12 per batch
  far-big    draft score > 20, size >= 0x800   1 per batch (rewrite from asm)

Within a group, functions stay in module/address order. Existing files with
numbers >= FIRST_NUMBER are removed first; lower-numbered batch files are
left alone. Prints one line per batch: number, group, count, and writes the
same lines to build/batches/index.txt, this run's batch numbers to
build/batches/queue.txt (the order `claim.py next` hands them out) and
every score to build/batches/scores.txt (reusable with --scores). The Thumb BIOS
stubs at 0x02000000-0x02000800 and the names in tools/asm_functions.txt
(confirmed hand-written assembly) are skipped.
"""
from __future__ import annotations
import contextlib
import io
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, compiler_for, load_symbols, matched_functions, score, source_path  # noqa: E402

GROUPS = [
    ("new-small", 35),
    ("near", 15),
    ("mid", 15),
    ("new-mid", 6),
    ("new-big", 3),
    ("far", 12),
    ("far-big", 1),
]


def group_of(size: int, sc) -> str:
    if sc is None:
        if size < 0x400:
            return "new-small"
        return "new-mid" if size < 0x800 else "new-big"
    if sc <= 4:
        return "near"
    if sc <= 20:
        return "mid"
    return "far" if size < 0x800 else "far-big"


def main(argv: list[str]) -> int:
    first = 300
    scores_file = None
    args = list(argv)
    if "--scores" in args:
        i = args.index("--scores")
        scores_file = Path(args[i + 1])
        del args[i:i + 2]
    skip = set()
    if "--skip-batches" in args:
        # Functions in batches another agent is still working on.
        i = args.index("--skip-batches")
        for part in args[i + 1].split(","):
            a, _, b = part.partition("-")
            for n in range(int(a), int(b or a) + 1):
                f = ROOT / "build" / "batches" / f"{n:03d}.txt"
                if f.exists():
                    skip |= {l.split()[0] for l in f.read_text().splitlines() if l.strip()}
        del args[i:i + 2]
    if args:
        first = int(args[0])

    syms = load_symbols()
    done = matched_functions()
    asm_list = Path(__file__).resolve().parent / "asm_functions.txt"
    asm = {l.strip() for l in asm_list.read_text().splitlines()
           if l.strip() and not l.startswith("#")} if asm_list.exists() else set()
    cached = {}
    if scores_file:
        for line in scores_file.read_text().splitlines():
            parts = line.split()
            if len(parts) == 4:
                cached[parts[0]] = None if parts[3] == "nodraft" else int(parts[3])

    buckets = {g: [] for g, _ in GROUPS}
    score_lines = []
    for s in sorted(syms.values(), key=lambda s: (s.module, s.addr)):
        if s.kind != "function" or s.name in done or s.size <= 4 or s.name in asm or s.name in skip:
            continue
        if s.module == "main" and s.mode == "thumb" and s.addr < 0x02000800:
            continue
        if s.name in cached:
            sc = cached[s.name]
        elif not source_path(s).exists():
            sc = None
        else:
            with contextlib.redirect_stdout(io.StringIO()):
                sc = score(s.name, None, compiler_for(s.name))
        score_lines.append(f"{s.name} {s.module} {s.size:#x} {'nodraft' if sc is None else sc}\n")
        if sc == 0:
            print(f"note: {s.name} scores 0; run `match.py add {s.name}`", file=sys.stderr)
            continue
        buckets[group_of(s.size, sc)].append(s)

    out = ROOT / "build" / "batches"
    out.mkdir(parents=True, exist_ok=True)
    for old in out.glob("*.txt"):
        if old.stem.isdigit() and int(old.stem) >= first:
            old.unlink()
    (out / "scores.txt").write_text("".join(score_lines))
    index = []
    n = first
    for g, per in GROUPS:
        items = buckets[g]
        for i in range(0, len(items), per):
            chunk = items[i:i + per]
            (out / f"{n:03d}.txt").write_text(
                "".join(f"{x.name} {x.addr:#010x} size={x.size:#x} {x.mode}\n" for x in chunk))
            print(f"{n:03d} {g} {len(chunk)}")
            index.append(f"{n:03d} {g} {len(chunk)}\n")
            n += 1
    idx = out / "index.txt"
    kept = [l + "\n" for l in (idx.read_text().splitlines() if idx.exists() else [])
            if l.split() and l.split()[0].isdigit() and int(l.split()[0]) < first]
    idx.write_text("".join(kept + index))
    (out / "queue.txt").write_text("".join(l.split()[0] + "\n" for l in index))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
