import hashlib
import unittest
from unittest.mock import patch

from tools import search


class Clock:
    def __init__(self):
        self.value = 0.0

    def now(self):
        return self.value


class CompilerPool:
    """Replace external compiler workers with deterministic scored results."""

    def __init__(self, clock, seconds_per_variant=0.0):
        self.clock = clock
        self.seconds_per_variant = seconds_per_variant

    def imap_unordered(self, worker, texts):
        for text in reversed(texts):
            self.clock.value += self.seconds_per_variant
            key = hashlib.sha1(text.encode()).hexdigest()[:16]
            score = int(text)
            yield key, score, 4 if score == 2 else 0


def evaluator(clock, deadline, seconds_per_variant=0.0):
    ev = search.Evaluator.__new__(search.Evaluator)
    ev.cache = {}
    ev.history = False
    ev.stored = set()
    ev.reused = set()
    ev.deadline = deadline
    ev.jobs = 2
    ev.count = 0
    ev.pool = CompilerPool(clock, seconds_per_variant)
    return ev


class EvaluatorDeadlineTests(unittest.TestCase):
    def test_stops_scheduling_variants_after_deadline(self):
        clock = Clock()
        ev = evaluator(clock, deadline=0.5, seconds_per_variant=0.2)
        texts = [str(i) for i in range(1, 17)]
        with patch.object(search.time, "monotonic", clock.now):
            costs = ev.many(texts)

        # In-flight work may finish, but the remaining search must stay pending.
        self.assertTrue(any(cost < 10 ** 9 for cost in costs))
        self.assertTrue(any(cost == 10 ** 9 for cost in costs))
        self.assertEqual(len(costs), 16)
        self.assertLessEqual(ev.count, 4)  # At most two worker waves in flight.

    def test_preserves_input_order_deduplication_and_cached_expired_results(self):
        clock = Clock()
        ev = evaluator(clock, deadline=1.0)
        with patch.object(search.time, "monotonic", clock.now):
            self.assertEqual(ev.many(["3", "1", "2", "3"]), [3, 1, 4, 3])
            self.assertEqual(ev.count, 3)
            clock.value = 2.0
            self.assertEqual(ev.many(["2", "3", "9"]), [4, 3, 10 ** 9])
            self.assertEqual(ev.count, 3)


if __name__ == "__main__":
    unittest.main()


class BestRawTests(unittest.TestCase):
    def test_lowest_raw_score_is_kept_even_when_its_cost_is_higher(self):
        clock = Clock()
        ev = evaluator(clock, deadline=10.0)
        ev.best_raw = (10 ** 9, 0, None)
        with patch.object(search.time, "monotonic", clock.now):
            costs = ev.many(["3", "2"])
        # "2" has size difference 4 (cost 2 + 2), "3" has none (cost 3).
        self.assertEqual(costs, [3, 4])
        self.assertEqual(ev.best_raw, (2, 4, "2"))


class MoveSafetyTests(unittest.TestCase):
    SRC = """void f(s32 *q, s32 c) {
    s32 x, y, z;
    s32 *p;
    x = 0;
    p = &x;
    if (c)
        y = 1;
    z = 2;
    *p = 5;
    y = x;
    g(x +
      y, z);
    q[0] = y;
}
"""

    def moved(self):
        s = search.Search.__new__(search.Search)
        s.func, s.asr = "f", False
        return {d.split(":")[0] for _, d in s.moves(self.SRC)}

    def test_braceless_body_and_continuations_stay(self):
        moved = self.moved()
        for d in ("move line 7 to 8", "move line 8 to 7", "move line 9 to 7",
                  "move line 11 to 10", "move line 12 to 13", "move line 13 to 12"):
            self.assertNotIn(d, moved)
        self.assertIn("move line 8 to 9", moved)

    def test_address_taken_local_is_memory(self):
        moved = self.moved()
        self.assertNotIn("move line 9 to 10", moved)
        self.assertNotIn("move line 10 to 9", moved)


