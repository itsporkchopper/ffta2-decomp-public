"""rng.py against values derived by hand from the matching C."""
import io
import sys
import unittest
from contextlib import redirect_stdout
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import rng  # noqa: E402


class MainLcg(unittest.TestCase):
    """src/main/Rand_Init.c, src/main/Rand_NextU32.c."""

    def test_seed_one(self):
        # Rand_Init: s = 1, m = 0x5d588b656c078965, a = 0x269ec3.
        # s1 = m*1 + a = 0x5d588b65_6c078965 + 0x269ec3
        #    low word 0x6c078965 + 0x00269ec3 = 0x6c2e2828 (no carry)
        #    = 0x5d588b656c2e2828; Rand_NextU32 returns s1 >> 32 = 0x5d588b65.
        g = rng.Gen.seeded("main", 1)
        self.assertEqual(g.next()[0], 0x5D588B65)
        self.assertEqual(g.s, 0x5D588B656C2E2828)

    def test_seed_zero(self):
        # s1 = m*0 + a = 0x269ec3 < 2^32, so the first output is 0.
        g = rng.Gen.seeded("main", 0)
        self.assertEqual(g.next()[0], 0)
        self.assertEqual(g.s, 0x269EC3)

    def test_seed_zero_extends(self):
        # Rand_Init stores a u32 into the u64 s: 0xffffffff stays positive.
        self.assertEqual(rng.Gen.seeded("main", 0xFFFFFFFF).s, 0xFFFFFFFF)

    def test_views(self):
        # Seed 1: Rand_NextU32 = 0x5d588b65. Rand_NextU16 keeps 0x8b65 = 35685;
        # (Rand_NextU32 >> 16) = 0x5d58 = 23896; 0x5d588b65 % 100:
        # 0x5d588b65 = 1566083941 = 15660839 * 100 + 41.
        self.assertEqual(rng.Gen.seeded("main", 1).next(None, "u16")[1], 35685)
        self.assertEqual(rng.Gen.seeded("main", 1).next(None, "hi16")[1], 23896)
        self.assertEqual(rng.Gen.seeded("main", 1).next(100)[1], 41)

    def test_from_ram_uses_stored_constants(self):
        # 24 bytes s, m, a little-endian; m = 1, a = 2 gives s1 = s + 2.
        data = ((5).to_bytes(8, "little") + (1).to_bytes(8, "little")
                + (2).to_bytes(8, "little"))
        g = rng.from_bytes("main", data)
        g.step()
        self.assertEqual(g.s, 7)

    def test_live_ram(self):
        # Read with play.py from the local savestates (2026-11-28):
        # st_portal s = 0x2ea203e60ec53d9c; 600 idle frames later
        # s = 0x7ab31aca43b1dd20. st_battle1 s = 0xc8529f86dabc9c73, which
        # is 620 draws after Rand_Init with s = 0x567.
        g = rng.Gen.seeded("main", 0x567)
        for _ in range(620):
            g.step()
        self.assertEqual(g.s, 0xC8529F86DABC9C73)
        g = rng.Gen("main", 0x2EA203E60EC53D9C)
        for _ in range(116):
            g.step()
        self.assertEqual(g.s, 0x7AB31ACA43B1DD20)

    def test_play_read_json(self):
        self.assertEqual(rng.parse_hex_bytes('{"hex": "0102"}'), b"\x01\x02")


class EfxLcg(unittest.TestCase):
    """src/ov000/Rand_SeedLcg.c, src/ov000/Rand_NextBelow.c."""

    def test_next_below(self):
        # Seed 1 steps to the same s1 as main: high word x = 0x5d588b65.
        # (x << 12) >> 32 = x >> 20 = 0x5d5 = 1493; (1493 * 100) >> 12 =
        # 149300 >> 12 = 36 (149300 / 4096 = 36.45).
        g = rng.Gen.seeded("efx", 1)
        self.assertEqual(g.next(100)[1], 36)

    def test_zero_bound_does_not_step(self):
        g = rng.Gen.seeded("efx", 1)
        self.assertEqual(g.next(0), (None, 0))
        self.assertEqual(g.s, 1)

    def test_seed_sign_extends(self):
        # Rand_SeedLcg(-1): p[0] = 0xffffffff, p[1] = -1 >> 31 = 0xffffffff,
        # so s = 2^64 - 1 and s1 = a - m mod 2^64:
        # 2^64 - 0x5d588b656c078965 = 0xa2a7749a93f8769b;
        # + 0x269ec3: 0x769b + 0x9ec3 = 0x1155e, 0x93f8 + 0x26 + 1 = 0x941f
        # -> 0xa2a7749a941f155e, high word 0xa2a7749a.
        g = rng.Gen.seeded("efx", -1)
        self.assertEqual(g.s, (1 << 64) - 1)
        self.assertEqual(g.next()[0], 0xA2A7749A)
        self.assertEqual(g.s, 0xA2A7749A941F155E)


class MslRand(unittest.TestCase):
    """src/main/rand.c, initial gMslRandState = 1 (build/arm9.bin)."""

    def test_first_from_one(self):
        # x1 = 1 * 0x41c64e6d + 0x3039: 0x4e6d + 0x3039 = 0x7ea6, no carry
        # -> 0x41c67ea6; (x1 >> 16) & 0x7fff = 0x41c6 = 16838.
        g = rng.Gen.seeded("msl", 1)
        self.assertEqual(g.next()[0], 16838)
        self.assertEqual(g.s, 0x41C67EA6)


class U32Lcgs(unittest.TestCase):
    """src/main/Battle_NextRandomU16.c, src/main/UnitActor_NextRandomU16.c."""

    def test_battle_seed_one(self):
        # s1 = 0x5d588b65 + 0x269ec3: 0x8b65 + 0x9ec3 = 0x12a28,
        # 0x5d58 + 0x26 + 1 = 0x5d7f -> 0x5d7f2a28; >> 16 = 0x5d7f = 23935.
        for kind in ("battle", "actor"):
            g = rng.Gen.seeded(kind, 1)
            self.assertEqual(g.next()[0], 0x5D7F)
            self.assertEqual(g.s, 0x5D7F2A28)
        # UnitActor_TestPercentChance compares v % 10000: 23935 % 10000 = 3935.
        self.assertEqual(rng.Gen.seeded("actor", 1).next(10000)[1], 3935)


class WirelessLcg(unittest.TestCase):
    """src/ov013/WirelessManager_SelectChannelFromMask.c."""

    def test_select(self):
        # x = 0: x1 = 0x3039, x1 & 0xff = 0x39 = 57; 16 channels:
        # ((16 * 57) << 8) >> 16 = 912 >> 8 = 3.
        g = rng.Gen.seeded("wireless", 0)
        self.assertEqual(g.next(16), (0x3039, 3))


class Cli(unittest.TestCase):
    def run_cli(self, argv):
        out = io.StringIO()
        with redirect_stdout(out):
            code = rng.main(argv)
        return code, out.getvalue()

    def test_seed_command(self):
        code, out = self.run_cli(["seed", "1", "1"])
        self.assertEqual(code, 0)
        self.assertIn("raw=0x5d588b65", out)

    def test_find(self):
        g = rng.Gen.seeded("main", 0x567)
        outs = [g.next(100)[1] for _ in range(10)][6:9]
        code, out = self.run_cli(["find"] + [str(v) for v in outs]
                                 + ["--seed", "0x567", "--mod", "100",
                                    "--max-steps", "50"])
        self.assertEqual(code, 0)
        self.assertIn("7", out.split())


if __name__ == "__main__":
    unittest.main()
