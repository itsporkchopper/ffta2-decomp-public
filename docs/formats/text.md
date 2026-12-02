# Text: message tables and the character encoding

Reader: `tools/ffta2text.py` (`stats`, `dump PAK N`; `extract_all` feeds
`tools/extract_assets.py`). Statistics: `python3 tools/ffta2text.py stats`.

## Languages

The `%d` in every message path is `Language_GetResourceIndex()`
(src/main/Language_GetResourceIndex.c:7; MsgGroupEventMessageRuntime.c:120,
MsgGroupEventMessageRuntime.c:211). `Language_GetResourceCode`
(src/main/Language_GetResourceCode.c:12-23) maps 0 us, 1 de, 2 es, 3 fr.
The USA ROM has all four sets of message paks (archive.md).

## Message ids and groups (JD_message)

`Msg_LoadLocalizedArchiveIndex` loads `system/rom/JD_message_rom_%d.idx`
(src/main/MsgGroupEventMessageRuntime.c:120-125). `Msg_LoadGroup(heap,
group, flags)` opens entry `group` of `system/rom/JD_message_%d.pak`
(src/main/MsgGroupEventMessageRuntime.c:208-216) into the slot whose base id range holds
`group * 1000` (MsgGroupEventMessageRuntime.c:96-102: 0x2f slots of 1000 ids).
A message id is `group * 1000 + index`: `Msg_GetString` takes the slot
for the id and `index = id % 1000` (src/main/MsgGroupEventMessageRuntime.c:427-437). Ids 1
and 0x32e8 are not table lookups; they return substitutions 0 and 1
(MsgGroupEventMessageRuntime.c:409-426).

## Table layout

Same layout in JD_message, ev_msg and JH paks:

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | record count; index >= count returns nothing | MsgGroupEventMessageRuntime.c:433, MsgGroupEventMessageRuntime.c:334 |
| 2 + 10*i | 4 | byte length of message i, terminator included (stored into a u16) | MsgGroupEventMessageRuntime.c:336, MsgGroupEventMessageRuntime.c:476-477, MsgGroupEventMessageRuntime.c:388-400 |
| 6 + 10*i | 4 | offset of message i from the table start | MsgGroupEventMessageRuntime.c:436-437, MsgGroupEventMessageRuntime.c:447-448 |
| 10 + 10*i | 1 | `segmentCount` of the copied record | MsgGroupEventMessageRuntime.c:338 |
| 11 + 10*i | 1 | not read; 0 in all 132792 records | |

`Msg_CopyRecord` copies exactly `length` bytes (MsgGroupEventMessageRuntime.c:339-340).
Byte 8 (`segmentCount`) is equal to the number of code-0 line ends plus one in 97262
records, 0 in 21908 (all JD_message) and neither in 13622; that it is a
line count is unproven (`MsgGroupEventMessageRuntime.c:349-357` sets the
field to the segment count for text it builds).

| pak | table at | evidence |
|---|---|---|
| `system/rom/JD_message_%d.pak`, entry = group | entry start | MsgGroupEventMessageRuntime.c:432-437 |
| `event/rom/ev_msg%d.pak`, entry = event | entry start; EventMessage_ReadRecord points at the text (no copy) and does not check the count | EventScriptArchiveResources.c:104-125, MsgGroupEventMessageRuntime.c:388-400 |
| `system/rom/JH_{questtext,uwasatext,freepapermes}_%d.pak` | entry + 2 | UiWindowResourceLoadRuntime.c:744-790, ov007/MenuWidget_GetCompositeStringTable.c:5, MsgGroupEventMessageRuntime.c:445-449 |

In the ROM the first two bytes of every JH entry are 0 and the table holds
one message. No matched reader of the JH quest and notice tables beyond
string 0 was found (rumours: ov007/MenuWidget_CollectStringSegments.c:6-21
splits string 0 into code-0 lines).

ROM totals: 20 message paks (5 families x 4 languages), 7004 non-empty
tables, 132792 messages. 110884 end with control code 1 as their last two
bytes and 21908 with a 0 byte (the same 21908 whose byte 8 is 0).

## Encoding

A message is a byte string. A byte with `(b & 0xc0) == 0xc0` starts a
two-byte control code: code `b & 0x1f`, argument the next byte
(src/main/TextEncodingAndInlineGraphics.c:75, :85,
:91). Bit 5 is ignored, so 0xe0-0xff alias
0xc0-0xdf; nothing tells them apart, and the encoder writes `v | 0xc0`
(TextEncodingAndInlineGraphics.c:123). Byte 0 ends the string
(TextEncodingAndInlineGraphics.c:164-173). Every other byte is one glyph; there
are no multi-byte glyphs. `gLanguageResourceIndexLeadingBytes[0..1]` are
read only by menu code that disables choices
(Obj_RunSceneMenuChoiceList.c:83-85), not by text code; what they flag is
unproven.

### Glyphs

A glyph byte b selects font record `b - 1` (Text_CopyEncodedGlyph.c:22;
0 draws a blank cell, .c:18-21). The meaning the code itself proves:

