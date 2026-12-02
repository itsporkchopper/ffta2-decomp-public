"""Replay a movie on the headless melonDS player up to a frame, then read
memory there: the DS side of a native-versus-DS comparison.

    python3 tools/native/replay_to.py MOVIE FRAME ADDR LEN
"""
import json
import subprocess
import sys
movie, stop, addr, ln = sys.argv[1], int(sys.argv[2]), sys.argv[3], sys.argv[4]
def play(*a):
    return subprocess.run(["python3", "tools/play.py", *a], capture_output=True, text=True).stdout.strip()
print(play("start", "--rom", "baserom.nds"))
frame = 0
for raw in open("tools/movies/%s.jsonl" % movie):
    if not raw.strip() or raw.startswith("#"): continue
    c = json.loads(raw)
    if c["cmd"] == "checkpoint": continue
    n = int(c.get("frames", 2 if c["cmd"] == "press" else 1)) + (int(c.get("release", 10)) if c["cmd"] in ("press", "touch") else 0)
    if frame + n > stop:
        # only part of this command fits: keep its held keys (a press holds
        # for "frames", then releases), so the input is not lost
        k = stop - frame
        hold = int(c.get("frames", 2 if c["cmd"] == "press" else 1)) if c["cmd"] in ("press", "step") else 0
        pad = c.get("pad", "")
        if c["cmd"] == "press":
            play("raw", json.dumps({"cmd": "step", "frames": min(k, hold), "pad": pad}))
            if k > hold:
                play("raw", json.dumps({"cmd": "step", "frames": k - hold}))
        else:
            play("raw", json.dumps(dict(c, frames=k) if c["cmd"] == "step" else {"cmd": "step", "frames": k}))
        frame += k
        break
    play("raw", json.dumps(c)); frame += n
    if frame >= stop: break
print("frame", frame, play("read", addr, ln))
play("stop")
