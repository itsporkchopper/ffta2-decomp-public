import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ffta2font as F


def glyph_file(records):
    """RECORDS [(top, bottom, width_index, rows bytes) or None for blank]."""
    n = len(records)
    body, offs = b"", []
    base = 2 + 4 * n
    for r in records:
        offs.append(base + len(body))
        if r is None:
            body += struct.pack("<BBH", 4, 0xFF, 0)
        else:
            top, bottom, wi, rows = r
            body += struct.pack("<BBH", 4 + len(rows), top << 4 | bottom, wi) + rows
    return struct.pack("<H", n) + b"".join(struct.pack("<I", o) for o in offs) + body


class FakeFS(object):
    def __init__(self, files):
        self.files = files

    def read(self, path):
        return self.files[path]


class GlyphTests(unittest.TestCase):
    def setUp(self):
        rows = bytes([0x1B, 0, 0, 0xC0]) * 12
        self.data = glyph_file([None, (2, 2, 1, rows)])
        self.g = F.GlyphImages(self.data)

    def test_records(self):
        self.assertEqual(self.g.count, 2)
        self.assertTrue(self.g.glyphs[0].blank)
        self.assertEqual((self.g.glyphs[1].top, self.g.glyphs[1].bottom), (2, 2))
        self.assertEqual(self.g.problems(), [])
        self.assertEqual(self.g.cover().check(), [])

    def test_cell_and_pixel_order(self):
        cell = self.g.rows(2)
        self.assertEqual(len(cell), 0x40)
        self.assertEqual(cell[:8], bytes(8))           # two blank rows on top
        self.assertEqual(cell[-8:], bytes(8))          # two below
        px = F.pixels(cell)
        self.assertEqual(px[2][:4], [3, 2, 1, 0])      # 0x1b: bits 0-1 leftmost
        self.assertEqual(px[2][15], 3)                 # 0xc0: bits 6-7 = pixel 15
        self.assertEqual(self.g.rows(1), bytes(0x40))
        self.assertEqual(self.g.rows(0), bytes(0x40))

    def test_bad_row_count(self):
        d = glyph_file([(2, 1, 0, bytes(4 * 12))])
        self.assertTrue(F.GlyphImages(d).problems())

    def test_font_widths_and_palette(self):
        fs = FakeFS({F.IMAGE_PATH: self.data,
                     F.WIDTH_PATH: bytes([2, 0, 6, 9]),
                     F.PALETTE_PATH: b"\x01" + struct.pack("<16H", *([0x7FFF] * 16)) + bytes(3),
                     F.TABLE_PATH: b"\xef\xbb\xbf ab\0\0"})
        f = F.Font(fs)
        self.assertEqual((f.width(1), f.width(2)), (6, 9))
        self.assertEqual(f.palette_count, 1)
        self.assertEqual(f.colours(0)[0], (255, 255, 255))
        self.assertEqual(f.characters(), u" ab")
        w, h, px = F.glyph_sheet(f, cols=2)
        self.assertEqual((w, h), (32, 16))


if __name__ == "__main__":
    unittest.main()
