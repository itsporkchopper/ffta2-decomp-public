#!/usr/bin/env python3
"""One screen of project state, for the integrator, the user or an agent.

    status.py

Code and registered C data coverage on main, main against origin/main (last fetch; nothing is
fetched), the landing lock and the last landing, agent branches with
commits not yet on main, the batch queue (claim.py), unread messages per
session (msg.py) and the matching
processes running on this machine (search.py, permute.py, the permuter,
land.sh/integrate.sh, the mwldarm link) with their elapsed time and working directory.
Read-only.
"""
from __future__ import annotations
import re
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

PROC_RE = re.compile(r"tools/(search|permute|land|integrate)\.(py|sh)|permuter\.py|mwldarm\.exe")


def sh(*args: str, cwd: Path | None = None) -> str:
    r = subprocess.run(args, capture_output=True, text=True, cwd=cwd)
    return r.stdout.strip()


def ago(ts: float) -> str:
    m = int((time.time() - ts) // 60)
    return f"{m}m ago" if m < 120 else f"{m // 60}h{m % 60:02d}m ago"


def etime_secs(e: str) -> int:
    days, _, rest = e.rpartition("-")
    parts = [int(x) for x in rest.split(":")]
    while len(parts) < 3:
        parts.insert(0, 0)
    h, m, s = parts
    return (int(days) if days else 0) * 86400 + h * 3600 + m * 60 + s


def dur(secs: int) -> str:
    return f"{secs // 3600}h{secs % 3600 // 60:02d}m" if secs >= 3600 else f"{secs // 60}m"


def main() -> int:
    if sys.argv[1:]:
        print(__doc__, file=sys.stderr)
        return 2
    here = Path(__file__).resolve().parent.parent
    common = (here / sh("git", "-C", str(here), "rev-parse", "--git-common-dir")).resolve()
    root = common.parent
    git = ("git", "-C", str(root))

    prog = sh(sys.executable, "tools/progress.py", cwd=root).splitlines()
    print("progress (main checkout): " + (" ".join(prog[-1].split()[1:]) if prog else "?"))
    from progress import data_coverage_lines

    print("registered C data (main checkout, bytes):")
    print("\n".join(data_coverage_lines(root / "config/usa/arm9")))
    print("main: " + sh(*git, "log", "-1", "--format=%h %cr: %s", "main"))
    lr = sh(*git, "rev-list", "--left-right", "--count", "main...origin/main").split()
    if len(lr) == 2:
        print(f"  vs origin/main (last fetch): {lr[0]} ahead, {lr[1]} behind")

    lock = common / "land.lock"
    scratch = sorted(w for w in root.parent.glob(root.name + "-land-*") if w.is_dir())
    # The running landing's tree (land.sh names it in the lock; older
    # landings did not, so fall back to the newest scratch tree). Landings now
    # reuse ../NAME-landing; -land-TIMESTAMP trees are from older landings.
    cur = None
    if lock.exists():
        cur = (lock / "worktree").read_text().strip() if (lock / "worktree").exists() else \
            (str(scratch[-1]) if scratch else None)
    if lock.exists():
        pid = (lock / "pid").read_text().strip() if (lock / "pid").exists() else "?"
        print(f"landing: running (lock pid {pid}, since {ago(lock.stat().st_mtime)})")
        for wt in [Path(cur)] if cur else []:
            nl = wt / "build" / "ninja.log"
            if wt.is_dir() and nl.exists():
                steps = re.findall(r"^\[(\d+)/(\d+)\]", nl.read_text(errors="replace"), re.M)
                last = f"step {steps[-1][0]}/{steps[-1][1]}" if steps else "no ninja step yet"
                print(f"  {wt.name}: {last}, log updated {ago(nl.stat().st_mtime)}")
    else:
        print("landing: none running")
    left = [wt for wt in scratch if str(wt) != cur]
    if left:
        print("  scratch worktrees left by failed or interrupted landings (inspect, then"
              " `git worktree remove --force DIR` and delete its land/ branch): " + ", ".join(w.name for w in left))
    logs = sorted(root.parent.glob(root.name + "-land-*.log"), key=lambda p: p.stat().st_mtime)
    if logs:
        last = logs[-1]
        txt = last.read_text(errors="replace")
        ok = re.search(r"^OK build.*$", txt, re.M)
        tot = re.search(r"^total.*$", txt, re.M)
        state = "OK" if ok else ("in progress" if lock.exists() and last == logs[-1] else "FAILED")
        print(f"  last land log: {last.name} ({ago(last.stat().st_mtime)}): {state}"
              + (f"; {' '.join(tot.group(0).split())}" if tot else ""))

    wts = {}
    cur = None
    for line in sh(*git, "worktree", "list", "--porcelain").splitlines():
        if line.startswith("worktree "):
            cur = line[9:]
        elif line.startswith("branch refs/heads/") and cur:
            wts[line[18:]] = cur
    print("agent branches with commits not on main:")
    landed = 0
    for ref in sh(*git, "for-each-ref", "--format=%(refname:short)", "refs/heads/agent").splitlines():
        ahead = int(sh(*git, "rev-list", "--count", f"main..{ref}") or 0)
        if ahead == 0:
            landed += 1
            continue
        behind = int(sh(*git, "rev-list", "--count", f"{ref}..main") or 0)
        last = sh(*git, "log", "-1", "--format=%cr: %s", ref)
        print(f"  {ref}: {ahead} ahead, {behind} behind; last {last}")
        if ref in wts:
            print(f"    worktree {wts[ref]}")
    print(f"  ({landed} other agent branch(es) fully on main)")

    q = sh(sys.executable, "tools/claim.py", "list", cwd=here).splitlines()
    if q and not q[0].startswith("no queue"):
        print("batch queue: " + q[-1])
        for l in q[:-1]:
            if " claimed " in l:
                print("  " + " ".join(l.split()))
    else:
        print("batch queue: none (build/batches/queue.txt missing)")

    who = sh(sys.executable, "tools/msg.py", "who", cwd=here).splitlines()
    print("messages (unread): " + (", ".join(" ".join(w.split()[:2]) for w in who) or "none yet"))

    rows = []
    for line in sh("ps", "-Ao", "pid=,ppid=,etime=,args=").splitlines():
        p = line.split(None, 3)
        if len(p) == 4 and PROC_RE.search(p[3]):
            rows.append((p[0], p[1], p[2], p[3]))
    pids = {r[0] for r in rows}
    tops = [r for r in rows if r[1] not in pids]
    print(f"matching processes: {len(tops)} top-level ({len(rows)} with workers)")
    for pid, _, et, args in sorted(tops, key=lambda r: -etime_secs(r[2])):
        cwd = sh("lsof", "-a", "-p", pid, "-d", "cwd", "-Fn")
        cwd = next((l[1:] for l in cwd.splitlines() if l.startswith("n")), "?")
        m = PROC_RE.search(args)
        cmd = args[m.start():] if m else args
        print(f"  {dur(etime_secs(et)):>6}  pid {pid:<6} {cmd[:90]}")
        print(f"          in {cwd}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
