#!/usr/bin/env python3
"""FFTA2 file layer: read the game's packed files from a user-supplied ROM.

Mirrors the matched loaders; docs/formats/archive.md and compression.md
give the field tables with the src file:line of every read.

  NitroFS        the .nds FNT/FAT, parsed from the ROM image itself.
  pc.idx/pc.bin  master/pc.idx is a hash table of 9-byte buckets keyed by
                 FileEntry_HashPath(path). A bucket is empty, one file, or a
                 list of files told apart by (char, position) tests on the
                 path (FileEntry_ResolvePackedPathInfo).
  idx + pak      a pc.bin file whose index is a second pc.bin file: u32
                 scratch size, then 6-byte records (FileEntry_OpenPacked).
  compression    type 1 LZ8, 2 RL8, 3/4 Huffman, 8 by header nibble
                 (FileEntry_ReadThreadMain).

Library (import with tools/ on sys.path):

  fs = ffta2fs.open_rom()            # default $FFTA2_ROM or <repo>/baserom.nds
  fs.read("system/rom/sysdata.pak")  # a pc.bin file by game path
  fs.pc.entries()                    # every stored file (FileRef: id "S" or "S.J")
  fs.pc.entry_bytes(ref)             # its bytes
  fs.pc.ref("534.1")                 # FileRef by id
  pak = fs.pak("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak")
  pak.count(); pak.entry(n)          # PakEntry: type, offset, size
  pak.read(n)                        # the bytes the game delivers for entry n
  fs.paks()                          # [(idx path, pak path)] the code names,
                                     # each checked against the pak's layout
  fs.names()                         # {ref id: [(path, source)]} candidates

CLI:

  ffta2fs.py info    [--rom ROM]
  ffta2fs.py list    [--rom ROM] [--paks]
  ffta2fs.py cat     [--rom ROM] PATH|ID [N] > out   # raw bytes (pak entry N)
  ffta2fs.py extract [--rom ROM] OUTDIR              # pc/ and pak/ trees
  ffta2fs.py check   [--rom ROM]                     # acceptance counts
"""

import hashlib
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULT_ROM = os.path.join(ROOT, "baserom.nds")
USA_SHA1 = "7ec7646c527be6af87e3c7ab0ed454f952842001"

PC_IDX = "master/pc.idx"
PC_BIN = "master/pc.bin"


class FormatError(Exception):
    pass


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def sha1(data):
    return hashlib.sha1(data).hexdigest()


# ---------------------------------------------------------------- NitroFS


