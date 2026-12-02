#!/usr/bin/env python3
"""FFTA2 character sprites, menu unit images and unit faces.

Mirrors the matched loaders; docs/formats/sprites.md gives the field tables
with the src file:line of every read.

  unit sprites   char/rom/pak/UnitSst.pak entry R (SpriteResource_UpdateLoads.c:83):
                 a binary search tree of 8-byte nodes keyed by
                 anim << 8 | bank << 4 | layer, 0xf0 (palettes) and 0xff (frame
                 table) (PackedResource_FindNode.c), each pointing at a 16-byte
                 aligned entry: u16 decoded size, u16, LZ8 stream
                 (SpriteResource_DecodeArchiveEntry.c). The frame table points
                 into char/rom/pak/UnitCg.pak entry R, where each frame's texels
                 are one LZ8 stream (SpriteResource_UpdateLoads.c:223-234).
  anim table     char/NaUnitAnimTable.bin: u16 size, u16, LZ8 of a resource x
                 animation layer-mask table (SpriteResource_DecodeAnimationTable.c,
                 SpriteResource_HasAnimationLayer.c).
  atl            menu/atl_rom/atl.pak: 16-colour palette, u8, 4bpp 32x40 images
                 (MenuGraphics_PollUnitResourceRead.c, MenuGraphics_CopyUnitImageFromReadBuffer.c).
  face           menu/face_rom/face.pak: UI texture with paired rectangles
                 (UiTextureCacheStorage.c:341-370, UiTexture_DrawPairedRectList.c).
  dst            menu/dst_bin/[LANG/]NAME_dst.bin: the same UI texture layout
                 (UiTexture_GetOrLoad.c:24-29).
  nc             menu/nc_rom/LANG/nc.pak: palette, character/tilemap and
                 sprite-list entries (MenuGraphics_Finish*Load.c).
  icon_anim      menu/icon_rom/icon_anim.pak: three keyframe curves per entry
                 (UnitActorStatusIconKeyedVisualRuntime.c:644-678).

Library (tools/ on sys.path):

  s = ffta2sprite.SpriteSet(fs, r)    # resource r: .sst, .cg, .frames, .anims
  ffta2sprite.AnimTable(fs.read(ANIM_TABLE_PATH)).has_layer(r, a, bank, layer)
  ffta2sprite.UiTexture(data, paired=True)
  ffta2sprite.Atl(data)

CLI:

  ffta2sprite.py check [--rom ROM]           # parse every file; exit 1 on a failure
  ffta2sprite.py list  [--rom ROM]           # one line per unit resource
  ffta2sprite.py info  [--rom ROM] R         # resource R: animations, frames, sizes
  ffta2sprite.py png   [--rom ROM] [--out DIR] [unit|atl|face|dst ...]
                                             # PNG previews (default build/sprites)

PNGs contain game graphics and go under build/ only.
"""

import os
import struct
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ffta2fs  # noqa: E402
import ffta2png  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUTDIR = os.path.join(ROOT, "build", "sprites")

SST_IDX, SST_PAK = "char/rom/rom_idx/UnitSst.rom_idx", "char/rom/pak/UnitSst.pak"
CG_IDX, CG_PAK = "char/rom/rom_idx/UnitCg.rom_idx", "char/rom/pak/UnitCg.pak"
ANIM_TABLE_PATH = "char/NaUnitAnimTable.bin"   # gNaUnitAnimTablePath
ATL_IDX, ATL_PAK = "menu/atl_rom/atl_rom.idx", "menu/atl_rom/atl.pak"
FACE_IDX, FACE_PAK = "menu/face_rom/face_rom.idx", "menu/face_rom/face.pak"

KEY_PALETTE = 0xF0      # SpriteResource_UpdateLoads.c:157
KEY_FRAMES = 0xFF       # SpriteResource_UpdateLoads.c:168
NO_CHILD = 0xFFFF       # PackedResource_FindNode.c:39, :44

# Command opcodes with a reader (SpriteAnimLayer_Update.c:110, :168,
# SpriteAnimLayer_Draw.c:53, SpriteAnim_CollectLayerEvents.c:27).
OP_FRAME, OP_PALETTE, OP_HIDE, OP_EVENT = 1, 5, 6, 8

# Command-table byte 3 -> (hardware texture format, colour 0 transparent),
# SpriteAnimLayer_Draw.c:111-123; palette bytes, SpriteAnim_GetPaletteSize.c.
TEXTURE_FORMAT = {0: (1, False), 1: (6, False), 2: (4, True)}
PALETTE_BYTES = {0: 0x40, 1: 0x10, 2: 0x100}

# UI texture format byte -> hardware format (UiTextureCacheStorage.c:200-209).
UI_HW_FORMAT = {0: 2, 1: 3, 2: 4, 4: 1, 5: 6}


class FormatError(ffta2fs.FormatError):
    pass


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def s16(b, o):
    return struct.unpack_from("<h", b, o)[0]


def lz8(data, off, what):
    try:
        out, used, over = ffta2fs.uncompress_lz8(data[off:])
    except ffta2fs.FormatError as ex:
        raise FormatError("%s: %s" % (what, ex))
    return out, used, over


class Cover(object):
    """Byte accounting: every byte of a file gets one label."""

    def __init__(self, size):
        self.size = size
        self.spans = []

    def add(self, start, end, label):
        if end > start:
            self.spans.append((start, end, label))

    def check(self):
        """[problem strings]: overlaps, gaps, bytes past the end."""
        out, pos = [], 0
        for a, b, lab in sorted(self.spans):
            if a < pos:
                out.append("overlap at 0x%x (%s)" % (a, lab))
            elif a > pos:
                out.append("gap 0x%x-0x%x" % (pos, a))
            pos = max(pos, b)
        if pos > self.size:
            out.append("runs 0x%x past the end" % (pos - self.size))
        elif pos < self.size:
            out.append("gap 0x%x-0x%x at the end" % (pos, self.size))
        return out

    def totals(self):
        c = Counter()
        for a, b, lab in self.spans:
            c[lab] += b - a
        return c


# ------------------------------------------------------------ anim table


