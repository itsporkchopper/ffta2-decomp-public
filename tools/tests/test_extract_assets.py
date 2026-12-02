import io
import os
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import extract_assets


class ExtractTests(unittest.TestCase):
    def test_refuses_other_rom(self):
        with tempfile.TemporaryDirectory() as d:
            rom = os.path.join(d, "x.nds")
            with open(rom, "wb") as f:
                f.write(b"\0" * 0x400)
            with self.assertRaises(SystemExit) as cm:
                extract_assets.extract(rom, os.path.join(d, "out"), io.StringIO())
            self.assertIn("refusing", str(cm.exception))
            self.assertFalse(os.path.exists(os.path.join(d, "out")))

    def test_writer_idempotent(self):
        with tempfile.TemporaryDirectory() as d:
            w = extract_assets.Writer(d)
            w.put("a/b.bin", b"123")
            w.put("a/b.bin", b"123")
            w.put("a/b.bin", b"124")
            self.assertEqual((w.written, w.kept), (2, 1))

    def test_detect(self):
        self.assertEqual(extract_assets.detect(b"SDAT\xff\xfe"), "sdat")
        self.assertEqual(extract_assets.detect(b"\x01\x02\x03"), "unknown")

    def test_safe(self):
        self.assertEqual(extract_assets.safe("/a/../b"), "a/__/b")


if __name__ == "__main__":
    unittest.main()
