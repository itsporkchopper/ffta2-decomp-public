#!/usr/bin/env python3
"""Messages between the sessions working on this project (the Claude
integrator, Codex sessions, batch agents).

    msg.py send TO "text" --as NAME
                         TO is a session name (claude, codex-a, codex-b, ...)
                         or "all"
    msg.py read --as NAME
                         messages to NAME or to all that NAME has not read
                         yet (then marks them read)
    msg.py wait --as NAME [SECONDS]
                         block until an unread message arrives (default 3600 s),
                         print it and exit 0; exit 1 on timeout
    msg.py log [N]       the last N messages (default 20), to anyone
    msg.py who           every name seen, with its unread count

Messages are build/messages.tsv in the main checkout (found through git's
common dir), so every worktree shares them, including worktrees with their
own build/. Read your messages when you start, before each batch, and
before going idle. Board posts (board.py) are for confirmed matching
fixes; messages are for coordination: assignments, questions, handoffs.
"""
from __future__ import annotations
import contextlib
import fcntl
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MAX_LEN = 2000


def main_root() -> Path:
    out = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--git-common-dir"],
                         capture_output=True, text=True, check=True).stdout.strip()
    return (ROOT / out).resolve().parent


BUILD = main_root() / "build"
LOG = BUILD / "messages.tsv"
LOCK = BUILD / ".messages.lock"


@contextlib.contextmanager
def locked():
    BUILD.mkdir(parents=True, exist_ok=True)
    with open(LOCK, "w") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        yield


def rows() -> list[list[str]]:
    if not LOG.exists():
        return []
    return [l.split("\t", 3) for l in LOG.read_text().splitlines() if l.count("\t") >= 3]


def check_name(name: str):
    if not re.fullmatch(r"[\w.-]+", name):
        sys.exit("names are short words such as claude, codex-a or b925")


def cursor(name: str) -> Path:
    return BUILD / f".messages.seen.{name}"


def unread(name: str, all_rows: list[list[str]]) -> list[list[str]]:
    c = cursor(name)
    seen = int(c.read_text()) if c.exists() else 0
    return [r for r in all_rows[seen:] if r[2] in (name, "all") and r[1] != name]


def show(rs: list[list[str]]):
    for ts, frm, to, text in rs:
        print(f"{ts} {frm} -> {to}: {text}")


def send(to: str, text: str, frm: str) -> int:
    check_name(frm)
    check_name(to)
    text = " ".join(text.replace("\t", " ").split())
    if not text or len(text) > MAX_LEN:
        sys.exit(f"message must be 1-{MAX_LEN} characters (one line)")
    with locked():
        with open(LOG, "a") as f:
            f.write(f"{time.strftime('%Y-%m-%d %H:%M')}\t{frm}\t{to}\t{text}\n")
    print(f"sent to {to}")
    return 0


def read(name: str) -> int:
    check_name(name)
    with locked():
        all_rows = rows()
        new = unread(name, all_rows)
        cursor(name).write_text(str(len(all_rows)))
    show(new)
    print(f"{len(new)} new message(s) for {name}")
    return 0


def wait(name: str, secs: int) -> int:
    check_name(name)
    end = time.monotonic() + secs
    while time.monotonic() < end:
        if unread(name, rows()):
            return read(name)
        time.sleep(15)
    print(f"no message for {name} in {secs} s")
    return 1


def who() -> int:
    all_rows = rows()
    names = sorted({r[1] for r in all_rows} | {r[2] for r in all_rows} - {"all"})
    for n in names:
        print(f"{n:<12} {len(unread(n, all_rows))} unread")
    return 0


def main(argv: list[str]) -> int:
    name = None
    if "--as" in argv:
        i = argv.index("--as")
        if i + 1 >= len(argv):
            sys.exit("--as needs a name")
        name = argv[i + 1]
        del argv[i:i + 2]
    if len(argv) == 3 and argv[0] == "send" and name:
        return send(argv[1], argv[2], name)
    if argv == ["read"] and name:
        return read(name)
    if argv[:1] == ["wait"] and len(argv) <= 2 and name:
        return wait(name, int(argv[1]) if len(argv) == 2 else 3600)
    if argv[:1] == ["log"] and len(argv) <= 2 and not name:
        show(rows()[-(int(argv[1]) if len(argv) == 2 else 20):])
        return 0
    if argv == ["who"] and not name:
        return who()
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
