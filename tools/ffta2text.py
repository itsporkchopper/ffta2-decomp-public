#!/usr/bin/env python3
"""FFTA2 message tables and text encoding, following the matched Msg_*,
Text_* and EventMessage_* code. Layout and evidence: docs/formats/text.md.

  python3 tools/ffta2text.py stats [--rom ROM]        # counts, unknown codes
  python3 tools/ffta2text.py dump  [--rom ROM] PAK N  # one table as UTF-8

Library: parse_table(data, base) -> [Record]; decode(raw) -> (str,
Counter of unknowns); extract_all(fs) -> one dict per message table.
"""

import collections
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ffta2fs  # noqa: E402

# Glyph byte -> character. "code": the encoders in the matched C produce
# these bytes for these characters (TextEncodingAndInlineGraphics.c:101-102,
# TextEncodingAndInlineGraphics.c:96, :114 with
# gTextAsciiSymbolEncodingMap, read by symbol_map()). "list": the rest come
# from the game's own character list, menu/font/UseMoji_table.bin, whose
# character i lines up with glyph byte i + 1 (font_characters()).
FONT_TABLE_PATH = "menu/font/UseMoji_table.bin"  # gFontUseMojiTablePath

SYMBOL_MAP_ADDR = 0x02119C44  # gTextAsciiSymbolEncodingMap, 10 x (s8 ascii, u8 glyph - 1)


def symbol_map(fs):
    """{glyph byte: ascii char} from the ROM's gTextAsciiSymbolEncodingMap,
    as TextEncodingAndInlineGraphics.c:110-118 reads it (entry + 1, until ascii 0)."""
    a9 = fs.rom.arm9()
    o = SYMBOL_MAP_ADDR - 0x02000000
    out = {}
    for i in range(10):
        c, g = a9[o + 2 * i], a9[o + 2 * i + 1]
        if c == 0:
            break
        out[g + 1] = chr(c)
    return out


def font_characters(fs):
    """The ROM's UTF-8 character list (BOM stripped, NULs dropped)."""
    t = fs.read(FONT_TABLE_PATH)
    if t.startswith(b"\xef\xbb\xbf"):
        t = t[3:]
    return t.rstrip(b"\0").decode("utf-8")


def charset(symbols=None, listed=None):
    """{glyph byte: (text, source)}; source "code" or "list". LISTED is
    font_characters(fs); without it only the code-proven bytes decode."""
    cs = {}
    for i, ch in enumerate(listed or u""):
        cs[i + 1] = (ch, "list")
    for c in range(26):
        cs[ord("A") + c - 0x3F] = (chr(ord("A") + c), "code")
        cs[ord("a") + c - 0x45] = (chr(ord("a") + c), "code")
    for d in range(10):
        cs[0x67 + d] = (str(d), "code")
    for b, ch in (symbols or {}).items():
        cs[b] = (ch, "code")
    for b, (ch, src) in list(cs.items()):
        if ch == u"{":
            cs[b] = (u"{{", src)  # escape the tag opener
    return cs


def rom_charset(fs):
    return charset(symbol_map(fs), font_characters(fs))


# Control codes (byte & 0xc0 == 0xc0, code = byte & 0x1f, then one
# argument byte; TextEncodingAndInlineGraphics.c:75, :85,
# :91). name, whether the argument is used.
CONTROL = {
    0: ("nl", False),       # line end (TextEncodingAndInlineGraphics.c:527-534)
    1: ("end", False),      # page/message end (Obj_BuildWindowTextPage.c:380-403)
    2: ("key2", False),     # pageAdvanceMode = 2 (Obj_BuildWindowTextPage.c:114)
    3: ("key", False),      # pageAdvanceMode = 1 (Obj_BuildWindowTextPage.c:115)
    4: ("speed", True),     # reveal delay mode (Obj_BuildWindowTextPage.c:116-119)
    5: ("color", True),     # palette offset (Obj_BuildWindowTextPage.c:120)
    6: ("pause", True),     # frames (ObjMessageMarker.c:74-82)
    7: ("choices", True),   # count = hi + 2, initial = lo (Obj_BuildWindowTextPage.c:121-128)
    8: ("choice", True),    # end of a choice row (Obj_BuildWindowTextPage.c:129-133)
    9: ("resume", False),   # wait for Text_SetWindowResumeRequest (ObjMessageMarker.c:90-95)
    10: ("sub", True),      # Text_ResolveSubstitution(arg) (Text_ResolveSubstitution.c:18-116)
    11: ("icon", True),     # inline graphic (TextEncodingAndInlineGraphics.c:772-799)
    12: ("left", True),     # cursor -arg px (MsgGroupEventMessageRuntime.c:494-495)
    13: ("right", True),    # cursor +arg px (MsgGroupEventMessageRuntime.c:496-497)
    14: ("sfx", True),      # menu sound arg + 0x11 (Obj_BuildWindowTextPage.c:432-453)
    15: ("space", True),    # 6 px if arg == 0 else 0 (MsgGroupEventMessageRuntime.c:500-504)
}


