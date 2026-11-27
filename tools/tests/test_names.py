"""namegraph.py and names.py on a small synthetic config."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import namegraph  # noqa: E402
import names  # noqa: E402

MAIN = """\
Task_Create kind:function(arm,size=0x20) addr:0x02030100
Task_Destroy kind:function(arm,size=0x20) addr:0x02030120
func_02030140 kind:function(arm,size=0x20) addr:0x02030140
Task_Run kind:function(arm,size=0x20) addr:0x02030160
Task_Sleep kind:function(arm,size=0x20) addr:0x02030180
_inner kind:label(arm) addr:0x02030168
func_020301a0 kind:function(arm,size=0x10) addr:0x020301a0
data_02031000 kind:data(any) addr:0x02031000
gTaskList kind:bss addr:0x02031010
"""
OV1 = "func_ov001_02032000 kind:function(arm,size=0x10) addr:0x02032000\n"
OV2 = "Shop_Open kind:function(arm,size=0x10) addr:0x02032000\n"
MAIN_RELOCS = """\
from:0x02030104 kind:arm_call to:0x02030140 module:main
from:0x02030144 kind:arm_call to:0x02030120 module:main
from:0x0203015c kind:load to:0x02031014 module:main
from:0x02030148 kind:arm_call to:0x02032000 module:overlays(1,2)
from:0x02031000 kind:load to:0x02030100 module:main
from:0x02031004 kind:load to:0x02030140 module:main
from:0x02031008 kind:load to:0x02030160 module:main
from:0x0203016c kind:arm_call to:0x02030180 module:main
from:0x020301b4 kind:load to:0x02031014 module:main
"""


def graph():
    return namegraph.Graph(
        {"main": namegraph.parse_symbols(MAIN, "main"),
         "ov001": namegraph.parse_symbols(OV1, "ov001"),
         "ov002": namegraph.parse_symbols(OV2, "ov002")},
        {"main": namegraph.parse_relocs(MAIN_RELOCS)})


class GraphTest(unittest.TestCase):
    def setUp(self):
        self.g = graph()
        self.f = self.g.by_name["func_02030140"]

    def test_anonymous_names(self):
        self.assertTrue(namegraph.is_anon("func_ov011_02143b4c"))
        self.assertTrue(namegraph.is_anon("data_027e0000"))
        self.assertFalse(namegraph.is_anon("func_table"))
        self.assertFalse(namegraph.is_anon("Task_Create"))

    def test_calls_resolve_to_containing_functions(self):
        self.assertEqual([s.name for s in self.g.callers(self.f)], ["Task_Create"])
        self.assertIn("Task_Destroy", [s.name for s in self.g.callees(self.f)])

    def test_pool_word_after_the_body_belongs_to_the_function(self):
        # 0x020301b4 is past func_020301a0's size but before the next symbol.
        small = self.g.by_name["func_020301a0"]
        self.assertEqual([s.name for s in self.g.loads(small)], ["gTaskList"])
        self.assertEqual(self.g.out[small][0].offset, 4)

    def test_ambiguous_overlay_target_gives_an_edge_per_overlay(self):
        dsts = {e.dst.name: e.ambiguous for e in self.g.out[self.f] if e.dst.module != "main"}
        self.assertEqual(dsts, {"func_ov001_02032000": True, "Shop_Open": True})

    def test_label_does_not_split_its_function(self):
        self.assertEqual([s.name for s in self.g.callers(self.g.by_name["Task_Sleep"])], ["Task_Run"])
        self.assertIn("_inner", self.g.by_name)

    def test_zero_size_data_alias_preserves_explicit_table_and_reference_ownership(self):
        dtcm = """\
gIrqHandlers kind:data(word[22]) addr:0x027e0000
gDtcmConfigLiteral kind:data(byte[0]) addr:0x027e0021
gAfterIrqHandlers kind:data(word) addr:0x027e0058
"""
        graph = namegraph.Graph(
            {"main": namegraph.parse_symbols(MAIN, "main"),
             "dtcm": namegraph.parse_symbols(dtcm, "dtcm")},
            {"main": namegraph.parse_relocs("""\
from:0x02030104 kind:load to:0x027e0021 module:dtcm
from:0x02030108 kind:load to:0x027e0024 module:dtcm
"""),
             "dtcm": namegraph.parse_relocs("""\
