#!/usr/bin/env python3
"""Golden smoke movies for the headless player (tools/headless, ffta2-play).

    smoke.py run [MOVIE...] [--rom ROM]     replay, compare with the golden file
    smoke.py record MOVIE [--rom ROM]       replay and (re)write the golden file
    smoke.py list                           movies and their checkpoints
    smoke.py trace MOVIE OUT.tsv [--word W]... [--rom ROM]
                                            replay from power-on, one TSV row per frame

A movie is tools/movies/NAME.jsonl: one player command per line (step,
press, touch, as in tools/play.py; '#' lines are comments) plus checkpoint
lines {"cmd": "checkpoint", "name": "title", "peek": ["gFrameCounter"]}.
A peek is a tools/ram_map.json name, NAME+OFFSET:LEN, or ADDR:LEN (hex
address, LEN bytes). {"cmd": "include", "movie": "smoke"} replays another
movie's inputs at that point (its checkpoints are not taken again), so a
longer movie can continue a shorter one. When `run` replays both, the
longer one starts from a savestate (and the save file) taken at the end of
the shorter one's run instead of replaying it again.
At a checkpoint the runner takes both screens and hashes their pixels
(SHA-1 of the decompressed PNG scanlines, so the zlib version does not
matter), and reads each `peek` name through tools/ram_map.json. At the end
it hashes the save file the run wrote (the game's own save, not a
savestate). Every run boots from power-on with no save file. The RTC is
fixed and the JIT is off, so a run is deterministic.

The golden file is tools/movies/NAME.golden.json. `run` exits 1 on the
first difference and names the checkpoint, keeping the screenshots under
build/smoke/NAME/ (golden ones are not stored; `record` on a known-good
ROM makes them). The default ROM is build/ffta2_usa.nds when it exists,
else baserom.nds. Both have the same SHA-1, so either one must reproduce
the golden file. Needs build/headless/ffta2-play (HANDOFF "Playing");
$FFTA2_PLAYER picks another player binary.

`trace` writes a row per emulated frame of the whole movie (included
movies replayed, not loaded from a savestate): frame, keys (the pad mask
the player applied, hex, bit n = A B SELECT START RIGHT LEFT UP DOWN R L X
Y), touch, x, y, then the 32-bit words read after that frame:
gFrameCounter (the main loop's frame count), arm7_vblank (027ffc3c, the
ARM7's VBlank count that seeds Rand_Init) and each --word (a
tools/ram_map.json name, NAME+OFFSET or a hex address). It is for
comparing another runner (the native port) keyed on the game's own counter
rather than on emulated frames, which include lag frames.
"""
from __future__ import annotations

import hashlib
import json
import os
import struct
import shutil
import subprocess
import sys
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MOVIES = ROOT / "tools" / "movies"
PLAYER = Path(os.environ.get("FFTA2_PLAYER") or ROOT / "build" / "headless" / "ffta2-play")
TRACE_WORDS = [("gFrameCounter", "gFrameCounter"), ("arm7_vblank", "027ffc3c")]
OUTDIR = ROOT / "build" / "smoke"
PLAYER_CMDS = {"step", "press", "touch", "write", "info"}


def pixels_sha1(png: Path) -> str:
    data = png.read_bytes()
    pos, idat = 8, b""
    while pos < len(data):
        n, kind = struct.unpack(">I4s", data[pos:pos + 8])
        if kind == b"IDAT":
            idat += data[pos + 8:pos + 8 + n]
        pos += 12 + n
    return hashlib.sha1(zlib.decompress(idat)).hexdigest()


def load_movie(name: str, seen: tuple = ()) -> list[dict]:
    path = MOVIES / f"{name}.jsonl"
    if name in seen:
        sys.exit(f"{path.name}: include cycle {' -> '.join(seen + (name,))}")
    out = []
    for i, line in enumerate(path.read_text().splitlines(), 1):
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        cmd = json.loads(line)
        if cmd.get("cmd") == "include":
            out += [dict(c, _from=cmd["movie"]) for c in load_movie(cmd["movie"], seen + (name,))
                    if c["cmd"] != "checkpoint"]
            continue
        if cmd.get("cmd") not in PLAYER_CMDS | {"checkpoint"}:
            sys.exit(f"{path.name}:{i}: unsupported cmd {cmd.get('cmd')!r}")
        cmd["_line"] = i
        out.append(cmd)
    return out


