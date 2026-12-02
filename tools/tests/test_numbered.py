"""numbered.py on synthetic names and tables."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import numbered  # noqa: E402

SYMBOLS = """\
Item_IsTypeTwentyFour kind:function(arm,size=0x20) addr:0x02000100
Effect_RunKind3Tables kind:function(arm,size=0x20) addr:0x02000120
gListFirstEntry kind:data(any) addr:0x02100000
Vec3_Normalize kind:function(arm,size=0x20) addr:0x02000140
func_02000160 kind:function(arm,size=0x20) addr:0x02000160
"""


class Classify(unittest.TestCase):
    def test_classes(self):
        self.assertEqual(numbered.classify("ItemData_IsTypeTwentyFour"),
                         ("cardinal", "spells Type Twenty; Twenty Four"))
        self.assertEqual(numbered.classify("EfxNodeResource_RelocateKind3Tables"),
                         ("code", "code 3"))
        self.assertEqual(numbered.classify("gScriptBuiltinAbilityRecordFlag10QueryArgumentFormat"),
                         ("code", "code 10"))
        self.assertEqual(numbered.classify("Battle_FindFirstOccupiedUnitSlot"),
                         ("ordinal", "spells Find First"))
        # A cardinal outranks an ordinal or a code in the same name.
        self.assertEqual(numbered.classify("Unit_RecordFirstTwo")[0], "cardinal")

    def test_not_numbered(self):
        for name in ("Vec3_Normalize", "Scene3D_SetupProjection", "func_02000160",
                     "data_0211c000", "Unit_GetTypeData", "Ability_IsKindOf",
                     "Unit_HasTypeAnd"):
            self.assertIsNone(numbered.classify(name), name)
        # Hex code needs upper-case digits not followed by a lower-case letter.
        self.assertIsNone(numbered.classify("Unit_IsTypeAbc"))


class Check(unittest.TestCase):
    def rows(self, *extra):
        head = "\t".join(numbered.COLUMNS)
        return numbered.read_table("# comment\n" + head + "\n" + "\n".join(extra) + "\n")

    def test_covered_table(self):
        current = numbered.scan([("main", SYMBOLS)])
        renames = {"Old_IsKindTwo": "Mid_IsKindTwo", "Mid_IsKindTwo": "Effect_RunKind3Tables"}
        rows = self.rows(
            "Item_IsTypeTwentyFour\t0x02000100\tmain\tfunction\tcardinal\tw\tleft: no proof\t\te",
            "Old_IsKindTwo\t0x02000180\tmain\tfunction\tcardinal\tw\trenamed\tMid_IsKindTwo\te",
            "gListFirstEntry\t0x02100000\tmain\tdata\tordinal\tw\tleft: a position\t\te")
        problems, totals = numbered.check(rows, current, renames)
        self.assertEqual(problems, [])
        self.assertEqual(totals[("cardinal", "left")], 1)
        self.assertEqual(totals[("cardinal", "renamed")], 1)

    def test_problems(self):
        current = numbered.scan([("main", SYMBOLS)])
        rows = self.rows(
            "Item_IsTypeTwentyFour\t0x02000100\tmain\tfunction\tcardinal\tw\tleft\t\te",
            "Gone_IsKindTwo\t0x02000180\tmain\tfunction\tcardinal\tw\trenamed\tNew_Name\te")
        problems, _ = numbered.check(rows, current, {})
        text = "\n".join(problems)
        self.assertIn("Item_IsTypeTwentyFour: a left row needs a reason", text)
        self.assertIn("Gone_IsKindTwo: new_name New_Name is not its current name", text)
        self.assertIn("Effect_RunKind3Tables: numbered symbol without a row", text)
        self.assertIn("gListFirstEntry: numbered symbol without a row", text)

    def test_renames_chain_and_cycle(self):
        self.assertEqual(numbered.current_name("a", {"a": "b", "b": "c"}), "c")
        self.assertIn(numbered.current_name("a", {"a": "b", "b": "a"}), ("a", "b"))


if __name__ == "__main__":
    unittest.main()
