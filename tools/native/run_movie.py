"""Replay an input movie (tools/movies/NAME.jsonl, as tools/smoke.py runs
it on the headless melonDS player) on the native build and compare each
checkpoint's RAM peeks with the movie's golden file.

    python3 tools/native/run_movie.py smoke [--rom baserom.nds] [--offset N]
    python3 tools/native/run_movie.py smoke --trace build/native/smoke.trace.tsv

The movie becomes a frame script for build/native/ffta2-native (--script):
`F keys MASK` (buttons held from frame F), `F touch X Y` / `F touch -`,
`F write ADDR HEX`, and `F dump ADDR LEN NAME`. --offset N shifts every checkpoint by N frames (the
native boot's first VBlank against melonDS's power-on). Exit 1 if a
peek differs or a requested screenshot was not written by the replay.

--trace TSV (tools/smoke.py trace MOVIE TSV) keys the replay on the game's
own frame count instead: native code takes no emulated time, so it never
lags, and frames drift apart while gFrameCounter does not. For each count G
the native gets, when it reaches G, the keys, touch and ARM7 VBlank count of
the first melonDS frame that reaches G+1 (the one the game's iteration G+1
reads, also when the DS ran two iterations in one frame), and each checkpoint dumps at the count
melonDS had at the checkpoint's frame. Boot (count 0) still runs on the
native's own frames. A trace with the word 0211ede4 (smoke.py trace --word
0211ede4) also sets the sound player status: the native ARM7 has no
sequencer, so its sounds never end by themselves. --reads FILE sets the ARM7 VBlank count, before the
iteration of each read melonDS made of it, to the value it read (logged on
first use by replaying the movie with a read watch). --card LOG
(tools/native/card_log.py) makes each native card read wait for the count
melonDS issued it at: native loads otherwise finish before the DS's, and
whatever waits on one (a menu's message group) runs earlier.

Each run keeps its default save in --work-dir. Use separate work
directories for parallel replays of the same movie. If you override
--save, --shots or --reads, give each run its own output paths.
"""
import argparse
import json
import stat
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BUTTONS = ["A", "B", "SELECT", "START", "RIGHT", "LEFT", "UP", "DOWN", "R", "L", "X", "Y"]


def pad_mask(pad):
    mask = 0
    for p in filter(None, pad.replace("+", ",").replace(" ", ",").split(",")):
        mask |= 1 << BUTTONS.index(p.upper())
    return mask


def peek(ram_map, name):
    if ":" in name:
        base, ln = name.rsplit(":", 1)
        if "+" in base:
            n, off = base.split("+")
            return int(ram_map[n]["addr"], 16) + int(off, 0), int(ln, 0)
        return int(base, 16), int(ln, 0)
    e = ram_map[name]
    return int(e["addr"], 16), int(e["len"])


def write_lines(frame, action):
    address = int(action["addr"], 16)
    data = bytes.fromhex(action["hex"])
    if not 0 <= address < 0x100000000 or len(data) > 0x100000000 - address:
        raise ValueError("movie write exceeds the DS address space")
    # Keep each write within the native parser's 64-byte limit.
    return ["%d write %x %s" % (frame, address + i, data[i:i + 64].hex())
            for i in range(0, len(data), 64)]


def script(movie, ram_map, offset, out, memory_actions=None):
    frame, lines, checkpoints = 0, [], []
    for raw in (ROOT / "tools" / "movies" / (movie + ".jsonl")).read_text().splitlines():
        if not raw.strip() or raw.startswith("#"):
            continue
        c = json.loads(raw)
        cmd = c["cmd"]
        if cmd == "include":
            frame, _ = script(c["movie"], ram_map, offset, lines, memory_actions)
            continue
        if memory_actions is not None and cmd in ("checkpoint", "write"):
            memory_actions.append((frame, c))
        if cmd in ("step", "press"):
            mask = pad_mask(c.get("pad", ""))
            hold = int(c.get("frames", 2 if cmd == "press" else 1))
            lines.append("%d keys %d" % (frame, mask))
            frame += hold
            if cmd == "press":
                lines.append("%d keys 0" % frame)
                frame += int(c.get("release", 10))
        elif cmd == "touch":
            lines.append("%d keys %d" % (frame, pad_mask(c.get("pad", ""))))
            lines.append("%d touch %d %d" % (frame, int(c["x"]), int(c["y"])))
            frame += int(c.get("frames", 2))
            lines.append("%d touch -" % frame)
            lines.append("%d keys 0" % frame)
            frame += int(c.get("release", 10))
        elif cmd == "write":
            lines.extend(write_lines(frame + offset, c))
        elif cmd == "checkpoint":
            checkpoints.append((c["name"], frame))
            for p in c.get("peek", []):
                a, n = peek(ram_map, p)
                lines.append("%d dump %x %d %s/%s" % (frame + offset, a, n, c["name"], p))
    out.extend(lines)
    return frame, checkpoints


