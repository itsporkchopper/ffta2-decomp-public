#!/usr/bin/env python3
"""Content-addressed cache for the build's mwcc compiles (the ninja `mwcc` rule).

    cc_cache.py CACHE_DIR CMD... -c SRC -o OUT

Runs CMD unless CACHE_DIR already holds the object for the same inputs:
the command line (less the -o path), SRC's bytes, every header under each
`-i DIR`, the size and mtime of the emulator and compiler binaries
(CMD's first two words) and WIBO_X87_PRECISION. mwccarm's output is
deterministic, so a hit is the object the compile would write. Landings used to build in a fresh worktree each time,
recompiling all ~7150 sources (about 6 of a landing's 10 minutes); land.sh
now reuses one tree, and the cache still serves any checkout or tree that
has to rebuild (a new worktree, a header change reverted). The SHA-1-gated build
still checks the result. configure.py points every checkout at the main
checkout's build/cc-cache; FFTA2_NO_CC_CACHE=1 at configure time builds
without it. Deleting the directory is always safe.
"""
from __future__ import annotations
import hashlib
import os
import shutil
import subprocess
import sys
from pathlib import Path


def key(cmd: list[str], src: Path) -> str:
    h = hashlib.sha256(b"cc_cache v1\0")
    o = cmd.index("-o")
    h.update("\0".join(cmd[:o] + cmd[o + 2:]).encode())  # where the object goes does not change it
    h.update(b"\0src\0" + src.read_bytes())
    for i, a in enumerate(cmd[:-1]):
        if a == "-i":
            for f in sorted(Path(cmd[i + 1]).rglob("*.h")):
                h.update(b"\0hdr\0" + str(f).encode() + b"\0" + f.read_bytes())
    for exe in cmd[:2]:
        st = os.stat(exe)
        h.update(f"\0exe\0{exe}\0{st.st_size}\0{st.st_mtime_ns}".encode())
    # wibo's x87 precision mode changes mwccarm's output (tools/wibo/build.sh)
    h.update(f"\0x87\0{os.environ.get('WIBO_X87_PRECISION', '53')}".encode())
    return h.hexdigest()


def main(argv: list[str]) -> int:
    if len(argv) < 2 or "-c" not in argv or "-o" not in argv:
        print(__doc__)
        return 2
    cache, cmd = Path(argv[0]), argv[1:]
    src = Path(cmd[cmd.index("-c") + 1])
    out = Path(cmd[cmd.index("-o") + 1])
    k = key(cmd, src)
    entry = cache / k[:2] / f"{k}.o"
    if entry.exists():
        tmp = out.with_name(out.name + ".cc_cache_tmp")
        shutil.copyfile(entry, tmp)
        os.replace(tmp, out)
        return 0
    rc = subprocess.run(cmd).returncode
    if rc == 0 and out.exists():
        entry.parent.mkdir(parents=True, exist_ok=True)
        tmp = entry.with_name(f"{entry.name}.{os.getpid()}.tmp")
        shutil.copyfile(out, tmp)
        os.replace(tmp, entry)  # atomic: parallel builds may store the same key
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
