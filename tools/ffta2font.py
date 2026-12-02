#!/usr/bin/env python3
"""FFTA2 font: glyph images, widths, palettes and the character list.

Mirrors the matched loaders; docs/formats/font.md gives the field tables
with the src file:line of every read. text.md documents the encoding.

  menu/font/UseMoji_image.bin   u16 glyph count, u32 record offset per glyph
                                (unaligned), records: u8 size, u8 blank-row
                                nibbles, u16 width index, 2bpp 16-pixel rows
                                (Text_CopyEncodedGlyph.c)
  menu/font/FontWidthTable.bin  width in pixels at index + 2
                                (MsgGroupEventMessageRuntime.c:510)
  menu/font/fontpalette.bin     u8 count, count x 16 BGR555 colours
                                (Text_InitFontResources.c:51-63)
  menu/font/UseMoji_table.bin   loaded (Text_LoadFontCharacterTable.c); no
                                code reads it

Library (tools/ on sys.path):

  f = ffta2font.Font(fs)
  f.glyph(b)        # 16 rows of 16 colour values (0-3) for glyph byte b
  f.width(b)        # advance in pixels (EventMessage_GetTokenAdvance)

CLI:

  ffta2font.py check [--rom ROM]      # parse the four files; exit 1 on a failure
  ffta2font.py crosscheck [--rom ROM] # UseMoji_table.bin vs code-proven characters
  ffta2font.py info  [--rom ROM]      # per glyph: record, rows, width
  ffta2font.py png   [--rom ROM] [--out FILE]   # glyph sheet (default build/font/glyphs.png)

Output contains game graphics and goes under build/ only.
"""

import os
import struct
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ffta2fs  # noqa: E402
import ffta2sprite  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUTFILE = os.path.join(ROOT, "build", "font", "glyphs.png")

IMAGE_PATH = "menu/font/UseMoji_image.bin"      # gFontUseMojiImagePath
TABLE_PATH = "menu/font/UseMoji_table.bin"      # gFontUseMojiTablePath
WIDTH_PATH = "menu/font/FontWidthTable.bin"     # gFontWidthTablePath
PALETTE_PATH = "menu/font/fontpalette.bin"      # gFontPalettePath

CELL = 16           # 16x16 cell: Text_CopyEncodedGlyphToTiles.c:13 (w = h = 0x10)
ROW_BYTES = 4       # 16 pixels at 2 bpp (Graphics_ConvertIndexedImageToTiles.c:35, b = 2)
CELL_BYTES = 0x40   # Text_CopyEncodedGlyphToTiles.c:12


class FormatError(ffta2fs.FormatError):
    pass


class Glyph(object):
    __slots__ = ("byte", "offset", "size", "top", "bottom", "width_index", "blank")


