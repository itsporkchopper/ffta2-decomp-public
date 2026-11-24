"""Assembly renames update source text and reject existing source names."""
import contextlib
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import match  # noqa: E402
import rename  # noqa: E402


class AssemblyRenameTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.config = self.root / "config/usa/arm9"
        (self.config / "overlays").mkdir(parents=True)
        (self.root / "src/main").mkdir(parents=True)
        (self.root / "include").mkdir()
        (self.root / "tools").mkdir()
        self.renames = self.root / "tools/renames.txt"
        self.renames.write_text("")
        (self.config / "symbols.txt").write_text(
            "func_02000010 kind:function addr:0x02000010\n"
            "func_02000020 kind:function addr:0x02000020\n"
            "data_02100000 kind:data addr:0x02100000\n"
        )
        patches = contextlib.ExitStack()
        self.addCleanup(patches.close)
        patches.enter_context(patch.object(rename, "ROOT", self.root))
        patches.enter_context(patch.object(rename, "RENAMES", self.renames))
        patches.enter_context(patch.object(match, "CONFIG", self.config))

    def test_apply_renames_assembly_files_and_references(self):
        # Removing .s from the rewrite scan must leave this test failing.
        arm = self.root / "src/main/func_02000010.s"
        arm.write_text(
            "    EXPORT func_02000010\nfunc_02000010\n"
            "    IMPORT func_02000020\n    bl func_02000020\n"
            "    IMPORT data_02100000\n    DCD data_02100000\n"
            "func_02000010_local\n"
        )
        thumb = self.root / "src/main/func_02000020.thumb.s"
        thumb.write_text("    EXPORT func_02000020\nfunc_02000020\n    bx lr\n")
        caller = self.root / "src/main/caller.s"
        caller.write_text("    IMPORT func_02000010\n    bl func_02000010\n")
        delinks = self.config / "delinks.txt"
        delinks.write_text("src/main/func_02000010.s\nsrc/main/func_02000020.thumb.s\n")
        subprocess.run(["git", "init", "-q"], cwd=self.root, check=True)
        subprocess.run(["git", "add", "."], cwd=self.root, check=True)
        pairs = [("func_02000010", "OS_First"), ("func_02000020", "OS_Second"),
                 ("data_02100000", "gAssemblyData")]
        self.assertEqual(rename.validate(pairs), (pairs, []))

        with contextlib.redirect_stdout(io.StringIO()):
            rename.apply(pairs)

        self.assertFalse(arm.exists())
        self.assertFalse(thumb.exists())
        self.assertEqual((arm.parent / "OS_First.s").read_text(),
                         "    EXPORT OS_First\nOS_First\n"
                         "    IMPORT OS_Second\n    bl OS_Second\n"
                         "    IMPORT gAssemblyData\n    DCD gAssemblyData\n"
                         "func_02000010_local\n")
        self.assertEqual((thumb.parent / "OS_Second.thumb.s").read_text(),
                         "    EXPORT OS_Second\nOS_Second\n    bx lr\n")
        self.assertEqual(caller.read_text(), "    IMPORT OS_First\n    bl OS_First\n")
        self.assertEqual(delinks.read_text(), "src/main/OS_First.s\nsrc/main/OS_Second.thumb.s\n")
        self.assertEqual(self.renames.read_text(),
                         "func_02000010 OS_First\nfunc_02000020 OS_Second\n"
                         "data_02100000 gAssemblyData\n")

    def test_validate_rejects_names_already_used_in_assembly(self):
        # Omitting .s from the collision scan would accept these local labels.
        for path in ("src/main/local.s", "include/local.s"):
            with self.subTest(path=path):
                source = self.root / path
                source.write_text("AssemblyLocal\n    bx lr\n")
                try:
                    good, bad = rename.validate([("func_02000010", "AssemblyLocal")])
                    self.assertEqual(good, [])
                    self.assertEqual(len(bad), 1)
                    self.assertIn("NEW already occurs", bad[0])
                finally:
                    source.unlink()


if __name__ == "__main__":
    unittest.main()
