#!/usr/bin/env python3
"""Batch queue for the current round: who works which batch.

    claim.py next --as NAME [--group G]
                         claim the first open batch in queue order and print it;
                         when none is open, message the coordinator (claude)
    claim.py done NNN --as NAME
                         mark your batch finished (after writing its report)
    claim.py release NNN --as NAME
                         give your batch back unfinished
    claim.py list [--as NAME]
                         every queued batch: open, claimed (by whom, since when)
                         or done; --as NAME shows only NAME's open claims
    claim.py set NNN NAME
                         integrator: record an assignment made outside the queue

The queue is build/batches/queue.txt (batch numbers in priority order,
written by batches_by_score.py). Claims are appended to
build/batches/claims.tsv; the last row for a batch is its state. Both are
read from the main checkout (found through git's common dir), so every
worktree shares them, including worktrees with their own build/. A batch
whose functions are all matched counts as done.
"""
from __future__ import annotations
import contextlib
import fcntl
import io
import re
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, load_symbols, matched_functions  # noqa: E402

PROMPTS = {
    "new-small": "Fresh functions", "new-mid": "Fresh functions", "new-big": "Fresh functions",
    "near": "Near and mid misses", "mid": "Near and mid misses",
    "far": "Far misses", "far-big": "Large far misses",
}


def main_root() -> Path:
    out = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--git-common-dir"],
                         capture_output=True, text=True, check=True).stdout.strip()
    return (ROOT / out).resolve().parent


BATCHES = main_root() / "build" / "batches"
QUEUE = BATCHES / "queue.txt"
CLAIMS = BATCHES / "claims.tsv"
LOCK = BATCHES / ".claims.lock"


@contextlib.contextmanager
def locked():
    with open(LOCK, "w") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        yield


def queue() -> list[str]:
    if not QUEUE.exists():
        sys.exit(f"no queue: {QUEUE} is missing (batches_by_score.py writes it)")
    return [l.split()[0] for l in QUEUE.read_text().splitlines() if l.split()]


def groups() -> dict[str, str]:
    idx = BATCHES / "index.txt"
    rows = [l.split() for l in idx.read_text().splitlines()] if idx.exists() else []
    return {r[0]: r[1] for r in rows if len(r) >= 2}


def states() -> dict[str, tuple[str, str, str]]:
    """batch -> (state, name, time) from the last claims row for it."""
    out = {}
    if CLAIMS.exists():
        for line in CLAIMS.read_text().splitlines():
            p = line.split("\t")
            if len(p) == 4:
                out[p[0]] = (p[1], p[2], p[3])
    return out


def funcs(batch: str) -> list[str]:
    f = BATCHES / f"{batch}.txt"
    return [l.split()[0] for l in f.read_text().splitlines() if l.split()] if f.exists() else []


def left(batch: str, done: set[str]) -> tuple[int, int]:
    """(unmatched functions, unmatched bytes) in a batch."""
    syms = load_symbols()
    names = [n for n in funcs(batch) if n not in done]
    return len(names), sum(syms[n].size for n in names if n in syms)


def record(batch: str, state: str, name: str):
    with open(CLAIMS, "a") as f:
        f.write(f"{batch}\t{state}\t{name}\t{time.strftime('%Y-%m-%d %H:%M')}\n")


def check_name(name: str):
    if not re.fullmatch(r"[\w.-]+", name):
        sys.exit("--as takes a short name such as codex-a or b925")


def norm(batch: str) -> str:
    if not batch.isdigit():
        sys.exit(f"not a batch number: {batch}")
    return f"{int(batch):03d}"


def claim_next(name: str, group: str | None) -> int:
    check_name(name)
    done = matched_functions()
    g = groups()
    with locked():
        st = states()
        for b in queue():
            if st.get(b, ("open",))[0] in ("claimed", "done"):
                continue
            if group and g.get(b) != group:
                continue
            n, size = left(b, done)
            if n == 0:
                continue
            record(b, "claimed", name)
            grp = g.get(b, "?")
            print(f"claimed {b} ({grp}, {n} unmatched function(s), {size:#x} bytes)")
            print(f"batch file: {BATCHES / (b + '.txt')}")
            print(f"prompt: docs/agent-prompt.md, common header + \"{PROMPTS.get(grp, '?')}\" + reply format")
            return 0
    import msg
    what = f" in group {group}" if group else ""
    with contextlib.redirect_stdout(io.StringIO()):
        msg.send("claude", f"{name} has no work: claim.py next found no open batch{what}. Please assign more.", name)
    print(f"no open batch{what}; messaged the coordinator (claude) for more work. Check msg.py read --as {name}.")
    return 1


def change(batch: str, name: str, state: str) -> int:
    check_name(name)
    batch = norm(batch)
    with locked():
        cur = states().get(batch)
        if not cur or cur[0] != "claimed" or cur[1] != name:
            sys.exit(f"{batch} is not claimed by {name} ({cur[0] + ' by ' + cur[1] if cur else 'open'})")
        record(batch, state, name)
    print(f"{batch} {state}")
    return 0


def assign(batch: str, name: str) -> int:
    check_name(name)
    batch = norm(batch)
    with locked():
        record(batch, "claimed", name)
    print(f"{batch} claimed by {name}")
    return 0


def show(name: str | None) -> int:
    if not QUEUE.exists():
        print(f"no queue: {QUEUE} is missing (batches_by_score.py writes it)")
        return 0
    done = matched_functions()
    g = groups()
    st = states()
    counts: dict[str, int] = {}
    for b in queue():
        state, who, when = st.get(b, ("open", "", ""))
        n, size = left(b, done)
        if state != "done" and n == 0:
            state, who, when = "done", "(all matched)", ""
        if state == "released":
            state = "open"
        counts[state] = counts.get(state, 0) + 1
        if name and not (state == "claimed" and who == name):
            continue
        tail = f"{who} {when}".strip()
        print(f"{b} {g.get(b, '?'):<9} {state:<8} {n:>3} left {size:>#8x}  {tail}")
    if not name:
        print("  ".join(f"{k} {v}" for k, v in sorted(counts.items())))
    return 0


def main(argv: list[str]) -> int:
    opts = {}
    for flag in ("--as", "--group"):
        if flag in argv:
            i = argv.index(flag)
            if i + 1 >= len(argv):
                sys.exit(f"{flag} needs a value")
            opts[flag] = argv[i + 1]
            del argv[i:i + 2]
    if argv == ["next"] and "--as" in opts:
        return claim_next(opts["--as"], opts.get("--group"))
    if len(argv) == 2 and argv[0] in ("done", "release") and "--as" in opts:
        return change(argv[1], opts["--as"], "done" if argv[0] == "done" else "released")
    if argv == ["list"] and "--group" not in opts:
        return show(opts.get("--as"))
    if len(argv) == 3 and argv[0] == "set" and not opts:
        return assign(argv[1], argv[2])
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
