"""align._stream: a literal pool word that decodes as a pc-relative load
must not mark a real instruction as pool data (mwccarm-rnd)."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import align  # noqa: E402


class PoolTests(unittest.TestCase):
    def test_pool_word_decoding_as_pc_load(self):
        words = [
            (0x0, "ldr r0, [pc, #4]\t@ 0xc"),
            (0x4, "add r0, r0, #1"),
            (0x8, "bx lr"),
            # the literal 0xe51f0010 at 0xc reads as ldr r0, [pc, #-16] -> 0x4
            (0xc, "ldr r0, [pc, #-16]\t@ 0x4"),
        ]
        out, pool = align._stream(words, 0, 0x10, False, lambda o, t: hex(t), lambda o: f"w{o:x}")
        self.assertEqual([o for o, _ in out], [0x0, 0x4, 0x8])
        self.assertEqual(list(pool), [0xc])


if __name__ == "__main__":
    unittest.main()