class NitroRom(object):
    """A .nds image: header, ARM9, overlays and the NitroFS file tree."""

    def __init__(self, data):
        if len(data) < 0x200:
            raise FormatError("not an NDS image (too short)")
        self.data = data
        self.title = data[0:12].rstrip(b"\0").decode("ascii", "replace")
        self.gamecode = data[12:16].decode("ascii", "replace")
        self.arm9_off, _, _, self.arm9_size = struct.unpack_from("<4I", data, 0x20)
        (self.fnt_off, self.fnt_size, self.fat_off, self.fat_size,
         self.ov9_off, self.ov9_size) = struct.unpack_from("<6I", data, 0x40)
        if self.fat_off + self.fat_size > len(data) or self.fnt_off + self.fnt_size > len(data):
            raise FormatError("FNT/FAT outside the image")
        self.fat = []
        for i in range(self.fat_size // 8):
            s, e = struct.unpack_from("<II", data, self.fat_off + i * 8)
            if e < s or e > len(data):
                raise FormatError("FAT entry %d out of range" % i)
            self.fat.append((s, e))
        self.files = {}  # path -> file id
        self._walk(0xF000, "", 0)

    def _walk(self, dir_id, prefix, depth):
        if depth > 32:
            raise FormatError("FNT nesting too deep")
        d = self.data
        sub, first = struct.unpack_from("<IH", d, self.fnt_off + (dir_id & 0xFFF) * 8)
        p = self.fnt_off + sub
        fid = first
        while True:
            n = d[p]
            p += 1
            if n == 0:
                break
            name = d[p:p + (n & 0x7F)].decode("ascii")
            p += n & 0x7F
            if n & 0x80:
                child = u16(d, p)
                p += 2
                self._walk(child, prefix + name + "/", depth + 1)
            else:
                self.files[prefix + name] = fid
                fid += 1

    def file_range(self, path):
        s, e = self.fat[self.files[path]]
        return s, e - s

    def read(self, path):
        s, n = self.file_range(path)
        return self.data[s:s + n]

    def arm9(self):
        return self.data[self.arm9_off:self.arm9_off + self.arm9_size]

    def overlays(self):
        """[(overlay id, bytes)] for every ARM9 overlay. Compressed overlays
        (y9 flag bit 24) raise; this ROM has none."""
        out = []
        for i in range(self.ov9_size // 32):
            row = struct.unpack_from("<8I", self.data, self.ov9_off + i * 32)
            if row[7] & 0x01000000:
                raise FormatError("overlay %d is compressed" % row[0])
            s, e = self.fat[row[6]]
            out.append((row[0], self.data[s:e]))
        return out


# ------------------------------------------------------- pc.idx / pc.bin


def hash_path(path, mask):
    """FileEntry_HashPath (src/main/FileEntry_HashPath.c:3-12):
    h = s[0]; h = 37*h + c for each later char (s32, chars signed);
    returns h & (mask - 1)."""
    if isinstance(path, str):
        path = path.encode("latin-1")
    if not path:
        raise ValueError("empty path")
    h = path[0] - 256 if path[0] >= 128 else path[0]
    for c in path[1:]:
        h = (37 * h + (c - 256 if c >= 128 else c)) & 0xFFFFFFFF
    return h & ((mask - 1) & 0xFFFFFFFF)


class FileRef(object):
    """One file in pc.bin. id is "S" for a one-file bucket, "S.J" for
    sub-entry J of list bucket S. offset and size are bytes; extra is the
    third ResolvePackedPathInfo output (FileEntry.c:423-431: nonzero
    selects type 8 and becomes the read size); keys is the (char, pos)
    list a path must pass for a list sub-entry."""

    __slots__ = ("slot", "sub", "offset", "size", "extra", "keys")

    def __init__(self, slot, sub, offset, size, extra, keys):
        self.slot, self.sub = slot, sub
        self.offset, self.size, self.extra, self.keys = offset, size, extra, keys

    @property
    def id(self):
        return "%d" % self.slot if self.sub is None else "%d.%d" % (self.slot, self.sub)

    def matches(self, path):
        """FileEntry.c:370-385: every pair needs pos < len(path)
        and path[pos] == char (a sub-entry with no pairs always matches)."""
        if isinstance(path, str):
            path = path.encode("latin-1")
        for ch, pos in self.keys:
            if not (len(path) > pos and path[pos] == ch):
                return False
        return True

    def __repr__(self):
        return "FileRef(%s, off=0x%x, size=0x%x)" % (self.id, self.offset, self.size)


class Bucket(object):
    __slots__ = ("slot", "kind", "raw", "refs", "pad_bits")

    def __init__(self, slot, kind, raw, refs, pad_bits):
        self.slot, self.kind, self.raw, self.refs, self.pad_bits = slot, kind, raw, refs, pad_bits


class PcArchive(object):
    """master/pc.idx + master/pc.bin. read_bin(offset, n) reads pc.bin."""

    def __init__(self, idx, read_bin, bin_size):
        self.idx = idx
        self.read_bin = read_bin
        self.bin_size = bin_size
        if len(idx) < 8:
            raise FormatError("pc.idx too short")
        # FileEntry.c:157 keeps word 0 as the hash
        # mask argument (FileEntry.c:345).
        self.hash_size = u32(idx, 0)
        if self.hash_size == 0 or self.hash_size & (self.hash_size - 1):
            raise FormatError("pc.idx bucket count %d is not a power of two" % self.hash_size)
        self.header_word1 = u32(idx, 4)
        self.table_end = 8 + self.hash_size * 9
        if self.table_end > len(idx):
            raise FormatError("pc.idx shorter than its bucket table")
        self.list_end = self.table_end
        self.buckets = [self._bucket(i) for i in range(self.hash_size)]
        self._by_id = {}
        for b in self.buckets:
            for r in b.refs:
                self._by_id[r.id] = r

    def _bucket(self, slot):
        # FileEntry.c:342-346: 9 bytes copied over a zeroed L9,
        # read through its bitfields (.c:5-14).
        raw = self.idx[8 + slot * 9:17 + slot * 9]
        a, b = struct.unpack_from("<II", raw)
        flag, off, hi = a & 1, (a >> 1) & 0x1FFFFFF, a >> 26
        f1, pad1, f2 = b & 0x1FFFF, b >> 17, raw[8]
        if raw == b"\0" * 9:
            return Bucket(slot, "empty", raw, [], 0)
        words = (f1 << 6) + hi  # .c:56-58, .c:64-67
        if flag == 0:
            ref = FileRef(slot, None, off << 2, words << 2, f2 << 2, [])
            return Bucket(slot, "direct", raw, [ref], pad1)
        # List bucket, .c:62-108: off is a byte offset into pc.idx.
        idx = self.idx
        if off >= len(idx):
            raise FormatError("bucket %d list at 0x%x outside pc.idx" % (slot, off))
        cnt = idx[off]
        q = off + 1
        refs = []
        try:
            for j in range(cnt):
                v0 = u32(idx, q)
                if j == 0:
                    v, lr = words, f2
                    q += 4
                else:
                    v, lr = u32(idx, q + 4), u32(idx, q + 8)
                    q += 12
                keys = []
                while idx[q] != 0:
                    keys.append((idx[q], idx[q + 1]))
                    q += 2
                q += 1
                refs.append(FileRef(slot, j, v0 << 2, v << 2, lr << 2, keys))
        except (IndexError, struct.error):
            raise FormatError("bucket %d list runs past pc.idx" % slot)
        self.list_end = max(self.list_end, q)
        return Bucket(slot, "list", raw, refs, pad1)

    def resolve(self, path):
        """FileEntry_ResolvePackedPathInfo: the FileRef the game reads for
        PATH, or None for no file. The game differs in how "no file" looks:
        an all-zero bucket has flag 0 and takes the one-file branch
        (FileEntry.c:347-353), giving offset 0, size 0; a list
        bucket with no matching sub-entry leaves the outputs unwritten."""
        b = self.buckets[hash_path(path, self.hash_size)]
        if b.kind == "direct":
            return b.refs[0]
        for r in b.refs:
            if r.matches(path):
                return r
        return None

    def entries(self):
        out = []
        for b in self.buckets:
            out.extend(b.refs)
        return out

    def ref(self, ref_id):
        return self._by_id[ref_id]

    def entry_bytes(self, ref, decode=True):
        """What FileEntry_Alloc + ReadThreadMain deliver: SIZE bytes at
        OFFSET; with extra != 0 the game uses type 8 and reads EXTRA bytes
        (never the case in the USA ROM: ffta2fs.py check)."""
        if ref.offset + ref.size > self.bin_size:
            raise FormatError("%s extends past pc.bin" % ref.id)
        if ref.extra and decode:
            return decompress(self.read_bin(ref.offset, ref.extra), 8)[0]
        return self.read_bin(ref.offset, ref.size)

    def read(self, path, decode=True):
        ref = self.resolve(path)
        if ref is None:
            raise KeyError(path)
        return self.entry_bytes(ref, decode)


# ------------------------------------------------------------- idx + pak


class PakRecord(object):
    """One 6-byte idx record (FileEntry.c:444-450, PackedFileIndexRecordView): type:3,
    off:24, top:5 in the first word; lo:16 in the next two bytes."""

    __slots__ = ("index", "type", "off", "top", "lo", "raw")

    def __init__(self, index, raw):
        a = u32(raw, 0)
        self.index, self.raw = index, raw
        self.type = a & 7
        self.off = (a >> 3) & 0xFFFFFF
        self.top = a >> 27
        self.lo = u16(raw, 4)

    @property
    def exact_size(self):
        """((lo << 5) + top) << 2. Not read by FileEntry_OpenPacked; for
        every type-0 entry in the ROM it is the unpadded file size
        (ffta2fs.py check). Unproven what, if anything, reads it."""
        return ((self.lo << 5) + self.top) << 2


class PakEntry(object):
    __slots__ = ("index", "type", "offset", "size", "stored", "record")

    def __init__(self, index, type_, offset, size, stored, record):
        self.index, self.type, self.offset, self.size = index, type_, offset, size
        self.stored, self.record = stored, record

    def __repr__(self):
        return "PakEntry(%d, type=%d, off=0x%x, size=0x%x)" % (
            self.index, self.type, self.offset, self.size)


class PakIndex(object):
    """An idx file as FileEntry_OpenPacked reads it."""

    def __init__(self, data):
        if len(data) < 16:
            raise FormatError("idx too short")
        self.data = data
        # FileEntry_GetPackedReadScratchSize (FileEntry.c:642-645) returns word 0;
        # FileEntry_QueuePackedAllocatedRead.c:34-38 allocates that much.
        self.scratch = u32(data, 0)
        n = (len(data) - 4) // 6
        self.records = [PakRecord(i, data[4 + i * 6:10 + i * 6]) for i in range(n)]

    def count(self):
        """Entries with a following record (OpenPacked reads c and c+1)."""
        return len(self.records) - 1

    def entry(self, c):
        """FileEntry_OpenPacked (FileEntry.c:454-497) for entry C: offset =
        off << 2 in the pak (FileEntry.c:486), and the size it stores
        (FileEntry.c:479-484):
        type 0 (next.off - off) << 2, else (next.top + lo) << 7. stored is
        (next.off - off) << 2 for every type."""
        if not 0 <= c < self.count():
            raise IndexError(c)
        pa, pb = self.records[c], self.records[c + 1]
        stored = (pb.off - pa.off) << 2
        size = stored if pa.type == 0 else (pb.top + pa.lo) << 7
        return PakEntry(c, pa.type, pa.off << 2, size, stored, pa)

    def problems(self, pak_size):
        """Why this idx is not the index of a pak of PAK_SIZE bytes (empty
        list = consistent): records in offset order, every type-0 entry
        inside the pak, last record at the pak's end."""
        out = []
        if len(self.records) < 2:
            return ["fewer than two records"]
        for a, b in zip(self.records, self.records[1:]):
            if b.off < a.off:
                out.append("record %d offset goes backwards" % b.index)
                break
        if (self.records[-1].off << 2) != pak_size:
            out.append("last record offset 0x%x != pak size 0x%x" % (self.records[-1].off << 2, pak_size))
        return out


class Pak(object):
    def __init__(self, fs, idx_path, pak_path):
        self.fs = fs
        self.idx_path, self.pak_path = idx_path, pak_path
        self.index = PakIndex(fs.read(idx_path))
        self.ref = fs.pc.resolve(pak_path)
        if self.ref is None:
            raise KeyError(pak_path)

    def count(self):
        return self.index.count()

    def entry(self, c):
        return self.index.entry(c)

    def read(self, c, decode=True):
        """The bytes the read thread leaves in the destination buffer
        (FileEntry.c:217-278): type 0, SIZE bytes at the entry; types
        1-4, the decompressed output of the SIZE bytes read into scratch
        (cut at the pak's end). Types 5-7 are read into scratch and never
        reach the destination: FormatError. decode=False returns the
        STORED bytes (up to the next record) for any type."""
        e = self.index.entry(c)
        base = self.ref.offset + e.offset
        if not decode:
            if e.offset + e.stored > self.ref.size:
                raise FormatError("%s entry %d outside the pak" % (self.pak_path, c))
            return self.fs.pc.read_bin(base, e.stored)
        if e.type == 0:
            if e.offset + e.size > self.ref.size:
                raise FormatError("%s entry %d outside the pak" % (self.pak_path, c))
            return self.fs.pc.read_bin(base, e.size)
        if e.type >= 5:
            raise FormatError("%s entry %d has type %d: no file" % (self.pak_path, c, e.type))
        n = min(e.size, self.ref.size - e.offset)
        return decompress(self.fs.pc.read_bin(base, n), e.type)[0]


# ------------------------------------------------------------ compression


TYPE_NAMES = {0: "none", 1: "lz8", 2: "rl8", 3: "huffman", 4: "huffman",
              5: "not-decoded", 6: "not-decoded", 7: "not-decoded", 8: "by-header"}


def uncompress_lz8(src):
    """MI_UncompressLZ8 (src/main/MI_UncompressLZ8.s:6-53). Header u32:
    output size in bits 8-31 (.s:8-9; the type byte is not checked).
    Flag bytes MSB first (.s:18, .s:47); clear = one literal byte
    (.s:20-23), set = two bytes: length (b0 >> 4) + 3, distance
    ((b0 & 15) << 8 | b1) + 1 (.s:26-34). It stops once the remaining
    count is <= 0 (.s:43-50), so a last copy may write past SIZE.
    Returns (out[:size], bytes consumed, bytes written past size)."""
    if len(src) < 4:
        raise FormatError("lz8: no header")
    size = u32(src, 0) >> 8
    out = bytearray()
    p, rem = 4, size
    try:
        while rem > 0:
            flags = src[p]
            p += 1
            for _ in range(8):
                if flags & 0x80:
                    b0, b1 = src[p], src[p + 1]
                    p += 2
                    n = (b0 >> 4) + 3
                    d = ((b0 & 0xF) << 8 | b1) + 1
                    if d > len(out):
                        raise FormatError("lz8: distance %d at output %d" % (d, len(out)))
                    for _ in range(n):
                        out.append(out[-d])
                    rem -= n
                else:
                    out.append(src[p])
                    p += 1
                    rem -= 1
                if rem <= 0:
                    break
                flags = (flags << 1) & 0xFF
    except IndexError:
        raise FormatError("lz8: input ends at %d with %d bytes to go" % (p, rem))
    return bytes(out[:size]), p, len(out) - size


def compress_lz8(data):
    """A valid MI_UncompressLZ8 stream for DATA (greedy, window 4096,
    lengths 3-18). For tests and repacking; not the game's encoder, so
    its output need not match ROM bytes."""
    out = bytearray(struct.pack("<I", 0x10 | (len(data) << 8)))
    i, n = 0, len(data)
    while i < n:
        flag_pos = len(out)
        out.append(0)
        flags = 0
        for bit in range(8):
            if i >= n:
                break
            best_len, best_d = 0, 0
            for d in range(1, min(i, 4096) + 1):
                k = 0
                while k < 18 and i + k < n and data[i + k] == data[i + k - d]:
                    k += 1
                if k > best_len:
                    best_len, best_d = k, d
                    if k == 18:
                        break
            if best_len >= 3:
                flags |= 0x80 >> bit
                out.append(((best_len - 3) << 4) | ((best_d - 1) >> 8))
                out.append((best_d - 1) & 0xFF)
                i += best_len
            else:
                out.append(data[i])
                i += 1
        out[flag_pos] = flags
    return bytes(out)


def uncompress_rl8(src):
    """MI_UncompressRL8 (src/main/MI_UncompressRL8.s:6-38). Header u32 size
    in bits 8-31. Flag byte: bit 7 set = (flag & 0x7f) + 3 copies of the
    next byte (.s:27-34); clear = (flag & 0x7f) + 1 literal bytes
    (.s:17-24). Returns (out[:size], consumed, overrun)."""
    if len(src) < 4:
        raise FormatError("rl8: no header")
    size = u32(src, 0) >> 8
    out = bytearray()
    p = 4
    try:
        while len(out) < size:
            f = src[p]
            p += 1
            if f & 0x80:
                out.extend(src[p:p + 1] * ((f & 0x7F) + 3))
                p += 1
            else:
                k = (f & 0x7F) + 1
                if p + k > len(src):
                    raise IndexError
                out.extend(src[p:p + k])
                p += k
    except IndexError:
        raise FormatError("rl8: input ends at %d" % p)
    return bytes(out[:size]), p, len(out) - size


def uncompress_huffman(src):
    raise FormatError("Huffman (MI_UncompressHuffman) is not implemented: "
                      "no file in the USA ROM is stored with it")


def decompress(data, type_):
    """FileEntry.c:245-276. Returns (bytes, consumed,
    overrun). Type 8 picks by header byte & 0xf0 (.c:93); with no case
    the data is left as read."""
    if type_ == 0:
        return bytes(data), len(data), 0
    if type_ == 8:
        k = data[0] & 0xF0 if data else 0
        if k == 0x10:
            return uncompress_lz8(data)
        if k == 0x20:
            return uncompress_huffman(data)
        if k == 0x30:
            return uncompress_rl8(data)
        return bytes(data), len(data), 0
    if type_ == 1:
        return uncompress_lz8(data)
    if type_ == 2:
        return uncompress_rl8(data)
    if type_ in (3, 4):
        return uncompress_huffman(data)
    raise FormatError("type %d is read but not decompressed" % type_)


def looks_lz8(data):
    """Content test for the manifest: header byte 0x10, a size in bits
    8-31, and a stream that decodes inside DATA. Not something the loaders
    check; files the code decompresses itself (SpriteResource_*) are
    found this way."""
    if len(data) < 8 or data[0] != 0x10:
        return False
    size = u32(data, 0) >> 8
    if size == 0 or size > 0x400000:
        return False
    try:
        _, used, _ = uncompress_lz8(data)
    except FormatError:
        return False
    return used <= len(data)


# ---------------------------------------------------------- path names


_PATH_RE = re.compile(rb"[A-Za-z0-9_%./-]{3,120}\x00")
_TOKEN_RE = re.compile(rb"(?<![A-Za-z0-9_])[A-Za-z0-9_]{1,24}\x00")
_CONV_RE = re.compile(r"%(0?)(\d*)(?:\.(\d+))?([dux])")
_ANY_CONV_RE = re.compile(r"%[-0-9.]*[a-zA-Z]")


def expand_format(fmt, tokens):
    """Expansions of one printf path pattern: integer conversions over
    0..10**width - 1 (width 0 or 1 counts as 2), %s over TOKENS. At most
    two conversions; two %s take the same token."""
    convs = list(_ANY_CONV_RE.finditer(fmt))
    if not convs or len(convs) > 2:
        return []
    choices = []
    for m in convs:
        t = m.group(0)
        if t == "%s":
            choices.append(sorted(tokens))
            continue
        c = _CONV_RE.fullmatch(t)
        if not c:
            return []
        width = int(c.group(3) or c.group(2) or 0)
        hi = 10 ** max(2, min(width, 4))
        choices.append([t % v for v in range(hi)])

    def fill(vals):
        s, last = "", 0
        for m, v in zip(convs, vals):
            s += fmt[last:m.start()] + v
            last = m.end()
        return s + fmt[last:]

    if len(convs) == 1:
        return [fill([v]) for v in choices[0]]
    if convs[0].group(0) == "%s" and convs[1].group(0) == "%s":
        return [fill([v, v]) for v in choices[0]]
    return [fill([v, w]) for v in choices[0] for w in choices[1]]


# ------------------------------------------------------------- the ROM


class GameFS(object):
    def __init__(self, rom_data):
        self.rom = NitroRom(rom_data)
        if PC_IDX not in self.rom.files or PC_BIN not in self.rom.files:
            raise FormatError("ROM has no %s / %s" % (PC_IDX, PC_BIN))
        boff, bsize = self.rom.file_range(PC_BIN)
        data = self.rom.data

        def read_bin(off, n):
            if off < 0 or n < 0 or off + n > bsize:
                raise FormatError("pc.bin read 0x%x+0x%x out of range" % (off, n))
            return data[boff + off:boff + off + n]

        self.pc = PcArchive(self.rom.read(PC_IDX), read_bin, bsize)
        self._names = None
        self._paks = None

    def read(self, path, decode=True):
        """A pc.bin file by game path (FileEntry_Alloc/FileEntry_Open)."""
        return self.pc.read(path, decode)

    def pak(self, idx_path, pak_path):
        return Pak(self, idx_path, pak_path)

    def code_strings(self):
        """(paths, tokens): NUL-terminated path-like strings and identifier
        tokens in ARM9 and every overlay of this ROM."""
        blobs = [self.rom.arm9()] + [b for _, b in self.rom.overlays()]
        paths, tokens = set(), set()
        for b in blobs:
            for m in _PATH_RE.finditer(b):
                s = m.group(0)[:-1].decode("ascii")
                if "/" in s:
                    paths.add(s)
            for m in _TOKEN_RE.finditer(b):
                tokens.add(m.group(0)[:-1].decode("ascii"))
        return paths, tokens

    def names(self):
        """{ref id: [(path, source)]}: path strings from the code (source
        "literal") and their printf expansions ("format") that resolve to
        that ref. Candidates, not proof: the hash has 10 bits, so a direct
        bucket takes any string that hashes to it, and a list sub-entry
        checks one character. paks() confirms idx/pak names by layout."""
        if self._names is not None:
            return self._names
        paths, tokens = self.code_strings()
        found = {}
        for p in sorted(paths):
            srcs = [(p, "literal")] if "%" not in p else [(q, "format") for q in expand_format(p, tokens)]
            for q, src in srcs:
                r = self.pc.resolve(q)
                if r is not None:
                    found.setdefault(r.id, []).append((q, src))
        self._names = found
        return found

    def paks(self):
        """[(idx path, pak path)]: idx/pak name pairs (X_rom.idx + X.pak,
        X_rom_N.idx + X_N.pak, X_rom/X_rom.idx + X_rom/X.pak,
        rom_idx/X.rom_idx + pak/X.pak, X.idx + X.dat; the pairs the
        loaders pass together, docs/formats/archive.md) where the idx's
        records tile the pak exactly (PakIndex.problems is empty)."""
        if self._paks is not None:
            return self._paks
        names, literal = set(), set()
        for lst in self.names().values():
            names.update(p for p, _ in lst)
            literal.update(p for p, s in lst if s == "literal")
        out, seen = [], set()
        # Literal names first: a format expansion that lands on a pair a
        # literal name already took is a hash collision, not a second pak.
        for p in sorted(names, key=lambda p: (p not in literal, p)):
            cands = []
            m = re.match(r"^(.*)_rom(_\d+)?\.idx$", p)
            if m:
                cands.append(m.group(1) + (m.group(2) or "") + ".pak")
            m = re.match(r"^(.*/)([^/]+)_rom\.idx$", p)
            if m:
                cands.append(m.group(1) + m.group(2) + ".pak")
            m = re.match(r"^(.*)/rom_idx/([^/]+)\.rom_idx$", p)
            if m:
                cands.append(m.group(1) + "/pak/" + m.group(2) + ".pak")
            m = re.match(r"^(.*)\.idx$", p)
            if m:
                cands.append(m.group(1) + ".dat")
            for c in cands:
                rp = self.pc.resolve(c)
                if rp is None or c not in names:
                    continue
                try:
                    pi = PakIndex(self.pc.read(p))
                except FormatError:
                    continue
                if not pi.problems(rp.size):
                    key = (self.pc.resolve(p).id, rp.id)
                    if key not in seen:
                        seen.add(key)
                        out.append((p, c))
                    break
        out.sort()
        self._paks = out
        return out


def open_rom(path=None, check_sha1=False):
    """GameFS for PATH (default $FFTA2_ROM, else <repo>/baserom.nds)."""
    path = path or os.environ.get("FFTA2_ROM") or DEFAULT_ROM
    with open(path, "rb") as f:
        data = f.read()
    if check_sha1 and sha1(data) != USA_SHA1:
        raise FormatError("%s is not FFTA2 USA (SHA-1 %s, want %s)" % (path, sha1(data), USA_SHA1))
    return GameFS(data)


# -------------------------------------------------------------- checks


def check(fs, out=sys.stdout):
    """Acceptance checks; returns the number of failures."""
    fails = []
    pc = fs.pc
    w = out.write
    kinds = {}
    for b in pc.buckets:
        kinds[b.kind] = kinds.get(b.kind, 0) + 1
    refs = pc.entries()
    subs = [r for r in refs if r.sub is not None]
    w("rom: %s %s, %d NitroFS files\n" % (fs.rom.title, fs.rom.gamecode, len(fs.rom.files)))
    w("pc.idx: %d buckets: %d empty, %d one-file, %d list (%d sub-entries); %d files\n" % (
        pc.hash_size, kinds.get("empty", 0), kinds.get("direct", 0), kinds.get("list", 0),
        len(subs), len(refs)))
    w("pc.idx: header word 1 = %d; bucket bits 49-63 values %s; list area ends 0x%x of 0x%x\n" % (
        pc.header_word1, sorted(set(b.pad_bits for b in pc.buckets if b.kind != "empty")),
        pc.list_end, len(pc.idx)))
    keyed = {}
    for r in subs:
        keyed[len(r.keys)] = keyed.get(len(r.keys), 0) + 1
    w("pc.idx: (char, pos) pairs per sub-entry: %s\n" % sorted(keyed.items()))
    extra = [r for r in refs if r.extra]
    w("pc.idx: files with nonzero third word (type 8, compressed): %d\n" % len(extra))
    bad = [r for r in refs if r.offset + r.size > pc.bin_size]
    if bad:
        fails.append("%d files outside pc.bin" % len(bad))
    # Tiling of pc.bin.
    pos, gaps, gap_bytes, overlaps = 0, 0, 0, 0
    for r in sorted(refs, key=lambda r: (r.offset, r.size)):
        if r.offset < pos:
            overlaps += 1
        elif r.offset > pos:
            gaps += 1
            gap_bytes += r.offset - pos
        pos = max(pos, r.offset + r.size)
    w("pc.bin: %d bytes; files cover to 0x%x with %d gaps (%d bytes), %d overlaps\n" % (
        pc.bin_size, pos, gaps, gap_bytes, overlaps))
    if overlaps:
        fails.append("pc.bin overlaps")
    total = 0
    for r in refs:
        total += len(pc.entry_bytes(r))
    w("pc.bin: read %d files, %d bytes\n" % (len(refs), total))
    # Same lookup as the game for every sub-entry: its own keys resolve to it.
    # Paks.
    pairs = fs.paks()
    n_ent = n_null = n_bytes = n_exact = 0
    types = {}
    for ip, pp in pairs:
        pak = fs.pak(ip, pp)
        probs = pak.index.problems(pak.ref.size)
        if probs:
            fails.append("%s: %s" % (ip, "; ".join(probs)))
        if pak.index.scratch:
            w("  %s: scratch size %d\n" % (ip, pak.index.scratch))
        for c in range(pak.count()):
            e = pak.entry(c)
            types[e.type] = types.get(e.type, 0) + 1
            if e.type == 0:
                n_ent += 1
                n_bytes += len(pak.read(c))
                x = e.record.exact_size
                if x <= e.size and e.size - x < 32:
                    n_exact += 1
            elif e.type >= 5:
                n_null += 1
            else:
                n_ent += 1
                n_bytes += len(pak.read(c))
    w("paks: %d idx/pak pairs; %d entries (%s by type); %d read, %d bytes; %d type>=5 (no file)\n" % (
        len(pairs), sum(types.values()), sorted(types.items()), n_ent, n_bytes, n_null))
    w("paks: type-0 entries whose ((lo << 5) + top) << 2 is the size less <32 bytes of padding: %d of %d\n" % (
        n_exact, types.get(0, 0)))
    # Name-free sweep: every pc.bin file that reads as an idx (first record
    # at 0, offsets in order, last offset = the size of another file).
    by_size = {}
    for r in refs:
        by_size.setdefault(r.size, []).append(r)
    named = set((pc.resolve(i).id, pc.resolve(p).id) for i, p in pairs)
    sweep = set()
    for r in refs:
        if r.size < 16:
            continue
        pi = PakIndex(pc.entry_bytes(r))
        offs = [x.off for x in pi.records]
        if offs[0] != 0 or offs[-1] == 0 or any(b < a for a, b in zip(offs, offs[1:])):
            continue
        for q in by_size.get(offs[-1] << 2, []):
            if q.id != r.id:
                sweep.add((r.id, q.id))
    w("paks: name-free sweep finds %d idx/pak layouts; %d of them named\n" % (len(sweep), len(sweep & named)))
    if sweep - named:
        fails.append("unnamed idx/pak layouts: %s" % sorted(sweep - named))
    named = fs.names()
    lit = sum(1 for v in named.values() if any(s == "literal" for _, s in v))
    w("names: %d of %d files have a candidate path (%d from a literal string)\n" % (len(named), len(refs), lit))
    for f in fails:
        w("FAIL %s\n" % f)
    w("%s\n" % ("OK" if not fails else "%d failures" % len(fails)))
    return len(fails)


# ----------------------------------------------------------------- CLI


def _lookup(fs, key):
    if re.match(r"^\d+(\.\d+)?$", key):
        return fs.pc.ref(key)
    r = fs.pc.resolve(key)
    if r is None:
        raise KeyError(key)
    return r


def _pak_for(fs, path):
    for ip, pp in fs.paks():
        if path in (ip, pp):
            return fs.pak(ip, pp)
    raise KeyError("no idx/pak pair for %s" % path)


def extract(fs, outdir, out=sys.stdout):
    """OUTDIR/pc/<id>.bin for every pc.bin file, OUTDIR/pak/<pak path>/
    <NNNN>.bin for every pak entry the game can read, OUTDIR/index.tsv.
    Rewrites only files whose bytes differ."""
    n = 0

    def put(path, data):
        d = os.path.dirname(path)
        if not os.path.isdir(d):
            os.makedirs(d)
        if os.path.exists(path):
            with open(path, "rb") as f:
                if f.read() == data:
                    return
        with open(path, "wb") as f:
            f.write(data)

    names = fs.names()
    rows = ["id\toffset\tsize\tnames"]
    for r in fs.pc.entries():
        put(os.path.join(outdir, "pc", r.id + ".bin"), fs.pc.entry_bytes(r))
        rows.append("%s\t0x%x\t%d\t%s" % (r.id, r.offset, r.size, ",".join(p for p, _ in names.get(r.id, []))))
        n += 1
    for ip, pp in fs.paks():
        pak = fs.pak(ip, pp)
        for c in range(pak.count()):
            if pak.entry(c).type >= 5:
                continue
            put(os.path.join(outdir, "pak", pp, "%04d.bin" % c), pak.read(c))
            n += 1
    put(os.path.join(outdir, "index.tsv"), ("\n".join(rows) + "\n").encode())
    out.write("%d files under %s\n" % (n, outdir))


def main(argv=None):
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--rom", default=None, help="ROM image (default $FFTA2_ROM or baserom.nds)")
    sub = ap.add_subparsers(dest="cmd")
    sub.add_parser("info")
    p = sub.add_parser("list")
    p.add_argument("--paks", action="store_true", help="list idx/pak pairs and their entries")
    p = sub.add_parser("cat")
    p.add_argument("key", help="game path or file id (S or S.J)")
    p.add_argument("n", nargs="?", type=int, help="pak entry (KEY is the idx or pak path)")
    p.add_argument("--raw", action="store_true", help="stored bytes, no decompression")
    p = sub.add_parser("extract")
    p.add_argument("outdir")
    sub.add_parser("check")
    a = ap.parse_args(argv)
    if not a.cmd:
        ap.print_help()
        return 2
    fs = open_rom(a.rom)
    if a.cmd == "info":
        pc = fs.pc
        print("rom %s %s sha1 %s" % (fs.rom.title, fs.rom.gamecode, sha1(fs.rom.data)))
        print("pc.idx %d buckets, %d files; pc.bin %d bytes" % (pc.hash_size, len(pc.entries()), pc.bin_size))
        print("idx/pak pairs %d" % len(fs.paks()))
        return 0
    if a.cmd == "list":
        if a.paks:
            for ip, pp in fs.paks():
                pak = fs.pak(ip, pp)
                print("%s\t%s\t%d entries\tpak %s at 0x%x" % (ip, pp, pak.count(), pak.ref.id, pak.ref.offset))
                for c in range(pak.count()):
                    e = pak.entry(c)
                    print("  %d\ttype %d\t0x%x\t%d" % (c, e.type, e.offset, e.size))
            return 0
        names = fs.names()
        for r in fs.pc.entries():
            print("%s\t0x%08x\t%d\t%s" % (r.id, r.offset, r.size, " ".join(p for p, _ in names.get(r.id, []))))
        return 0
    if a.cmd == "cat":
        if a.n is not None:
            data = _pak_for(fs, a.key).read(a.n, decode=not a.raw)
        else:
            data = fs.pc.entry_bytes(_lookup(fs, a.key), decode=not a.raw)
        out = getattr(sys.stdout, "buffer", sys.stdout)
        out.write(data)
        return 0
    if a.cmd == "extract":
        extract(fs, a.outdir)
        return 0
    if a.cmd == "check":
        return 1 if check(fs) else 0
    return 2


if __name__ == "__main__":
    sys.exit(main())