class AnimTable(object):
    """char/NaUnitAnimTable.bin. File: u16 decoded size (read,
    SpriteResource_DecodeAnimationTable.c:6), u16 not read, LZ8 at +4
    (:11). Decoded: s16 not read, s16 stride - 1
    (SpriteResource_GetAnimationTableStride.c:4), then rows of STRIDE bytes
    from +4, one per resource; byte 1 + anim of a row holds one bit per
    (bank, layer) at bit layer + 4 * bank (SpriteResource_HasAnimationLayer.c:6-10).
    Row byte 0 has no reader."""

    def __init__(self, data):
        if len(data) < 8:
            raise FormatError("anim table: %d bytes" % len(data))
        self.size = u16(data, 0)
        self.word1 = u16(data, 2)
        self.table, self.used, self.overrun = lz8(data, 4, "anim table")
        self.file_size = len(data)
        if len(self.table) != self.size:
            raise FormatError("anim table: LZ8 gives %d bytes, header %d" % (len(self.table), self.size))
        self.count_word = s16(self.table, 0)
        self.stride = s16(self.table, 2) + 1
        if self.stride <= 1 or (len(self.table) - 4) % self.stride:
            raise FormatError("anim table: %d bytes do not hold rows of %d" % (len(self.table) - 4, self.stride))
        self.rows = (len(self.table) - 4) // self.stride
        self.anims = self.stride - 1

    def row(self, r):
        o = 4 + r * self.stride
        return self.table[o:o + self.stride]

    def mask(self, r, anim):
        return self.table[4 + r * self.stride + anim + 1]

    def has_layer(self, r, anim, bank, layer):
        return bool(self.mask(r, anim) & (1 << (layer + bank * 4)))

    def cover(self):
        c = Cover(self.file_size)
        c.add(0, 4, "header")
        c.add(4, 4 + self.used, "lz8")
        c.add(4 + self.used, self.file_size, "tail")
        return c


# --------------------------------------------------------------- UnitSst


class Node(object):
    __slots__ = ("index", "key", "entry", "greater", "lesser")

    def __init__(self, index, raw):
        self.index = index
        self.key, self.entry, self.greater, self.lesser = struct.unpack("<4H", raw)


class SstEntry(object):
    __slots__ = ("key", "offset", "size", "kind", "data", "used", "overrun")


class SstFile(object):
    """A UnitSst pak entry. Nodes (PackedResource_FindNode.c:24-52):
    u16 key, u16 entry index, u16 greater child, u16 lesser child; the walk
    starts at node 0 and 0xffff ends it. The entry sits at entry index * 16
    from the file start (PackedResource_GetEntry.c:29): u16 decoded size
    (SpriteResource_DecodeArchiveEntry.c:14, :16), u16 kind (not read),
    LZ8 stream at +4 (:15)."""

    def __init__(self, data):
        self.data = data
        self.nodes = self._walk()
        self.by_key = {}
        for n in self.nodes:
            if n.key in self.by_key:
                raise FormatError("sst: key 0x%x twice" % n.key)
            self.by_key[n.key] = n
        self.entries = {}
        for n in self.nodes:
            self.entries[n.key] = self._entry(n)

    def _walk(self):
        d, seen, out, stack = self.data, set(), [], [0]
        while stack:
            i = stack.pop()
            if i in seen:
                raise FormatError("sst: node %d reached twice" % i)
            if 8 * i + 8 > len(d):
                raise FormatError("sst: node %d outside the file" % i)
            seen.add(i)
            n = Node(i, d[8 * i:8 * i + 8])
            out.append(n)
            for c in (n.greater, n.lesser):
                if c != NO_CHILD:
                    stack.append(c)
        out.sort(key=lambda n: n.index)
        if [n.index for n in out] != list(range(len(out))):
            raise FormatError("sst: reachable nodes are not 0..%d" % (len(out) - 1))
        return out

    def find(self, key):
        """PackedResource_FindNode: the game's own walk."""
        n = self.nodes[0] if self.nodes else None
        while n is not None:
            if n.key == key:
                return n
            nxt = n.greater if n.key < key else n.lesser
            n = self.nodes[nxt] if nxt != NO_CHILD else None
        return None

    def in_order_sorted(self):
        out = []

        def walk(i):
            while i != NO_CHILD:
                n = self.nodes[i]
                walk(n.lesser)
                out.append(n.key)
                i = n.greater
        walk(0)
        return out == sorted(out) and len(out) == len(self.nodes)

    def _entry(self, n):
        e = SstEntry()
        e.key, e.offset = n.key, n.entry * 16
        if e.offset + 4 > len(self.data):
            raise FormatError("sst: key 0x%x entry at 0x%x outside the file" % (n.key, e.offset))
        e.size, e.kind = struct.unpack_from("<HH", self.data, e.offset)
        e.data, e.used, e.overrun = lz8(self.data, e.offset + 4, "sst key 0x%x" % n.key)
        if len(e.data) != e.size:
            raise FormatError("sst key 0x%x: LZ8 gives %d bytes, header %d" % (n.key, len(e.data), e.size))
        return e

    def trailer(self):
        """The 8 bytes after the last node: u16 0, u16 file size / 16, u32 0
        in every ROM file (data statistic; no reader)."""
        o = 8 * len(self.nodes)
        return self.data[o:o + 8]

    def cover(self):
        d = self.data
        c = Cover(len(d))
        n = 8 * len(self.nodes)
        c.add(0, n, "nodes")
        c.add(n, min(n + 8, len(d)), "trailer")
        prev = n + 8
        for e in sorted(self.entries.values(), key=lambda e: e.offset):
            if e.offset > prev:
                c.add(prev, e.offset, "pad" if not any(d[prev:e.offset]) else "unknown")
            c.add(e.offset, e.offset + 4, "entry header")
            end = e.offset + 4 + e.used
            c.add(e.offset + 4, end, "lz8")
            prev = end
        if prev < len(d):
            c.add(prev, len(d), "pad" if not any(d[prev:]) else "unknown")
        return c

    def animation_keys(self):
        return sorted(k for k in self.entries if k not in (KEY_PALETTE, KEY_FRAMES))


def split_key(key):
    """anim << 8 | bank << 4 | layer (SpriteResource_UpdateLoads.c:144)."""
    return key >> 8, (key >> 4) & 3, key & 0xF


class Command(object):
    __slots__ = ("index", "raw", "op", "palette", "duration", "z", "flags", "graphics",
                 "event", "x", "y", "word14")

    def __init__(self, index, raw):
        self.index, self.raw = index, raw
        self.op = raw[0]                     # SpriteAnimLayer_Update.c:110
        self.palette = raw[1]                # SpriteAnimLayer_Update.c:169
        self.duration = u16(raw, 2)          # SpriteAnimLayer_Update.c:95-96
        self.z = s16(raw, 4)                 # SpriteAnimLayer_Draw.c:139
        self.flags = raw[6]                  # SpriteAnimLayer_Draw.c:54
        self.graphics = raw[7]               # SpriteAnimLayer_Update.c:114
        self.event = s16(raw, 8)             # SpriteAnim_CollectLayerEvents.c:30
        self.x = s16(raw, 10)                # SpriteAnimLayer_Draw.c:79
        self.y = s16(raw, 12)                # SpriteAnimLayer_Draw.c:80
        self.word14 = u16(raw, 14)           # not read


