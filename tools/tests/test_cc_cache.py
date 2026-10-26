import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import cc_cache  # noqa: E402

# Stand-in compiler: copies SRC to OUT and counts its runs.
FAKE_CC = """import sys
from pathlib import Path
a = sys.argv[1:]
src, out = Path(a[a.index("-c") + 1]), Path(a[a.index("-o") + 1])
out.write_bytes(b"obj:" + src.read_bytes())
runs = Path(sys.argv[0]).with_suffix(".runs")
runs.write_text(str(int(runs.read_text()) + 1 if runs.exists() else 1))
"""


class CcCacheTest(unittest.TestCase):
    def setUp(self):
        self.d = Path(tempfile.mkdtemp())
        self.cc = self.d / "cc.py"
        self.cc.write_text(FAKE_CC)
        (self.d / "inc").mkdir()
        self.hdr = self.d / "inc" / "types.h"
        self.hdr.write_text("typedef int s32;\n")
        self.src = self.d / "f.c"
        self.src.write_text("s32 f;\n")
        self.out = self.d / "f.o"

    def build(self) -> int:
        cmd = [sys.executable, str(self.cc), "-i", str(self.d / "inc"), "-c", str(self.src), "-o", str(self.out)]
        self.assertEqual(cc_cache.main([str(self.d / "cache"), *cmd]), 0)
        runs = self.cc.with_suffix(".runs")
        return int(runs.read_text()) if runs.exists() else 0

    def test_hit_reuses_the_object(self):
        self.assertEqual(self.build(), 1)
        self.out.unlink()
        self.assertEqual(self.build(), 1)
        self.assertEqual(self.out.read_bytes(), b"obj:s32 f;\n")

    def test_source_or_header_change_recompiles(self):
        self.build()
        self.src.write_text("s32 g;\n")
        self.assertEqual(self.build(), 2)
        self.assertEqual(self.out.read_bytes(), b"obj:s32 g;\n")
        self.hdr.write_text("typedef long s32;\n")
        self.assertEqual(self.build(), 3)


if __name__ == "__main__":
    unittest.main()
