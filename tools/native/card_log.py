"""Log the card ROM reads melonDS makes over a movie: one line per B7
command, "FRAME ADDRESS_HEX", for gating the native's reads in a replay
(run_movie.py --card).

    python3 tools/native/card_log.py MOVIE OUT.txt [--rom baserom.nds]

Uses the headless player's write watch on the card command bytes and
ROMCTRL (0x040001a4-0x040001af): a store to ROMCTRL with bit 31 starts the
command whose bytes were written before it.
"""
import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("movie")
    ap.add_argument("out")
    ap.add_argument("--rom", default=str(ROOT / "baserom.nds"))
    a = ap.parse_args()
    import smoke
    sav = ROOT / "build" / "native" / "card_log.sav"
    if sav.exists():
        sav.unlink()
    p = smoke.Player(Path(a.rom), sav)
    cmd = bytearray(8)
    out = []
    try:
        p.send({"cmd": "watch", "addr": "040001a4", "len": 12, "kind": "w"})
        for c in smoke.load_movie(a.movie):
            c.pop("_from", None)
            c.pop("_line", None)
            if c["cmd"] == "checkpoint":
                continue
            p.send(c)
            for h in p.send({"cmd": "hits"}).get("hits", []):
                addr, size, val = int(h["addr"], 16), h["size"], int(h["val"], 16)
                for k in range(size):
                    o = addr + k - 0x040001a8
                    if 0 <= o < 8:
                        cmd[o] = (val >> (8 * k)) & 255
                if addr == 0x040001a4 and size == 4 and (val >> 31) and cmd[0] == 0xb7:
                    out.append("%d %08x\n" % (h["frame"], int.from_bytes(cmd[1:5], "big")))
    finally:
        p.close()
    Path(a.out).write_text("".join(out))
    print("%d card reads" % len(out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