def decode(raw, cs=None):
    """RAW (one message's bytes) -> (text, unknowns). Glyphs become their
    character, control codes {name:arg} tags (code 0 a newline), byte 0
    ends the text. unknowns counts what the code gives no meaning to:
    glyph bytes without a character, control codes 16-31, and bytes after
    a 0 terminator."""
    cs = cs or charset()
    out = []
    unk = collections.Counter()
    i, n = 0, len(raw)
    while i < n:
        b = raw[i]
        if b == 0:
            if any(raw[i + 1:]):
                unk["bytes after terminator"] += 1
                out.append(u"{after:%s}" % raw[i + 1:].hex())
            break
        if b & 0xC0 == 0xC0:
            code = b & 0x1F
            arg = raw[i + 1] if i + 1 < n else None
            i += 2
            if arg is None:
                unk["truncated control code"] += 1
                out.append(u"{trunc:%02x}" % b)
                continue
            if b & 0x20:
                unk["control byte with bit 5 set (alias)"] += 1
            if code not in CONTROL:
                unk["control code %d" % code] += 1
                out.append(u"{c%d:%02x}" % (code, arg))
                continue
            name, used = CONTROL[code]
            if code == 0 and arg == 0:
                out.append(u"\n")
            elif used or arg:
                out.append(u"{%s:%d}" % (name, arg))
            else:
                out.append(u"{%s}" % name)
            continue
        ch = cs.get(b)
        if ch is None:
            unk["glyph 0x%02x" % b] += 1
            out.append(u"{g%02x}" % b)
        else:
            out.append(ch[0])
        i += 1
    return u"".join(out), unk


class Record(object):
    __slots__ = ("index", "length", "offset", "lines", "byte9", "raw")


def parse_table(data, base=0):
    """A message table at DATA[BASE:] (records: MsgGroupEventMessageRuntime.c:332-340,
    MsgGroupEventMessageRuntime.c:388-400, MsgGroupEventMessageRuntime.c:445-449):
    u16 count; record i at 2 + 10*i: u32 byte length (terminator
    included), u32 offset from BASE, u8 line count, u8 (not read)."""
    if len(data) < base + 2:
        return []
    n = struct.unpack_from("<H", data, base)[0]
    out = []
    for i in range(n):
        o = base + 2 + 10 * i
        if o + 10 > len(data):
            raise ffta2fs.FormatError("record %d past the table" % i)
        r = Record()
        r.index = i
        r.length, r.offset = struct.unpack_from("<II", data, o)
        r.lines, r.byte9 = data[o + 8], data[o + 9]
        s = base + r.offset
        if s + r.length > len(data):
            raise ffta2fs.FormatError("record %d text past the table" % i)
        r.raw = data[s:s + r.length]
        out.append(r)
    return out


# Message paks: (pattern, table base). JH tables sit 2 bytes into the
# entry (MenuWidget_GetCompositeStringTable.c:5 passes payload + 2).
FAMILIES = [
    (re.compile(r"^system/rom/JD_message_\d+\.pak$"), 0),
    (re.compile(r"^event/rom/ev_msg\d+\.pak$"), 0),
    (re.compile(r"^system/rom/JH_(questtext|uwasatext|freepapermes)_\d+\.pak$"), 2),
]


