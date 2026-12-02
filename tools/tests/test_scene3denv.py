import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import scene3denv

LENS = {0: (12, 0), 1: (4, 0), 5: (8, 0), 16: (8, 0)}


def stream(cmds, trailing=b""):
    body = b"".join(cmds)
    return struct.pack("<II", 8, 8 + len(body)) + body + trailing


class StreamTests(unittest.TestCase):
    def test_sweep_and_coverage(self):
        d = stream([struct.pack("<BBhhhhH", 0, 1, -16, 0, 16, 32, 0xFFFF),
                    struct.pack("<BBBB", 1, 3, 0xFF, 0xFF),
                    struct.pack("<BBhhH", 5, 2, 7, -8, 0xFFFF)], trailing=b"\x01\x02")
        s = scene3denv.Stream(d).sweep(LENS)
        self.assertEqual(s.errors, [])
        self.assertEqual([op for _, op, _ in s.cmds], [0, 1, 5])
        self.assertEqual(s.cover["after_end"], 2)
        self.assertEqual(sum(s.cover.values()), len(d))
        name, args = scene3denv.fmt_cmd(5, s.cmds[2][2])
        self.assertEqual((name, args), ("set_position", "element=2 x=7 y=-8"))

    def test_unknown_opcode(self):
        s = scene3denv.Stream(stream([struct.pack("<BBBB", 9, 0, 0, 0)])).sweep(LENS)
        self.assertTrue(any("unknown opcode 9" in e for e in s.errors))

    def test_command_past_the_end(self):
        d = struct.pack("<II", 8, 12) + struct.pack("<BBhhH", 5, 0, 1, 2, 0)
        s = scene3denv.Stream(d).sweep(LENS)
        self.assertTrue(any("runs past the end" in e for e in s.errors))

    def test_bad_header(self):
        s = scene3denv.Stream(struct.pack("<II", 8, 64)).sweep(LENS)
        self.assertTrue(s.errors)

    def test_unused_bytes(self):
        raw = struct.pack("<BBHHH", 16, 0, 100, 0x7FFF, 0xFFFF)
        self.assertEqual(scene3denv.unused_bytes(16, raw), [1, 6, 7])

    def test_field_table_fits_the_lengths_in_the_c(self):
        lens = scene3denv.lengths()
        self.assertEqual(sorted(lens), list(range(18)))
        for op, (name, fields) in scene3denv.FIELDS.items():
            for off, t, nm in fields:
                self.assertLessEqual(off + scene3denv.WIDTH[t], lens[op][0], (op, nm))


if __name__ == "__main__":
    unittest.main()
