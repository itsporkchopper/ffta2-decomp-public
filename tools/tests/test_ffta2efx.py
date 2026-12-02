import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ffta2efx as E


def chunk(type_, body, size_word=None, cls=0x100):
    """Chunk: s32 length, u16 class, u16 type, u32 size word, body padded to 16."""
    raw = struct.pack("<HHI", cls, type_, 0) + body
    n = 4 + len(raw)
    pad = -n % 16
    n += pad
    sw = n - 16 if size_word is None else size_word
    return struct.pack("<iHHI", n, cls, type_, sw) + body + b"\xaa" * pad


def efx(*chunks):
    body = b"".join(chunks)
    return b"EFX0010\0" + struct.pack("<fI", 1.0, 16 + len(body)) + body


def texture(id_, w=8, h=4, ncol=4):
    head = struct.pack("<BBBBHHHH4x", 7, 0, ncol, 0, w, h, 0, 0)
    return chunk(0xb00, struct.pack("<hBB", 0, 0x52, id_) + head + bytes(2 * ncol) + bytes(range(w * h)))


def sprite(tex_id, records=2):
    rec = bytes(0x6c) + bytes([1, 0, 0, 0])
    return chunk(0xb00, struct.pack("<hBB", 0, 0x50, 1) + struct.pack("<HBBI", records, 1, 0, records)
                 + rec * records + bytes([tex_id]))


def node_record(id_, kind, size=0x280, counts=2, table=0):
    """Synthetic node record: channel 0 (emission count) points at a
    COUNTS-point table at pool offset TABLE; id and kind at +0x220/+0x222."""
    rec = bytearray(size)
    struct.pack_into("<iiHHBBH", rec, 0, table, 0, 0, 0, counts, 0, 0x10)
    struct.pack_into("<HB", rec, 0x220, id_, kind)
    struct.pack_into("<H", rec, 0x252, 1)
    return bytes(rec)


def record_chunk(type_, id_, kind, rec, pool):
    return chunk(type_, struct.pack("<HBB", id_, kind, 0) + rec + pool, size_word=len(rec))