class GlyphImages(object):
    """UseMoji_image.bin. u16 count at 0 (Text_LoadFontGlyphImages.c:15,
    the glyph limit of Text_GetEncodedGlyphLimit). Glyph byte b (1..count)
    takes the u32 at 2 + 4 * (b - 1) as its record offset
    (Text_CopyEncodedGlyph.c:22). Record: u8 size (:23); u8 nibbles,
    high = blank rows above, low = blank rows below, both 0xf = blank cell
    (:24-31); u16 width index (MsgGroupEventMessageRuntime.c:510); size - 4
    bytes of rows (:27, :39)."""

    def __init__(self, data):
        if len(data) < 2:
            raise FormatError("glyph images: %d bytes" % len(data))
        self.data = data
        self.count = struct.unpack_from("<H", data, 0)[0]
        if 2 + 4 * self.count > len(data):
            raise FormatError("glyph images: %d offsets do not fit" % self.count)
        self.glyphs = []
        for i in range(self.count):
            g = Glyph()
            g.byte = i + 1
            g.offset = struct.unpack_from("<I", data, 2 + 4 * i)[0]
            if g.offset + 4 > len(data):
                raise FormatError("glyph 0x%02x: record at 0x%x outside the file" % (g.byte, g.offset))
            g.size = data[g.offset]
            pad = data[g.offset + 1]
            g.top, g.bottom = pad >> 4, pad & 15
            g.width_index = struct.unpack_from("<H", data, g.offset + 2)[0]
            g.blank = g.top == 15 and g.bottom == 15
            if g.size < 4 or g.offset + g.size > len(data):
                raise FormatError("glyph 0x%02x: record size %d at 0x%x" % (g.byte, g.size, g.offset))
            self.glyphs.append(g)

    def rows(self, b):
        """The 0x40-byte cell Text_CopyEncodedGlyph builds for glyph byte B."""
        if b == 0:
            return bytes(CELL_BYTES)
        g = self.glyphs[b - 1]
        if g.blank:
            return bytes(CELL_BYTES)
        body = self.data[g.offset + 4:g.offset + g.size]
        cell = bytes(4 * g.top) + body + bytes(4 * g.bottom)
        return (cell + bytes(CELL_BYTES))[:CELL_BYTES]

    def problems(self):
        out = []
        for g in self.glyphs:
            if g.blank:
                continue
            body = g.size - 4
            if body % ROW_BYTES:
                out.append("glyph 0x%02x: %d data bytes are not whole rows" % (g.byte, body))
            elif 4 * g.top + body + 4 * g.bottom != CELL_BYTES:
                out.append("glyph 0x%02x: %d + %d + %d rows != 16" % (g.byte, g.top, body // 4, g.bottom))
        return out

    def cover(self):
        c = ffta2sprite.Cover(len(self.data))
        c.add(0, 2, "count")
        c.add(2, 2 + 4 * self.count, "offsets")
        prev = 2 + 4 * self.count
        for g in sorted(self.glyphs, key=lambda g: g.offset):
            if g.offset > prev:
                c.add(prev, g.offset, "pad" if not any(self.data[prev:g.offset]) else "unknown")
            c.add(g.offset, g.offset + 4, "record header")
            c.add(g.offset + 4, g.offset + g.size, "rows")
            prev = max(prev, g.offset + g.size)
        if prev < len(self.data):
            c.add(prev, len(self.data), "pad" if not any(self.data[prev:]) else "unknown")
        return c


def pixels(cell):
    """16x16 values 0-3: 4 bytes per row, bits 0-1 the leftmost pixel
    (Graphics_ConvertIndexedPixelData.c:30-41)."""
    out = []
    for y in range(CELL):
        row = []
        for x in range(CELL):
            b = cell[y * ROW_BYTES + x // 4]
            row.append((b >> (2 * (x % 4))) & 3)
        out.append(row)
    return out


class Font(object):
    def __init__(self, fs):
        self.images = GlyphImages(fs.read(IMAGE_PATH))
        self.widths = fs.read(WIDTH_PATH)
        self.palette_file = fs.read(PALETTE_PATH)
        self.table = fs.read(TABLE_PATH)
        if not self.palette_file:
            raise FormatError("font palette: empty")
        self.palette_count = self.palette_file[0]          # Text_InitFontResources.c:56-57
        if 1 + 32 * self.palette_count > len(self.palette_file):
            raise FormatError("font palette: %d palettes do not fit" % self.palette_count)

    def glyph(self, b):
        return pixels(self.images.rows(b))

    def width(self, b):
        g = self.images.glyphs[b - 1]
        i = g.width_index + 2
        if i >= len(self.widths):
            raise FormatError("glyph 0x%02x: width index %d past the table" % (b, g.width_index))
        return self.widths[i]

    def colours(self, pal):
        """16 colours of palette PAL (copied from offset 1, Text_InitFontResources.c:61)."""
        return ffta2sprite.palette_rgb(self.palette_file, 1 + 32 * pal, 16)

    def characters(self):
        """The UTF-8 character list (BOM stripped, NULs dropped); character
        i lines up with glyph i + 1 in the ROM (data statistic only)."""
        t = self.table
        if t.startswith(b"\xef\xbb\xbf"):
            t = t[3:]
        return t.rstrip(b"\0").decode("utf-8")


def check(fs, out=sys.stdout):
    fails = []
    f = Font(fs)
    gi = f.images
    fails += gi.problems()
    cov = gi.cover()
    fails += ["glyph images: " + p for p in cov.check()]
    widths = Counter()
    for g in gi.glyphs:
        try:
            widths[f.width(g.byte)] += 1
        except FormatError as ex:
            fails.append(str(ex))
    blank = [g.byte for g in gi.glyphs if g.blank]
    idx_is_pos = all(g.width_index == g.byte - 1 for g in gi.glyphs)
    out.write("glyph images: %d glyphs, blank %s, width index = glyph - 1 for all: %s, bytes %s\n" % (
        gi.count, ["0x%02x" % b for b in blank], idx_is_pos, dict(sorted(cov.totals().items()))))
    wn = len(f.widths)
    out.write("width table: %d bytes, bytes 0-1 (not read) = %s, widths used %s, %d bytes after the last used index\n" % (
        wn, list(f.widths[:2]), dict(sorted(widths.items())),
        wn - 2 - (max(g.width_index for g in gi.glyphs) + 1)))
    pend = 1 + 32 * f.palette_count
    out.write("palette: %d bytes, %d palettes, %d bytes after them (not read, zero: %s)\n" % (
        len(f.palette_file), f.palette_count, len(f.palette_file) - pend, not any(f.palette_file[pend:])))
    try:
        chars = f.characters()
        out.write("character list: %d bytes, UTF-8 with BOM %s, %d characters (glyph count %d), no reader\n" % (
            len(f.table), f.table.startswith(b"\xef\xbb\xbf"), len(chars), gi.count))
        if len(chars) != gi.count:
            out.write("  note: character count differs from the glyph count\n")
    except UnicodeDecodeError as ex:
        fails.append("character list: not UTF-8 (%s)" % ex)
    out.write("failures: %d\n" % len(fails))
    for p in fails[:40]:
        out.write("FAIL %s\n" % p)
    return len(fails)


def crosscheck(fs, out=sys.stdout):
    """UseMoji_table.bin against the characters the matched C proves
    (tools/ffta2text.py charset, source "code")."""
    import ffta2text
    f = Font(fs)
    cs = ffta2text.charset(ffta2text.symbol_map(fs))
    agree, diff = 0, []
    for i, ch in enumerate(f.characters()):
        have = cs.get(i + 1)
        if have is None:
            continue
        if have[0] == ch:
            agree += 1
        else:
            diff.append((i + 1, ch, have))
    out.write("character list vs code-proven characters: %d agree, %d differ\n" % (agree, len(diff)))
    for b, ch, have in diff:
        out.write("  0x%02x list U+%04X, charset %s\n" % (
            b, ord(ch), "%r (%s)" % have if have else "none"))
    return diff


def glyph_sheet(f, pal=0, cols=16):
    colours = f.colours(pal)
    n = f.images.count
    rows = (n + cols - 1) // cols
    W, H = cols * CELL, rows * CELL
    img = bytearray(W * H * 4)
    for i in range(n):
        px = f.glyph(i + 1)
        ox, oy = (i % cols) * CELL, (i // cols) * CELL
        for y in range(CELL):
            for x in range(CELL):
                v = px[y][x]
                r, g, b = colours[v]
                q = ((oy + y) * W + ox + x) * 4
                img[q:q + 4] = bytes((r, g, b, 0 if v == 0 else 255))
    return W, H, bytes(img)


def _args(argv):
    rom, outf, rest = None, OUTFILE, []
    i = 0
    while i < len(argv):
        if argv[i] in ("--rom", "--out"):
            if argv[i] == "--rom":
                rom = argv[i + 1]
            else:
                outf = argv[i + 1]
            i += 2
        else:
            rest.append(argv[i])
            i += 1
    return rom, outf, rest


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    cmd = argv[0]
    rom, outf, rest = _args(argv[1:])
    fs = ffta2fs.open_rom(rom)
    if cmd == "check":
        return 1 if check(fs) else 0
    if cmd == "crosscheck":
        crosscheck(fs)
        return 0
    if cmd == "info":
        f = Font(fs)
        for g in f.images.glyphs:
            print("0x%02x  record 0x%04x size %2d  blank rows %2d/%2d  width index %3d  width %d%s" % (
                g.byte, g.offset, g.size, g.top, g.bottom, g.width_index, f.width(g.byte),
                "  (blank)" if g.blank else ""))
        return 0
    if cmd == "png":
        f = Font(fs)
        d = os.path.dirname(outf)
        if d and not os.path.isdir(d):
            os.makedirs(d)
        with open(outf, "wb") as fh:
            fh.write(ffta2sprite.png_rgba(*glyph_sheet(f)))
        print(outf)
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main())
