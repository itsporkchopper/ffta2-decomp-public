import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ffta2fs
import ffta2sprite as S


def pad16(b):
    return b + bytes(-len(b) % 16)


def sst_file(entries, kinds=None):
    """Synthetic UnitSst file: ENTRIES {key: decoded bytes}. Nodes form a
    search tree built by insertion in the given order."""
    keys = list(entries)
    nodes = [[k, 0, 0xFFFF, 0xFFFF] for k in keys]
    for i in range(1, len(keys)):
        j = 0
        while True:
            side = 2 if nodes[j][0] < keys[i] else 3
            if nodes[j][side] == 0xFFFF:
                nodes[j][side] = i
                break
            j = nodes[j][side]
    head = len(nodes) * 8 + 8
    body, pos = b"", (head + 15) & ~15
    for n, k in zip(nodes, keys):
        n[1] = (pos + len(body)) // 16
        kind = (kinds or {}).get(k, 3)
        body += pad16(struct.pack("<HH", len(entries[k]), kind) + ffta2fs.compress_lz8(entries[k]))
    size = pos + len(body)
    out = b"".join(struct.pack("<4H", *n) for n in nodes) + struct.pack("<HHI", 0, size // 16, 0)
    out += bytes(pos - len(out))
    return out + body


def command(op=1, pal=0, dur=4, z=0, flags=1, gid=0, event=0, x=0, y=0):
    return struct.pack("<BBHhBBhhhH", op, pal, dur, z, flags, gid, event, x, y, 0)


def animation(cmds, fmt=0, alpha=0):
    return struct.pack("<hBB", len(cmds), alpha, fmt) + b"".join(cmds)


def frame_table(frames):
    """FRAMES [(byte_count, cg_offset, [(x, y, w, h)])]."""
    recs, tables = b"", b""
    base = 8 * len(frames)
    for count, off, pieces in frames:
        recs += struct.pack("<HHI", base + len(tables), count, off)
        tables += struct.pack("<i", len(pieces)) + b"".join(struct.pack("<4h", *p) for p in pieces)
    return recs + tables


class Entry(object):
    def __init__(self, offset, exact):
        self.offset = offset

        class R(object):
            pass
        self.record = R()
        self.record.exact_size = exact


class FakePak(object):
    def __init__(self, files, exact=None):
        self.files = files
        self.exact = exact or [len(f) for f in files]

        class Ref(object):
            pass
        self.ref = Ref()
        self.ref.size = sum(len(f) for f in files)

    def count(self):
        return len(self.files)

    def read(self, r):
        return self.files[r]

    def entry(self, r):
        return Entry(sum(len(f) for f in self.files[:r]), self.exact[r])


class SstTests(unittest.TestCase):
    def test_tree_entries_and_coverage(self):
        ents = {0x0100: animation([command()]), 0x00F0: bytes(range(64)), 0x00FF: b"\x08" + bytes(15),
                0x0010: animation([command(gid=0)])}
        d = sst_file(ents, {0xF0: 2, 0xFF: 1})
        s = S.SstFile(d)
        self.assertEqual(sorted(s.entries), sorted(ents))
        for k, v in ents.items():
            self.assertEqual(s.entries[k].data, v)
            self.assertIs(s.find(k), s.by_key[k])
        self.assertIsNone(s.find(0x0200))
        self.assertTrue(s.in_order_sorted())
        self.assertEqual(s.cover().check(), [])
        self.assertEqual(struct.unpack("<HHI", s.trailer()), (0, len(d) // 16, 0))
        self.assertEqual(s.entries[0xF0].kind, 2)
        self.assertEqual(s.animation_keys(), [0x0010, 0x0100])

    def test_cycle_is_an_error(self):
        d = struct.pack("<4H", 0, 1, 0, 0xFFFF) + bytes(24)
        with self.assertRaises(S.FormatError):
            S.SstFile(d)

    def test_size_mismatch(self):
        d = bytearray(sst_file({0xF0: bytes(8)}))
        struct.pack_into("<H", d, 16, 9)
        with self.assertRaises(S.FormatError):
            S.SstFile(bytes(d))

    def test_split_key(self):
        self.assertEqual(S.split_key(0x4E13), (0x4E, 1, 3))


class TableTests(unittest.TestCase):
    def test_animation_fields(self):
        a = S.Animation(0x0312, animation([command(op=8, dur=0, event=-5, x=3, y=-4, z=7, flags=5, gid=9, pal=2)], fmt=2, alpha=1))
        self.assertEqual((a.anim, a.bank, a.layer, a.format, a.alpha, a.count), (3, 1, 2, 2, 1, 1))
        c = a.commands[0]
        self.assertEqual((c.op, c.palette, c.duration, c.z, c.flags, c.graphics, c.event, c.x, c.y, c.word14),
                         (8, 2, 0, 7, 5, 9, -5, 3, -4, 0))
        with self.assertRaises(S.FormatError):
            S.Animation(0, animation([command()]) + b"\0")

    def test_frame_table(self):
        ft = S.FrameTable(frame_table([(0x600, 0, [(-16, -32, 32, 32), (-16, 0, 32, 16)]), (64, 0x40, [(0, 0, 8, 8)])]))
        self.assertEqual(len(ft.frames), 2)
        self.assertEqual([(p.x, p.y, p.w, p.h) for p in ft.frames[0].pieces], [(-16, -32, 32, 32), (-16, 0, 32, 16)])
        self.assertEqual(ft.frames[1].cg_offset, 0x40)
        self.assertEqual(ft.cover().check(), [])

    def test_anim_table(self):
        rows = bytes([24, 0x00, 0x11]) + bytes([16, 0x80, 0x00])
        dec = struct.pack("<hh", 2, 2) + rows
        at = S.AnimTable(struct.pack("<HH", len(dec), 0) + ffta2fs.compress_lz8(dec))
        self.assertEqual((at.rows, at.anims, at.stride), (2, 2, 3))
        self.assertTrue(at.has_layer(0, 1, 0, 0))
        self.assertTrue(at.has_layer(0, 1, 1, 0))
        self.assertFalse(at.has_layer(0, 0, 0, 0))
        self.assertTrue(at.has_layer(1, 0, 1, 3))
        self.assertEqual(at.cover().check(), [])


class SpriteSetTests(unittest.TestCase):
    def test_texels_and_cg_coverage(self):
        t0, t1 = bytes(range(32)) * 2, bytes([0xE1]) * 64
        z0, z1 = ffta2fs.compress_lz8(t0), ffta2fs.compress_lz8(t1)
        o1 = (len(z0) + 3) & ~3
        cg = z0 + bytes(o1 - len(z0)) + z1
        exact = (len(cg) + 3) & ~3
        cg += bytes(exact - len(cg)) + bytes(8)
        ft = frame_table([(64, 0, [(0, 0, 8, 8)]), (64, o1, [(-4, -4, 8, 8)])])
        sst = sst_file({0x0000: animation([command(gid=1, pal=1)]), 0xF0: bytes(0x80), 0xFF: ft})
        s = S.SpriteSet(None, 0, FakePak([sst]), FakePak([cg], [exact]))
        self.assertEqual(s.texels(0)[0], t0)
        self.assertEqual(s.texels(1)[0], t1)
        self.assertEqual(s.cg_cover().check(), [])
        self.assertEqual(s.cg_cover().totals()["pak pad"], 8)
        self.assertEqual(s.frame_palette(1), (1, 0))
        w, h, px = S.frame_image(s, 1)
        self.assertEqual((w, h, len(px)), (8, 8, 256))
        self.assertEqual(px[3], 0xFF * 7 // 7)  # 0xe1: alpha 7 in A3I5


class PixelTests(unittest.TestCase):
    def test_formats(self):
        pal = [(i, i, i) for i in range(32)]
        self.assertEqual(S.texel_rgba(0x25, 1, pal, False), bytes((5, 5, 5, 255 * 1 // 7)))
        self.assertEqual(S.texel_rgba(0x2D, 6, pal, False), bytes((5, 5, 5, 5 * 255 // 31)))
        self.assertEqual(S.texel_rgba(0, 4, pal, True)[3], 0)
        self.assertEqual(S.bgr555(0x7FFF), (255, 255, 255))
        self.assertEqual(S.bgr555(0x001F), (255, 0, 0))

    def test_png(self):
        p = S.png_rgba(2, 1, b"\1\2\3\4\5\6\7\x08")
        self.assertTrue(p.startswith(b"\x89PNG\r\n\x1a\n"))
        self.assertEqual(struct.unpack(">II", p[16:24]), (2, 1))

    def test_cover_reports_gaps_and_overlaps(self):
        c = S.Cover(10)
        c.add(0, 4, "a")
        c.add(3, 6, "b")
        c.add(8, 12, "c")
        probs = c.check()
        self.assertTrue(any("overlap" in p for p in probs))
        self.assertTrue(any("gap 0x6-0x8" in p for p in probs))
        self.assertTrue(any("past the end" in p for p in probs))


class MenuTests(unittest.TestCase):
    def test_atl(self):
        img = bytes([0x21] * 32) + bytes(0x280 - 32)
        d = bytes(range(32)) + b"\x01" + img + bytes(3)
        a = S.Atl(d, len(d))
        self.assertEqual(a.count, 1)
        self.assertEqual(a.cover().check(), [])
        w, h, px = a.image(0)
        self.assertEqual((w, h), (32, 40))
        # first tile, row 0: low nibble 1 left, high nibble 2 right
        self.assertEqual(px[3], 255)
        with self.assertRaises(S.FormatError):
            S.Atl(d[:0x21] + bytes(10))

    def test_face_paired_rects(self):
        hdr = struct.pack("<HHHBB", 8, 8, 2, 0, 1)   # 4-colour (hw 2): 8*2/4 = 4 texel bytes
        rects = struct.pack("<4H", 0, 0, 8, 2) + struct.pack("<4H", 4, 2, 8, 2)
        d = hdr + rects + b"\x1b\x00\xe4\x00" + struct.pack("<4H", 0, 0x1F, 0x3E0, 0x7C00)
        t = S.UiTexture(d, paired=True)
        self.assertEqual((t.hw, t.rect_count, t.texel_bytes, t.palette_offset), (2, 2, 4, 28))
        self.assertEqual(t.rects[1], (4, 2, 8, 2))
        self.assertEqual(t.cover().check(), [])
        w, h, px = t.image()
        self.assertEqual(px[0:4], bytes((0, 0, 255, 255)))      # 0x1b bits 0-1 = 3 -> colour 3
        self.assertEqual(px[4:8], bytes((0, 255, 0, 255)))      # bits 2-3 = 2 -> colour 2
        with self.assertRaises(S.FormatError):
            S.UiTexture(d, paired=False, exact=len(d) - 9)

    def test_ui_texture_fit(self):
        d = struct.pack("<HHHBB", 4, 8, 1, 2, 0) + bytes(8) + bytes(4)
        self.assertIsNotNone(S.ui_texture_fit(d))
        self.assertIsNotNone(S.ui_texture_fit(d + bytes(2)))
        self.assertIsNone(S.ui_texture_fit(d + bytes(8)))
        self.assertIsNone(S.ui_texture_fit(struct.pack("<HHHBB", 4, 7, 1, 2, 0) + bytes(12)))


class NcTests(unittest.TestCase):
    def test_kinds(self):
        pal = struct.pack("<III", 0x100, 1, 8) + bytes(8)
        bg = struct.pack("<IIII", 32, 32, 4, 12) + bytes(12)
        spr = (struct.pack("<I", 2) + bytes([1, 0, 0, 0]) + bytes(20) + bytes([0, 0, 0, 0])
               + struct.pack("<II", 0, 32) + bytes(32))
        for data, kind in ((pal, "palette"), (bg, "bg"), (spr, "sprite")):
            e = S.NcEntry(data + bytes(3), len(data))
            self.assertEqual(e.kind, kind)
            self.assertEqual(e.cov.totals()["pak pad"], 3)
            self.assertNotIn("unknown", e.cov.totals())
        self.assertEqual(S.NcEntry(spr, len(spr)).cov.totals()["unread"], 4)
        with self.assertRaises(S.FormatError):
            S.NcEntry(bytes(5), 5)


class CurveTests(unittest.TestCase):
    def test_curves(self):
        d = (bytes([2, 9, 9, 9]) + struct.pack("<iiii", 0, 0x1000, 0x5000, 0)
             + bytes([1, 0, 0, 0]) + struct.pack("<ii", 0, 7) + bytes([0, 0, 0, 0]))
        c = S.CurveFile(d + bytes(4), len(d))
        self.assertEqual([len(k) for k in c.curves], [2, 1, 0])
        self.assertEqual(c.curves[0][1], (0x5000, 0))
        self.assertEqual(c.cov.check(), [])
        self.assertEqual(c.cov.totals()["pak pad"], 4)
        with self.assertRaises(S.FormatError):
            S.CurveFile(bytes([5, 0, 0, 0]) + bytes(8))


if __name__ == "__main__":
    unittest.main()
