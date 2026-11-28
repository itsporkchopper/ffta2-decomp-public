"""Relative symbol assignments follow their input section in the LCF."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lcf_abs


class RelativeAliasTests(unittest.TestCase):
    def test_alias_follows_the_owner_section_and_regeneration_is_idempotent(self):
        original = "SECTIONS {\n    .arm9 : {\n        Table.o(.rodata)\n    } > ARM9\n}\n"
        aliases = {"gInterior": lcf_abs.LinkerAlias("gTable", 4, "Table.o", ".rodata")}
        result = lcf_abs.add_symbols(original, ["abs_00000001"], aliases)
        self.assertIn("        Table.o(.rodata)\n        gInterior = gTable + 0x4;", result)
        self.assertEqual(lcf_abs.add_symbols(result, ["abs_00000001"], aliases), result)
        self.assertNotIn("gInterior", lcf_abs.add_symbols(result, ["abs_00000001"], {}))

    def test_an_alias_needs_exactly_one_owner_selector(self):
        aliases = {"gInterior": lcf_abs.LinkerAlias("gTable", 4, "Table.o", ".rodata")}
        with self.assertRaisesRegex(ValueError, r"Table.o\(\.rodata\)"):
            lcf_abs.add_symbols("SECTIONS {\n}\n", [], aliases)
