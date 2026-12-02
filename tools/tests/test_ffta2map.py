import os
import re
import struct
import sys
import unittest
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ffta2map  # noqa: E402
import ffta2png  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def section(tag, body):
    return tag + struct.pack("<I", 8 + len(body)) + body


def quad(x, y, u, v, w, h, tex=0, pal=0, tz=0, individual=0, alpha=31, vis=0):
    verts = [(x, y, u, v), (x, y + h, u, v + h), (x + w, y + h, u + w, v + h), (x + w, y, u + w, v)]
    b = b"".join(struct.pack("<hhhhhH", vx, vy, 5, vu, vv, 0) for vx, vy, vu, vv in verts)
    return b + struct.pack("<HBBBBBBHH", 0x20, tex, pal, alpha, 1, vis, tz, individual, 0)


def build_map(quads, cells=(2, 1), anim=True, extra=b""):
    w, h = cells
    prts = struct.pack("<HH", len(quads), 0) + b"".join(quads)
    panl = struct.pack("<BBH", w, h, 0) + b"".join(
        struct.pack("<BBBBIBBH", 3, 0, 0, 0, 0x40 if i == 0 else 0, 0x21, 0, 0) for i in range(w * h))
    tex = struct.pack("<B7x", 2) + struct.pack("<HHBBHI", 256, 256, 4, 0, 0, 0) * 2
    pltt = struct.pack("<B7x", 2) + struct.pack("<BBH", 4, 0, 0) + struct.pack("<BBH", 6, 0, 0x200)
    secs = [section(b"PRTS", prts), section(b"PANL", panl), section(b"TEX ", tex), section(b"PLTT", pltt)]
    if anim:
        frames = 2
        rec = struct.pack("<HH", 1, 0) + struct.pack("<hhhh", 0, 0, 8, 0)
        d = struct.pack("<BBHHHB3xIH2x", 7, frames, 4, 0, 1, 4 + 4 * frames, 3, 0x14) + rec
        secs.append(section(b"ANIM", struct.pack("<B3xI", 1, 0x10) + d))
    secs.append(section(b"BACK", struct.pack("<B3x", 1) + struct.pack("<BBHHBB", 0, 0, 1, 0xFFFF, 0xFF, 0)))
    secs.append(section(b"CLIP", struct.pack("<B3x", 1) + struct.pack("<hhhh", 0, 0, 16, 16)))
    body = b"".join(secs) + extra
    size = 0x20 + len(body)
    hdr = b"MapData " + struct.pack("<II", 0x100, size) + struct.pack("<BB", 0x20, len(secs)) + bytes(14)
    return hdr + body


