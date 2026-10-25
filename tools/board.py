#!/usr/bin/env python3
"""Shared feed of confirmed fixes for agents working at the same time.

    board.py post FUNC "symptom | fix" [--by NAME]
                         accepted only if FUNC's src/ file matches right now
    board.py read --as NAME
                         posts this reader has not seen yet (then marks them seen)
    board.py all         every post
    board.py clear       integrator: archive the posts and start empty

Posts live in build/board.tsv (not in git). The integrator folds them into
docs/matching-guide.md at the end of a round and clears the board.
"""
from __future__ import annotations
import contextlib
import fcntl
import io
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, check, compiler_for, load_symbols  # noqa: E402

BOARD = ROOT / "build" / "board.tsv"
LOCK = ROOT / "build" / ".board.lock"
MAX_LEN = 240


@contextlib.contextmanager
def locked():
    LOCK.parent.mkdir(parents=True, exist_ok=True)
    with open(LOCK, "w") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        yield


def _lines() -> list[str]:
    return BOARD.read_text().splitlines() if BOARD.exists() else []


def _show(rows: list[str]):
    for r in rows:
        ts, func, by, text = r.split("\t", 3)
        print(f"{ts} {func} ({by}): {text}")


def post(func: str, text: str, by: str) -> int:
    text = " ".join(text.split())
    if not text or len(text) > MAX_LEN:
        sys.exit(f"post text must be one line of 1-{MAX_LEN} characters")
    if "|" not in text:
        sys.exit('post text must read "symptom | fix"')
    if func not in load_symbols():
        sys.exit(f"unknown symbol {func}")
    with contextlib.redirect_stdout(io.StringIO()):
        ok = check(func, None, compiler_for(func), quiet=True)
    if not ok:
        sys.exit(f"refusing: {func}'s src/ file does not match; post only fixes that matched")
    row = f"{time.strftime('%Y-%m-%d %H:%M')}\t{func}\t{by}\t{text}"
    with locked():
        with open(BOARD, "a") as f:
            f.write(row + "\n")
    print("posted")
    return 0


def read(name: str) -> int:
    if not re.fullmatch(r"[\w.-]+", name):
        sys.exit("--as takes a short name such as b462")
    cursor = ROOT / "build" / f".board.seen.{name}"
    with locked():
        rows = _lines()
        seen = int(cursor.read_text()) if cursor.exists() else 0
        if seen > len(rows):  # board was cleared
            seen = 0
        cursor.write_text(str(len(rows)))
    new = rows[seen:]
    _show(new)
    print(f"{len(new)} new post(s)")
    return 0


def clear() -> int:
    with locked():
        rows = _lines()
        if rows:
            arch = ROOT / "build" / f"board-{time.strftime('%Y%m%d-%H%M%S')}.tsv"
            arch.write_text("\n".join(rows) + "\n")
            print(f"archived {len(rows)} post(s) to {arch.relative_to(ROOT)}")
        BOARD.unlink(missing_ok=True)
        for c in (ROOT / "build").glob(".board.seen.*"):
            c.unlink()
    return 0


def main(argv: list[str]) -> int:
    by = "?"
    if "--by" in argv:
        i = argv.index("--by")
        by = argv[i + 1]
        del argv[i:i + 2]
    if len(argv) == 3 and argv[0] == "post":
        return post(argv[1], argv[2], by)
    if len(argv) == 3 and argv[0] == "read" and argv[1] == "--as":
        return read(argv[2])
    if argv == ["all"]:
        _show(_lines())
        return 0
    if argv == ["clear"]:
        return clear()
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
