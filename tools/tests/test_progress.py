"""Reports count only registered C data and preserve every uncovered byte."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from progress import delink_data, fraction, uncovered


class DataCoverageTests(unittest.TestCase):
    def test_only_complete_c_sources_own_storage(self):
        bounds, owned = delink_data("""    .data start:0x1000 end:0x1010 kind:data align:4
    .bss start:0x1010 end:0x1020 kind:bss align:4

src/main/Storage.c:
    complete
    .data start:0x1000 end:0x1004

src/main/Grouped.thumb.c:
    complete
    .data start:0x1002 end:0x1008

src/main/Extracted.c:
    .data start:0x1008 end:0x100c

src/main/Assembly.s:
    complete
    .data start:0x100c end:0x1010
""")
        self.assertEqual(uncovered(bounds[".data"], owned[".data"]), [(0x1008, 0x1010)])
        self.assertEqual(uncovered(bounds[".bss"], owned[".bss"]), [(0x1010, 0x1020)])

    def test_tiny_gap_does_not_round_to_complete(self):
        self.assertEqual(fraction(9999, 10000), "9999/10000 99.9%")
        self.assertEqual(fraction(0, 0), "0/0 100.0%")