SND_STATUS = "0211ede4"  # the sound shared work's player status (gSndSharedWorkBuffer + 4)
VBLANK_WORD = "027ffc3c"  # the ARM7's VBlank count (Rand_Init's and the battle RNG's seed)


def log_vblank_reads(movie, rom, out, work_dir):
    """Every ARM9 read of the VBlank count in melonDS over the movie, one JSON
    hit per line (frame, val, pc): a native iteration takes no emulated time,
    so a read in the middle of a long DS iteration (Rand_Init during a load)
    can only be reproduced from the value the DS read."""
    sys.path.insert(0, str(ROOT / "tools"))
    import smoke
    hits = []
    with tempfile.TemporaryDirectory(prefix="read-capture-", dir=work_dir) as capture:
        p = smoke.Player(Path(rom), Path(capture) / "reads.sav")
        try:
            p.send({"cmd": "watch", "addr": VBLANK_WORD, "len": 4, "kind": "r"})
            for cmd in smoke.load_movie(movie):
                cmd.pop("_from", None)
                cmd.pop("_line", None)
                if cmd["cmd"] != "checkpoint":
                    p.send(cmd)
                    hits += p.send({"cmd": "hits"}).get("hits", [])
        finally:
            p.close()
    Path(out).write_text("".join(json.dumps({"frame": h["frame"], "val": h["val"], "pc": h["pc"]}) + "\n"
                                 for h in hits if h.get("kind") == "r" and not h.get("dma")))
    return len(hits)


def counter_script(trace_path, golden, ram_map, reads=None, shots=None, movie=None):
    """Script lines keyed on gFrameCounter from a melonDS trace, and the last count.
    READS (log_vblank_reads) sets the VBlank count before the iteration of each read;
    SHOTS, a directory, gets each checkpoint's screens as CHECKPOINT.png.
    MOVIE also schedules its memory writes and preserves their order relative
    to checkpoints at the same count."""
    rows = []
    with open(trace_path) as f:
        head = f.readline().rstrip("\n").split("\t")
        for line in f:
            v = dict(zip(head, line.rstrip("\n").split("\t")))
            rows.append((int(v["frame"]), int(v["keys"], 16), int(v["touch"]), int(v["x"]), int(v["y"]),
                         int(v["gFrameCounter"], 16), int(v["arm7_vblank"], 16),
                         int(v[SND_STATUS], 16) if SND_STATUS in v else None))
    # iteration G+1 reads the input of the first frame whose end count is at
    # least G+1; a count the DS passes inside a frame (two passes in one
    # frame after a lag) still gets its line
    first_at = {}  # count -> index of the first row whose count reaches it
    i = 0
    for g in range(rows[-1][5] + 1):
        while i < len(rows) and rows[i][5] < g:
            i += 1
        first_at[g] = i
    last = {}
    for j, r in enumerate(rows):
        last[r[5]] = j
    lines, keys, touch, status = [], None, None, None
    vblank_at = {}  # count -> the VBlank count the native sees from then on
    for g in range(rows[-1][5]):
        i = first_at[g + 1]
        if i >= len(rows):
            break
        _, k, t, x, y, _, vb, snd = rows[i]
        if snd is not None and snd != status:
            lines.append("%d sndstatus %d" % (g, snd))
            status = snd
        if k != keys:
            lines.append("%d keys %d" % (g, k))
            keys = k
        tt = (x, y) if t else None
        if tt != touch:
            lines.append("%d touch %d %d" % ((g,) + tt) if tt else "%d touch -" % g)
            touch = tt
        if g > 0:
            vblank_at[g] = vb
    by_frame = {r[0]: r[5] for r in rows}
    if reads:
        # Every ARM9 read of the word is logged, and the native reaches a read
        # at its own count (a load can end sooner or later than on the DS), so
        # each read's value holds from just after the previous read (which
        # may itself come one count after its frame began) until this read's
        # frame ends: the native reads the same values in the same order.
        start = 1
        for line in Path(reads).read_text().splitlines():
            h = json.loads(line)
            g = by_frame.get(h["frame"] - 1, 0)  # the count when that frame began
            # reads too close to the previous one to get counts of their own
            # (frames 10 and 13 at boot) take over the shared ones: the later wins
            for c in range(start if start < g + 2 else g, g + 2):
                vblank_at[c] = int(h["val"], 16)
            start = max(start, g + 2)
    for g in sorted(vblank_at):
        lines.append("%d vblank %d" % (g, vblank_at[g]))
    checkpoint_counts = {}
    for cp, gd in golden.items():
        # The snapshot's own count takes precedence over the per-frame trace.
        want = gd["ram"].get("gFrameCounter")
        g = int.from_bytes(bytes.fromhex(want), "little") if want else by_frame.get(gd["frame"])
        if g is not None:
            checkpoint_counts[cp] = g

    if movie is None:
        actions = [(gd["frame"], {"cmd": "checkpoint", "name": cp}) for cp, gd in golden.items()]
    else:
        actions = []
        script(movie, ram_map, 0, [], actions)
    checkpoint_frames = {golden[cp]["frame"]: g for cp, g in checkpoint_counts.items()}
    for frame, action in actions:
        if action["cmd"] == "write":
            # A trace row is labeled by the frame it just ran. A write at
            # the movie's current frame runs before the next frame advances.
            g = checkpoint_frames.get(frame, 0 if frame == 0 else by_frame.get(frame - 1))
            if g is None:
                raise ValueError("no trace row for movie write at frame %d" % frame)
            lines.extend(write_lines(g, action))
            continue
        cp = action["name"]
        if cp not in checkpoint_counts:
            continue
        g = checkpoint_counts[cp]
        for p in golden[cp]["ram"]:
            a, n = peek(ram_map, p)
            lines.append("%d dump %x %d %s" % (g, a, n, cp + "/" + p))
        if shots:
            lines.append("%d shot %s" % (g, Path(shots) / (cp + ".png")))
    return lines, max(last)


