import math
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest


COMMAND = Path(__file__).resolve().parents[1] / "fx_sincos_reloc.py"
TABLE_OFFSET = 0x114774
RECORD = b"from:0x021155dc kind:load to:0x027e0fce module:dtcm\n"
NEIGHBOR = b"from:0x02118778 kind:load to:0x02000000\n"


class FxSinCosRelocationTests(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        self.root = Path(scratch.name)
        self.image = self.root / "extract/usa/arm9/arm9.bin"
        self.image.parent.mkdir(parents=True)
        with self.image.open("wb") as image:
            image.seek(TABLE_OFFSET)
            for angle in range(4096):
                radians = 2 * math.pi * angle / 4096
                pair = round(4096 * math.sin(radians)), round(4096 * math.cos(radians))
                image.write(struct.pack("<hh", *pair))
        self.relocations = self.root / "config/usa/arm9/relocs.txt"
        self.relocations.parent.mkdir(parents=True)
        self.relocations.write_bytes(RECORD + NEIGHBOR)
        (self.root / "build").mkdir()

    def command(self, option):
        return subprocess.run([sys.executable, str(COMMAND), option], cwd=self.root,
                              capture_output=True, text=True)

    def test_checks_without_writing_and_removes_only_the_proven_record(self):
        comment = b"# Archived example: " + RECORD
        self.relocations.write_bytes(comment + NEIGHBOR + RECORD)
        pending = self.command("--check")
        self.assertEqual(pending.returncode, 1, pending.stderr)
        self.assertIn("4096", pending.stdout)
        self.assertEqual(self.relocations.read_bytes(), comment + NEIGHBOR + RECORD)
        for option in ("--apply", "--check", "--apply"):
            result = self.command(option)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(self.relocations.read_bytes(), comment + NEIGHBOR)

    def test_rejects_unexpected_or_duplicate_records_at_the_site(self):
        for wrong in (RECORD.replace(b"0x027e0fce", b"0x027e0fd0"),
                      RECORD + RECORD, RECORD.replace(b"0x021155dc", b"0X021155DC")):
            with self.subTest(wrong=wrong):
                original = wrong + NEIGHBOR
                self.relocations.write_bytes(original)
                result = self.command("--apply")
                self.assertEqual(result.returncode, 2, result.stderr)
                self.assertIn("relocation record", result.stderr)
                self.assertEqual(self.relocations.read_bytes(), original)

    def test_rejects_another_changed_pair_even_when_the_packed_word_matches(self):
        with self.image.open("r+b") as image:
            image.seek(TABLE_OFFSET)
            image.write(b"\x01\x00")
        result = self.command("--apply")
        self.assertEqual(result.returncode, 2, result.stderr)
        self.assertIn("sine/cosine table", result.stderr)
        self.assertEqual(self.relocations.read_bytes(), RECORD + NEIGHBOR)
