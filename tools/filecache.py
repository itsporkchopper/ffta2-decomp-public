"""Per-file result cache for tools that scan many files on every run.

`per_file(name, files, compute)` returns {path: compute(path)} for every
file, reusing results stored in build/cache/NAME.pickle for files whose
size and modification time are unchanged. Paths are absolute, so worktrees
sharing build/ keep separate entries. The pickle is replaced atomically;
concurrent writers only cost a recompute, never a wrong result.
"""
from __future__ import annotations
import os
import pickle
from pathlib import Path

from match import ROOT

CACHE_DIR = ROOT / "build" / "cache"


def per_file(name: str, files, compute) -> dict:
    path = CACHE_DIR / f"{name}.pickle"
    try:
        old = pickle.loads(path.read_bytes())
    except Exception:
        old = {}
    new, out, changed = {}, {}, False
    for f in files:
        f = str(Path(f).resolve())
        try:
            st = os.stat(f)
        except OSError:
            continue
        stamp = (st.st_mtime_ns, st.st_size)
        hit = old.get(f)
        if hit is not None and hit[0] == stamp:
            res = hit[1]
        else:
            res = compute(Path(f))
            changed = True
        new[f] = (stamp, res)
        out[f] = res
    if changed or len(new) != len(old):
        try:
            CACHE_DIR.mkdir(parents=True, exist_ok=True)
            tmp = path.with_suffix(f".{os.getpid()}.tmp")
            tmp.write_bytes(pickle.dumps(new, protocol=4))
            os.replace(tmp, path)
        except OSError:
            pass
    return out
