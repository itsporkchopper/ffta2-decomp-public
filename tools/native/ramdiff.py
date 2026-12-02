"""Diff main RAM between the headless melonDS player and the native build at
the same movie frame, grouped by the symbol each differing byte falls in.

    python3 tools/native/ramdiff.py MOVIE FRAME OFFSET

MOVIE is a tools/movies name, FRAME a melonDS frame, OFFSET what to add to
it for the native frame (run_movie.py's --offset). The native run inherits
the environment (FFTA2_VBLANK_BASE and friends). Unnamed ranges show as
?ADDR in 256-byte rows.
"""
import bisect
import json
import os
import subprocess
import sys
movie, frame, offset = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
def play(*a):
    return subprocess.run(["python3", "tools/play.py", *a], capture_output=True, text=True).stdout.strip()
play("start", "--rom", "baserom.nds")
f = 0
for raw in open("tools/movies/%s.jsonl" % movie):
    if not raw.strip() or raw.startswith("#"): continue
    c = json.loads(raw)
    if c["cmd"] == "checkpoint": continue
    n = int(c.get("frames", 2 if c["cmd"] == "press" else 1)) + (int(c.get("release", 10)) if c["cmd"] in ("press", "touch") else 0)
    if f + n > frame:
        # only part fits: keep a press's held keys (see replay_to.py)
        k = frame - f
        hold = int(c.get("frames", 2)) if c["cmd"] == "press" else 0
        if c["cmd"] == "press":
            play("raw", json.dumps({"cmd": "step", "frames": min(k, hold), "pad": c.get("pad", "")}))
            if k > hold:
                play("raw", json.dumps({"cmd": "step", "frames": k - hold}))
        else:
            play("raw", json.dumps(dict(c, frames=k) if c["cmd"] == "step" else {"cmd": "step", "frames": k}))
        f += k
        break
    play("raw", json.dumps(c)); f += n
    if f >= frame: break
ds = bytearray()
for a in range(0x02000000, 0x02400000, 0x10000):
    ds += bytes.fromhex(json.loads(play("read", "%08x" % a, str(0x10000)))["hex"])
play("stop")
r = subprocess.run(["build/native/ffta2-native", "--rom", "baserom.nds", "--script", "build/native/%s.script" % movie,
                    "--frames", str(frame + offset + 1), "--dump", "02000000:%d@%d" % (0x400000, frame + offset)],
                   capture_output=True, text=True, env=dict(os.environ, IO_GUARD_QUIET="1"))
nat = None
for line in r.stdout.splitlines():
    if line.startswith("dump 02000000"):
        nat = bytes.fromhex(line.split()[3])
m = json.load(open("tools/ram_map.json"))
syms = sorted((int(v["addr"], 16), k, v["len"]) for k, v in m.items())
addrs = [s[0] for s in syms]
diffs = {}
for i in range(len(ds)):
    if ds[i] != nat[i]:
        a = 0x02000000 + i
        j = bisect.bisect_right(addrs, a) - 1
        name = "%s+%x" % (syms[j][1], a - syms[j][0]) if j >= 0 and a < syms[j][0] + max(syms[j][2], 1) else "?%08x" % (a & ~0xff)
        key = name.split("+")[0]
        diffs.setdefault(key, []).append(a)
print("differing bytes:", sum(len(v) for v in diffs.values()), "in", len(diffs), "objects")
for k, v in sorted(diffs.items(), key=lambda kv: kv[1][0])[:60]:
    print("  %-48s %5d bytes from %08x" % (k, len(v), v[0]))
