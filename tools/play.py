#!/usr/bin/env python3
"""Turn-by-turn control of a persistent headless ffta2-play process.

    play.py start [--rom build/ffta2_usa.nds] [--sav build/play.sav]
    play.py step 60 [A,B]          hold buttons for N frames
    play.py press START [frames] [release]
    play.py touch X Y [frames]
    play.py shot [path] [top|bottom|both] [scale]
    play.py read ADDR LEN
    play.py write ADDR HEX
    play.py peek NAME              resolve NAME via tools/ram_map.json
    play.py save PATH | load PATH
    play.py info | stop
    play.py raw '{"cmd":...}'

The player listens on build/play.sock. Screenshots default to
build/shots/latest.png.
"""
from __future__ import annotations
import json
import os
import socket
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOCK = os.path.join(ROOT, "build", "play.sock")
PLAYER = os.path.join(ROOT, "build", "headless", "ffta2-play")
RAM_MAP = os.path.join(ROOT, "tools", "ram_map.json")


def send(cmd: dict) -> dict:
    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    try:
        s.connect(SOCK)
    except OSError:
        sys.exit("player not running; use: play.py start")
    with s, s.makefile("rw") as f:
        f.write(json.dumps(cmd) + "\n")
        f.flush()
        line = f.readline()
    if not line:
        sys.exit("player closed the connection")
    return json.loads(line)


def start(args: list[str]) -> dict:
    rom = os.path.join(ROOT, "baserom.nds")
    sav = None
    i = 0
    while i < len(args):
        if args[i] == "--rom":
            rom = args[i + 1]; i += 2
        elif args[i] == "--sav":
            sav = args[i + 1]; i += 2
        else:
            sys.exit(f"unknown start option {args[i]}")
    if not os.path.exists(PLAYER):
        sys.exit(f"{PLAYER} missing; build it with: ninja -C build/headless ffta2-play")
    if os.path.exists(SOCK):
        try:
            send({"cmd": "quit"})
        except SystemExit:
            pass
        if os.path.exists(SOCK):
            os.unlink(SOCK)
    cmd = [PLAYER, "--rom", rom, "--control-socket", SOCK]
    if sav:
        cmd += ["--sav", sav]
    log = open(os.path.join(ROOT, "build", "play.log"), "w")
    subprocess.Popen(cmd, stdout=log, stderr=log, start_new_session=True)
    for _ in range(100):
        if os.path.exists(SOCK):
            return send({"cmd": "info"})
        time.sleep(0.05)
    sys.exit("player did not start; see build/play.log")


def peek(name: str) -> dict:
    with open(RAM_MAP) as f:
        ram = json.load(f)
    if name not in ram:
        sys.exit(f"unknown name {name}; known: {', '.join(sorted(ram))}")
    entry = ram[name]
    reply = send({"cmd": "read", "addr": entry["addr"], "len": entry.get("len", 4)})
    if "hex" in reply:
        raw = bytes.fromhex(reply["hex"])
        reply["value"] = int.from_bytes(raw, "little", signed=entry.get("signed", False))
    return reply


def main(argv: list[str]) -> int:
    if not argv:
        print(__doc__)
        return 2
    op, args = argv[0], argv[1:]
    if op == "start":
        reply = start(args)
    elif op == "step":
        reply = send({"cmd": "step", "frames": int(args[0]) if args else 1,
                      "pad": args[1] if len(args) > 1 else ""})
    elif op == "press":
        reply = send({"cmd": "press", "pad": args[0],
                      "frames": int(args[1]) if len(args) > 1 else 2,
                      "release": int(args[2]) if len(args) > 2 else 10})
    elif op == "touch":
        reply = send({"cmd": "touch", "x": int(args[0]), "y": int(args[1]),
                      "frames": int(args[2]) if len(args) > 2 else 2})
    elif op == "shot":
        path = args[0] if args else os.path.join(ROOT, "build", "shots", "latest.png")
        os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
        reply = send({"cmd": "shot", "path": os.path.abspath(path),
                      "screen": args[1] if len(args) > 1 else "both",
                      "scale": int(args[2]) if len(args) > 2 else 1})
    elif op == "read":
        reply = send({"cmd": "read", "addr": args[0], "len": int(args[1]) if len(args) > 1 else 4})
    elif op == "write":
        reply = send({"cmd": "write", "addr": args[0], "hex": args[1]})
    elif op == "peek":
        reply = peek(args[0])
    elif op in ("save", "load"):
        reply = send({"cmd": op, "path": os.path.abspath(args[0])})
    elif op == "info":
        reply = send({"cmd": "info"})
    elif op == "stop":
        reply = send({"cmd": "quit"})
    elif op == "raw":
        reply = send(json.loads(args[0]))
    else:
        print(__doc__)
        return 2
    print(json.dumps(reply))
    return 1 if "error" in reply else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
