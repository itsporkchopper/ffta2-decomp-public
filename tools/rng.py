#!/usr/bin/env python3
"""Predict the game's random number generators (see docs/research/rng.md).

    rng.py seed VALUE N [--gen G] [--mod M] [--view V]
    rng.py find OUT1 OUT2 ... (--seed VALUE | --state HEX) [--mod M]
                [--gen G] [--view V] [--max-steps K]
    rng.py from-ram HEX [N] [--gen G] [--mod M] [--view V]

seed      seeds G the way the game does and prints the next N outputs
          (index, state, raw output, and the reduced value with --mod).
find      steps forward from a seed or a state and prints every index
          (1-based, the numbering `seed` prints) where the observed
          outputs OUT1 OUT2 ... start, within --max-steps (default 100000).
from-ram  takes the state bytes as `python3 tools/play.py read ADDR LEN`
          prints them (the hex string or the whole {"hex": ...} line) and
          predicts the next N (default 10). It uses the multiplier and
          addend from the bytes when they are included, as the code does.

Generators (--gen, default main), state address and bytes for from-ram:
  main      gRngState 0x02126004, 24 bytes: u64 s, u64 m, u64 a.
            Rand_NextU32: s = m*s + a mod 2^64, returns s >> 32.
            Rand_Init seeds s = the u32 at 0x027ffc3c, zero-extended.
  efx       gRandLcgState 0x027e12d0 (DTCM), 24 bytes, same layout and
            constants. Rand_NextBelow(n) and Rand_NextBelowForEffects(n):
            return ((s >> 52) * n) >> 12 (s32 arithmetic) after the step,
            and 0 without stepping when n == 0. Needs --mod for that form.
            Rand_SeedLcg sign-extends its seed.
  msl       gMslRandState 0x0211bd2c, 4 bytes. rand(): x = x*0x41c64e6d +
            0x3039 mod 2^32, returns (x >> 16) & 0x7fff.
  battle    battle context + 0xc944, 12 bytes: u32 s, m, a.
            Battle_NextRandomU16: s = m*s + a mod 2^32, returns s >> 16.
  actor     unit actor + 0x10, 12 bytes: u32 s, m, a. UnitActor_NextRandomU16,
            same step and output as battle.
  wireless  gWirelessRngState 0x0213e570 (ov013), 4 bytes. x = x*0x10dcd +
            0x3039 mod 2^32; raw output is x; --mod M gives
            (M * (x & 0xff)) >> 8, as WirelessManager_SelectChannelFromMask.
            `seed` takes the stored value of gWirelessRngState.
            WH_StartMeasureChannel stores one step of (MAC halves +
            VBlank count), so seeding with that sum puts the listing
            one draw early: its first output is the stored value.

--view (main only): u32 (Rand_NextU32, default), u16 (Rand_NextU16 and the
u16 casts), hi16 (Rand_NextU32 >> 16). --mod M then prints view % M.

Examples:
    rng.py seed 1 5
    rng.py seed 0x567 3 --mod 100
    rng.py find 12 3 99 --seed 0x567 --mod 100
    rng.py from-ram 739cbcda869f52c86589076c658b585dc39e260000000000 5
"""
from __future__ import annotations

import argparse
import json
import sys

M64 = (1 << 64) - 1
M32 = (1 << 32) - 1
MAIN_MUL = 0x5D588B656C078965
MAIN_ADD = 0x269EC3
U32_MUL = 0x5D588B65
U32_ADD = 0x269EC3
MSL_MUL = 0x41C64E6D
MSL_ADD = 0x3039
WL_MUL = 0x10DCD
WL_ADD = 0x3039
GENS = ("main", "efx", "msl", "battle", "actor", "wireless")


def s32(v: int) -> int:
    v &= M32
    return v - (1 << 32) if v & 0x80000000 else v


class Gen:
    """One generator: state s with multiplier m and addend a."""

    def __init__(self, kind: str, s: int, m: int | None = None,
                 a: int | None = None):
        if kind not in GENS:
            raise ValueError("unknown generator %r" % kind)
        self.kind = kind
        if kind in ("main", "efx"):
            self.mask = M64
            self.m = MAIN_MUL if m is None else m
            self.a = MAIN_ADD if a is None else a
        elif kind in ("battle", "actor"):
            self.mask = M32
            self.m = U32_MUL if m is None else m
            self.a = U32_ADD if a is None else a
        elif kind == "msl":
            self.mask, self.m, self.a = M32, MSL_MUL, MSL_ADD
        else:
            self.mask, self.m, self.a = M32, WL_MUL, WL_ADD
        self.s = s & self.mask

    @classmethod
    def seeded(cls, kind: str, value: int) -> "Gen":
        """Seed as the game does: Rand_Init zero-extends a u32, Rand_SeedLcg
        sign-extends an s32; the 32-bit generators store the value as is."""
        if kind == "main":
            return cls(kind, value & M32)
        if kind == "efx":
            return cls(kind, s32(value) & M64)
        return cls(kind, value & M32)

    def step(self) -> int:
        """Advance once and return the raw output."""
        self.s = (self.m * self.s + self.a) & self.mask
        if self.kind in ("main", "efx"):
            return self.s >> 32
        if self.kind in ("battle", "actor"):
            return (self.s >> 16) & 0xFFFF
        if self.kind == "msl":
            return (self.s >> 16) & 0x7FFF
        return self.s

    def next(self, mod: int | None = None, view: str = "u32") -> tuple:
        """Return (raw, reduced) for one draw, reduced as the callers do."""
        if self.kind == "efx" and mod is not None and mod == 0:
            return None, 0  # Rand_NextBelow(0) returns 0 without stepping
        raw = self.step()
        val = raw
        if self.kind == "main":
            if view == "u16":
                val = raw & 0xFFFF
            elif view == "hi16":
                val = raw >> 16
        if mod is None:
            return raw, val
        if self.kind == "efx":
            return raw, s32((raw >> 20) * mod) >> 12
        if self.kind == "wireless":
            return raw, (mod * (raw & 0xFF)) >> 8
        return raw, val % mod