class ExternReachTests(unittest.TestCase):
    def reach(self, expr, types):
        text = ("extern s16 T[];\n#define P T\nvoid f(s32 a, u8 b) {\n    s32 idx, nest;\n"
                "    idx = (u16)a >> 4;\n    nest = a;\n    if (b) {\n        nest = (u8)a;\n    }\n"
                f"    g({expr});\n}}\n")
        s = search.Search.__new__(search.Search)
        s.func = "f"
        return s._extern_reach(text.split("\n"), search.Source(text, "f"), "T", 2, types=types)

    def test_floor_counts_constants_only(self):
        self.assertEqual(self.reach("T[3]", False), 4)
        self.assertEqual(self.reach("P[0x66 / 2]", False), 52)
        self.assertEqual(self.reach("((u32 *)T)[5]", False), 12)
        self.assertEqual(self.reach("*(T + 100)", False), 101)
        self.assertEqual(self.reach("T[idx * 2 + 1]", False), 0)
        self.assertEqual(self.reach("T[a & 0x1fff]", False), 0)

    def test_floor_counts_struct_views_through_the_compiler(self):
        text = ('#include "types.h"\ntypedef struct { s32 a[4]; u8 pad[0x10]; u8 f; u32 b0 : 1; } V;\n'
                "extern u32 T[];\n#define VT ((V *)T)\n#define E3 ((u8 *)T[3])\n"
                "void f(s32 i) {\n    g(((V *)T)->a[i], VT->f);\n}\n")
        s = search.Search.__new__(search.Search)
        s.func = "f"
        reach = s._extern_reach(text.split("\n"), search.Source(text, "f"), "T", 4)
        self.assertEqual(reach, 9)  # f ends at byte 0x21: 9 words
        text = text.replace("VT->f", "VT->b0")
        reach = s._extern_reach(text.split("\n"), search.Source(text, "f"), "T", 4)
        self.assertEqual(reach, 10)  # a bitfield: sizeof(V), 0x28 bytes (u32 unit at 0x24)
        text = text.replace("VT->b0", "E3[0]").replace("((V *)T)->a[i]", "0")
        reach = s._extern_reach(text.split("\n"), search.Source(text, "f"), "T", 4)
        self.assertEqual(reach, 4)  # T[3] inside a macro the body uses

    def test_constant_accesses_are_listed_with_byte_offset_and_width(self):
        text = ("extern s16 T[];\nvoid f(s32 a) {\n    g(T[3], ((u32 *)T)[5], T[a & 7], *(T + 100));\n}\n")
        s = search.Search.__new__(search.Search)
        s.func = "f"
        acc = []
        s._extern_reach(text.split("\n"), search.Source(text, "f"), "T", 2, accesses=acc)
        self.assertEqual(sorted(acc), [(6, 2), (20, 4)])  # T + 100 is an address, not an access

    def test_flag_uses_masks_casts_types_and_dominating_assignments(self):
        self.assertEqual(self.reach("T[idx * 2 + 1]", True), 8192)
        self.assertEqual(self.reach("T[a & 0x1fff]", True), 8192)
        self.assertEqual(self.reach("T[b]", True), 256)
        self.assertEqual(self.reach("T[nest]", True), 0)
        self.assertEqual(self.reach("T[a]", True), 0)


class CommuteVolatileTests(unittest.TestCase):
    def test_volatile_reads_keep_their_order(self):
        text = ("typedef struct { vu16 r; u16 q; } Regs;\ntypedef struct { s32 v[4]; } Row;\nextern Regs *R;\n"
                "void f(s32 a, Row *m, vu32 *hw) {\n    s32 i, j, x;\n    x = m[j].v[i] + m[i].v[j];\n"
                "    x = R->q + m[0].v[1];\n    x = hw[0] + a;\n    x = hw[0] + m[1].v[0];\n    x = a + i;\n"
                "    *(vu32 *)0x4000470 = x;\n}\n")
        s = search.Search.__new__(search.Search)
        s.func, s.asr = "f", False
        got = {d.split(":")[0] for _, d in s._commutes(text.split("\n"), search.Source(text, "f"))}
        self.assertEqual(got, {"commute line 6", "commute line 8", "commute line 10"})


class ConstExternTests(unittest.TestCase):
    def setUp(self):
        # The fixtures' symbols are not in symbols.txt; treat them as .rodata.
        p = patch.object(search, "data_section", lambda name: ".rodata")
        p.start()
        self.addCleanup(p.stop)

    def test_arrays_that_decay_into_writable_arguments_stay_writable(self):
        text = ("extern u8 A[];\nextern u8 B[];\nextern u8 C[];\nextern u8 D[];\nextern u8 E[];\n"
                "extern void memset(void *, int, int);\nextern void rd(const u8 *p, int n);\nextern void unk();\n"
                "void f(s32 i) {\n    memset(A, 0, 4);\n    rd(B + 4, 2);\n    g(C[i]);\n"
                "    unk((u8 *)D);\n    rd((const u8 *)E, 1);\n}\n")
        s = search.Search.__new__(search.Search)
        s.func = "f"
        got = [d for _, d in s._const_externs(text.split("\n"), search.Source(text, "f"))]
        self.assertEqual([d.split(": ")[1] for d in got if d.startswith("const on line")],
                         ["extern u8 B[];", "extern u8 C[];", "extern u8 E[];"])

    def test_dereferenced_reads_scalars_and_pointer_copies(self):
        text = ("extern s16 F[];\nextern s16 G[];\nextern u8 *H;\nextern s32 N;\n"
                "void f(s32 k) {\n    s32 sn;\n    u8 *bp;\n    sn = *(s16 *)((u8 *)F + k * 2);\n"
                "    *(s16 *)((u8 *)G + k * 2) = sn;\n    bp = H;\n    if (N == 1) g(sn);\n}\n")
        s = search.Search.__new__(search.Search)
        s.func = "f"
        got = [d.split(": ")[1] for _, d in s._const_externs(text.split("\n"), search.Source(text, "f"))
               if d.startswith("const on line")]
        self.assertEqual(got, ["extern s16 F[];", "extern s32 N;"])


class DataSectionTests(unittest.TestCase):
    def test_section_of_real_symbols(self):
        self.assertEqual(search.data_section("data_02114774"), ".rodata")    # start of main's .rodata
        self.assertEqual(search.data_section("gAuction"), ".bss")  # written by func_ov004_02133e24
        # Resolve the empty printf storage by address so a naming pass can relabel it.
        empty_printf_storage = next(
            (symbol.name for symbol in search.load_symbols().values()
             if symbol.module == "main" and symbol.addr == 0x0211BD28 and symbol.kind == "data"),
            None,
        )
        self.assertIsNotNone(empty_printf_storage)
        self.assertEqual(search.data_section(empty_printf_storage), ".data")
        self.assertIsNone(search.data_section("no_such_symbol"))

    def test_data_written_by_another_function_is_not_const(self):
        s = search.Search.__new__(search.Search)
        self.assertTrue(s._written_elsewhere("gAuction", "func_ov004_0213aad0"))
