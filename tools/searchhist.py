"""Persistent search.py history per function, shared by every worktree.

build/search-history/FUNC/ in the main checkout (found through git's
common dir) holds:
  runs.tsv          one row per search.py run: date, draft hash, modes,
                    seconds, seed, start cost, best cost, new variants,
                    cached variants, best hash, toolchain key, runtime
                    (SHA-256 prefixes of the wibo and mwccarm.exe binaries
                    that ran it)
  scores-KEY.tsv    variant hash -> score and size difference, for one
                    toolchain key (compiler, flags, headers, scorer, x87
                    precision mode); a
                    change to any of them starts a fresh file
Hashes are the first 16 hex digits of the SHA-1 of the whole source text.

    python3 tools/searchhist.py yield     cost gained per search mode over every
                                          logged run (to rebalance time between modes)
"""
from __future__ import annotations
import contextlib
import fcntl
import hashlib
import os
import subprocess
import time
from pathlib import Path

from match import CC_FLAGS, ROOT

RUN_FIELDS = ["date", "draft", "modes", "seconds", "seed", "start", "best", "new", "cached", "best_hash", "key",
              "best_score", "gains", "runtime"]  # start/best: search.py costs; best_score: raw match.py score;
# gains: mode:cost-improvement pairs, so mode yield can be measured across runs;
# runtime: which wibo and compiler binaries ran it (runtime_ids)


def text_hash(text: str) -> str:
    return hashlib.sha1(text.encode()).hexdigest()[:16]


def main_root() -> Path:
    out = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--git-common-dir"],
                         capture_output=True, text=True, check=True).stdout.strip()
    return (ROOT / out).resolve().parent


def history_dir(func: str) -> Path:
    return main_root() / "build" / "search-history" / func


def toolchain_key(mwcc: str) -> str:
    h = hashlib.sha1()
    h.update(mwcc.encode())
    h.update(" ".join(CC_FLAGS).encode())
    for f in sorted((ROOT / "include").rglob("*.h")):
        h.update(f.name.encode())
        h.update(f.read_bytes())
    h.update((ROOT / "tools" / "match.py").read_bytes())  # the scorer
    # The x87 precision wibo starts mwccarm with changes its output (switch
    # layout, constant folding); 53 is the default of the project's wibo
    # (tools/wibo/x87-precision.patch). Scores from one mode are not reused
    # in the other; the 2026-10-26 switch to 53 started fresh score files.
    h.update(f"x87:{os.environ.get('WIBO_X87_PRECISION', '53')}".encode())
    return h.hexdigest()[:8]


_RUNTIME: dict = {}


def runtime_ids(mwcc: str) -> str:
    """wibo:XXXXXXXX,mwcc:YYYYYYYY (SHA-256 prefixes of the binaries that
    compile variants). Not part of the score-cache key: wibo builds checked to
    give identical objects share scores (tools/wibo/build.sh); this records
    which one ran, so a change is visible in the run history."""
    if mwcc not in _RUNTIME:
        bins = ROOT / "tools" / "bin"
        parts = []
        for name, f in (("wibo", bins / "wibo"), ("mwcc", bins / "mwccarm" / mwcc / "mwccarm.exe")):
            parts.append(f"{name}:" + (hashlib.sha256(f.read_bytes()).hexdigest()[:8] if f.exists() else "missing"))
        _RUNTIME[mwcc] = ",".join(parts)
    return _RUNTIME[mwcc]


@contextlib.contextmanager
def _locked(d: Path):
    d.mkdir(parents=True, exist_ok=True)
    with open(d / ".lock", "w") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        yield


def load_scores(func: str, key: str) -> dict[str, tuple[int, int]]:
    f = history_dir(func) / f"scores-{key}.tsv"
    out = {}
    if f.exists():
        for line in f.read_text().splitlines():
            p = line.split("\t")
            if len(p) == 3:
                out[p[0]] = (int(p[1]), int(p[2]))
    return out


def save_scores(func: str, key: str, rows: list[tuple[str, int, int]]):
    if not rows:
        return
    d = history_dir(func)
    with _locked(d):
        with open(d / f"scores-{key}.tsv", "a") as f:
            f.writelines(f"{h}\t{s}\t{dd}\n" for h, s, dd in rows)


def runs(func: str) -> list[dict[str, str]]:
    f = history_dir(func) / "runs.tsv"
    if not f.exists():
        return []
    out = []
    for l in f.read_text().splitlines():
        p = l.split("\t")
        if len(p) >= 11:  # rows written before best_score existed have 11 fields
            out.append(dict(zip(RUN_FIELDS, p + [""] * (len(RUN_FIELDS) - len(p)))))
    return out


def add_run(func: str, **row):
    d = history_dir(func)
    row.setdefault("date", time.strftime("%Y-%m-%d %H:%M"))
    with _locked(d):
        with open(d / "runs.tsv", "a") as f:
            f.write("\t".join(str(row.get(k, "")) for k in RUN_FIELDS) + "\n")


def describe(r: dict[str, str]) -> str:
    score = f" (score {r['best_score']})" if r.get("best_score") else ""
    score += f" gains {r['gains']}" if r.get("gains") else ""
    score += f" [{r['runtime']}]" if r.get("runtime") else ""
    return (f"{r['date']} {r['modes']} {r['seconds']}s seed {r['seed']}: cost {r['start']} -> {r['best']}{score}, "
            f"{r['new']} new + {r['cached']} cached variants")


def yield_report() -> int:
    root = main_root() / "build" / "search-history"
    total, runs_with, nruns = {}, {}, 0
    for f in sorted(root.glob("*/runs.tsv")) if root.exists() else []:
        for r in runs(f.parent.name):
            nruns += 1
            for part in filter(None, r.get("gains", "").split(",")):
                mode, _, v = part.partition(":")
                total[mode] = total.get(mode, 0) + int(v)
                runs_with[mode] = runs_with.get(mode, 0) + 1
    print(f"{nruns} logged run(s); runs before gains were logged count as no gain")
    for mode, v in sorted(total.items(), key=lambda x: -x[1]):
        print(f"  {mode:<8} cost gained {v:>6} in {runs_with[mode]} run(s)")
    return 0


if __name__ == "__main__":
    import sys
    if sys.argv[1:] == ["yield"]:
        sys.exit(yield_report())
    print(__doc__)
    sys.exit(2)