def message_paks(fs):
    out = []
    for ip, pp in fs.paks():
        for rx, base in FAMILIES:
            if rx.match(pp):
                out.append((ip, pp, base))
    return out


def extract_all(fs):
    """One dict per non-empty message table: pak, index, strings,
    unknowns, text (UTF-8 dump: '#N lines=L' then the decoded message)."""
    cs = rom_charset(fs)
    items = []
    for ip, pp, base in message_paks(fs):
        pak = fs.pak(ip, pp)
        for c in range(pak.count()):
            if pak.entry(c).type != 0:
                continue
            data = pak.read(c)
            if len(data) < base + 2:
                continue
            recs = parse_table(data, base)
            unk = collections.Counter()
            parts = []
            for r in recs:
                t, u = decode(r.raw, cs)
                unk.update(u)
                parts.append(u"#%d lines=%d\n%s\n" % (r.index, r.lines, t))
            items.append({"pak": pp, "index": c, "strings": len(recs),
                          "unknown": dict(unk), "text": u"\n".join(parts)})
    return items


def stats(fs, out=sys.stdout):
    cs = rom_charset(fs)
    items = extract_all(fs)
    unk = collections.Counter()
    glyphs = collections.Counter()
    ctrl = collections.Counter()
    used = set()
    nstr = 0
    for ip, pp, base in message_paks(fs):
        pak = fs.pak(ip, pp)
        for c in range(pak.count()):
            if pak.entry(c).type != 0:
                continue
            data = pak.read(c)
            if len(data) < base + 2:
                continue
            for r in parse_table(data, base):
                nstr += 1
                i = 0
                while i < len(r.raw) and r.raw[i]:
                    b = r.raw[i]
                    if b & 0xC0 == 0xC0:
                        ctrl[b & 0x1F] += 1
                        i += 2
                    else:
                        glyphs[cs.get(b, ("", "none"))[1]] += 1
                        used.add(b)
                        i += 1
    for it in items:
        unk.update(it["unknown"])
    # Game-side glyph check: each glyph byte selects font record b - 1
    # (Text_CopyEncodedGlyph.c:22) of the menu/font/UseMoji_image.bin
    # table, whose u16 0 is the record count (Text_LoadFontGlyphImages.c:15).
    img = fs.read("menu/font/UseMoji_image.bin")
    count = struct.unpack_from("<H", img, 0)[0]
    over = sorted(b for b in used if b - 1 >= count)
    blank = []
    for b in sorted(used):
        if b - 1 < count:
            off = struct.unpack_from("<I", img, (b - 1) * 4 + 2)[0]
            if img[off + 1] == 0xFF:  # both padding nibbles 0xf (.c:28-31)
                blank.append(b)
    out.write("font: %d records; %d distinct glyph bytes, max 0x%02x; beyond the table: %d; blank records: %s\n" % (
        count, len(used), max(used) if used else 0, len(over), ["0x%02x" % b for b in blank]))
    unk["glyph beyond the font table"] += len(over)
    unk = collections.Counter(dict((k, v) for k, v in unk.items() if v))
    out.write("message paks: %d; tables: %d; strings: %d\n" % (len(message_paks(fs)), len(items), nstr))
    out.write("glyph bytes by mapping source: %s\n" % sorted(glyphs.items()))
    out.write("control codes used: %s\n" % sorted(ctrl.items()))
    out.write("unknown: %d %s\n" % (sum(unk.values()), sorted(unk.items())))
    return sum(unk.values())


def main(argv=None):
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--rom", default=None)
    sub = ap.add_subparsers(dest="cmd")
    sub.add_parser("stats")
    p = sub.add_parser("dump")
    p.add_argument("pak")
    p.add_argument("n", type=int)
    a = ap.parse_args(argv)
    if not a.cmd:
        ap.print_help()
        return 2
    fs = ffta2fs.open_rom(a.rom)
    if a.cmd == "stats":
        stats(fs)
        return 0
    for it in extract_all(fs):
        if it["pak"] == a.pak and it["index"] == a.n:
            sys.stdout.write(it["text"])
            return 0
    sys.stderr.write("no table %s %d\n" % (a.pak, a.n))
    return 1


if __name__ == "__main__":
    sys.exit(main())