class RecordTests(unittest.TestCase):
    def test_node_layout(self):
        pool = struct.pack("<4i", 0, 5, 10, 7)
        f = E.EfxFile(efx(record_chunk(0x800, 4, 1, node_record(4, 1), pool)))
        self.assertEqual(f.cov.check(), [])
        r = f.chunks[0].record
        self.assertEqual(r.problems, [])
        self.assertEqual((r.end, len(r.groups)), (0x27c, 15))
        self.assertEqual(r.tables, [(0, 16, 0)])
        labs = dict((a, lab) for a, n, lab in r.spans)
        self.assertEqual(labs[0x226], "node transform resource id")
        self.assertEqual(labs[0x224], "no reader found")
        self.assertEqual(labs[0x27c], "past the relocator end, no reader found")

    def test_shared_tables_and_pad(self):
        rec = bytearray(node_record(1, 0, counts=1))
        struct.pack_into("<iiHHBBH", rec, 0x10, 0, 0, 0, 0, 1, 0, 0)   # second descriptor shares the table
        pool = bytes(8) + bytes([0xee] * 8)                           # 8-byte table, 8 stale bytes to the 16-byte end
        f = E.EfxFile(efx(record_chunk(0x800, 1, 0, bytes(rec), pool)))
        self.assertEqual(f.cov.check(), [])
        tot = f.cov.totals()
        self.assertEqual(tot["curve tables"], 8)
        self.assertEqual(tot["alignment pad (stale bytes)"], 8)

    def test_element_sprite_conditional_vector(self):
        rec = bytearray(0x180)
        struct.pack_into("<HB", rec, 0x42, 9, 2)
        rec[0x4e] = 1
        struct.pack_into("<iiHHBBH", rec, 0x13c, 8, 0, 0, 0, 1, 0, 0)  # sprite position offset, x channel
        rec[0x130] = 3
        f = E.EfxFile(efx(record_chunk(0xa00, 9, 2, bytes(rec), bytes(16))))
        r = f.chunks[0].record
        self.assertEqual(r.problems, [])
        self.assertIn((8, 8, 0x13c), r.tables)
        self.assertIn(("sprite", 0x50, 3), r.refs)
        rec[0x4e] = 0                                                 # not relocated: no table
        r = E.EfxFile(efx(record_chunk(0xa00, 9, 2, bytes(rec), bytes(16)))).chunks[0].record
        self.assertNotIn((8, 8, 0x13c), r.tables)

    def test_record_problems(self):
        def problems(type_, id_, kind, rec, pool=bytes(16)):
            return E.EfxFile(efx(record_chunk(type_, id_, kind, rec, pool))).chunks[0].record.problems
        p = problems(0x800, 2, 1, node_record(2, 1, table=12))        # 16-byte table at 12 in a 16-byte pool
        self.assertTrue(any("outside the pool" in x for x in p))
        p = problems(0x800, 200, 1, node_record(200, 1))
        self.assertTrue(any("outside the table" in x for x in p))
        p = problems(0x800, 2, 1, node_record(3, 1))
        self.assertTrue(any("record id/kind" in x for x in p))
        p = problems(0x800, 2, 9, node_record(2, 9))
        self.assertEqual(p, ["kind 0x9 has no relocator"])
        p = problems(0x800, 2, 2, node_record(2, 2))                  # kind 2 needs 0x320 bytes
        self.assertTrue(any("relocator end" in x for x in p))
        p = problems(0x800, 2, 1, node_record(2, 1), struct.pack("<4i", 0, 1, 0, 2))   # equal keys
        self.assertTrue(any("not strictly ascending" in x for x in p))
        p = problems(0x800, 2, 1, node_record(2, 1), struct.pack("<4i", 3, 1, 5, 2))   # first key after tick 0
        self.assertTrue(any("first key 3" in x for x in p))
        rec = bytearray(node_record(2, 1))
        struct.pack_into("<H", rec, 0x266, 0x80)                      # activation element id past the table
        p = problems(0x800, 2, 1, bytes(rec))
        self.assertTrue(any("activation element id 128" in x for x in p))
        rec = bytearray(0x130)
        struct.pack_into("<HB", rec, 0x9c, 0x21, 0)
        p = problems(0x700, 0x21, 0, bytes(rec))                      # transform slots are 0-31
        self.assertTrue(any("outside the table" in x for x in p))

    def test_records_dump(self):
        f = E.EfxFile(efx(record_chunk(0x800, 4, 1, node_record(4, 1), struct.pack("<4i", 0, 1, 4, 2))))
        lines = E.dump_records(f, curves=True)
        self.assertTrue(lines[0].endswith("node id 4 kind 0x1"))
        self.assertTrue(any("emission count" in x for x in lines))


def entry_chunk(seq, cmd, index, kind, rest, size=None):
    """0x620 chunk: header (sequence, command, entry index, kind), 12 unread
    bytes, then the entry (index, kind, lifetime mode, 0, 0, flags, 0, 0,
    start, end) and REST."""
    ent = bytes([index, kind, 0, 0, 0, 1, 0, 0]) + struct.pack("<ii", 0, 30) + rest
    return chunk(0x620, bytes([seq, cmd, index, kind]) + bytes(12) + ent)


def event(op, tick, args=b""):
    rec = bytearray(0x34)
    rec[0] = op
    struct.pack_into("<H", rec, 2, tick)
    rec[4:4 + len(args)] = args
    return bytes(rec)


def sequence_chunk(seq, fields):
    """0x600 chunk: index byte, a descriptor with FIELDS {offset: byte}."""
    ds = bytearray(0x2c)
    ds[0] = seq
    for o, v in fields.items():
        ds[o] = v
    return chunk(0x600, bytes([0, seq, 0, 0]) + bytes(ds) + bytes(0x40) + bytes(0x40))