def parse_hex_bytes(text: str) -> bytes:
    text = text.strip()
    if text.startswith("{"):
        text = json.loads(text)["hex"]
    return bytes.fromhex(text.replace(" ", ""))


def from_bytes(kind: str, data: bytes) -> Gen:
    """Build a generator from little-endian RAM bytes (see the docstring)."""
    def word(off: int, size: int) -> int:
        return int.from_bytes(data[off:off + size], "little")
    if kind in ("main", "efx"):
        if len(data) >= 24:
            return Gen(kind, word(0, 8), word(8, 8), word(16, 8))
        if len(data) == 8:
            return Gen(kind, word(0, 8))
        raise ValueError("%s state is 24 bytes (s, m, a) or 8 bytes (s)" % kind)
    if kind in ("battle", "actor"):
        if len(data) >= 12:
            return Gen(kind, word(0, 4), word(4, 4), word(8, 4))
        if len(data) == 4:
            return Gen(kind, word(0, 4))
        raise ValueError("%s state is 12 bytes (s, m, a) or 4 bytes (s)" % kind)
    if len(data) < 4:
        raise ValueError("%s state is 4 bytes" % kind)
    return Gen(kind, word(0, 4))


def find(gen: Gen, outs: list, mod: int | None, view: str,
         max_steps: int) -> list:
    """1-based indices where the outputs `outs` start, within max_steps."""
    window: list = []
    hits = []
    k = len(outs)
    for i in range(1, max_steps + k):
        window.append(gen.next(mod, view)[1])
        if len(window) > k:
            window.pop(0)
        if len(window) == k and window == outs:
            hits.append(i - k + 1)
    return hits


def show(gen: Gen, n: int, mod: int | None, view: str) -> None:
    width = 16 if gen.mask == M64 else 8
    for i in range(1, n + 1):
        raw, val = gen.next(mod, view)
        state = "%0*x" % (width, gen.s)
        if raw is None:
            print("%d state=%s (n == 0: no step) -> 0" % (i, state))
            continue
        line = "%d state=%s raw=0x%x (%d)" % (i, state, raw, raw)
        if mod is not None or (gen.kind == "main" and view != "u32"):
            line += " -> %d" % val
        print(line)


def main(argv: list) -> int:
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd")

    def common(p):
        p.add_argument("--gen", choices=GENS, default="main")
        p.add_argument("--mod", type=lambda v: int(v, 0))
        p.add_argument("--view", choices=("u32", "u16", "hi16"), default="u32")

    p = sub.add_parser("seed")
    p.add_argument("value", type=lambda v: int(v, 0))
    p.add_argument("n", type=int)
    common(p)
    p = sub.add_parser("find")
    p.add_argument("outs", nargs="+", type=lambda v: int(v, 0))
    p.add_argument("--seed", type=lambda v: int(v, 0))
    p.add_argument("--state")
    p.add_argument("--max-steps", type=int, default=100000)
    common(p)
    p = sub.add_parser("from-ram")
    p.add_argument("hex")
    p.add_argument("n", type=int, nargs="?", default=10)
    common(p)
    args = ap.parse_args(argv)
    if args.cmd is None:
        ap.print_help()
        return 2
    if args.gen == "efx" and args.mod is not None and args.mod < 0:
        ap.error("--mod must be >= 0 for efx")
    if args.mod is not None and args.mod == 0 and args.gen not in ("efx", "wireless"):
        ap.error("--mod 0 divides by zero")
    if args.view != "u32" and args.gen != "main":
        ap.error("--view applies to --gen main only")
    if args.cmd == "seed":
        show(Gen.seeded(args.gen, args.value), args.n, args.mod, args.view)
    elif args.cmd == "from-ram":
        show(from_bytes(args.gen, parse_hex_bytes(args.hex)), args.n,
             args.mod, args.view)
    else:
        if (args.seed is None) == (args.state is None):
            ap.error("find needs exactly one of --seed and --state")
        gen = (Gen.seeded(args.gen, args.seed) if args.seed is not None
               else from_bytes(args.gen, parse_hex_bytes(args.state)))
        hits = find(gen, args.outs, args.mod, args.view, args.max_steps)
        if not hits:
            print("not found within %d steps" % args.max_steps)
            return 1
        for h in hits:
            print(h)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