from:0x027e0020 kind:load to:0x02030100 module:main
from:0x027e0024 kind:load to:0x02030120 module:main
""")})
        table = graph.by_name["gIrqHandlers"]
        alias = graph.by_name["gDtcmConfigLiteral"]
        self.assertEqual((table.size, alias.size), (0x58, 0))
        self.assertEqual(graph.by_name["gAfterIrqHandlers"].size, 4)
        self.assertIs(graph.containing("dtcm", 0x027e0021), table)
        self.assertIs(graph.containing("dtcm", 0x027e0057), table)
        self.assertIs(graph.containing("dtcm", 0x027e0058), graph.by_name["gAfterIrqHandlers"])
        self.assertEqual([edge.at for edge in graph.out[table]], [0x027e0020, 0x027e0024])
        self.assertEqual(graph.out[alias], [])
        edges = graph.out[graph.by_name["Task_Create"]]
        self.assertEqual([(edge.dst, edge.offset) for edge in edges], [(alias, 0), (table, 0x24)])

    def test_data_extends_to_the_next_symbol(self):
        self.assertEqual(self.g.by_name["data_02031000"].size, 0x10)
        self.assertEqual(self.g.unresolved, [])


class NamesTest(unittest.TestCase):
    def setUp(self):
        self.ev = names.Evidence(graph())
        self.g = self.ev.g
        self.f = self.g.by_name["func_02030140"]

    def test_readiness_counts_named_references(self):
        # Task_Create, data_02031000 in; Task_Destroy, gTaskList, two overlay targets out.
        self.assertEqual(self.ev.readiness(self.f), (4, 6))

    def test_table_membership(self):
        (table, index, entries), = self.ev.tables(self.f)
        self.assertEqual((table.name, index), ("data_02031000", 1))
        self.assertEqual([s.name for s in entries], ["Task_Create", "func_02030140", "Task_Run"])

    def test_prefix_vote(self):
        self.assertTrue(self.ev.prefix_hint(self.f).startswith("Task "))
        self.assertEqual(self.ev.prefix_hint(self.g.by_name["gTaskList"]), "")

    def test_brief_names_the_evidence(self):
        text = names.brief(self.ev, self.f, lines=0)
        for want in ("called by (1, 1 named)", "Task_Destroy", "table data_02031000: entry 1 of 3",
                     "address neighbours"):
            self.assertIn(want, text)

    def test_packs_keep_data_with_its_first_user(self):
        anon = [s for s in self.g.syms if s.anon]
        packs = names.make_packs(self.ev, anon, 1)
        by_first = {p[0].name: [s.name for s in p] for p in packs}
        self.assertEqual(by_first["func_02030140"], ["func_02030140"])
        self.assertEqual(sum(len(p) for p in packs), len(anon))
        # data_02031000 is used by no anonymous function: a pack of its own.
        self.assertIn(["data_02031000"], by_first.values())

    def test_lint_flags_convention_breaks(self):
        rows = [("func", "func_02030140", "TaskCreate"), ("func", "func_020301a0", "Task_Func020301a0"),
                ("data", "data_02031000", "taskTable"), ("func", "func_ov001_02032000", "Zeta_Open"),
                ("func", "missing", "Task_X"), ("data", "func_02030140", "gThing")]
        errors, warnings = names.lint_rows(self.ev, rows)
        text = "\n".join(errors)
        self.assertIn("address in a name", text)
        self.assertIn("OLD is not a symbol", text)
        self.assertIn("row says data", text)
        text = "\n".join(warnings)
        self.assertIn("only by case or underscores", text)
        self.assertIn("gCamelCase", text)
        self.assertIn("new module prefix Zeta_", text)

    def test_lint_accepts_conventional_names(self):
        rows = [("func", "func_02030140", "Task_Resume"), ("data", "data_02031000", "gTaskHandlers")]
        self.assertEqual(names.lint_rows(self.ev, rows), ([], []))

    def test_lint_accepts_callable_assembly_label_name(self):
        rows = [("data", "_inner", "Task_RestoreContext")]
        self.assertEqual(names.lint_rows(self.ev, rows), ([], []))

    def test_weak_binding_shapes(self):
        import tempfile
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "f.c"
            p.write_text('#include "types.h"\n/* zz */ u32 Task_Run(u32 a, u32 count)'
                         '{ s32 i; u32 iVar2; u32 sp18; return a + count + i + iVar2 + sp18; }\n')
            self.assertEqual(names.weak_bindings(p, {"Task_Run"}), ["a", "iVar2", "sp18"])

    def test_read_rows_takes_both_table_shapes(self):
        import tempfile
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "t.tsv"
            p.write_text("func\tfunc_a\tA_B\tkeep\tr\nfunc\tfunc_b\t\tdrop\tr\n"
                         "data\tdata_c\tgC\thigh\te\nfunc_d D_E # note\n")
            self.assertEqual(names.read_rows(p), [("func", "func_a", "A_B"), ("data", "data_c", "gC"),
                                                  ("", "func_d", "D_E")])


if __name__ == "__main__":
    unittest.main()