def peek_range(spec: str, ram: dict) -> tuple[str, int]:
    """(hex address, length) for a checkpoint peek: NAME, NAME+OFF:LEN or ADDR:LEN."""
    if ":" not in spec:
        e = ram[spec]
        return e["addr"], e["len"]
    where, n = spec.rsplit(":", 1)
    if "+" in where:
        name, off = where.split("+", 1)
        addr = int(ram[name]["addr"], 16) + int(off, 0)
    elif where in ram:
        addr = int(ram[where]["addr"], 16)
    else:
        addr = int(where, 16)
    return f"{addr:08x}", int(n, 0)


class Player:
    def __init__(self, rom: Path, sav: Path):
        if not PLAYER.exists():
            sys.exit(f"{PLAYER} missing; build it with: cmake -S tools/headless -B build/headless "
                     "-G Ninja -DCMAKE_BUILD_TYPE=Release && ninja -C build/headless ffta2-play")
        self.p = subprocess.Popen([str(PLAYER), "--rom", str(rom), "--sav", str(sav), "--control"],
                                  stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                  stderr=subprocess.DEVNULL, text=True)

    def send(self, cmd: dict) -> dict:
        assert self.p.stdin and self.p.stdout
        self.p.stdin.write(json.dumps(cmd) + "\n")
        self.p.stdin.flush()
        line = self.p.stdout.readline()
        if not line:
            sys.exit("player exited")
        reply = json.loads(line)
        if "error" in reply:
            sys.exit(f"player error on {cmd}: {reply['error']}")
        return reply

    def close(self) -> None:
        try:
            self.send({"cmd": "quit"})
        except SystemExit:
            pass
        self.p.wait(timeout=30)


def word_addr(spec: str, ram: dict) -> str:
    """Hex address of a trace word: NAME, NAME+OFF or ADDR."""
    name, _, off = spec.partition("+")
    if name in ram:
        return f"{int(ram[name]['addr'], 16) + (int(off, 0) if off else 0):08x}"
    if off:
        sys.exit(f"unknown ram_map name {name!r}")
    return f"{int(spec, 16):08x}"


def replay(name: str, rom: Path, ends: dict | None = None, trace: dict | None = None) -> dict:
    """Run movie NAME. ENDS maps movie names already run to (state, save
    file) at their end; a leading include of one of them loads those instead
    of replaying it, and this run's own end is added. TRACE is a player
    trace_start command, sent before the first input."""
    sys.path.insert(0, str(ROOT / "tools"))
    import ram_map
    ram = ram_map.build()
    out = OUTDIR / name
    out.mkdir(parents=True, exist_ok=True)
    sav = out / "run.sav"
    if sav.exists():
        sav.unlink()
    result: dict = {"checkpoints": {}}
    cmds = load_movie(name)
    start = cmds[0].get("_from") if cmds else None
    if ends is not None and start in ends:
        state, prefix_sav = ends[start]
        if prefix_sav.exists():
            shutil.copyfile(prefix_sav, sav)
        cmds = [c for c in cmds if c.get("_from") != start]
    else:
        state = None
    p = Player(rom, sav)
    try:
        if state is not None:
            p.send({"cmd": "load", "path": str(state)})
        if trace is not None:
            p.send(trace)
        for cmd in cmds:
            cmd.pop("_from", None)
            line = cmd.pop("_line")
            if cmd["cmd"] != "checkpoint":
                p.send(cmd)
                continue
            cp = cmd["name"]
            shot = out / f"{cp}.png"
            p.send({"cmd": "shot", "path": str(shot), "screen": "both"})
            entry = {"line": line, "frame": p.send({"cmd": "info"})["frame"],
                     "screens": pixels_sha1(shot), "ram": {}}
            for sym in cmd.get("peek", []):
                addr, n = peek_range(sym, ram)
                entry["ram"][sym] = p.send({"cmd": "read", "addr": addr, "len": n})["hex"]
            result["checkpoints"][cp] = entry
        result["frames"] = p.send({"cmd": "info"})["frame"]
        if trace is not None:
            p.send({"cmd": "trace_stop"})
        if ends is not None:
            p.send({"cmd": "save", "path": str(out / "end.state")})
            ends[name] = (out / "end.state", sav)
    finally:
        p.close()
    result["save"] = hashlib.sha1(sav.read_bytes()).hexdigest() if sav.exists() else None
    return result


