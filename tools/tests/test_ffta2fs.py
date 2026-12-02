import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ffta2fs


def make_nds(files, arm9=b""):
    """A minimal .nds image: header, ARM9 blob, FNT and FAT for FILES
    ({"dir/name": bytes}, one directory level), no overlays."""
    dirs = {}
    for path in sorted(files):
        d, _, name = path.rpartition("/")
        dirs.setdefault(d, []).append(name)
    subdirs = sorted(d for d in dirs if d)
    order = []  # file ids in FNT order
    # Directory 0xF000 is root, 0xF001.. are SUBDIRS.
    tables = []
    root = b""
    for name in dirs.get("", []):
        root += bytes([len(name)]) + name.encode()
        order.append(name)
    for i, d in enumerate(subdirs):
        root += bytes([0x80 | len(d)]) + d.encode() + struct.pack("<H", 0xF001 + i)
    tables.append(root + b"\0")
    firsts = [0]
    for d in subdirs:
        firsts.append(len(order))
        t = b""
        for name in dirs[d]:
            t += bytes([len(name)]) + name.encode()
            order.append(d + "/" + name)
        tables.append(t + b"\0")
    ndirs = len(tables)
    main = b""
    off = ndirs * 8
    for i, t in enumerate(tables):
        parent = ndirs if i == 0 else 0xF000
        main += struct.pack("<IHH", off, firsts[i], parent)
        off += len(t)
    fnt = main + b"".join(tables)
    arm9_off = 0x200
    fnt_off = (arm9_off + len(arm9) + 3) & ~3
    fat_off = (fnt_off + len(fnt) + 3) & ~3
    data_off = fat_off + 8 * len(order)
    blob, fat = b"", b""
    for p in order:
        s = data_off + len(blob)
        blob += files[p]
        fat += struct.pack("<II", s, s + len(files[p]))
        blob += b"\0" * (-len(blob) % 4)
    hdr = bytearray(0x200)
    hdr[0:12] = b"TESTROM\0\0\0\0\0"
    hdr[12:16] = b"TEST"
    struct.pack_into("<4I", hdr, 0x20, arm9_off, 0x02000000, 0x02000000, len(arm9))
    struct.pack_into("<6I", hdr, 0x40, fnt_off, len(fnt), fat_off, len(fat), 0, 0)
    img = bytearray(hdr) + arm9
    img += b"\0" * (fnt_off - len(img)) + fnt
    img += b"\0" * (fat_off - len(img)) + fat + blob
    return bytes(img)


def bucket(off, size, flag=0, third=0):
    """A 9-byte pc.idx bucket with the game's bit layout (OFF in words for a
    one-file bucket, bytes into pc.idx for a list; SIZE in words)."""
    a = flag | (off << 1) | ((size & 0x3F) << 26)
    b = (size >> 6) | (0x1B << 17)
    return struct.pack("<II", a & 0xFFFFFFFF, b) + bytes([third])


def find_name(prefix, slot, mask, suffix=".bin"):
    """A path PREFIX<n>SUFFIX that hashes to SLOT."""
    for n in range(100000):
        p = "%s%d%s" % (prefix, n, suffix)
        if ffta2fs.hash_path(p, mask) == slot:
            return p
    raise AssertionError("no name")


def pak_record(type_, off_words, exact_words=0):
    a = type_ | (off_words << 3) | ((exact_words & 0x1F) << 27)
    return struct.pack("<IH", a, (exact_words >> 5) & 0xFFFF)