class Animation(object):
    """Decoded animation entry: s16 command count (SpriteResource_UpdateLoads.c:201),
    u8 alpha reduction (SpriteAnimLayer_Draw.c:56), u8 texture format code
    (SpriteAnimLayer_Draw.c:111, SpriteAnimLayer_Update.c:109), then
    16-byte commands from +4 (SpriteAnimLayer_Update.c:73)."""

    def __init__(self, key, data):
        self.key = key
        self.anim, self.bank, self.layer = split_key(key)
        if len(data) < 4:
            raise FormatError("animation 0x%x: %d bytes" % (key, len(data)))
        self.count = s16(data, 0)
        self.alpha = data[2]
        self.format = data[3]
        if self.count < 0 or 4 + 16 * self.count != len(data):
            raise FormatError("animation 0x%x: %d commands in %d bytes" % (key, self.count, len(data)))
        self.commands = [Command(i, data[4 + 16 * i:20 + 16 * i]) for i in range(self.count)]


class Piece(object):
    __slots__ = ("x", "y", "w", "h")

    def __init__(self, x, y, w, h):
        self.x, self.y, self.w, self.h = x, y, w, h


class Frame(object):
    __slots__ = ("index", "piece_offset", "byte_count", "cg_offset", "pieces")


class FrameTable(object):
    """Decoded key 0xff entry: 8-byte records indexed by graphics id
    (SpriteAnimLayer_Update.c:128): u16 piece-table offset in this table
    (:198), u16 texel byte count (:165-186, SpriteResource_UpdateLoads.c:222-233),
    u32 offset in the UnitCg entry (SpriteResource_UpdateLoads.c:224). A
    piece table is s32 count (SpriteAnimLayer_Draw.c:136) and s16 x, y,
    width, height per piece (:153-226). No code reads the record count; it
    is taken as the first piece-table offset / 8 (data inference)."""

    def __init__(self, data):
        if len(data) < 8:
            raise FormatError("frame table: %d bytes" % len(data))
        self.data = data
        first = u16(data, 0)
        if first % 8 or first == 0 or first > len(data):
            raise FormatError("frame table: first piece offset 0x%x" % first)
        self.frames = []
        for g in range(first // 8):
            f = Frame()
            f.index = g
            f.piece_offset, f.byte_count, f.cg_offset = struct.unpack_from("<HHI", data, 8 * g)
            po = f.piece_offset
            if po + 4 > len(data):
                raise FormatError("frame table: frame %d pieces at 0x%x outside" % (g, po))
            n = struct.unpack_from("<i", data, po)[0]
            if n < 0 or po + 4 + 8 * n > len(data):
                raise FormatError("frame table: frame %d has %d pieces at 0x%x" % (g, n, po))
            f.pieces = [Piece(*struct.unpack_from("<4h", data, po + 4 + 8 * j)) for j in range(n)]
            self.frames.append(f)

    def cover(self):
        c = Cover(len(self.data))
        c.add(0, 8 * len(self.frames), "records")
        seen = set()
        for f in self.frames:
            if f.piece_offset in seen:
                continue
            seen.add(f.piece_offset)
            c.add(f.piece_offset, f.piece_offset + 4 + 8 * len(f.pieces), "pieces")
        return c


class SpriteSet(object):
    """Unit sprite resource R: UnitSst entry R and UnitCg entry R."""

    def __init__(self, fs, r, sst_pak=None, cg_pak=None):
        sst_pak = sst_pak or fs.pak(SST_IDX, SST_PAK)
        cg_pak = cg_pak or fs.pak(CG_IDX, CG_PAK)
        self.index = r
        self.sst = SstFile(sst_pak.read(r))
        ce = cg_pak.entry(r)
        self.cg = cg_pak.read(r)
        self.cg_exact = ce.record.exact_size
        self.cg_pak_pos = ce.offset
        self.cg_pak_size = cg_pak.ref.size
        for k in (KEY_PALETTE, KEY_FRAMES):
            if k not in self.sst.entries:
                raise FormatError("resource %d: no key 0x%x" % (r, k))
        self.palettes = self.sst.entries[KEY_PALETTE].data
        self.frames = FrameTable(self.sst.entries[KEY_FRAMES].data)
        self.anims = dict((k, Animation(k, self.sst.entries[k].data)) for k in self.sst.animation_keys())
        self._texels = {}

    def texels(self, g):
        """Decoded texels of frame G (SpriteResource_UpdateLoads.c:234) and
        the LZ8 stream length."""
        if g not in self._texels:
            f = self.frames.frames[g]
            out, used, over = lz8(self.cg, f.cg_offset, "cg frame %d" % g)
            self._texels[g] = (out, used, over)
        return self._texels[g]

    def cg_cover(self):
        c = Cover(len(self.cg))
        spans = []
        for f in self.frames.frames:
            spans.append((f.cg_offset, f.cg_offset + self.texels(f.index)[1]))
        prev = 0
        for a, b in sorted(set(spans)):
            if a > prev:
                c.add(prev, a, "pad" if a - prev < 4 and not any(self.cg[prev:a]) else "unknown")
            c.add(a, b, "lz8")
            prev = max(prev, b)
        if prev < self.cg_exact:
            gap = self.cg[prev:self.cg_exact]
            c.add(prev, self.cg_exact, "pad" if len(gap) < 4 and not any(gap) else "unknown")
            prev = self.cg_exact
        c.add(prev, len(self.cg), "pak pad")
        return c

    def palette_bytes(self, fmt):
        return PALETTE_BYTES.get(fmt, 0x40)

    def frame_palette(self, g):
        """(palette index, format code) of the first op-1 command that shows
        frame G, or (0, format of any animation)."""
        fmt = None
        for k in sorted(self.anims):
            a = self.anims[k]
            fmt = a.format if fmt is None else fmt
            for c in a.commands:
                if c.op == OP_FRAME and c.graphics == g:
                    return c.palette, a.format
        return 0, fmt or 0


# ------------------------------------------------------------- pixels


def bgr555(c):
    r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
    return (r * 255 + 15) // 31, (g * 255 + 15) // 31, (b * 255 + 15) // 31


def palette_rgb(data, off, count):
    out = []
    for i in range(count):
        o = off + 2 * i
        out.append(bgr555(u16(data, o)) if o + 2 <= len(data) else (0, 0, 0))
    return out


def texel_rgba(b, hw_format, pal, zero_clear):
    """One 8-bit texel -> RGBA by DS GX texture format (hardware fact,
    GBATEK: format 1 A3I5 = index bits 0-4, alpha bits 5-7; format 6
    A5I3 = index bits 0-2, alpha bits 3-7; format 4 = 256-colour index)."""
    if hw_format == 1:
        i, a = b & 31, (b >> 5) * 255 // 7
    elif hw_format == 6:
        i, a = b & 7, (b >> 3) * 255 // 31
    else:
        i, a = b, (0 if (zero_clear and b == 0) else 255)
    r, g, bl = pal[i] if i < len(pal) else (255, 0, 255)
    return bytes((r, g, bl, a))


def png_rgba(w, h, rgba):
    """PNG bytes for RGBA8 pixels (tools/ffta2png.py)."""
    return ffta2png.png_rgba(w, h, rgba)


def frame_image(s, g):
    """(w, h, rgba) of frame G: pieces at their x, y (SpriteAnimLayer_Draw.c:145-218),
    texels row-major, one byte each, piece after piece (:226)."""
    f = s.frames.frames[g]
    tex = s.texels(g)[0]
    pi, fmt = s.frame_palette(g)
    hw, zero = TEXTURE_FORMAT.get(fmt, (1, False))
    ncol = {1: 32, 6: 8, 4: 128}[hw]
    pal = palette_rgb(s.palettes, pi * 16, ncol)   # SpriteAnimLayer_Update.c:203
    if not f.pieces:
        return 1, 1, b"\0\0\0\0"
    x0 = min(p.x for p in f.pieces)
    y0 = min(p.y for p in f.pieces)
    w = max(p.x + p.w for p in f.pieces) - x0
    h = max(p.y + p.h for p in f.pieces) - y0
    img = bytearray(w * h * 4)
    o = 0
    for p in f.pieces:
        for yy in range(p.h):
            for xx in range(p.w):
                b = tex[o] if o < len(tex) else 0
                o += 1
                q = ((p.y - y0 + yy) * w + (p.x - x0 + xx)) * 4
                img[q:q + 4] = texel_rgba(b, hw, pal, zero)
    return w, h, bytes(img)


def sheet(images, cols=8):
    """Lay (w, h, rgba) images out in a grid; returns (w, h, rgba)."""
    if not images:
        return 1, 1, b"\0\0\0\0"
    cw = max(i[0] for i in images)
    ch = max(i[1] for i in images)
    rows = (len(images) + cols - 1) // cols
    W, H = cw * min(cols, len(images)), ch * rows
    out = bytearray(W * H * 4)
    for n, (w, h, px) in enumerate(images):
        ox, oy = (n % cols) * cw, (n // cols) * ch
        for y in range(h):
            q = ((oy + y) * W + ox) * 4
            out[q:q + w * 4] = px[y * w * 4:(y + 1) * w * 4]
    return W, H, bytes(out)


def tiles4_image(data, off, tw, th, pal, zero_clear=True):
    """4bpp 8x8 tiles, row-major TW x TH, low nibble = left pixel."""
    w, h = tw * 8, th * 8
    img = bytearray(w * h * 4)
    for t in range(tw * th):
        tx, ty = (t % tw) * 8, (t // tw) * 8
        for y in range(8):
            for x in range(8):
                b = data[off + t * 32 + y * 4 + x // 2]
                i = (b >> 4) if x & 1 else (b & 15)
                r, g, bl = pal[i]
                q = ((ty + y) * w + tx + x) * 4
                img[q:q + 4] = bytes((r, g, bl, 0 if (zero_clear and i == 0) else 255))
    return w, h, bytes(img)


# ------------------------------------------------------------- atl / face


ATL_PALETTE = 0x20      # MenuGraphics_PollUnitResourceRead.c:10
ATL_COUNT = 0x20        # MenuGraphics_PollUnitResourceRead.c:11 (only with a non-null out)
ATL_IMAGES = 0x21       # MenuGraphics_CopyUnitImageFromReadBuffer.c:7
ATL_IMAGE_BYTES = 0x280  # 20 4bpp tiles; 4 x 5 tilemap, MenuGraphics_BeginUnitBg2ImageLoad.c:29-48


class Atl(object):
    """menu/atl_rom/atl.pak entry: 32-byte palette, u8 image count, then
    0x280-byte 4bpp images. The image count is not used to bound the
    reads: callers ask for images 0-3."""

    def __init__(self, data, exact=None):
        if len(data) < ATL_IMAGES:
            raise FormatError("atl: %d bytes" % len(data))
        self.data = data
        self.exact = len(data) if exact is None else exact
        self.count = data[ATL_COUNT]
        if ATL_IMAGES + self.count * ATL_IMAGE_BYTES > self.exact:
            raise FormatError("atl: %d images do not fit %d bytes" % (self.count, self.exact))

    def cover(self):
        c = Cover(len(self.data))
        c.add(0, ATL_PALETTE, "palette")
        c.add(ATL_COUNT, ATL_IMAGES, "count")
        end = ATL_IMAGES + self.count * ATL_IMAGE_BYTES
        c.add(ATL_IMAGES, end, "images")
        gap = self.data[end:self.exact]
        c.add(end, self.exact, "pad" if len(gap) < 4 and not any(gap) else "unknown")
        c.add(self.exact, len(self.data), "pak pad")
        return c

    def image(self, i):
        pal = palette_rgb(self.data, 0, 16)
        return tiles4_image(self.data, ATL_IMAGES + i * ATL_IMAGE_BYTES, 4, 5, pal)


class UiTexture(object):
    """UI texture (UiTexture_PrepareDataAndQueueUploads,
    UiTextureCacheStorage.c:341-370): u16 palette bytes, u16 width, u16
    height, u8 format, u8 rectangle count (include/ui_texture_cache.h:6-12);
    count 8-byte rectangles (u16 x, y, w, h; :351-358), doubled for faces
    (cache flag 0x20, :343-344, UiTexture_RequestFaceById.c:22); texels at
    8 + 8 * count (:361); palette after the texels (:362)."""

    def __init__(self, data, paired=False, exact=None):
        if len(data) < 8:
            raise FormatError("ui texture: %d bytes" % len(data))
        self.data = data
        self.exact = len(data) if exact is None else exact
        self.palette_bytes, self.width, self.height, self.format, self.count = struct.unpack_from("<HHHBB", data, 0)
        self.hw = UI_HW_FORMAT.get(self.format, 0)
        self.rect_count = self.count * (2 if paired else 1)
        self.rects = [struct.unpack_from("<4H", data, 8 + 8 * i) for i in range(self.rect_count)
                      if 16 + 8 * i <= len(data)]
        self.texel_offset = 8 + 8 * self.rect_count
        n = self.width * self.height       # UiTexture_GetPixelDataSize (UiTextureCacheStorage.c:264-275)
        self.texel_bytes = n >> 2 if self.hw == 2 else n >> 1 if self.hw == 3 else n
        self.palette_offset = self.texel_offset + self.texel_bytes
        if self.palette_offset + self.palette_bytes > self.exact:
            raise FormatError("ui texture: %d + %d palette bytes past %d" % (self.palette_offset, self.palette_bytes, self.exact))

    def cover(self):
        c = Cover(len(self.data))
        c.add(0, 8, "header")
        c.add(8, self.texel_offset, "rects")
        c.add(self.texel_offset, self.palette_offset, "texels")
        end = self.palette_offset + self.palette_bytes
        c.add(self.palette_offset, end, "palette")
        gap = self.data[end:self.exact]
        c.add(end, self.exact, "pad" if len(gap) < 4 and not any(gap) else "unknown")
        c.add(self.exact, len(self.data), "pak pad")
        return c

    def image(self):
        """The whole texture as RGBA (hardware formats 2/3/4 index, 1/6 alpha)."""
        w, h, d = self.width, self.height, self.data
        pal = palette_rgb(d, self.palette_offset, self.palette_bytes // 2)
        img = bytearray(w * h * 4)
        bpp = {2: 2, 3: 4}.get(self.hw, 8)
        for i in range(w * h):
            if bpp == 8:
                b = d[self.texel_offset + i]
                px = texel_rgba(b, self.hw, pal, True)
            else:
                per = 8 // bpp
                b = d[self.texel_offset + i // per]
                v = (b >> ((i % per) * bpp)) & ((1 << bpp) - 1)
                r, g, bl = pal[v] if v < len(pal) else (255, 0, 255)
                px = bytes((r, g, bl, 0 if v == 0 else 255))
            img[i * 4:i * 4 + 4] = px
        return w, h, bytes(img)


# ------------------------------------------------- nc.pak, icon_anim, dst


NC_IDX_FMT, NC_PAK_FMT = "menu/nc_rom/%s/nc_rom.idx", "menu/nc_rom/%s/nc.pak"   # gMenuNcPakPathFmt
ICON_IDX, ICON_PAK = "menu/icon_rom/icon_anim_rom.idx", "menu/icon_rom/icon_anim.pak"
DST_SHARED_FMT = "menu/dst_bin/%s_dst.bin"          # gUiTextureLoadSharedPathFmt
DST_LOCAL_FMT = "menu/dst_bin/%s/%s_dst.bin"        # gUiTextureLoadLocalizedPathFmt
DST_LOCAL_NAMES = 0x0211D03C                        # gUiTextureLocalizedResourceNames, 0x14 pointers
LANGS = ("us", "de", "es", "fr")                    # Language_GetResourceCode


# Entries whose reader one caller fixes: MenuGraphicsSubScreenMenuRuntime.c:155-169.
NC_PROVEN = {0xb: "palette", 0xc: "bg", 0xd: "bg", 0xe: "bg", 0xf: "palette", 0x10: "sprite"}


class NcEntry(object):
    """A menu/nc_rom/<lang>/nc.pak entry. The caller picks the reader:
    palette (MenuGraphics_FinishResourceLoad.c: u32, u32, u32 size, data),
    character or tilemap (MenuGraphics_FinishCharacterLoad.c /
    MenuGraphics_FinishTilemapLoad.c: u32 x3, u32 size, data) or sprite
    (MenuGraphics_FinishSpriteLoad.c: u32 list count; per list u8 sprite
    count + 3 bytes and 20-byte sprites; u32, u32 texel bytes, texels).
    The entry carries no type; KIND is the one layout whose size adds up
    to the exact size (all 88 entries match exactly one)."""

    def __init__(self, data, exact):
        self.data, self.exact = data, exact
        fits = []
        for kind in ("palette", "bg", "sprite"):
            try:
                c = self._cover(kind)
            except (FormatError, struct.error, IndexError):
                continue
            if not c.check() and "unknown" not in c.totals():
                fits.append((kind, c))
        if len(fits) != 1:
            raise FormatError("nc entry fits %s" % ([k for k, _ in fits] or "no layout"))
        self.kind, self.cov = fits[0]

    def _cover(self, kind):
        d, ex = self.data, self.exact
        c = Cover(len(d))
        if kind == "palette":
            n = struct.unpack_from("<I", d, 8)[0]
            c.add(0, 8, "nc header words")
            c.add(8, 12, "nc size")
            c.add(12, 12 + n, "nc palette")
            end = 12 + n
        elif kind == "bg":
            n = struct.unpack_from("<I", d, 12)[0]
            c.add(0, 12, "nc header words")
            c.add(12, 16, "nc size")
            c.add(16, 16 + n, "nc character/tilemap data")
            end = 16 + n
        else:
            lists = struct.unpack_from("<I", d, 0)[0]
            if lists > 0x400:
                raise FormatError("nc sprite: %d lists" % lists)
            c.add(0, 4, "nc list count")
            q = 4
            for _ in range(lists):
                sc = d[q]
                c.add(q, q + 1, "nc sprite count")
                c.add(q + 1, q + 4, "nc list bytes copied, no reader")
                q += 4
                for _ in range(sc):
                    c.add(q, q + 10, "nc sprite fields")
                    c.add(q + 10, q + 11, "unread")
                    c.add(q + 11, q + 14, "nc sprite fields")
                    c.add(q + 14, q + 15, "unread")
                    c.add(q + 15, q + 18, "nc sprite fields")
                    c.add(q + 18, q + 20, "unread")
                    q += 20
            w, n = struct.unpack_from("<II", d, q)
            c.add(q, q + 4, "nc sprite word")
            c.add(q + 4, q + 8, "nc size")
            c.add(q + 8, q + 8 + n, "nc sprite texels")
            end = q + 8 + n
        if end > ex:
            raise FormatError("past the end")
        gap = d[end:ex]
        c.add(end, ex, "pad" if len(gap) < 4 and not any(gap) else "unknown")
        c.add(ex, len(d), "pak pad")
        return c


class CurveFile(object):
    """menu/icon_rom/icon_anim.pak entry: three curves (scale, X offset,
    Y offset; MenuGraphics_ReadKeyedVisualPhaseCurves,
    src/main/UnitActorStatusIconKeyedVisualRuntime.c:673-678). Curve: u8 keyframe
    count, 3 bytes not read, then per keyframe s32 tick (fx12, >> 12) and
    s32 value (src/main/UnitActorStatusIconKeyedVisualRuntime.c:644-669)."""

    def __init__(self, data, exact=None):
        self.data = d = data
        self.exact = len(d) if exact is None else exact
        self.cov = Cover(len(d))
        self.curves = []
        q = 0
        for _ in range(3):
            if q + 4 > self.exact:
                raise FormatError("curve header past the end")
            n = d[q]
            self.cov.add(q, q + 1, "keyframe count")
            self.cov.add(q + 1, q + 4, "unread")
            q += 4
            if q + 8 * n > self.exact:
                raise FormatError("curve keyframes past the end")
            self.curves.append([struct.unpack_from("<ii", d, q + 8 * i) for i in range(n)])
            self.cov.add(q, q + 8 * n, "keyframes")
            q += 8 * n
        gap = d[q:self.exact]
        self.cov.add(q, self.exact, "unread" if any(gap) else "pad")
        self.cov.add(self.exact, len(d), "pak pad")


def dst_local_names(fs):
    a9 = fs.rom.arm9()
    out = []
    for i in range(0x14):
        p = struct.unpack_from("<I", a9, DST_LOCAL_NAMES - 0x02000000 + 4 * i)[0] - 0x02000000
        out.append(a9[p:a9.index(b"\0", p)].decode("ascii"))
    return out


def code_texture_names(fs):
    """[(symbol, name)] for every g*TextureName string in ARM9 and the
    overlays (config/usa/arm9/**/symbols.txt), read from this ROM. These
    are the literal names the code passes to UiTexture_GetOrLoad (for
    example ov009/SaveMenuRuntime.c:409-413, ov003 world map, ov015
    staff roll)."""
    import glob
    import re
    rom = fs.rom
    ovs = {}
    for i in range(rom.ov9_size // 32):
        row = struct.unpack_from("<8I", rom.data, rom.ov9_off + i * 32)
        s, e = rom.fat[row[6]]
        ovs[row[0]] = (row[1], rom.data[s:e])
    files = [os.path.join(ROOT, "config/usa/arm9/symbols.txt")]
    files += sorted(glob.glob(os.path.join(ROOT, "config/usa/arm9/overlays/*/symbols.txt")))
    out = []
    for f in files:
        m = re.search(r"overlays/ov(\d+)/", f)
        base, blob = ovs[int(m.group(1))] if m else (0x02000000, rom.arm9())
        with open(f) as fh:
            for line in fh:
                mm = re.match(r"(g\w*TextureName) kind:\S+ addr:0x([0-9a-f]+)", line)
                if mm:
                    o = int(mm.group(2), 16) - base
                    out.append((mm.group(1), blob[o:blob.index(b"\0", o)].decode("ascii")))
    return out


def ui_texture_fit(d):
    """UiTexture parsed with exact size = len(D) rounded, or None."""
    try:
        t = UiTexture(d, False)
    except FormatError:
        return None
    if t.format not in UI_HW_FORMAT or t.width not in (8, 16, 32, 64, 128, 256, 512, 1024):
        return None
    if not 0 <= len(d) - (t.palette_offset + t.palette_bytes) < 4:
        return None
    return UiTexture(d, False, exact=t.palette_offset + t.palette_bytes)


# ------------------------------------------------------------------ check


def check(fs, out=sys.stdout):
    fails = []
    st = Counter()
    sst_pak, cg_pak = fs.pak(SST_IDX, SST_PAK), fs.pak(CG_IDX, CG_PAK)
    at = AnimTable(fs.read(ANIM_TABLE_PATH))
    tc = at.cover()
    for p in tc.check():
        fails.append("anim table: " + p)
    out.write("anim table: %d bytes -> %d, %d rows x %d animations, s16[0] = %d, word 1 = %d, "
              "row byte 0 values %s; coverage %s\n" % (
                  at.file_size, at.size, at.rows, at.anims, at.count_word, at.word1,
                  dict(sorted(Counter(at.row(r)[0] for r in range(at.rows)).items())),
                  dict(tc.totals())))
    if at.rows != sst_pak.count():
        fails.append("anim table has %d rows, UnitSst %d entries" % (at.rows, sst_pak.count()))
    if sst_pak.count() != cg_pak.count():
        fails.append("UnitSst %d entries, UnitCg %d" % (sst_pak.count(), cg_pak.count()))
    sst_cov, cg_cov, ft_cov = Counter(), Counter(), Counter()
    kinds, ops, fmts, alphas, w14 = Counter(), Counter(), Counter(), Counter(), Counter()
    sizes = Counter()
    n_frames = n_cmds = n_anims = unused_frames = 0
    for r in range(sst_pak.count()):
        try:
            s = SpriteSet(fs, r, sst_pak, cg_pak)
        except FormatError as ex:
            fails.append("resource %d: %s" % (r, ex))
            continue
        sst = s.sst
        if not sst.in_order_sorted():
            fails.append("resource %d: tree is not a search tree" % r)
        for k, e in sst.entries.items():
            if sst.find(k) is None:
                fails.append("resource %d: key 0x%x not found by the game's walk" % (r, k))
            kinds[("anim" if k not in (KEY_PALETTE, KEY_FRAMES) else "0x%x" % k, e.kind)] += 1
            if e.overrun:
                fails.append("resource %d key 0x%x: LZ8 writes %d past the size" % (r, k, e.overrun))
        tr = sst.trailer()
        if len(tr) != 8 or struct.unpack("<HHI", tr) != (0, len(sst.data) // 16, 0):
            st["trailer differs"] += 1
        for p in sst.cover().check():
            fails.append("resource %d sst: %s" % (r, p))
        sst_cov.update(sst.cover().totals())
        # animation table <-> keys (SpriteResource_UpdateLoads.c:143-145)
        for anim in range(at.anims):
            for bank in range(2):
                for layer in range(4):
                    key = anim << 8 | bank << 4 | layer
                    if at.has_layer(r, anim, bank, layer) != (key in sst.entries):
                        fails.append("resource %d: anim table bit for 0x%x disagrees with the tree" % (r, key))
        for k in sst.animation_keys():
            a, b, l = split_key(k)
            if a >= at.anims or b > 1 or l > 3:
                fails.append("resource %d: key 0x%x outside the anim table" % (r, k))
        # frame table
        ft = s.frames
        for p in ft.cover().check():
            fails.append("resource %d frame table: %s" % (r, p))
        ft_cov.update(ft.cover().totals())
        used = set()
        for a in s.anims.values():
            n_anims += 1
            fmts[a.format] += 1
            alphas[a.alpha] += 1
            pb = s.palette_bytes(a.format)
            for c in a.commands:
                n_cmds += 1
                ops[c.op] += 1
                w14[c.word14] += 1
                if c.op == OP_FRAME:
                    used.add(c.graphics)
                    if c.graphics >= len(ft.frames):
                        fails.append("resource %d anim 0x%x: frame %d of %d" % (r, a.key, c.graphics, len(ft.frames)))
                if c.op in (OP_FRAME, OP_PALETTE) and c.palette * 16 + pb > len(s.palettes):
                    fails.append("resource %d anim 0x%x: palette %d past %d bytes" % (r, a.key, c.palette, len(s.palettes)))
            if a.format not in TEXTURE_FORMAT:
                fails.append("resource %d anim 0x%x: format code %d" % (r, a.key, a.format))
        unused_frames += len(ft.frames) - len(used & set(range(len(ft.frames))))
        for f in ft.frames:
            n_frames += 1
            try:
                tex, used_b, over = s.texels(f.index)
            except FormatError as ex:
                fails.append("resource %d: %s" % (r, ex))
                continue
            if len(tex) != f.byte_count:
                fails.append("resource %d frame %d: %d texels, table says %d" % (r, f.index, len(tex), f.byte_count))
            if sum(p.w * p.h for p in f.pieces) != f.byte_count:
                fails.append("resource %d frame %d: pieces hold %d texels, table says %d" % (
                    r, f.index, sum(p.w * p.h for p in f.pieces), f.byte_count))
            if over:
                fails.append("resource %d frame %d: LZ8 writes %d past" % (r, f.index, over))
            if f.cg_offset + used_b > s.cg_exact:
                fails.append("resource %d frame %d: stream ends past the entry" % (r, f.index))
            if f.cg_offset + f.byte_count > len(s.cg):
                st["cg reads past the entry"] += 1
            if s.cg_pak_pos + f.cg_offset + f.byte_count > s.cg_pak_size:
                st["cg reads past the pak"] += 1
            for p in f.pieces:
                sizes["%dx%d" % (p.w, p.h)] += 1
        for p in s.cg_cover().check():
            fails.append("resource %d cg: %s" % (r, p))
        cg_cov.update(s.cg_cover().totals())
    out.write("unit sprites: %d resources, %d animations, %d commands, %d frames (%d shown by no op-1 command)\n"
              % (sst_pak.count(), n_anims, n_cmds, n_frames, unused_frames))
    out.write("  entry kind word (not read): %s\n" % dict(sorted(kinds.items())))
    out.write("  opcodes: %s; format codes: %s; alpha bytes: %s; command word 14 (not read): %s\n" % (
        dict(sorted(ops.items())), dict(sorted(fmts.items())), dict(sorted(alphas.items())),
        dict(w14.most_common(4))))
    out.write("  piece sizes: %s\n" % dict(sizes.most_common()))
    out.write("  UnitSst bytes: %s\n" % dict(sorted(sst_cov.items())))
    out.write("  frame tables (decoded): %s\n" % dict(sorted(ft_cov.items())))
    out.write("  UnitCg bytes: %s\n" % dict(sorted(cg_cov.items())))
    out.write("  trailers differing from (0, size/16, 0): %d; reads of byte_count past the Cg entry: %d, past the pak: %d\n"
              % (st["trailer differs"], st["cg reads past the entry"], st["cg reads past the pak"]))
    # atl
    atl = fs.pak(ATL_IDX, ATL_PAK)
    ac, counts = Counter(), Counter()
    na = 0
    for i in range(atl.count()):
        e = atl.entry(i)
        if e.type:
            continue
        try:
            a = Atl(atl.read(i), e.record.exact_size)
        except FormatError as ex:
            fails.append("atl %d: %s" % (i, ex))
            continue
        na += 1
        counts[a.count] += 1
        for p in a.cover().check():
            fails.append("atl %d: %s" % (i, p))
        ac.update(a.cover().totals())
    out.write("atl: %d files, image counts %s, bytes %s\n" % (na, dict(counts), dict(sorted(ac.items()))))
    # faces
    face = fs.pak(FACE_IDX, FACE_PAK)
    fc, shapes, missing = Counter(), Counter(), 0
    nf = 0
    for i in range(face.count()):
        e = face.entry(i)
        if e.type:
            missing += 1
            continue
        try:
            t = UiTexture(face.read(i), paired=True, exact=e.record.exact_size)
        except FormatError as ex:
            fails.append("face %d: %s" % (i, ex))
            continue
        nf += 1
        shapes["fmt%d pal%d" % (t.format, t.palette_bytes)] += 1
        for p in t.cover().check():
            fails.append("face %d: %s" % (i, p))
        fc.update(t.cover().totals())
        half = t.count
        for j in range(half):
            if t.rects[j][2:] != t.rects[half + j][2:]:
                st["face rect size differs"] += 1
    out.write("faces: %d files (%d missing entries), %s, bytes %s, rect pairs with different sizes: %d\n" % (
        nf, missing, dict(shapes), dict(sorted(fc.items())), st["face rect size differs"]))
    # nc.pak
    ncc, nck = Counter(), Counter()
    for lang in LANGS:
        p = fs.pak(NC_IDX_FMT % lang, NC_PAK_FMT % lang)
        for i in range(p.count()):
            e = p.entry(i)
            if e.type:
                nck["missing"] += 1
                continue
            try:
                n = NcEntry(p.read(i), e.record.exact_size)
            except FormatError as ex:
                fails.append("nc %s %d: %s" % (lang, i, ex))
                continue
            nck[n.kind] += 1
            ncc.update(n.cov.totals())
            want = NC_PROVEN.get(i)
            if want is not None and n.kind != want:
                fails.append("nc %s %d: layout %s, the loader reads it as %s" % (lang, i, n.kind, want))
    out.write("nc: 4 languages, entries by layout %s, bytes %s\n" % (dict(nck), dict(sorted(ncc.items()))))
    # icon_anim
    p = fs.pak(ICON_IDX, ICON_PAK)
    icc, keys = Counter(), Counter()
    for i in range(p.count()):
        e = p.entry(i)
        if e.type:
            continue
        try:
            cf = CurveFile(p.read(i), e.record.exact_size)
        except FormatError as ex:
            fails.append("icon_anim %d: %s" % (i, ex))
            continue
        for pr in cf.cov.check():
            fails.append("icon_anim %d: %s" % (i, pr))
        icc.update(cf.cov.totals())
        keys[tuple(len(c) for c in cf.curves)] += 1
    out.write("icon_anim: %d entries (0-17 opened by the code), keyframe counts %s, bytes %s\n" % (
        p.count(), dict(keys), dict(sorted(icc.items()))))
    # menu/dst_bin UI textures
    dc = Counter()
    for name in dst_local_names(fs):
        for lang in LANGS:
            path = DST_LOCAL_FMT % (lang, name)
            r = fs.pc.resolve(path)
            if r is None:
                fails.append("dst %s: does not resolve" % path)
                continue
            t = ui_texture_fit(fs.pc.entry_bytes(r))
            if t is None:
                fails.append("dst %s (%s): not a UI texture" % (path, r.id))
                continue
            dc.update(t.cover().totals())
            st["dst localized ok"] += 1
    named = set()
    local = set(dst_local_names(fs))
    for name in local:
        for lang in LANGS:
            named.add(fs.pc.resolve(DST_LOCAL_FMT % (lang, name)).id)
    st["dst localized files"] = len(named)
    codenames = code_texture_names(fs)
    shared = sorted(set(n for _, n in codenames if n not in local))
    for name in shared:
        r = fs.pc.resolve(DST_SHARED_FMT % name)
        if r is None or ui_texture_fit(fs.pc.entry_bytes(r)) is None:
            fails.append("dst %s: no UI texture" % (DST_SHARED_FMT % name))
            continue
        named.add(r.id)
    fit = 0
    for ref in fs.pc.entries():
        if ui_texture_fit(fs.pc.entry_bytes(ref)) is not None:
            fit += 1
    out.write("dst: %d localized textures (20 names x 4 languages, %d distinct files) parse, bytes %s;\n"
              "  %d texture-name symbols in the code, %d shared-path names, all resolve to UI textures;\n"
              "  pc.bin files with the UI texture layout: %d, named by the code: %d\n"
              % (st["dst localized ok"], st["dst localized files"], dict(sorted(dc.items())), len(codenames),
                 len(shared), fit, len(named)))
    unknown = sum(c.get("unknown", 0) for c in (sst_cov, cg_cov, ac, fc, ncc, dc))
    out.write("unaccounted bytes: %d\nfailures: %d\n" % (unknown, len(fails)))
    for f in fails[:40]:
        out.write("FAIL %s\n" % f)
    return len(fails) + (1 if unknown else 0)


# -------------------------------------------------------------------- CLI


def unit_sheet(s):
    return sheet([frame_image(s, f.index) for f in s.frames.frames])


def write_pngs(fs, outdir, kinds, put=None):
    """Write previews; PUT(rel, bytes) defaults to writing under OUTDIR.
    Returns the relative paths written."""
    if put is None:
        def put(rel, data):
            p = os.path.join(outdir, rel)
            if not os.path.isdir(os.path.dirname(p)):
                os.makedirs(os.path.dirname(p))
            with open(p, "wb") as f:
                f.write(data)
            return rel
    out = []
    if "unit" in kinds:
        sp, cp = fs.pak(SST_IDX, SST_PAK), fs.pak(CG_IDX, CG_PAK)
        for r in range(sp.count()):
            out.append(put("unit/%03d.png" % r, png_rgba(*unit_sheet(SpriteSet(fs, r, sp, cp)))))
    if "atl" in kinds:
        p = fs.pak(ATL_IDX, ATL_PAK)
        for i in range(p.count()):
            if p.entry(i).type:
                continue
            a = Atl(p.read(i), p.entry(i).record.exact_size)
            out.append(put("atl/%03d.png" % i, png_rgba(*sheet([a.image(j) for j in range(a.count)]))))
    if "face" in kinds:
        p = fs.pak(FACE_IDX, FACE_PAK)
        for i in range(p.count()):
            if p.entry(i).type:
                continue
            t = UiTexture(p.read(i), paired=True, exact=p.entry(i).record.exact_size)
            out.append(put("face/%03d.png" % i, png_rgba(*t.image())))
    if "dst" in kinds:
        for name in dst_local_names(fs):
            for lang in LANGS:
                r = fs.pc.resolve(DST_LOCAL_FMT % (lang, name))
                t = ui_texture_fit(fs.pc.entry_bytes(r)) if r is not None else None
                if t is not None:
                    out.append(put("dst/%s/%s.png" % (lang, name), png_rgba(*t.image())))
    return out


def _args(argv):
    rom, rest, outdir = None, [], OUTDIR
    i = 0
    while i < len(argv):
        if argv[i] == "--rom":
            rom = argv[i + 1]
            i += 2
        elif argv[i] == "--out":
            outdir = argv[i + 1]
            i += 2
        else:
            rest.append(argv[i])
            i += 1
    return rom, outdir, rest


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    cmd = argv[0]
    rom, outdir, rest = _args(argv[1:])
    fs = ffta2fs.open_rom(rom)
    if cmd == "check":
        return 1 if check(fs) else 0
    if cmd == "list":
        sp, cp = fs.pak(SST_IDX, SST_PAK), fs.pak(CG_IDX, CG_PAK)
        for r in range(sp.count()):
            s = SpriteSet(fs, r, sp, cp)
            fm = Counter(a.format for a in s.anims.values())
            print("%3d  animations %3d  frames %3d  palette bytes %4d  formats %s  sst %5d  cg %6d" % (
                r, len(s.anims), len(s.frames.frames), len(s.palettes), dict(fm), len(s.sst.data), len(s.cg)))
        return 0
    if cmd == "info":
        s = SpriteSet(fs, int(rest[0], 0))
        for k in sorted(s.anims):
            a = s.anims[k]
            print("anim %3d bank %d layer %d: format %d alpha %d, %d commands" % (
                a.anim, a.bank, a.layer, a.format, a.alpha, a.count))
            for c in a.commands:
                print("   op %d pal %d dur %3d z %4d flags %d frame %3d event %d x %d y %d" % (
                    c.op, c.palette, c.duration, c.z, c.flags, c.graphics, c.event, c.x, c.y))
        for f in s.frames.frames:
            print("frame %3d: %5d texels at cg 0x%05x, pieces %s" % (
                f.index, f.byte_count, f.cg_offset, " ".join("%d,%d %dx%d" % (p.x, p.y, p.w, p.h) for p in f.pieces)))
        return 0
    if cmd == "png":
        kinds = rest or ["unit", "atl", "face", "dst"]
        n = write_pngs(fs, outdir, kinds)
        print("%d PNGs under %s" % (len(n), outdir))
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main())
