"""Opt-in stock-toolchain proof for guarded diagnostics, never registrations.

XRAY_NATIVE_TESTS=1 python3 -m unittest discover -s tools/tests -p test_xray_sp6_native.py
"""
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import match
import xray


@unittest.skipUnless(os.environ.get("XRAY_NATIVE_TESTS") == "1", "opt-in native compiler proof")
class NativeGuardedTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def observe(self, func, source, **kw):
        with patch.dict(os.environ, MWCC="2.0/sp1p6"):
            result = xray.run(func, source, **kw)
        self.assertTrue(xray.run.proof["native_parity"])
        self.assertEqual(xray.run.proof["profile"], "p5-rwguard-for-sp6")
        return result

    def test_registered_positives_expose_protected_cost_and_color(self):
        for func, nodes in (("func_ov007_0213a70c", [203]), ("func_020fb4c4", [184, 192])):
            with self.subTest(func=func):
                source = match.source_path(match.load_symbols()[func])
                _, _, passes, _, _ = self.observe(func, source, all_passes=True)
                for p in passes:
                    if p.cls != 0:
                        continue
                    for v in nodes:
                        self.assertEqual(p.nodes[v]["L"], 0)
                        self.assertTrue(p.nodes[v]["flags"] & 0x80)
                        self.assertEqual(p.color[v][0], 5)
                # The actual debug observation, not a non-debug sibling, is gated.
                self.observe(func, source, debug=True)

    def test_neutral_lifetimes_and_thumb_inputs(self):
        for mode in ("arm", "thumb"):
            for lifetime in ("on", "off"):
                with self.subTest(mode=mode, lifetime=lifetime):
                    source = self.root / ("neutral.thumb.c" if mode == "thumb" else "neutral.c")
                    source.write_text("#pragma opt_lifetimes " + lifetime + "\n"
                                      "extern int g(int);\nint neutral(int p, int *q) {\n"
                                      "int i, s, t; s=0; t=g(p);\n"
                                      "for(i=0;i<p;i++) s+=g(q[i]); return s+t; }\n")
                    self.observe("neutral", source)
                    self.observe("neutral", source, debug=True)

    def test_import_dependencies_are_bound_and_trigraphs_refused(self):
        source, header = self.root / "import.c", self.root / "local.h"
        header.write_text("#define N 7\n")
        source.write_text('#import "local.h"\nextern int g(int);\nint f(int p) { return g(p)+N; }\n')
        self.observe("f", source)
        proof = xray.run.proof
        self.assertIn(str(header.absolute()), proof["identity"]["files"])
        header.write_text("#define N 8\n")
        self.observe("f", source)
        self.assertNotEqual(proof["identity"], xray.run.proof["identity"])
        source.write_text('#pragma trigraphs on\n??=include "local.h"\n'
                          'extern int g(int); int f(int p) { return g(p)+N; }\n')
        with patch.dict(os.environ, MWCC="2.0/sp1p6"):
            with self.assertRaisesRegex(SystemExit, "trigraph"):
                xray.run("f", source)
        self.assertIsNone(xray.run.obj)
        self.assertIsNone(xray.run.proof)

    def test_real_search_uses_guarded_graph_and_actual_stock_scoring(self):
        func = "func_020fb4c4"
        original = match.source_path(match.load_symbols()[func]).read_text()
        self.assertEqual(original.count("    u32 q;\n    u32 h;\n"), 1)
        # Undo only the winning declaration move. Leave the matched file alone.
        seed = original.replace("    u32 q;\n    u32 h;\n", "    u32 h;\n    u32 q;\n")
        source = self.root / "seed.c"
        source.write_text(seed)
        output = self.root / "search"
        env = dict(os.environ, MWCC="2.0/sp1p6")
        r = subprocess.run([sys.executable, str(match.ROOT / "tools/search.py"), func,
                            "--src", str(source), "--modes", "xray", "--time", "90", "-j", "2",
                            "--no-history", "--out", str(output)], env=env, cwd=match.ROOT,
                           capture_output=True, text=True, timeout=120)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertIn("native parity with stock sp1p6 verified", r.stderr)
        self.assertIn("xray:", r.stdout)
        best = output / "best.c"
        self.assertTrue(best.is_file(), r.stdout)
        ok, _ = match.compile_src(best, self.root / "best.o", "2.0/sp1p6", False)
        self.assertTrue(ok)
        with patch.dict(os.environ, MWCC="2.0/sp1p6"):
            self.assertTrue(match.check(func, best, "2.0/sp1p6", quiet=True, obj=self.root / "best.o"))


if __name__ == "__main__":
    unittest.main()