| bytes | characters | evidence |
|---|---|---|
| 0x01 | space | gTextAsciiSymbolEncodingMap via TextEncodingAndInlineGraphics.c:114 |
| 0x02-0x1b | A-Z | TextEncodingAndInlineGraphics.c:102 (`asciiCode - 0x3f`) |
| 0x1c-0x35 | a-z | TextEncodingAndInlineGraphics.c:101 (`asciiCode - 0x45`) |
| 0x67-0x70 | 0-9 | TextEncodingAndInlineGraphics.c:96 (`digitValue + 0x67`) |
| 0x73 0x74 0x76 0x7f 0x81 0x86 0x87 0x8d | ! ? % . : ( ) - | gTextAsciiSymbolEncodingMap (0x02119c44), entry + 1 (TextEncodingAndInlineGraphics.c:114); unmapped ASCII becomes 0x74 (:118) |

The other glyphs (accented capitals and lower case 0x36-0x66, punctuation
and symbols 0x71-0xa8) are taken from the ROM's own character list,
`menu/font/UseMoji_table.bin` ([font.md](font.md)); our code does not
prove them. Game-side check (`stats`, line
`font:`): `menu/font/UseMoji_image.bin` has 168 glyph records (u16 0,
Text_LoadFontGlyphImages.c:15); the messages use 158 distinct glyph bytes,
0x01-0xa8, all inside the table, and the only blank record (padding
nibbles 0xf, Text_CopyEncodedGlyph.c:28-31) is 0x01, the space. Save-name sanitising replaces glyphs
at or above the font's glyph count with 0x02 (ov009/SaveMenuRuntime.c:846-863,
limit from Text_GetEncodedGlyphLimit.c:3-6).

### Control codes

Codes 0-15 are interpreted by the window and line code; 16-31 have no
reader (they are skipped as two bytes with no width).

| code | `ffta2text` tag | effect | argument | evidence |
|---|---|---|---|---|
| 0 | newline | line end; a new segment follows | ignored | TextEncodingAndInlineGraphics.c:527-534, Obj_BuildWindowTextPage.c:240 |
| 1 | `{end}` | page/message end; text after it is the next page | ignored | Obj_BuildWindowTextPage.c:380-403, TextEncodingAndInlineGraphics.c:524-526 |
| 2 | `{key2}` | pageAdvanceMode 2: page ends on an advance input | ignored | Obj_BuildWindowTextPage.c:114, src/main/ObjMessageMarker.c:137-141 |
| 3 | `{key}` | pageAdvanceMode 1: page ends on an advance input or local `b` (src/main/ObjMessageMarker.c:131-136); how 1 differs from 2 in practice is unproven | ignored | Obj_BuildWindowTextPage.c:115 |
| 4 | `{speed:N}` | reveal delay mode = N for N 0 or 1, other values ignored | mode | Obj_BuildWindowTextPage.c:116-119 |
| 5 | `{color:N}` | palette for following glyphs | palette offset | Obj_BuildWindowTextPage.c:120 |
| 6 | `{pause:N}` | wait N frames once the glyph before it is revealed (0 = none) | frames | Obj_BuildWindowTextPage.c:185-203, src/main/ObjMessageMarker.c:74-82 |
| 7 | `{choices:N}` | starts a choice block | high nibble + 2 = choices, low nibble = initial choice | Obj_BuildWindowTextPage.c:121-128, Msg_ContainsChoiceControl.c:18 |
| 8 | `{choice:N}` | ends a choice row (line break, +12 px) | 1 = marked choice | Obj_BuildWindowTextPage.c:129-133, MsgGroupEventMessageRuntime.c:298-303 |
| 9 | `{resume}` | window state 8 (wait for an outside resume) once the glyph before it is revealed | ignored except 0xff = already done | src/main/ObjMessageMarker.c:90-95 |
| 10 | `{sub:N}` | replaced by Text_ResolveSubstitution(N) | substitution id 0-45 | Text_ResolveSubstitution.c:18-116, TextEncodingAndInlineGraphics.c:141-142 |
| 11 | `{icon:N}` | inline graphic, one unit | graphic id (10/11 item icon slots) | TextEncodingAndInlineGraphics.c:772-799, :833-839 |
| 12 | `{left:N}` | cursor left | pixels | MsgGroupEventMessageRuntime.c:494-495 |
| 13 | `{right:N}` | cursor right | pixels | MsgGroupEventMessageRuntime.c:496-497 |
| 14 | `{sfx:N}` | plays Sound_PlayMenuEffect(N + 0x11) once the glyph before it is revealed; turns off the page's per-glyph reveal sound | sound offset (0xff = already played) | src/main/ObjMessageMarker.c:84-89, Obj_BuildWindowTextPage.c:187-188, :432-453 |
| 15 | `{space:N}` | fixed space: 6 px if N = 0, else 0 | | MsgGroupEventMessageRuntime.c:500-504 |

Codes the ROM's messages use: 0, 1, 2, 3, 6, 7, 8, 9, 10, 11, 13, 14
(`stats`). Tags print the argument when the code uses it or when it is
nonzero; `{{` is a literal glyph 0x8a.

## Decode results

Scope: the 20 message paks. The message section at the start of each
`ev_all.pak` entry (`sceneEntryBuffer[0]`, EventScriptArchiveResources.c:106) is
replaced by the `ev_msg` entry when that loads (EventScriptArchiveResources.c:111-125)
and is outside this decode. The font files are in [font.md](font.md).

`python3 tools/ffta2text.py stats`: 132792 messages, 5965847 glyph bytes
(5771964 with code-proven meaning, 193883 from the character list), unknown codes: 0
(no glyph without a character, no control code 16-31, no byte after a
terminator, no alias byte).