class SequenceTests(unittest.TestCase):
    def test_descriptor(self):
        f = E.EfxFile(efx(sequence_chunk(3, {1: 2, 2: 4, 9: 5, 0x0b: 6, 0x16: 3})))
        self.assertEqual(f.cov.check(), [])
        info = f.chunks[0].info
        self.assertEqual(info["problems"], [])
        self.assertEqual(info["commands"], [("initial", 2), ("timed", 4), ("attachment", 5), ("selector", 6)])
        tot = f.cov.totals()
        self.assertEqual(tot["sequence selector commands"], 11)
        self.assertEqual(tot["sequence timed command ticks"], 12)
        self.assertTrue(any("sequence 3: initial 2" in x for x in E.dump_records(f)))

    def test_descriptor_problems(self):
        info = E.EfxFile(efx(sequence_chunk(3, {8: 0x10}))).chunks[0].info
        self.assertEqual(info["problems"], ["completion command 16 outside the 16 slots"])
        info = E.EfxFile(efx(sequence_chunk(3, {0: 4}))).chunks[0].info
        self.assertEqual(info["problems"], ["descriptor index 4, header sequence 3"])

    def test_bound_command_slot(self):
        self.assertEqual([E.bound_command_slot(n) for n in (0, 4, 8, 12, 16)], [100, 52, 68, 84, 100])


class EntryTests(unittest.TestCase):
    def test_node_entry(self):
        f = E.EfxFile(efx(entry_chunk(1, 2, 3, 1, struct.pack("<HHB", 5, 6, 1) + bytes(15))))
        self.assertEqual(f.cov.check(), [])
        en = f.chunks[0].entry
        self.assertEqual((en.seq, en.cmd, en.index, en.kind, en.node, en.element), (1, 2, 3, 1, 5, 6))
        self.assertEqual(en.problems, [])
        labs = dict((a, lab) for a, n, lab in en.spans)
        self.assertEqual(labs[0x10], "entry node id")
        self.assertEqual(labs[0x15], "no reader found")

    def test_timed_entry(self):
        snd = bytearray(event(5, 4))
        snd[0x12:0x16] = b"abc\0"
        snd[0x2a] = 2
        evs = event(3, 0) + bytes(snd) + event(0x2b, 9, struct.pack("<IB", 8, 1))
        f = E.EfxFile(efx(entry_chunk(1, 2, 3, 2, bytes([3, 4, 0, 0]) + evs + bytes(0x34) + bytes(4))))
        self.assertEqual(f.cov.check(), [])
        en = f.chunks[0].entry
        self.assertEqual(en.problems, [])
        self.assertEqual(en.events, [(3, 0), (5, 4), (0x2b, 9)])
        tot = f.cov.totals()
        self.assertEqual(tot["event sound archive name"], 0x18)
        self.assertEqual(tot["unused event slot, no reader"], 0x34)
        lines = E.dump_records(f)
        self.assertTrue(any("archive name=abc" in x for x in lines))

    def test_entry_problems(self):
        def problems(*a):
            return E.EfxFile(efx(entry_chunk(*a))).chunks[0].entry.problems
        self.assertEqual(problems(1, 2, 3, 7, bytes(16)), ["entry kind 7 has no handler"])
        p = problems(1, 2, 3, 1, struct.pack("<HHB", 0x80, 1, 0) + bytes(15))
        self.assertTrue(any("node id 128" in x for x in p))
        p = problems(1, 2, 3, 2, bytes([2, 2, 0, 0]) + event(3, 5) + event(4, 1) + bytes(4))
        self.assertTrue(any("trigger tick 1 before 5" in x for x in p))
        p = problems(1, 2, 3, 2, bytes([3, 2, 0, 0]) + event(3, 0) * 2 + bytes(4))
        self.assertTrue(any("capacity" in x for x in p))
        bad = bytearray(efx(entry_chunk(1, 2, 3, 1, bytes(20))))
        bad[16 + 12 + 2] = 4                                          # header entry index 4, entry says 3
        self.assertTrue(any("header" in x for x in E.EfxFile(bytes(bad)).chunks[0].entry.problems))


