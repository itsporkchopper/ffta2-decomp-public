"""namefacts.py and namesignal.py: source facts, units, roles, the
measured prefix prediction, and the names.py commands that use them."""
import os
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import namefacts  # noqa: E402
import namegraph  # noqa: E402
import names  # noqa: E402
import namesignal  # noqa: E402

MAIN = """\
Task_Create kind:function(arm,size=0x20) addr:0x02030100
func_02030120 kind:function(arm,size=0x20) addr:0x02030120
Task_Run kind:function(arm,size=0x20) addr:0x02030140
Task_Sleep kind:function(arm,size=0x20) addr:0x02030160
Shop_Open kind:function(arm,size=0x20) addr:0x02030180
Shop_Close kind:function(arm,size=0x20) addr:0x020301a0
func_020301c0 kind:function(arm,size=0x20) addr:0x020301c0
Shop_Draw kind:function(arm,size=0x20) addr:0x020301e0
func_02030200 kind:function(arm,size=0x20) addr:0x02030200
gTaskList kind:bss addr:0x02031000
data_02031010 kind:bss addr:0x02031010
gShared kind:bss addr:0x02031020
"""
RELOCS = """\
from:0x02030118 kind:load to:0x02031000 module:main
from:0x02030178 kind:load to:0x02031000 module:main
from:0x02030198 kind:load to:0x02031010 module:main
from:0x020301f8 kind:load to:0x02031010 module:main
from:0x0203011c kind:load to:0x02031020 module:main
from:0x020301fc kind:load to:0x02031020 module:main
from:0x02030184 kind:arm_call to:0x02030100 module:main
from:0x02030190 kind:load to:0x020301c0 module:main
from:0x02030194 kind:load to:0x020301a0 module:main
from:0x02030204 kind:arm_call to:0x02030180 module:main
"""
FACTS = {
    "Shop_Open": {"shape": "other", "detail": "", "reads": [], "writes": [],
                  "calls": [["Task_Create", ["addr:func_020301c0", "int:3"]],
                            ["Task_Create", ["addr:Shop_Close", "sym:gShared"]]],
                  "passed": [["func_020301c0", "arg:Task_Create:0"], ["Shop_Close", "arg:Task_Create:0"]]},
    "func_02030120": {"shape": "getter", "detail": "gTaskList.f4", "reads": ["gTaskList"], "writes": [],
                      "calls": [], "passed": []},
    "Task_Sleep": {"shape": "getter", "detail": "gTaskList.f8", "reads": ["gTaskList"], "writes": [],
                   "calls": [], "passed": []},
}


def signals():
    g = namegraph.Graph({"main": namegraph.parse_symbols(MAIN, "main")},
                        {"main": namegraph.parse_relocs(RELOCS)})
    ev = names.Evidence(g)
    ev._signals = namesignal.Signals(ev, FACTS)
    return ev, ev._signals


