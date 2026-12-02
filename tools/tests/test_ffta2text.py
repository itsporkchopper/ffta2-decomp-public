import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ffta2fs
import ffta2text

SYMBOLS = {0x01: " ", 0x73: "!", 0x74: "?", 0x7F: "."}


def enc(s):
    out = bytearray()
    for ch in s:
        if "A" <= ch <= "Z":
            out.append(ord(ch) - 0x3F)
        elif "a" <= ch <= "z":
            out.append(ord(ch) - 0x45)
        elif "0" <= ch <= "9":
            out.append(0x67 + ord(ch) - 0x30)
        else:
            out.append(dict((v, k) for k, v in SYMBOLS.items())[ch])
    return bytes(out)


def table(strings, base=0):
    head = struct.pack("<H", len(strings))
    recs, body = b"", b""
    off = 2 + 10 * len(strings)
    for lines, s in strings:
        recs += struct.pack("<IIBB", len(s), off + len(body), lines, 0)
        body += s
    return b"\0" * base + head + recs + body


class DecodeTests(unittest.TestCase):
    def setUp(self):
        self.cs = ffta2text.charset(SYMBOLS)

    def test_letters_digits(self):
        t, u = ffta2text.decode(enc("Hi 42!") + b"\0", self.cs)
        self.assertEqual((t, sum(u.values())), ("Hi 42!", 0))

    def test_controls(self):
        raw = enc("A") + b"\xc0\x00" + enc("B") + b"\xca\x03\xc7\x21\xc2\x00\xc1\x00"
        t, u = ffta2text.decode(raw, self.cs)
        self.assertEqual(t, "A\nB{sub:3}{choices:33}{key2}{end}")
        self.assertFalse(u)

    def test_unknowns(self):
        # Code 20 has no reader; 0xe1 is code 1 with bit 5 set; 0xbf has no glyph.
        t, u = ffta2text.decode(b"\xd4\x05\xe1\x00\xbf\x00\x07", self.cs)
        self.assertEqual(t, "{c20:05}{end}{gbf}{after:07}")
        self.assertEqual(u["control code 20"], 1)
        self.assertEqual(u["glyph 0xbf"], 1)
        self.assertEqual(u["bytes after terminator"], 1)

    def test_brace_escaped(self):
        cs = ffta2text.charset(SYMBOLS, u"?" * 0x89 + u"{")
        self.assertEqual(ffta2text.decode(b"\x8a\x00", cs)[0], "{{")


class TableTests(unittest.TestCase):
    def test_parse(self):
        a = enc("Yes.") + b"\0"
        b = enc("No") + b"\xc1\x00"
        for base in (0, 2):
            recs = ffta2text.parse_table(table([(1, a), (1, b)], base), base)
            self.assertEqual([r.raw for r in recs], [a, b])
            self.assertEqual([r.lines for r in recs], [1, 1])

    def test_bad_offset(self):
        d = struct.pack("<HIIBB", 1, 5, 0x100, 0, 0)
        with self.assertRaises(ffta2fs.FormatError):
            ffta2text.parse_table(d)


if __name__ == "__main__":
    unittest.main()