def default_rom() -> Path:
    built = ROOT / "build" / "ffta2_usa.nds"
    return built if built.exists() else ROOT / "baserom.nds"


def compare(name: str, got: dict, want: dict) -> list[str]:
    errs = []
    for cp, w in want["checkpoints"].items():
        g = got["checkpoints"].get(cp)
        if g is None:
            errs.append(f"{cp}: missing")
            continue
        for k in ("frame", "screens"):
            if g[k] != w[k]:
                errs.append(f"{cp}: {k} {g[k]} != golden {w[k]} (build/smoke/{name}/{cp}.png)")
        for sym, hexv in w["ram"].items():
            if g["ram"].get(sym) != hexv:
                errs.append(f"{cp}: {sym} {g['ram'].get(sym)} != golden {hexv}")
    extra = set(got["checkpoints"]) - set(want["checkpoints"])
    if extra:
        errs.append(f"checkpoints not in golden: {', '.join(sorted(extra))}")
    if got["save"] != want["save"]:
        errs.append(f"save file {got['save']} != golden {want['save']}")
    return errs


def main(argv: list[str]) -> int:
    if not argv or argv[0] not in ("run", "record", "list", "trace"):
        print(__doc__)
        return 2
    op, args = argv[0], argv[1:]
    rom = default_rom()
    if "--rom" in args:
        i = args.index("--rom")
        rom = Path(args[i + 1]).resolve()
        del args[i:i + 2]
    if op == "trace":
        words = list(TRACE_WORDS)
        while "--word" in args:
            i = args.index("--word")
            words.append((args[i + 1], args[i + 1]))
            del args[i:i + 2]
        if len(args) != 2:
            sys.exit("usage: smoke.py trace MOVIE OUT.tsv [--word W]... [--rom ROM]")
        sys.path.insert(0, str(ROOT / "tools"))
        import ram_map
        ram = ram_map.build()
        out = Path(args[1]).resolve()
        cmd = {"cmd": "trace_start", "path": str(out),
               "words": ",".join(word_addr(w, ram) for _, w in words),
               "names": ",".join(n for n, _ in words)}
        got = replay(args[0], rom, None, cmd)
        print(f"traced {args[0]}: {got['frames']} frames -> {out}")
        return 0
    names = args or sorted(p.stem for p in MOVIES.glob("*.jsonl"))
    if op == "list":
        for n in names:
            cps = [c["name"] for c in load_movie(n) if c["cmd"] == "checkpoint"]
            print(f"{n}: {', '.join(cps)}")
        return 0
    if op == "record" and len(names) != 1:
        sys.exit("record takes exactly one movie")
    # Included movies first, so a movie that continues one can start from its end.
    def deps(n):
        first = next((c for c in load_movie(n)), {})
        return [first["_from"]] if first.get("_from") in names else []
    ordered: list[str] = []
    def visit(n):
        if n not in ordered:
            for d in deps(n):
                visit(d)
            ordered.append(n)
    for n in names:
        visit(n)
    ends: dict = {}
    fail = 0
    for n in ordered:
        got = replay(n, rom, ends if op == "run" else None)
        golden = MOVIES / f"{n}.golden.json"
        if op == "record":
            golden.write_text(json.dumps(got, indent=1, sort_keys=True) + "\n")
            print(f"recorded {golden.relative_to(ROOT)}: {len(got['checkpoints'])} checkpoints, "
                  f"{got['frames']} frames, save {got['save']}")
            continue
        if not golden.exists():
            print(f"{n}: no golden file; run smoke.py record {n}")
            fail = 1
            continue
        errs = compare(n, got, json.loads(golden.read_text()))
        print(f"{n}: {'OK' if not errs else 'FAIL'} ({len(got['checkpoints'])} checkpoints, "
              f"{got['frames']} frames, rom {rom.name})")
        for e in errs:
            print(f"  {e}")
        fail |= bool(errs)
    return fail


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
