#!/usr/bin/env python3
"""Turn-by-turn control of a persistent headless ffta2-play process.

    play.py start [--rom build/ffta2_usa.nds] [--sav build/play.sav]
    play.py step 60 [A,B]          hold buttons for N frames
    play.py press START [frames] [release]
    play.py touch X Y [frames]
    play.py shot [path] [top|bottom|both] [scale]
    play.py read ADDR LEN
    play.py write ADDR HEX
    play.py peek NAME [LEN]        read a named global (tools/ram_map.json, from
                                   tools/ram_map.py); value for LEN <= 8
    play.py watch ADDR|NAME [LEN] [--pc FUNC] [--lr FUNC] [--read|--rw]
                                   log every ARM9 write (CPU or DMA) to the range,
                                   or its reads (--read) or both (--rw);
                                   --pc/--lr keep only writes whose pc/lr is in
                                   that function (a name, or LO-HI in hex)
    play.py hits                   print and clear the logged writes, with the
                                   functions holding pc and lr
    play.py unwatch                drop all watches
    play.py units                  the battle's units, from the unit-actor list
                                   (include/unit.h fields); [] outside battle
    play.py save PATH | load PATH
    play.py info | stop
    play.py raw '{"cmd":...}'

The player listens on build/play.sock (or $FFTA2_PLAY_SOCK; its log is
the same path with .log); $FFTA2_PLAYER picks another player binary.
Screenshots default to build/shots/latest.png.
"""
from __future__ import annotations
import json
import os
import socket
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# FFTA2_PLAY_SOCK lets several sessions run their own players side by side.
SOCK = os.environ.get("FFTA2_PLAY_SOCK") or os.path.join(ROOT, "build", "play.sock")
PLAYER = os.environ.get("FFTA2_PLAYER") or os.path.join(ROOT, "build", "headless", "ffta2-play")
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
    log = open(os.path.splitext(SOCK)[0] + ".log", "w")
    subprocess.Popen(cmd, stdout=log, stderr=log, start_new_session=True)
    for _ in range(100):
        if os.path.exists(SOCK):
            return send({"cmd": "info"})
        time.sleep(0.05)
    sys.exit(f"player did not start; see {os.path.splitext(SOCK)[0]}.log")


def peek(name: str, length: int | None = None) -> dict:
    with open(RAM_MAP) as f:
        ram = json.load(f)
    if name not in ram:
        # A rename may have landed since tools/ram_map.json was generated.
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import ram_map
        ram = ram_map.build()
    if name not in ram:
        import difflib
        close = difflib.get_close_matches(name, list(ram), n=8, cutoff=0.6)
        sub = [k for k in ram if name.lower() in k.lower()][:8]
        hint = ", ".join(dict.fromkeys(close + sub)) or "none"
        sys.exit(f"unknown name {name}; close: {hint}")
    entry = ram[name]
    n = length if length is not None else entry.get("len", 4)
    reply = send({"cmd": "read", "addr": entry["addr"], "len": n})
    reply["name"] = name
    reply["module"] = entry.get("module", "main")
    if "hex" in reply and n <= 8:
        raw = bytes.fromhex(reply["hex"])
        reply["value"] = int.from_bytes(raw, "little", signed=entry.get("signed", False))
    return reply


def code_range(spec: str) -> tuple[str, str]:
    if "-" in spec:
        lo, hi = spec.split("-", 1)
        return f"{int(lo, 16):x}", f"{int(hi, 16):x}"
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import ram_map
    found = [(a, b) for a, b, n, _ in ram_map.functions() if n == spec]
    if not found:
        sys.exit(f"unknown function {spec}")
    return f"{found[0][0]:x}", f"{found[0][1]:x}"


def watch(args: list[str]) -> dict:
    opts = {}
    rest = []
    i = 0
    while i < len(args):
        if args[i] in ("--read", "--rw"):
            opts["kind"] = "r" if args[i] == "--read" else "rw"
            i += 1
        elif args[i] in ("--pc", "--lr"):
            lo, hi = code_range(args[i + 1])
            opts[args[i][2:] + "_lo"], opts[args[i][2:] + "_hi"] = lo, hi
            i += 2
        else:
            rest.append(args[i]); i += 1
    target, length = rest[0], int(rest[1], 0) if len(rest) > 1 else None
    try:
        addr, n = f"{int(target, 16):08x}", length or 1
    except ValueError:
        with open(RAM_MAP) as f:
            ram = json.load(f)
        if target not in ram:
            sys.exit(f"unknown name {target}; use an address or a tools/ram_map.json name")
        addr, n = ram[target]["addr"], length or ram[target]["len"]
    return send(dict({"cmd": "watch", "addr": addr, "len": n}, **opts))


def hits() -> dict:
    reply = send({"cmd": "hits"})
    if reply.get("hits"):
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import ram_map
        funcs = ram_map.functions()
        for h in reply["hits"]:
            # A DMA write's pc and lr are those of whatever the CPU was running.
            h["pc_in"] = ram_map.functions_at(int(h["pc"], 16), funcs)
            h["lr_in"] = ram_map.functions_at(int(h["lr"], 16), funcs)
            # Stack words that point into code: saved return addresses of the
            # callers (lr is stale once the writer has called something).
            h["stack_in"] = [f"{w}: {n}" for w in h.get("stack", [])
                             for n in ram_map.functions_at(int(w, 16), funcs)]
    return reply


def units() -> list:
    """Walk the battle's unit-actor list: ctx = u32 at gBattleControl, list head
    at ctx + 0x9db8 + 0x25a0 (UnitActor_FindByUnit.c, UnitActor_GetOrCreate.c),
    node +0x0 next, +0xc Unit (List_FindByKey.c). Fields from include/unit.h."""
    import struct
    with open(RAM_MAP) as f:
        ctx_addr = int(json.load(f)["gBattleControl"]["addr"], 16)

    def rd(addr, n):
        return bytes.fromhex(send({"cmd": "read", "addr": f"{addr:08x}", "len": n})["hex"])

    def u32(addr):
        return struct.unpack("<I", rd(addr, 4))[0]

    ctx = u32(ctx_addr)
    out = []
    node = u32(ctx + 0x9db8 + 0x25a0) if ctx else 0
    while node and len(out) < 64:
        unit = u32(node + 0xc)
        r = rd(unit, 0x44)
        hp, hpmax, mp, mpmax = struct.unpack_from("<4H", r, 0x34)
        out.append({"actor": f"{node:08x}", "unit": f"{unit:08x}", "template": r[5],
                    "type": r[6], "race": r[7], "flags": f"{struct.unpack_from('<H', r, 0x0a)[0]:04x}",
                    "level": r[0x1a], "hp": [hp, hpmax], "mp": [mp, mpmax],
                    "slot": r[4]})
        node = u32(node)
    return out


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
        reply = peek(args[0], int(args[1], 0) if len(args) > 1 else None)
    elif op == "watch":
        reply = watch(args)
    elif op == "units":
        reply = {"units": units()}
    elif op == "hits":
        reply = hits()
    elif op == "unwatch":
        reply = send({"cmd": "unwatch"})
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