@mock.patch.object(namesignal, "MAX_SPAN", 3)
class SignalTest(unittest.TestCase):
    def setUp(self):
        self.ev, self.sg = signals()
        self.sym = self.ev.g.by_name

    def test_private_data_spans_become_units(self):
        spans = [(self.sg.funcs[lo].name, self.sg.funcs[hi].name, [d.name for d in data])
                 for lo, hi, data in self.sg.units()]
        self.assertEqual(spans, [("Task_Create", "Task_Sleep", ["gTaskList"]),
                                 ("Shop_Open", "Shop_Draw", ["data_02031010"])])
        members, _ = self.sg.unit(self.sym["func_02030120"])
        self.assertEqual(len(members), 4)
        self.assertIsNone(self.sg.unit(self.sym["func_02030200"]))   # gShared's users are too far apart

    def test_prefix_prediction_reports_its_held_out_record(self):
        r = self.sg.predict(self.sym["func_02030120"])
        self.assertEqual(r["prefix"], "Task")
        self.assertIn("unit 3/3", r["parts"])
        self.assertIn("adj1 2/2", r["parts"])
        named = self.sg.prefix_signals(self.sym["Task_Create"], lambda s: namesignal.prefix_of(s.name))
        self.assertEqual(dict(named["gdata"]), {"Task": 1})         # it loads gTaskList
        self.assertGreater(r["of"], 0)
        self.assertLessEqual(r["right"], r["of"])
        self.assertIn("% of existing names at this strength", self.sg.hint(self.sym["func_02030120"]))
        m = self.sg.model()
        self.assertEqual(sum(n for _, n in m["bins"].values()), m["voted"])

    def test_role_peers_and_the_passer_vote(self):
        (how, src, peers), = self.sg.roles(self.sym["func_020301c0"])
        self.assertEqual((how, src.name, [p.name for p in peers]), ("arg:Task_Create:0", "Shop_Open", ["Shop_Close"]))
        sig = self.sg.prefix_signals(self.sym["func_020301c0"], lambda s: namesignal.prefix_of(s.name))
        self.assertEqual(dict(sig["passer"]), {"Shop": 1})

    def test_flow_lists_what_callers_pass(self):
        flow = self.sg.flow(self.sym["Task_Create"])
        self.assertEqual(dict(flow[0]), {"addr:func_020301c0": 1, "addr:Shop_Close": 1})
        self.assertEqual(dict(flow[1]), {"int:3": 1, "sym:gShared": 1})

    def test_data_prefix_from_users(self):
        self.assertTrue(self.sg.data_hint(self.sym["data_02031010"]).startswith("Shop (2/2 named users"))

    def test_brief_carries_the_measured_lines(self):
        text = names.brief(self.ev, self.sym["func_02030120"], 0)
        self.assertIn("prefix (measured): Task (", text)
        self.assertIn("100% of the time): 4 functions Task_Create .. Task_Sleep", text)
        self.assertIn("shape: getter gTaskList.f4; the 1 named getter functions start with: Sleep 1", text)
        text = names.brief(self.ev, self.sym["func_020301c0"], 0)
        self.assertIn("address passed: argument 0 of Task_Create in Shop_Open; 1 other functions go there, "
                      "named (1): Shop_Close", text)

    def test_unit_packs_keep_a_unit_whole(self):
        anon = [s for s in self.ev.g.syms if s.anon and s.is_func]
        every = [s for s in self.ev.g.syms if s.is_func]
        self.assertEqual([[s.name for s in p] for p in names.make_packs(self.ev, anon, 2)],
                         [["func_02030120", "func_020301c0"], ["func_02030200"]])
        self.assertEqual([len(p) for p in names.make_packs(self.ev, every, 3)], [3, 3, 3])
        packs = names.make_packs(self.ev, every, 4, units=True)
        self.assertEqual([[s.name for s in p][0] for p in packs], ["Task_Create", "Shop_Open", "func_02030200"])
        packs = names.make_packs(self.ev, every, 7, units=True)
        self.assertEqual([len(p) for p in packs], [8, 1])          # a quarter over size to stay whole
        self.assertEqual(sorted(s.name for p in packs for s in p), sorted(s.name for s in every))

    def test_unit_packs_keep_oversized_units_whole(self):
        functions = [s for s in self.ev.g.syms if s.is_func]
        packs = names.make_packs(self.ev, functions, 2, units=True)
        self.assertEqual([[s.name for s in pack] for pack in packs], [
            ["Task_Create", "func_02030120", "Task_Run", "Task_Sleep"],
            ["Shop_Open", "Shop_Close", "func_020301c0", "Shop_Draw"],
            ["func_02030200"],
        ])

    def test_fresh_selection_skips_dropped_and_held_symbols(self):
        with tempfile.TemporaryDirectory() as directory:
            verdicts = Path(directory) / "verdicts.tsv"
            verdicts.write_text(
                "func\tfunc_02030120\t\thold\tField use remains uncertain.\n"
                "func\tfunc_020301c0\t\tdrop\tThe caller does not establish its role.\n"
            )
            with mock.patch.object(names, "NAMES_DIRS", [Path(directory)]):
                selected = names.select(self.ev, ["--kind", "func", "--fresh"])
        self.assertEqual([s.name for s in selected], ["func_02030200"])

    def test_body_and_unlock_orders(self):
        self.assertEqual(names.body_share(self.ev, self.sym["func_02030120"]), 1.0)
        self.assertEqual(names.unlock_count(self.ev, self.sym["Shop_Open"]), 3)