class EfxTests(unittest.TestCase):
    def test_full_coverage(self):
        seq = chunk(0xb00, struct.pack("<hBB", 0, 0x51, 2) + struct.pack("<H", 2)
                    + struct.pack("<iiBBhhH", 1, 2, 0, 5, 0, 0, 0) + struct.pack("<iiBBhhH", 0, 0, 1, 0, 0, 0, 0))
        oam = chunk(0xb00, struct.pack("<hBB", 0, 0x5c, 3) + bytes([1, 2]) + bytes(40) + struct.pack("<I", 32) + bytes(32))
        node = chunk(0x800, struct.pack("<HbB", 3, 1, 0) + node_record(3, 1) + struct.pack("<4i", 0, 1, 4, 2), size_word=0x280)
        desc = chunk(0x600, bytes([0, 4, 0, 0]) + bytes(0xa0))
        cmd = chunk(0x610, bytes([4, 0, 0, 0, 0, 0, 3, 1]) + b"\1\2\3")
        ent = chunk(0x620, bytes([4, 0, 0, 0]) + bytes(12) + bytes(16))
        d = efx(texture(5), sprite(5), seq, oam, node, desc, cmd, ent)
        f = E.EfxFile(d)
        self.assertEqual(f.cov.check(), [])
        self.assertNotIn("unknown", f.cov.totals())
        self.assertEqual([c.type for c in f.chunks], [0xb00, 0xb00, 0xb00, 0xb00, 0x800, 0x600, 0x610, 0x620])
        t = f.chunks[0]
        self.assertEqual((t.info["format"], t.info["w"], t.info["h"]), (7, 8, 4))
        self.assertEqual(f.chunks[1].info["textures"], [5])
        self.assertEqual(f.chunks[2].info["entries"][0][:4], (1, 2, 0, 5))
        self.assertEqual(f.chunks[3].info, {"frames": 1, "parts": 2, "graphics": 32})
        tot = f.cov.totals()
        self.assertEqual(tot["curve tables"], 16)
        self.assertEqual(tot["node element capacity"], 2)
        self.assertEqual(f.chunks[4].record.problems, [])
        self.assertEqual(tot["command transform ids"], 3)

    def test_sprite_frame_geometry(self):
        # a 16 x 28 quad over texels (0, 0)-(16, 28) of a 16 x 32 texture,
        # its origin 8 in from the left and on the bottom edge (the world
        # map cursor's frame, c_all_worldmap sprite 5)
        rec = struct.pack("<3i4x3i4x3i4x3i4x", -327, 1146, 0, -327, 0, 0, 327, 0, 0, 327, 1146, 0)
        rec += struct.pack("<8i", 0, 0, 0, 3584, 4096, 3584, 4096, 0) + bytes([16, 16, 16, 16]) + bytes(8)
        rec += bytes([3, 0, 0, 0])
        body = struct.pack("<hBB", 0, 0x50, 1) + struct.pack("<HBBI", 1, 1, 0, 1) + rec + bytes([5])
        f = E.EfxFile(efx(texture(5, w=16, h=8), chunk(0xb00, body)))
        sp = [c for c in f.chunks if c.kind == E.K_SPRITE][0]
        fr = sp.info["frames"][0]
        self.assertEqual((fr["flags"], fr["texture"], fr["rgba"]), (3, 0, (16, 16, 16, 16)))
        self.assertEqual(fr["vertices"][0], (-327, 1146, 0))
        self.assertEqual(E.frame_rect(fr, 16, 32), ((0, 0, 16, 28), (8, 28)))
        self.assertEqual(f.cov.check(), [])
        self.assertEqual(sp.info["records"], [(3, 0)])

    def test_texture_png(self):
        d = efx(texture(1, 4, 2, 2))
        c = E.EfxFile(d).chunks[0]
        w, h, px = E.texture_image(d, c.info)
        self.assertEqual((w, h, len(px)), (4, 2, 32))

    def test_errors(self):
        with self.assertRaises(E.FormatError):
            E.EfxFile(b"EFX0011\0" + bytes(8))
        bad = efx(chunk(0x800, bytes(12)))
        bad = bad[:16] + struct.pack("<i", 0x100) + bad[20:]
        with self.assertRaises(E.FormatError):
            E.EfxFile(bad)
        over = efx(chunk(0xb00, struct.pack("<hBB", 0, 0x51, 0) + struct.pack("<H", 9)))
        with self.assertRaises(E.FormatError):
            E.EfxFile(over)


if __name__ == "__main__":
    unittest.main()