def card_gates(trace_path, card_log, path):
    """A gate file for --card-gates: "ADDR COUNT" per DS card read, the count
    being melonDS's at the start of the frame that issued it."""
    count_at = {}
    with open(trace_path) as f:
        head = f.readline().rstrip("\n").split("\t")
        fi, gi = head.index("frame"), head.index("gFrameCounter")
        for line in f:
            r = line.rstrip("\n").split("\t")
            count_at[int(r[fi])] = int(r[gi], 16)
    out = []
    for line in Path(card_log).read_text().splitlines():
        frame, addr = line.split()
        out.append("%s %d\n" % (addr, count_at.get(int(frame) - 1, 0)))
    path.write_text("".join(out))


def parse_native_dumps(stdout, expected):
    """Read the named native RAM dumps whose tags and ranges are expected."""
    dumps = {}
    for line_number, line in enumerate(stdout.splitlines(), 1):
        if not line.startswith("dump "):
            continue
        # A zero-byte dump still has the separator before and after its payload.
        fields = line.split(" ", 4)
        if len(fields) != 5 or fields[4].split() != [fields[4]]:
            raise ValueError(f"Malformed native RAM dump on output line {line_number}")
        _, address, size, data, tag = fields
        if tag not in expected:
            continue
        if tag in dumps:
            raise ValueError(f"Duplicate native RAM dump for {tag}")
        try:
            address, size = int(address, 16), int(size)
        except ValueError:
            raise ValueError(f"Native RAM dump for {tag} has an invalid address or length") from None
        expected_address, expected_size = expected[tag]
        if address != expected_address:
            raise ValueError(f"Native RAM dump for {tag} has address {address:08x}, expected {expected_address:08x}")
        if size != expected_size:
            raise ValueError(f"Native RAM dump for {tag} declares {size} bytes, expected {expected_size}")
        try:
            payload = bytes.fromhex(data)
        except ValueError:
            raise ValueError(f"Native RAM dump for {tag} contains invalid hex") from None
        if len(payload) != size:
            raise ValueError(f"Native RAM dump for {tag} has {len(payload)} bytes, expected {size}")
        dumps[tag] = payload
    return dumps