class LintTest(unittest.TestCase):
    def test_name_used_for_a_reference_that_reaches_two_overlays(self):
        main = "func_02030140 kind:function(arm,size=0x20) addr:0x02030140\n"
        g = namegraph.Graph(
            {"main": namegraph.parse_symbols(main, "main"),
             "ov001": namegraph.parse_symbols("func_ov001_02032000 kind:function(arm,size=0x10) addr:0x02032000\n",
                                              "ov001"),
             "ov002": namegraph.parse_symbols("Shop_Open kind:function(arm,size=0x10) addr:0x02032000\n", "ov002")},
            {"main": namegraph.parse_relocs("from:0x02030148 kind:arm_call to:0x02032000 module:overlays(1,2)\n")})
        ev = names.Evidence(g)
        ev._signals = namesignal.Signals(ev, {"func_02030140": {
            "shape": "other", "detail": "", "reads": [], "writes": [], "passed": [], "calls": [["Shop_Open", []]]}})
        errors, warnings = names.lint_rows(ev, [("func", "Shop_Open", "Shop_OpenMenu"),
                                                ("func", "func_ov001_02032000", "WM_StartScan")])
        self.assertEqual(errors, [])
        self.assertEqual(len(warnings), 1)                        # and no form warning for the SDK name
        self.assertIn("func_02030140's source uses this name, but its reference can also reach "
                      "func_ov001_02032000", warnings[0])


SOURCES = {
    "Get": "u32 Get(void) { return gState.f18; }",
    "Set": "void Set(u32 v) { gState.f18 = v; }",
    "Thunk": "u32 Thunk(u32 a, u32 b) { return Target(a, b); }",
    "Forward": "void Forward(u32 n) { Target(0, n); }",
    "Stub": "void Stub(void) { }",
    "CallGet": "u32 CallGet(void) { return Find()->b; }",
    "Other": "u32 Other(S *s, u32 v) { u32 t = Target(gState.f18, v); gCount++; Register(Get, 4); "
             "s->cb = Thunk; return t; }",
}
HEADER = """#include "types.h"
typedef struct { u32 a; u32 b; u32 (*cb)(u32, u32); } S;
extern struct { u8 pad[0x18]; u32 f18; } gState;
extern u32 gCount;
extern u32 Target(u32 a, u32 b);
extern S *Find(void);
extern void Register(u32 (*f)(void), u32 n);
extern u32 Get(void);
extern u32 Thunk(u32 a, u32 b);
"""


@unittest.skipUnless(os.path.exists(namefacts.CLANG), "needs clang")
class FactsTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        (self.root / "include").mkdir()
        (self.root / "src" / "main").mkdir(parents=True)
        (self.root / "include/types.h").write_text("typedef unsigned char u8;\ntypedef unsigned int u32;\n")
        for name, body in SOURCES.items():
            decls = "\n".join(ln for ln in HEADER.splitlines() if f" {name}(" not in ln)
            (self.root / "src/main" / (name + ".c")).write_text(decls + "\n" + body + "\n")

    def test_shapes(self):
        facts = namefacts.load(self.root)
        self.assertEqual({n: (f["shape"], f["detail"]) for n, f in facts.items()}, {
            "Get": ("getter", "gState.f18"), "Set": ("setter", "gState.f18 = v"),
            "Thunk": ("thunk", "Target(a, b)"), "Forward": ("forward", "Target(0, n)"),
            "Stub": ("stub", ""), "CallGet": ("callget", "Find()->b"), "Other": ("other", "")})

    def test_calls_addresses_and_globals(self):
        f = namefacts.load(self.root)["Other"]
        self.assertEqual(f["calls"], [["Target", ["field:gState.f18", "param:v"]], ["Register", ["addr:Get", "int:4"]]])
        self.assertEqual(f["passed"], [["Get", "arg:Register:0"], ["Thunk", "store:s->cb"]])
        self.assertEqual((f["reads"], f["writes"]), (["gState", "gCount"], ["gCount"]))
        self.assertEqual(f["params"], [["s", "S *"], ["v", "u32"]])

    def test_facts_keep_each_function_in_a_shared_source(self):
        path = self.root / "src/main/Grouped.c"
        path.write_text("static int Helper(void) { return 0; }\n"
                        "int First(void) { return Helper(); }\n"
                        "int Second(void) { return 2; }\n")
        facts = namefacts.load(self.root)
        self.assertIn("First", facts)
        self.assertEqual(facts["Second"]["shape"], "const")
        self.assertNotIn("Grouped", facts)
        self.assertNotIn("Helper", facts)

    def test_cache_reparses_only_changed_sources(self):
        namefacts.load(self.root)
        with mock.patch.object(namefacts, "extract", side_effect=AssertionError("parsed again")):
            self.assertEqual(len(namefacts.load(self.root)), len(SOURCES))
        (self.root / "src/main/Stub.c").write_text('#include "types.h"\nu32 Stub(void) { return 7; }\n')
        self.assertEqual(namefacts.load(self.root)["Stub"]["shape"], "const")


if __name__ == "__main__":
    unittest.main()
