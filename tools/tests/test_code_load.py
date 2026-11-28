"""Registration of code pointer literals without a ROM or compiler."""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import code_load


class CodeLoadTests(unittest.TestCase):
    symbols = (
        "Caller kind:function(arm,size=0x20) addr:0x02000000\n"
        "Target kind:function(arm,size=0x10) addr:0x02000020\n"
        "Next kind:function(arm,size=0x4) addr:0x02000030\n"
    )
    spec = (0x02000010, "Target", 4, "Target_Resume")

    def annotate(self, word, symbols=None, relocs=""):
        image = bytearray(0x34)
        struct.pack_into("<I", image, 0x10, word)
        return code_load.annotate(symbols or self.symbols, relocs, "main", 0x02000000, image, [self.spec])

    def test_records_verified_literal_and_is_idempotent(self):
        symbols, relocs = self.annotate(0x02000024)
        self.assertEqual(symbols.splitlines()[2], "Target_Resume kind:label(arm) addr:0x02000024")
        self.assertEqual(relocs, "from:0x02000010 kind:load to:0x02000024 module:main\n")
        self.assertEqual(self.annotate(0x02000024, symbols, relocs), (symbols, relocs))

    def test_refuses_a_literal_that_points_elsewhere(self):
        with self.assertRaisesRegex(ValueError, "expected 0x02000024"):
            self.annotate(0x02000028)

    def test_refuses_a_conflicting_existing_relocation(self):
        with self.assertRaisesRegex(ValueError, "already has a relocation"):
            self.annotate(0x02000024, relocs="from:0x02000010 kind:load to:0x02000028 module:main\n")