class MapFileTests(unittest.TestCase):
    def test_parse_and_full_coverage(self):
        d = build_map([quad(0, 0, 0, 0, 8, 8, tz=1), quad(8, 0, 8, 0, 8, 8, tz=0, tex=1)])
        m = ffta2map.MapFile(d)
        self.assertEqual(m.errors, [])
        self.assertEqual(m.cover.total(), len(d))
        self.assertEqual(m.cover.c["overwritten"], 2 * 2)        # +0x3a of each quad
        self.assertEqual(len(m.quads), 2)
        self.assertEqual((m.width, m.height), (2, 1))
        self.assertEqual(m.cells[0]["flags"], 0x40)
        self.assertEqual(m.texdesc[0]["width"], 256)
        self.assertEqual(m.paldesc[1], {"format": 6, "b1": 0, "offset": 0x200})
        self.assertEqual(m.anims[0]["id"], 7)
        self.assertEqual(m.anims[0]["records"][0]["frames"], [(0, 0), (8, 0)])
        self.assertEqual(m.back, [[0, 0, 1, 0xFFFF, 0xFF, 0]])
        self.assertEqual(m.clip, [(0, 0, 16, 16)])
        self.assertEqual(sorted(m.slot), list(range(7)))

    def test_trailing_and_bad_sections(self):
        m = ffta2map.MapFile(build_map([quad(0, 0, 0, 0, 8, 8)], extra=b"\0\0\0\0"))
        self.assertTrue(any("after the last section" in e for e in m.errors))
        self.assertEqual(m.cover.total(), len(m.data))
        d = bytearray(build_map([quad(0, 0, 0, 0, 8, 8)]))
        d[0x20:0x24] = b"XXXX"
        self.assertTrue(any("unknown section tag" in e for e in ffta2map.MapFile(bytes(d)).errors))
        d = bytearray(build_map([quad(0, 0, 0, 0, 8, 8)]))
        struct.pack_into("<I", d, 0x24, 0x100000)
        self.assertTrue(any("out of range" in e for e in ffta2map.MapFile(bytes(d)).errors))

    def test_draw_order_and_bound_descriptors(self):
        qs = [quad(0, 0, 0, 0, 8, 8, tz=1, tex=1, pal=1),
              quad(0, 0, 0, 0, 8, 8, tz=0),
              quad(0, 0, 0, 0, 8, 8, tz=1),
              quad(0, 0, 0, 0, 8, 8, individual=1, pal=1, tex=1),
              quad(0, 0, 0, 0, 8, 8, individual=1, pal=0)]
        m = ffta2map.MapFile(build_map(qs, anim=False))
        bat, ind, bg, ig = m.draw_order()
        self.assertEqual(bat, [1, 0, 2])                       # stable by translation z
        self.assertEqual(ind, [4, 3])                          # stable by palette index
        self.assertEqual(bg, [[0, 1], [1, 2]])
        self.assertEqual(ig, [[0, 1], [1, 1]])
        desc = m.drawn_descriptors()
        self.assertEqual(desc[0], (0, 0))                      # batched: head of the sorted list
        self.assertEqual(desc[3], (1, 1))                      # individual: head of its group

    def test_size_code(self):
        self.assertEqual(ffta2map.size_code(8), (0, 8))
        self.assertEqual(ffta2map.size_code(256), (5, 256))
        self.assertEqual(ffta2map.size_code(1024), (7, 1024))
        self.assertEqual(ffta2map.size_code(0x300), (5, 256))  # lowest set bit wins
        self.assertEqual(ffta2map.size_code(4), (0, 8))

    def test_texels(self):
        pal = [(i, i, i) for i in range(256)]
        self.assertEqual(ffta2map.texel_rgba(4, 0, pal)[3], 0)
        self.assertEqual(ffta2map.texel_rgba(4, 9, pal), (9, 9, 9, 255))
        self.assertEqual(ffta2map.texel_rgba(6, (31 << 3) | 5, pal), (5, 5, 5, 255))
        self.assertEqual(ffta2map.texel_rgba(1, (7 << 5) | 3, pal), (3, 3, 3, 255))
        self.assertEqual(ffta2map.texel_rgba(1, 3, pal)[3], 0)
        with self.assertRaises(ValueError):
            ffta2map.texel_rgba(5, 0, pal)

    def test_ctrl_indices(self):
        recs = [struct.pack("<HBBIH10x", 101, 1, 2, 64, 32), struct.pack("<HBBIH10x", 102, 1, 1, 64, 32)]
        body = b"".join(recs)
        d = b"MapCtrl " + struct.pack("<II", 0x100, 0x14 + len(body)) + struct.pack("<BB2x", 0x14, 2) + body
        c = ffta2map.MapCtrl(d)
        self.assertEqual(c.errors, [])
        self.assertEqual(c.cover.total(), len(d))
        self.assertEqual(c.texture_index(1), 1)
        self.assertEqual(c.palette_index(0, 1), 1)
        self.assertEqual(c.palette_index(1, 0), 2)
        self.assertEqual(c.palette_index(1, 5), 2)              # variant >= count: not added

    def test_effect_stats(self):
        d = struct.pack("<I", 10) + bytes([0xff, 0x03])
        s = ffta2map.effect_stats(d)
        self.assertTrue(s["size_is_4_plus_ceil_word0_bits"])
        self.assertEqual(s["set_bits_after_word0"], 10)
        self.assertEqual(s["bits_past_word0_count"], 6)

    def test_field_tables(self):
        sizes = {"MapCtrl.bin record (from +0x14, 0x14 bytes)": 0x14, "PRTS quad (from +0xc, 0x3c bytes)": 0x3c,
                 "PANL cell (from +0xc, 12 bytes, row-major)": 12, "TEX descriptor (from +0x10, 12 bytes)": 12,
                 "PLTT descriptor (from +0x10, 4 bytes)": 4, "ANIM definition (offset table at +0xc)": 0x14,
                 "BACK record (from +0xc, 8 bytes)": 8, "CLIP rectangle (from +0xc, 8 bytes)": 8}
        for title, table in ffta2map.FIELD_TABLES.items():
            pos = table[0][0]
            for off, size, name, ev in table:
                self.assertEqual(off, pos, (title, name))      # contiguous, no overlap
                pos += size
            if title in sizes:
                self.assertEqual(pos, sizes[title], title)

    def test_evidence_files_exist(self):
        names = set()
        for table in ffta2map.FIELD_TABLES.values():
            for _, _, _, ev in table:
                names.update(re.findall(r"([A-Za-z0-9_]+\.c):", ev or ""))
        for n in names:
            self.assertTrue((ROOT / "src" / "main" / n).exists() or (ROOT / "src" / "itcm" / n).exists(), n)


class PngTests(unittest.TestCase):
    def test_png(self):
        px = bytes([255, 0, 0, 255, 0, 255, 0, 128])
        d = ffta2png.png_rgba(2, 1, px)
        self.assertEqual(d[:8], b"\x89PNG\r\n\x1a\n")
        w, h, depth, ctype = struct.unpack(">IIBB", d[16:26])
        self.assertEqual((w, h, depth, ctype), (2, 1, 8, 6))
        n = struct.unpack(">I", d[33:37])[0]
        self.assertEqual(d[37:41], b"IDAT")
        self.assertEqual(zlib.decompress(d[41:41 + n]), b"\0" + px)
        self.assertEqual(d, ffta2png.png_rgba(2, 1, px))
        with self.assertRaises(ValueError):
            ffta2png.png_rgba(2, 2, px)

    def test_bgr555(self):
        self.assertEqual(ffta2png.bgr555_rgb(0x7fff), (255, 255, 255))
        self.assertEqual(ffta2png.bgr555_rgb(0x001f), (255, 0, 0))
        self.assertEqual(ffta2png.palette(struct.pack("<HH", 0, 0x7c00), 0, 3), [(0, 0, 0), (0, 0, 255), (0, 0, 0)])


if __name__ == "__main__":
    unittest.main()
