"""Grouped registration checks for section order and relocated data."""
import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import match
import matchunit


class PlacementTests(unittest.TestCase):
    def test_each_kind_keeps_its_own_cursor(self):
        sections = [
            dict(name=".text", flags=2, size=8, align=4),
            dict(name=".bss", flags=2, size=4, align=4),
            dict(name=".text", flags=2, size=4, align=4),
            dict(name=".bss", flags=2, size=16, align=4),
        ]
        ranges = {".text": (0x1000, 0x100c), ".bss": (0x3000, 0x3014)}
        self.assertEqual(matchunit.elf_placement(sections, ranges),
                         {0: 0x1000, 1: 0x3000, 2: 0x1008, 3: 0x3004})

    def test_unclaimed_allocated_section_is_rejected(self):
        sections = [dict(name=".data", flags=2, size=4, align=4)]
        with self.assertRaisesRegex(ValueError, "unexpected allocated section"):
            matchunit.elf_placement(sections, {})


class DataTests(unittest.TestCase):
    def verify_table(self, addend):
        module = "main"
        callback = match.Sym("Handler", module, 0x1000, 4, "function", "arm")
        table = match.Sym("gTable", module, 0x2000, 0, "data", "")
        config = {sym.name: sym for sym in (callback, table)}
        section = dict(name=".rodata", type=1, size=8, off=0)
        symbols = [dict(name=table.name, bind=1, shndx=0, value=0)]
        reference = dict(name=callback.name, shndx=0xfff1, value=0)
        elf = (struct.pack("<II", 7, 0), [section], symbols, {0: [(4, 2, reference, addend)]})
        original = struct.pack("<II", 7, callback.addr)
        with patch.object(match, "module_image", return_value=(table.addr, original)), \
                patch.object(match, "load_relocs", return_value={table.addr + 4: ("load", callback.addr)}):
            matchunit.verify_data(elf, {0: table.addr}, {".rodata": (table.addr, table.addr + 8)}, module, config)

    def test_readonly_function_pointer_matches_its_linked_address(self):
        self.verify_table(0)

    def test_wrong_relocated_function_pointer_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "bytes differ"):
            self.verify_table(4)