class FixtureArchive(object):
    """pc.idx/pc.bin with 16 buckets: one direct file, one list of two,
    an idx/pak pair (three entries, the middle one type 7)."""

    def __init__(self):
        mask = 16
        self.direct = find_name("d/f", 3, mask)
        # Two list names hashing to bucket 5 that differ at position 2.
        self.list_a = find_name("l/a", 5, mask)
        self.list_b = None
        for n in range(100000):
            p = "l/b%d.bin" % n
            if ffta2fs.hash_path(p, mask) == 5:
                self.list_b = p
                break
        # X_rom.idx + X.pak (the sysdata_rom.idx / sysdata.pak pattern).
        for n in range(100000):
            self.idx_name = "p/x%d_rom.idx" % n
            self.pak_name = "p/x%d.pak" % n
            if ffta2fs.hash_path(self.idx_name, mask) == 9 and \
                    ffta2fs.hash_path(self.pak_name, mask) not in (0, 3, 5, 9):
                break
        pak_slot = ffta2fs.hash_path(self.pak_name, mask)
        f_direct = b"DIRECT01" * 2
        f_a = bytes(range(12))
        f_b = b"\xAA" * 8
        e0 = b"E0E0E0E0"            # 8 bytes, stored 8
        e2 = b"E2E2E2E2E2E2" + b"\0" * 4  # 12 bytes + 4 padding
        self.pak_entries = [e0, None, e2[:12]]
        pak = e0 + e2
        pidx = struct.pack("<I", 0)
        pidx += pak_record(0, 0, 2) + pak_record(7, 2) + pak_record(0, 2, 3) + pak_record(7, 6)
        pidx += b"\0" * 4
        self.files = [f_direct, f_a, f_b, pidx, pak]
        offs = []
        bin_ = b""
        for f in self.files:
            offs.append(len(bin_))
            bin_ += f
        self.bin = bin_
        table_end = 8 + 9 * mask
        # List for bucket 5 at table_end: count 2; sub 0 = offset word,
        # key ('a', 2); sub 1 = offset, size, extra words, key ('b', 2).
        lst = bytes([2]) + struct.pack("<I", offs[1] // 4) + b"a\x02\x00"
        lst += struct.pack("<III", offs[2] // 4, len(f_b) // 4, 0) + b"b\x02\x00"
        buckets = [b"\0" * 9] * mask
        buckets[3] = bucket(offs[0] // 4, len(f_direct) // 4)
        buckets[5] = bucket(table_end, len(f_a) // 4, flag=1)
        buckets[9] = bucket(offs[3] // 4, len(pidx) // 4)
        buckets[pak_slot] = bucket(offs[4] // 4, len(pak) // 4)
        self.idx = struct.pack("<II", mask, 0) + b"".join(buckets) + lst + b"\0" * 3
        arm9 = b"\0".join(n.encode() for n in
                          (self.direct, self.list_a, self.list_b, self.idx_name, self.pak_name)) + b"\0"
        self.rom = make_nds({"master/pc.idx": self.idx, "master/pc.bin": self.bin}, arm9)


class HashTests(unittest.TestCase):
    def test_hash(self):
        # 'a'=97, 'b'=98: 97*37 + 98 = 3687; 3687 & 1023 = 615.
        self.assertEqual(ffta2fs.hash_path("ab", 1024), 615)
        self.assertEqual(ffta2fs.hash_path("a", 1024), 97)
        # Signed chars: 0xff counts as -1.
        self.assertEqual(ffta2fs.hash_path(b"\xff\x01", 1 << 31), (-37 + 1) & 0x7FFFFFFF)


class ArchiveTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.fx = FixtureArchive()
        cls.fs = ffta2fs.GameFS(cls.fx.rom)

    def test_nitrofs(self):
        self.assertEqual(sorted(self.fs.rom.files), ["master/pc.bin", "master/pc.idx"])
        self.assertEqual(self.fs.rom.read("master/pc.idx"), self.fx.idx)

    def test_buckets(self):
        pc = self.fs.pc
        self.assertEqual(pc.hash_size, 16)
        kinds = [b.kind for b in pc.buckets]
        self.assertEqual(kinds.count("direct"), 3)
        self.assertEqual(kinds.count("list"), 1)
        self.assertEqual(len(pc.entries()), 5)
        self.assertEqual(pc.list_end, len(self.fx.idx) - 3)

    def test_resolve(self):
        fx, fs = self.fx, self.fs
        self.assertEqual(fs.read(fx.direct), fx.files[0])
        self.assertEqual(fs.read(fx.list_a), fx.files[1])
        self.assertEqual(fs.read(fx.list_b), fx.files[2])
        # Hashes to the list bucket but fails both key tests.
        other = find_name("l/c", 5, 16)
        self.assertIsNone(fs.pc.resolve(other))
        # Empty bucket.
        self.assertIsNone(fs.pc.resolve(find_name("x/e", 0, 16)))

    def test_pak(self):
        fx = self.fx
        pak = self.fs.pak(fx.idx_name, fx.pak_name)
        self.assertEqual(pak.count(), 3)
        self.assertEqual(pak.read(0), fx.pak_entries[0])
        self.assertEqual(len(pak.read(2)), 16)  # stored size, padding included
        self.assertEqual(pak.entry(2).record.exact_size, 12)
        with self.assertRaises(ffta2fs.FormatError):
            pak.read(1)
        self.assertEqual(pak.index.problems(len(fx.files[4])), [])
        self.assertTrue(pak.index.problems(len(fx.files[4]) + 4))
        self.assertEqual(self.fs.paks(), [(fx.idx_name, fx.pak_name)])

    def test_typed_entry_size(self):
        # FileEntry_OpenPacked.c:59: type != 0 size is (next.top + lo) << 7.
        idx = struct.pack("<I", 0x100) + struct.pack("<IH", 1 | (0 << 3), 5) + \
            struct.pack("<IH", 7 | (4 << 3) | (3 << 27), 0)
        e = ffta2fs.PakIndex(idx + b"\0" * 6).entry(0)
        self.assertEqual((e.type, e.size, e.stored), (1, (3 + 5) << 7, 16))


class CompressionTests(unittest.TestCase):
    def test_lz8_known_vector(self):
        # "ABC" then a copy of 6 at distance 3: flags 0b00010000.
        src = struct.pack("<I", 0x10 | (9 << 8)) + bytes([0x10]) + b"ABC" + bytes([(6 - 3) << 4, 2])
        out, used, over = ffta2fs.uncompress_lz8(src)
        self.assertEqual(out, b"ABCABCABC")
        self.assertEqual((used, over), (len(src), 0))

    def test_lz8_overrun(self):
        # Size 4 but the copy writes 3 after one literal: the game writes
        # all of it; the result is cut at size.
        src = struct.pack("<I", 0x10 | (2 << 8)) + bytes([0x40]) + b"Z" + bytes([0x00, 0x00])
        out, used, over = ffta2fs.uncompress_lz8(src)
        self.assertEqual((out, over), (b"ZZ", 2))

    def test_lz8_round_trip(self):
        data = bytes((i * 7) & 0xFF for i in range(300)) + b"xyz" * 40 + bytes(50)
        enc = ffta2fs.compress_lz8(data)
        self.assertLess(len(enc), len(data))
        self.assertEqual(ffta2fs.uncompress_lz8(enc)[0], data)
        self.assertEqual(ffta2fs.decompress(enc, 8)[0], data)
        self.assertEqual(ffta2fs.decompress(enc, 1)[0], data)
        self.assertTrue(ffta2fs.looks_lz8(enc))

    def test_lz8_bad_distance(self):
        src = struct.pack("<I", 0x10 | (4 << 8)) + bytes([0x80, 0x00, 0x05])
        with self.assertRaises(ffta2fs.FormatError):
            ffta2fs.uncompress_lz8(src)

    def test_rl8(self):
        out = ffta2fs.uncompress_rl8(struct.pack("<I", 0x30 | (6 << 8)) + bytes([0x81, 0x55, 0x01]) + b"hi")[0]
        self.assertEqual(out, b"\x55\x55\x55\x55hi")
        self.assertEqual(ffta2fs.decompress(struct.pack("<I", 0x30 | (3 << 8)) + bytes([0x80, 0x01]), 8)[0], b"\x01" * 3)

    def test_unread_types(self):
        with self.assertRaises(ffta2fs.FormatError):
            ffta2fs.decompress(b"\0" * 8, 5)
        with self.assertRaises(ffta2fs.FormatError):
            ffta2fs.decompress(struct.pack("<I", 0x20), 8)


class FormatTests(unittest.TestCase):
    def test_expand(self):
        self.assertEqual(ffta2fs.expand_format("a%02d.bin", [])[:2], ["a00.bin", "a01.bin"])
        self.assertEqual(len(ffta2fs.expand_format("a%4.4d", [])), 10000)
        self.assertEqual(ffta2fs.expand_format("d/%s/%s.x", ["q"]), ["d/q/q.x"])
        self.assertEqual(ffta2fs.expand_format("%m/%d/%y", ["q"]), [])


if __name__ == "__main__":
    unittest.main()
