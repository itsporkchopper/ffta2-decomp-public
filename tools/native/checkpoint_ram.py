"""Main RAM at each checkpoint of a movie, the native build against melonDS,
by symbol: the Phase 2 oracle (run_movie.py compares only the peeks).

    python3 tools/native/checkpoint_ram.py MOVIE --trace TSV [--reads FILE] [--only CP] [-v] [--show]

The DS side replays the movie on the headless player (tools/smoke.py's
Player) and reads 0x02000000-0x02400000 at each checkpoint, cached in
build/native/ds_ram/MOVIE/CP.bin (delete it to refresh). The native side
runs the counter-keyed replay (run_movie.py --trace) and dumps the same
range at each checkpoint's gFrameCounter (kept in build/native/native_ram). Differing bytes are grouped by
the tools/ram_map.json symbol they fall in (unnamed RAM by 4 KB page);
tools/native/ram_allow.txt lists the groups expected to differ, with why
(FNMATCH-PATTERN, a tab, the reason). The data of free heap blocks and the
task coroutines' stacks and register snapshots are left out first, found
by walking either side's heap and task list. Exit 1 when any other group
differs.
"""
import argparse
import bisect
import fnmatch
import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "tools"))
BASE, SIZE, CHUNK = 0x02000000, 0x400000, 0x10000


def ds_ram(movie, cps, rom):
    out = ROOT / "build" / "native" / "ds_ram" / movie
    if all((out / (cp + ".bin")).exists() for cp in cps):
        return {cp: (out / (cp + ".bin")).read_bytes() for cp in cps}
    import smoke
    out.mkdir(parents=True, exist_ok=True)
    got = {}
    sav = out / "run.sav"
    if sav.exists():
        sav.unlink()  # the movie starts from no save (a previous replay leaves one)
    p = smoke.Player(rom, sav)
    try:
        for cmd in smoke.load_movie(movie):
            cmd.pop("_from", None)
            cmd.pop("_line", None)
            if cmd["cmd"] != "checkpoint":
                p.send(cmd)
                continue
            if cmd["name"] not in cps:
                continue
            data = b"".join(bytes.fromhex(p.send({"cmd": "read", "addr": "%08x" % a, "len": CHUNK})["hex"])
                            for a in range(BASE, BASE + SIZE, CHUNK))
            (out / (cmd["name"] + ".bin")).write_bytes(data)
            got[cmd["name"]] = data
    finally:
        p.close()
    return got


def native_ram(movie, trace, golden, ram_map, cps, rom, reads=None):
    import run_movie
    native = ROOT / "build" / "native"
    native.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="ram-replay-", dir=native) as directory:
        work_dir = Path(directory)
        if reads and not Path(reads).exists():
            run_movie.log_vblank_reads(movie, rom, reads, work_dir)
        lines, end = run_movie.counter_script(trace, golden, ram_map, reads, movie=movie)
        for cp in cps:
            want = golden[cp]["ram"].get("gFrameCounter")
            if want:
                lines.append("%d dump %x %d %s/RAM" % (int.from_bytes(bytes.fromhex(want), "little"), BASE, SIZE, cp))
        lines.sort(key=lambda l: int(l.split(" ", 1)[0]))
        script_path = work_dir / "replay.script"
        script_path.write_text("\n".join(lines) + "\n")
        env = dict(os.environ, IO_GUARD_QUIET="1")
        command = [str(native / "ffta2-native"), "--rom", str(rom), "--script", str(script_path),
                   "--by-counter", "--frames", str(end + 3000), "--save", str(work_dir / "run.sav")]
        r = subprocess.run(command, capture_output=True, text=True, env=env)
    if r.returncode:
        print(f"ffta2-native exited {r.returncode}", file=sys.stderr)
        if r.stderr:
            print(r.stderr[-2000:].rstrip(), file=sys.stderr)
        return None

    targets = {cp + "/RAM": cp for cp in cps}
    try:
        captured = run_movie.parse_native_dumps(r.stdout, dict.fromkeys(targets, (BASE, SIZE)))
    except ValueError as error:
        print(error, file=sys.stderr)
        return None
    got = {targets[tag]: data for tag, data in captured.items()}

    missing = [cp for cp in cps if cp not in got]
    if missing:
        print(f"No native RAM dump for {', '.join(missing)}", file=sys.stderr)
        return None
    keep = native / "native_ram" / movie
    keep.mkdir(parents=True, exist_ok=True)
    for cp, data in got.items():
        (keep / (cp + ".bin")).write_bytes(data)
    return got


def u32(ram, addr):
    o = addr - BASE
    return int.from_bytes(ram[o:o + 4], "little") if 0 <= o <= len(ram) - 4 else None


def free_blocks(ram):
    """[(lo, hi)] of the data of every free expanded-heap block (header magic
    'FR', size, prev, next; src/main/ExpHeap_InitBlock.c): its bytes are
    whatever the memory last held. A block counts when its neighbours link
    back to it, which rules out stray 'FR' halfwords."""
    out = []
    for o in range(0, len(ram) - 16, 4):
        if ram[o] != 0x52 or ram[o + 1] != 0x46:  # 0x4652, little-endian
            continue
        addr = BASE + o
        size, prev, nxt = u32(ram, addr + 4), u32(ram, addr + 8), u32(ram, addr + 12)
        if not size or o + 16 + size > len(ram):
            continue
        ok = (prev == 0 or u32(ram, prev + 12) == addr) and (nxt == 0 or u32(ram, nxt + 8) == addr)
        if ok and (prev or nxt):
            out.append((addr + 16, addr + 16 + size))
    return out


