"""spill.py: the pure parts (cost sums and formulas, tie and flip rules,
the pick replay, loop depths, the hook patch, dump parsing). No compiler.
"""
import struct
import sys
import types
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import spill  # noqa: E402

FLT_MAX = struct.unpack("<f", bytes.fromhex("ffff7f7f"))[0]


def hdr(flags=0):
    h = bytearray(0x30)
    struct.pack_into("<I", h, 0xC, flags)
    return bytes(h)


def make_pass(blocks, nodes=None, k=14):
    """blocks: [[(flags, [(effect, reg), ..]), ..], ..] -> a Pass-like object."""
    p = types.SimpleNamespace(cls=0, nreal=16, k=k, pcode={}, hdr={}, blocks=[], nodes=nodes or {}, color={},
                              push=[])
    ptr = 0x1000
    for blk in blocks:
        p.blocks.append([])
        for flags, args in blk:
            p.pcode[ptr] = [(0, 0, eff, reg) for eff, reg in args]
            p.hdr[ptr] = hdr(flags)
            p.blocks[-1].append(ptr)
            ptr += 0x40
    return p


class Estimate(unittest.TestCase):
    def test_runs_defs_and_copies(self):
        # block 0 (weight 1): v20 = ...; v21 = v20 (a copy)
        # block 1 (weight 8): read v20; a last use (effect 4) of r0; read v20, v21; v20 = ...; read v20
        p = make_pass([
            [(0, [(2, 20)]), (0x10, [(2, 21), (1, 20)])],
            [(0, [(1, 20)]), (0, [(4, 0)]), (0, [(1, 20), (1, 21)]), (0, [(2, 20)]), (0, [(1, 20)])],
        ])
        est = spill.estimate(p, [1, 8])
        # v20: block 0 has its def (D 1); the copy's read follows that def in the block, so it
        # counts no region. Block 1: one region up to the last use (8), one from it up to the block
        # top (8), the def (D 8), and the read after the def counts none.
        self.assertEqual(est[20], [16, 9, 1])
        # v21: defined in the copy (D 1, C 1), read once in block 1 (charged at the last use).
        self.assertEqual(est[21], [8, 1, 1])

    def test_weight_scales_l_and_d_not_c(self):
        p = make_pass([[(0x10, [(2, 21), (1, 20)]), (0, [(1, 21)])]])
        one, eight = spill.estimate(p, [1]), spill.estimate(p, [8])
        self.assertEqual(one[20], [1, 0, 1])
        self.assertEqual(eight[20], [8, 0, 1])
        self.assertEqual(eight[21], [0, 8, 1])

    def test_other_class_and_non_register_args_ignored(self):
        p = make_pass([[(0, [(1, 20)])]])
        ptr = p.blocks[0][0]
        p.pcode[ptr] += [(1, 0, 1, 99), (0, 1, 1, 98)]
        self.assertEqual(set(spill.estimate(p, [1])), {20})


class Cost(unittest.TestCase):
    def test_formulas(self):
        self.assertEqual(spill.cost_of([32, 1, 0], 0x42, False), 65)    # 2L + D - C
        self.assertEqual(spill.cost_of([24, 18, 1], 0x42, False), 65)
        self.assertEqual(spill.cost_of([89, 1, 0], 0x2, True), 88)      # L - D - C
        self.assertEqual(spill.cost_of([3, 3, 1], 0x8000, False), 4)    # 2L - 1 - C
        self.assertEqual(spill.formula(0, True), "L-D-C")
        self.assertEqual(spill.formula(0x8000, False), "2L-1-C")
        self.assertEqual(spill.formula(0x42, False), "2L+D-C")

    def test_priced_ignores_stale_ldc(self):
        nodes = {20: dict(flags=2, cost=0, name="a", adj=[], L=4194304, D=0, C=0)}
        self.assertFalse(spill.priced(types.SimpleNamespace(nodes=nodes)))
        nodes[20]["cost"] = 3
        self.assertTrue(spill.priced(types.SimpleNamespace(nodes=nodes)))


class Ties(unittest.TestCase):
    def test_exact_tie(self):
        self.assertTrue(spill.is_tie(65, 15, 65, 15))
        self.assertTrue(spill.is_tie(2, 4, 3, 6))
        self.assertFalse(spill.is_tie(65, 15, 67, 15))
        self.assertTrue(spill.is_tie(0, 0, 0, 5))    # degree 0 counts as 1

    def test_wins_at(self):
        # batch 1192: base v48 (65/15) is picked over cur v49 (67/15); cur, the higher vreg, wins from 65.
        self.assertEqual(spill.wins_at(49, 15, 48, 65, 15), 65)
        # the lower vreg needs a strictly lower quotient
        self.assertEqual(spill.wins_at(48, 15, 49, 65, 15), 64)
        self.assertEqual(spill.wins_at(325, 14, 48, 65, 15), 60)   # 61/14 > 65/15 > 60/14


