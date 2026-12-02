import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import offscan


def code(*words):
    return struct.pack("<%dI" % len(words), *words)


class OffscanTests(unittest.TestCase):
    def test_add_then_halfword(self):
        # add r1, r0, #0x200; mov r3, r3; ldrh r2, [r1, #0x24]
        c = code(0xe2801c02, 0xe1a03003, 0xe1d122b4)
        self.assertEqual(offscan.scan(c, 0x1000, 0x224, 0x226), [(0x1008, "add+h", 0x224)])
        self.assertEqual(offscan.scan(c, 0x1000, 0x252, 0x254), [])

    def test_direct_and_pc_relative(self):
        # ldr r3, [r0, #0x224]; ldr r0, [pc, #0x224] (pool load, skipped)
        c = code(0xe5903224, 0xe59f0224)
        self.assertEqual(offscan.scan(c, 0, 0x224, 0x225), [(0, "w", 0x224)])

    def test_add_register_overwritten(self):
        # add r1, r0, #0x200; mov r1, #0; ldrh r2, [r1, #0x24]
        c = code(0xe2801c02, 0xe3a01000, 0xe1d122b4)
        self.assertEqual(offscan.scan(c, 0, 0x224, 0x226), [])

    def test_rot_imm(self):
        self.assertEqual(offscan.rot_imm(0xe2801c02), 0x200)
        self.assertEqual(offscan.rot_imm(0xe2800022), 0x22)


if __name__ == "__main__":
    unittest.main()
