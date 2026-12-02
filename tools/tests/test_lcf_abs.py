"""Relative symbol assignments follow their input section in the LCF."""
import io
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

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


class ByteDataGapTests(unittest.TestCase):
    LCF = (
        "SECTIONS {\n    .data : {\n"
        "        ALIGNALL(4);\n"
        "        _dsd_gap@main_41.o(.data)\n"
        "        Packed.o(.data)\n"
        "        _dsd_gap@main_42.o(.data)\n"
        "        Next.o(.data)\n"
        "        _dsd_gap@main_43.o(.data)\n"
        "    } > ARM9\n}\n"
    )
    DELINKS = (
        "    .data start:0x0211be00 end:0x0211c000 kind:data align:4\n\n"
        "src/main/Next.c:\n    complete\n"
        "    .data start:0x0211bf88 end:0x0211bf8c\n\n"
        "src/main/Packed.c:\n    complete\n"
        "    .data start:0x0211beec end:0x0211bf59\n"
    )

    def test_narrows_the_exact_initialized_gap_only(self):
        result = lcf_abs.add_symbols(self.LCF, [], {}, self.DELINKS)
        lines = result.splitlines()
        gap = lines.index("        _dsd_gap@main_42.o(.data)")
        self.assertEqual(result.count("ALIGNALL(1);"), 1)
        self.assertIn("ALIGNALL(1);", lines[gap - 1])
        self.assertIn("ALIGNALL(4);", lines[gap + 1])
        self.assertEqual(lines[gap - 2], "        Packed.o(.data)")
        self.assertEqual(lines[gap + 2], "        Next.o(.data)")
        self.assertEqual(lcf_abs.add_symbols(result, [], {}, self.DELINKS), result)

    def test_refuses_a_gap_from_a_different_section(self):
        lcf = self.LCF.replace("_dsd_gap@main_42.o(.data)", "_dsd_gap@main_42.o(.bss)")
        with self.assertRaisesRegex(ValueError, "generated main initialized data gap"):
            lcf_abs.add_symbols(lcf, [], {}, self.DELINKS)

    def test_narrows_only_the_readonly_gap_after_a_halfword_tail(self):
        lcf = self.LCF.replace(".data", ".rodata")
        delinks = self.DELINKS.replace(".data", ".rodata").replace("0x0211bf59", "0x0211bf5a")
        result = lcf_abs.add_symbols(lcf, [], {}, delinks)
        self.assertIn("        Packed.o(.rodata)\n"
                      "        ALIGNALL(2); /* main read-only data gap alignment */\n"
                      "        _dsd_gap@main_42.o(.rodata)\n"
                      "        ALIGNALL(4); /* main read-only data gap alignment */\n"
                      "        Next.o(.rodata)\n", result)
        self.assertEqual(lcf_abs.add_symbols(result, [], {}, delinks), result)

    def test_refuses_a_readonly_gap_that_is_not_between_the_expected_inputs(self):
        lcf = self.LCF.replace(".data", ".rodata").replace("Next.o", "Different.o")
        delinks = self.DELINKS.replace(".data", ".rodata")
        with self.assertRaisesRegex(ValueError, "generated main read-only data gap"):
            lcf_abs.add_symbols(lcf, [], {}, delinks)


class HalfwordBssTests(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        path = Path(scratch.name)
        self.lcf = path / "arm9.lcf"
        self.lcf.write_text(
            "SECTIONS {\n    .bss : {\n"
            "        ALIGNALL(4);\n"
            "        _dsd_gap@main_41.o(.bss)\n"
            "        State.o(.bss)\n"
            "        _dsd_gap@main_43.o(.bss)\n"
            "        Next.o(.bss)\n"
            "        _dsd_gap@main_44.o(.bss)\n"
            "    } > ARM9\n}\n")
        self.abs_syms = path / "absolute.txt"
        self.abs_syms.write_text("")
        self.aliases = path / "aliases.txt"
        self.aliases.write_text("gStateY gState 1 State.o .bss\n")
        self.delinks = path / "delinks.txt"
        self.delinks.write_text(
            "    .bss start:0x02001000 end:0x02001020 kind:bss align:4\n\n"
            "src/main/Next.c:\n    complete\n"
            "    .bss start:0x02001010 end:0x02001014\n\n"
            "src/main/State.c:\n    complete\n"
            "    .bss start:0x02001008 end:0x0200100a\n")

    def generate(self):
        argv = ["lcf_abs.py", *map(str, (self.lcf, self.abs_syms, self.aliases, self.delinks))]
        with patch.object(sys, "argv", argv):
            return lcf_abs.main()

    def test_narrows_only_the_gap_after_the_halfword_tail(self):
        self.assertEqual(self.generate(), 0)
        text = self.lcf.read_text()
        self.assertEqual(text.count("ALIGNALL(2);"), 1)
        lines = text.splitlines()
        gap = lines.index("        _dsd_gap@main_43.o(.bss)")
        self.assertIn("ALIGNALL(2);", lines[gap - 1])
        self.assertIn("ALIGNALL(4);", lines[gap + 1])
        self.assertIn("        State.o(.bss)\n        gStateY = gState + 0x1;", text)
        self.assertEqual(self.generate(), 0)
        self.assertEqual(self.lcf.read_text(), text)

    def test_narrows_byte_tail_and_restores_word_alignment(self):
        self.aliases.write_text("")
        self.delinks.write_text(self.delinks.read_text().replace("0x0200100a", "0x02001009"))
        self.assertEqual(self.generate(), 0)
        lines = self.lcf.read_text().splitlines()
        gap = lines.index("        _dsd_gap@main_43.o(.bss)")
        self.assertIn("ALIGNALL(1);", lines[gap - 1])
        self.assertIn("ALIGNALL(4);", lines[gap + 1])
        self.assertEqual(lines[gap - 2], "        State.o(.bss)")
        self.assertEqual(lines[gap + 2], "        Next.o(.bss)")

    def test_refuses_to_narrow_an_unexpected_successor(self):
        text = self.lcf.read_text().replace("_dsd_gap@main_43.o(.bss)", "Different.o(.bss)")
        self.lcf.write_text(text)
        with patch("sys.stderr", new=io.StringIO()):
            self.assertEqual(self.generate(), 1)
        self.assertEqual(self.lcf.read_text(), text)