def task_stacks(ram, ram_map):
    """[(lo, hi)] of each stackful task's DS register snapshot and stack
    (src/main/Task_Create.c: a 0x64-byte record, then the stack, in one
    (stackByteCount + 0x77) & ~0x1f byte block): native tasks run on host
    stacks and keep their registers in host contexts."""
    out, seen = [], set()
    t = u32(ram, int(ram_map["gTaskListHead"]["addr"], 16))
    while t and t not in seen and BASE <= t < BASE + SIZE:
        seen.add(t)
        if ram[t - BASE + 3] == 1:  # type: 1 = a coroutine with its own stack
            n = u32(ram, t + 0x50) or 0
            out.append((t + 0x18, t + 0x44))
            out.append((t + 0x64, t + ((n + 0x77) & ~0x1f)))
        t = u32(ram, t + 0x14)
    return out


def masked(ds, nat, ram_map):
    """Both images with the free heap and the task stacks of either side zeroed."""
    a, b = bytearray(ds), bytearray(nat)
    for lo, hi in free_blocks(ds) + free_blocks(nat) + task_stacks(ds, ram_map) + task_stacks(nat, ram_map):
        lo, hi = max(lo, BASE) - BASE, min(hi, BASE + SIZE) - BASE
        if lo < hi:
            a[lo:hi] = bytes(hi - lo)
            b[lo:hi] = bytes(hi - lo)
    return bytes(a), bytes(b)


def groups(a, b, ram_map):
    syms = sorted((int(v["addr"], 16), k, int(v["len"])) for k, v in ram_map.items())
    starts = [s[0] for s in syms]
    out = {}
    for i in range(min(len(a), len(b))):
        if a[i] == b[i]:
            continue
        addr = BASE + i
        j = bisect.bisect_right(starts, addr) - 1
        if j >= 0 and addr < syms[j][0] + max(syms[j][2], 1):
            key = syms[j][1]
        else:
            key = "?%08x" % (addr & ~0xfff)
        g = out.setdefault(key, [addr, 0])
        g[1] += 1
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("movie")
    ap.add_argument("--trace", required=True)
    ap.add_argument("--reads", help="run_movie.py --reads: melonDS's reads of the VBlank count")
    ap.add_argument("--rom", default=str(ROOT / "baserom.nds"))
    ap.add_argument("--only", action="append", help="checkpoint names (default: all)")
    ap.add_argument("-v", action="store_true", help="also list the allowed groups")
    ap.add_argument("--show", action="store_true", help="print 24 bytes of each side where a group starts differing")
    a = ap.parse_args()
    ram_map = json.loads((ROOT / "tools" / "ram_map.json").read_text())
    golden = json.loads((ROOT / "tools" / "movies" / (a.movie + ".golden.json")).read_text())["checkpoints"]
    cps = [cp for cp, _ in sorted(golden.items(), key=lambda kv: kv[1]["frame"]) if not a.only or cp in a.only]
    unknown = sorted(set(a.only or ()) - golden.keys())
    if unknown:
        print(f"Unknown checkpoints {', '.join(unknown)}", file=sys.stderr)
        return 1
    if not cps:
        print("The movie has no checkpoints to compare", file=sys.stderr)
        return 1
    allow = []
    allow_path = HERE / "ram_allow.txt"
    if allow_path.exists():
        for line in allow_path.read_text().splitlines():
            if line.strip() and not line.startswith("#"):
                pat, _, why = line.partition("\t")
                allow.append((pat.strip(), why.strip()))
    ds = ds_ram(a.movie, cps, Path(a.rom))
    for cp in cps:
        size = len(ds.get(cp, b""))
        if size != SIZE:
            print(f"DS RAM dump for {cp} has {size} bytes, expected {SIZE}", file=sys.stderr)
            return 1
    nat = native_ram(a.movie, a.trace, golden, ram_map, cps, Path(a.rom), a.reads)
    if nat is None:
        return 1
    bad = 0
    for cp in cps:
        g = groups(*masked(ds[cp], nat[cp], ram_map), ram_map)
        unexplained = {k: v for k, v in g.items() if not any(fnmatch.fnmatchcase(k, p) for p, _ in allow)}
        print("%-14s %7d bytes differ in %d groups, %d not allowed" % (
            cp, sum(v[1] for v in g.values()), len(g), len(unexplained)))
        for k, (addr, n) in sorted(unexplained.items(), key=lambda kv: kv[1][0]):
            print("    %-48s %6d bytes from %08x" % (k, n, addr))
            if a.show:
                o = addr - BASE
                print("        ds     %s\n        native %s" % (ds[cp][o:o + 24].hex(), nat[cp][o:o + 24].hex()))
        if a.v:
            for k, (addr, n) in sorted(g.items(), key=lambda kv: kv[1][0]):
                if k not in unexplained:
                    print("    (allowed) %-38s %6d bytes from %08x" % (k, n, addr))
        bad += bool(unexplained)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
