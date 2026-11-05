"""xray.py: the colorer simulation reproduces a dumped compile.

The dump is mwccarm 2.0/sp1p5's own coloring of
    int f(int p, int *q) { int i, s, t; s = 0; t = h();
        for (i = 0; i < p; i++) s += g(q[i]); return s + t; }
(build/research/vregs/t2.c), pcode lines left out.
"""
import sys
import types
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import xray  # noqa: E402

DUMP = """F f
P 0 16 32 14 0x0000500f 0 0 4:0 5:0 6:0 7:0 8:0 9:0 10:0 11:0
N 16 0x00000002 0 7 p: 17 21 12 3 2 1 0 14 13 20 22
N 17 0x00000002 0 7 q: 16 21 12 3 2 1 0 14 13 20 22
N 18 0x00000002 0 0 @18:
N 19 0x00000002 0 0 @17:
N 20 0x00000002 0 7 t: 12 3 2 1 0 14 21 17 16 13 22
N 21 0x00000042 0 7 s: 17 16 12 3 2 1 0 14 13 20 22
N 22 0x00000042 0 7 i: 12 3 2 1 14 0 21 20 17 16 13
N 23 0x00000002 0 0 -:
N 24 0x00000002 0 0 -:
N 25 0x00000002 0 0 -:
N 26 0x00000002 0 0 -:
N 27 0x00000002 0 0 -:
N 28 0x00000002 0 0 -:
N 29 0x00000002 0 0 -:
N 30 0x00000002 0 0 -:
N 31 0x00000002 0 0 -:
S 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16
C 16=8/0x00000002 17=7/0x00000002 18=0/0x00000002 19=0/0x00000002 20=6/0x00000002 21=5/0x00000042 22=4/0x00000042 23=0/0x00000002 24=0/0x00000002 25=0/0x00000002 26=0/0x00000002 27=0/0x00000002 28=0/0x00000002 29=0/0x00000002 30=0/0x00000002 31=0/0x00000002
R 1
"""


class SimulateTest(unittest.TestCase):
    def test_reproduces_compiler(self):
        passes, _ = xray.parse(DUMP)
        p = passes[-1]
        order, color = xray.simulate(p)
        self.assertEqual(order, p.push)
        self.assertEqual(color, {v: c for v, (c, f) in p.color.items()})
        # Locals are numbered in reverse declaration order (i, s, t
        # declared; t lowest) and the first declared is colored first.
        names = {n["name"]: v for v, n in p.nodes.items()}
        self.assertLess(names["t"], names["s"])
        self.assertLess(names["s"], names["i"])
        self.assertEqual(color[names["i"]], 4)

    def test_renumbering_whatif(self):
        p = xray.parse(DUMP)[0][-1]
        names = {n["name"]: v for v, n in p.nodes.items()}
        # Number t above i: t is colored first and takes r4.
        _, color = xray.simulate(p, {names["t"]: names["i"] + 0.5})
        self.assertEqual(color[names["t"]], 4)