def screenshot_stamp(path):
    try:
        info = path.stat()
    except FileNotFoundError:
        return None
    if not stat.S_ISREG(info.st_mode) or not info.st_size:
        return None
    # Atomic replacements change the inode, while in-place writes change timestamps.
    return (info.st_dev, info.st_ino, info.st_size, info.st_mtime_ns, info.st_ctime_ns)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("movie")
    ap.add_argument("--rom", default=str(ROOT / "baserom.nds"))
    ap.add_argument("--binary", type=Path, default=ROOT / "build" / "native" / "ffta2-native",
                    help="native executable to replay, including from an extracted app bundle")
    ap.add_argument("--save", help="cartridge save path (default: ffta2.sav in --work-dir); "
                    "pass an empty string to run without persistence")
    ap.add_argument("--work-dir", type=Path, default=ROOT / "build" / "native",
                    help="directory for generated scripts, card gates, and the default save (default: build/native)")
    ap.add_argument("--offset", type=int, default=0)
    ap.add_argument("--trace", help="a tools/smoke.py trace of the movie: key the replay on gFrameCounter")
    ap.add_argument("--frames", type=int, help="native frames to run (default: the movie's end)")
    ap.add_argument("--reads", help="with --trace: melonDS's reads of the VBlank count, logged here on first use")
    ap.add_argument("--shots", type=Path, help="with --trace: write each checkpoint's screens to this directory")
    ap.add_argument("--card", help="with --trace: melonDS's card reads (tools/native/card_log.py); each native read "
                                   "waits for the count the DS issued it at")
    a = ap.parse_args()
    if a.shots and not a.trace:
        ap.error("--shots requires --trace")
    ram_map = json.loads((ROOT / "tools" / "ram_map.json").read_text())
    golden = json.loads((ROOT / "tools" / "movies" / (a.movie + ".golden.json")).read_text())["checkpoints"]
    a.work_dir.mkdir(parents=True, exist_ok=True)
    lines = []
    extra = []
    if a.trace:
        if a.reads and not Path(a.reads).exists():
            print("logged %d VBlank count reads" % log_vblank_reads(a.movie, a.rom, a.reads, a.work_dir))
        if a.shots:
            a.shots.mkdir(parents=True, exist_ok=True)
        lines, end = counter_script(a.trace, golden, ram_map, a.reads, a.shots, movie=a.movie)
        path = a.work_dir / (a.movie + ".counter.script")
        extra = ["--by-counter"]
        if a.card:
            gates_path = a.work_dir / (a.movie + ".cardgates")
            card_gates(a.trace, a.card, gates_path)
            extra += ["--card-gates", str(gates_path)]
        # boot plus loads the native does not lag on; gated loads wait in frames
        frames = a.frames or (end * 3 + 10000 if a.card else end + 3000)
    else:
        end, _ = script(a.movie, ram_map, a.offset, lines)
        path = a.work_dir / (a.movie + ".script")
        frames = a.frames or end + a.offset + 1
    lines.sort(key=lambda l: int(l.split(" ", 1)[0]))  # stable: same-frame lines keep their order
    path.write_text("\n".join(lines) + "\n")
    save = a.save if a.save is not None else str(a.work_dir / "ffta2.sav")
    command = [str(a.binary.resolve()), "--rom", a.rom, "--script", str(path), "--frames", str(frames),
               "--save", save]
    screenshots = {}
    if a.shots:
        for checkpoint in golden:
            output = a.shots / (checkpoint + ".png")
            screenshots[output] = screenshot_stamp(output)
    r = subprocess.run(command + extra, capture_output=True, text=True)
    if r.returncode:
        print("ffta2-native exited %d:\n%s" % (r.returncode, r.stderr[-2000:]))
    expected = {f"{cp}/{p}": peek(ram_map, p)
                for cp, checkpoint in golden.items() for p in checkpoint["ram"]}
    try:
        got = parse_native_dumps(r.stdout, expected)
    except ValueError as error:
        print(error, file=sys.stderr)
        return 1
    bad = 0
    for cp, g in sorted(golden.items(), key=lambda kv: kv[1]["frame"]):
        for p, want in g["ram"].items():
            actual = got.get(f"{cp}/{p}")
            have = actual.hex() if actual is not None else None
            ok = have == want
            bad += not ok
            print("%-4s %-14s %-22s want %s have %s" % ("ok" if ok else "DIFF", cp, p, want, have))
    for output, before in screenshots.items():
        after = screenshot_stamp(output)
        if after is None:
            print(f"Missing replay screenshot or empty file at {output}", file=sys.stderr)
            bad += 1
        elif after == before:
            print(f"Unchanged replay screenshot at {output}", file=sys.stderr)
            bad += 1
    return 1 if bad or r.returncode else 0


if __name__ == "__main__":
    sys.exit(main())
