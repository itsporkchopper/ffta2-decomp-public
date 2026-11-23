import sys
import unittest
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import renumber
import xray


def graph(edges, n, k=3, nreal=16, volmask=0b111, nonvol=(4, 5)):
    """A Pass-like object for xray.simulate: vregs nreal..nreal+n-1."""
    nodes = {nreal + i: dict(flags=0, cost=0, name="-", adj=[]) for i in range(n)}
    for a, b in edges:
        nodes[a]["adj"].append(b)
        nodes[b]["adj"].append(a)
    return SimpleNamespace(nodes=nodes, nreal=nreal, k=k, volmask=volmask, nonvol=list(nonvol), cls=0)


class Votes(unittest.TestCase):
    def test_only_unanimous_votes_count(self):
        want, split = renumber.wanted({20: Counter({1: 3}), 21: Counter({1: 1, 2: 1}), 22: Counter({4: 9, 5: 1})})
        self.assertEqual(want, {20: 1})
        self.assertEqual(sorted(split), [21, 22])

    def test_left_of(self):
        self.assertEqual(renumber.left_of({20: 1, 21: 2}, {20: 1, 21: 3, 22: 0}), [21, 22])


class Keys(unittest.TestCase):
    def test_key_slot_sits_between_neighbours(self):
        rest = [16, 17, 19]
        self.assertEqual(renumber.key_slot({}, rest, 0), 15)
        self.assertEqual(renumber.key_slot({}, rest, 1), 16.5)
        self.assertEqual(renumber.key_slot({}, rest, 3), 20)
        # a gap already holding a moved vreg: the next key is distinct
        number = {18: 16.5}
        rest = sorted([16, 17, 18], key=lambda x: renumber.eff(number, x))
        self.assertEqual(rest, [16, 18, 17])
        self.assertEqual(renumber.key_slot(number, rest, 1), 16.25)

    def test_apply_string_round_trips(self):
        r = renumber.Result([], False, [], {196: 201.5, 20: 16.25})
        self.assertEqual(r.apply(), "v196=201.5,v20=16.25")
        self.assertEqual({int(e.split("=")[0][1:]): float(e.split("=")[1]) for e in r.apply().split(",")}, r.number)


class Model(unittest.TestCase):
    def test_renumbering_swaps_two_overlapping_vregs(self):
        # 16 and 17 overlap; the higher number is coloured first and takes r0.
        p = graph([(16, 17)], 2)
        _, col, flag = renumber.sim(p)
        self.assertEqual((col[16], col[17], flag), (1, 0, False))
        _, col, flag = renumber.sim(p, {16: 17.5})
        self.assertEqual((col[16], col[17], flag), (0, 1, False))

    def test_check_reports_a_disagreement(self):
        p = graph([(16, 17)], 2)
        p.round, p.push = 0, [17, 16]
        p.color = {16: (1, 0), 17: (0, 0)}
        r = renumber.check_pass(p)
        self.assertTrue(r["exact"])
        self.assertIn("EXACT", renumber.check_line(0, p, r))
        p.color = {16: (0, 0), 17: (1, 0)}
        r = renumber.check_pass(p)
        self.assertFalse(r["exact"])
        self.assertEqual((r["n"], r["N"], r["first"]), (0, 2, 17))
        line = renumber.check_line(0, p, r)
        self.assertIn("NOT EXACT", line)
        self.assertIn("first disagreement (colouring order): v17", line)

    def test_vreg_without_register_is_flagged(self):
        p = graph([(16, 17), (16, 18), (17, 18)], 3, k=4, volmask=0b11, nonvol=())
        _, col, flag = renumber.sim(p)
        self.assertIn(-1, col.values())
        self.assertTrue(flag)
        self.assertFalse(xray.simulate.uncosted)


if __name__ == "__main__":
    unittest.main()