class SchedulerPhaseTest(unittest.TestCase):
    def test_post_allocation_rank_does_not_explain_a_captured_pick(self):
        # Original sp1p5 func_020a652c: at cycle1 rank3 wins over rank1.
        # This real DAG's emitted order also changes if rank is enabled.
        captured = """D 0 3 5e761c
G 6c366ce8 3 3 0 0 3 0 1: 6c366da8/0
G 6c366c50 1 1 0 0 3 0 1: 6c366da8/0 6c366d50/0
G 6c366d50 1 1 0 0 3 1 1: 6c366da8/0
G 6c366da8 3 1 0 0 3 3 3:
K 1 0 6c366ce8/0/0/3/3/0 6c366d50/0/0/3/1/0 -> 6c366ce8
O 6c366c50 6c366ce8 6c366d50 6c366da8
Z f
"""
        block = xray.parse(captured)[1][0].blocks[0]
        dag = block["dag"]
        args = (list(dag), {p: n["succ"] for p, n in dag.items()},
                {p: n["latency"] for p, n in dag.items()},
                {p: n["cycles"] for p, n in dag.items()})
        self.assertEqual(xray.list_schedule(*args), block["order"])
        self.assertEqual(xray.list_schedule(*args, rank={p: n["rank"] for p, n in dag.items()}),
                         [0x6c366c50, 0x6c366d50, 0x6c366ce8, 0x6c366da8])
        decision = block["decisions"][0]
        chosen, other = decision["cands"]
        reason = xray.why(decision, chosen, other, coloring=bool(block["coloring"]))
        self.assertIn("program order", reason)
        self.assertNotIn("rank", reason)

    def test_split_record_marks_the_cut_block(self):
        # Code generation cut block 6c3798c0 at 101 pcodes (func_0204f6c0 at
        # -O4); the record comes before the function's schedules.
        dump = """L 6c3798c0 6c37bbc8 101
D 1 3 5e7650
Y 6c3798c0
O 6c366c50
D 1 3 5e7650
Y 6c3770a0
O 6c366d50
Z f
"""
        final = xray.parse(dump)[1][0]
        self.assertEqual(final.splits, [(0x6c3798c0, 0x6c37bbc8, 101)])
        cut, other = final.blocks
        self.assertEqual(xray.split_count(final, cut), 101)
        self.assertIsNone(xray.split_count(final, other))
        row = {"addr": 0x10, "now": 1, "after": False, "other": None, "split": 101}
        self.assertIn("once it held 101 pcodes", xray.resched_line([row]))

    def test_union_record_names_a_counter_merged_into_a_temp(self):
        # Copy coalescing merged n (v203) into @295 (v121) and one temp into
        # another (func_020d1020 at -O4); only the named one is reported.
        final = xray.parse("U 203 121\nU 115 114\nZ f\n")[1][0]
        self.assertEqual(final.unions, [(203, 121), (115, 114)])
        p = types.SimpleNamespace(nodes={203: {"name": "n"}, 121: {"name": "@295"},
                                         115: {"name": "@307"}, 114: {"name": "@309"}})
        self.assertEqual(xray.absorbed(p, final), [(203, 121)])

    def test_lowering_record_gives_the_statement_offset_and_counts(self):
        # A statement lowered through 0x500361 at byte offset 0x9a8 of its
        # file, the block's count going 0 -> 5 (func_02035660's dump).
        final = xray.parse("Q 0x00500361 0 0x6c9350a8 88c1306ca8090000 0x6c93b588 0 0x6c93b588 5\n"
                           "Q 0x0050039e 0 0x6c906508 88c1306ca8090000 0x6c93b588 5 0x6c93b890 0\n"
                           "Z f\n")[1][0]
        self.assertEqual([(q["site"], q["offset"], q["oldn"], q["newn"]) for q in final.lowers],
                         [(0x500361, 0x9a8, 0, 5), (0x50039e, 0x9a8, 5, 0)])
        self.assertEqual(final.lowers[1]["new"], 0x6c93b890)

    def test_spill_count_record_adds_l_d_c_to_its_node(self):
        # func_02072ffc's t26 (v54): cost 3 = 2*1 + 1 - 0.
        p = xray.parse("F f\nP 0 16 32 14 0x0000500f 0 0 4:0\n"
                       "N 54 0x00000002 3 20 t26: 16\nH 54 1 1 0\nS 54\nC 54=10/0\nR 1\n")[0][0]
        n = p.nodes[54]
        self.assertEqual((n["L"], n["D"], n["C"]), (1, 1, 0))
        self.assertEqual(n["cost"], 2 * n["L"] + n["D"] - n["C"])

    def test_whatif_tags_follow_the_numbering_classes(self):
        # params < @N < named locals < temps (pikmin lane 85)
        self.assertEqual(xray._pair_tag("P", "T", False), "no spelling")
        self.assertEqual(xray._pair_tag("L", "L", False), "register-only")
        self.assertEqual(xray._pair_tag("L", "K", False), "needs a pragma")
        self.assertEqual(xray._pair_tag("L", "K", True), "statement move")
        self.assertEqual(xray._pair_tag("T", "T", False), "statement move")
        self.assertEqual(xray._worst(["register-only", "needs a pragma"]), "needs a pragma")

    def test_pre_allocation_rank_still_breaks_the_tie(self):
        decision = {"cycle": 1, "pressure": 0}
        chosen = {"latest": 0, "uncovers": 0, "height": 3, "rank": 1, "press": 0}
        other = dict(chosen, rank=3)
        self.assertIn("rank (1 (no register write) < 3 (load))", xray.why(decision, chosen, other, coloring=True))

    def test_propagation_pragma_before_the_definition(self):
        import tempfile
        from pathlib import Path
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "f.c"
            p.write_text("#pragma opt_propagation off\nvoid f(void)\n{\n}\n")
            self.assertTrue(xray.propagation_off(p, "f"))
            p.write_text("#pragma opt_propagation off\n#pragma opt_propagation reset\nvoid f(void)\n{\n}\n")
            self.assertFalse(xray.propagation_off(p, "f"))
            p.write_text("void f(void)\n{\n}\n#pragma opt_propagation off\n")
            self.assertFalse(xray.propagation_off(p, "f"))


    def test_post_allocation_tie_traced_to_the_first_schedule(self):
        import contextlib
        import io
        import types
        # Before allocation a (via removed copy c) has height 2 and its
        # deadline is due; after allocation a and b tie.
        cand = lambda ptr, latest, unc, height, rank: {"ptr": ptr, "latest": latest, "uncovers": unc,
                                                       "height": height, "rank": rank, "press": 0}
        pre = {"coloring": 1, "order": [1, 3, 2],
               "dag": {1: {"height": 2, "succ": [(3, 1)]}, 3: {"height": 1, "succ": []},
                       2: {"height": 1, "succ": []}},
               "decisions": [{"cycle": 0, "pressure": 0, "chosen": 1,
                              "cands": [cand(1, 0, 1, 2, 2), cand(2, 1, 0, 1, 4)]}]}
        post = {"coloring": 0, "order": [1, 2], "dag": {}, "decisions": []}
        final = types.SimpleNamespace(blocks=[pre, post])
        name = lambda p: {1: "and", 2: "mov"}.get(p, f"pcode {p:#x} (removed before the final code)")
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            xray.first_pass_order(final, post, 1, 2, name)
        text = out.getvalue()
        self.assertIn("first schedule's (before allocation), cycle 0", text)
        self.assertIn("deadline is due", text)
        self.assertIn("1 of that block's instructions were removed", text)
        # In different blocks of the first schedule: the blocks' order.
        final2 = types.SimpleNamespace(blocks=[dict(pre, order=[1, 3]), dict(pre, order=[2]), post])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            xray.first_pass_order(final2, post, 1, 2, name)
        self.assertIn("different blocks", out.getvalue())

    def test_brief_summary_carries_the_first_schedule_reason(self):
        report = ("f: 2 block schedule(s)\n1 pair(s) of scheduled instructions in the opposite order\n\n"
                  "ours puts   0x8 and r2, r1, #1\nbefore      0xc mov sl, #0\nROM has ...\n"
                  "after register allocation, cycle 1: both ready; took the first because all active keys "
                  "equal; it comes first in current program order\n  keys latest/uncovers/height: 1/1/4 vs 1/1/4\n"
                  "  that program order is the first schedule's (before allocation), cycle 0: both ready; "
                  "took the first because its deadline is due (latest 0 <= cycle 0 < 1)\n")
        saved = xray.sched_report, xray.compiler_for_func
        xray.sched_report = lambda func, src, blocks=None: print(report, end="")
        xray.compiler_for_func = lambda func: "2.0/sp1p5"
        try:
            line = xray.sched_summary("f")
        finally:
            xray.sched_report, xray.compiler_for_func = saved
        self.assertIn("set by the first schedule: both ready; took the first because its deadline is due", line)

    def test_resched_row_compares_the_other_schedule(self):
        import types
        # Ours scheduled only before allocation: the simulated
        # after-allocation order is compared.
        pre = {"coloring": 1, "order": [1, 2], "dag": {}, "decisions": []}
        rom_pos = {1: 1, 2: 0}
        inv = lambda seq: sum(1 for i in range(len(seq)) for j in range(i + 1, len(seq))
                              if rom_pos[seq[j]] < rom_pos[seq[i]])
        saved = xray.after_allocation
        xray.after_allocation = lambda b, args: [2, 1]
        try:
            row = xray.resched_row(types.SimpleNamespace(blocks=[pre]), pre, [1, 2], 0x10, inv, {1: [], 2: []})
        finally:
            xray.after_allocation = saved
        self.assertEqual(row, {"addr": 0x10, "now": 1, "after": False, "other": 0})
        self.assertIn("an after-allocation reschedule gives the ROM's order", xray.resched_line([row]))
        # Ours scheduled again: its first schedule's order is compared, and
        # what changed in between is counted (3 deleted, 4 a spill load).
        first = {"coloring": 1, "order": [2, 3, 1], "dag": {}, "decisions": []}
        post = {"coloring": 0, "order": [1, 4, 2], "dag": {}, "decisions": []}
        rom_pos.update({4: 2})
        text = {1: "add r0, r0, #1", 2: "mov r1, #0", 4: "ldr r2, [sp, #8]"}
        row = xray.resched_row(types.SimpleNamespace(blocks=[first, post]), post, [1, 4, 2], 0x20, inv,
                               {1: [], 2: [], 4: []}, lambda p: text.get(p, ""))
        self.assertEqual((row["after"], row["now"], row["other"], row["spills"], row["added"], row["removed"]),
                         (True, 2, 0, 1, 0, 1))
        line = xray.resched_line([row])
        self.assertIn("0x20 ours rescheduled after allocation; after the first schedule 1 spill", line)
        self.assertIn("the ROM's order is our first schedule's", line)
        self.assertEqual(xray.resched_line([]), "")


class WhatifCliTests(unittest.TestCase):
    def test_vregs_by_number_or_unique_name(self):
        import types
        p = types.SimpleNamespace(nodes={16: {"name": "p"}, 17: {"name": "i"}, 18: {"name": "i"}})
        self.assertEqual(xray.resolve_vreg(p, "p"), 16)
        self.assertEqual(xray.resolve_vreg(p, "v18"), 18)
        with self.assertRaises(SystemExit):
            xray.resolve_vreg(p, "i")          # two vregs: name it as vN

class UnlistedFunctionTests(unittest.TestCase):
    def test_a_function_outside_symbols_needs_its_source(self):
        with self.assertRaises(SystemExit) as e:
            xray.run("not_in_symbols_txt", None)
        self.assertIn("give its source file", str(e.exception))

if __name__ == "__main__":
    unittest.main()
