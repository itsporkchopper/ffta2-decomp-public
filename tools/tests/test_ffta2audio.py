import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ffta2audio

# The standard IMA tables scaled by 256, as the ROM stores them
# (gAudioStreamImaStepTable / gAudioStreamImaIndexTable).
STEPS = [x * 256 for x in (
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230,
    253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963,
    1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327,
    3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442,
    11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
    32767)]
DELTAS = [-1, -1, -1, -1, 2, 4, 6, 8] * 2


def stream(markers, kind, data, rate=32728, ids=(1, 2)):
    body = struct.pack("<HH4sbbh", ids[0], ids[1], b"\0" * 4, kind, 0, len(markers))
    for mid, w in markers:
        body += struct.pack("<HHI", mid, 0, w)
    total = 0x10 + len(body) + len(data)
    return struct.pack("<4sI4sI", b"RIFF", total, b"IMA ", rate) + body + data


class DecodeTests(unittest.TestCase):
    def setUp(self):
        self.table = ffta2audio._tables(STEPS, DELTAS)

    def test_known_vector(self):
        # High nibble 7 first: step 1792, delta 224+1792+896+448 = 3360,
        # out (3360+128) >> 8 = 13, index 0+8 = 8. Then nibble 0: step 4096,
        # delta 512, predictor 3872, out 15, index 7.
        st = [0, 0]
        self.assertEqual(ffta2audio.decode_block(b"\x70", st, self.table), [13, 15])
        self.assertEqual(st, [3872, 7])

    def test_truncating_division(self):
        # Nibble 8: predictor -224, (-224 + 128) / 256 truncates to 0 in C.
        st = [0, 0]
        self.assertEqual(ffta2audio.decode_block(b"\x80", st, self.table), [0, 0])
        self.assertEqual(st, [0, 0])

    def test_clamp(self):
        st = [0x7FFF00 - 10, 88]
        out = ffta2audio.decode_block(b"\x77", st, self.table)
        self.assertEqual(st[0], 0x7FFF00)
        self.assertEqual(out[-1], 32767)
        st = [-0x800000 + 10, 88]
        ffta2audio.decode_block(b"\xff", st, self.table)
        self.assertEqual(st[0], -0x800000)


class StreamTests(unittest.TestCase):
    def test_header_and_channels(self):
        block = b"\x70" * 0x80 + b"\x80" * 0x80
        data = stream([(1, 0x100), (2, 0x200 | 0x40000000)], 1, block * 2)
        s = ffta2audio.parse_stream(data)
        self.assertEqual((s.rate, s.kind, s.marker_count, s.data_offset), (32728, 1, 2, 0x2C))
        self.assertEqual(s.data_size, 0x200)
        # Bit 30 of a marker value is lost to the << 1 and the mask.
        self.assertEqual((s.loop_start, s.loop_end), (0x100, 0x200))
        right, left, rest = ffta2audio.decode(s, STEPS, DELTAS)
        self.assertEqual((len(right), len(left), rest), (512, 512, 0))
        self.assertEqual(right[:2], [13, 15])
        self.assertEqual(left[:2], [0, 0])
        wav = ffta2audio.to_wav(s, right, left)
        self.assertEqual(wav[:4] + wav[8:12], b"RIFFWAVE")
        self.assertIn(b"smpl", wav)
        self.assertEqual(struct.unpack_from("<I", wav, 4)[0], len(wav) - 8)

    def test_no_markers_found(self):
        s = ffta2audio.parse_stream(stream([(5, 0x10)], 0, b"\0" * 0x100))
        self.assertEqual((s.loop_start, s.loop_end), (0, 0x7FFFFFFE))
        self.assertNotIn(b"smpl", ffta2audio.to_wav(s, *ffta2audio.decode(s, STEPS, DELTAS)[:2]))


if __name__ == "__main__":
    unittest.main()
