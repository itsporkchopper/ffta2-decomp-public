# Font: glyph images, widths, palettes

The four `menu/font/` files `Text_InitFontResources` loads at boot, from
the matched loaders and the code that reads the loaded bytes. The
character encoding (which byte is which glyph, control codes) is in
[text.md](text.md).

Tool: `tools/ffta2font.py` (`check`, `crosscheck`, `info`, `png`). The
glyph sheet goes to `build/font/glyphs.png` (and
`build/assets/font/glyphs.png` from `tools/extract_assets.py`).

## Loading

`Text_InitFontResources` (src/main/Text_InitFontResources.c:24-64) takes a
0x2400-byte heap block (:31-32) and carves it with
`Text_AllocateFontResourceBytes` (Text_AllocateFontResourceBytes.c:3-14).
The state lives in `gTextFontPaletteBlockCount`:

| file (symbol) | read by | kept at |
|---|---|---|
| `menu/font/UseMoji_table.bin` (`gFontUseMojiTablePath`) | Text_LoadFontCharacterTable.c:12-17 | +0xc (size +0x10) |
| `menu/font/UseMoji_image.bin` (`gFontUseMojiImagePath`) | Text_LoadFontGlyphImages.c:12-17 | +0x1c (size +0x8); `Text_GetGlyphTable` returns it (Text_GetGlyphTable.c:5) |
| `menu/font/FontWidthTable.bin` (`gFontWidthTablePath`) | Text_InitFontResources.c:45-50 | +0x4 |
| `menu/font/fontpalette.bin` (`gFontPalettePath`) | Text_InitFontResources.c:51-63 | copies at +0x14 and +0x18 |

The functions that reference `gTextFontPaletteBlockCount`
(config/usa/arm9/relocs.txt; no overlay references it) are the loaders
above, `Text_GetGlyphTable`, `Text_GetEncodedGlyphLimit`,
`EventMessage_GetTokenAdvance`, the palette uploaders and the message
loaders (which use +0x28). None reads +0xc after the load: the character
table has no reader.

## UseMoji_image.bin (glyph images)

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | glyph count; `Text_GetEncodedGlyphLimit` | Text_LoadFontGlyphImages.c:15, Text_GetEncodedGlyphLimit.c:5 |
| 2 + 4*(b-1) | 4 | record offset of glyph byte b (unaligned; read with MI_CpuCopy8) | Text_CopyEncodedGlyph.c:22, MsgGroupEventMessageRuntime.c:509 |

Glyph byte 0 is never looked up (Text_CopyEncodedGlyph.c:18-21 fills a
blank cell). Record at the offset:

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 1 | record size; size - 4 data bytes are copied | Text_CopyEncodedGlyph.c:23, :27, :39 |
| 1 | 1 | high nibble: blank rows above (x 4 bytes); low nibble: blank rows below; both 0xf = blank cell | Text_CopyEncodedGlyph.c:24-38, :40-42 |
| 2 | 2 | width index | MsgGroupEventMessageRuntime.c:510 |
| 4 | size - 4 | rows | Text_CopyEncodedGlyph.c:32, :39 |

The cell is 16 x 16 pixels at 2 bits per pixel, 4 bytes per row, 0x40
bytes: `Text_CopyEncodedGlyphToTiles` passes a 0x40-byte buffer and
converts it with width 0x10, height 0x10, source depth code 2
(Text_CopyEncodedGlyphToTiles.c:7-13). `Graphics_ConvertIndexedImageToTiles`
walks it as a linear bitmap of 2 bytes per 8 pixels
(Graphics_ConvertIndexedImageToTiles.c:23-58), and
`Graphics_ConvertIndexedPixelData` takes bits 0-1 of each byte as the
leftmost pixel and maps value v != 0 to colour v + 4 * palette
(Graphics_ConvertIndexedPixelData.c:30-41).

ROM (`ffta2font.py check`): 168 glyphs; records follow the offset table
in glyph order and tile the file (count 2, offsets 672, record headers
672, rows 6476, 2 trailing zero bytes); every non-blank record has blank
rows + data rows = 16; the only blank record is glyph 0x01 (space). The
width index equals glyph byte - 1 for all 168 (data statistic).

## FontWidthTable.bin

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | not read; 168, 0 | |
| 2 + i | 1 | advance in pixels of width index i | MsgGroupEventMessageRuntime.c:510 |

`EventMessage_GetTokenAdvance` returns it for a glyph byte
(MsgGroupEventMessageRuntime.c:481-511); control codes have their own widths
(:47-65, text.md). ROM: 172 bytes, 168 widths from 2 to 9 pixels, 2
trailing bytes not read.

## fontpalette.bin

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 1 | palette count n | Text_InitFontResources.c:56-57 |
| 1 | 32*n | n palettes of 16 BGR555 colours, copied twice | Text_InitFontResources.c:58-62 |

The working copy is swapped 8 bytes (4 colours) at a time from offsets 0,
0x80 or 0x88 of the source copy (Text_SelectAndUploadPrimaryFontPalette.c:8-12)
and uploaded (Text_UploadFontPalettes.c:13-17,
Text_QueueFontPaletteEntryUpload.c:7). ROM: 5 palettes, then 3 zero bytes
not read.

## UseMoji_table.bin (character list)

Loaded and never read (see Loading). Data statistics only: 272 bytes, a
UTF-8 byte-order mark, then 168 characters followed by two NUL bytes;
character i lines up with glyph byte i + 1 (` A B C`... for 0x01, 0x02,
...). `ffta2font.py crosscheck` compares it with the charset in
`tools/ffta2text.py`: 153 of 168 agree; the 15 that differ (one only
through the tool's `{{` escape) are listed below.

## Checks

`python3 tools/ffta2font.py check`, abridged output:

    glyph images: 168 glyphs, blank ['0x01'], width index = glyph - 1 for all: True
    width table: 172 bytes, bytes 0-1 (not read) = [168, 0], widths used {2: 7, 3: 10, 4: 25, 5: 63, 6: 43, 7: 9, 8: 5, 9: 6}
    palette: 164 bytes, 5 palettes, 3 bytes after them (not read, zero: True)
    character list: 272 bytes, UTF-8 with BOM True, 168 characters (glyph count 168), no reader
    failures: 0

Tests: `tools/tests/test_ffta2font.py` (synthetic files).

## Disagreements

`tools/ffta2text.py` takes every character the matched C does not prove
from the ROM's own character list. `ffta2font.py crosscheck` compares the
list with the code-proven characters: 70 agree and one differs.

| byte | list | code |
|---|---|---|
| 0x76 | U+FF05 fullwidth percent | `%` (gTextAsciiSymbolEncodingMap) |

Nothing reads the list, so its characters are unproven; which character a
glyph draws can be judged from `build/font/glyphs.png`.