class Trace(unittest.TestCase):
    def clique(self, costs, k=3, flags=None):
        vs = sorted(costs)
        nodes = {v: dict(flags=(flags or {}).get(v, 2), cost=costs[v], name="", adj=[u for u in vs if u != v])
                 for v in vs}
        return types.SimpleNamespace(nodes=nodes, nreal=16, k=k)

    def test_tie_takes_highest_vreg(self):
        p = self.clique({20: 6, 21: 6, 22: 6, 23: 9})
        order, picks = spill.trace(p, FLT_MAX)
        self.assertEqual(picks[0]["best"], 22)
        self.assertEqual([x[0] for x in picks[0]["cands"]], [22, 21, 20, 23])
        self.assertEqual(len(picks), 1)                 # then every degree is below K
        self.assertEqual(order, [23, 21, 20, 22])       # coloured first .. last

    def test_lowest_quotient_and_overrides(self):
        p = self.clique({20: 6, 21: 5, 22: 7, 23: 9})
        self.assertEqual(spill.trace(p, FLT_MAX)[1][0]["best"], 21)
        self.assertEqual(spill.trace(p, FLT_MAX, {22: 4})[1][0]["best"], 22)

    def test_protected_last(self):
        p = self.clique({20: 0, 21: 5, 22: 7, 23: 9}, flags={20: 0x82})
        picks = spill.trace(p, FLT_MAX)[1]
        self.assertEqual(picks[0]["best"], 21)
        self.assertTrue(picks[0]["cands"][-1][4])

    def test_coalesced_nodes_left_out(self):
        p = self.clique({20: 6, 21: 5, 22: 7, 23: 9, 24: 1}, flags={24: 6})
        self.assertNotIn(24, [x[0] for x in spill.trace(p, FLT_MAX)[1][0]["cands"]])


class Loops(unittest.TestCase):
    def test_nested(self):
        # 0 -> 1 -> 2 -> 3 -> 2 (inner), 3 -> 4 -> 1 (outer), 4 -> 5
        succ = {0: [1], 1: [2], 2: [3], 3: [2, 4], 4: [1, 5], 5: []}
        self.assertEqual(spill.loop_depths([0, 1, 2, 3, 4, 5], succ), {0: 0, 1: 1, 2: 2, 3: 2, 4: 1, 5: 0})

    def test_self_loop_and_none(self):
        self.assertEqual(spill.loop_depths([0, 1, 2], {0: [1], 1: [1, 2], 2: []}), {0: 0, 1: 1, 2: 0})
        self.assertEqual(spill.loop_depths([0, 1], {0: [1], 1: []}), {0: 0, 1: 0})


class Dump(unittest.TestCase):
    def test_patch_adds_one_record_after_the_block_line(self):
        src = ('void f(void) {\n\tfor (b = x; b; b = *(u8 **)b) {\n\t\tputs_("B ");\n\t\tputc_(\'\\n\');\n'
               + spill.BW_ANCHOR_LOOP + "\t\t}\n\t}\n\t" + spill.BW_ANCHOR_LOOP.strip() + "\n}\n")
        out = spill.patch_hook(src)
        self.assertEqual(out.count('puts_("bw ");'), 1)
        self.assertLess(out.index('puts_("B ");'), out.index('puts_("bw ");'))
        self.assertLess(out.index('puts_("bw ");'), out.index(spill.BW_ANCHOR_LOOP))
        self.assertEqual(out.replace(spill.BW_PATCH, ""), src)

    def test_patch_fits_the_real_hook(self):
        hook = Path(__file__).resolve().parent.parent / "xray" / "hook.c"
        self.assertEqual(spill.patch_hook(hook.read_text()).count('puts_("bw ");'), 1)

    def test_patch_refuses_a_changed_hook(self):
        with self.assertRaises(SystemExit):
            spill.patch_hook("int x;\n")

    def test_parse_blocks(self):
        w = lambda n: (bytes(0xc) + struct.pack("<I", n) + bytes(8)).hex()  # noqa: E731
        text = "\n".join([
            "F other", "P 0 16 32 14 0x500f 0 0", "B 0", "bw 0 1000 " + w(1), "Z other",
            "F f", "P 0 16 32 14 0x500f 0 0", "B 0 2", "bw 0 1000 " + w(1), "B 2 2 1", "bw 2 2000 " + w(8),
            "B 1", "bw 1 3000 " + w(1), "X f",
            "F f", "P 0 16 32 14 0x500f 1 0", "B 0", "bw 0 1000 " + w(64), "Z f", "B 9",
        ])
        got = spill.parse_blocks(text, "f")
        self.assertEqual([[b["idx"] for b in x] for x in got], [[0, 2, 1], [0]])
        self.assertEqual([[b["weight"] for b in x] for x in got], [[1, 8, 1], [64]])
        self.assertEqual(got[0][1]["succ"], [2, 1])

    def test_blocks_in_range(self):
        rngs = [(0x8, 0x20), (0x24, 0x40), None, (0x44, 0x50), None, (0x60, 0x70)]
        self.assertEqual(spill.blocks_in_range(rngs, 0x24, 0x50), [1, 2, 3])
        self.assertEqual(spill.blocks_in_range(rngs, 0x44, 0x44), [3])
        self.assertEqual(spill.blocks_in_range(rngs, 0x100, 0x200), [])
        # with the rows `weights` prints: a block without final code joins a hit neighbour of its row
        groups = [(1, 0), (8, 1), (8, 1), (8, 1), (8, 1), (1, 0)]
        self.assertEqual(spill.blocks_in_range(rngs, 0x24, 0x50, groups), [1, 2, 3, 4])
        self.assertEqual(spill.blocks_in_range(rngs, 0x44, 0x44, groups), [2, 3, 4])
        self.assertEqual(spill.blocks_in_range(rngs, 0x60, 0x70, groups), [5])
        self.assertEqual(spill.spans([1, 2, 3, 5, 8, 9]), "1-3 5 8-9")


if __name__ == "__main__":
    unittest.main()
