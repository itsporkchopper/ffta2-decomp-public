#!/usr/bin/env python3
"""Expected glyphs, widths, messages and encodings for the C font and text
code (port/ui/font.c, port/ui/text.c), from tools/ffta2font.py and
tools/ffta2text.py. port/tests/font_test.sh runs it.

    python3 tools/native/font_oracle.py ROM OUT/

Writes into OUT/ (game data: keep it under build/):

  glyphs.bin   COUNT x 256 bytes: glyph byte b's 16x16 values 0-3, b = 1..COUNT
  widths.txt   "b width" per glyph (ffta2font.Font.width)
  palette.bin  fontpalette.bin's colours: COUNT x 16 BGR555 (from offset 1)
  msgK.txt     "table id length advance width height" for message K
  msgK.enc     its LENGTH encoded bytes (JD_message_0.pak entry TABLE,
               record ID, the record's length - 1 as Msg_GetEncodedByteLength
               returns, MsgGroupEventMessageRuntime.c:453-477)
  msgK.idx     WIDTH x HEIGHT values 0-3: the message drawn at 0, 0
  ascii.txt    "code byte" for ASCII 0x0a and 0x20-0x7e (text_encode_ascii)

Layout of a message (the C code follows the same rules): a glyph draws its
16x16 cell at the pen and advances by its width; control codes 0, 1 and 8
start a new line 16 pixels down (Obj_BuildWindowTextPage.c:291, rowIndex
<< 4); 12, 13 and 15 move the pen (EventMessage_GetTokenAdvance,
MsgGroupEventMessageRuntime.c:494-504); byte 0 ends the text. The advance
is EventMessage_MeasureMaxLineWidth (MsgGroupEventMessageRuntime.c:272-315):
the widest line, a code-8 line counting 12 more.
"""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import ffta2fs  # noqa: E402
import ffta2font  # noqa: E402
import ffta2text  # noqa: E402

MSG_IDX, MSG_PAK = "system/rom/JD_message_rom_0.idx", "system/rom/JD_message_0.pak"
# (table, id): an item name; three lines ending in codes 2 and 1; a choice
# block (codes 7 and 8). None uses codes 10 or 11, which need game state.
MESSAGES = [(3, 1), (30, 17), (37, 14)]


def tokens(enc):
    """(kind, value, arg): ("glyph", b, None) or ("code", code, arg); stops at
    byte 0 and at a control byte whose argument is outside ENC."""
    i = 0
    while i < len(enc):
        b = enc[i]
        if b == 0:
            return
        if b & 0xC0 == 0xC0:
            if i + 1 >= len(enc):
                return
            yield "code", b & 0x1F, enc[i + 1]
            i += 2
        else:
            yield "glyph", b, None
            i += 1


def width(font, b):
    if b == 0 or b > font.images.count:
        return 0
    return font.width(b)


def code_advance(code, arg):
    if code == 12:
        return -arg
    if code == 13:
        return arg
    if code == 15:
        return 6 if arg == 0 else 0
    return 0


def measure(font, enc):
    best = cur = 0
    for kind, v, arg in tokens(enc):
        if kind == "glyph":
            cur += width(font, v)
        elif v in (0, 1):
            best, cur = max(best, cur), 0
        elif v == 8:
            best, cur = max(best, cur + 12), 0
        else:
            cur += code_advance(v, arg)
    return max(best, cur)


def render(font, enc):
    """{(x, y): value} of the message drawn with its pen at 0, 0, and the
    number of lines."""
    px = {}
    pen = line = 0
    for kind, v, arg in tokens(enc):
        if kind == "code":
            if v in (0, 1, 8):
                pen, line = 0, line + 1
            else:
                pen += code_advance(v, arg)
            continue
        if v <= font.images.count:
            cell = font.glyph(v)
            for y in range(16):
                for x in range(16):
                    if cell[y][x]:
                        px[(pen + x, 16 * line + y)] = cell[y][x]
        pen += width(font, v)
    return px, line + 1


def ascii_map(fs, font):
    """The encoder in the matched C first (TextEncodingAndInlineGraphics.c:
    96 digits, :101-102 letters, :110-118 gTextAsciiSymbolEncodingMap),
    then the ROM's character list (UseMoji_table.bin, character i = glyph
    i + 1), then 0x74 (:118)."""
    sym = dict((ch, b) for b, ch in ffta2text.symbol_map(fs).items())
    listed = {}
    for i, ch in enumerate(font.characters()):
        listed.setdefault(ch, i + 1)
    out = [(0x0A, "c0 00")]
    for c in range(0x20, 0x7F):
        ch = chr(c)
        if "A" <= ch <= "Z" or "a" <= ch <= "z":
            b = c - 0x45 if c >= 0x61 else c - 0x3F
        elif "0" <= ch <= "9":
            b = c - 0x30 + 0x67
        elif ch in sym:
            b = sym[ch]
        else:
            b = listed.get(ch, 0x74)
        out.append((c, "%02x" % b))
    return out


def main(argv):
    if len(argv) != 3:
        sys.stderr.write(__doc__)
        return 2
    with open(argv[1], "rb") as f:
        fs = ffta2fs.GameFS(f.read())
    out = argv[2]
    if not os.path.isdir(out):
        os.makedirs(out)
    font = ffta2font.Font(fs)
    n = font.images.count
    with open(os.path.join(out, "glyphs.bin"), "wb") as f:
        for b in range(1, n + 1):
            f.write(bytes(v for row in font.glyph(b) for v in row))
    with open(os.path.join(out, "widths.txt"), "w") as f:
        for b in range(1, n + 1):
            f.write("%d %d\n" % (b, width(font, b)))
    with open(os.path.join(out, "palette.bin"), "wb") as f:
        f.write(font.palette_file[1:1 + 32 * font.palette_count])
    pak = fs.pak(MSG_IDX, MSG_PAK)
    for k, (table, mid) in enumerate(MESSAGES):
        rec = ffta2text.parse_table(pak.read(table))[mid]
        enc = rec.raw[:rec.length - 1]
        px, lines = render(font, enc)
        adv = measure(font, enc)
        w, h = max([adv] + [x + 1 for x, _ in px]), 16 * lines
        raster = bytearray(w * h)
        for (x, y), v in px.items():
            raster[y * w + x] = v
        with open(os.path.join(out, "msg%d.txt" % k), "w") as f:
            f.write("%d %d %d %d %d %d\n" % (table, mid, len(enc), adv, w, h))
        with open(os.path.join(out, "msg%d.enc" % k), "wb") as f:
            f.write(enc)
        with open(os.path.join(out, "msg%d.idx" % k), "wb") as f:
            f.write(bytes(raster))
    with open(os.path.join(out, "ascii.txt"), "w") as f:
        for c, enc in ascii_map(fs, font):
            f.write("%02x %s\n" % (c, enc))
    print("%s: %d glyphs, %d palettes, %d messages" % (out, n, font.palette_count, len(MESSAGES)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
